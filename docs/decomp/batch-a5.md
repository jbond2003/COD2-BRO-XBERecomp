# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| G_DObjSetBoneRotation (a bone turned and moved by a controller: its own rows, or its base pose under its parent; then its children; the vehicles body, turret and barrel) | 0x002DE420 | veh_controller.cpp | instruction by instruction, game frame kept; checked in play, 300 calls, all identical; tester 4000 made-up and live cases (744 two calls at one esp), all 30 branch directions, 0 bad; planted change: none reported by the tester |
