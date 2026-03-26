#pragma once

#include "timer.h"

typedef struct Animation
{
    Timer timer;
    int frameCount;
} Animation;

void animation_InitNULL(Animation *anim)
{
    timer_Init(&anim->timer, 0);
    anim->frameCount = 0;
}

void animation_Init(Animation *anim, int frameCount, float length)
{
    timer_Init(&anim->timer, length);
    anim->frameCount = frameCount;
}

float animation_GetLength(Animation *anim)
{
    return anim->timer.length;
}

int animation_CurrentFrame(Animation *anim)
{
    return (int)(timer_GetTime(&anim->timer) / timer_GetLength(&anim->timer) * anim->frameCount);
}

void animation_Step(Animation *anim, float deltaTime)
{
    timer_Step(&anim->timer, deltaTime);
}