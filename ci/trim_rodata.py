"""Drop IDO's trailing section alignment after a mapped jump table."""
import struct
import sys
from pathlib import Path


def trim(data, size):
    if data[:6] != b"\x7fELF\x01\x02":
        raise ValueError("expected a big endian ELF32 object")
    table = struct.unpack_from(">I", data, 32)[0]
    stride, count, index = struct.unpack_from(">HHH", data, 46)
    names = struct.unpack_from(">I", data, table + index * stride + 16)[0]
    for header in range(table, table + count * stride, stride):
        name, offset, length = struct.unpack_from(">I12xII", data, header)
        if data.startswith(b".rodata\0", names + name):
            if not 0 < size <= length <= (size + 15) & ~15 or offset + length > len(data):
                raise ValueError("unexpected table size")
            if any(data[offset + size:offset + length]):
                raise ValueError("nonzero data after jump table")
            struct.pack_into(">I", data, header + 20, size)
            return
    raise ValueError("missing jump table")


if __name__ == "__main__":
    path = Path(sys.argv[1])
    content = bytearray(path.read_bytes())
    trim(content, int(sys.argv[2], 0))
    path.write_bytes(content)
