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
    @brief Command base object for use with CommandProcessor */

#include <stdlib.h>
#include <semaphore.h>

namespace LTXC { namespace Cosmos {

class CommandProcessor;

/// This is the command base class. 
/** Command objects should be derived from this object and input/output
    data fields should be added to them. All input arguments should be
    passed in through the constructor for robustness.
    The Execute method must be implemented in derived classes.
    The base class implements the following features:
    - Reference count for smart references.
    - Semaphore to indicate if the command is completed. */
class Command
{
    friend class CommandProcessor;

    /// The reference count:
    int ReferenceCount;

    /// The completion semaphore:
    sem_t CompletionSemaphore;
    
    /// Reference count increment used by CommandPointer.
    void IncRefCount ()
    {__sync_add_and_fetch(&ReferenceCount, 1);}    

    /// Reference count decrement used by CommandPointer.
    /** This deletes the object when there are no more references to it. */ 
    void DecRefCount ()       
    {
	    if (__sync_sub_and_fetch(&ReferenceCount, 1) <= 0)
    	    delete this;  
    }        
    
    /// The command processor uses method this to execute the command.
    virtual void Execute () = 0;

    /// The command processor uses this method to indicate completion to the caller.
    void Completed ();
            
public:
	/// Constructor
	Command ();
    
    /// Destructor
    virtual ~Command ();

    /// Wait for the command execution to complete.    
	void WaitForCompletion();   	    

	/// Command Pointer template 
	/** This template is a wrapper for implementing automatic destruction for
        commands that are no longer referenced. This way the caller can queue
        a command and move on. The command will be destroyed when the 
        Processor is done with it, unless the caller waits for its completion. */
	template <class T> class Pointer
	{
       /// Pointer to Command
       Command* Ptr;
       
	   public:
	   
       /// Default constructor 
       Pointer (): Ptr(NULL) 
       {}

       /// Constructor from Command derivatives
       Pointer (Command* ptr): Ptr(ptr) 
       {
           if (Ptr) 
               Ptr->IncRefCount();
       }

       /// Constructor from another pointer
       Pointer (const Pointer& other): Ptr(other.Ptr) 
       {
           if (Ptr) 
               Ptr->IncRefCount();
       }

       /// Delete the Command if this is the last reference.
       /** Used this name for compatibility with std::shared_ptr. */
       void reset ()
       {
           if (Ptr)
           { 
               Ptr->DecRefCount();
               Ptr = NULL;
           }    
       }

       /// Destructor. Will delete the Command if this is the last reference.
       ~Pointer ()
       {reset();}

       /// Assignment. Will delete the old command if this is the last reference. 
       Pointer& operator= (Command* ptr)
       {
           if (Ptr != ptr)
           {
               if (Ptr) 
                   Ptr->DecRefCount();
               Ptr = ptr;
               if (Ptr) 
                   Ptr->IncRefCount();
           }
           return *this;
       }

       /// Assignment. Will delete the old command if this is the last reference. 
       Pointer& operator= (const Pointer& other)
       {
           if (Ptr != other.Ptr && this != &other)
           {
               if (Ptr) 
                   Ptr->DecRefCount();
               Ptr = other.Ptr;
               if (Ptr) 
                   Ptr->IncRefCount();
           }
           return *this;
       }

       /// Dereference operator - returns the Command reference.
       T& operator *() const 
       {return *(dynamic_cast<T*>(Ptr));}

       /// Dereference operator - returns the Command reference.
       T* operator ->() const 
       {return dynamic_cast<T*>(Ptr);}

       /// Cast operator
       operator Pointer<Command> ()
       {return *reinterpret_cast<Pointer<Command> *>(this);}
    };
};

}} // namespace
