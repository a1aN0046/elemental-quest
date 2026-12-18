#include "quest.h"
#include <math.h>

/* Each of the five segments supplies an X and a Y velocity. */
int normalize_motion(float features[FEATURES])
{
    float sum = 0.0f;
    for (int i = 0; i < FEATURES; ++i)
        sum += features[i] * features[i];
    if (!isfinite(sum) || sum <= 0.0f)
        return 0;
    float length = sqrtf(sum);
    for (int i = 0; i < FEATURES; ++i)
        features[i] /= length;
    return 1;
}

/* Preserve the project thresholds while avoiding division by a zero runner-up. */
int classify_spell(const float outputs[SPELLS])
{
    int best = UNRECOGNIZED;
    float peak = 0.1f, second = 0.0f, sum = 0.0f;
    for (int i = 0; i < SPELLS; ++i) {
        float value = outputs[i];
        if (!isfinite(value))
            return UNRECOGNIZED;
        sum += value;
        if (value > peak) {
            if (best != UNRECOGNIZED)
                second = peak;
            best = i;
            peak = value;
        } else if (value > 0.1f && value > second) {
            second = value;
        }
    }
    if (best == UNRECOGNIZED || peak < 1.05f * second)
        return UNRECOGNIZED;

    float mean = sum / SPELLS;
    float variance = 0.0f;
    for (int i = 0; i < SPELLS; ++i) {
        float delta = outputs[i] - mean;
        variance += delta * delta;
    }
    float deviation = sqrtf(variance / (SPELLS - 1));
    if (!isfinite(deviation) || deviation <= 0.0f || peak - mean < 1.2f * deviation)
        return UNRECOGNIZED;
    return best;
}
