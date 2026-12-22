CraftBridge Universal Node RevA - JLCPCB upload package

FILES TO UPLOAD
- Gerbers.zip: upload as the PCB fabrication Gerber/drill archive.
- BOM.csv: upload as the PCB assembly BOM.
- CPL.csv: upload as the component placement / pick-and-place file.

J7 ASSEMBLY
- J7 is JST B8B-XH-A, a vertical through-hole connector.
- J7 remains in the KiCad design and master BOM.
- J7 is USER_INSTALL and is excluded from JLCPCB BOM.csv and CPL.csv.

DNP EXCLUSIONS
- L2, R16, R17 and RTERM1 (formerly RTERM) are intentionally DNP and are excluded from both BOM.csv and CPL.csv.

PART MATCHING
- Exact manufacturer part numbers are included in BOM.csv.
- LCSC part numbers are locked for L1 and C4/C5. Existing blank LCSC fields for all other parts are unchanged; match their listed exact manufacturer part numbers during JLCPCB's component review. Do not substitute without engineering approval.
VERIFICATION 2026-12-22
- Generated from the reconciled RevA PCB. All 37 references and positions match the prior CPL; CPL content unchanged.
- J6 and U1 local footprint names updated in BOM. Previously approved MPNs and LCSC numbers unchanged.
- Before first order, review the documented two previously accepted courtyard overlaps and thermal-via process with JLCPCB. See RevA correction report.
