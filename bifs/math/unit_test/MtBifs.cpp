#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>
#include <sys/time.h>

using namespace std;


static SITE siteList[MAX_SUPPORTED_SITES];
const int MaxTestedSites = 16;
const int MaxSize = 512*1024;

extern bool testcaseOnlyForceParallel;
extern bool testcaseOnlyForceSerial;


typedef std::map<int, std::map<int, int> > TimingResults;

TimingResults serialTimingResults;
TimingResults parallelTimingResults;
TimingResults optimalTimingResults;


//------------------------------------------------------------------------------
// 
// Returns micro-seconds.
// 
//------------------------------------------------------------------------------

inline int DiffTime(struct timeval &start, struct timeval &end)
{
	return (end.tv_sec-start.tv_sec)*1000000 + (end.tv_usec-start.tv_usec);
}


//------------------------------------------------------------------------------
// 
//------------------------------------------------------------------------------

static bool TimeAverage(TimingResults &timingResults)
{
	const double Seconds = 1.0;
	const double TestDuration = Seconds * 1000000.0;

	int count = 0;
	struct timeval start;
	struct timeval loop;
	struct timeval end;

	std::cout << "	2	4	8	16" << std::endl;

	for (unsigned int size = 256; size <= MaxSize; size *= 16)
	{
		std::cout << size << "\t";

		for (int numSites = 2; numSites <= MaxTestedSites; numSites *= 2)
		{
			utl_Sites::SetActiveSites(siteList, numSites);
			FloatM amplitude;

			// Initialize.

			int i = 1;
			for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil, ++i)
				amplitude[*sil] = i;

			// Do the operation (at least 50 times).

			FloatM average, peak;
			count = 0;
			int minDuration = MAXINT;

			gettimeofday(&start, 0);

			do
			{
				gettimeofday(&loop, 0);

				FloatM1D data = MATH.SineBin(UnsignedS(size), amplitude, 1);
				average = MATH.Average(data);
				peak    = MATH.Max(data);

				++count;
				gettimeofday(&end, 0);
			}
			while ((count < 50) || (DiffTime(start, end) < TestDuration));

			// Confirm the results.

			i = 1;
			for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil, ++i)
			{
				if ((average[*sil] > 1e-6) || (average[*sil] < -1e-6))
					return false;

				if ((peak[*sil] > i + 1e-6) || (peak[*sil] < i - 1e-6))
					return false;
			}

			// Print the duration.

			signed int averageDuration = DiffTime(start, end)/count;
			std::cout << averageDuration << "\t";
			timingResults[size][numSites] = averageDuration;
		}

		std::cout << std::endl;
	}

	return true;
}


//------------------------------------------------------------------------------
// 
//------------------------------------------------------------------------------

TEST(MultiThread)
{
	std::cout << std::endl << "Multi-Threaded" << std::endl;

	testcaseOnlyForceParallel = true;
	testcaseOnlyForceSerial   = false;

	CHECK(TimeAverage(parallelTimingResults));
}


//------------------------------------------------------------------------------
// 
//------------------------------------------------------------------------------

TEST(SingleThread)
{
	std::cout << std::endl << "Single-Threaded" << std::endl;

	testcaseOnlyForceParallel = false;
	testcaseOnlyForceSerial   = true;

	CHECK(TimeAverage(serialTimingResults));
}


//------------------------------------------------------------------------------
// 
//------------------------------------------------------------------------------

TEST(OptimalThread)
{
	std::cout << std::endl << "Optimal-Threaded" << std::endl;

	testcaseOnlyForceParallel = false;
	testcaseOnlyForceSerial   = false;

	CHECK(TimeAverage(optimalTimingResults));
}


//------------------------------------------------------------------------------
// 
//------------------------------------------------------------------------------

TEST(CompareResults)
{
	std::cout << std::endl << "Comparison" << std::endl;
	std::cout << "	2	4	8	16" << std::endl;

	for (unsigned int size = 256; size <= MaxSize; size *= 16)
	{
		std::cout << size << "\t";

		for (int numSites = 2; numSites <= MaxTestedSites; numSites *= 2)
		{
			int maximum = std::max(serialTimingResults[size][numSites], parallelTimingResults[size][numSites]);

			std::cout << (optimalTimingResults[size][numSites] < maximum ? "good" : "bad") << "\t";
		}

		std::cout << endl;
	}
}


//------------------------------------------------------------------------------
// 
// Support
// 
//------------------------------------------------------------------------------

static int reverse(int input)
{
	int output = 0;

	// Jumble the order of the sites.

	for (int i = 0; i < 4; ++i)
	{
		output <<= 1;

		if (input & 1)
			output |= 1;

		input >>= 1;
	}

	return output;
}


static bool SetupSites()
{
	for (int i = 0; i < MaxTestedSites; ++i)
		siteList[reverse(i)] = SITE(i+1);

	utl_Sites::SetLoadedSites(siteList, MaxTestedSites);

	return true;
}


//------------------------------------------------------------------------------
// 
// Lets go...
// 
//------------------------------------------------------------------------------

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);



