# ADIN3310 and ADIN6310 PTP capabilities

The ADIN3310 and ADIN6310 switches support IEEE 1588-2019 E2E and P2P, IEEE 802.1AS-2020 gPTP, and three PTP profile variants for redundant networks.

## Supported profiles and clock types

| PTP profile | Transport and delay mechanism | Supported clock types |
| --- | --- | --- |
| IEEE 1588-2019 default, Annex I.3 | Layer 3 (IPv4), end-to-end (E2E) | Standalone ordinary clock, boundary clock, or E2E transparent clock |
| IEEE 1588-2019 default, Annex I.4 | Layer 2 Ethernet, peer-to-peer (P2P) | Standalone ordinary clock, boundary clock, or P2P transparent clock |
| IEEE 802.1AS-2020 (gPTP) | Layer 2 Ethernet, instance-specific P2P or Common P2P (CMLDS) | Standalone PTP relay instance (time-aware bridge) |
| IEC 62439-3:2021 Annex C, PTP Industrial Profile (PIP) | Layer 2 Ethernet, P2P | PRP doubly attached ordinary clock, or HSR transparent clock with an ordinary clock, with a boundary clock, or by itself |
| IEC 62439-3:2021 Annex C, PTP Industrial Profile (PIP) | Layer 3, E2E | HSR transparent clock with an ordinary clock, with a boundary clock, or by itself |
| IEC/IEEE 61850-9-3 with IEC 62439-3:2021 Annex B, Power Utility Profile (PUP) | Layer 2 Ethernet, P2P | PRP doubly attached ordinary clock, or HSR transparent clock with an ordinary clock, with a boundary clock, or by itself |

The compatibility matrices list standalone combinations in the first three rows and redundancy combinations in the last three. Both manuals list IEEE C37.238-2017 as future software support. The evaluation guide also lists PTP on HSR/PRP RedBox as future support. [Evaluation-board user guide, Rev. D, Table 10, pp. 29 and 55](eval-adin6310-ug-2280.pdf#page=29) · [Driver reference manual, Rev. D, Table 4, pp. 36 and 92](adin3310-6310-driver-ug-2287.pdf#page=36)

## Delay mechanisms

- **E2E** measures propagation delay along the path from the time transmitter to the time receiver.
- **Instance-specific P2P** measures propagation delay between directly connected ports. For gPTP, the board guide allows it on domain 0 for IEEE 802.1AS-2011 compatibility.
- **Common Mean Link Delay Service (CMLDS)** shares peer link delay and neighbor rate ratio across gPTP domains. The board guide requires it for nonzero domains and directs users to select it for additional gPTP instances.

[Evaluation-board user guide, Rev. D, pp. 55, 61 and 67](eval-adin6310-ug-2280.pdf#page=55) · [Driver reference manual, Rev. D, pp. 80 and 85](adin3310-6310-driver-ug-2287.pdf#page=80)

## Coverage of `DP_TSN_PTP_Init`

The current initializer can pass the IEEE 1588 P2P clock types to SES, including P2P transparent clock. It hardcodes Layer 2 Ethernet transport, skips CMLDS setup, and rejects Common P2P. IPv4 E2E and CMLDS-based gPTP therefore require configuration beyond this entry point. The driver manual's single-domain gPTP example calls `SES_PtpInitCmlds` before creating the relay, even when the ports use instance-specific P2P. [Current initializer](Library/DP_TSN_src/DP_TSN_lib.c) · [Driver reference manual, Rev. D, pp. 80–81](adin3310-6310-driver-ug-2287.pdf#page=80)
