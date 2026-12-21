#pragma once
// macOS window/appearance helpers (implemented in macos.mm; only built on Apple).
#ifdef __APPLE__
struct GLFWwindow;

// Blend the native title bar into the window: dark appearance, and a title bar
// painted in the given background color instead of the default grey strip.
void macStyleWindow(GLFWwindow* win, float r, float g, float b);

// The user's accent color (System Settings > Appearance) as sRGB 0..1.
void macAccentColor(float rgb[3]);
#endif
