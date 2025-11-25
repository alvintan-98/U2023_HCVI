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

/** @file
    @brief Command processor base class */

#include <queue>
#include <semaphore.h>
#include <pthread.h>
#include "Command.h"

namespace LTXC { namespace Cosmos {

/// Command Processor
/** This implements a command processor with its command fifo and thread
    management. Consider the following example:
    
	#include "cosmlib/command_processor/CommandProcessor.h"
    #include "cosmlib/thread_support/Mutex.h"
	
    class CommandX: public Command
	{
    	int     InputData;
    	int     OutputData;
        Mutex   Mtx;

		// The Execute method is private for robustness.    
    	void Execute ()
    	{
            Mutex::Lock lock(Mtx);
            // Implement the command execution here
        }
    
	public:
		// No public write access to the members is provided for robustness.
		CommandX (int input_data): 
        	InputData (input_data) {}

        int GetOutputData() const
        {
            Mutex::Lock lock(Mtx);
            return OutputData;
        }
    }; 
    
    ...
    CommandProcessor processor;
    Command::Pointer<CommandX> pCmdX(new CommandX(5));
    processor.QueueCommand (pCmdX);
    pCmdX->WaitForCompletion();
	int result = pCmdX->GetOutputData();

	// Or use the following if the command completion shouldn't be waited:
    processor.QueueCommand (new CommandX(5));
        
    The Pointer object takes care of the destruction of the Command.
    There is some overhead in the CommandProcessor constructor and destructor
    related with the command FIFO initialization and destruction. To minimize
    that when creating transient CommandProcessor instances, the FIFO size
    can be specified in the constructor - the smaller it is, the smaller the
    overhead. QueueCommand will block if the FIFO limit is exceeded to let
    the processing thread catch up. */
class CommandProcessor
{
	/// Processing thread
    pthread_t ProcessingThreadID;
    
    /// FIFO size:
    int FIFOSize;
    
    /// Command FIFO:
    std::vector<Command::Pointer<Command> > FIFO;
    
    /// FIFO top pointer:
    int FIFOTopPointer;

    /// FIFO bottom pointer:
    int FIFOBottomPointer;

    /// FIFO not empty semaphore:
    sem_t FIFONotEmptySemaphore;    

    /// FIFO not full semaphore:
    sem_t FIFONotFullSemaphore;    

	/// Mutex to arbitrate the Command FIFO access:
    pthread_mutex_t FIFOMutex;
    
    /// Command loop exit flag. Setting it will exit the loop upon the next command.
    bool ExitFlag;

	/// Command processing loop
    /** This implements a loop popping commands and executing them.
        It's called from the command processing thread. */ 
	void CommandLoop (); 
 
	/// Command processing thread function.
    static void* ProcessingThread (void* command_processor);

public:
	/// Constructor. 
    /** Creates the processing thread. Throws a Cosmos::RuntimeError exception
        if the thread cannot be created or the FIFO size is invalid. */
	CommandProcessor (int fifo_size = 256);

	/// Destructor. 
    /** Posts an exit command and terminates the processing thread after that
        command is executed. Any commands posted after that will be ignored.
        Throws a Cosmos::RuntimeError exception if the thread cannot be joined. */
    ~CommandProcessor () noexcept(false);
    
    /// Queue a new command on the FIFO
	void QueueCommand (Command::Pointer<Command> command_ptr);
};

}} // namespace
