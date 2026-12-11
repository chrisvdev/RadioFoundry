<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

## Changes

- Keep a learned adaptive FM squelch reference after transmitting on the same channel, so an immediate reply can
  open the squelch without waiting for a new learning period. An unfinished learning period still starts again.
- Explain the changes and test status in each custom pre-release instead of repeating an old integration notice.

## Testing and limitations

- The fixed and adaptive squelch settings worked well in the owner's tests on one radio.
- The TX-to-RX change has host regression tests and has **not yet been tested on a radio**. The adaptive mode is
  experimental; changes in background noise during transmission can still cause missed signals or false openings.
