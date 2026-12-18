#include "quest.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const char *spell, *title, *story, *success, *failure;
} Trial;

/* Keep this table in the same order as the six training gestures. */
static const Trial trials[SPELLS] = {
    { "Lightning", "The Ancient Guardian",
      "An ancient stone guardian blocks your path. You need to use the Lightning spell to defeat it.",
      "Lightning strikes the guardian! The path is now clear.",
      "The guardian is still blocking your path!" },
    { "Fire", "The Frozen Night",
      "The sun has set, and the temperature is dropping. You need to use the Fire spell to light a campfire.",
      "The campfire is lit! You are warm and safe.",
      "The campfire is not lit. You are getting colder!" },
    { "Ice", "The Raging River",
      "A raging river blocks your journey. You need to use the Ice spell to freeze the river.",
      "The river has frozen! You can now cross safely.",
      "The river is still flowing. You cannot cross!" },
    { "Wind", "The Poisonous Fog",
      "Poisonous fog surrounds you. You need to use the Wind spell to clear the fog.",
      "A powerful wind clears the poisonous fog! You can breathe safely again.",
      "The poisonous fog is still surrounding you!" },
    { "Earth", "The Broken Bridge",
      "A broken bridge prevents you from crossing a chasm. You need to use the Earth spell to create a stone bridge.",
      "A stone bridge rises from the ground! You can cross the chasm.",
      "The bridge has not been restored!" },
    { "Shield", "The Enemy Ambush",
      "Enemies are firing arrows at you. You need to use the Shield spell to protect yourself.",
      "A magical shield blocks the incoming arrows! You survived the ambush.",
      "You are still exposed to enemy attacks!" }
};

void quest_begin(Quest *game)
{
    game->completed = game->attempts = 0;
    for (int i = 0; i < SPELLS; ++i)
        game->order[i] = i;

    /* Shuffle once so retries never change the current trial. */
    for (int i = SPELLS - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int tmp = game->order[i];
        game->order[i] = game->order[j];
        game->order[j] = tmp;
    }
}

void quest_prompt(const Quest *game)
{
    if (game->completed >= SPELLS)
        return;

    int id = game->order[game->completed];
    const Trial *trial = &trials[id];
    printf("\nTrial %u / %d   |   %s\n%s\n", game->completed + 1, SPELLS,
           trial->title, trial->story);
    printf("Cast %s (motion %d)\n", trial->spell, id + 1);
}

Outcome quest_cast(Quest *game, int detected)
{
    if (game->completed >= SPELLS)
        return ROUND_OVER;

    ++game->attempts;
    if (detected != game->order[game->completed])
        return RETRY;

    ++game->completed;
    return game->completed == SPELLS ? VICTORY : CLEARED;
}

void quest_report(const Quest *game, int detected, Outcome result)
{
    if (result == ROUND_OVER)
        return;
    if (detected < 0 || detected >= SPELLS)
        puts("Spell not recognized.");
    else
        printf("Detected %s\n", trials[detected].spell);

    if (result == RETRY) {
        puts(trials[game->order[game->completed]].failure);
        puts("Please try again.");
        return;
    }

    puts(trials[game->order[game->completed - 1]].success);
    printf("Score %u / %d\n", game->completed, SPELLS);
    if (result == VICTORY) {
        puts("\nVICTORY! You are now a Master of the Elements!");
        printf("%u attempts, %u failed, %.1f%% success\n", game->attempts,
               game->attempts - game->completed,
               100.0 * game->completed / game->attempts);
    }
}
