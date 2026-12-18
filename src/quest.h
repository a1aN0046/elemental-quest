#ifndef ELEMENTAL_QUEST_H
#define ELEMENTAL_QUEST_H

enum { SPELLS = 6, FEATURES = 10, UNRECOGNIZED = -1 };

typedef struct {
    int order[SPELLS];
    unsigned completed;
    unsigned attempts;
} Quest;

typedef enum { RETRY, CLEARED, VICTORY, ROUND_OVER } Outcome;

/* Seed rand() once before starting the first round. */
void quest_begin(Quest *game);
void quest_prompt(const Quest *game);
/* Class IDs are zero-based. A rejected motion counts as one attempt. */
Outcome quest_cast(Quest *game, int detected);
void quest_report(const Quest *game, int detected, Outcome result);

int normalize_motion(float features[FEATURES]);
int classify_spell(const float outputs[SPELLS]);

#endif
