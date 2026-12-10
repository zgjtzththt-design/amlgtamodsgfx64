// GraphicsMod - GTA SA (Android) graphics tweaks via AML (Android Mod Loader)
// Build: ndk-build  ->  libGraphicsMod.so  ->  put in the game's AML mods folder
//
// NOTE: requires the official AML headers (amlmod.h, logger.h, config.h)
// in jni/include/mod/ from https://github.com/RusJJ/AndroidModLoader

#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>

MYMOD(net.graphicsmod.gtasa, GraphicsMod, 1.0, YourName)
NEEDGAME(com.rockstargames.gtasa)
BEGIN_DEPLIST()
END_DEPLIST()

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
static uintptr_t pGTASA = 0;   // base address of libGTASA.so
static void*     hGTASA = nullptr; // handle of libGTASA.so

static ConfigEntry* cfgFarClipMul = nullptr;
static ConfigEntry* cfgMinFarClip = nullptr;
static ConfigEntry* cfgMaxFarClip = nullptr;

struct RwCamera; // opaque RenderWare camera

// ---------------------------------------------------------------------------
// Hook: RwCameraSetFarClipPlane(camera, distance)
// Multiplies the draw distance by the value set in the .ini file.
// ---------------------------------------------------------------------------
DECL_HOOK(void*, RwCameraSetFarClipPlane, RwCamera* cam, float dist)
{
    float mul = cfgFarClipMul->GetFloat();
    float out = dist * mul;

    float mn = cfgMinFarClip->GetFloat();
    float mx = cfgMaxFarClip->GetFloat();
    if (out < mn) out = mn;
    if (out > mx) out = mx;

    return RwCameraSetFarClipPlane(cam, out); // call the original function
}

// ---------------------------------------------------------------------------
// Mod entry points
// ---------------------------------------------------------------------------
ON_MOD_PRELOAD()
{
    logger->SetTag("GraphicsMod");

    // Settings file is created automatically:
    //   Android/data/com.rockstargames.gtasa/configs/GraphicsMod.ini
    cfgFarClipMul = cfg->Bind("FarClipMultiplier", 1.5f, "Graphics");
    cfgMinFarClip = cfg->Bind("MinFarClip",        50.0f, "Graphics");
    cfgMaxFarClip = cfg->Bind("MaxFarClip",      1500.0f, "Graphics");
    cfg->Save();

    pGTASA = aml->GetLib("libGTASA.so");
    hGTASA = aml->GetLibHandle("libGTASA.so");

    if (!pGTASA || !hGTASA)
    {
        logger->Error("libGTASA.so not found - mod disabled");
        return;
    }

    uintptr_t sym = (uintptr_t)aml->GetSym(hGTASA, "RwCameraSetFarClipPlane");
    if (sym)
    {
        HOOK(RwCameraSetFarClipPlane, (void*)sym);
        logger->Info("Draw distance hook installed (x%.2f)", cfgFarClipMul->GetFloat());
    }
    else
    {
        logger->Error("Symbol RwCameraSetFarClipPlane not found in this game version");
    }
}
