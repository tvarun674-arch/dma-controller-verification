# DMA Controller Verification
Educational SystemVerilog DMA engine with 256 32-bit word addresses, configurable bursts (1–15 beats), ready backpressure, completion/error IRQ and acknowledgement. Invalid ranges, zero length, zero burst and unsafe forward overlap are rejected. Injected faults stop further writes; completed beats are not rolled back.

## Run
Install Verilator, g++ and make.
```sh
verilator --cc --exe --build -Wall --top-module dma rtl/dma.sv tests/dma_test.cpp
./obj_dir/Vdma
```
The C++ scoreboard compares full memory against a reference copy for 1000 seeded randomized transfers, checks burst boundaries and IRQ, exercises five invalid requests and an injected fault. coverage.json reports scenario counts and burst bins. GitHub Actions runs the regression and uploads the report.

## Scope
Word-addressed simulated memory interface, not AXI compliant; no physical silicon, byte alignment checks or exhaustive formal coverage.
