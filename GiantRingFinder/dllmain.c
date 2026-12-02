#include "Objects/All.h"

ObjectSpecialRing *SpecialRing;
ObjectPlayer *Player;

#if RETRO_USE_MOD_LOADER
DLLExport bool32 LinkModLogic(EngineInfo *info, const char *id);
#endif

/*
 * Experimental first implementation.
 *
 * The official Mania decompilation uses SpecialRing (not Ring) for Giant
 * Rings. The callback enumerates all SpecialRing entities and draws a small
 * yellow pointer for each enabled ring that is still in its idle state.
 *
 * IMPORTANT: this source has not yet been compiled against the user's
 * Android engine. ScreenInfo coordinate assumptions and the exact Android
 * GameAPI revision must be verified before treating this as a working mod.
 */

static int32 AbsI32(int32 value) { return value < 0 ? -value : value; }

static void DrawArrow(int32 x, int32 y, int32 dx, int32 dy)
{
    // Use the dominant axis to keep the direction vector in a small range.
    int32 scale = MAX(AbsI32(dx), AbsI32(dy));
    if (scale < 1)
        return;

    dx = (dx * 10) / scale;
    dy = (dy * 10) / scale;

    // Perpendicular vector for the two rear corners.
    int32 px = -dy / 2;
    int32 py = dx / 2;

    int32 tipX = x + dx;
    int32 tipY = y + dy;
    int32 baseX = x - dx / 2;
    int32 baseY = y - dy / 2;

    // Bright yellow outline; screenRelative=true uses screen coordinates.
    RSDK.DrawLine(tipX, tipY, baseX + px, baseY + py, 0xFFFF00, 0xFF, INK_NONE, true);
    RSDK.DrawLine(tipX, tipY, baseX - px, baseY - py, 0xFFFF00, 0xFF, INK_NONE, true);
    RSDK.DrawLine(baseX + px, baseY + py, baseX - px, baseY - py, 0xFFFF00, 0xFF, INK_NONE, true);
}

static void GiantRingFinder_OnDraw(void *data)
{
    int32 group = VOID_TO_INT(data);
    if (group != DRAWGROUP_COUNT - 1 || !SpecialRing || !Player)
        return;

    EntityPlayer *player = RSDK_GET_ENTITY(SLOT_PLAYER1, Player);
    if (!player || player->classID != Player->classID)
        return;

    int32 screenW = ScreenInfo->size.x;
    int32 screenH = ScreenInfo->size.y;
    if (screenW <= 0 || screenH <= 0)
        return;

    // ScreenInfo->position is the camera origin in world fixed-point units.
    int32 playerX = (player->position.x - ScreenInfo->position.x) >> 16;
    int32 playerY = (player->position.y - ScreenInfo->position.y) >> 16;
    int32 centerX = screenW / 2;
    int32 centerY = screenH / 2;

    foreach_all(SpecialRing, ring)
    {
        if (!ring->enabled || ring->state != SpecialRing_State_Idle)
            continue;

        int32 targetX = (ring->position.x - ScreenInfo->position.x) >> 16;
        int32 targetY = (ring->position.y - ScreenInfo->position.y) >> 16;

        int32 dx = targetX - playerX;
        int32 dy = targetY - playerY;

        // Put the pointer just above a visible ring; otherwise clamp it to
        // the screen margin while preserving the target direction.
        int32 arrowX = targetX;
        int32 arrowY = targetY - 24;
        if (targetX < 12 || targetX > screenW - 12 ||
            targetY < 12 || targetY > screenH - 12)
        {
            int32 margin = 18;
            int32 scaleX = AbsI32(dx) ? ((screenW / 2 - margin) * 1024) / AbsI32(dx) : 0x7FFFFFFF;
            int32 scaleY = AbsI32(dy) ? ((screenH / 2 - margin) * 1024) / AbsI32(dy) : 0x7FFFFFFF;
            int32 scale = MIN(scaleX, scaleY);
            arrowX = CLAMP(centerX + (dx * scale) / 1024, margin, screenW - margin);
            arrowY = CLAMP(centerY + (dy * scale) / 1024, margin, screenH - margin);
        }

        DrawArrow(arrowX, arrowY, dx, dy);
    }
}

static void InitModAPI(void)
{
    MOD_REGISTER_OBJECT_HOOK(SpecialRing);
    MOD_REGISTER_OBJECT_HOOK(Player);
    Mod.AddModCallback(MODCB_ONDRAW, GiantRingFinder_OnDraw);
}

#if RETRO_USE_MOD_LOADER
bool32 LinkModLogic(EngineInfo *info, const char *id)
{
#if MANIA_USE_PLUS
    LinkGameLogicDLL(info);
#else
    LinkGameLogicDLL(*info);
#endif
    globals = Mod.GetGlobals();
    modID = id;
    InitModAPI();
    return true;
}
#endif
