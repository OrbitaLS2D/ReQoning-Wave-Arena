#!/usr/bin/env python3
# RWA: turn assets/server.cfg into engine/code/qcommon/rwa_servercfg.h, the
# default the dedicated server writes when baserwa/server.cfg is missing.
# Usage: gen-servercfg-h.py <server.cfg> <out.h>   (or --check to diff only)
import sys

def render(src):
    with open(src, encoding='utf-8') as f:
        lines = f.read().splitlines()
    out = ['/* RWA: generated from assets/server.cfg by gen-servercfg-h.py; do not edit. */',
           '#ifndef RWA_SERVERCFG_H',
           '#define RWA_SERVERCFG_H',
           '',
           'static const char rwa_defaultServerCfg[] =']
    for l in lines:
        if any(ord(c) > 126 for c in l):
            sys.exit('server.cfg must be plain ASCII: ' + l)
        out.append('\t"' + l.replace('\\', '\\\\').replace('"', '\\"') + '\\n"')
    out[-1] += ';'
    out += ['', '#endif', '']
    return '\n'.join(out)

def main():
    args = sys.argv[1:]
    check = '--check' in args
    args = [a for a in args if a != '--check']
    if len(args) != 2:
        sys.exit(__doc__ or 'usage: gen-servercfg-h.py [--check] <server.cfg> <out.h>')
    text = render(args[0])
    if check:
        try:
            cur = open(args[1], encoding='utf-8').read()
        except OSError:
            cur = ''
        if cur != text:
            sys.exit(args[1] + ' is out of date: run make servercfg-header')
        return
    with open(args[1], 'w', encoding='utf-8') as f:
        f.write(text)

main()
