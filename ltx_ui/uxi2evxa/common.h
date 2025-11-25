//-----------------------------------------------------------------------------
//
// Common functions such as error handling etc.
//
//-----------------------------------------------------------------------------

#pragma once

#include <string>
#include "evxa/EVX_Types.hxx"
#include "uxi/idl/UxiIf.h"
#include "ubi/UbiManager.h"

#define throwUnsupportedError(function)                                        \
    {                                                                          \
        string error;                                                          \
                                                                               \
        error = "The following API is not supported in the current release: "; \
        error += function;                                                     \
                                                                               \
        throw runtime_error(error.c_str());                                    \
    }

class ProgramControl;
class TestheadConnection;

extern void throwIfStatusNotOk(ProgramControl* programControl);
extern void throwIfStatusNotOk(TestheadConnection* testheadConnection);

extern EVX_Filter               convertUxiToEvxa(LTXC::Uxi::DatalogFilter filter);
extern LTXC::Uxi::DatalogFilter convertEvxaToUxi(EVX_Filter filter);
extern std::string              safeString(const char* str);
extern LTXC::Uxi::TimestampData createTimestampData();
extern std::string const        BRIDGE_CLIENT_NAME;

void connectToUbi(const std::string& testerName);
UbiManager& ubiManager();
