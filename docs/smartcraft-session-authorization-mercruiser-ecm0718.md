# SmartCraft session authorization handshake - MerCruiser

This document shows the complete observed 29-step startup interval from a SmartCraft Mobile capture on a 2020 MerCruiser 350 MAG MPI (reported ECM-555 family).

The directed exchange pattern was confirmed in 11 independent captured startups. The existing response calculation produced 35/35 exact offline matches with the documented MerCruiser parameters. **Physical standalone operation by CraftBridge on this engine remains unverified.** This is an observed capture transcript, not an official protocol specification or a physically validated MerCruiser replay procedure.

**S0**, **S3**, **SmartCraft session authorization handshake**, and **29-step observed handshake** are CraftBridge terms used to describe observed behavior. They are not official Mercury terminology.

## What happens

1. After the engine data first appear, the autonomous SmartCraft pages are initially present.
2. SmartCraft Mobile initiates the directed startup conversation. In the example, this begins about 6.018 seconds after the first recorded frame.
3. The captured conversation contains three dynamic challenge-and-response exchanges and the MerCruiser identity records.
4. Following the final selector echo, the expanded measurement pages are present. The complete expected sets are 0x170 pages 00-06/FF and 0x1A0 pages 00-0C/FF.

The example capture contains:

- 29 client-side extended frames: 27 directed transmissions and two periodic frames.
- 26 corresponding ECU responses, of which 23 are fixed and three are dynamic challenges.
- One directed client frame with no immediately paired ECU response (step 21).
- Two periodic client-related frames without paired ECU responses (steps 24 and 25).

Except where another ID is shown, the observed client transmits on `0x00000B73` and the ECU replies on `0x0000730B`.

## Complete 29-step observed sequence

The example is from `can_log_20261201_204412.csv`, between 20:44:26.738703 and 20:44:26.883546 (logger-local time).

Dynamic values in *italics* are recorded examples from this one session. Fixed means invariant in the compared directed captures; it does not establish an official opcode meaning.

| Step | TX CAN ID | SmartCraft Mobile to ECU (observed) | TX value type | ECU to SmartCraft Mobile (observed) | ECU value type | Processing / observed interpretation |
|---:|---:|---|---|---|---|---|
| 1 | `0x00000B73` | `55` | Fixed (observed) | `AA` | Fixed (observed) | Recorded reply |
| 2 | `0x00000B73` | `C0 00` | Fixed (observed) | `29` | Fixed (observed) | Recorded reply |
| 3 | `0x00000B73` | `C0 01` | Fixed (observed) | `03` | Fixed (observed) | Recorded reply |
| 4 | `0x00000B73` | `C0 06` | Fixed (observed) | `0C` | Fixed (observed) | Recorded reply |
| 5 | `0x00000B73` | `C0 05` | Fixed (observed) | `0A` | Fixed (observed) | Recorded reply |
| 6 | `0x00000B73` | `FA 04 01` | Fixed challenge request | *Example: `BA 32 C0 40`* | **Dynamic challenge** | Challenge E1 (observed) |
| 7 | `0x00000B73` | *Example: `F9 29 AB 85 F3`* | **Calculated response** | `04 01` | Fixed selector echo | Computed reply matches capture; echo observed |
| 8 | `0x00000B73` | `06 00 0C 00 00` | Fixed (observed) | `0C 00 00` | Fixed (observed) | Recorded reply |
| 9 | `0x00000B73` | `03 01` | Fixed (observed) | `4D 59 32 30` (`MY20`) | Fixed (observed) | Recorded reply |
| 10 | `0x00000B73` | `03 01` | Fixed (observed) | `30 37 70 32` (`07p2`) | Fixed (observed) | Recorded reply |
| 11 | `0x00000B73` | `03 01` | Fixed (observed) | `41 41 41 41` (`AAAA`) | Fixed (observed) | Recorded reply |
| 12 | `0x00000B73` | `00 01` | Fixed (observed) | `00` | Fixed (observed) | Recorded reply |
| 13 | `0x00000B73` | `06 00 0D 00 00` | Fixed (observed) | `0D 00 00` | Fixed (observed) | Recorded reply |
| 14 | `0x00000B73` | `03 01` | Fixed (observed) | `4D 59 32 30` (`MY20`) | Fixed (observed) | Recorded reply |
| 15 | `0x00000B73` | `03 01` | Fixed (observed) | `30 37 70 32` (`07p2`) | Fixed (observed) | Recorded reply |
| 16 | `0x00000B73` | `03 01` | Fixed (observed) | `41 41 41 41` (`AAAA`) | Fixed (observed) | Recorded reply |
| 17 | `0x00000B73` | `03 01` | Fixed (observed) | `5F 38 4D 30` (`_8M0`) | Fixed (observed) | Recorded reply |
| 18 | `0x00000B73` | `03 01` | Fixed (observed) | `31 35 30 34` (`1504`) | Fixed (observed) | Recorded reply |
| 19 | `0x00000B73` | `03 01` | Fixed (observed) | `39 36 5F 30` (`96_0`) | Fixed (observed) | Recorded reply |
| 20 | `0x00000B73` | `03 01` | Fixed (observed) | `30 30 00 00` (`00` + padding) | Fixed (observed) | Recorded reply |
| 21 | `0x00000B73` | `55` | Fixed (observed) | — | No immediate reply observed | No paired response in transcript |
| 22 | `0x00000B73` | `55` | Fixed (observed) | `AA` | Fixed (observed) | Recorded reply |
| 23 | `0x00000B73` | `55` | Fixed (observed) | `AA` | Fixed (observed) | Recorded reply |
| 24 | `0x1608B073` | `00 FF FF FF FF 7F FF FF` | Periodic frame (observed) | — | No paired response | Periodic traffic; necessity unverified |
| 25 | `0x1608B173` | `00 FF FF 7F FF FF FF FF` | Periodic frame (observed) | — | No paired response | Periodic traffic; necessity unverified |
| 26 | `0x00000B73` | `FA 02 06` | Fixed challenge request | *Example: `26 89 44 E7`* | **Dynamic challenge** | Challenge E2 (observed) |
| 27 | `0x00000B73` | *Example: `F9 6D DB 3E 2B`* | **Calculated response** | `02 06` | Fixed selector echo | Computed reply matches capture; echo observed |
| 28 | `0x00000B73` | `80 04` | Fixed challenge request | *Example: `F8 14 A2 5D`* | **Dynamic challenge** | Challenge E3 (observed) |
| 29 | `0x00000B73` | *Example: `81 9B D4 41 D5`* | **Calculated response** | `04` | Fixed selector echo | Computed reply matches capture; echo observed |

The identity/configuration response to C0 00 and the returned identity records are MerCruiser-specific. The directed sequence contains 27 client frames.

The two periodic frames (steps 24 and 25) are included at their actual positions in this example. Across the 11 captures their occurrence within the startup interval varies: six contain both, four contain one, and one contains neither. They are therefore not established mandatory response gates or sequential requirements. The directed pattern of 27 client frames and 26 ECU frames is invariant. An 8-second listening window, response timeout and failure policy have not been independently validated for this MerCruiser.

## The three dynamic steps

The challenge requests occur at steps 6, 26 and 28 of this example. Each challenge contains four bytes and the corresponding observed client response contains a one-byte prefix followed by four response bytes.

The existing response model reproduces all 35 observed responses byte-for-byte.

```text
R = low32(E * M) XOR X
```

| Challenge request | Multiplier `M` | XOR value `X` | Response prefix | Fixed ECU acknowledgement (observed) |
|---|---:|---:|---:|---|
| `FA 04 01` | `0x74973223` | `0xED974D33` | `F9` | `04 01` |
| `FA 02 06` | `0x1E2AE3D0` | `0x0A5DEE9B` | `F9` | `02 06` |
| `80 04` | `0xAB20FA1B` | `0x208FB01A` | `81` | `04` |

Where:

- E is the ECU's four challenge bytes interpreted as one big-endian 32-bit value.
- M and X are the documented parameter pair for the selected challenge family.
- low32 retains the lowest 32 bits of the multiplication result.
- R is the calculated four-byte response value.

The recorded replies consist of the fixed prefix followed by the four calculated bytes. The two FA exchanges select the existing MerCruiser access entries (3 and 1 respectively). The Authority 4 exchange uses the common existing parameters unchanged. Match counts are 11/11 for FA 04 01, 12/12 for FA 02 06 and 12/12 for 80 04. No new parameters were inferred.

## Calculation example for steps 6 and 7

In the example capture, step 6 produced this challenge:

```text
E = BA 32 C0 40 = 0xBA32C040
```

For request FA 04 01, the documented MerCruiser access index 3 is selected.

```text
M = 0x74973223
X = 0xED974D33
```

The existing offline calculation yields:

```text
E * M           = 0x54CCF783C43CC8C0
low32(E * M)    = 0xC43CC8C0
R               = 0x29AB85F3
```

The recorded complete response was `F9 29 AB 85 F3`, and the recorded ECU selector echo was `04 01`. The calculated and observed response matched byte-for-byte. This is a captured SmartCraft Mobile exchange, not a recorded CraftBridge standalone transmission.

## Successful observed completion

The final selector echo at step 29 is followed by the expanded measurement state in the original capture. All 11 captured startups contain the target measurement pages, and the complete dynamic exchanges match the existing variant parameters on all 35 distinct per-selector challenges (11, 12 and 12).

Physical CraftBridge standalone success requires separate validation on this installation, including the expanded measurement pages and their continued availability after the startup client stops transmitting.

## Scope

**OFFLINE CAPTURE MATCH / PHYSICAL STANDALONE VALIDATION PENDING.**

This document describes the recorded MerCruiser behavior.

Sources:

- Raw captures: both 1 December captures and nine 10-11 December captures in `can_log_ignition_only` and `can_log_engine_on`.
