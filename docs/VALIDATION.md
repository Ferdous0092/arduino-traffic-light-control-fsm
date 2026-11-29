# Validation checklist and technical review

The project is a curated archive of coursework sketches. The repository publishing process did **not** include Arduino IDE compilation, a new board test, or a full integration test. The status below must not be interpreted as measured results.

## Main pedestrian-crossing FSM
- [ ] Verify the main sketch compiles for the intended Arduino board.
- [ ] Verify start-up outputs: vehicle green ON and pedestrian red ON.
- [ ] Test pedestrian requests immediately after start-up and more than 5 seconds after start-up.
- [ ] Measure how long a request takes to trigger yellow; the original code does not reset `previousMillis` on initial button press.
- [ ] Measure vehicle-yellow interval (configured 2,000 ms).
- [ ] Measure red/pedestrian-green interval (configured 5,000 ms).
- [ ] Measure both-red interval (configured 2,000 ms).
- [ ] Confirm conflicting green LEDs are never simultaneously active.
- [ ] Log repeated cycles and capture images or a demo if tests pass.

## Introductory three-light sketch
- [ ] Compile sketch. It initializes GPIO in the constructor instead of Arduino's `setup()`; inspect board-specific behavior.
- [ ] Verify each red/yellow/green sequence (3 s / 1 s / 3 s).
- [ ] Record evidence of physical wiring and operation.

## Dual-controller prototype
- [ ] Implement the master-side serial receive/parse logic for the slave's `'P'` and `'R'` messages.
- [ ] Resolve the two controllers' pin and signal mapping.
- [ ] Verify compatible voltage levels, shared ground, and serial wiring.
- [ ] Replace the slave's blocking five-second delay with a proper debouncing/request strategy.
- [ ] Test complete vehicle/pedestrian synchronization and collect measurements.

## Possible quantitative results (not yet measured)
Button-to-yellow latency, cycle durations, conflicting-green count, repeatability over N cycles, and message delivery reliability.

**Scope:** Educational prototype only. Not a real-world traffic control safety system.
