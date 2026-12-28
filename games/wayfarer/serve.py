"""Serve the built game on this computer only. No dependencies or installation."""
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import argparse
import os
import shutil
import sys
import urllib.parse


TYPES = {'index.html': 'text/html; charset=utf-8', 'worker.js': 'text/javascript; charset=utf-8'}


class Page(BaseHTTPRequestHandler):
    def do_HEAD(self):
        self.respond(False)

    def do_GET(self):
        self.respond(True)

    def respond(self, body):
        if self.headers.get('Host') not in self.server.names:
            self.send_error(421)
            return
        request = urllib.parse.urlsplit(self.path)
        route = 'index.html' if request.path == '/' else request.path.removeprefix('/')
        if request.netloc or request.scheme or route not in TYPES:
            self.send_error(404)
            return
        try:
            handle = (self.server.folder / route).open('rb')
        except FileNotFoundError:
            self.send_error(404)
            return
        with handle:
            # Length, validators and bytes use the same descriptor, including
            # when the next revision is published while a player is loading.
            stat = os.fstat(handle.fileno())
            etag = f'"{stat.st_size:x}-{stat.st_mtime_ns:x}"'
            if self.headers.get('If-None-Match') == etag:
                self.send_response(304)
                self.send_header('ETag', etag)
                self.end_headers()
                return
            self.send_response(200)
            self.send_header('Content-Type', TYPES[route])
            self.send_header('Content-Length', str(stat.st_size))
            self.send_header('Cache-Control', 'no-cache')
            self.send_header('ETag', etag)
            self.send_header('X-Content-Type-Options', 'nosniff')
            self.send_header('Referrer-Policy', 'no-referrer')
            self.end_headers()
            if body:
                try:
                    shutil.copyfileobj(handle, self.wfile, 262144)
                except (BrokenPipeError, ConnectionResetError):
                    pass


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--folder', type=Path, default=Path(__file__).resolve().parents[2]/'out/wayfarer')
    parser.add_argument('--port', type=int, default=4347)
    args = parser.parse_args()
    if not (args.folder/'index.html').is_file():
        sys.exit('请先运行 python3 games/wayfarer/build.py')
    with ThreadingHTTPServer(('127.0.0.1', args.port), Page) as server:
        server.names = {f'{name}:{server.server_port}' for name in ('127.0.0.1', 'localhost')}
        server.folder = args.folder.resolve()
        print(f'行灯记  http://127.0.0.1:{server.server_port}/', flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
