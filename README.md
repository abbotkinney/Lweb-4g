# lweb-4g

Clean-room 4G/5G research implementation. The repository is intentionally independent: no OAI clone, upstream remote, submodule, or force-push workflow is used.

## Current milestone: Gate 1 prototype

The initial DCI 2_1 bitmap and Polar-chain files are experimental scaffolding. A passing local encoder/decoder loopback is **not** proof of 3GPP TS 38.212 / TS 38.213 conformance.

Before calling this implementation standards-compliant, the following must be completed:

- Derive DCI Polar parameters (A, K, E, N, input interleaving, CRC attachment/scrambling, reliability sequence) from the applicable TS 38.212 procedures rather than fixed assumptions.
- Implement the specified rate matching and inverse rate matching, including the required sub-block and bit interleavers and puncturing/shortening/repetition selection.
- Verify CRC24C bit ordering and RNTI masking against independent published golden vectors.
- Validate DCI 2_1 bitmap semantics, set0/set1 mapping, BWP segmentation, and bit ordering against TS 38.213 and TS 38.212.
- Add golden-vector, boundary, malformed-input, sanitizer, and cross-implementation tests.

## Build

GitHub Actions runs the standalone C11 prototype test using the system C compiler. This workflow is a prototype gate, not a 3GPP conformance certification.

## Design constraints

- C11 for the protocol/PHY/MAC core; Python may be used for offline generators and test orchestration.
- No upstream source clone or runtime dependency.
- Third-party dependencies, if introduced later, must be explicitly reviewed, pinned, licensed, and documented.
