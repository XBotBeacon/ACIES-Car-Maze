# ACIES Car Maze

Code for an ACIES project: program an Arduino car (from a WRE Robotics kit) to get through a maze using only **one ultrasonic sensor**.

**Result:** placed 3rd of 8 teams.

## How it works

The car runs a small state machine (`maze_navigation.ino`):

1. **DRIVING:** go straight while the wall ahead is more than 30 cm away.
2. **TRY_RIGHT:** when blocked, turn right 90° and check again.
3. **TRY_LEFT:** if right is blocked too, turn 180° to face left and check again.
4. **DEAD_END / DONE:** if every side is blocked, turn back to face forward and stop.

With only one forward-facing sensor, the car has to physically turn to "look" each way. The turn angles are timed (`TURN_90_MS = 420`, `TURN_180_MS = 840`), not measured.

## A real problem I fixed: drift

The two DC motors didn't run at the same speed, so at equal power the car curved off to one side. The fix was a per-wheel offset: the right wheel runs 20 points faster than the left (`RIGHT_OFFSET = 20`), and the car now drives straight.

## Parts

- Arduino Uno with an Adafruit Motor Shield (`AFMotor` library)
- 2 DC motors (left on M1, right on M2)
- HC-SR04 ultrasonic sensor (trigger on A4, echo on A5)
- WRE Robotics car kit chassis
