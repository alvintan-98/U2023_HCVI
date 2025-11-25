/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RFNH_LOG_H
#define RFNH_LOG_H

#include <string>

void setLogFileName(std::string logName);
void logStatus( const char *format, ...);
void incLogTestCount(void);
void turnLogOff(void);
void turnLogOn(void);
bool isLogOn(void);
void turnDataviewerOff(void);
void turnDataviewerOn(void);
bool isDataviewerOn(void);
void turnIOLogOn(void);
void turnIOLogOff(void);

#endif
