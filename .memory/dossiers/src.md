# src

## Invariants & contracts

### [docseed-82f7f02e] **Clean-Clone Build Pin (`PR-25`, `WO-25.4`/`WO-25.5`):** [`src/idf_component.yml`](../src/idf_component.yml) pins `espressif/esp-dl: ">=3.3.12,<3.3.16"` for `esp32s3`/`esp32p4` to prevent clean-clone IDF Component Manager breakage.
`invariant · kind: semantic · anchors: src/idf_component.yml · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

## Procedures / Recipes

### [docseed-b3bd2457] **Arduino `String` Elimination (`🟡 MECHANICAL`):** `WO-27.2` replaced all `32` Arduino `String` usages across `src/` with `std::string` (cold paths) or fixed `char[]` + `snprintf` (hot paths). Targeted grep returns **`0` hits** in `lib/` and `src/`.
`recipe · kind: procedural · anchors: src, lib · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
