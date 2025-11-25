/////////////////////////////////////////////////////////////////////////////
// Name:        rts_test.cpp
// Purpose:     Test class
// Author:      James Kondel
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#include "rts_test.h"
#include "rts_prefs.h"
#include <algorithm>

xTest::xTest(RTSPrefs *prefs)
    : m_prefs(prefs)
{
//    failAry.clear();
    resultAry.clear();
    index       = 0;	        // Index
    tnum        = 0;	    	// Test Number
    llim        = 0.0;			// Lower limit
    hlim        = 0.0;			// Higher limit
    mean        = 0.0;			// Mean
    mean_linear = 0.0;			// Mean in linear terms
    range       = 0.0;			// Range
    std         = 0.0;			// Std Dev
    min         = 0.0;			// Min
    max         = 0.0;			// Max
    cp          = 0.0;			// Cp
    cpk         = 0.0;			// Cpk
    failCount   = 0;			// Number of failures
    units       = "";  			// Units
    tname       = "";  			// Dlog string
    common_scale = 0;
    decibel_flag		= false;// Are units in dB?
    milli_decibel_flag  = false;// Are units in mdB?
    llimFlag    = 1;			// TRUE if lower limit not present
    hlimFlag    = 1;			// TRUE if upper limit not present
    runs        = 0;			// Number of times this test has run
    invalid_runs = 0;
    optional_data_added = 0;
    diff_accum = 0;
}


xTest::~xTest()
{
//	failAry.clear();
	resultAry.clear();
}


bool xTest::AddResult(const float &result, const unsigned int &siteRuns, const unsigned int &siteNum)
{
    bool       failFlag     = false;
    signed int       runsBefore   = resultAry.size();
    signed int       siteRunsLong = (signed int)siteRuns;

    // Fill any holes in the array from prior fast binning (including for ALL_SITES)
    if (siteRunsLong - runsBefore > 1)
    {
        for (signed int i=0; i < (siteRunsLong-runsBefore-1); ++i)
        {
            resultAry.push_back(NAN);
            ++invalid_runs;
        }
    }

    // Add the new result
    resultAry.push_back(result);

    runs = resultAry.size(); // Update the class variable

    // Increment fails
    // If ALL_SITES and it failed, set the fail flag
    if (siteNum == ALL_SITES_SITE_NUM)
    {
        // Check if it failed
        if (result > hlim || result < llim)
        {
            ++failCount;
            failFlag = true;
        }
    }
    else // Regular site
    {
        if (result > hlim || result < llim)
        {
            ++failCount;
            failFlag = true;
        }
    }

    // Find the max and the min
    if (GetValidRuns() == 1)
    {
        max   = result;
        min   = result;
        range = fabs(max-min);
    }
    if(result > max)
    {
        max   = result;
        range = fabs(max-min);
    }
    else if(result < min)
    {
        min   = result;
        range = fabs(max-min);
    }
 
    CalcRunningStats();

    return (failFlag);
}


/*
 *
 */
void xTest::CalcRunningStats()
{
    double diff = 0.0;
    double diff_linear = 0.0;
    double variance = 0.0;
    double cpk1 = 0.0, cpk2 = 0.0;
    double upperlimit, lowerlimit;
    double num_chk = 0.0;
	
	if(runs>0)
	{
        double runValue = resultAry[runs-1];

		if (!std::isnan(runValue)) //IF we find a result == to NAN then we wont include it in the stats calc
		{
            diff = runValue - mean;

            // Check if units are in dB
            if ((decibel_flag || milli_decibel_flag) && m_prefs && m_prefs->GetLinearizeDb())
            {
                double scaleFactor = 10.0;

                if (milli_decibel_flag)
                    scaleFactor = 10000;

                // Convert mean to linear
                diff_linear = std::pow(10, runValue/scaleFactor) - mean_linear;
                mean_linear = mean_linear + diff_linear/(double)(runs - invalid_runs);
                mean        = scaleFactor*std::log10(mean_linear + 1e-150);
            }
            else
            {
                // Welford's algorithm
                mean = mean + diff/(double)(runs - invalid_runs);	//invalid runs is the number of NAN results found, which we wont include in stats
            }

            diff_accum += diff*(runValue - mean);
            variance = diff_accum/((double)(runs - invalid_runs -1));
			std      = sqrt(variance);

			/* If user accidentally has lower limit > upper limit, swap them */
			if (hlim < llim){
				upperlimit = llim;
				lowerlimit = hlim;
				llim = lowerlimit;
				hlim = upperlimit;
			}

			upperlimit = hlim;
			lowerlimit = llim;

			// Cp & Cpk
			cpk1 = (upperlimit - mean)/(3.0 * std);
			cpk2 = (mean - lowerlimit)/(3.0 * std);

			if (llimFlag){
				cpk = cpk1;
				cp  = cpk;		// If one-sided limit, copy Cpk into Cp
			}
			else{
				if (hlimFlag){
					cpk = cpk2;
					cp  = cpk;	// If one-sided limit, copy Cpk into Cp
				}
				else {
					cp =  (upperlimit - lowerlimit)/(6.0*std);

					if (cpk2 < cpk1)
					{
						cpk = cpk2;

					}else
					{
						cpk = cpk1;
					}
				}
			}
			/*
			 * Check results for +/-INF or NaN
			 */
			if (std::isnan(mean))
				mean = 0.0;
			if (std::isnan(std))
				std = 0.0;
			if (std::isnan(cpk))
				cpk = -MAX_CP_CPK;
			if (std::isnan(cp))
				cp  = -MAX_CP_CPK;
			// Cp
			num_chk = std::isinf(cp);
			if (num_chk == 1 || num_chk == -1)
				cp = MAX_CP_CPK * num_chk;
			// Cpk
			num_chk = std::isinf(cpk);
			if (num_chk == 1 || num_chk == -1)
				cpk = MAX_CP_CPK * num_chk;
		}
		else		//If we find a NAN result, flag it as invalid
		{
			++invalid_runs;
		}
	}
}


/*
 * Get the value of a particular run (expects run number to begin with 1)
 * Returns:
 *   true:  If the result exists
 *   false: Otherwise
 */
bool xTest::GetResultByRun(const unsigned int &run, float &value)
{
    // Check if the run is out-of-bounds
    if (run == 0)
        return (false);
        
    if ((run > resultAry.size()) || isnan(resultAry[run-1]))
        return (false);
    else
    {
        value = resultAry[run-1];
        return (true);
    }
}
