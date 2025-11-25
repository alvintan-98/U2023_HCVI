/*************************************************************************\    
* (c) Copyright 2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Command.h"

using namespace LTXC;
using namespace Cosmos;

//------------------------------------------------------------------------------
Command::Command(): ReferenceCount(0)
{
	sem_init (&CompletionSemaphore, 0, 0);
}	

Command::~Command ()
{
	sem_destroy (&CompletionSemaphore);
}

void Command::Completed () 
{
	sem_post (&CompletionSemaphore);
}

void Command::WaitForCompletion ()
{
	sem_wait (&CompletionSemaphore);
}    	
//------------------------------------------------------------------------------

