#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKRenderer/NkRenderer.h"
#include "NKLogger/NkLog.h"

using namespace nkentseu;

int main() {
    const NkGraphicsApi apis[2] = {
        NkGraphicsApi::NK_GFX_API_OPENGL,
        NkGraphicsApi::NK_GFX_API_SOFTWARE
    };

    for (NkGraphicsApi api : apis) {
        NkDeviceInitInfo info{};
        info.api = api;
        auto* dev = NkDeviceFactory::CreateForApi(api, info);
        if (!dev) {
            logger.Infof("Interface %s refusee\n", NkGraphicsApiName(api));
            continue;
        }
        logger.Infof("Interface active : %s\n", NkGraphicsApiName(api));
    }
    return 0;
}
