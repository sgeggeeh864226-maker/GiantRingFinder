#include "SpecialRing.h"

/*
 * The mod loader writes the target game's SpecialRing static-variable
 * pointer into this slot when MOD_REGISTER_OBJECT_HOOK(SpecialRing) runs.
 * The object implementation itself remains in the game; this file only
 * provides the mod-side hook slot.
 */
ObjectSpecialRing *SpecialRing = NULL;
