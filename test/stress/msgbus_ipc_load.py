# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

import argparse
import contextlib
import os
import queue
import subprocess
import tempfile
import threading
import time
import uuid


class Peer:
    def __init__(self, command, environment):
        self.name = f"{command[1]}[{command[4]}]"
        self.process = subprocess.Popen(
            command, env=environment, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT, text=True,
        )
        self.lines = queue.Queue()
        self.reader = threading.Thread(target=self.read, daemon=True)
        self.reader.start()

    def read(self):
        for line in self.process.stdout:
            self.lines.put(line.strip())
        self.lines.put(None)

    def poll(self, status, deadline):
        try:
            line = self.lines.get(timeout=max(0, deadline - time.monotonic()))
        except queue.Empty:
            return None
        fields = line.split() if line else []
        if not fields or fields[0] != status:
            raise RuntimeError(f"{self.name} expected {status}, got {line!r}")
        return fields[1:]

    def expect(self, status, deadline):
        fields = self.poll(status, deadline)
        if fields is None:
            raise RuntimeError(f"{self.name} timed out waiting for {status}")
        return fields

    def send(self, command):
        self.process.stdin.write(command + "\n")
        self.process.stdin.flush()

    def finish(self):
        code = self.process.wait(timeout=10)
        if code:
            raise RuntimeError(f"{self.name} exited with {code}")

    def close(self):
        if self.process.poll() is None:
            self.process.kill()
        self.process.wait(timeout=10)
        self.reader.join(timeout=10)
        self.process.stdin.close()
        self.process.stdout.close()


def run(args, seed):
    writers = 8
    offered = writers * args.messages
    domain = "load-" + uuid.uuid4().hex
    with tempfile.TemporaryDirectory() as temporary, contextlib.ExitStack() as peers:
        environment = dict(os.environ, TMPDIR=temporary)

        def command(role, index):
            return [args.peer, role, args.backend, domain, str(index), str(args.messages), str(seed)]

        def start(role, index):
            peer = Peer(command(role, index), environment)
            peers.callback(peer.close)
            return peer

        receiver = start("receive", writers)
        receiver.expect("READY", time.monotonic() + 15)
        senders = [start("send", writer) for writer in range(writers)]
        deadline = time.monotonic() + 15
        for sender in senders:
            sender.expect("READY", deadline)
        started = time.monotonic()
        for sender in senders:
            sender.send("GO")

        accepted = rejected = 0
        for sender in senders:
            sent, refused = map(int, sender.expect("PUBLISHED", started + 90))
            if sent == 0 or sent + refused != args.messages:
                raise RuntimeError(f"{sender.name} produced invalid publish counts")
            accepted += sent
            rejected += refused
        elapsed = time.monotonic() - started
        for sender in senders:
            sender.finish()

        receiver.send("DRAIN")
        receiver.expect("DRAINED", time.monotonic() + 10)
        deadline = time.monotonic() + 45
        received = None
        probes = 0
        # A best-effort probe can be dropped while the broker or subscriber
        # still has a backlog. Observe recovery at both subscriptions.
        while received is None and (remaining := deadline - time.monotonic()) > 0:
            probe = subprocess.run(command("probe", 0), env=environment, capture_output=True, text=True,
                                   timeout=min(remaining, 10))
            if probe.returncode:
                raise RuntimeError(f"Recovery probe failed: {probe.stderr}")
            probes += 1
            received = receiver.poll("RECEIVED", min(deadline, time.monotonic() + 0.25))
        if received is None:
            received = receiver.expect("RECEIVED", deadline)
        delivered, stalled, active_drops, stalled_drops, overruns, recovery_ms = map(int, received)
        receiver.finish()
        if not 0 < delivered <= accepted - active_drops or not 0 < stalled <= accepted + probes - stalled_drops:
            raise RuntimeError(
                f"Inconsistent delivery counts: accepted={accepted}, active={delivered}/{active_drops}, "
                f"stalled={stalled}/{stalled_drops}"
            )
        print(
            f"[LOAD] {args.backend}, {writers} writer processes, 512 B, seed {seed}, "
            f"{offered} offered in {elapsed:.2f} s ({offered / elapsed:.0f}/s), "
            f"{accepted} accepted, {rejected} rejected ({rejected / offered:.2%}), "
            f"{delivered} active deliveries ({(accepted - delivered) / accepted:.2%} accepted undelivered), "
            f"{stalled} stalled deliveries, subscription drops active={active_drops} stalled={stalled_drops}, "
            f"transport overruns={overruns}, recovery={recovery_ms} ms ({probes} probes)",
            flush=True,
        )


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("peer")
    parser.add_argument("--backend", choices=("shm", "dbus"), required=True)
    parser.add_argument("--messages", type=int, required=True)
    parser.add_argument("--repeat", type=int, required=True)
    parser.add_argument("--seed", type=int, required=True)
    parser.add_argument("--fail-fast", action="store_true")
    options = parser.parse_args()
    for iteration in range(options.repeat):
        run(options, (options.seed + iteration) % (1 << 64))
