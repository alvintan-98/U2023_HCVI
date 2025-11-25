#pragma once

#include <stdexcept>

#include <UTL_Tracer.h>
#include "include/thread_exception.hxx"
#include "include/shmem_struct.h"
#include "include/BIFGroupSupport.h"

#include "RunTimeMutex.h"
#include "boost/thread/locks.hpp"

// Forward declaration
class ProfilerTimer;
class UTL_PROPERTY_MANAGER;
class UTL_DataSeqManager;

void UTL_ProduceProtectSureTestAPIError();  // defined in UTLModelInterface.cpp

namespace UTL_Tracer
{
    using namespace LTXC::RunTime;
    // SPR151835 - runtime mutex lock for plugin support
    template<RunTimeMutexSubSystem System>
    struct RunTimeMutexLock
    {
        template<class T>
        RunTimeMutexLock(const T &, bool) : lock(GetRunTimeMutex<System>()) {}
        boost::lock_guard<boost::recursive_mutex> lock;
    };


    struct CheckForReset
    {
        template<class T>
        CheckForReset(const T &, bool)
        {
            if (tr_sp->reset_flag == EVs_SOFT_RESET && std::uncaught_exceptions() == 0)
                throw LTXC::Exception::ResetExecution();
        }
    };

    // Make this a template so the profiler timer header file does not need
    // to be included except where this extension is used
    // Also do a check for reset in all things that might take a long time to run
    template<class PROFTYPE>
    struct ProfilerTimerTracer : CheckForReset
    {
        template<class T>
        ProfilerTimerTracer(const T & ctx, bool bv) : 
            CheckForReset(ctx,bv),
            Timer(ctx.FUNC,ctx.FILE,ctx.LINE, static_cast<const char *>(NULL))
        {
        }
    private:
        PROFTYPE Timer;

    };

    // If recording a Phoenix DataSequencer add one sync point upon exit from
    // all APIs that call UTL_TRACE_IDRIVERS.
    template<class Sequencer>
    struct SyncDataSequencer
    {
        template<class T>
        SyncDataSequencer(const T & ctx, bool)
        {
        }
        void LeaveTop()
        {
            // We want just one sync added per API call
            // so use LeaveTop instead of ~SyncDataSequencer
            if(Sequencer::getInstance().IsSeqRecording())
                Sequencer::getInstance().addSync();
        }
    };

    // Allows for a user callback when leaving the top level function
    // Prevents callback recursion
    template<class UniqueTracer>
    struct CallbackTracer
    {
        typedef void(*FunctionType)(void);

        template<class T>
        CallbackTracer(const T & /*ctx*/, bool)
        {
        }

        // LeaveTop runs after the tracer restores its context
        // so no need to do anything here to tell the tracer 
        // that we're going back into user code
        void LeaveTop()
        {
            FunctionType userFunc = GetUserCallback();
            if (userFunc)
            {
                SetUserCallback(NULL);
                InFunction() = true;
                (*userFunc)();
                InFunction() = false;
                SetUserCallback(userFunc);
            }
        }

        // Returns false if currently inside of a user function
        // This is to prevent user recursion
        static bool SetUserCallback(FunctionType ptr)
        {
            if (InFunction())
                return false;

            FunctionPtr() = ptr;

            return true;
        }
        static FunctionType GetUserCallback()
        {
            return FunctionPtr();
        }
    private:
        struct FunctionDataType
        {
            FunctionType Ptr;
            bool InFunction;
        };
        UTL_TRACER_ALWAYS_INLINE() static
        FunctionDataType & FunctionData()
        {
            static  __thread FunctionDataType FuncData __attribute__((tls_model ("initial-exec") )) {};
            return FuncData;
        }
        static FunctionType & FunctionPtr()
        {
            return FunctionData().Ptr;
        }
        static bool & InFunction()
        {
            return FunctionData().InFunction;
        }
    };

    // Generic but unique struct to allow creation of a unique CallbackTracer
    // instance for drivers and bifs
    struct UnisonDriverBifTracer {};

    // API for DriverBifCallbackType:
    /*
    Set the callback function:
        void myFunc();

        if (UTL_Tracer::DriverBifCallbackType::SetUserCallback(&myFunc))
        {
            // Callback set
        }
        else
        {
            // Attempt to set a callback while inside of a callback function
        }


    Clear the callback function:

        if (UTL_Tracer::DriverBifCallbackType::SetUserCallback(NULL))
        {
            // Callback cleared
        }
        else
        {
            // Attempt to set a callback while inside of a callback function
        }

    Get the callback function:

        UTL_Tracer::FunctionType funcPtr = UTL_Tracer::DriverBifCallbackType::GetUserCallback();

    */

    // Errors when a multisite user BIF tries to call a multisite builtin bif,
    // a driver, or non-const object accessor
    struct CheckForMultisiteUserBifs
    {
        template<class T>
        CheckForMultisiteUserBifs(const T&, bool)
        {
            if (ProtectThreadAPI)
            {
                ProduceProtectThreadError();
                // If we are in a unit test, the above does not throw an exception...
                // Which can then lead to Bad Things.
                // So... force an exception:
                throw std::runtime_error("Disallowed BIF call from multisite BIF");
            }
        }
    };

    extern __thread bool ProtectSureTestAPI; // defined in /vobs/objects/models/UTLModelInterface.cpp

    // Errors when a SureTest result processing function tries to call an iDriver
    struct SureTestRestrictor
    {
        template<class T>
        SureTestRestrictor(const T&, bool)
        {
            if (ProtectSureTestAPI)
            {
                UTL_ProduceProtectSureTestAPIError();
                // If we are in a unit test, the above does not throw an exception...
                // Which can then lead to Bad Things.
                // So... force an exception:
                throw std::runtime_error("Access to tester hardware not permitted from a SureTest Results function");
            }
        }
    };

    // Singular class to handle idriver tracers that only use the construct/destruct syntax:
    //  CheckForMultisiteUserBifs, RunTimeMutexLock
    // This is to deal with the face UTL_Tracer only supports 4 tracers currently.
    // Updating the code to make use of boost::mpl could also resolve this.
    template<class PROFTYPE, class PROPMGR>
    struct IdriverTracers : CheckForMultisiteUserBifs, RunTimeMutexLock<IdrversRunTimeMutex>, CheckForReset
    {
        template<class T>
        IdriverTracers(const T & ctx, bool v) :
            CheckForMultisiteUserBifs(ctx,v), RunTimeMutexLock<IdrversRunTimeMutex>(ctx,v),
            CheckForReset(ctx,v),
            Timer(ctx.FUNC,ctx.FILE,ctx.LINE, static_cast<const char *>(NULL))
        {
            if (PROFTYPE::isEnableInstrumentCollection())
                PROPMGR::ClearAccessedHWTypes ();
        }
        ~IdriverTracers()
        {
            if (PROFTYPE::isEnableInstrumentCollection())
            {
                PROFTYPE::addGlobalInstrumentList(PROPMGR::GetAccessedHWTypes().c_str()); 
                PROPMGR::ClearAccessedHWTypes ();
            }
        }

    private:
        PROFTYPE Timer;
    };

        // Typedefs for the above
    typedef CallbackTracer<UnisonDriverBifTracer> DriverBifCallbackType;
    typedef ProfilerTimerTracer<ProfilerTimer> ProfilerTimerTracerType;
    typedef IdriverTracers<ProfilerTimer,UTL_PROPERTY_MANAGER> IdriverTracersType;
    typedef SyncDataSequencer<UTL_DataSeqManager> SyncDataSequencerType;
};


// This macro trick allows concatination of a predefined macro and something else:
#define __UTL_TRACER_CONCAT(X,Y) X##Y
#define UTL_TRACER_CONCAT(X,Y) __UTL_TRACER_CONCAT(X,Y)

// Create an object name of the form __TRACER_OBJ_# where # is the current line number
#define UTL_TRACER_OBJ_NAME() UTL_TRACER_CONCAT(__TRACER_OBJ_,__LINE__)

// Default tracer with no extensions, uses Tracer::UnisonData
#define UTL_TRACE_DEFAULT() UTL_Tracer::Tracer<> UTL_TRACER_OBJ_NAME()(UTL_TRACER_CONTEXT())

// /vobs/bifs/
#define UTL_TRACE_BIFS_SSITE() \
    UTL_Tracer::Tracer< \
        UTL_Tracer::UnisonData, \
        UTL_Tracer::ProfilerTimerTracerType, \
        UTL_Tracer::DriverBifCallbackType, \
        UTL_Tracer::RunTimeMutexLock<UTL_Tracer::BifsRunTimeMutex> \
    > UTL_TRACER_OBJ_NAME()(UTL_TRACER_CONTEXT())
#define UTL_TRACE_BIFS_SSITE_THREAD_UNSAFE() \
    UTL_Tracer::Tracer< \
        UTL_Tracer::UnisonData, \
        UTL_Tracer::CheckForMultisiteUserBifs, \
        UTL_Tracer::ProfilerTimerTracerType, \
        UTL_Tracer::DriverBifCallbackType \
    > UTL_TRACER_OBJ_NAME()(UTL_TRACER_CONTEXT())
#define UTL_TRACE_BIFS_SSITE_THREAD_SAFE() \
    UTL_Tracer::Tracer< \
       UTL_Tracer::UnisonData, \
       UTL_Tracer::ProfilerTimerTracerType, \
       UTL_Tracer::DriverBifCallbackType \
    > UTL_TRACER_OBJ_NAME()(UTL_TRACER_CONTEXT())
// Multisite BIFs need a check to disable them from inside multisite user BIFs
#define UTL_TRACE_BIFS_MSITE() \
    UTL_Tracer::Tracer< \
        UTL_Tracer::UnisonData, \
        UTL_Tracer::CheckForMultisiteUserBifs, \
        UTL_Tracer::ProfilerTimerTracerType, \
        UTL_Tracer::DriverBifCallbackType, \
        UTL_Tracer::RunTimeMutexLock<UTL_Tracer::BifsRunTimeMutex> \
    > UTL_TRACER_OBJ_NAME()(UTL_TRACER_CONTEXT())

// /vobs/idrivers - see /vobs/idrivers/common/UTLDriver.cpp - IDriverTracer
typedef UTL_Tracer::Tracer< \
    UTL_Tracer::UnisonData, \
    UTL_Tracer::SureTestRestrictor, \
    UTL_Tracer::DriverBifCallbackType, \
    UTL_Tracer::SyncDataSequencerType, \
    UTL_Tracer::IdriverTracersType \
> idriver_tracer_type;

// /vobs/objects/

// Default tracer with no extensions, uses Tracer::UnisonData
#define UTL_TRACE_OBJECTACCESS_PROTECT_USER_BIFS() \
    UTL_Tracer::Tracer< \
        UTL_Tracer::UnisonData, \
        UTL_Tracer::CheckForMultisiteUserBifs, \
        UTL_Tracer::RunTimeMutexLock<UTL_Tracer::ObjectsRunTimeMutex> \
    > UTL_TRACER_OBJ_NAME()(UTL_TRACER_CONTEXT())

#define UTL_TRACE_OBJECTS_CONST() \
    UTL_Tracer::Tracer< \
        UTL_Tracer::UnisonData, \
        UTL_Tracer::RunTimeMutexLock<UTL_Tracer::ObjectsRunTimeMutex> \
    > UTL_TRACER_OBJ_NAME()(UTL_TRACER_CONTEXT())

// Non-const object accessors need a check to disable them from inside multisite user BIFs
#define UTL_TRACE_OBJECTS_NONCONST() UTL_TRACE_OBJECTACCESS_PROTECT_USER_BIFS()

// Non-const object accessors need a check to disable them from inside multisite user BIFs
// Special case for BIFGroup::Execute, which should NOT grab the runtime mutex. If it did grab the RT mutex, it could cause deadlocks if the user bif called other BIFs.
#define UTL_TRACE_OBJECTS_NONCONST_NO_RUNTIME_MUTEX() \
    UTL_Tracer::Tracer< \
        UTL_Tracer::UnisonData, \
        UTL_Tracer::CheckForMultisiteUserBifs \
    > UTL_TRACER_OBJ_NAME()(UTL_TRACER_CONTEXT())

