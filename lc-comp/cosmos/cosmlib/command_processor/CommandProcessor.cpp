/*************************************************************************\    
* (c) Copyright 2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CommandProcessor.h"
#include "cosmlib/exception/Exceptions.h"

using namespace LTXC;
using namespace Cosmos;

//------------------------------------------------------------------------------
void* CommandProcessor::ProcessingThread (void* command_processor)
{
    ((CommandProcessor*)command_processor)->CommandLoop();
    return NULL;
}

class ExitCommand: public Command
{
	bool& ExitFlag;
    
    void Execute ()
    {ExitFlag = true;}
    
public:
	ExitCommand (bool& exit_flag): 
    	Command (), ExitFlag (exit_flag) {}
};

CommandProcessor::CommandProcessor(int fifo_size): 
	FIFOSize (fifo_size), FIFO (fifo_size), 
    FIFOTopPointer (0), FIFOBottomPointer (0), ExitFlag (false)
{
	// Initialize the mutex and the semaphores:
    sem_init (&FIFONotEmptySemaphore, 0, 0);
    sem_init (&FIFONotFullSemaphore, 0, 0);
    pthread_mutex_init (&FIFOMutex, NULL);
    
    // Check the FIFO size:
    if (!fifo_size)    
	    COSMOS_THROW(Cosmos::RuntimeError, 
            "COSMOS::CommandProcessor initialized with a FIFO size of zero", "");

    // Start the processing thread:
    if (pthread_create (&ProcessingThreadID, NULL, ProcessingThread, this))    
	    COSMOS_THROW(Cosmos::RuntimeError, 
            "COSMOS::CommandProcessor failed to create a thread", "");

	// Enable command queuing:
   	sem_post (&FIFONotFullSemaphore);
}

CommandProcessor::~CommandProcessor() noexcept(false)
{
	// Queue the exit command:
    Command::Pointer<ExitCommand> cmd_ptr (new ExitCommand (ExitFlag));
	QueueCommand (cmd_ptr);
    
    // Wait for the proccessing thread:
    int jret = pthread_join (ProcessingThreadID, NULL);
    
    // Destroy the mutex and the semaphores:
	sem_destroy (&FIFONotEmptySemaphore);
	sem_destroy (&FIFONotFullSemaphore);
 	pthread_mutex_destroy (&FIFOMutex);
	
	if (jret)
        COSMOS_THROW(Cosmos::RuntimeError, 
            "COSMOS::CommandProcessor failed to join a thread", "");
}
    
void CommandProcessor::QueueCommand (Command::Pointer<Command> command_ptr)
{
    // Wait for space in the IFO:
    sem_wait(&FIFONotFullSemaphore);
	
    pthread_mutex_lock (&FIFOMutex);
    	// Push command into the FIFO:
    	FIFO[FIFOTopPointer] = command_ptr;
    	if (++FIFOTopPointer == FIFOSize)
    		FIFOTopPointer = 0;
        
    	// Give a go-ahead to another thread if there is space in the FIFO:
    	if (FIFOTopPointer != FIFOBottomPointer)
        	sem_post (&FIFONotFullSemaphore);
    pthread_mutex_unlock (&FIFOMutex);
    
    // Tell the processing thread there is a command:
    sem_post (&FIFONotEmptySemaphore);
}

void CommandProcessor::CommandLoop () 
{
	ExitFlag = false;
	while (!ExitFlag)
    {
    	// Wait for the next command:
        sem_wait(&FIFONotEmptySemaphore);
        
    	pthread_mutex_lock (&FIFOMutex);
        	// If the FIFO is full, give another thread a go-ahead to
            // post a command. The mutex will hold it until this command 
            // one is extracted.
	    	if (FIFOTopPointer == FIFOBottomPointer)
    	    	sem_post (&FIFONotFullSemaphore);
	    
            // Pop the command from the FIFO:
	        Command::Pointer<Command> command_ptr = FIFO[FIFOBottomPointer];
    	    FIFO[FIFOBottomPointer].reset();
        	if (++FIFOBottomPointer == FIFOSize)
    	    	FIFOBottomPointer = 0;
    	pthread_mutex_unlock (&FIFOMutex);
        
        // Execute the command and mark it complete:
        command_ptr->Execute (); 
		command_ptr->Completed ();
    }
}
//------------------------------------------------------------------------------

