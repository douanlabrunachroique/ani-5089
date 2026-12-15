#include "NKFileSystem/NkPath.h"
#include "NKRenderer/NkRenderer.h"
#include "NKLogger/NkLog.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

NkTextureHandle ChargerTexturePartout(NkRenderer* renderer) {
    NkString resolved = NkPath::LocateResource("murs/beton.png");
    if (resolved.Empty()) {
        logger.Errorf("Ressource introuvable : murs/beton.png\n");
        return {};
    }
    return renderer->GetTextures()->Load(resolved.CStr());
}
