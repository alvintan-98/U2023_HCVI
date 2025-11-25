#ifndef _FAPROC_HEADER_INCLUDED_

// The headers are getting a mess, too many are included here,
// need to review once the tester access is up and running, then
// slim down the cex requirements, which, after all is to split
// off into it's own library.

#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <curi_utils_thread.h>
#include <curi_utils_stack.h>
#include <evxa/EVXA.hxx>
#include <evxa/EVX_Types.hxx>
#include <cmos_curi_types.h>
#include "testerAccess.h"
#include <cmos_curi_interface.h>
#include "curiRobotIF.h"
#include "userApi.h"

bool getEnvVar(const std::string& token, std::string& value);
const char* getBuildDate(void);
const char* getBuiltAs(void);
const char* getBuildHost(void);
const char* getBuildOS(void);

// Defining this here for the moment, will change later.

#define _FAPROC_HEADER_INCLUDED_
#endif // _FAPROC_HEADER_INCLUDED_

