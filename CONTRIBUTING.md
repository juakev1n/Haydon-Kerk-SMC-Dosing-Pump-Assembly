# Contributing & Engineering Design Reviews

Thank you for taking the time to look through this project!

This repository is an **open engineering learning archive** rather than a turnkey commercial product. Every schematic, B-Rep enclosure script, hydraulic build note, and line of firmware is published specifically to **invite honest technical critique** so the next revision (**V5**) is more reliable, safer, and better engineered.

---

## Ways to Help Improve V5

You do **not** need to submit a pull request to contribute meaningfully — a concise, specific critique is often the highest-value input:

1. **Open an Engineering Feedback Issue** using the [Engineering Feedback / Design Review template](https://github.com/juakev1n/Haydon-Kerk-SMC-Dosing-Pump-Assembly/issues/new?template=engineering-feedback.md).
2. **Focus on concrete trade-offs or failure modes** in any of the four areas:
   - **Electrical / EMC:** Mixed `3.3V`/`5V` I2C bus, solenoid flyback/snubber suppression (`SMC LVM095R` 24VDC), power tree (`XL4015`), grounding (`Star Ground`).
   - **Mechatronics / Control:** `AS5600` lever-arm `arcsin` nonlinearity, spring/FDM hysteresis, `A4988` vs `TMC2209`, stall detection margins.
   - **Fluidics / Sealing:** Diaphragm oil selection, micro-bubble degassing, Gray RTV Silicone chemical/long-term compatibility, hydraulic-lock prevention.
   - **CAD / DFM:** Parametric `Build123d` enclosure (`build_case_solid.py`), magnetic seam (`20× Ø5×2 mm`) vibration retention vs M3 heat-set inserts, overhang/clearance tolerances for FDM (`0.4 mm` nozzle).
3. **Reference datasheets, app notes, or real bench experience** where possible — I am building and testing V5 directly from these notes.

## Pull Requests

If you want to propose edits to code, CAD parameters, or documentation:

- Keep changes scoped and clearly explain *why* the change improves reliability, safety, or clarity.
- Do **not** alter `Firmware_V4_Pro_Official/` pin mappings without updating the matching pinout docs and schematic checklist.
- For CAD changes in `build_case_solid.py`, note the affected entries in `PARAMS` and re-verify zero B-Rep overlaps and watertight STL exports.
- Bilingual documentation is welcome; English docs live in `README.md` and `docs/en/`, while the original Vietnamese archive stays intact in `README.vi.md` and the root `*.md` files.

---

<sub>Developed by <b>Van Thanh Vo</b> · Open Hardware Learning Archive</sub>
