#include "NKWindow/Core/NkWindow.h"
#include "NKEvent/NkKeyboardEvent.h"

using namespace nkentseu;

void CapturerPointeur(NkWindow& win) {
    win.ShowMouse(false);
    win.CaptureMouse(true);
    win.ClipMouseToClient(true);
}

void LibererPointeur(NkWindow& win) {
    win.ClipMouseToClient(false);
    win.CaptureMouse(false);
    win.ShowMouse(true);
}

void GererTouchesPointeur(NkWindow& win, const NkEvent* ev) {
    if (const auto* kp = ev->As<NkKeyPressEvent>()) {
        if (kp->GetKey() == NkKey::NK_ESCAPE) {
            LibererPointeur(win);
        } else if (kp->GetKey() == NkKey::NK_M) {
            CapturerPointeur(win);
        }
    }
}

void FermerProprement(NkWindow& win) {
    LibererPointeur(win);
}
