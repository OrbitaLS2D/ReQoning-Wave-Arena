#!/usr/bin/env python3
# RWA: turn assets/rwaserver.cfg into engine/code/qcommon/rwa_servercfg.h, the
# default the dedicated server writes when baserwa/rwaserver.cfg is missing.
# Usage: gen-servercfg-h.py <rwaserver.cfg> <out.h>   (or --check to diff only)
import sys

def render(src):
    with open(src, encoding='utf-8') as f:
        lines = f.read().splitlines()
    out = [
           '/*',
           '===========================================================================',
           'Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions',
           '',
           'This file is part of ReQoning Wave Arena source code.',
           '',
           'ReQoning Wave Arena source code is free software; you can redistribute it',
           'and/or modify it under the terms of the GNU General Public License as',
           'published by the Free Software Foundation; either version 2 of the License,',
           'or (at your option) any later version.',
           '',
           'ReQoning Wave Arena source code is distributed in the hope that it will be',
           'useful, but WITHOUT ANY WARRANTY; without even the implied warranty of',
           'MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the',
           'GNU General Public License for more details.',
           '',
           'You should have received a copy of the GNU General Public License',
           'along with ReQoning Wave Arena source code; if not, write to the Free Software',
           'Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA',
           '===========================================================================',
           '*/',
           '/* RWA: generated from assets/rwaserver.cfg by gen-servercfg-h.py; do not edit. */',
           '#ifndef RWA_SERVERCFG_H',
           '#define RWA_SERVERCFG_H',
           '',
           'static const char rwa_defaultServerCfg[] =']
    for l in lines:
        if any(ord(c) > 126 for c in l):
            sys.exit('rwaserver.cfg must be plain ASCII: ' + l)
        out.append('\t"' + l.replace('\\', '\\\\').replace('"', '\\"') + '\\n"')
    out[-1] += ';'
    out += ['', '#endif', '']
    return '\n'.join(out)

def main():
    args = sys.argv[1:]
    check = '--check' in args
    args = [a for a in args if a != '--check']
    if len(args) != 2:
        sys.exit(__doc__ or 'usage: gen-servercfg-h.py [--check] <rwaserver.cfg> <out.h>')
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
