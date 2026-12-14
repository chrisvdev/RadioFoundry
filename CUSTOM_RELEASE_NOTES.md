<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

## Changes

- Keep separate fixed and adaptive squelch levels, including separate defaults.
- The quick editor follows the mode in use and identifies it with a localized abbreviation. Existing settings migrate
  their saved level to both modes.

## Testing and limitations

- The owner reports good adaptive squelch performance with the previous release on one radio. The separate levels
  have not yet been tested on a radio.
- The 50 ms protection after transmission remains provisional and may not cover every receiver or condition.
  Adaptive squelch remains experimental.
