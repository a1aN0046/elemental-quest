#include "quest.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static void test_rounds(void)
{
    Quest game;
    srand(42);
    for (int round = 0; round < 100; ++round) {
        quest_begin(&game);
        unsigned seen = 0;
        assert(game.completed == 0 && game.attempts == 0);
        for (unsigned i = 0; i < SPELLS; ++i) {
            int target = game.order[i];
            assert(target >= 0 && target < SPELLS);
            assert(!(seen & (1u << target)));
            seen |= 1u << target;
            assert(quest_cast(&game, UNRECOGNIZED) == RETRY);
            assert(quest_cast(&game, (target + 1) % SPELLS) == RETRY);
            assert(game.completed == i && game.order[i] == target);
            Outcome expected = i + 1 == SPELLS ? VICTORY : CLEARED;
            assert(quest_cast(&game, target) == expected);
            assert(game.completed == i + 1 && game.attempts == 3 * (i + 1));
        }
        assert(quest_cast(&game, 0) == ROUND_OVER);
        assert(game.attempts == 18);
    }
}

static void test_motion(void)
{
    float motion[FEATURES] = {0};
    assert(!normalize_motion(motion));
    motion[0] = 3.0f;
    motion[9] = -4.0f;
    assert(normalize_motion(motion));
    assert(fabsf(motion[0] - 0.6f) < 1e-6f);
    assert(fabsf(motion[9] + 0.8f) < 1e-6f);

    for (int i = 0; i < SPELLS; ++i) {
        float outputs[SPELLS] = {0};
        outputs[i] = 1.0f;
        assert(classify_spell(outputs) == i);
    }
    const float weak[] = {0, 0, 0, 0.1f, 0, 0};
    const float close[] = {0.99f, 1, 0, 0, 0, 0};
    const float spread[] = {1, 0.9f, 0.9f, 0.9f, 0.9f, 0};
    const float invalid[] = {1, 0, 0, 0, NAN, 0};
    assert(classify_spell(weak) == UNRECOGNIZED);
    assert(classify_spell(close) == UNRECOGNIZED);
    assert(classify_spell(spread) == UNRECOGNIZED);
    assert(classify_spell(invalid) == UNRECOGNIZED);
}

int main(void)
{
    test_rounds();
    test_motion();
    puts("Passed 100 rounds and motion checks.");
    return 0;
}
