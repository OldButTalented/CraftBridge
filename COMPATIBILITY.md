# CraftBridge compatibility

Compatibility is scoped to the tested engine, ECU and firmware. Submit reports through the [Mercury and MerCruiser compatibility form](https://github.com/OldButTalented/CraftBridge/issues/new?template=test-your-mercury.yml). Results are added after maintainer review.

| Engine | Model year | ECU | Motor Node | Verification |
|---|---|---|---|---|
| Mercury 40 EFI FourStroke | 2006 (approx.) | ECM-555 / PCM-555 family | [Mercury ECM555 v2.0.0](releases/Motor_Node_Web_Mercury_ECM555_v2_0_0/) | SmartCraft authorization and communication physically verified on the reference ECU. Current v2.0.0 firmware bench verified (CAN, Web and ESP-NOW) and physically verified in the maintainer’s boat. |
| MerCruiser 350 MAG MPI Bravo FWC | 2020 | ECM0718 (preliminary identification) | [MerCruiser ECM0718 v2.0.0](releases/Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/) | Offline verified: 11/11 complete directed startup replays and 35/35 challenge-response vectors. Physical standalone and operating-value verification pending. |

See the [ECU-specific SmartCraft authorization documentation](SMARTCRAFT_SESSION_AUTHORIZATION.md) for detailed evidence.

## Status definitions

- **Physically verified** — demonstrated on the identified physical ECU or bench hardware within the documented scope.
- **Offline verified** — verified using recorded data and reproducible software tests.
- **Pending** — the specified physical validation remains outstanding.
- **Community verified** — a community test report supported by evidence and reviewed by the maintainer.
- **Reviewed negative result** — a reviewed test report documents a failure on the identified configuration.
