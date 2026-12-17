# BattleTanx source conventions

The US image preserves a project directory hint and diagnostic vocabulary.
It supplies no reliable original C filenames or identifier spellings. These
are reconstruction conventions for this repository. Keep SDK spellings
where supported by the [evidence ledger](../versions/us/libultra_names.tsv).

## Names and modules

* Use descriptive lower snake case filenames and lower camel case functions
  with a subsystem prefix. Use upper camel case for record types and uppercase
  names for constants. Keep unresolved symbols in the existing `func_XXXXXXXX`
  and `D_XXXXXXXX` forms. Rename callers, declarations and symbol facts together.
* `cart_transfer.c` owns the transfer routines from `80076000` to the start
  of `800768E4`. The two busy bits in PI status guard word access. Byte
  extraction uses big endian lane order. The transfer dispatcher chooses
  aligned stores, byte copies or fills from range flags. The paired status
  helpers at `800771F4` and `80077200` read and write CP0 register 12.
* Keep the mixed modules containing `debugHandleScreenshot` and
  `debugDumpTeamSettings` at their address names until more of their functions
  have identified roles. The [dig notes](phase0-dig.md) give the references.
* Treat the [module map](MODULES.tsv) as an index of current source ownership.
  ROM and VRAM are starts. The decimal byte count is the mapped span including
  any alignment. `C` denotes a normal C body, `draft` a guarded C alternative,
  `sdk` a native SDK assembly source, `asm` an assembly include and `fragment`
  an include grouped with the previous entry by the progress tool. SDK assembly takes
  precedence when the same symbol also has a draft.

## C and verification

Use the existing ultra64 types and C89 declarations. Use unsigned operands for
bit shifts, volatile access for device registers and explicit byte order for
unaligned transfers. Name fields only when loads, stores and callers agree.
Use the shared declarations for cross module calls. Preserve the O32 ABI.

Keep compiler and file selection in `config.toml`. The US build uses KMC GCC
2.7.2 by default with SN64 GCC 2.8.1 and IDO 7.1 overrides. Use the pinned
splat and spimdisasm versions in `requirements.txt`. Run `make check` with a
local dump and compare the whole rebuilt ROM digest to the US digest.

Keep a draft behind `#ifdef NON_MATCHING` with its original assembly include
in the other branch. Compile drafts separately. Record agreement only after
comparison. Promote a body after a successful exact link and cartridge check.
Never substitute embedded bytes, instruction patches or artificial expressions
to improve a score.
