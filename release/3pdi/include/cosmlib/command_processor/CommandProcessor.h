/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once



#include <queue>
#include <semaphore.h>
#include <pthread.h>
#include "Command.h"

namespace LTXC { namespace Cosmos {

// Command Processor

class CommandProcessor
{
	// Processing thread
    pthread_t ProcessingThreadID;
    
    // FIFO size:
    int FIFOSize;
    
    // Command FIFO:
    std::vector<Command::Pointer<Command> > FIFO;
    
    // FIFO top pointer:
    int FIFOTopPointer;

    // FIFO bottom pointer:
    int FIFOBottomPointer;

    // FIFO not empty semaphore:
    sem_t FIFONotEmptySemaphore;    

    // FIFO not full semaphore:
    sem_t FIFONotFullSemaphore;    

	// Mutex to arbitrate the Command FIFO access:
    pthread_mutex_t FIFOMutex;
    
    // Command loop exit flag. Setting it will exit the loop upon the next command.
    bool ExitFlag;

	// Command processing loop
 
	void CommandLoop (); 
 
	// Command processing thread function.
    static void* ProcessingThread (void* command_processor);

public:
	// Constructor. 

	CommandProcessor (int fifo_size = 256);

	// Destructor. 

    ~CommandProcessor () noexcept(false);
    
    // Queue a new command on the FIFO
	void QueueCommand (Command::Pointer<Command> command_ptr);
};

}} // namespace
