# hardware/ex3-waveshare-nano (History)

## Invariants & contracts

### [docseed-ed8f50c5] **PSRAM TLS/lwIP offload (`#321`):** `hardware/ex3-waveshare-nano/sdkconfig.defaults` enables `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y` and `CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y` while keeping NimBLE (`CONFIG_BT_NIMBLE_MEM_ALLOC_MODE_INTERNAL=y`) and flash-writing / OTA task stacks in internal DRAM for SPI XIP-cache safety.
`invariant · kind: semantic · anchors: hardware/ex3-waveshare-nano/sdkconfig.defaults · source_doc: SPEC.md · evidence: doc:SPEC.md`
