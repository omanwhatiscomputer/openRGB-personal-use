#!/usr/bin/env python3
"""Regenerate mk884_frames.h from fantech-rgb-cli data.json.

Usage:
    python3 mk884_frames.py /path/to/fantech-rgb-cli/data.json .
"""
import json, sys

def main():
    data_path = sys.argv[1] if len(sys.argv) > 1 else "data.json"
    outdir    = sys.argv[2] if len(sys.argv) > 2 else "."
    data = json.load(open(data_path))
    fx   = data["OPTILUXS_MK884"]["hex"]["rgb"]["fx"]
    tmpl = fx["static-default"]
    blob = fx["userdefined-default"][1]

    def arr(name, hexstr):
        b = bytes.fromhex(hexstr)
        assert len(b) == 64
        lines = []
        for i in range(0, 64, 16):
            lines.append("    " + ", ".join(f"0x{v:02x}," for v in b[i:i+16]))
        body = "\n".join(lines)
        return f"static const unsigned char {name}[64] =\n{{\n{body}\n}};\n"

    out  = "/*---------------------------------------------------------*\\\n"
    out += "| mk884_frames.h                                              |\n"
    out += "|  Generated -- do not edit by hand.                          |\n"
    out += "|  SPDX-License-Identifier: GPL-2.0-or-later                  |\n"
    out += "\\*---------------------------------------------------------*/\n\n"
    out += "#pragma once\n\n"
    for i, src in enumerate([tmpl[4], tmpl[5], tmpl[6], tmpl[7], tmpl[8]]):
        out += arr(f"MK884_ZONE_CONFIG_FRAME_{4+i}", src) + "\n"
    out += arr("MK884_BLOB_USERDEFINED", blob) + "\n"

    path = f"{outdir}/mk884_frames.h"
    with open(path, "w") as f:
        f.write(out)
    print(f"Wrote {path}")

if __name__ == "__main__":
    main()
