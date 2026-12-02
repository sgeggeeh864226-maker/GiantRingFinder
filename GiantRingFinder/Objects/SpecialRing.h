#ifndef GIANT_RING_FINDER_SPECIALRING_H
#define GIANT_RING_FINDER_SPECIALRING_H

#include "GameAPI/Game.h"

/* Layout copied from the matching Sonic Mania decompilation SpecialRing.h.
 * Keep the complete object/entity layouts: entity iteration depends on the
 * engine's exact entity size, so omitting trailing fields is unsafe.
 */
typedef struct {
    RSDK_OBJECT
    uint16 aniFrames;
    Hitbox hitbox;
    uint16 sfxSpecialRing;
    uint16 sfxSpecialWarp;
    uint16 modelIndex;
    uint16 sceneIndex;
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
    Matrix matTempRot;
    Matrix matTransform;
    Matrix matWorld;
    Matrix matNormal;
} EntitySpecialRing;

extern ObjectSpecialRing *SpecialRing;
void SpecialRing_State_Idle(void);

#endif
