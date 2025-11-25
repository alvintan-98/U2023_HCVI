/*************************************************************************\
* (c) Copyright 2022, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#ifndef _CURI_LOGGING_BASE_H_
#define _CURI_LOGGING_BASE_H_ 1

#include <vector>
#include <string>

namespace curi {
    typedef std::vector<std::string> Tokens;
    /* Empty no-op logger class.
     * You don't want to create one of these; instead, see \ref curi::Logger
    */
    class LoggerBase {
    public:
        virtual ~LoggerBase() {};
        virtual void log(Tokens) {};
        virtual void disable() {};
        virtual void enable() {};

        static LoggerBase &nullLogger()
        {
            static LoggerBase base;
            return base;
        }

    protected:
        LoggerBase() {};
    private:
        LoggerBase(const LoggerBase &);
        LoggerBase &operator=(const LoggerBase &);
    };
}
#endif
