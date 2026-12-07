# Audit

## Priority search (as of 2026-12-07)

**Where we searched:**
- arXiv; the arXiv API was rate-limited on 2026-12-07, so we searched arXiv through a third-party index;
- Zenodo, through its API, sorted by most recent;
- GitHub, threebodyorbits.com, OpenAlex citations of the key papers, and the references of [HHT], [D18], [ŠS16] and [LL17].

**Competing rigorous certifications of orbits from the [HHT] catalogue.** We opened their files and matched by content: (v_x, v_y, T) inside their certified boxes, T*, and syzygy words.

| Who | What | Catalogue rows covered |
| :--- | :--- | :--- |
| Kapela–Simó (2007, 2017) | figure-eight: linear stability, then KAM | 1 |
| Sonny, Zenodo 10.5281/zenodo.24593127 and 24634224 (2026) | 34 orbits (Arb, Krawczyk), KAM for nine | 13 orbits of the catalogue |
| D. Nguyen, Zenodo 10.5281/zenodo.24237402, 24399059 and 24517889 (2026) | Moth II; row 88 (linear stability and KAM) | 4, 88 |
| T. Takimoto, Zenodo 10.5281/zenodo.23830274 (2026) | brake orbits from another catalogue (3bodysym4860), existence only | none |

In total these cover 17 rows, which are 14 distinct orbits: 1, 2, 3, 4, 5, 9, 10, 11, 16, 18, 19, 29, 67, 68, 86, 87, 88. The machine-readable list is `verification/attempts/filas_cubiertas_competidores.json`.

**None of rows 6, 7, 8, 13 or 15 is covered.**

**Identification of our orbits.**
- **Rows 6 and 7** are Šuvakov's stable k = 7 choreography. We matched it against [ŠS16] Table 1 (entries 7 and 8, which the authors say are the same solution, agreeing to about 10⁻⁸), against the 3body821 database (solutions 28 and 29), and against [D18] ("NC1 (8⁷)").
- **Rows 8, 13 and 15** are VIIb.7.A, VIIb.9.A and VIIb.10.A of [D18], and I.A nos. 8, 13 and 15 of [LL17].
  - We recomputed T* and syzygy words from the catalogue data, and integrated the Belgrade gallery's initial conditions.
  - The stability of rows 8 and 13 was known only from floating-point computation ([D18] Table II, [HHT]).
  - Row 15 is not counted among the stable orbits in [D18] Table II; its stability appears only in [HHT], numerically.

**Not checked:**
- Google Scholar and ResearchGate (only indirectly);
- the appendix of D. Rose's PhD thesis (Sydney, 2016; not downloadable);
- A. Hudomal's MSc thesis (2015);
- the full text of [Š14].

Zenodo search is metadata-based, so an unindexed deposit could be missed. We claim "first known rigorous proof", not proof of absence.

## Independent review

Two rounds of adversarial review were run by a separate agent with its own code. The scripts and outputs are in `verification/independent/` and are described in PROOF.md §4.

**Verdict: all certificates stand, with no fatal or major issues.**

Minor issues, none of which changes a result:
1. **CAPD time-interval evaluation.** When the right end of a time interval falls strictly inside a step boundary of non-zero width, a tiny time range would be left uncovered. This cannot happen in these runs: CAPD truncates step sizes to 5 mantissa bits, so step sums are exact. The code does not check it, though.
2. **Choreography uniqueness radius.** In choreography mode, ρ_ref (the radius of the existence uniqueness box) is passed on the command line. The program does not read it from the existence certificate. It matches in all three runs.
3. **Traceability of row 8.** The certificate was produced by `certify_ms` version 2, while the current source is version 4. Version 2 is kept in `verification/src/history/`.
4. **Choreography exit code.** In choreography mode, exit code 0 does not require the catalogue values to lie in the box. This is cosmetic.
5. **One citation detail.** We read the theorem numbering of [KS07] (Thm 6.1 is the criterion, Thm 4.5 the choreography argument) in the authors' 2006 preprint, not in the journal version.

## Trust base

- CAPD::DynSys 6.1.0 (commit 37057e5), MPFR, GMP and the filib interval library. Their code was not audited. The CAPD API conventions we relied on were tested separately: the Hessian normalisation, and the fact that TimeMap overwrites its argument in non-rigorous mode.
- The g++ compiler and IEEE rounding modes.

## What is claimed and what is not

- **Claimed:** existence (no collisions), period enclosure and linear elliptic stability for rows 6/7, 8, 13 and 15, plus the choreography property for rows 6/7.
- **Not claimed:**
  - KAM or nonlinear stability;
  - minimality of the period;
  - an interval proof that rows 6 and 7 are the same orbit (the identification is numerical);
  - that these orbits are new (they are known since 2014–2018).

## Process

This work was done with Claude (Anthropic) as research assistant, with separate agents for the computation, the skeptical review and the literature check. It has not been peer reviewed.
