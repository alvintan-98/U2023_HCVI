// Fudge for CMicroTimer, hopefully this works....
// Did not work, goto main version and try to fudge later.
#define CURI_PLATFORM_USE_WINDOWS_H
#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>

#include "asl_headers.h"

#ifdef _DEBUG
// #define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


class CMicroTimer {
private:
	cmos_PrecisionTimer m_timer;

public:
	CMicroTimer() {	sendToDebugStream("CMicroTimer::CMicroTimer()", FUNCTION_TRACE);
}
	BOOL Start(void) {
	sendToDebugStream("BOOL CMicroTimer::Start(void)", FUNCTION_TRACE);
		m_timer.start();
		return TRUE;
	}

	DWORD GetElapsedTime (void) {
	sendToDebugStream("DWORD CMicroTimer::GetElapsedTime(void)", FUNCTION_TRACE);
		m_timer.mark();
		const _TIMEVAL_& mTime = m_timer.getDiffTime();
		DWORD elapsed = (mTime.tv_sec * 10000) + mTime.tv_usec;
		return elapsed;
	}

private:
	// These are not used, but kept to insure compatibitly.
    LARGE_INTEGER StartTime;
    LARGE_INTEGER Frequency;
};



// This we create without the full class def, interesting.
CMicroTimer		handlerTimer;

