/*************************************************************************\
* (c) Copyright 2022, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#ifndef _CURI_LOGGING_HEADER_INCLUDED_
#define _CURI_LOGGING_HEADER_INCLUDED_
#include "cmos_curi_logging_base.h"

namespace curi {
    class Logger : public LoggerBase {
    public:
#if (defined(WIN32))
        Logger(const bool, const std::string &header="") {};
        void log(Tokens) {};
        void disable() {};
        void enable() {};
#else //Linux
        Logger(const bool enable, const std::string &header="");
        void log(Tokens);
        void disable();
        void enable();

    private:
        Logger(const Logger &);
        Logger &operator=(const Logger &);
#endif
    };
}

#endif //_CURI_LOGGING_HEADER_INCLUDED_
