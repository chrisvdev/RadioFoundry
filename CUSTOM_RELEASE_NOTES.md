<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

## Changes

- Keep the adaptive squelch level selected in the quick editor and on Home while adaptive squelch is enabled,
  including while the radio waits or learns. This makes the adaptive level easier to adjust.
- Fixed squelch still controls reception during learning and other fixed fallbacks.

## Testing and limitations

- The new editor behavior has not yet been tested on a radio.
- The 50 ms protection after transmission remains provisional and may not cover every receiver or condition.
  Adaptive squelch remains experimental.
