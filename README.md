# RepairFormer

Artifact guide for collecting data, training, and running RepairFormer inference.

## Installation


Run all commands from this folder:

```bash
cd RepairFormer
```

Create and activate a conda environment:

```bash
conda create -n repairformer python=3.11 -y
conda activate repairformer
python -m pip install --upgrade pip
```

Install the dependencies:

```bash
pip install -r requirements.txt
```


## Artifact Files

For full evaluation or training, place the separately stored artifact folders at:

```text
checkpoint/
data/
```

Dataset is available
[here](https://uofh-my.sharepoint.com/:f:/g/personal/opaul_cougarnet_uh_edu/IgBqEbusxErvQ44sVu3pYL9KAa_TaOxd-3gR6j3BMevNmw8?e=V5OJX9).

The tiny demo data under `examples/demo_test_data` is included in this repository.

Run inference on the full invalid test files after copying in `data/` and
`checkpoint/`:

```bash
python3 inference.py \
  --model-dir checkpoint \
  --test-dir data/test/invalid \
  --output-dir outputs/inference_run \
  --base-model Salesforce/codet5-base
```

Results are written to `outputs/inference_run`.

For a very small demo run, use the included example test data:

```bash
python3 inference.py \
  --model-dir checkpoint \
  --test-dir examples/demo_test_data/invalid \
  --output-dir outputs/demo_inference \
  --base-model Salesforce/codet5-base
```

The demo set has 10 tiny invalid files and 10 matching valid files, so it is
better for a quick tool video than the full test set.

To run inference from an EpsilonRepair mutation SQLite database instead of the
filesystem test folder, pass the database with `--mutations-db`:

```bash
python3 inference.py \
  --model-dir checkpoint \
  --mutations-db path/to/mutations.db \
  --output-dir outputs/inference_db_run \
  --base-model Salesforce/codet5-base
```

If the EpsilonRepair artifact database is in the expected local location, you
can also ask the script to find it:

```bash
python3 inference.py \
  --model-dir checkpoint \
  --auto-detect-mutations-db \
  --output-dir outputs/inference_db_run \
  --base-model Salesforce/codet5-base
```

## Train

Train after copying in the prepared JSONL files under `data/jsonl_boundary_oracle`:

```bash
python3 train.py \
  --train-file data/jsonl_boundary_oracle/train.jsonl \
  --valid-file data/jsonl_boundary_oracle/val.jsonl \
  --output-dir checkpoint \
  --use-lora \
  --bf16 \
  --use-gradient-checkpointing
```

If your GPU does not support BF16, replace `--bf16` with `--fp16`.


## Rebuild Data

These steps are optional. Use them only if you want to regenerate the data.

Collect valid real-world files from GitHub:

```bash
GITHUB_TOKEN=your_token_here python3 data_collector.py \
  --formats dot ini json obj sexp tinyc \
  --target 1000 \
  --valid-root data/raw
```

Split valid files into train and test:

```bash
python3 split_valid_dataset.py \
  --input-root data/raw \
  --train-root data/train \
  --test-root data/test \
  --overwrite
```

Create invalid files by mutating valid files:

```bash
python3 mutate_valid_data.py \
  --input-root data \
  --formats all \
  --mutation-types single,double,truncation \
  --keep-per-file 1 \
  --manifest data/invalid/mutation_manifest.jsonl
```

Convert mutation pairs into boundary-localized JSONL:

```bash
python3 convert_boundary_data_to_jsonl.py \
  --manifest data/invalid/mutation_manifest.jsonl \
  --output-dir data/jsonl_boundary_oracle \
  --boundary-source oracle \
  --oracle-fallback-to-manifest
```

This creates:

- `data/jsonl_boundary_oracle/train.jsonl`
- `data/jsonl_boundary_oracle/val.jsonl`
- `data/jsonl_boundary_oracle/test.jsonl`
- `data/jsonl_boundary_oracle/token_stats.json`

## Main Files

- `data_collector.py`: downloads GitHub files and keeps oracle-valid examples.
- `split_valid_dataset.py`: creates train/test splits from valid files.
- `mutate_valid_data.py`: creates invalid examples and a mutation manifest.
- `convert_boundary_data_to_jsonl.py`: converts valid/invalid pairs to JSONL.
- `epsilonrepair_compat.py`: provides EpsilonRepair-style oracle boundary helpers.
- `train.py`: trains the boundary repair model.
- `inference.py`: runs repair inference on invalid files.

## Demo Video

https://youtu.be/rwzyFOTCmOI

## Archived Version

https://doi.org/10.5281/zenodo.20956508
