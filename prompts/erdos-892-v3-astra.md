# Task: Erdős Problem #892, round 3. Invent new mathematics for general Q3

## Working constraints
- Work alone in a single thread. Do NOT spawn, delegate to, or call subagents, parallel workers, or other agents.
- **The main goal of this round is creation.** We need new ideas, new objects, new invariants, new constructions and new conjectures. Refining the estimates of earlier rounds is not enough. A round that only sharpens constants or widens a known class has failed its purpose, however rigorous it is.
- Rigor still governs every claim. Being bold in what you *propose* is encouraged. Being loose in what you *claim* is not. A clearly labeled conjecture with good evidence is valuable. A false theorem is the worst possible outcome.

## The problem (erdosproblems.com/892; [Er80, p.101], [Er98], [ESS68], [ESS70, p.41])
A set of positive integers is *primitive* if no element divides another.

- **Q3 (primary target).** Let n_1 < n_2 < … be positive integers. Find a necessary and sufficient condition on (n_i) for the existence of a primitive A and c > 0 with |A ∩ [1, 2^{n_i}]| ≥ c·2^{n_i} for all i. Write P(E) for this property, with E = {n_i}.
- **Q1.** For an increasing b_1 < b_2 < …, find a necessary and sufficient condition for a primitive a_1 < a_2 < … with a_n ≤ C·b_n.
- **Q2.** Q1 under the hypothesis that gcd(b_i, b_j) = b_k has no solution with b_i, b_j incomparable.

## Where we are (earlier rounds; self-checked by the author, NOT independently reviewed)
The reports are in `results/erdos892/`: `prescribed-scales-round2.md`, `peak-gaps.md`, `reflected-peaks.md`. Read them first. Treat every result below as **conditional**. Re-verify any step you build on, and say so if you find an error. Finding an error is a valuable result.

1. **Translated windows.** P(E) implies N_E(X) ≤ X·exp(−η√(log X)·log log X) eventually, for some η > 0, where N_E(X) = sup_u |E ∩ [u, u+X)|. A bound of order X·exp(−C·√(log X)·log log X·√(log log log X)) suffices.
2. **Nondecreasing gaps.** For eventually nondecreasing gaps there is a series criterion: ∃C, Σ_r exp(−(b_r + C)²/2) < ∞, with normalized gap scores b_r. For the family n_i = ⌊i·exp(β√(log i)·log log i·√(log log log i))⌋ there is a sharp threshold at β = 1/√2.
3. **Direction matters.** There are two sets E₊ and E₋ (reflections of each other) with N_{E₊}(X) = N_{E₋}(X) for every X, where P(E₊) holds and P(E₋) fails. Mechanism: a dense block at scale H forces a fixed fraction of multiples into exponents about H above it, and nested blocks that push into the same region accumulate multiple density up to a contradiction. Hence no criterion that depends only on N_E can work.
4. **A necessary condition for all E** (supremum over destinations t of a witness series), and a matching criterion for separated blocks.
5. **The open obstruction.** Nested clusters at intermediate scales: dense groups inside sparser groups, with no clean separation of scales. The current construction (one Gaussian tube per block, deletion of conflicts) loses too much there. Nobody knows whether this is a technical limitation or a genuine new obstruction.

The tools so far are always the same: Erdős–Kac-type deviations of Ω(a; w), second moments over products of primes in bands, deletion of divisibility conflicts, and dyadic chaining. **Do not assume that these tools are the right ones for the general case.**

## What we want from this round
Aim for creative contributions of the following kinds. Several small genuine inventions are worth more than one large refinement.

### A. A new invariant for E
The answer must depend on direction and on how scales are nested (result 3). Propose a **new explicit quantity** attached to E that sees this, and argue why it is the natural one. For example:
- a "multiple-flow" or "pressure" functional: the density of multiples that a configuration of earlier peaks forces into later exponents, computed recursively across scales;
- a tree or hierarchy built from E (clusters inside clusters) with a weight on each node, and a criterion as a condition on paths or on subtrees;
- a potential-theoretic or capacity-type quantity on the exponent line with an asymmetric (forward-only) kernel;
- a game, a branching process, or a dynamical system whose survival matches P(E).

Define it exactly. Show that it reproduces results 1–4 on the classes where they apply. Then test it against configurations that the old tools cannot handle.

### B. A new construction or method
Find a way to build primitive sets that is **not** "pick integers with a prescribed Ω-profile and delete conflicts". Possible directions, none mandatory:
- different "markers" for different levels of a cluster hierarchy, with primes reserved per level so that conflicts between levels vanish by design;
- constructions that are recursive in the scale structure of E (the construction for a cluster is assembled from the constructions for its subclusters);
- an explicit duality: the forward-flow mechanism of result 3 may be the dual of an optimal construction. Find the dual object and show that it is a matching certificate;
- importing an idea from another field: entropy and information inequalities, transport and flow duality, random multiplicative functions, Brownian or branching-random-walk analogues of Ω, Sperner theory on product posets.

### C. A new obstruction
If nested clusters are a genuine obstruction, build an explicit E that shows it: a set that satisfies every necessary condition known so far, yet for which you can prove that P(E) fails, or that P(E) holds while all current sufficient conditions fail. Either outcome forces a new criterion and is very valuable.

### D. New questions and reformulations
Propose well-posed new problems that the work suggests and that are interesting in their own right. For example: a continuous or probabilistic model of Q3 (Ω replaced by Brownian motion, divisibility replaced by an ordering of paths) in which the analogue of Q3 can be solved exactly; a "rate" version (how large c can be in terms of E); a version for other posets. Solve the model when you can, and explain what it predicts for the real problem.

### E. A general conjecture
State **one** precise conjecture for the general Q3 criterion, phrased with your new invariant. Give the evidence for it: which proved special cases it agrees with, which heuristic supports it, and at least two serious attempts to refute it, with the computation showing why each attempt fails. If you find that it is false, say so and revise it.

## Rules for creativity
- **Explore broadly before committing.** Begin with a short section "Ideas considered": at least five genuinely different approaches, one paragraph each, with an honest estimate of each one's promise. Then pursue the best one or two in depth. Keep the failed ones in the report with the reason they failed. A dead end that is explained well is useful.
- **Do not repeat earlier rounds.** Results 1–4 may be cited and used, but a deliverable that is mainly a new version of them does not count as an innovation for this round.
- **Simplicity is a virtue.** If a new idea gives a shorter proof of an earlier result, or explains the threshold 1/√2 or the reflection example conceptually, report it. That counts as innovation.
- **Novelty must be justified, not asserted.** For each idea you call new, name the closest prior work you know (including the earlier rounds) and say exactly what is different.

## What counts as resolving Q3
The definition from round 2 is unchanged: a theorem "P(E) ⇔ Φ(E)", proved in both directions, where Φ is explicit (finitely many quantifiers, finite sums, limits, classical arithmetic functions, existential constants allowed). For every finite input the inner condition must be decidable in time polynomial in the n_i themselves. Conditions that quantify over primitive sets, LP or flow solutions, or objects of dimension growing with 2^{n_i} do not count. A criterion for a subclass is not a resolution of the general problem.

## Step 0 (mandatory, brief)
Re-check https://www.erdosproblems.com/892 (statement, comments, proof claims, history) and github.com/teorth/erdosproblems for changes since 11 Dec 2026. If Q3 or Q1 has been resolved, stop and report the reference.

## Output requirements
**First line of the report**, exactly one of:
- `STATUS: Q3 RESOLVED` / `STATUS: Q1 RESOLVED` / `STATUS: Q1, Q2, Q3 RESOLVED`
- `STATUS: NOT RESOLVED — main new idea: <one sentence>`

Label every claim with exactly one of:
- **(a)** fully proved here;
- **(b)** proved modulo a named published theorem (exact statement and reference);
- **(c)** heuristic or conjectural;
- **(d)** computational only (exact range, code, output).

Deliverables, in this order:
1. **Ideas considered:** the five or more approaches, their assessed promise, and which you pursued.
2. **Innovation ledger:** a table with one row per new idea: name, one-line description, label (a)–(d), closest prior work, and what is different.
3. **Main contributions** (from A–E), precisely stated, with complete LaTeX-ready proofs for everything labeled (a) or (b).
4. **The general conjecture** (E) with the evidence and the refutation attempts.
5. **Errors found** in the earlier rounds, if any, with the exact step and a fix if you have one.
6. **Computation**, only if it tests something nontrivial: the new invariant on concrete configurations, or the continuous model. Do not report tests that only verify algebraic identities or properties that hold by construction (for example, that reflecting a set preserves its gaps). Give the code, the exact range and the output.
7. **Open questions** that this round creates, ranked by importance.

Files: write the report to `results/erdos892/<short-name>.md`, and scripts and outputs under `results/erdos892/computational/`.

Write in English, as a research report. Be bold in the ideas and exact in the claims. Saying "not resolved" is acceptable; saying "resolved" falsely is not.
