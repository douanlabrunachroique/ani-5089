// exo8 : Un panneau qu'on lit vraiment
// Panneau ancré au monde, <= 100 caractères, hauteur de lettre calculée : distance / 57.
// Captures de l'œil gauche à 75 cm (a_75cm.png), 150 cm (a_150cm.png) et 300 cm (a_300cm.png).

#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKMath/NkFunctions.h"
#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Tools/Render2D/NkRender2D.h"
#include "NKXR/NKXR.h"

#include <string>

using namespace nkentseu;
using namespace nkentseu::renderer;
namespace nkxr = nkentseu::xr;

namespace {

constexpr float32 kProche = 0.05f;
constexpr float32 kDistanceReferenceMm = 750.f;
// Règle du chapitre : hauteur de lettre = distance / 57 (soit ~13.16 mm à 750 mm)
constexpr float32 kHauteurLettreMm = kDistanceReferenceMm / 57.f;
constexpr float32 kHauteurLettreM = kHauteurLettreMm / 1000.f;

struct Panneau {
    float32 x, y, l, h;
};

NkVec3f VersOeil(const nkxr::NkXrView &vue, const NkVec3f &monde) {
    return vue.orientation.Conjugate() * (monde - vue.position);
}

NkVec2f Projeter(const nkxr::NkXrView &vue, const Panneau &p, const NkVec3f &local) {
    const float32 tx = local.x / -local.z;
    const float32 ty = local.y / -local.z;
    const float32 gauche = math::NkTan(vue.fov.angleLeft), droite = math::NkTan(vue.fov.angleRight);
    const float32 haut = math::NkTan(vue.fov.angleUp), bas = math::NkTan(vue.fov.angleDown);
    const float32 u = (tx - gauche) / (droite - gauche);
    const float32 v = (haut - ty) / (haut - bas);
    return { p.x + u * p.l, p.y + v * p.h };
}

void DessinerPanneauMonde(NkRender2D *r2d, const nkxr::NkXrView &vue, const Panneau &p,
                          float32 distM, float32 hauteurLettreM) {
    r2d->FillRect({ p.x, p.y, p.l, p.h }, { 0.06f, 0.07f, 0.10f, 1.f });

    // Panneau ancré au monde à z = -distM, centré à y = 1.60 m (<= 100 caractères)
    const float32 largeurM = 0.55f;
    const float32 hauteurM = 0.28f;
    const float32 cx = 0.f, cy = 1.60f, cz = -distM;

    NkVec3f coins[4] = {
        { cx - largeurM * 0.5f, cy + hauteurM * 0.5f, cz },
        { cx + largeurM * 0.5f, cy + hauteurM * 0.5f, cz },
        { cx + largeurM * 0.5f, cy - hauteurM * 0.5f, cz },
        { cx - largeurM * 0.5f, cy - hauteurM * 0.5f, cz },
    };

    NkVec2f ec[4];
    for (int i = 0; i < 4; ++i) {
        NkVec3f loc = VersOeil(vue, coins[i]);
        if (loc.z > -kProche) return;
        ec[i] = Projeter(vue, p, loc);
    }

    r2d->FillRect({ ec[0].x, ec[0].y, ec[1].x - ec[0].x, ec[2].y - ec[0].y }, { 0.12f, 0.16f, 0.24f, 1.f });
    for (int i = 0; i < 4; ++i) {
        r2d->DrawLine(ec[i], ec[(i + 1) % 4], { 0.35f, 0.65f, 0.95f, 1.f }, 2.f);
    }

    NkVec3f hautLettre = VersOeil(vue, { cx, cy + hauteurLettreM, cz });
    NkVec3f basLettre = VersOeil(vue, { cx, cy, cz });
    float32 pxLettre = Projeter(vue, p, basLettre).y - Projeter(vue, p, hautLettre).y;
    if (pxLettre < 1.f) pxLettre = 1.f;

    const float32 margeX = (ec[1].x - ec[0].x) * 0.08f;
    const float32 x0 = ec[0].x + margeX;
    const float32 x1 = ec[1].x - margeX;
    const float32 yStart = ec[0].y + (ec[2].y - ec[0].y) * 0.25f;
    for (int ligne = 0; ligne < 3; ++ligne) {
        float32 yL = yStart + ligne * pxLettre * 1.8f;
        if (yL + pxLettre < ec[2].y) {
            r2d->DrawLine({ x0, yL }, { x1 - ligne * 12.f, yL }, { 0.95f, 0.97f, 1.0f, 1.f }, pxLettre * 0.35f);
        }
    }
}

} // namespace

int nkmain(const NkEntryState &state) {
    float32 distM = 0.75f;
    const char *sortie = "a_75cm.png";
    for (int32 i = 1; i + 1 < state.argc; ++i) {
        if (std::string(state.argv[i]) == "--dist") distM = (float32)std::atof(state.argv[i + 1]);
        else if (std::string(state.argv[i]) == "--out") sortie = state.argv[i + 1];
    }

    NkWindowConfig cfg;
    cfg.title = "exo8 - Panneau";
    cfg.width = 1280;
    cfg.height = 720;
    NkWindow fenetre;
    if (!fenetre.Create(cfg)) return 1;

    NkDeviceInitInfo devInfo;
    devInfo.api = NkGraphicsApi::NK_API_OPENGL;
    devInfo.surface = fenetre.GetSurfaceDesc();
    NkIDevice *device = NkDeviceFactory::Create(devInfo);
    if (!device) return 1;

    NkRendererConfig rcfg;
    rcfg.device = device;
    rcfg.width = 1280;
    rcfg.height = 720;
    NkRenderer renderer;
    if (!renderer.Initialize(rcfg)) return 1;

    nkxr::NkXrConfig xrcfg;
    xrcfg.backend = nkxr::NkXrBackend::NK_XR_SIMULATOR;
    nkxr::NkXrSystem xr;
    if (!xr.Initialize(xrcfg)) return 1;

    NkRender2D *r2d = renderer.GetRender2D();
    for (int frame = 0; frame < 3; ++frame) {
        xr.WaitFrame();
        xr.BeginFrame();
        auto views = xr.LocateViews();

        NkICommandBuffer *cmd = device->CreateCommandBuffer();
        cmd->Begin();
        renderer.BeginFrame(cmd);
        if (!views.empty()) {
            // Capture de l'œil gauche uniquement
            DessinerPanneauMonde(r2d, views[0], { 0.f, 0.f, 1280.f, 720.f }, distM, kHauteurLettreM);
        }
        renderer.EndFrame(cmd);
        cmd->End();
        device->Submit(cmd);
        device->Present();
        xr.EndFrame();

        if (frame == 2) renderer.CaptureScreenshot(sortie);
    }

    xr.Shutdown();
    renderer.Shutdown();
    NkDeviceFactory::Destroy(device);
    fenetre.Destroy();
    return 0;
}
