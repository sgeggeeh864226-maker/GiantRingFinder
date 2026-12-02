#include "GameAPI/Game.h"
#include "SpecialRing.h"

#if RETRO_USE_MOD_LOADER
DLLExport bool32 LinkModLogic(EngineInfo *info, const char *id);
#endif

/*
 * Experimental overlay for Sonic Mania's SpecialRing entities.
 * This intentionally uses only the documented entity prefix and the
 * SpecialRing fields needed by this mod. It still requires a matching
 * target engine/GameAPI build before it can be considered installable.
 */

static int32 Abs32(int32 value) { return value < 0 ? -value : value; }

static void DrawArrowTip(int32 tipX, int32 tipY, int32 dx, int32 dy)
{
    int32 magnitude = MAX(Abs32(dx), Abs32(dy));
    if (magnitude < 1)
        return;

    int32 ux = (dx * 10) / magnitude;
    int32 uy = (dy * 10) / magnitude;
    int32 px = -uy / 2;
    int32 py = ux / 2;
    int32 baseX = tipX - ux;
    int32 baseY = tipY - uy;

    RSDK.DrawLine(tipX, tipY, baseX + px, baseY + py, 0xFFFF00, 0xFF, 0, true);
    RSDK.DrawLine(tipX, tipY, baseX - px, baseY - py, 0xFFFF00, 0xFF, 0, true);
    RSDK.DrawLine(baseX + px, baseY + py, baseX - px, baseY - py, 0xFFFF00, 0xFF, 0, true);
}

static StateMachine(specialRingIdleState);

static void GiantRingFinder_OnDraw(void *data)
{
    if (VOID_TO_INT(data) != DRAWGROUP_COUNT - 1 || !SpecialRing || !ScreenInfo)
        return;

    int32 screenW = ScreenInfo->size.x;
    int32 screenH = ScreenInfo->size.y;
    if (screenW < 48 || screenH < 48)
        return;

    int32 centerX = screenW / 2;
    int32 centerY = screenH / 2;
    int32 margin = 20;

    foreach_all(SpecialRing, ring)
    {
        if (!ring->active || !ring->enabled || ring->state != specialRingIdleState)
            continue;

        int32 targetX = FROM_FIXED(ring->position.x - ScreenInfo->position.x);
        int32 targetY = FROM_FIXED(ring->position.y - ScreenInfo->position.y);
        int32 dx = targetX - centerX;
        int32 dy = targetY - centerY;

        if (Abs32(dx) < 1 && Abs32(dy) < 1)
            continue;

        int32 tipX = targetX;
        int32 tipY = targetY;

        // For off-screen targets, intersect the center-to-target ray with
        // the safe screen rectangle and place the arrowhead at that edge.
        if (targetX < margin || targetX > screenW - margin ||
            targetY < margin || targetY > screenH - margin)
        {
            int32 tx = 0x7FFFFFFF;
            int32 ty = 0x7FFFFFFF;

            if (dx > 0)
                tx = ((screenW - margin - centerX) * 1024) / dx;
            else if (dx < 0)
                tx = ((margin - centerX) * 1024) / dx;

            if (dy > 0)
                ty = ((screenH - margin - centerY) * 1024) / dy;
            else if (dy < 0)
                ty = ((margin - centerY) * 1024) / dy;

            int32 t = MIN(tx, ty);
            if (t < 0)
                continue;

            tipX = centerX + (dx * t) / 1024;
            tipY = centerY + (dy * t) / 1024;
            tipX = CLAMP(tipX, margin, screenW - margin);
            tipY = CLAMP(tipY, margin, screenH - margin);
        }

        DrawArrowTip(tipX, tipY, dx, dy);
    }
}

static void InitModAPI(void)
{
    MOD_REGISTER_OBJECT_HOOK(SpecialRing);
    specialRingIdleState = Mod.GetPublicFunction(NULL, "SpecialRing_State_Idle");
    if (!specialRingIdleState)
        return;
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
