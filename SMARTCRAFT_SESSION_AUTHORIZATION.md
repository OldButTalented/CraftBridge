# SmartCraft Session Authorization

This section documents the SmartCraft session authorization
process and its verification across different ECU families.

Each individual ECU document describes the observed communication,
response calculation and verification results.

## ECU compatibility

| Engine | ECU family | Offline verification | Physical standalone test | Documentation |
|---|---|---|---|---|
| Mercury 40 EFI (2006) | ECM-555 | VERIFIED | VERIFIED | [Mercury ECM-555](docs/smartcraft-session-authorization-mercury-ecm555.md) |
| MerCruiser 350 MAG MPI Bravo FWC (2020) | ECM0718* | VERIFIED (35/35 challenges; 11/11 startup replays) | PHYSICAL TEST PENDING | [MerCruiser ECM0718](docs/smartcraft-session-authorization-mercruiser-ecm0718.md) |

*ECM0718 identification is preliminary.*

Additional ECU families will be added as sufficient
verification data becomes available.
