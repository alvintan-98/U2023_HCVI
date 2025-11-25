/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "cosmlib/thread_support/AutoTune.h"
#include <time.h>
#include "cosmlib/time/CpuTickTime.h"
#include "comm_utils/TraceLog.h"
#include <math.h>

using namespace LTXC::Cosmos;
using namespace std;
using namespace stgcore::CommUtils;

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

static double stdev(double sum, double sqrSum, int count)
{
	return sqrt((sqrSum - ((sum * sum) / (double)count)) / (double)(count-1));
}


//-----------------------------------------------------------------------------
//
// Initializes the instance to begin recording times.
//
// Autotuning can be disabled by setting the LTXC_FORCE_AUTOTUNE environment
// variable to either PARALLEL or SERIAL (case insensitive).
//
//-----------------------------------------------------------------------------

AutoTune::AutoTune()
{
	static char *force = getenv("LTXC_FORCE_AUTOTUNE");

	if (force)
	{
    	measure  = false;
    	parallel = ((*force == 'P') || (*force == 'p'));

		TraceLog::debug("AutoTune", 0x1) << "Forced parallel mode is " << parallel << endl;
	}
	else
	{
    	measure  = true;
    	parallel = true;
	}

    count    = 0;
    sumOfDuration[0] = 0.0;
    sumOfDuration[1] = 0.0;
    sumOfSquaredDuration[0] = 0.0;
    sumOfSquaredDuration[1] = 0.0;
}


//-----------------------------------------------------------------------------
//
// Initializes the instance, specifying whether to record or not.
//
//-----------------------------------------------------------------------------

AutoTune::AutoTune(bool measure) : measure(measure)
{
	parallel = true;
	count    = 0;

	sumOfDuration[0] = 0.0;
	sumOfDuration[1] = 0.0;
	sumOfSquaredDuration[0] = 0.0;
	sumOfSquaredDuration[1] = 0.0;
}


//-----------------------------------------------------------------------------
//
// Start the timer. This method is only called from the start() method which
// first checks if timing measuring is enabled.
//
//-----------------------------------------------------------------------------

void AutoTune::startTimer()
{
	startTime = CpuTickTime::readCpuClockCount();
}


//-----------------------------------------------------------------------------
//
// Stop the timer. This method is only called from the stop() method which
// first checks if timing measuring is enabled.
//
//-----------------------------------------------------------------------------

void AutoTune::stopTimer()
{
	unsigned long long endTime = CpuTickTime::readCpuClockCount();

	double duration = endTime - startTime;

	// Skip the first run because it will distort the results.
	// So only record subsequent runs.

    if (count > 0)
    {
        sumOfDuration[parallel]        += duration;
        sumOfSquaredDuration[parallel] += duration*duration;
    }

	// Do the next measurement

	parallel = !parallel;
	if (parallel)
	{
		// If we have at least 3 measurements, then check to see if one
		// strategy is clearly quicker than the other.

		if (count >= 3)
		{
			double serialAverage   = sumOfDuration[0] / (double)count;
			double parallelAverage = sumOfDuration[1] / (double)count;

			double serialStDev   = stdev(sumOfDuration[0], sumOfSquaredDuration[0], count);
			double parallelStDev = stdev(sumOfDuration[1], sumOfSquaredDuration[1], count);

			double maxStDev = std::max(serialStDev, parallelStDev);

			TraceLog::debug("AutoTune", 0x1)
			 << "Serial average " << serialAverage
			 << " stdev " << serialStDev << endl;
			TraceLog::debug("AutoTune", 0x1)
			 << "Parallel average " << parallelAverage
			 << " stdev " << parallelStDev << endl;

			// Do we have a good idea which mode is quickest?

			if (serialAverage + maxStDev < parallelAverage)
			{
				TraceLog::debug("AutoTune", 0x1) << "Serial mode chosen" << endl;

				parallel = false;   // Do serial mode.
				measure  = false;	// We've decided, so don't measure anymore.
			}
			else if (parallelAverage + maxStDev < serialAverage)
            {
				TraceLog::debug("AutoTune", 0x1) << "Parallel mode chosen" << endl;

                parallel = true;	// Do parallel mode.
                measure  = false;	// We've decided, so don't measure anymore.
            }
            else if (count >= 30)
            {
				// We don't know for sure, but give up after 30 sets of
				// measurements and just pick whichever strategy has the
				// quickest average.

				if (parallelAverage < serialAverage)
					parallel = true;
				else
					parallel = false;

				TraceLog::debug("AutoTune", 0x1) << "Giving up, parallel mode is " << parallel << endl;

                measure  = false;	// We've decided, so don't measure anymore.
			}
		}

		++count;
	}
}


