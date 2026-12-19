#!/usr/bin/env python3 -I
"""Checks the preset files against the real parameter list (tools/param_dump.txt, made by `MAGolden --dump-params`).
   python3 -I tools/lint_presets.py tools/presets_chunk.py [more files]      (run from the MisterArp folder)
Prints every problem; exit status 1 if there is any."""
import sys, os, re, importlib.util
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import mapreset
params = {}
for line in open(os.path.join(HERE, "param_dump.txt")):
    line = line.rstrip("\n")
    if not line: continue
    pid, kind, rest = line.split("|", 2)
    if kind == "choice": params[pid] = ("choice", rest.split(";"))
    elif kind == "bool": params[pid] = ("bool", None)
    else:
        lo, hi, isint = rest.split(";"); params[pid] = ("num", (float(lo), float(hi), isint == "int"))
CATS = re.findall(r"(?:^|\s)- ([A-Z][A-Za-z0-9&' +\-]*?)\s{2,}", open(os.path.join(HERE, "CATEGORIES.md")).read(), re.M)
for f in sys.argv[1:]:
    spec = importlib.util.spec_from_file_location(os.path.basename(f)[:-3], f); mod = importlib.util.module_from_spec(spec); spec.loader.exec_module(mod)
bad = 0
def err(p, msg):
    global bad; bad += 1; print("  %-28s %s" % (p["name"], msg))
names = set()
for p in mapreset.ALL:
    if p["name"] in names: err(p, "duplicate name")
    names.add(p["name"])
    seen = set()
    for blob in (p["sound"], p["arp"], p["extra"]):
        for tok in blob.split():
            if "=" not in tok: err(p, "token without '=': " + tok); continue
            k, v = tok.split("=", 1)
            if k in seen: err(p, "set twice: " + k)
            seen.add(k)
            if k not in params: err(p, "unknown parameter " + k); continue
            kind, info = params[k]
            if kind == "choice":
                if v.replace("_", " ") not in info: err(p, "%s=%s is not one of %s" % (k, v, info))
            elif kind == "num":
                try: x = float(v)
                except ValueError: err(p, "%s=%s is not a number" % (k, v)); continue
                if x < info[0] - 1e-6 or x > info[1] + 1e-6: err(p, "%s=%s outside %g..%g" % (k, v, info[0], info[1]))
    if "volume" in seen: err(p, "do not set volume: the level tool sets it")
    if "steps" in seen: err(p, "steps go in the steps argument")
    toks = p["steps"].split(",")
    if not 1 <= len(toks) <= 16: err(p, "steps count %d" % len(toks))
    for t in toks:
        if not re.fullmatch(r"[Xxo._](?:r[1-4]|p\d{1,3}|[+-]\d{1,2}|v\d{1,3}|g[0-7]|R[0-7]|s[0-3]|_)*", t): err(p, "bad step token " + t)
    if CATS and p["cat"] not in CATS and p["cat"] not in ("Melodic Techno", "Trance", "Psy", "Breaks & DnB", "Cinematic", "Synthwave & Retro", "Melodic & Ambient", "New Modes", "Evolving Arps", "Voicing Lab"):
        err(p, "unknown category " + p["cat"])
    if len(p["tip"]) > 120: err(p, "tip too long (%d)" % len(p["tip"]))
print("%d presets checked, %d problems" % (len(mapreset.ALL), bad))
sys.exit(1 if bad else 0)
