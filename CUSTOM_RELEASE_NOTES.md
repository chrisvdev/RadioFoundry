<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

## Changes

- Show received signal strength in dBm and S units, with 11 segments from S1 to S9+20 and a numeric reading
  for stronger signals.
- Align the four status-bar signal bars with the S scale. The night theme remains red and monochrome displays
  remain readable.
- Adjust the S-meter calibration independently for VHF and UHF, from -30 to +30 dB in 1 dB steps.
- Smooth falling signal readings by default. This can be disabled in settings; rising readings respond immediately.
- Keep the displayed dBm, receiver RSSI, and squelch behavior unchanged by these adjustments.

## Testing and limitations

- The calibration and smoothing changes have not yet been tested on a radio. S readings are approximate until
  calibrated against a known signal.
