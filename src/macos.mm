#include "macos.h"
#import <Cocoa/Cocoa.h>
#define GLFW_INCLUDE_NONE
#define GLFW_EXPOSE_NATIVE_COCOA
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

void macStyleWindow(GLFWwindow* win, float r, float g, float b) {
    NSWindow* w = glfwGetCocoaWindow(win);
    if (!w) return;
    // The UI is dark-only, so keep the title bar dark even in light mode. Set it on
    // the app so the file dialogs and menus match too.
    NSApp.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
    w.titlebarAppearsTransparent = YES;
    w.backgroundColor = [NSColor colorWithSRGBRed:r green:g blue:b alpha:1.0];
}

void macAccentColor(float rgb[3]) {
    __block NSColor* c = nil;
    // Accent colors are dynamic; resolve against the dark appearance we use.
    [[NSAppearance appearanceNamed:NSAppearanceNameDarkAqua]
        performAsCurrentDrawingAppearance:^{
            c = [NSColor.controlAccentColor colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
        }];
    if (!c) return;  // leave the caller's default
    rgb[0] = (float)c.redComponent;
    rgb[1] = (float)c.greenComponent;
    rgb[2] = (float)c.blueComponent;
}
