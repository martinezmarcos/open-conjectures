# Rigorous existence and linear stability of four periodic three-body orbits

**Status: ✅ proved, by interval arithmetic. The proofs are reproducible and were independently re-checked; there is no external referee.**

We prove, with interval arithmetic carried end to end, that four periodic orbits of the planar equal-mass three-body problem (G = m = 1, zero angular momentum) exist and are **linearly (elliptically) stable**. All four come from the catalogue of Hristov, Hristova and Tanikawa (arXiv:2510.22802). Their stability was previously known only from floating-point computations.

| Orbit | Catalogue rows | Known as | What is proved |
| :--- | :---: | :--- | :--- |
| Šuvakov's stable k = 7 choreography | 6, 7 (same orbit) | 7th satellite of the figure-eight (Šuvakov 2014; Šuvakov–Shibayama 2016) | existence, linear stability, **and that it is a choreography** |
| Moth-type orbit | 8 | VIIb.7.A (Dmitrašinović et al. 2018) = Li–Liao I.A no. 8 | existence, linear stability |
| Moth-type orbit | 13 | VIIb.9.A = Li–Liao I.A no. 13 | existence, linear stability |
| Moth-type orbit | 15 | VIIb.10.A = Li–Liao I.A no. 15 | existence, linear stability |

To our knowledge, these are the **first rigorous proofs** for these orbits. We searched arXiv, Zenodo, GitHub and the cited literature, and opened the files of competing certification deposits rather than relying on their metadata. See [AUDIT.md](AUDIT.md).

Row 15 is notable: Table II of Dmitrašinović et al. (2018) does not list it among the linearly stable orbits. Its stability is claimed numerically only in the 2025 catalogue. We prove that it is stable, with margin 2 − T₁ ≈ 0.017.

As a control, the method reproduces the figure-eight's stability (Kapela–Simó 2007), with enclosures about 10¹⁷ times narrower.

**What is *not* proved:**
- KAM (nonlinear) stability.
- Minimality of the period.
- Anything about the remaining 177 uncovered orbits of the catalogue's ω_min > 10⁻² class. A batch attempt showed that close binary encounters make the present method cost hours per orbit (see [PROOF.md §5](PROOF.md#5-what-failed-and-why)).

- [paper/](paper/): the write-up as a paper, in English and Spanish (LaTeX source and PDF).
- [PROOF.md](PROOF.md): the method, the theorems with their certified enclosures, and the failures.
- [AUDIT.md](AUDIT.md): sources, the priority search, the independent checks, and what was and was not checked.
- [verification/](verification/): the C++/CAPD source, all certificates and logs, the independent re-checks, and how to reproduce.
