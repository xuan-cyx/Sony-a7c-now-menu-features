import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import smod

for p in sys.argv[1:]:
    data = open(p, "rb").read()
    r = smod.validate_payload(p, data)
    print(os.path.basename(p), "->", r if not isinstance(r, dict) else {k: r[k] for k in list(r)[:14]})