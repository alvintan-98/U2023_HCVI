// ****************************** Unison ***************************************
// BasicVars.cpp
// Source for external structured variables.
// ****************************** Unison ***************************************

#include <atomic>
#include "UTLErrorHandler.hxx"
#include "ErrorMgmt.hxx"
#include "TestProg.hxx"
#include "symtab.hxx"
#include "BaseObjSupport.h"
#include "vector"
#include "map"
#include "queue"
#include <VarInternals.h>
#include <utl_PinML.h>
#include <cxxabi.h>
#include <limits>
#include <pthread.h>
#include "MtStack.h"
#include <BIFGroupSupport.h>
#include <thread_exception.hxx>
#include <boost/tuple/tuple.hpp>
#include <boost/tuple/tuple_comparison.hpp>

using namespace UTL;
using namespace std;

// Used by BIFGroup, defined in libvars as libobjects isn't included by everything
__thread bool ProtectThreadAPI = false;

bool testcaseOnlyForceParallel = false;
bool testcaseOnlyForceSerial   = false;

// These variables are used to pass information into the parallel threads.

static queue<ThreadInfo> backgroundJobs;

static atomic<bool> errorsInThreads;
static bool goHome = false;

static pthread_mutex_t stackMutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  startJobs  = PTHREAD_COND_INITIALIZER;
static pthread_cond_t  jobsDone   = PTHREAD_COND_INITIALIZER;

std::mutex errReasonMtx;
std::string errReason;

ThreadInfo::ThreadInfo(UTL_MT_Callback callback,
                       shared_ptr<UTL_MT_StackS> args,
                       int &jobsNotYetDone)
 : callback(callback)
 , args(args)
 , jobsNotYetDone(jobsNotYetDone)
{
}


// For some algorithms serial execution will be quicker, and for some parallel will
// be quicker. We decide which is the best by measuring a few runs of each execution
// mode. After the decision has been made, then we will always execute a given
// algorithm with given arguments the same way (serial or parallel). The following
// data structures are used to record the timing measurements used for the decision.

enum ExecutionMode
{
	PARALLEL_MODE,
	SERIAL_MODE,
	UNKNOWN_MODE
};


struct TimingMeasurement
{
	ExecutionMode optimalMode;

	signed int count[2];
	double sumOfDuration[2];
	double sumOfSquaredDuration[2];

        // For user-bifs that say they are multithreaded, force it
        // Otherwise, user-bifs being timed may lead to users being confused
        // as to why their bif is taking 3x (up to 30x) longer to run the first time.
        bool forceMultithreaded;

	TimingMeasurement() : forceMultithreaded(false)
	{
		optimalMode = UNKNOWN_MODE;

		for (int i = PARALLEL_MODE; i <= SERIAL_MODE; ++i)
		{
			count[i] = -1;	// Skips the first run when calculating the stats.

			sumOfDuration[i] = 0.0;
			sumOfSquaredDuration[i] = 0.0;
		}
	}
};


// The three variables which influence the execution time are the algorithm being
// executed, the size of the arrays being passed into the algorithm, and the number
// of sites being executed. We therefore require three levels of nested maps.

typedef void (*UTL_MT_CallbackFPtr)(UTL_MT_StackS &stack);

typedef boost::tuple<UTL_MT_CallbackFPtr, int, int> timing_key_type;
static map<timing_key_type, TimingMeasurement> timingMeasurementsBifs;


//-----------------------------------------------------------------------------
//
// This is the method which is executed for each parallel thread. It waits for
// for a job to appear in the queue and then executes it's callback function.
// There will be multiple instances of this function running, one for each
// thread.
// 
//-----------------------------------------------------------------------------

static void *RunJob(void *)
{
    // Totalview 2020 supports showing thread names
    pthread_setname_np(pthread_self(), "MtStack BIF Job");

	pthread_mutex_lock(&stackMutex);

	while (1)
	{
		// The while loop is necessary because between the time we get the
		// condition signal and we lock the mutex, another thread may have
		// grabbed the job from the queue.

		while ((backgroundJobs.size() == 0) && !goHome)
			pthread_cond_wait(&startJobs, &stackMutex);

		// We own the mutex now.

		if (goHome)
			break;

        ThreadInfo threadInfo = backgroundJobs.front();
        backgroundJobs.pop();

		// Need to unlock before executing the job so that other threads
		// can access the queue while the job is running.

		pthread_mutex_unlock(&stackMutex);

		// Do the real work.

        try
        {
			threadInfo.callback(*threadInfo.args.get());
        }
        catch (LTXC::Exception::ResetExecution & ex)
        {
        }
        catch (std::exception & e)
        {
            std::lock_guard<std::mutex> lck(errReasonMtx);
            if (e.what() != NULL)
                errReason = e.what();
            errorsInThreads = true;
        }
        catch (...)
        {
            
            std::lock_guard<std::mutex> lck(errReasonMtx);
            errReason = "Nonstandard exception thrown.";
            errorsInThreads = true;
        }

		// Reduce the count of remaining jobs when we are done.

		pthread_mutex_lock(&stackMutex);
		if (--threadInfo.jobsNotYetDone == 0)
			pthread_cond_signal(&jobsDone);
	}

	// All done...

	pthread_mutex_unlock(&stackMutex);
	return 0;
}


//-----------------------------------------------------------------------------
// 
// This method figures out the optimal execution mode for the specified
// algorithm.
// 
// @param callback	the algorithm to be executed
// @param size		the size of the biggest array used by the algorithm
// @param nsites	the number of sites the algorithm is to be run on
// 
// @return if true then serial is the best execution strategy
// 
//-----------------------------------------------------------------------------

TimingMeasurement &GetTimingMeasurement(UTL_MT_Callback callback, int size, int nsites)
{
    if (callback.target<UTL_MT_CallbackFPtr>())
        return timingMeasurementsBifs[timing_key_type(*callback.target<UTL_MT_CallbackFPtr>(),size,nsites)];
    else if (callback.target<ExecuteTaskThread>())
    {
        static TimingMeasurement userBifTm;
        userBifTm.forceMultithreaded = true;
        userBifTm.optimalMode = PARALLEL_MODE;
        return userBifTm;
    }
    static TimingMeasurement tm;
    return tm;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

UTL_MT_Stack::UTL_MT_Stack()
 : NumParams(0)
 , SerialOnly(false)
{
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

UTL_MT_Stack::UTL_MT_Stack(const UTL_MT_Stack &rhs)
 : NumParams(rhs.NumParams)
 , Arr(rhs.Arr)
 , SerialOnly(rhs.SerialOnly)
{
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

UTL_MT_Stack::~UTL_MT_Stack()
{
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

UTL_MT_Stack &UTL_MT_Stack::operator=(const UTL_MT_Stack &rhs)
{
    NumParams  = rhs.NumParams;
    Arr        = rhs.Arr;
    SerialOnly = rhs.SerialOnly;

    return *this;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool UTL_MT_Stack::IsSerialOptimal(UTL_MT_Callback callback, int size, int nsites)
{
	// If we are being tested, then do what the testcase wants us to do.

	if (testcaseOnlyForceSerial)
		return true;
	if (testcaseOnlyForceParallel)
		return false;

	// Reply to TestProg variables:
	// If tuning mode was re-enabled, clear the tuning data
	if (EV_CURTP->GetBIFClearTuning())
	{
		timingMeasurementsBifs.clear();
		EV_CURTP->ClearBIFClearTuning();
	}

	// If we are not in tuning mode, run serially
	if (!EV_CURTP->GetBIFTuningMode())
		return true;

	// Have we already decided the optimal?

	TimingMeasurement &tm = GetTimingMeasurement(callback,size,nsites);

	if (tm.optimalMode == SERIAL_MODE)
		return true;
	if (tm.optimalMode == PARALLEL_MODE)
		return false;

	// If not, then we need to measure the duration of some more runs.

	MeasureTime = true;

	// While timing the runs, we want to toggle between serial and parallel
	// execution mode. If we have done less serial runs than parallel runs,
	// then do a serial run, otherwise do a parallel run. This logic will
	// cause us to do a parallel run first, then a serial, then a parallel, etc.

	return(tm.count[SERIAL_MODE] < tm.count[PARALLEL_MODE]);
}


//-----------------------------------------------------------------------------
// 
// Calculates the standard deviation of a set of measurements.
//
// Check google for how to calculate a "running standard deviation". We don't
// have many samples (maximum is 30) so we don't have to worry about
// numerical stability. Otherwise we would need to use Donald Knuth's method
// (see "Algorithms for calculating variance" on Wikipedia).
// 
//-----------------------------------------------------------------------------

static double stdev(double sum, double sumSquared, int count)
{
	return sqrt((sumSquared - ((sum * sum) / (double)count)) / (double)(count-1));
}


//-----------------------------------------------------------------------------
// 
// Store the execution time for an algorithm.
// 
// @param callback	the algorithm that was executed
// @param size		the the size of the biggest array used by the algorithm
// @param nsites	the number of sites the algorithm was run on
// @param start		the time when the algorithm started to execute
// @param end		the time when the algorithm finished executing
// 
//-----------------------------------------------------------------------------

static void StoreTimings(UTL_MT_Callback callback, int size, int nsites, ExecutionMode mode, struct timeval &start, struct timeval &end)
{
	// Index into the appropriate cell in the timing measurements map.

	TimingMeasurement &tm = GetTimingMeasurement(callback,size,nsites);
        if (tm.forceMultithreaded)
            return;

	// How long (in seconds) did the algorithm take to execute?

	double duration = (end.tv_sec-start.tv_sec) + (end.tv_usec-start.tv_usec)/1000000.0;

	// Update the statistics. Because count starts at -1, the duration of the
	// first run is skipped because it is usually way off. The first execution
	// of an algorithm can take a long time compared to subsequent executions
	// and so would distort the statistics.

	if (tm.count[mode] >= 0)
	{
		tm.sumOfDuration[mode]        += duration;
		tm.sumOfSquaredDuration[mode] += duration*duration;
	}

	++tm.count[mode];

	// We need at least 3 runs to do the statistics.

	if (tm.count[PARALLEL_MODE] >= 3)
	{
		// Calculating a proper statistical single-sided t-test of means would
		// take way too long. So just to a quick check instead.

		double serialAverage   = tm.sumOfDuration[SERIAL_MODE]   / (double)tm.count[SERIAL_MODE];
		double parallelAverage = tm.sumOfDuration[PARALLEL_MODE] / (double)tm.count[PARALLEL_MODE];

		double maxStDev = std::max(stdev(tm.sumOfDuration[SERIAL_MODE],   tm.sumOfSquaredDuration[SERIAL_MODE],   tm.count[SERIAL_MODE]),
								   stdev(tm.sumOfDuration[PARALLEL_MODE], tm.sumOfSquaredDuration[PARALLEL_MODE], tm.count[SERIAL_MODE]));

		// Do we have a good idea which mode is quickest?

		if (serialAverage + maxStDev < parallelAverage)
			tm.optimalMode = SERIAL_MODE;
		else if (parallelAverage + maxStDev < serialAverage)
			tm.optimalMode = PARALLEL_MODE;
		else if (tm.count[PARALLEL_MODE] >= 30)
		{
			// We don't know for sure, but give up after 30 sets of timed runs.

			if (serialAverage <= parallelAverage)
				tm.optimalMode = SERIAL_MODE;
			else
				tm.optimalMode = PARALLEL_MODE;
		}
	}
}


//-----------------------------------------------------------------------------
// 
// This is the main entry point to processing an algorithm across a set of
// sites. The algorithm's parameters have already been pushed onto the stack.
// The callback algorithm may be executed serially or in parallel (on
// multiple threads) depending on which is quicker.
// 
// @param callback the algorithm to invoke for each site.
// @param do_loaded_sites should the algorithm be run for all loaded sites or just for the active sites?
// 
//-----------------------------------------------------------------------------

void UTL_MT_Stack::Execute(UTL_MT_Callback callback, bool do_loaded_sites)
{
    // Prevent recursion from inside a user-bif
    // Should only reach here inside of unit tests testing BIFGroup

    if (ProtectThreadAPI)
        return;

	int nsites;
	const SITE *sites = (do_loaded_sites) ? utl_Sites::GetLoadedSites(nsites) : utl_Sites::GetActiveSites(nsites);

	// Should we do the execution serially or in parallel?

	MeasureTime = false;	// We need to time the first few executions of each algorithm.
	struct timeval start;
	struct timeval end;
	int arraySize = GetMaxArraySize();
	errorsInThreads = false;

    // limit the scope of the lock_guard
    {
        std::lock_guard<std::mutex> lck(errReasonMtx);
        errReason = "";
    }

	if (SerialOnly || (nsites < 2) || IsSerialOptimal(callback, arraySize, nsites))
	{
		// Serial execution.

		if (MeasureTime)
			gettimeofday(&start, 0);

	    // Create an S version of each M variable.

        queue<ThreadInfo> foregroundJobs;
	    ProcessParams(foregroundJobs, callback, sites, nsites);

		// Execute the callback algorithm serially, one at a time for each site

		while (!foregroundJobs.empty())
        {
            ThreadInfo threadInfo = foregroundJobs.front();
            foregroundJobs.pop();

			threadInfo.callback(*threadInfo.args.get());
        }

        completed();

		// How long did it take?

		if (MeasureTime)
		{
			gettimeofday(&end, 0);
			StoreTimings(callback, arraySize, nsites, SERIAL_MODE, start, end);
		}
	}
	else
	{
		// Parallel execution

		if (MeasureTime)
			gettimeofday(&start, 0);

        Start(callback, do_loaded_sites);
        WaitForCompletion();

		// How long did it take?

		if (MeasureTime)
		{
			gettimeofday(&end, 0);
			StoreTimings(callback, arraySize, nsites, PARALLEL_MODE, start, end);
		}
	}
}


//-----------------------------------------------------------------------------
// 
// Executes the callback algorithm in parallel on multiple threads.
//
// @param callback the algorithm to invoke for each site.
// @param do_loaded_sites should the algorithm be run for all loaded sites or just for the active sites?
// 
//-----------------------------------------------------------------------------

void UTL_MT_Stack::Start(UTL_MT_Callback callback, bool do_loaded_sites)
{
	int nsites;
	const SITE *sites = (do_loaded_sites) ? utl_Sites::GetLoadedSites(nsites) : utl_Sites::GetActiveSites(nsites);

    // Grab the mutex and initiallize the global data
    // that is passed in to all the threads.

    pthread_mutex_lock(&stackMutex);

    // Create an S version of each M variable.

    ProcessParams(backgroundJobs, callback, sites, nsites);
    jobsNotYetDone = nsites;

    // Start all the threads running.

    pthread_cond_broadcast(&startJobs);
    pthread_mutex_unlock(&stackMutex);
}


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------

void UTL_MT_Stack::WaitForCompletion()
{
    pthread_mutex_lock(&stackMutex);

    while (jobsNotYetDone > 0)
        pthread_cond_wait(&jobsDone, &stackMutex);

    pthread_mutex_unlock(&stackMutex);

    completed();
}


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------

void UTL_MT_Stack::completed()
{
	// Clear the stack in case the same one is used again.

	NumParams  = 0;
	SerialOnly = false;

    if (errorsInThreads) 
    {
        std::string errMsg = "Error reported in multithreaded BIF.";
        {
            std::lock_guard<std::mutex> lck(errReasonMtx);
            if (!errReason.empty()) 
                errMsg += "\nException details: \n" + errReason;
        }
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg.c_str());
    }
}


//-----------------------------------------------------------------------------
// 
// Some BIFs are not ready to be run multi-threaded. For example, they have
// their own shared static data that is written to by each site.
// 
//-----------------------------------------------------------------------------

void UTL_MT_Stack::SetSerialOnly()
{
	SerialOnly = true;
}


//-----------------------------------------------------------------------------
// 
// What S variable corresponds to a given M (or S) variable?
// 
//-----------------------------------------------------------------------------

static SV_CONFIG GetSConfig(SV_TYPE type, SV_CONFIG config)
{
	switch (config)
	{
	case SV_CONFIG_NONE:    return SV_CONFIG_NONE;
	case SV_SCALAR_S:       return SV_SCALAR_S;
	case SV_SCALAR_M:       return(type == SV_PIN) ? SV_SCALAR_M : SV_SCALAR_S;
	case SV_ARRAY_S1D:      return SV_ARRAY_S1D;
	case SV_ARRAY_M1D:      return SV_ARRAY_S1D;
	case SV_ARRAY_S2D:      return SV_ARRAY_S2D;
	case SV_ARRAY_M2D:      return SV_ARRAY_S2D;
	case SV_ARRAY_S3D:      return SV_ARRAY_S3D;
	case SV_ARRAY_M3D:      return SV_ARRAY_S3D;
	case SV_LIST_S:         return SV_LIST_S;
	case SV_LIST_M:         return(type == SV_PIN) ? SV_LIST_M : SV_LIST_S;
	default:                return SV_CONFIG_NONE;
	}
}


//-----------------------------------------------------------------------------
// 
// Push a structured variable (M or S) onto the stack for passing into the
// callback algorithm.
// 
//-----------------------------------------------------------------------------

void UTL_MT_Stack::Push(BasicVar &var, bool is_const)
{
	Resize(NumParams + 1);

	Arr[NumParams].Type    = var.GetType();
	Arr[NumParams].Config  = var.GetConfig();
	Arr[NumParams].Type    = var.GetType();
	Arr[NumParams].IsConst = is_const;
	Arr[NumParams++].Var   = &var;

	if (is_const == false)
	{
		if (var.GetType() == SV_PIN)
			SerialOnly = true;		// write to pins is shared data

		switch (var.GetConfig())
		{
		case SV_SCALAR_S:
		case SV_ARRAY_S1D:
		case SV_ARRAY_S2D:
		case SV_ARRAY_S3D:
			SerialOnly = true;	// write "S" data is shared data
			break;
		default:
			break;
		}

		utl_BackDoor::ForceSmartCopy(var);
	}
}


//-----------------------------------------------------------------------------
// 
// Push a const structured variable (M or S) onto the stack for passing into
// the callback algorithm.
// 
//-----------------------------------------------------------------------------

void UTL_MT_Stack::Push(const BasicVar &var)
{
	Resize(NumParams + 1);

	Arr[NumParams].Type    = var.GetType();
	Arr[NumParams].Config  = var.GetConfig();
	Arr[NumParams].Type    = var.GetType();
	Arr[NumParams].IsConst = true;
	Arr[NumParams++].Var   = const_cast<BasicVar *>(&var);
}


//-----------------------------------------------------------------------------
// 
// Among all the variables that have been pushed on the stack, what is the
// maximum array size? For 2d arrays, we calculate the size as the width*height.
// 
//-----------------------------------------------------------------------------

int UTL_MT_Stack::GetMaxArraySize()
{
    long long maxArraySize = 1;

    for ( int pn = 0; pn < NumParams; pn++ )
    {
        const UTL::BasicVar & var = *Arr[pn].Var;

        const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr &>(var);
        if ( hd.RD.IsInHdr ) // ScalarS - dim size: 1
            continue;
        else
        {
            const utl_BasicVar *bVar = utl_GetInternalVariable(var);
            if (bVar == NULL) continue;

            for ( int i = bVar->GetDimension(0); i > 0; --i )
                maxArraySize *= bVar->GetDimension(i);
        }
    }

    // actual value is not important, it's just used for cache map lookup
    return static_cast<int>(maxArraySize);
}


//-----------------------------------------------------------------------------
// 
// When all the structured variables have been pushed onto the stack, we need
// to create individual S variables (one for each site) for each M variable.
// 
//-----------------------------------------------------------------------------

void UTL_MT_Stack::ProcessParams(queue<ThreadInfo>& queue, UTL_MT_Callback callback, const SITE *sites, int nsites)
{
	for (int i = 0; i < nsites; ++i)
	{
		SITE site = sites[i];

		// Ensure we have enough UTL_MT_StackS classes.

		/*if (site >= mtSites().size())
			mtSites().resize(site+1);	// We only grow.

		if (mtSites()[site] == 0)
			mtSites()[site] = new UTL_MT_StackS(site);*/

		//UTL_MT_StackS *stackS = mtSites()[site];
		shared_ptr<UTL_MT_StackS> stackS = make_shared<UTL_MT_StackS>(site);
		stackS->Resize(NumParams);
		stackS->NumParams = NumParams;
		stackS->Next      = 0;

		// Expand each structured variable parameter.

		for (int pn = 0; pn < NumParams; pn++)
		{
			stackS->Arr[pn].Type    = Arr[pn].Type;
			stackS->Arr[pn].Config  = GetSConfig(Arr[pn].Type, Arr[pn].Config);
			stackS->Arr[pn].IsConst = Arr[pn].IsConst;

			// 11/6/2008 Sean Hunter - This fixes a strange behavior in purify/quantify.
			// Using switch(Arr[pn].Config) causes segfaults to occur under these tools.
			// This behavior may be fixed under GCC4.

			const SV_CONFIG &tmp = Arr[pn].Config;
			switch (tmp)
			{
			case SV_SCALAR_M:
			case SV_ARRAY_M1D:
			case SV_ARRAY_M2D:
			case SV_ARRAY_M3D:
			case SV_LIST_M:
				{
					BasicVar *temp = utl_BackDoor::GetSlaveVar(*(Arr[pn].Var), site);
					if (temp)
					{
						if (Arr[pn].IsConst == false)
							utl_BackDoor::ForceSmartCopy(*temp);
						stackS->Arr[pn].Var = temp;
					}
					else
						stackS->Arr[pn].Var	= &UTL_VOID;
				}
				break;

			case SV_CONFIG_NONE:
			case SV_SCALAR_S:
			case SV_ARRAY_S1D:
			case SV_ARRAY_S2D:
			case SV_ARRAY_S3D:
			case SV_LIST_S:
			default:
				stackS->Arr[pn].Var = Arr[pn].Var;
				break;
			}
		}

    queue.push(ThreadInfo(callback, stackS, jobsNotYetDone));
	}
}


//-----------------------------------------------------------------------------
// 
// Make sure the parameter stack has enough space for all the variables.
// 
//-----------------------------------------------------------------------------

void UTL_MT_Stack::Resize(int size)
{
	if (size > Arr.size())
		Arr.resize(size);	// We only grow.
}


//-----------------------------------------------------------------------------
// 
// Constructor for the S variables stack.
// 
//-----------------------------------------------------------------------------

UTL_MT_StackS::UTL_MT_StackS(SITE site) : Site(site)
{
	Next = 0;
	NumParams = 0;
}


//-----------------------------------------------------------------------------
// 
// Destructor.
// 
//-----------------------------------------------------------------------------

UTL_MT_StackS::~UTL_MT_StackS()
{
}


//-----------------------------------------------------------------------------
// 
// Which site is this stack from?
// 
//-----------------------------------------------------------------------------

UTL::SITE UTL_MT_StackS::GetSite() const
{
	return Site; 
}


//-----------------------------------------------------------------------------
// 
// Identifies the type of the next variable in the stack.
// 
//-----------------------------------------------------------------------------

UTL::SV_TYPE UTL_MT_StackS::GetType() const
{
	if (Next < NumParams)
		return Arr[Next].Type;

	return UTL::SV_TYPE_NONE;
}


//-----------------------------------------------------------------------------
// 
// Identifies the configuration of the next variable in the stack.
// 
//-----------------------------------------------------------------------------

UTL::SV_CONFIG UTL_MT_StackS::GetConfig() const
{
	if (Next < NumParams)
		return Arr[Next].Config;

	return UTL::SV_CONFIG_NONE;
}


//-----------------------------------------------------------------------------
// 
// Identifies if the next varible is const or not.
// 
//-----------------------------------------------------------------------------

bool UTL_MT_StackS::GetConst() const
{
	if (Next < NumParams)
		return Arr[Next].IsConst;

	return false;
}


//-----------------------------------------------------------------------------
// 
// Reset stack pointer to beginning
// 
//-----------------------------------------------------------------------------

void UTL_MT_StackS::Reset()
{
	Next = 0;
}


//-----------------------------------------------------------------------------
// 
// Make sure we have enough space for all the S variables. Because the
// instances of this class are persistent, we only grow the space. It
// will remain at the high water mark size.
// 
//-----------------------------------------------------------------------------

void UTL_MT_StackS::Resize(int size)
{
	if (size > Arr.size())	// We only grow.
		Arr.resize(size);
}


//-----------------------------------------------------------------------------
//
// This class takes care of starting and stopping the background threads.
//
//-----------------------------------------------------------------------------

class ThreadManager
{
public:
	ThreadManager();
	~ThreadManager();

	ThreadManager(const ThreadManager &) = delete;
	ThreadManager &operator=(const ThreadManager &) = delete;

private:
	vector<pthread_t> threadIds;
};


//-----------------------------------------------------------------------------
// 
// This constructor creates one thread per processor core, physical or virtual
// (if hyperthreading is enabled). These threads stay alive until the process
// exits.
// 
//-----------------------------------------------------------------------------

ThreadManager::ThreadManager()
{
	// How many processor cores do we have? We want to run a thread per core.

	signed int numProcessors = sysconf(_SC_NPROCESSORS_ONLN);
	if (numProcessors < 1)
		numProcessors = 1;

	// If we are running on a single-core processor without hyperthreading
	// enabled, then strictly speaking there is no need to create a single
	// sub-thread. However, all processors have more than 1 core these days,
	// so don't worry about it.

	for (int i = 0; i < numProcessors; ++i)
	{
		pthread_t thread_id;
		pthread_create(&thread_id, 0, RunJob, 0);

		threadIds.push_back(thread_id);
	}
}


//-----------------------------------------------------------------------------
//
// Tell all the threads its time to go home and wait for them to finish.
//
//-----------------------------------------------------------------------------

ThreadManager::~ThreadManager()
{
	pthread_mutex_lock(&stackMutex);

	goHome = true;

	// Wake up the threads.

	pthread_cond_broadcast(&startJobs);
	pthread_mutex_unlock(&stackMutex);

	// And wait for them all to finish.

	for (auto it = threadIds.begin(); it != threadIds.end(); ++it)
		pthread_join(*it, 0);
}


//-----------------------------------------------------------------------------
//
// The single RAII instance.
//
//-----------------------------------------------------------------------------

ThreadManager threadManager;

