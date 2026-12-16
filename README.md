# Pack Monitor

A single-page battery pack monitor for a 3-cell pack, read over Bluetooth from an HM-10 (or compatible) BLE module connected to the pack's measuring board.

- Each cell has a tube that fills with its voltage, colour-coded green (full) to red (empty).
- The pack percentage follows the weakest cell, so the lowest cell decides the number.
- Expects lines of the form `C1 3.85 C2 3.81 C3 3.79` over the module's notify characteristic; a line starting with `CUTOFF` shows a red "load switched off" banner.
- Voltages are mapped to a percentage between 3.0 V and 4.2 V.

## Running it

Open `index.html`.

Web Bluetooth only works in a browser that supports it: on iOS that means Bluefy (or a similar browser with Web Bluetooth), not Safari. The Connect button says so when the API is missing. Tap "Try demo" to see the display with simulated voltages and no hardware.

The module is found by its service `0000ffe0-…` and characteristic `0000ffe1-…`; the browser shows a device picker, so any HM-10 with the standard FFE0/FFE1 layout works.