# Running on the STM32U5

The hardware version uses an **ST B-U585I-IOT02A** Discovery kit and the **UCLA ENGR 1IT IoT_8** project in STM32CubeIDE. The repository supplies the game and the connection to the course classifier. The STM32CubeU5 package alone lacks the course training and feature extraction functions.

## Integrate with the course project

1. Start with a working copy of the course BSP example for the B-U585I-IOT02A. Keep its startup files, board drivers, `embedded_ML.c`, console settings and linker script.
2. Copy `src/quest.h` into the BSP project's `Inc` directory. Add `src/quest.c`, `src/motion.c` and `ports/stm32/quest_stm32.c` to the compiled sources under `STM32CubeIDE/Example/User`. Make sure the build links the C math library and has floating-point printf support for the final percentage.
3. In `Src/main.c`, add this declaration after the include for `main.h`.

```c
void quest_stm32_turn(ANN *net, int32_t *loc);
```

4. In the trained branch of the main loop, replace the call to `Test_ANN_SM_Translation(&net_ss, &loc);` with the call below. Leave training and the user button handler in place.

```c
quest_stm32_turn(&net_ss, &loc);
```

5. Build and launch the Debug configuration. Open the debug console, press the user button when prompted, and train motions 1 through 6 in order. Follow the green and red LED cues for each segment. Keep the board level and try to move it consistently.

![Motion directions and spell numbers from my final presentation](gestures.webp)

## Interface and thresholds

The port expects the course definitions of `ANN`, `run_ann`, `Feature_Extraction_State_Machine_Translation`, the LED helpers and the STM32 HAL. The network takes ten inputs, has nine hidden units and returns six scores in training order. The game uses zero-based IDs internally and displays one-based motion numbers.

For each cast the adapter collects five pairs of velocity components, normalizes the vector and calls the trained network. The decision rule requires a peak above 0.1, a peak at least 1.05 times the eligible runner-up, and a peak at least 1.2 sample standard deviations above the mean. The motion module rejects invalid numerical input. The port reports the chosen class through `loc`, using −1 for a rejected motion.

The green LED indicates a correct cast. A wrong or rejected cast triggers red feedback. After victory, the board waits three seconds and resets the round without retraining.

## Verification and credits

I demonstrated the original course version on hardware. The refactored port in this repository was cross-compiled and linked with the local course BSP using Arm GNU 14.3.1 for Cortex-M33. A fresh hardware run of this port is still pending. The [host tests](../tests/test_quest.c) cover scoring, retries, resets, normalization and output selection independently of the physical sensors.

The original project builds on the UCLA IoT Team's course example, Charles Zaloom's [EmbeddedML](https://github.com/merrick7/EmbeddedML) and STMicroelectronics' [STM32CubeU5](https://github.com/STMicroelectronics/STM32CubeU5). Their source packages are external dependencies and are not distributed here.
