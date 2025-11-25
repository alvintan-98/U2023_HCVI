//-----------------------------------------------------------------------------
//
//  Workfile:       D10RemInHandler.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/8/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    D10 system remote input handler.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/8/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if !defined(_MSC_VER)
#include <sys/select.h>
#endif
#include "D10RemInHandler.h"
#include "D10Ctrl.h"

wxThread::ExitCode D10RemInHandler::Entry()
{
	while (TestDestroy() == false) 
    {
#if !defined(_MSC_VER)
		fd_set readFds;
		FD_ZERO(&readFds);
#endif
		int asyncFd;
		// Interface::getInputSocket
		try 
        {
			asyncFd = D10Ctrl::getInstance()->getInputSocket();
		} catch (...) 
        {
			break;
		}
		if (asyncFd == CSC::Remote::InvalidSocket) 
        {
			break;
		}
#if !defined(_MSC_VER)
		FD_SET(asyncFd, &readFds);
		struct timeval tv;
		tv.tv_sec = 0;
		tv.tv_usec = 100000;
		if (::select(asyncFd + 1, &readFds, 0, 0, &tv) <= 0) 
        {
			continue;
		}
		if (FD_ISSET(asyncFd, &readFds)) 
        {
#endif
			try 
            {
				D10Ctrl::getInstance()->processInput();
			} catch (...) 
            {
				break;
			}
#if !defined(_MSC_VER)
		}
#endif
	}
	return 0;
}
