/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SystemMessage.h" // Assure can compile standalone
#include <syslog.h>

using namespace LTXC;
using Cosmos::SystemMessage;

void SystemMessage::output(Severity severity, const std::string &areaName, const std::string &message)
{
	int type;
	switch (severity) {
	case SysLog_Error       : type = LOG_ERR;     break;
	case SysLog_Warning     : type = LOG_WARNING; break;
	default:                  type = LOG_INFO;    break;
	}

	// Construct the full message to put into the event log by prepending the
	// message with the category which was specified in the constructor.
	std::string fullmsg("LTXC:");
	fullmsg += areaName;
	fullmsg += ": ";
	fullmsg += message;

	// Finally send the message to the SysLog.
	syslog(type, fullmsg.c_str());
}
