#include "main.h"
#include "quest.h"
#include <stdlib.h>

_Static_assert(NUM_FEATURES == FEATURES && NUM_OUTPUTS == SPELLS,
               "Expected ten inputs and six outputs");

/* The ENGR 1IT project defines this function in embedded_ML.c. */
extern void Feature_Extraction_State_Machine_Translation(float *, float *, float *);

static int read_spell(ANN *net)
{
    float motion[FEATURES];
    float magnitude;
    BSP_LED_Off(LED6);
    BSP_LED_Off(LED7);
    LED_Notification_Blink_Red(3);
    LED_Notification_Blink_Green(3);
    LED_Notification_Blink_Red(3);
    BSP_LED_On(LED6);

    for (int i = 0; i < FEATURES; i += 2)
        Feature_Extraction_State_Machine_Translation(&motion[i], &motion[i + 1], &magnitude);

    if (!normalize_motion(motion))
        return UNRECOGNIZED;
    run_ann(net, motion);
    return classify_spell(net->output);
}

/* Call from the post-training loop in place of Test_ANN_SM_Translation. */
void quest_stm32_turn(ANN *net, int32_t *loc)
{
    static Quest game;
    static int started;
    if (!started) {
        srand(HAL_GetTick());
        quest_begin(&game);
        started = 1;
    }
    quest_prompt(&game);
    *loc = read_spell(net);
    Outcome result = quest_cast(&game, *loc);
    quest_report(&game, *loc, result);
    if (result == RETRY)
        LED_Code_Blink_Red(0);
    else
        LED_Code_Blink_Green(*loc + 1);
    if (result == VICTORY) {
        HAL_Delay(3000);
        quest_begin(&game);
    }
}
