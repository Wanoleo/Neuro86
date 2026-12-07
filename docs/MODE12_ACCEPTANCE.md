# Mode 12h prototype acceptance (M00)

- Assemble under TASM with `.8086`; execute under DOSBox, not a host graphics simulator.
- Capture all four actual VGA planes and reconstruct 640×480 pixels on the host; independently check specified rectangle interior/exterior pixels and reject a plane length other than 38,400 bytes.
- Confirm BIOS mode query reports 12h on entry and the original mode after exit. Record mouse driver presence and the actual result after setting and reading a bounded coordinate; do not equate a programmatic mouse test to physical verification.
- Draw a custom 5×7 bitmap word, labelled visual chart and icon-shaped elements as an isolated feasibility illustration, not a screenshot pretending to be an application. Capture actual framebuffer and inspect it.
- Measure the DOS BIOS timer ticks for a documented repeated fill workload; report actual DOSBox version/configuration and tick granularity. This is not a physical 8086 benchmark.
- No application migration or release claim follows solely from a prototype passing.
