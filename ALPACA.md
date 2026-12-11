# ASCOM Alpaca server (fork addition)

This fork adds an optional ASCOM Alpaca server to the PPBA power plugin. It is off by default. Turn it on
under "Remote control (Alpaca API)" in the plugin's settings dialog, or with `deploy/x2-alpaca-setup.py`
from tsx-ekos-bridge while TheSkyX is stopped.

- It serves `switch/0` on 127.0.0.1:8768 by default, and runs only while the power box is connected.
- Auth: `Authorization: Bearer <token>`, or HTTP Basic with the token as the password. `/management/*`
  needs no token.
- The switch map, the error numbers and the conventions are in tsx-ekos-bridge `docs/DEVICE-API.md`
  ("Pegasus Pocket Powerbox Advance").
- `RestServer.*` and `AlpacaServer.*` are vendored from tsx-ekos-bridge `x2/alpaca/`. Change them there,
  then copy them back here.
- The 12 V and adjustable outputs are read-only over Alpaca on purpose, because they power the mount and
  the cameras.

Quick check:

    T=$(cat ~/Documents/ekos/.alpaca/ppba.token)
    curl -s -H "Authorization: Bearer $T" 'http://127.0.0.1:8768/api/v1/switch/0/getswitchvalue?Id=5'
    curl -s -H "Authorization: Bearer $T" -X PUT -d 'Id=4&Value=0' http://127.0.0.1:8768/api/v1/switch/0/setswitchvalue
