"""Decompile functions (by preferred-base VA) from the Ghidra project into re/decomp/.

  python decompile.py <va> [va ...]      e.g. python decompile.py 724210 702afa

Each address may be anywhere inside a function. Output files are re/decomp/<entry>_<name>.c.
"""

import glob
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def _scoop(app: str, rel: str) -> str:
    """scoop's `current` junction, else the newest versioned folder (Windows may refuse to follow
    the junction as an untrusted mount point)."""
    base = os.path.join(os.path.expanduser("~"), "scoop", "apps", app)
    current = os.path.join(base, "current")
    if os.path.exists(os.path.join(current, rel)):
        return current
    versions = sorted(d for d in glob.glob(os.path.join(base, "*")) if os.path.basename(d) != "current"
                      and os.path.exists(os.path.join(d, rel)))
    return versions[-1] if versions else current


JAVA_HOME = _scoop("temurin21-jdk", r"bin\java.exe")
HEADLESS = os.path.join(_scoop("ghidra", r"support\analyzeHeadless.bat"), r"support\analyzeHeadless.bat")


def main(argv: list[str]) -> int:
    if not argv:
        print(__doc__)
        return 1
    # the project's owner is "Nitropc": Ghidra refuses it to another user name (NotOwnerException)
    env = dict(os.environ, JAVA_HOME=JAVA_HOME, PATH=JAVA_HOME + r"\bin;" + os.environ["PATH"],
               JAVA_TOOL_OPTIONS="-Duser.name=Nitropc")
    out = os.path.join(ROOT, "re", "decomp")
    cmd = [HEADLESS, os.path.join(ROOT, "re", "ghidra"), "SimsRE", "-process", "-noanalysis", "-readOnly",
           "-scriptPath", os.path.join(ROOT, "tools", "ghidra"), "-postScript", "Decompile.java", out, *argv]
    res = subprocess.run(cmd, env=env, capture_output=True, text=True)
    for line in res.stdout.splitlines():
        if "Decompile.java>" in line:
            print(line.split("Decompile.java>", 1)[1].strip())
    if res.returncode != 0:
        print(res.stdout[-3000:], res.stderr[-2000:])
    return res.returncode


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
