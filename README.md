# Elemental Quest · The Six Trials

[![C tests](https://github.com/a1aN0046/elemental-quest/actions/workflows/test.yml/badge.svg)](https://github.com/a1aN0046/elemental-quest/actions/workflows/test.yml)
[![License MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

A river blocks your path. Move the STM32 board in the five strokes of the **Ice** spell. If the board recognizes the gesture, the river freezes and you can cross.

I built this motion-controlled adventure for **UCLA ENGR 1IT** in Fall 2026. The board learns six gestures, runs a small neural network locally, and tells the story through the debug console and two LEDs.

**[Watch the hardware demo](https://www.youtube.com/watch?v=RIIP1IR5i_g)** · [View the presentation](https://www.alanliu.cc/#projects) · [STM32 setup](docs/stm32.md)

<img src="docs/stm32.jpg" width="580" alt="The STM32U5 development board used as the handheld controller, beside my laptop and oscilloscope">

## Play a round without a board

On Linux or macOS with a C11 compiler and Make, run the following from the repository root.

```sh
make
./quest
```

Enter **1–6** to simulate the gesture classifier's output. Try **0** to see how the game handles an unrecognized gesture. Enter **q** to quit. Run `make test` to check the round logic and motion calculations.

| Motion | Spell | Trial | Goal |
| --- | --- | --- | --- |
| 1 | Lightning | The Ancient Guardian | Strike the stone guardian |
| 2 | Fire | The Frozen Night | Light a campfire |
| 3 | Ice | The Raging River | Freeze the water |
| 4 | Wind | The Poisonous Fog | Clear the air |
| 5 | Earth | The Broken Bridge | Raise a stone bridge |
| 6 | Shield | The Enemy Ambush | Block incoming arrows |

Each round shuffles all six trials. A wrong or rejected gesture costs one attempt and keeps the same challenge on screen. After six successful casts the game reports the number of attempts, failures and success rate, then starts a new round.

## From movement to spell

1. **Capture.** The course firmware filters X and Y acceleration and integrates it to estimate velocity. The LEDs cue five movement segments.
2. **Encode.** Each segment contributes two velocity components. The [motion module](src/motion.c) scales the resulting ten values to unit length and rejects an empty gesture.
3. **Classify.** The board runs a **10 → 9 → 6** neural network. A weak or ambiguous result becomes a rejected cast, so the game can distinguish uncertainty from a confidently detected wrong spell.
4. **Respond.** The [game module](src/quest.c) compares the detected class with the requested spell. The [STM32 adapter](ports/stm32/quest_stm32.c) drives the LED feedback.

[See the six hand-drawn gesture patterns](docs/gestures.webp)

## What happened in the demo

I cleared all six trials in **20 attempts**. That gave me a **30% success rate per cast** in that run. This measures gameplay, including retries. I did not measure accuracy on an independent test set.

Small changes in board tilt shifted the gravity component on the two measured axes. I also found it hard to repeat five strokes consistently. My next experiment would collect multiple examples per spell and compare a held-out set of gestures across different board angles.

## What I built

For the original project I added the six scenarios, spell matching, randomized challenges, retry behavior, per-round statistics, victory screen and automatic restart to the UCLA motion-recognition example.

For this repository I separated that game code from the board dependencies, moved trial selection to a single shuffle per round, and added a terminal version and automated tests. The STM32 port still uses the course firmware for sensor acquisition, training and neural network inference. See [integration notes and credits](docs/stm32.md).

## License

[MIT](LICENSE) covers the original source code and written documentation here. The board photo and presentation slide are included for illustration and are excluded from the code license. Third-party libraries and university branding retain their own terms.

[Alan Liu](https://www.alanliu.cc/)
