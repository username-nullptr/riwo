# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

import os
import queue
import subprocess
import sys
import tempfile
import threading
import uuid


def check(peer, backend, environment):
    domain = "ipc-" + uuid.uuid4().hex

    def send(target):
        result = subprocess.run(
            [peer, backend, "send", target], env=environment,
            capture_output=True, text=True, timeout=8,
        )
        if result.returncode:
            raise RuntimeError(f"Sender exited with {result.returncode}\n{result.stderr}")

    send(domain)
    with subprocess.Popen(
        [peer, backend, "receive", domain], env=environment,
        stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
    ) as receiver:
        ready = queue.Queue()
        reader = threading.Thread(target=lambda: ready.put(receiver.stdout.readline()), daemon=True)
        reader.start()
        try:
            if ready.get(timeout=8).strip() != "READY":
                raise RuntimeError(f"Receiver failed to subscribe\n{receiver.stderr.read()}")
            send(domain + "-unrelated")
            send(domain)
            _, stderr = receiver.communicate(timeout=8)
            if receiver.returncode:
                raise RuntimeError(f"Receiver exited with {receiver.returncode}\n{stderr}")
        finally:
            if receiver.poll() is None:
                receiver.kill()
            reader.join(timeout=8)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as directory:
        # Unix peers use the same private backing-file directory for this test.
        check(sys.argv[1], sys.argv[2], dict(os.environ, TMPDIR=directory))
