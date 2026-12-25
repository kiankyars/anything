#!/usr/bin/env python3
"""Which of the methods that ringers have named are five-part extents on five bells (one ring of 24 changes, played five times)?
usage: named.py CCCBR_methods.xml > named.json       the file is in https://methods.cccbr.org.uk/xml/CCCBR_methods.xml.zip"""
import json, re, sys
import xml.etree.ElementTree as ET
NS = "{http://www.cccbr.org.uk/methods/schemas/2007/05/methods}"
NAME = ["5", "1", "3", "345", "145", "125", "123"]
SWAPS = [(0, 2), (1, 3), (0, 3), (0,), (1,), (2,), (3,)]

def expand(notation):                                    # "a.b.c,d" means a b c b a d: every piece is read forwards and back again
    pieces = [re.findall(r"\d+|[-x]", p) for p in notation.split(",")]
    return pieces[0] if len(pieces) == 1 else [c for p in pieces for c in p + p[-2::-1]]

def ring(row, c):
    r = list(row)
    for i in SWAPS[NAME.index(c)]: r[i], r[i + 1] = r[i + 1], r[i]
    return "".join(r)

root, out = ET.parse(sys.argv[1]).getroot(), []
for ms in root.iter(NS + "methodSet"):
    for m in ms.findall(NS + "method"):
        if (m.findtext(NS + "stage") or ms.findtext(NS + "properties/" + NS + "stage")) != "5": continue
        ch = expand(m.findtext(NS + "notation"))
        if len(ch) != 24 or any(c not in NAME for c in ch): continue
        rows = ["12345"]
        for c in ch * 5: rows.append(ring(rows[-1], c))
        if rows[-1] == "12345" and len(set(rows)) == 120:
            dates = [e.text for e in m.iter(NS + "date") if e.text]
            out.append({"name": m.findtext(NS + "name"), "block": "".join(str(NAME.index(c)) for c in ch), "first_rung": min(dates) if dates else ""})
json.dump({"library": "Central Council of Church Bell Ringers, methods.cccbr.org.uk", "date": root.get("date"), "rings": sorted(out, key=lambda x: x["name"])}, sys.stdout)
