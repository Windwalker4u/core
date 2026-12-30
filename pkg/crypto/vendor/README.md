# ML-KEM-768 provider

The files under `mlkem/` are the unmodified portable C implementation from [mlkem-native v2.1.0](https://github.com/pq-code-package/mlkem-native/tree/4d69d6b0358e678e3a694ea1bb8404a41770f68e/mlkem) and the [upstream license](mlkem/LICENSE). The source is available under Apache-2.0, ISC or MIT. The hand-written Blood protocol uses only the crypto service.

To reproduce the subset, run `clang -I. -DMLK_CONFIG_NO_RANDOMIZED_API -MM mlkem_native.c` from the upstream `mlkem` directory. Copy the reported project files with their relative paths, the public header and the repository license. The bridge compiles the monolithic translation unit for parameter set 768 and checks slice lengths before calling the native functions. No assembly backend or native random generator is included.

Native tests require Clang and platform C headers. On Windows, install the MSVC C headers and Windows SDK in addition to the linker libraries. The hybrid layer requires a host random source. Use live entropy outside deterministic tests.

The [NIST ACVP fixtures](https://github.com/usnistgov/ACVP-Server/tree/3adf0837732eab0f801b387692b2db2166687208/gen-val/json-files) exercise one case per operation. They establish selected known answers, not certification. The [Cacophony vector](https://github.com/rweather/noise-c/blob/cfe25410979a87391bb9ac8d4d4bef64e9f268c6/tests/vector/cacophony.txt) checks classical XX. The hybrid profile remains experimental.
