#ifndef  __SYSTEM1_H__
#define  __SYSTEM1_H__

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_SIZE_TARGET 5
#define DEADBAND        10

typedef struct {
    uint16_t* pValue;
    uint8_t head;
    uint8_t tail;
    uint8_t size_target;
    uint8_t length;
}target_run_t;

void target_init(target_run_t* target, uint16_t* pData, uint8_t sizeTarget)
{
    target->pValue = pData;
    target->head = 0;
    target->tail = 0;
    target->size_target = sizeTarget;
    target->length = 0;
}

void target_UpdateDistance(target_run_t* target, uint16_t distance)
{
    uint8_t index = 0;
    for (uint8_t i = 0; i < target->length; i++)
    {
        index = (target->head + i) % (target->size_target);
        target->pValue[index] = target->pValue[index] - distance;
    }
    
}

void target_Add(target_run_t* target, uint16_t value)
{
    // check full
    if(target->length == target->size_target)
    {
        return;
    }

    target->pValue[target->head] = value;
    target->head = target->head + 1;
    if(target->head >= target->size_target)
    {
        target->head = 0;
    }

    target->length = target->length + 1;
    if(target->length >= target->size_target)
    {
        target->length = target->size_target;
    }
}

void target_ClearOne(target_run_t* target)
{
    target->pValue[target->tail] = 0;
    target->tail = target->tail + 1;
    if(target->tail >= target->size_target)
    {
        target->tail = 0;
    }

    if(target->length != 0)
    {
        target->length = target->length - 1;
    }
}

bool target_CheckGoal(target_run_t* target)
{
    // check empty
    if(target->length == 0)
    {
        return false;
    }

    if(target->pValue[target->tail] <=  DEADBAND)
    {
        return true;
    }
    return false;
}

#endif /* __SYSTEM1_H__ */
