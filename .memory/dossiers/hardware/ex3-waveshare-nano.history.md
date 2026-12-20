# hardware/ex3-waveshare-nano (History)

## Invariants & contracts

### [docseed-12204ba9] [`hardware/ex3-waveshare-nano/sdkconfig.defaults`](../hardware/ex3-waveshare-nano/sdkconfig.defaults) configures `16 MB` Flash, `8 MB` Octal PSRAM (`CONFIG_SPIRAM=y`, `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y`, `CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y`), `CONFIG_BT_NIMBLE_MAX_CONNECTIONS=4`, and `CONFIG_BT_CTRL_BLE_MAX_ACT=6`.
`invariant · kind: semantic · anchors: hardware/ex3-waveshare-nano/sdkconfig.defaults · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-9cc31df9] [`hardware/ex3-waveshare-nano/board.h`](../hardware/ex3-waveshare-nano/board.h) sets `BOARD_HTTP_MAX_OPEN_SOCKETS 6` and `BOARD_HTTPS_MAX_OPEN_SOCKETS 4` (`#353`).
`invariant · kind: semantic · anchors: hardware/ex3-waveshare-nano/board.h · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-a9ac9bf8] [`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv) is unchanged (`app0`/`app1` `6 MB` each, `config` `1 MB`, `storage` `2.75 MB`, `coredump` `64 KB`).
`invariant · kind: semantic · anchors: hardware/ex3-waveshare-nano/partitions.csv · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-ed8f50c5] **PSRAM TLS/lwIP offload (`#321`):** `hardware/ex3-waveshare-nano/sdkconfig.defaults` enables `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y` and `CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y` while keeping NimBLE (`CONFIG_BT_NIMBLE_MEM_ALLOC_MODE_INTERNAL=y`) and flash-writing / OTA task stacks in internal DRAM for SPI XIP-cache safety.
`invariant · kind: semantic · anchors: hardware/ex3-waveshare-nano/sdkconfig.defaults · source_doc: SPEC.md · evidence: doc:SPEC.md`
