# A hand exoskeleton for grasp transitions

[中文](README.md) · [Prototype and test images](docs/handover.md) · [ESP32-S3 sketch](firmware/climb/climb.ino)

We built a wearable right-hand prototype with five servo-driven linkages, one degree of freedom per finger. Pressure readings from both hands trigger the transition from gripping one bar to reaching for another.

| Design | Prototype |
|:---:|:---:|
| <img src="media/five-fingers.jpg" width="320" alt="Five finger linkages"> | <img src="media/hand.jpg" width="248" alt="Assembled hand exoskeleton"> |

Run `sh tests/run.sh` with a C++17 compiler. The test harness executes the archived sketch with simulated pins, a virtual clock and recorded servo writes. Seven input sequences exercise the original thresholds, including a timeout followed by an automatic restart.

The indicator lights up when a close command is issued. A drop in left-hand pressure alone can trigger that command even without right-hand contact. The device has no load certification or fall arrest function. The firmware is provided for bench analysis only.
