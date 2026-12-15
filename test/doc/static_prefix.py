#!/usr/bin/env python3

# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

"""Serve the generated site below a URL prefix and fetch every local reference."""

import argparse
import json
import sys
import threading

from functools import partial
from html.parser import HTMLParser
from http.client import HTTPConnection
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urldefrag, urljoin, urlparse


class ReferenceParser(HTMLParser):
	def __init__(self):
		super().__init__(convert_charrefs=True)
		self.references = []
		self.base = ""

	def handle_starttag(self, tag, attributes):
		attributes = dict(attributes)
		if tag == "base":
			self.base = attributes.get("href", "")
		if tag in ("a", "link") and attributes.get("href"):
			self.references.append(attributes["href"])
		if tag == "script" and attributes.get("src"):
			self.references.append(attributes["src"])
		if attributes.get("data-search-index"):
			self.references.append(attributes["data-search-index"])


class QuietHandler(SimpleHTTPRequestHandler):
	protocol_version = "HTTP/1.1"

	def do_GET(self):
		if not self.path.startswith(self.server.prefix):
			self.send_error(404)
			return
		self.path = "/" + self.path[len(self.server.prefix):]
		super().do_GET()

	def log_message(self, format_string, *args):
		return


def check_prefix(site_root, prefix):
	if not site_root.is_dir():
		raise RuntimeError("generated site directory was not found: {}".format(site_root))

	handler = partial(QuietHandler, directory=str(site_root))
	with ThreadingHTTPServer(("127.0.0.1", 0), handler) as server:
		server.prefix = prefix
		server_thread = threading.Thread(target=server.serve_forever, daemon=True)
		server_thread.start()
		connection = HTTPConnection(*server.server_address, timeout=10)
		origin = "http://127.0.0.1:{}".format(server.server_port)
		queue = {origin + prefix + path.relative_to(site_root).as_posix()
			for path in site_root.rglob("404.html")}
		queue.add(origin + prefix + "index.html")
		visited = set()
		try:
			while queue:
				url = queue.pop()
				visited.add(url)
				connection.request("GET", urlparse(url).path)
				with connection.getresponse() as response:
					if response.status != 200:
						raise RuntimeError("{} returned HTTP {}".format(url, response.status))
					content_type = response.headers.get_content_type()
					content = response.read()
				if content_type == "text/html":
					parser = ReferenceParser()
					parser.feed(content.decode("utf-8"))
					base = urljoin(url, parser.base)
					references = parser.references
				elif content_type == "application/json":
					base = url
					references = [item["url"] for item in json.loads(content)]
				else:
					continue
				for reference in references:
					resolved = urldefrag(urljoin(base, reference)).url
					if resolved.startswith(origin + "/") and resolved not in visited:
						queue.add(resolved)
		finally:
			connection.close()
			server.shutdown()
			server_thread.join()

	print("Fetched {} local pages and resources below {}".format(len(visited), prefix))
	return 0


def main():
	parser = argparse.ArgumentParser(description=__doc__)
	parser.add_argument("--site", type=Path, required=True)
	parser.add_argument("--prefix", required=True)
	args = parser.parse_args()
	try:
		return check_prefix(args.site.resolve(), args.prefix)
	except (OSError, UnicodeError, ValueError, RuntimeError) as error:
		print("static path-prefix check failed: {}".format(error), file=sys.stderr)
		return 1


if __name__ == "__main__":
	sys.exit(main())
