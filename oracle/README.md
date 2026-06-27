# oracle

Python API backed by a C++ validation runner.

The Python function is what you call from data processing or inference code. It
resolves the validator, sends candidate data to the C++ runner, and returns a
boolean, status string, or detailed result.

## Oracle-only prerequisites

On Ubuntu/Debian:

```bash
sudo apt-get install -y build-essential python3 antlr4 libantlr4-runtime-dev
```

Notes:

- `antlr4` + `libantlr4-runtime-dev` are required for `dot` and `obj` validators.
- Other validators (`json`, `ini`, `csv`, `sexp`, `tinyc`, `mjs`, `tri`) are built with local C/C++ sources.
- If using Python 3.7, install `typing_extensions` so `Literal` works:

```bash
python3 -m pip install typing_extensions
```

## Files

- `oracle.py` - Python library API.
- `oracle.cpp` - C++ runner that creates temp files, invokes validators, and classifies exit codes.
- `formats.py` - format-to-validator mapping.
- `subjects/` - local validators for supported formats.
- `Makefile` - builds the C++ runner.
- `LICENSE` - license text retained for copied validator sources.

## Python usage

```python
from oracle import validate

status = validate('{"ok": true}', fmt='json', suffix='.json', mode='status')
print(status)  # CORRECT

details = validate('{"ok": true}', fmt='json', suffix='.json', mode='details')
print(details.valid, details.exit_code, details.command)
```

Use an existing file:

```python
from oracle import validate

ok = validate('input.json', fmt='json', candidate_is_path=True, mode='valid')
```

## Strict-oracle data collection

Use the strict collector when you want benchmark data organized like the
epsilonrepair artifact: a downloaded file is saved only after the corresponding
subject parser exits successfully.

```bash
cd RepairFormer
GITHUB_TOKEN=... python3 oracle_data_collector.py --formats json ini sexp tinyc --target 100
```

Accepted files are written to `data/valid/<format>/`, with provenance and
oracle details in `data/valid/metadata.jsonl`. Rejected real-world candidates
are written to `data/realworld_invalid/<format>/`, with details in
`data/realworld_invalid/metadata.jsonl`.

Important distinction:

- `data_collector.py` is broad real-world collection and uses permissive
  format checks.
- `oracle_data_collector.py` is strict benchmark collection and uses these
  oracle subjects to split candidates into `data/valid` and
  `data/realworld_invalid`.
- `oracle_check_raw_files.py --validator oracle` should be used when you want to
  re-check data with the same strict oracle.

The strict subjects are intentionally narrow. For example, `tinyc` accepts the
tiny benchmark language, not arbitrary C files with headers and libraries; the
S-expression parser accepts simple S-expressions, not full Racket/Scheme source.

Use a custom validator:

```python
from oracle import validate

status = validate(
    'int main() { return 0; }',
    validator_command='clang++ -x c++ -std=c++17 -fsyntax-only',
    suffix='.cpp',
    mode='status',
)
```

## Build

The Python API builds `oracle_runner` automatically if it is missing or stale.
You can also build it explicitly:

```bash
cd oracle
make
```

What `make` builds:

- `oracle_runner` (C++ execution wrapper)
- all local subject validators under `subjects/`
- regenerated and rebuilt ANTLR parsers for:
    - `subjects/dot/dot_parser`
    - `subjects/obj/obj_parser`

Useful build targets:

```bash
cd oracle
make check-deps   # verify toolchain and ANTLR runtime headers
make oracle_runner
make subjects
make smoke        # quick end-to-end validation check
make clean
```

## Supported local formats

- `c`
- `csv`
- `dot`
- `ini`
- `json`
- `lisp`
- `mjs`
- `obj`
- `tri`
