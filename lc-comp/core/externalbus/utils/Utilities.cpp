/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "Utilities.h"
#include <time.h>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <unistd.h>
#include <pwd.h>

using namespace LTXC::ExtItf;
std::string utilities::getTimeStamp() {
    struct timespec tsp;
    clock_gettime(CLOCK_REALTIME, &tsp);

    char tbuffer[80];
    struct tm *timeinfo = localtime(&tsp.tv_sec);
    strftime(tbuffer, 80, "%Y/%m/%d %k:%M:%S", timeinfo);
    std::stringstream sbuffer;
    sbuffer << tbuffer << "." << std::setw(9) << std::setfill('0') << tsp.tv_nsec;

    return sbuffer.str();
}

std::string utilities::getUserName() {
    const int BufLen = 1024*10;
    char buffer[BufLen];
    struct passwd pwd;
    struct passwd *result = NULL;

    getpwuid_r(getuid(), &pwd, buffer, BufLen, &result);
    if (result)
        return result->pw_name;

    return "unknown";
}
