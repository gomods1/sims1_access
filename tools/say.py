"""Send keys to the game and print what the mod said after each.

  python say.py [-w seconds] [-l] key [key ...]

Each key waits for its answer: the next one goes as soon as the mod has spoken and the log has been
quiet for a moment (at most 1 s without an answer). -w: how long to listen after the last key
(default 1.0 s). -l: every new log line, not only the spoken ones. Keys as keys.py takes them, and:
  wait:2        listen for 2 seconds
  until:text    listen until a line holding the text is spoken (20 s at most)
  key*text      press the key until the mod says a line holding the text (45 presses at most); when it
                never does, stop here: what follows would act on something else
  ok            press Enter while the focus is on OK, Continue or Accept (the game's notices), 8 at most
"""
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import keys  # noqa: E402
import paths  # noqa: E402

QUIET, NO_ANSWER = 0.18, 1.0
NOTED = ("CRASH", "crashed", "slow tick", "slow step", "not placed")


class Listener:
    def __init__(self, everything=False):
        self.file = open(paths.LOG, "rb")
        self.file.seek(0, os.SEEK_END)
        self.everything = everything
        self.rest = b""
        self.last = ""  # the last line spoken
        self.heard = []  # the lines spoken since the caller emptied it

    def read(self):
        """Prints the new lines; returns those spoken."""
        data = self.rest + self.file.read()
        *lines, self.rest = data.split(b"\n")
        said = []
        for raw in lines:
            line = raw.decode("utf-8", "replace").rstrip()
            if "Spoke: " in line:
                said.append(line.split("Spoke: ", 1)[1])
                self.heard.append(said[-1])
                print(said[-1])
            elif self.everything and "key down" not in line:
                print("  [log]", line)
            elif any(w in line for w in NOTED):
                print("  [log]", line[13:])
        if said:
            self.last = said[-1]
        return said

    def listen(self, seconds, until=None):
        end = time.time() + seconds
        while time.time() < end:
            if any(until in s for s in self.read()) if until else self.read() is None:
                return True
            time.sleep(0.03)
        return False

    def answer(self):
        """What follows a key: until it has spoken and gone quiet."""
        start = quiet_since = time.time()
        spoke = False
        while time.time() - start < NO_ANSWER or spoke:
            if self.read():
                spoke, quiet_since = True, time.time()
            elif spoke and time.time() - quiet_since > QUIET:
                return
            elif time.time() - start > 4:
                return
            time.sleep(0.02)


def main(argv):
    sys.stdout.reconfigure(encoding="utf-8")
    wait, everything = 1.0, False
    while argv and argv[0] in ("-w", "-l"):
        if argv[0] == "-w":
            wait, argv = float(argv[1]), argv[2:]
        else:
            everything, argv = True, argv[1:]
    hwnd = keys.game_hwnd()
    log = Listener(everything)
    for key in argv:
        if key.startswith("wait:"):
            log.listen(float(key[5:]))
        elif key.startswith("until:"):
            if not log.listen(20, key[6:]):
                print(f"  [not heard in 20 s: {key[6:]}]")
        elif "*" in key[1:]:
            name, text = key.split("*", 1)
            seen = {}  # a line heard for the third time: the list went round, or a dialog has the keys
            for _ in range(45):
                log.heard = []
                keys.press(hwnd, name)
                log.answer()
                if any(text.lower() in s.lower() for s in log.heard):
                    break
                line = log.heard[0] if log.heard else ""
                seen[line] = seen.get(line, 0) + 1
                if seen[line] == 3:
                    print(f"  [not found: {text}; the answers repeat, stopped]")
                    return 1
            else:
                print(f"  [not found: {text}; stopped]")
                return 1
        elif key == "ok":
            for _ in range(8):
                keys.press(hwnd, "r")
                log.answer()
                if not log.last.rstrip().endswith(("OK, botón", "Continuar, botón", "Aceptar, botón")):
                    break
                keys.press(hwnd, "enter")
                log.listen(0.9)
        else:
            keys.press(hwnd, key)
            log.answer()
    log.listen(wait)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
