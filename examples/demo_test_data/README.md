# Demo Test Data

Small paired test set for quick tool demos.

This folder contains:

- 10 files under `invalid`
- 10 matching files under `valid`

Run from the `RepairFormer` folder:

```bash
python3 inference.py \
  --model-dir checkpoint \
  --test-dir examples/demo_test_data/invalid \
  --output-dir outputs/demo_inference \
  --base-model Salesforce/codet5-base
```
