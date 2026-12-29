# framework

## Invariants & contracts

### [docseed-e5b44e08] **PR `#382` (`U8G2GLDisplay` cutover, `ca8852ca`):** Removes `modules/U8G2Display/` and adds `modules/U8G2GLDisplay/` (plus `u8g2gl` MIT row in `framework/THIRD-PARTY-NOTICES.md`). **Zero impact on headless Echenon:** `nm -C` confirms **zero** `U8G2`/`U8G2GL`/`LVGL` symbols linked across all 3 ELFs and zero `U8G2GLDisplay`/`U8g2` references in build logs; `lib_ignore` is not required in `platfo...
`invariant · kind: semantic · anchors: framework/THIRD-PARTY-NOTICES.md · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
