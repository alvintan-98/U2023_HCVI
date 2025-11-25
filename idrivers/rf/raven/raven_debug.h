// unison
#include "UnisonIncludeDiag.h"
#include <string>

// raven

namespace UTL
{
#define RAVEN_DEBUG(...) RAVEN_DEBUG_IMPL(__FILE__, __LINE__, __VA_ARGS__)
#define RAVEN_LOG(...) RAVEN_LOG_IMPL(__FILE__, __LINE__, __VA_ARGS__)

#ifdef RAVENDEBUG
	RF_DEBUG RAVENDebug = RF_DEBUG_OFF;
	bool RAVENDebugActive = false;
#else
	extern RF_DEBUG RAVENDebug;
	extern bool RAVENDebugActive;
#endif

   void RAVEN_DEBUG_IMPL(const char* file, int line, const char* format, ...);

   void RAVEN_DEBUG_IMPL(const char* file, int line, RF_DEBUG flag, const char* format, ...);

   void RAVEN_LOG_IMPL(const char* file, int line, const char *format, ...);
   
}