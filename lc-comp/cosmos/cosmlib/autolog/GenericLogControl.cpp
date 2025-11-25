/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "GenericLogControl.h" // Assure can build standalone
#include "cosmlib/time/TimeLogger.h"
#include "cosmlib/autolog/AutoLog.h"

using namespace LTXC;
using Cosmos::GenericLogControl;

//----------------------------------------------------------------------------------------------------------
bool GenericLogControl::autoLogIsActivated()
{
    return AutoLog::isActivated();
}

bool GenericLogControl::autoLogIsEnabled(int emsk)
{
    return AutoLog::isEnabled(emsk);
}

void GenericLogControl::autoLogEnable(int emsk)
{
    AutoLog::enableTraceLevel(AutoLog::Any, emsk);
}

void GenericLogControl::autoLogDisable(int emsk)
{
    AutoLog::enableTraceLevel(AutoLog::AlogNone, emsk);
}

void GenericLogControl::autoLogMark(const std::string &mark)
{
    AutoLog logger(AutoLog::Any);
    if (logger) logger<<mark<<std::endl;
}

//----------------------------------------------------------------------------------------------------------
bool GenericLogControl::timeLogIsEnabled()
{
    return TimeLogger::isEnabled();
}

void GenericLogControl::timeLogEnable(bool doClear)
{
    TimeLogger::enable(doClear);
}

void GenericLogControl::timeLogDisable()
{
    TimeLogger::disable();
}

void GenericLogControl::timeLogDumpActivity(std::ostream &ost)
{
    TimeLogger::dumpActivity(ost);
}

//----------------------------------------------------------------------------------------------------------
