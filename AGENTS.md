# Query protocol

- Start with `python ref.py <module|id|selector|0xVA> --json`. Pin `--build` and `--device` before interpreting duplicate IDs. VA is unslid, in `[va,end)`. Pass a full Objective-C symbol starting with a minus sign after `--`.
- UTF-8 JSON Lines. Exit 0 on match, 1 on miss, 2 on invalid input or ambiguous unit. `--source` adds only the marked block. `--unit` emits a C11 header fragment with its local dependencies. With `--json` either form uses the `source` field.
- Resolve by `(id,build,device)`. `lines` is 1-based inclusive. `sha256` covers the indexed instruction range, not the C text. `needs` lists local context, not runtime dispatch. `part` bounds the claim.
- For multiple calls in the same translation unit include the original headers once. A generated unit stands alone. Use C11 with FP contraction off, explicit `fma` intact and no fast math.
- `scalar` covers the result expression. `state` preserves selected effects. `kernel` extracts part of a method. `constants` records settings or slots. `inferred` includes a structural or helper inference. Never infer a new build from matching code shape.
- Keep a single `// @module.id` marker per block in `ios/<major>/<module>.h`. Keep unresolved values external. No device dumps, private paths, binary payloads or copied decompiler output. Add boundary cases in `tests/check.c` and run `python -B verify.py`. Public tests verify code and index consistency. Checking the original digests requires the corresponding local samples.
