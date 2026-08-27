# iOS Port Charter -- read this before touching a single line

Every agent working this tree has the SAME core goal and the SAME rules.
Only the assigned file list differs. If your change conflicts with anything
below, the charter wins.

## Core goal

**This file must compile and run correctly on arm64-iOS.**
Every macOS-only construct becomes a *working* iOS one -- not stubbed out,
not `#ifdef`-ed into nothing, not left to crash at runtime. Behaviour on an
iPad must match what the macOS path did.

"It compiles" is not done. "It does the same thing on iOS" is done.

## Hard rules -- non-negotiable, these were paid for with real device crashes

1. **`depth24Stencil8PixelFormatSupported` is macOS-only.** Calling it on
   iOS throws `unrecognized selector sent to AGXA12XDevice`. Confirmed live
   crash. On iOS, treat D24S8 as unsupported and use
   `MTLPixelFormatDepth32Float_Stencil8`.
2. **`MTL::CopyAllDevices()` is macOS-only.** Same crash class, in the
   renderer constructor. On iOS use `MTLCreateSystemDefaultDevice()`.
3. **`system()` does not exist on iOS.** Any `executeCommand()`-style shell
   out must be replaced with an in-process equivalent or removed at the
   call site, not left to link-fail.
4. **No double-release in Metal layer handles.** A retained CAMetalLayer
   released twice is a deterministic boot crash. Retain/release must balance
   exactly once.
5. **`m_positionInvariance` stays initialised**, and is resolved in
   `Initialize()` on the GPU thread -- *never* in the constructor. On iOS the
   renderer is built the instant a UIView exists, long before the title
   loads, so a constructor-time read always sees title id 0, always falls
   through to default, and is always false. That silently breaks geometry in
   Breath of the Wild, Mario Kart 8, Bayonetta, Star Fox Zero -- with no
   error in the log.

## Conversion rules

- **UIKit replaces AppKit.** `NSView` -> `UIView`. `NSRect` -> `CGRect`.
  `NSViewWidthSizable|NSViewHeightSizable` -> `UIViewAutoresizingFlexibleWidth|
  UIViewAutoresizingFlexibleHeight`. `wantsLayer` has no iOS equivalent --
  a `UIView` always has a layer; use `+layerClass` returning `CAMetalLayer`.
  `convertRectToBacking:` -> multiply by `view.contentScaleFactor`
  (set it from `UIScreen.mainScreen.nativeScale`).
- **`#import <Cocoa/Cocoa.h>` -> `#import <UIKit/UIKit.h>`.**
- **Gate, never delete.** Use `#if TARGET_OS_IOS` / `#elif TARGET_OS_OSX`.
  The macOS path must keep working. Do not remove the Mac branch to make
  the iOS one simpler -- this is a fork that should still build on desktop.
- **Prefer `TARGET_OS_IOS` over `BOOST_OS_MACOS`** for Apple-platform splits.
  `BOOST_OS_MACOS` is true on iOS in some boost versions -- that exact
  mis-gate is what broke a previous core build.
- Never `#ifdef` a function body away and leave callers referencing it.
  If a symbol must exist on iOS, give it a real iOS implementation.

## Scope discipline

- **Touch only your assigned files.** Other agents own the rest of this
  tree at the same moment. Editing a file you were not assigned hands back
  a merge that compiles as neither fix.
- **Do not run any `git` command.** No add, no commit, no checkout, no
  stash. Edits to the working tree only. Commits are made centrally.
- Do not reformat, re-indent, or "tidy" code you are not converting. The
  diff should be readable as a port, not a rewrite.
- If a file turns out to need no iOS change, say so and change nothing.
  A file left correctly alone is a valid result.

## Report back

Return, in plain text:
- each construct you converted, file:line, macOS form -> iOS form
- anything you found that is macOS-only but you could NOT safely convert,
  and why
- anything in another agent's file that your change depends on
