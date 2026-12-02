#ifndef GIANT_RING_FINDER_SPECIALRING_H
#define GIANT_RING_FINDER_SPECIALRING_H

#include "GameAPI/Game.h"

typedef struct {
    RSDK_OBJECT
} ObjectSpecialRing;

typedef struct {
    RSDK_ENTITY
    StateMachine(state);
    int32 id;
    int32 planeFilter;
    int32 warpTimer;
    int32 sparkleRadius;
    Animator warpAnimator;
    int32 angleZ;
    int32 angleY;
    bool32 enabled;
} EntitySpecialRing;

extern ObjectSpecialRing *SpecialRing;
void SpecialRing_State_Idle(void);

#endif
