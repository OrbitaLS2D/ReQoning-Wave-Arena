#!/usr/bin/env python3
# RWA: pack a stage directory into a pk3 (zip, deflate level 9).
# Replaces `zip -r -9` so `make pak` works without Info-ZIP. Same compression
# level as the old single-pak rule. File timestamps are kept (the previous
# `zip -r` command was not a reproducible / timestamp-normalized build).
"""Pack argv[1] (stage dir) into argv[2] (dest .pk3)."""
import os
import sys
import zipfile

def main():
    if len(sys.argv) != 3:
        sys.stderr.write("usage: pack-pk3.py STAGE_DIR DEST.pk3\n")
        return 2
    stage, dest = sys.argv[1], sys.argv[2]
    if not os.path.isdir(stage):
        sys.stderr.write("pack-pk3.py: not a directory: %s\n" % stage)
        return 1
    parent = os.path.dirname(os.path.abspath(dest))
    if parent:
        os.makedirs(parent, exist_ok=True)
    if os.path.exists(dest):
        os.remove(dest)
    with zipfile.ZipFile(dest, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as zf:
        for dirpath, dirs, files in os.walk(stage):
            dirs.sort()
            # RWA: write a directory entry for every folder. The engine lists
            # sub-directories of a pk3 (FS_GetFileList(path, "/")) only from
            # these entries, so without them the player model menu could not
            # see models that live only in our paks (all the OA models).
            reldir = os.path.relpath(dirpath, stage).replace(os.sep, "/")
            if reldir != "." and not reldir.startswith(".."):
                zf.writestr(zipfile.ZipInfo.from_file(dirpath, reldir), b"")
            for name in sorted(files):
                path = os.path.join(dirpath, name)
                rel = os.path.relpath(path, stage).replace(os.sep, "/")
                if rel == "." or rel.startswith(".."):
                    continue
                zf.write(path, rel)
    return 0

if __name__ == "__main__":
    sys.exit(main())
