<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

## Changes

- Integrate RadioFoundry updates through upstream commit `e9893591`, including receiver, interface and installation
  improvements.
- Keep the fork's fixed and experimental adaptive squelch, S-meter adjustments and custom branding.
- Align saved key-function IDs with upstream. Review and reassign any adaptive squelch shortcuts after updating.

## Testing and limitations

- The host test suite and the target firmware's default and maximal builds passed. Builds with adaptive squelch or
  S-meter adjustment disabled also passed.
- This integration has not been tested on a radio.
- The adaptive squelch remains experimental, and S-meter readings are approximate until calibrated.
- When changing firmware versions, review the radio settings afterward.
