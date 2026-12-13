# N6 / LoRa gateway module status

The supplied Python bridge is **not committed as an operational gateway yet**. It imports third-party `pyserial` and `cryptography`, so the overall project is not zero-dependency. More importantly, the supplied sample embeds a publicly known AES key as its default, does not establish a nonce/replay policy or durable per-peer sequence state, has incomplete flow-context semantics, and treats 5QI classification as a packet-byte heuristic. Those are security and correctness blockers.

Before implementation, define the authenticated peer/key provisioning model, nonce uniqueness across reboot, replay window, ACK/retransmission state machine, fragmentation/reassembly, flow-context lifecycle, packet classification policy, and exact LoRa MTU. The gateway must fail closed when key material is absent; never ship a default key.

The intended Python runtime dependencies, if retained, must be pinned in a lock/requirements file and documented. This component is not part of the C11 zero-dependency core.
