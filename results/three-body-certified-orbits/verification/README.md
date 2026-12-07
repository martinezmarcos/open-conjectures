# Verification

The source comments and JSON field names are in Spanish ("fila" = row, "existencia" = existence, "estabilidad" = stability, "coreografía" = choreography).

## Layout

- **`src/`**: the current sources, `certify.cpp` (v4: single shooting, plus choreography mode) and `certify_ms.cpp` (v4: multiple shooting).
  - `src/history/` holds the exact earlier versions that produced some of the certificates.
  - `src/SHA256SUMS` lists the source hashes.
- **`certificates/`**: one JSON certificate and one log per run that exited with code 0. The JSON holds the existence box, the period, the energy, the minimal-distance bound, the 12×12 monodromy enclosure, the reduced 4×4 block, s₁ and s₂, the discriminant, P(±2), the T₁, T₂, ω₁, ω₂ enclosures, the margins and checks, and the versions and timings. The `lo`/`hi` values are outward-rounded doubles.
- **`independent/`**: the skeptical reviewer's own checks: a `__float128` Taylor integrator (`taylor_quad.cpp`), monodromy comparisons, the characteristic polynomial, the choreography check, the exact-arithmetic test of the midpoint bound, and re-runs.
  - These Python scripts were written for our lab's directory layout. Adjust the paths at the top of each script.
- **`attempts/`**: failed and partial runs, the batch sample, the cost estimate, the list of rows covered by competitors, and the Zenodo checks.

Absolute local paths in logs were replaced by `data/`.

| Certificate | Source version (sha256 prefix) | Command (from `verification/`) |
| :--- | :--- | :--- |
| row1_mpfr128, row6_mpfr128, row7_mpfr128, row1_double | certify v1 (e3c3e587) | `./bin/certify_mp data/ics_971_100.txt data/res_eig_angles.txt 6 out.json 30 1e-40 1e-8 128 c1=mp` |
| row{1,6,7}_coreografia | certify v3 (62978faf) | see the `comando` field of the JSON |
| row2_mpfr128 (timing data point) | certify v2 (a3537b26) | see JSON |
| row8_ms16_mpfr192 | certify_ms v2 (00b04dca) | `./bin/certify_ms data/ics_971_100.txt data/res_eig_angles.txt 8 out.json 40 16 192` |
| row13_ms32_mpfr128, row15_ms32_mpfr192 | certify_ms v4 (f43d52a8) | see the `comando` field of the JSON |

The exact argument list of every run is stored in the `comando` field of its JSON, and also on the first lines of its log.

## Reproduce

Requirements: git, cmake ≥ 3.13, g++ with C++17, make, GMP and MPFR.

```bash
./build_capd.sh          # clones CAPD at commit 37057e5 into capd/ and installs it locally (no sudo)
make                     # builds bin/certify, bin/certify_mp and bin/certify_ms from src/
mkdir -p data            # then download the catalogue files into data/ (see below)
./bin/certify data/ics_971_100.txt data/res_eig_angles.txt 1 fig8.json            # figure-eight, about 10 s
./bin/certify_ms data/ics_971_100.txt data/res_eig_angles.txt 13 row13.json 30 32 128   # about 30 min
```

To rebuild an older version, copy it from `src/history/` over `src/certify.cpp` or `src/certify_ms.cpp` and run `make`.

## Catalogue data (not redistributed)

Download from the [HHT] database, https://db2.fmi.uni-sofia.bg/3bodystab971/, and check the hashes:

```
51695913b9df73996e2108c8106605beb4b3163f2edf9e477691196ff655d76c  ics_971_100.txt
33c48a5b0753272d5359a034e5c0f541cc90af0ea70350400006d6888b9b5d77  res_eig_angles.txt
```

Rows are numbered from 1, in file order.
