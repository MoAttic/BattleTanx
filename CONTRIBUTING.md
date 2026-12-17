# Contributing to BattleTanx

## Build

You need GNU Make, curl, tar, sha256sum, Python 3.12 or later, cpp, the MIPS binutils (`mips-linux-gnu-as`, `-ld`, `-objcopy`)
and splat:

```sh
python3 -m pip install -r requirements.txt
```

Put your own big-endian cartridge dumps at these paths:

- `roms/baserom.us.z64`

```sh
make
```

`make` (the same as `make check`) splits each dump into `asm/<version>/` with splat the first time (`make extract`
does it again), then builds every version and verifies each ROM's SHA-1. The compilers and n64link are downloaded
into `tools/` and checked against their pinned SHA-256 hashes. Tool commands default to conventional names; put
other paths in `local.mk`.

## CakeUnbake

The matching Makefile discovers `MKTOOLS` and `CCPY` automatically from
`cakeunbake helpers` once `requirements.txt` is installed in the active Python
environment. You can still override `CAKEUNBAKE`, `MKTOOLS`, `CCPY`, or
`PPUNIT` in the ignored `local.mk` if you use a custom checkout or wrapper.

The [build notes](docs/phase0-dig.md#reproduction) explain the AbuMasN64
archive mismatch. To use the source build from tag v0.5.0, run Make in
that checkout and add the two lines below to `local.mk`.

```make
ABUMAS := /path/to/AbuMasN64/build/abumas
STAMPS := $(ABUMAS) $(filter-out tools/abumas/.stamp,$(STAMPS))
```

Run the adapter from the repository root.

```sh
python3 -IB -m unittest discover -s ci
python3 -I ci/cake.py
```

The adapter runs the mixed compiler link and calls `cakeunbake verify`
and `cakeunbake dig`. It compiles the guarded objects, checks the ledger
against linked addresses and writes the US maps. It runs `cakeunbake recipe
status`, `cakeunbake report`, `cakeunbake phase` and `cakeunbake lint`.
The final exit status preserves lint failures. See the
[baseline and counting rules](docs/phase1-wave1.md).

## Pull requests

Run `make` before opening a pull request; every version must still match.
