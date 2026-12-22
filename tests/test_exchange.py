"""Independent JSON parser and reference checks, Python standard library only."""
import json
import subprocess
import sys

raw = subprocess.check_output([sys.argv[1]])
d = json.loads(raw.decode("utf-8"))
assert d["schema_version"] == "lss.document.v1"
assert d["id"] == "es-1" and d["language"] == "es"
assert d["text"] == "Niño ve sol"
source = d["text"].encode("utf-8")
tokens = {t["id"]: t for t in d["tokens"]}
assert len(tokens) == 3
for token in tokens.values():
    span = token["span"]
    assert 0 <= span["start"] < span["end"] <= len(source)
    source[span["start"]:span["end"]].decode("utf-8")
assert source[tokens["t1"]["span"]["start"]:tokens["t1"]["span"]["end"]].decode() == "Niño"
for dep in d["dependencies"]:
    assert dep["head_id"] in tokens and dep["dependent_id"] in tokens
for rel in d["relations"]:
    assert all(rel[k] in tokens for k in ("source_id", "operator_id", "target_id"))
assert len(d["dependencies"]) == len(d["relations"]) == 1
print("LSS-H02 JSON exchange PASS")
