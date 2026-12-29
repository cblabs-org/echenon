# src

## Invariants & contracts

### [docseed-90d605d8] `joltwallet/littlefs`: `^1.23.4` → resolved **`1.23.4`** (added in [`src/idf_component.yml`](../src/idf_component.yml), `BSD-3-Clause` in `credits.js`)
`invariant · kind: semantic · anchors: src/idf_component.yml · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

## Procedures / Recipes

### [docseed-b3bd2457] **Arduino `String` Elimination (`🟡 MECHANICAL`):** `WO-27.2` replaced all `32` Arduino `String` usages across `src/` with `std::string` (cold paths) or fixed `char[]` + `snprintf` (hot paths). Targeted grep returns **`0` hits** in `lib/` and `src/`.
`recipe · kind: procedural · anchors: src, lib · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
