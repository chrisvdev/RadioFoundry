<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

## Changes

- Choose whether to show the signal reading in S units, dBm, both, or neither.
- Adjust the S-meter calibration independently for VHF and UHF, from -30 to +30 dB in 1 dB steps.
- Smooth falling signal readings by default. This can be disabled in settings; rising readings respond immediately.
- Keep the displayed dBm, receiver RSSI, and squelch behavior unchanged by these adjustments.
- Integrate RadioFoundry updates through commit `0a3e135`, including receive range, DMR audio, and battery saver
  changes. The custom fixed squelch scale and independent adaptive squelch level remain in place.

## Testing and limitations

- The integrated build passed host tests and firmware builds, but has not yet been verified on a radio.
  S readings are approximate until calibrated against a known signal.
- After upgrading from an older custom build, enable adaptive squelch again if it was previously enabled and check
  the Bluetooth setting. The signal display selection migrates from the known previous custom settings layout;
  settings from other firmware with the same record length cannot be identified reliably.
- Returning to an older firmware can change or misinterpret settings. Review them after downgrading.
