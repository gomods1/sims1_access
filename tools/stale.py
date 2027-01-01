"""Which core files `mod\\build.bat quick` must compile again, and every object file to link.

  python tools/stale.py <objdir> <compile.rsp> <link.rsp> <dll>

A .cpp is stale when its .obj is missing or older than it or than any header it includes, directly
or through other headers (quoted includes only: the core's own). Exit codes: 0 files
to compile, 3 only the link is missing (the last one failed), 2 nothing to do, 1 an error.
"""
import os
import re
import sys
from functools import lru_cache
from pathlib import Path

CORE = Path(__file__).resolve().parent.parent / "mod" / "core"


@lru_cache(maxsize=None)
def newest(path: Path) -> float:
    """The latest change of a file or of anything it includes."""
    seen, todo, latest = set(), [path], 0.0
    while todo:
        p = todo.pop()
        if p in seen or not p.is_file():
            continue
        seen.add(p)
        latest = max(latest, p.stat().st_mtime)
        for name in re.findall(r'^\s*#\s*include\s*"([^"]+)"', p.read_text(encoding="utf-8", errors="replace"), re.M):
            todo.append(Path(os.path.normpath(p.parent / name)))
    return latest


def main(objdir: str, compile_rsp: str, link_rsp: str, dll: str) -> int:
    sources = sorted(CORE.rglob("*.cpp"))
    objs = {s: Path(objdir) / (s.stem + ".obj") for s in sources}
    stale = [s for s, o in objs.items() if not o.exists() or o.stat().st_mtime < newest(s)]
    Path(compile_rsp).write_text("\n".join(f'"{s}"' for s in stale), encoding="utf-8")
    Path(link_rsp).write_text("\n".join(f'"{o}"' for o in objs.values()), encoding="utf-8")
    print(f"quick build: {len(stale)} of {len(sources)} files to compile")
    if stale:
        return 0
    linked = Path(dll).stat().st_mtime if Path(dll).exists() else 0.0
    return 3 if linked < max(o.stat().st_mtime for o in objs.values()) else 2


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:]))
