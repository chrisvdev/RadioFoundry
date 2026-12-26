<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

## Changes

- Add experimental APRS receive overload protection and digital gain, enabled at startup. The existing APRS filters
  are unchanged. Debug link can select either protection, both or neither for testing; a restart enables both.
- Start message and name entry in lowercase. Callsigns and satellite TLE lines still start in uppercase.

## Testing and limitations

- Host APRS and UI flow tests and the firmware stack check passed. The overload protection was checked on a radio;
  the combined experimental gain changes have not been validated in the field and may not improve reception.
- The adaptive squelch remains experimental, and S-meter readings are approximate until calibrated. Review and
  reassign adaptive squelch shortcuts after updating from a version that predates the upstream integration.
