"""Where this PC keeps the game, Steam and the build's dependencies.

  python tools/paths.py <name>   print one of: game, exe, mod, log, steam, prism (mod\\build.bat uses it)

The mod is built and tested on more than one PC, so no tool names a drive or a user. The game is
looked for in SIMS1_GAME (an environment variable), then in Steam's own list of libraries; Prism in PRISM,
then beside the mods folder (..\\..\\libs\\prism).
"""

import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def _steam_dir() -> str:
    try:
        import winreg
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, r"Software\Valve\Steam") as key:
            return os.path.normpath(winreg.QueryValueEx(key, "SteamPath")[0])
    except (ImportError, OSError):
        return ""


def _libraries() -> list[str]:
    """Steam's library folders: the client's own first, then those of libraryfolders.vdf."""
    found = [STEAM_DIR] if STEAM_DIR else []
    try:
        with open(os.path.join(STEAM_DIR, "steamapps", "libraryfolders.vdf"), encoding="utf-8") as f:
            found += [os.path.normpath(p.replace("\\\\", "\\")) for p in re.findall(r'"path"\s+"([^"]+)"', f.read())]
    except OSError:
        pass
    return found


def find_game(env: str, folder: str) -> str:
    """The install folder, or "" when the game is not on this PC (the release runner)."""
    named = os.environ.get(env, "")
    places = [named] if named else [os.path.join(lib, "steamapps", "common", folder) for lib in _libraries()]
    return next((os.path.realpath(p) for p in places if os.path.isdir(p)), "")


def _find_prism() -> str:
    return os.environ.get("PRISM") or os.path.normpath(
        os.path.join(REPO, os.pardir, os.pardir, "libs", "prism", "prism-windows-x64"))


STEAM_DIR = _steam_dir()
STEAM_EXE = os.path.join(STEAM_DIR, "steam.exe")
GAME = find_game("SIMS1_GAME", "The Sims Legacy Collection")  # the install folder (data files)
EXE_DIR = GAME  # where the exe and version.dll are
EXE = os.path.join(EXE_DIR, "Sims.exe")
MOD_DIR = os.path.join(EXE_DIR, "SimsAccess")
LOG = os.path.join(MOD_DIR, "SimsAccess.log")
PRISM = _find_prism()


if __name__ == "__main__":
    names = {"game": GAME, "exe": EXE_DIR, "mod": MOD_DIR, "log": LOG, "steam": STEAM_EXE, "prism": PRISM}
    if len(sys.argv) != 2 or sys.argv[1] not in names:
        print(__doc__)
        sys.exit(1)
    print(names[sys.argv[1]])
    sys.exit(0 if names[sys.argv[1]] else 1)
