#include "quest.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    Quest game;
    srand((unsigned)time(NULL));
    quest_begin(&game);
    puts("ELEMENTAL QUEST | THE SIX TRIALS");
    puts("1 Lightning   2 Fire   3 Ice   4 Wind   5 Earth   6 Shield");
    puts("Enter a motion number, 0 for a rejected motion, or q to quit.");
    for (;;) {
        char line[80];
        quest_prompt(&game);
        if (!fgets(line, sizeof line, stdin) || line[0] == 'q')
            return 0;
        if (line[0] < '0' || line[0] > '6' || (line[1] && line[1] != '\n')) {
            puts("Choose a number from 0 to 6.");
            continue;
        }
        int detected = line[0] - '1';
        Outcome result = quest_cast(&game, detected);
        quest_report(&game, detected, result);
        if (result == VICTORY)
            quest_begin(&game);
    }
}
