#import <AppKit/AppKit.h>
#include "engine/triple_display.h"

namespace shogo {
bool separateSpaces() { return [NSScreen screensHaveSeparateSpaces]; }

void spanPresentation(bool active)
{
    static NSApplicationPresentationOptions previous;
    static bool enabled = false;
    if (enabled == active) return;
    enabled = active;
    if (active) {
        previous = NSApp.presentationOptions;
        NSApp.presentationOptions = NSApplicationPresentationAutoHideDock | NSApplicationPresentationAutoHideMenuBar;
    } else {
        NSApp.presentationOptions = previous;
    }
}
}  // namespace shogo
