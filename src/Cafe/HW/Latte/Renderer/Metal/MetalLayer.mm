#if defined(__APPLE__)
// TARGET_OS_* are only defined once TargetConditionals.h is in scope. An
// undefined macro evaluates to 0, so without this BOTH the iOS and the macOS
// branch below compile to nothing -- a link error, not a compile error.
#include <TargetConditionals.h>
#endif
#include "Cafe/HW/Latte/Renderer/Metal/MetalLayer.h"

#include "Cafe/HW/Latte/Renderer/MetalView.h"

#if TARGET_OS_IOS

void* CreateMetalLayer(void* handle, float& scaleX, float& scaleY)
{
	UIView* view = (UIView*)handle;

	MetalView* childView = [[MetalView alloc] initWithFrame:view.bounds];
	childView.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
	childView.contentScaleFactor = UIScreen.mainScreen.nativeScale;

	[view addSubview:childView];
	[childView release];

	scaleX = (float)childView.contentScaleFactor;
	scaleY = (float)childView.contentScaleFactor;

	return childView.layer;
}

#elif TARGET_OS_OSX

void* CreateMetalLayer(void* handle, float& scaleX, float& scaleY)
{
	NSView* view = (NSView*)handle;

	MetalView* childView = [[MetalView alloc] initWithFrame:view.bounds];
	childView.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
	childView.wantsLayer = YES;

	[view addSubview:childView];

	const NSRect points = [childView frame];
    const NSRect pixels = [childView convertRectToBacking:points];

	scaleX = (float)(pixels.size.width / points.size.width);
    scaleY = (float)(pixels.size.height / points.size.height);

	return childView.layer;
}

#endif
