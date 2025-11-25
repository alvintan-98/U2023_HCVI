/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Contains a simple system message interface used to write message to 
 *  the OS system log facility.  
 *   For windows, the message is written to the EventLog under the name "LTXC"
 *   For linux, the message is written to the console window which also means
 *    it is recorded in the /var/log/message file.
*/
/*
Acknowledgments: Based in Xtos HandleMessage and ErrorLog interfaces.
*/

#pragma once

#include <string>

namespace LTXC 
{
	namespace Cosmos {

		class SystemMessage {
		public:
			enum Severity {
				SysLog_Error,
				SysLog_Warning,
				SysLog_Information
			};

			// <areaName:: message> are concatinated on output to the log.
			static void output(Severity severity,
							   const std::string &areaName, 
							   const std::string &message);

		private: // This class only contains static methods.
			~SystemMessage();
			SystemMessage();
			SystemMessage(const SystemMessage&);
			SystemMessage &operator=(const SystemMessage&);
		};
	}
}

