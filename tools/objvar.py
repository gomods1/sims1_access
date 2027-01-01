"""Lists the lot's objects, or sets one's SimAntics variable, in the running game
(tests only: break a television, soil a toilet, without waiting for it). No Frida: plain memory writes.

  python tools/objvar.py                       every placed object: id, tile, floor, internal name, broken, dirt
  python tools/objvar.py <id> <variable> <n>   set that object's variable (15 broken above 0, 39 dirt above 400)
"""
import ctypes
import sys

import pymem
import pymem.process

from game import find_pid

BASE = 0x400000
SIM_ROOT, LOT_MODULE, OBJECTS = 0xA67044, 0x14, 0x18
ID, PLACEMENT, TYPE, VARIABLES, INTERNAL_NAME = 0xF0, 0xFC, 0x120, 0x4A, 0x18  # game/addresses.h


def main(argv):
    sys.stdout.reconfigure(encoding="utf-8")
    pm = pymem.Pymem()
    pm.open_process_from_id(find_pid())
    base = pymem.process.module_from_name(pm.process_handle, "Sims.exe").lpBaseOfDll
    u32 = lambda a: pm.read_uint(a)  # noqa: E731
    i16 = lambda a: pm.read_short(a)  # noqa: E731
    root = u32(u32(SIM_ROOT - BASE + base))
    module = u32(root + LOT_MODULE)
    first, last = u32(module + OBJECTS), u32(module + OBJECTS + 4)
    for at in range(first, last, 4):
        obj = u32(at)
        if not obj:
            continue
        place = u32(obj + PLACEMENT)
        if place & 0xFFFF == 0xFFFF:
            continue
        oid = i16(obj + ID) & 0xFFFF
        if len(argv) == 3:
            if oid == int(argv[0]):
                pm.write_short(obj + VARIABLES + 2 * int(argv[1]), int(argv[2]))
                print("object", oid, "variable", argv[1], "is now", i16(obj + VARIABLES + 2 * int(argv[1])))
                return 0
            continue
        name = pm.read_bytes(u32(u32(obj + TYPE) + INTERNAL_NAME), 40).split(b"\0")[0].decode("cp1252", "replace")
        print(oid, f"tile {(place >> 8) & 255},{place & 255} floor {(place >> 16) & 255}", name,
              "broken", i16(obj + VARIABLES + 30), "dirt", i16(obj + VARIABLES + 78))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
