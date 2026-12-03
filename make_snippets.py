# make_snippets.py — python make_snippets.py
# Output goes in: %APPDATA%\Code\User\snippets\ (Windows) or ~/.config/Code/User/snippets/ (Linux)
import json, pathlib
files = {"rbcore": "rb_core.cpp", "rbmath": "rb_math.cpp", "rbds": "rb_ds.cpp",
         "rbgraph": "rb_graph.cpp", "rbstr": "rb_string.cpp", "rbalgo": "rb_algo.cpp", "rbdp": "rb_dp.cpp"}
out = {}
for prefix, fn in files.items():
    text = pathlib.Path(fn).read_text(encoding="utf-8").replace("\\", "\\\\").replace("$", "\\$")
    out[prefix] = {"scope": "cpp", "prefix": prefix, "description": fn, "body": text.split("\n")}
pathlib.Path("cp.code-snippets").write_text(json.dumps(out, indent=2), encoding="utf-8")
print("wrote cp.code-snippets")
