/////////////////////////////////////////////////////////////////////////////
// Name:        rts_test.h
// Purpose:     Test class
// Author:      James Kondel
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_TEST_H
#define RTS_TEST_H

#include "rts_globals.h"
#include <iostream>
#include <vector>

class RTSPrefs;

using namespace std;

// This is a single parametric test. Either from a PTR or a MPR broken down into multiple PTR's

// NOTE:  This class must be kept "light", as it's re-arranged when sorting 
//        columns in the gui.  Avoid using large data structures!
class xTest
{
	public:
		xTest(RTSPrefs *prefs);
		~xTest();

		void CalcRunningStats();
		
		unsigned int	index;

		unsigned int 	tnum;	    				/* Test Number */
		double 			llim;						/* Lower limit */
		double 			hlim;						/* Higher limit */
		double 			mean;						/* Mean */
		double 			mean_linear;				/* Mean in linear terms */
		double			range;						/* Range */
		double 			std;						/* Std Dev */
		double 			min;						/* Min */
		double 			max;						/* Max */
		double 			cp;							/* Cp */
		double 			cpk;						/* Cpk */
		unsigned int	failCount;					/* Number of failures */
		string  		units; 						/* Units */
		string  		tname;	 					/* Dlog string */
//		float			runningSum;					/* Keep running sum to speed up stats calc */
		char  			common_scale;
		bool			decibel_flag;				/* Are units in dB? */
		bool			milli_decibel_flag;			/* Are units in mdB? */
		unsigned char 	llimFlag;					/* TRUE if lower limit not present */
		unsigned char 	hlimFlag;					/* TRUE if upper limit not present */
		unsigned char	optional_data_added;  		/*1 = we have data, 0= we dont have data*/
		double 			diff_accum;  		  		// For stats calculations
		vector <float>	resultAry; 		  		  	// Array of results
		
		unsigned int GetRuns() const {return(runs);};
		unsigned int GetValidRuns() const {return(runs-invalid_runs);}; // Runs that weren't NAN
		bool GetResultByRun(const unsigned int &run, float &value);
		bool AddResult(const float &result, const unsigned int &siteRuns, const unsigned int &siteNum);
		
	private:
        RTSPrefs       *m_prefs;
		unsigned int 	runs;					/*Number of times this test has run*/
		unsigned int	invalid_runs; 			/*If a test is NAN then we consider this an invalid run. No sense in calculating stats for NAN */
};




#endif /*TEST_H_*/
