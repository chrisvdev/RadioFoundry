<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

## Changes

- Protect the learned adaptive FM squelch reference against the post-transmit transient observed on one radio.
  Detection remains active during the initial 50 ms, so a reply can still open the squelch.

## Testing and limitations

- The fixed and adaptive squelch settings worked well in the owner's tests on one radio.
- Radio diagnostics confirmed a transient reading that corrupted the reference in the previous release. The fix has
  host regression tests but has **not yet been tested on a radio**. The 50 ms protection is provisional and may not
  cover every receiver or condition. Adaptive squelch remains experimental.
