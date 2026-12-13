# include (History)

## Ruled out, failure signatures and gotchas

### [docseed-145e2aae] **Gate 1–3 cryptographic & anti-rollback verification:** Single-repo hosting at `https://raw.githubusercontent.com/cblabs-org/echenon/main/manifest.json` with strict `esp_crt_bundle` TLS (no `setInsecure()`), dedicated RSA-2048 signing (`include/publicKey.hpp` `.rodata` public key, gitignored AES-256-encrypted `private_key.pem`), SHA-256 binary digest, Gate 3 `esp_app_desc_t.version` validati...
`gotcha · kind: semantic · anchors: include/publicKey.hpp · source_doc: SPEC.md · evidence: doc:SPEC.md`
