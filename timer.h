#pragma once

typedef struct Timer 
{
    float length, time;
    bool timeout;
} Timer;

void timer_Init(Timer *timer, float length)
{
    timer->length = length;
    timer->time = 0;
    timer->timeout = false;
}

void timer_Step(Timer *timer, float deltaTime)
{
    timer->time += deltaTime;
    if(timer->time >= timer->length)
    {
        timer->time -= timer->length;
    }
}

bool timer_IsTimeout(Timer *timer) 
{
    return timer->timeout;
}

float timer_GetTime(Timer *timer)
{
    return timer->time;
}

float timer_GetLength(Timer *timer)
{
    return timer->length;
}

void timer_Reset(Timer *timer)
{
    timer->time = 0;
}