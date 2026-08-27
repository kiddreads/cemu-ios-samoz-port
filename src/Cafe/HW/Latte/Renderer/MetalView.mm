#if defined(__APPLE__)
// TARGET_OS_* are only defined once TargetConditionals.h is in scope. An
// undefined macro evaluates to 0, so without this BOTH the iOS and the macOS
// branch below compile to nothing -- a link error, not a compile error.
#include <TargetConditionals.h>
#endif
#include "Cafe/HW/Latte/Renderer/MetalView.h"

@implementation MetalView

#if TARGET_OS_IOS

+(Class) layerClass { return [CAMetalLayer class]; }

#elif TARGET_OS_OSX

-(BOOL) wantsUpdateLayer { return YES; }

+(Class) layerClass { return [CAMetalLayer class]; }

// copied from https://github.com/KhronosGroup/MoltenVK/blob/master/Demos/Cube/macOS/DemoViewController.m

-(CALayer*) makeBackingLayer
{
	CALayer* layer = [self.class.layerClass layer];
	CGSize viewScale = [self convertSizeToBacking: CGSizeMake(1.0, 1.0)];
	layer.contentsScale = MIN(viewScale.width, viewScale.height);
	return layer;
}

-(BOOL) layer: (CALayer *)layer shouldInheritContentsScale: (CGFloat)newScale fromWindow: (NSWindow *)window
{
	if (newScale == layer.contentsScale) { return NO; }

	layer.contentsScale = newScale;
	return YES;
}

#endif

@end
