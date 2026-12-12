# Paper

The same paper in two languages:

- [orbits-en.tex](orbits-en.tex) / [orbits-en.pdf](orbits-en.pdf): *Computer-assisted proofs of existence and linear stability for four periodic orbits of the equal-mass three-body problem* (English).
- [orbits-es.tex](orbits-es.tex) / [orbits-es.pdf](orbits-es.pdf): *Demostraciones asistidas por computadora de existencia y estabilidad lineal de cuatro órbitas periódicas del problema de tres cuerpos de masas iguales* (Spanish).

Every number in the paper is taken from the certificates in [../verification/certificates/](../verification/certificates/). Interval end points are rounded outward. A digit string followed by "…" lists only digits shared by both end points.

## Build

Each file is self-contained (inline bibliography, standard packages only):

```bash
latexmk -pdf orbits-en.tex
latexmk -pdf orbits-es.tex
```

The committed PDFs were built with Tectonic 0.15.0 (`tectonic orbits-en.tex`).
