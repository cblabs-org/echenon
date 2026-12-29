# framework/hardware

## Invariants & contracts

### [docseed-3aa9dec1] CPU-0 `httpd` pinning & cooperative yield (`#358`): `BOARD_HTTP_TASK_CORE=0` and `BOARD_HTTP_TASK_PRIORITY=2` (`framework/hardware/_common/board_contract.h`) with `yieldAfterHttpResponse()` in `WebServer.cpp` keep `loopTask` (CPU 1) and `IDLE1` unstarved.
`contract · kind: semantic · anchors: framework/hardware/_common/board_contract.h · source_doc: SPEC.md · evidence: doc:SPEC.md`
