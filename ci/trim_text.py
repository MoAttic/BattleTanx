# trim_text.py OBJECT SIZE: cut the .text size of a big-endian ELF32 object to SIZE bytes when the bytes past it are
# zero (the object assembles to a text the ROM's slot holds in full).
import struct
import sys

path, size = sys.argv[1:3]
n = int(size, 0)
d = bytearray(open(path, "rb").read())
o = struct.unpack_from(">I", d, 32)[0]
e, c, x = struct.unpack_from(">HHH", d, 46)
names = struct.unpack_from(">I", d, o + x * e + 16)[0]
text = [
    o + k * e
    for k in range(c)
    if d[names + struct.unpack_from(">I", d, o + k * e)[0] :].split(b"\0")[0] == b".text"
]
start, length = struct.unpack_from(">II", d, text[0] + 16) if text else (0, 0)
if text and length > n and not d[start + n : start + length].strip(b"\0"):
    struct.pack_into(">I", d, text[0] + 20, n)
    open(path, "wb").write(bytes(d))
