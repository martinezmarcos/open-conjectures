#!/usr/bin/env bash
# Compare complete outputs against the deposited certificates.
set -euo pipefail
cd "$(dirname "$0")"
python3 audit_round2.py | diff -u audit_round2.txt -
python3 deficits.py | diff -u deficits.txt -
python3 thresholds.py 1 2 3 4 5 6 | diff -u thresholds.txt -
python3 ratio_audit.py 1 2 3 4 5 6 7 8 | diff -u ratio_audit.txt -
python3 saturated.py | diff -u saturated.txt -
python3 congruence_checks.py | diff -u congruence_checks.txt -
python3 check.py 21 | diff -u results21.txt -
python3 audit.py 21 | diff -u audit21.txt -
diff -u results21.txt audit21.txt
python3 support.py 4 5 6 7 | diff -u support.txt -
python3 support.py --euler 4 5 6 7 | diff -u support-euler.txt -
python3 third_deficit.py | diff -u third_deficit.txt -
python3 fourth_deficit.py | diff -u fourth_deficit.txt -
python3 fifth_deficit.py 5 | diff -u fifth_deficit.txt -
python3 fifth_deficit.py 6 | diff -u sixth_deficit.txt -
# residues.py also writes the TSV. Generate in a temporary working directory.
task_dir=$PWD
audit_dir=$(mktemp -d)
trap 'rm -rf -- "$audit_dir"' EXIT
cd "$audit_dir"
python3 "$task_dir/residues.py" | diff -u "$task_dir/residues.txt" -
diff -u "$task_dir/residual-cells.tsv" residual-cells.tsv
