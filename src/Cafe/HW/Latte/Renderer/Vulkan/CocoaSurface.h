#pragma once

#if defined(__APPLE__)
// TARGET_OS_* are only defined once TargetConditionals.h is in scope. An
// undefined macro evaluates to 0, so without this BOTH the iOS and the macOS
// branch below compile to nothing -- a link error, not a compile error.
#include <TargetConditionals.h>
#endif

#if TARGET_OS_IOS || TARGET_OS_OSX

#include <vulkan/vulkan.h>

VkSurfaceKHR CreateCocoaSurface(VkInstance instance, void* handle);

#endif
