#if defined(__APPLE__)
// TARGET_OS_* are only defined once TargetConditionals.h is in scope. An
// undefined macro evaluates to 0, so without this BOTH the iOS and the macOS
// branch below compile to nothing -- a link error, not a compile error.
#include <TargetConditionals.h>
#endif
#include "Cemu/Logging/CemuLogging.h"
#include <SDL2/SDL.h>

#if TARGET_OS_IOS
#if __OBJC__
#import <UIKit/UIKit.h>
#endif
#endif

class ScreenSaver
{
public:
  static void SetInhibit(bool inhibit)
  {
#if TARGET_OS_OSX
	  // temporary workaround because feature crashes on macOS
	  return;
#elif TARGET_OS_IOS
	  // On iOS, use UIApplication.idleTimerDisabled to inhibit sleep
	  #if __OBJC__
	  dispatch_async(dispatch_get_main_queue(), ^{
	    [[UIApplication sharedApplication] setIdleTimerDisabled:inhibit];
	  });
	  #else
	  cemuLog_log(LogType::Force, "ScreenSaver requires Objective-C++ compilation on iOS");
	  #endif
#else
    // Initialize video subsystem if necessary
    if (SDL_WasInit(SDL_INIT_VIDEO) == 0)
    {
      int initErr = SDL_InitSubSystem(SDL_INIT_VIDEO);
      if (initErr)
      {
        cemuLog_log(LogType::Force, "Could not disable screen saver (SDL video subsystem initialization error)");
      }
    }
    // Toggle SDL's screen saver inhibition
    if (inhibit)
    {
      SDL_DisableScreenSaver();
      if (SDL_IsScreenSaverEnabled() == SDL_TRUE)
      {
        cemuLog_log(LogType::Force, "Could not verify if screen saver was disabled (`SDL_IsScreenSaverEnabled()` returned SDL_TRUE)");
      }
    }
    else
    {
      SDL_EnableScreenSaver();
      if (SDL_IsScreenSaverEnabled() == SDL_FALSE)
      {
        cemuLog_log(LogType::Force, "Could not verify if screen saver was re-enabled (`SDL_IsScreenSaverEnabled()` returned SDL_FALSE)");
      }
    }
#endif
  };
};
