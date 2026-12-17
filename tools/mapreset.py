"""Mister Arp preset helper.  Each presets_*.py file does:  from mapreset import P, ALL   and calls P(...) once per preset.

P(name, category, tip, sound, arp, steps, extra="")
  name      unique, inventive, <= 28 characters, no double quotes, no backslashes
  category  one of the categories in CATEGORIES.md (spelled exactly)
  tip       one sentence (<= 110 chars) saying what it is / when to use it; no double quotes, no backslashes
  sound     synth parameters, space separated  e.g. "osc1_wave=Saw cutoff=1200 flt_env=0.5 ..."
  arp       arp parameters, space separated    e.g. "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5"
  steps     16 steps.  Either a 16-character string (compact notation) or a list of explicit tokens.
  extra     more parameters: chunk / pump / vowel / morph ones, e.g. "arp_chunk=Bass_+_Chords arp_strum=0.2 pump_depth=0.5"

Compact step notation (one character per step):
   X accent (vel 1.0)   x normal (0.75)   o ghost (0.5)   . rest   _ tie (hold the previous note)
   2 3 4  = a normal step ratcheted 2/3/4 times      K = accent ratcheted 2 times
Explicit tokens (list or space separated string) use the full grammar, e.g. "Xg1 x . xr3s3 o+12 x-5p60":
   leading X x o . _  then any of:  rN ratchet 1-4 | pNN chance % | +N / -N transpose semitones | vNN velocity % |
   gN gate multiplier code 0..7 (0 =1x, 1 =1/4, 2 =1/2, 3 =3/4, 4 =1.5x, 5 =2x, 6 =3x, 7 =4x of the GATE knob) |
   RN voicing for that step 1 arp, 2 chord, 3 bass, 4 top, 5 power chord, 6 octave pair, 7 open chord (0 = automatic) |
   sN ratchet shape 1 crescendo, 2 decrescendo/echo, 3 accelerating (bouncing ball)
"""
import re, sys, json, os

HERE = os.path.dirname(os.path.abspath(__file__))
ALL = []

def _compact(s):
    toks = []
    for ch in s:
        if ch == "X": toks.append("X")
        elif ch == "x": toks.append("x")
        elif ch == "o": toks.append("o")
        elif ch == ".": toks.append(".")
        elif ch == "_": toks.append("_")
        elif ch in "234": toks.append("xr" + ch)
        elif ch == "K": toks.append("Xr2")
        elif ch == " ": continue
        else: raise ValueError("bad step character %r in %r" % (ch, s))
    return toks

def P(name, category, tip, sound, arp, steps, extra=""):
    if isinstance(steps, str):
        toks = steps.split() if (" " in steps.strip() and re.search(r"[a-z]\d|[+-]\d", steps)) else _compact(steps)
    else:
        toks = list(steps)
    if len(toks) != 16 and not (1 <= len(toks) <= 16):
        raise ValueError("%s: need 1-16 steps, got %d" % (name, len(toks)))
    for bad in ('"', "\\"):
        for f in (name, tip):
            if bad in f: raise ValueError("%s: no quotes/backslashes allowed" % name)
    if len(name) > 28: raise ValueError("name too long: " + name)
    ALL.append(dict(name=name, cat=category, tip=tip, sound=sound.strip(), arp=arp.strip(), steps=",".join(toks), extra=extra.strip()))

def settings(p, volume):
    return "%s %s %s steps=%s volume=%.1f" % (p["sound"], p["arp"], p["extra"], p["steps"], volume)
