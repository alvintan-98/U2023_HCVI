/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

	Module: FX1_WFCBasePerResolver.cxx

	Created: Niraj Rangwala - January 11, 2005

	Purpose:
//
// UDIG note - This file is FX1 specific, these functions should be in an idriver

 ***************************************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <alloca.h>
#include <TestProg_Stage3.hxx>
#include <expr_func.hxx>
#include "UTL_ModelSupport.h"

#define MAX_NUMBER_OF_PARAMETERS 96

/* ***************************************************************************** */
/* Support functions */

extern const double EV_OPTIMUM_BASE_PER = (625e-12);
const double EV_MAXIMUM_BASE_PER =	(EV_OPTIMUM_BASE_PER / 0.98);
const double EV_PERIOD_ADDR_RATIO =	(32.0);
const double EV_NUM_BASE_CLOCKS =	(8.0);
const double EV_BASE_PER_DIVIDER =	(51.2e9);
const double EV_GCD_MIN_VALUE =		(EV_OPTIMUM_BASE_PER);
const double EV_CLK_TO_BASE_FREQ =	32.0;
const double EV_CLK_TO_MCLK_RATIO =	(EV_CLK_TO_BASE_FREQ * EV_PERIOD_ADDR_RATIO);
const double EV_CLK_TICKS_PER_HZ =	64.0;
const double EV_CLK_RESOLUTION =	(1.0 / EV_CLK_TICKS_PER_HZ);
const double EV_CLK_MAX_FREQ =          (1.0 / (EV_OPTIMUM_BASE_PER * EV_CLK_TO_BASE_FREQ));
const double EV_CLK_MIN_FREQ =          (1.0 / (EV_MAXIMUM_BASE_PER * EV_CLK_TO_BASE_FREQ));
				   /*     0    1    2    3    4    5    6    7    8 */
static double ev_FreqModeMulti[]    = { 1.0, 1.0, 1.0, 1.0, 2.0, 1.0, 3.0, 1.0, 4.0 };
static int64  ev_FreqModeMinTicks[] = { 512, 512, 256, 256, 256, 256, 256, 256, 256 };
#define EV_NUM_FREQ_MODES	(EV_DIM(ev_FreqModeMulti))

const double EV_1OVER_PER_ADDER =	(1.0/EV_PERIOD_ADDR_RATIO);
const double EV_OPTIMUM_BASE_FREQ =	(1.0/EV_OPTIMUM_BASE_PER);
const double EV_EFFECTIVE_CLK_RESO =	(EV_CLK_RESOLUTION*EV_CLK_TO_BASE_FREQ);
const double EV_1OVR_EFF_CLK_RESO =	(1.0/EV_EFFECTIVE_CLK_RESO);

static double ev_FGCD (double f1, double f2)
{
    double aa = (f1 < f2) ? f1 : f2;
    double bb = (f1 < f2) ? f2 : f1;
    if (aa == 0.0)
        return aa;
    while (bb > 1e-15) {
        double rem = fmod (aa, bb);
        aa = bb;
        bb = rem;
    }
    return aa;
}


	/* Calculates a multiplier that can be used to get best resolution for master
	   clock resolution in evm_find_freq function below. */
static double evCalcMultiplier(double cm, double bf, double cr)
{
   double max = cm * bf * cr;
   int range = 0;
   for (range = 32; range < 63; range++) {
        if (pow(2.0, (double)range) >= max)
            break;
   }
   return cr * pow(2.0, double(63 - range));
}

const double EV_RESO_MULTIPLIER =	evCalcMultiplier(EV_CLK_TO_MCLK_RATIO, EV_CLK_MAX_FREQ, EV_CLK_TICKS_PER_HZ);
const int64 EV_MAX_MCLK_BITS =		((int64)(EV_CLK_MAX_FREQ * EV_CLK_TO_MCLK_RATIO * EV_RESO_MULTIPLIER));
const int64 EV_MIN_MCLK_BITS =		((int64)(EV_CLK_MIN_FREQ * EV_CLK_TO_MCLK_RATIO * EV_RESO_MULTIPLIER));
const int64 EV_MCLK_RESO_BITS =		((int64)(EV_CLK_TO_MCLK_RATIO * (EV_RESO_MULTIPLIER / EV_CLK_TICKS_PER_HZ)));

/* This function will find a base frequency value (base frequency is one over the
base period) for a specified period frequency (one over user period). Because the
floating point math is so slow and can be prone to accumulated errors, this routine
was written to work on 64 bit integers instead. The frequencies of the master clock
(MCLK) and it's clock source (CLK) are multiplied by a large number to insure the
best possible resolution of the 64 bit integer. Since the resolution of the integer
is greater than the double precision floating point (52 bit mantissa), the errors
are smaller for the normal usage. This is not true for very slow periods because
there is no scaling. But the overall percentage of accuracy is constant. Using the
floating point methods, the slow periods were more accurate.
   There is also an issue of performance. Because the base frequency is a combination
of the master clock resolution and the period adder circuit, there is multiple answers
for every period. At the maximum rate of the tester, there is eight answers. At the
slowest rate, there is hundreds of thousands of answers. So the algorithm is iterative
and there is a timeout. That timeout won't take effect until you are at a period that
is one one hundred fiftyith (1 / 150) of the maximum period.
   Be very careful when changing anything in this routine!!!! */

// ***************************************************************************** 
// need to remove evVBP, evPrimaryPeriod - replace with MasterClock

ExprValueType utl_MasterClock( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS0_VA( num_args, args );
    ExprValueType ret = 0.0;
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    if ((num_args > 0) && MC.IsVariableClockUsed()) {
	if ((num_args != 1) || (args[0] -> GetValue() != 0.0)) {	// Period Adder mode will pass in one period set to 0.0
            std::vector<long double> pers(num_args);
            for (int ii = 0; ii < num_args; ii++)
                pers[ii] = args[ii] -> GetValue();
            int64 ticks = MC.SolvePeriods(num_args, &(pers.at(0)));
            ret.SetValue(ticks * 1.0);
	}
    }
    return ret;
}

// ***************************************************************************** 

ExprValueType utl_MasterClockMTD ( EXPR_FUNC_VARGS )
{
        // Parameters:
        //      args - array of gcd_periods to resolve
        // This function will interface with the UTL_MasterClockValues class
        // to calculate the best MasterClock setting to resolve the specified
        // gcd_period values. This interfaces to an MTD specific method on the
        // UTL_MasterClockValues class because the gcd_period values can be
        // much smaller than real period values so the minimum period protection
        // is transferred to the actual period calculation (GetRealPeriod call).
    EXTRACT_EXPR_FUNC_ARGS0_VA(num_args, args);
    ExprValueType ret = 0.0;
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    if ((num_args > 0) && MC.IsVariableClockUsed()) {
	if ((num_args != 1) || (args[0] -> GetValue() != 0.0)) {	// Period Adder mode will pass in one period set to 0.0
            std::vector<long double> pers(num_args);
            for (int ii = 0; ii < num_args; ii++)
                pers[ii] = args[ii] -> GetValue();
            int64 ticks = MC.SolveMTDPeriods(num_args, &(pers.at(0)));
            ret.SetValue(ticks * 1.0);
	}
    }
    return ret;
}


// ***************************************************************************** 

ExprValueType utl_HardwarePeriod ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS3( base_ticks, period, clock );
    ExprValueType ret = period;
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    int clock_usage = ((int)clock.GetValue() == 0) ? UTL_MC_T0Used : (UTL_MC_Cx_SyncUsed | UTL_MC_Cx_ASyncUsed);
    if (MC.UsageFlags & clock_usage) {
        int64 ticks = int64(base_ticks.GetValue());
        long double per = period.GetValue();
        ret.SetValue(MC.GetRealPeriod(ticks, per));
    }
    return ret;
}

// ***************************************************************************** 

ExprValueType utl_HardwarePeriodMTD ( EXPR_FUNC_ARGS )
{
        // Parameters:
        //      base_ticks - base period ticks which is returned from MasterClock calculation
        //      gcd_period - GCD of per Slice period values
        //      period - per Slice user period value
        //      clock - clock number, 0 (T0), 1 (C0), 2 (C1), 3 (C2), or 4 (C3)
        // This function will ratio the period_gcd to the master clock ticks using the UTL_MasterClock values.
        // It will then calculate the rounded number of steps between the user_period and the period_gcd.
        // Then it will return the return the real period_gcd (ratioed to MasterClock) times the steps.
    EXTRACT_EXPR_FUNC_ARGS4(base_ticks, gcd_period, period, clock);
    ExprValueType ret = period;
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    int clock_usage = ((int)clock.GetValue() == 0) ? UTL_MC_T0Used : (UTL_MC_Cx_SyncUsed | UTL_MC_Cx_ASyncUsed);
    if (MC.UsageFlags & clock_usage) {
        int64 ticks = static_cast<int64>(base_ticks.GetValue());
        long double gcd = gcd_period.GetValue();
        long double per = period.GetValue();
        long double multi = 1.0L;
        while(per < (MC.MinimumPeriod - 1e-15L)) {
            per *= 2.0L;
            multi *= 2.0L;
        }
        while (per < (gcd - 1e-15L))
            gcd /= 2.0;
        int ratio = static_cast<int>((per + (gcd / 2.0)) / gcd);
        long double rgcd = MC.GetRealPeriod(ticks, gcd);
        if (multi > 1.0L)
            rgcd /= multi;
        ret.SetValue(rgcd * ratio);
    }
    return ret;
}

// ***************************************************************************** 

ExprValueType utl_MinPer ( EXPR_FUNC_ARGS )
{
	// Parameters:
	// 	user_period
	// This function will insure the user period is at least as high as the minimum
	// period defined in the current Master Clock setup. This is needed because the
	// MPT instrument is specified in user period terms but the Master Clock needs
	// it to be in terms of Sequence Period so it correlates to the digital periods.
    EXTRACT_EXPR_FUNC_ARGS1(period);
    long double per = period.GetValue();
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    long double min_per = MC.MinimumPeriod - 1.0e-15;		// for rounding errors
    while (per < min_per)
        per *= 2.0;
    ExprValueType ret(static_cast<double>(per));
    return ret;
}

// ***************************************************************************** 

ExprValueType utl_ClockFrequency ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( base_ticks );
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    int64 ticks = int64(base_ticks.GetValue());
    ExprValueType ret = (double)MC.GetMasterClock(ticks);
    return ret;
}

// ***************************************************************************** 

ExprValueType utl_ClockPeriod ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( base_ticks );
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    int64 ticks = int64(base_ticks.GetValue());
    ExprValueType ret = (double)(1.0 / MC.GetMasterClock(ticks));
    return ret;
}

/* ***************************************************************************** */

double ev_VirtualBasePeriod (double primary_per, EVP_ExecutionMode exec_mode)
{
// This is a hack. The ev_VirtualBasePeriod function is called by the diag pattern load for the X-Series. This
// assumes X-Series and passes back the correct value in terms of the 625ps Base Period value.
    const UTL_MasterClockValues &MC = EV_CURTP -> GetMasterClock();
    int64 ticks = MC.CalcClockTicks(primary_per);
    long double master_clock = MC.GetMasterClock(ticks);
    long double base_per = 1.0 / (master_clock * 32);
    return base_per;
}

/* ***************************************************************************** */

ExprValueType ev_AutoRelatePerOfFrame ( EXPR_FUNC_VARGS )
{
    EXTRACT_EXPR_FUNC_ARGS4_VA( rfmode, base_per, ref_per, ref_fmode, NParams, evt_per_data );
    int ret_freq_mode = (int)rfmode.GetValue();
    double ret_Multi = ((ret_freq_mode >= 0) && (ret_freq_mode < EV_NUM_FREQ_MODES)) ? ev_FreqModeMulti[ret_freq_mode] : 1.0;
    double ret = ref_per.GetValue() * ret_Multi;
    if (NParams > 0) {
	int NPers = 1 + (NParams / 2);
    	double *Arr = (double *) alloca (NPers * sizeof(double));
	int ref_freq_mode = (int)ref_fmode.GetValue();
	double ref_Multi = ((ref_freq_mode >= 0) && (ref_freq_mode < EV_NUM_FREQ_MODES)) ? ev_FreqModeMulti[ref_freq_mode] : 1.0;
	Arr[0] = (ref_per.GetValue() * ref_Multi);
	int ii = 0;
	int arg = 0;
    	for (ii = 1; ii < NPers; ii++) {
	    const double val = evt_per_data[arg++]->GetValue();
	    int val_freq_mode = (int) evt_per_data[arg++]->GetValue();
	    double val_Multi = ((val_freq_mode >= 0) && (val_freq_mode < EV_NUM_FREQ_MODES)) ? ev_FreqModeMulti[val_freq_mode] : 1.0;
	    Arr[ii] = (val * val_Multi);
	}
	double gcd = Arr[0];				/* calculate GCD */
	for (ii = 1; ii < NPers; ii++) 
	    gcd = ev_FGCD (gcd, Arr[ii]);
	double PerRes = base_per.GetValue() / EV_PERIOD_ADDR_RATIO;
	if (gcd < PerRes) {				/* protect against too small GCD */
	    gcd = PerRes;
	}
	double real_gcd = ((unsigned int) ((gcd + (PerRes/2)) / PerRes)) * PerRes;
	ret = ((unsigned int) ((Arr[0] + 1e-15) / gcd)) * real_gcd;
    }
    return ExprValueType (ret / ret_Multi);
}

/* ***************************************************************************** */

#include <HSIO_TimingResolver.hxx>
#include <evHsioIterators.hxx>
#include <vector>

#ifndef TESTPROG_HXX
#endif

#ifndef CLOCKING_HXX
#include <Clocking.hxx>
#endif

// Waveforms are defined by the unique pgid. It is illegal to have pgids
// in the array with shared pins, or pgids sharing the same Lapis.

// This is the packed fbDiv, inDiv, and subrate accessor for the HSIO resolver...
int32  hsioResolver::Get_M_N_SubRate (const int wf_index,
				      const int num_wfs,
				      const int *PgidArray,
				      const double *WaveformArray,
				      const bool *PPArray)
{
    if (wf_index >= num_wfs)
        return 0;

    // Check for legal period setting. The GUI calls us with partially filled in
    // lines, and the period will come in as 0 when this happens.
    double wf_period = WaveformArray[wf_index];
    if ((wf_period > (User_Period_Hi_Limit + 1e-17)) || (wf_period < HsUi_Lo_Limit)) { // added 1e-17 to compensate for rounding floating-point errors
	return 0;
    }


    float64 myRefPer = GetRefClkPeriod (wf_index, num_wfs, PgidArray,
					WaveformArray, PPArray);
    int32 packedVal = 0;

    // Find the closest refPeriod to myRefPer in the setting list.
    // Then retrieve the associated data.
    SortedLapisSettings::iterator it = LapisSettings[wf_index].begin();
    SortedLapisSettings::iterator prevIt = LapisSettings[wf_index].begin();
    if (LapisSettings[wf_index].size() == 0) return 0;	// Zero entries
    ++it;
    for ( ; it != LapisSettings[wf_index].end(); ++it, ++prevIt) {
	if (it->refPeriod >= myRefPer) {
	    // the settings are in ascending order, so either the previous
	    // or this refperiod is best match.
	    if ((it->refPeriod - myRefPer) < (myRefPer - prevIt->refPeriod)) {
		// This refPeriod is best...
		packedVal  = ((it->fbDiv << 16) & 0x00FF0000);
		packedVal |= ((it->inDiv << 8)  & 0x0000FF00);
		packedVal |= (it->subRate       & 0x000000FF);
	    } else {
		// Previous refPeriod is best...
		packedVal  = ((prevIt->fbDiv << 16) & 0x00FF0000);
		packedVal |= ((prevIt->inDiv << 8)  & 0x0000FF00);
		packedVal |= (prevIt->subRate       & 0x000000FF);
	    }
	    break;
	}
    }

    return packedVal;
}

// This is the reference period accessor for the HSIO resolver...
double hsioResolver::GetRefClkPeriod (const int wf_index,
				      const int num_wfs,
				      const int *PgidArray,
				      const double *WaveformArray,
				      const bool *PPArray)
{
    if (wf_index >= num_wfs)
        return 0;

    // Check for legal period setting. The GUI calls us with partially filled in
    // lines, and the period will come in as 0 when this happens.
    double wf_period = WaveformArray[wf_index];
    if ((wf_period > (User_Period_Hi_Limit + 1e-17)) || (wf_period < HsUi_Lo_Limit)) { // added 1e-17 to compensate for rounding floating-point errors
	return 0;
    }
    // There is a pgid given per WF period value.  If the pgid's have an
    // instrument intersection there is entanglement, i.e. two WFs per hsio.

    // Initialize the lapis setting storage.
    for (int i=0; i < EV_HSIO_MAX_SD_NUM; ++i) {
	LapisSettings[i].clear();
    }

    // First thing to do is fill in the wf data array with PP and entanglement status.
    wfData *wfdArray = new wfData[num_wfs];

    // Initialize the map values
    for (int i=0; i < num_wfs; ++i) {
	wfdArray[i].period = WaveformArray[i];
	wfdArray[i].PP = PPArray[i];
    }

    ev_SiteInfo &loaded_sites = EV_CURTP -> GetLoadedSites ();
      // Fill in the Lapis map
    for (int i=0; i < num_wfs; ++i) {
	int chnl;
	evHsioIterator Loop(PgidArray[i], evHsioIterator::ev_hsio_chan_grp_16, &loaded_sites);	// per lapis
	while ((chnl = Loop.Next()) != TR_NULL_PIN ) {
	    wfdArray[i].lapisMap.set (evHsioIterator::getLapisNum(chnl));
	}
    }

    // Now fill in the entanglement map
    for (int i=0; i < num_wfs; ++i) {
	for (int j=0; j < num_wfs; ++j) {
	    if (i == j) continue;
	    // ! WFs may not share a lapis!
	    std::bitset<EV_HSIO_MAX_SD_NUM> overlap = wfdArray[i].lapisMap & wfdArray[j].lapisMap;
		if (overlap.any ()) { delete []wfdArray; return TR_NO_FLOAT;}
	    // Look at all the slots, record the entanglements
	    for (int k=0; k < EV_HSIO_MAX_SD_NUM; k+=2) {
		if ((wfdArray[i].lapisMap.test (k) || wfdArray[i].lapisMap.test (k + 1))&&
		    (wfdArray[j].lapisMap.test (k) || wfdArray[j].lapisMap.test (k + 1))) {
		    // Two WFs, one slot. We are entangled with "j".
		    wfdArray[i].tangleMap.set (j);
		}
	    }
	}
    }

    // Now we have the entanglement map.
    // We'll handle the simple case first...
    if (wfdArray[wf_index].tangleMap.any () == false) {
	// This waveform is not entangled. PP status is unimportant.
	// Return the first refPeriod in the Lapis setting list.
	wfResolver (wf_index, wfdArray[wf_index].period);
	delete []wfdArray;
	return LapisSettings[wf_index].begin()->refPeriod;
    }

    // If we're still here, this WF is entangled, we do the expensive resolver...
    // A little compromise philosophy - if there is compromise error,
    // ur not doin it right! The user is driving a Serdes instrument
    // here, and should be using equations to ratio his WF sets, which
    // should result in zero error.

    // First get the map of lapis settings for the requested WF
    wfResolver (wf_index, wfdArray[wf_index].period);

    //Now get the  map of lapis settings for the entangled WFs
    for (int i=0; i < EV_HSIO_MAX_SD_NUM; ++i) {
	if (wfdArray[wf_index].tangleMap.test (i) == false) continue;
	// wf_index and "i" are tangled. Get the settings for "i".
	wfResolver (i, wfdArray[i].period);
    }

    // Now we have all the LapisSettings needed to average the error.
    // Accumulate the refclk error from each tangled wf and store it.
    addRefClkErr (wf_index, wfdArray[wf_index].tangleMap);

    // Now the WF denoted by wf_index has an error term for
    // each refPeriod. Sort by err and find the best choice.
    std::map<float64, float64> sortedErrs;
    for (SortedLapisSettings::iterator wfIt = LapisSettings[wf_index].begin();
	 wfIt != LapisSettings[wf_index].end(); ++wfIt) {
	sortedErrs.insert(std::make_pair(wfIt->refPerErr, wfIt->refPeriod));
    }

    // The map is sorted in ascending order, so the first element is the
    // best choice. Given the best refPeriod in terms of the wf_index,
    // find out how to compromise based on PP status.
    float64 bestRefPeriod = sortedErrs.begin()->second;
    // For efficiency, return the best refPeriod now if error is < 1 lsb.
    if (sortedErrs.begin()->first < (bestRefPeriod / DDS_Steps)) 
	{
		delete []wfdArray;
		return bestRefPeriod;
	}

    std::vector<float64> refPPPeriods;
    std::vector<float64> refPeriods;
    // Save the refPeriods for averaging.
    if (wfdArray[wf_index].PP)   refPPPeriods.push_back(bestRefPeriod);
    else 			   refPeriods.push_back(bestRefPeriod);


    // For every entangled WF, find the closest refPeriod to our wf_index best period.
    // Then average WRT the PP rules
    for (int i=0; i < EV_HSIO_MAX_SD_NUM; ++i) {
	if (wfdArray[wf_index].tangleMap.test (i) == false) continue;

	SortedLapisSettings::iterator entIt = LapisSettings[i].begin();
	SortedLapisSettings::iterator prevEntIt = LapisSettings[i].begin();
	if (LapisSettings[i].size() == 0) { delete []wfdArray; return TR_NO_FLOAT;}	// Zero entries
	++entIt;  // Advance main iterator one past "prev" iterator.

	for (; entIt != LapisSettings[i].end(); ++entIt, ++prevEntIt) {
	    if (entIt->refPeriod >= bestRefPeriod) {
		// the settings are in ascending order, so either the previous
		// or this refperiod is best match
		if ((entIt->refPeriod - bestRefPeriod) < (bestRefPeriod - prevEntIt->refPeriod)) {
		    if (wfdArray[i].PP)   refPPPeriods.push_back(entIt->refPeriod);
		    else 		    refPeriods.push_back(entIt->refPeriod);
		} else {
		    if (wfdArray[i].PP)   refPPPeriods.push_back(prevEntIt->refPeriod);
		    else 		    refPeriods.push_back(prevEntIt->refPeriod);

		}
		break;
	    }
	}
    }
    // deallocate the wfdArray, as no longer needed
    delete []wfdArray;

    // The rules: (both waveforms PP - average the refclk error)
    //     	  (one waveform PP - all error on the other waveform)
    //            (no waveforms PP - average the refclk error)

    // We have two vectors, one for PP and one for the others. If the PP vector has refPeriods,
    // average them and ignore the others, otherwise average the others.
    if (refPPPeriods.size()) {
	bestRefPeriod = 0.0;
	for (std::vector<float64>::iterator it = refPPPeriods.begin();
	     it != refPPPeriods.end(); ++it) {
	    bestRefPeriod += *it;
	}
	bestRefPeriod /= (float64) refPPPeriods.size();
    } else {
	bestRefPeriod = 0.0;
	for (std::vector<float64>::iterator it = refPeriods.begin();
	     it != refPeriods.end(); ++it) {
	    bestRefPeriod += *it;
	}
	bestRefPeriod /= (float64) refPeriods.size();
    }

    return bestRefPeriod;
}


// addRefClkErr
//
// adds the refClk error term for each tangled waveform and
// stores this in the primary waveforms period error var. This can then be
// used to determine which refClk choice produces the lowest aggregate error.
void hsioResolver::addRefClkErr (int wf, std::bitset<EV_HSIO_MAX_SD_NUM> &tangle) {

    // WF is entangled with the WF(s) indicated in tangle.
    // Find the best refclk from the groups of settings.
    for (int i=0; i < EV_HSIO_MAX_SD_NUM; ++i) {
	if (tangle.test (i) == false) continue;

	SortedLapisSettings::iterator entIt = LapisSettings[i].begin();
	SortedLapisSettings::iterator prevEntIt = LapisSettings[i].begin();
	if (LapisSettings[i].size() == 0) return;	// Zero entries
	++entIt;  // Advance main iterator one past "prev" iterator.

	for (SortedLapisSettings::iterator wfIt = LapisSettings[wf].begin();
	     wfIt != LapisSettings[wf].end(); ++wfIt) {
 	    for (; entIt != LapisSettings[i].end(); ++entIt, ++prevEntIt) {
		if (entIt->refPeriod >= wfIt->refPeriod) {
		    // the settings are in ascending order, so either prevRef
		    // or this refperiod is best match
		    if ((entIt->refPeriod - wfIt->refPeriod) < fabs(wfIt->refPeriod - prevEntIt->refPeriod)) {
			wfIt->refPerErr += (entIt->refPeriod - wfIt->refPeriod);
			TR_DEBUG3 (PSEQ_SUPPORT, BIT_13, 0,
				   "WF# %d, wfRefPeriod: %sS  entRefPer: %sS  1st match",
				   wf, feng (wfIt->refPeriod), feng (entIt->refPeriod));
		    } else {
			wfIt->refPerErr += fabs(wfIt->refPeriod - prevEntIt->refPeriod);
			TR_DEBUG3 (PSEQ_SUPPORT, BIT_13, 0,
				   "WF# %d, wfRefPeriod: %sS  entRefPer: %sS  2nd match",
				   wf, feng (wfIt->refPeriod), feng (prevEntIt->refPeriod));
		    }
		    break;
		}
	    }
	    // If wfIt is the longer list we need to make sure the
	    // last wfIt refPeriods are not chosen.
	    if (entIt == LapisSettings[i].end()) wfIt->refPerErr = 9999; // Huge error
	}
    }
    if (TR_DEBUG(PSEQ_SUPPORT, BIT_13, 0)) {
	for (SortedLapisSettings::iterator wfIt = LapisSettings[wf].begin();
	     wfIt != LapisSettings[wf].end(); ++wfIt) {
	    TR_DEBUG3 (PSEQ_SUPPORT, BIT_13, 0,
		       "WF# %d, refPeriod: %sS  refPerErr: %sS", wf, feng (wfIt->refPeriod), feng (wfIt->refPerErr));
	}
    }

}


// Given a user period, generate a map of possible settings.
// Refclk periods are sorted from shortest to longest.
// Output is stored in the global waveform setting maps[16].
// There are a maximum of 16 lapii, and thus 16 WFs, per system.
void hsioResolver::wfResolver (int wfNum, float64 wf)
{
    using namespace std;

    // Limit check
    if ((wf > User_Period_Hi_Limit) || (wf < HsUi_Lo_Limit)) wf = User_Period_Hi_Limit;

    // Get the subrate setting that works for this user period
    int32 subrate = getSubRate(wf);
    // Get the high speed UI that Lapis will be running.
    float64 HsUi = wf / (float64)(1 << subrate);
    //	for each lapis m/n, do we have a legal group of settings?
    int32 inDiv = MinLapisInDiv;
    // For a std::set, the indentical ratios not in least terms will not be stored,
    // as there will already be an entry for that particular refPeriod. For example,
    // we prefer 8/2 to 16/4, because the PFD period is larger, thus the jitter smaller.
    for (; inDiv <= MaxLapisInDiv; ++inDiv) {
	int32 fbDiv = MinLapisFbDiv;
	for (; fbDiv <= MaxLapisFbDiv; ++fbDiv) {
	    // period:   refPer = sysPer * ((2 * M_Count) / N_Count);
	    // Test if DDS period is in range.
	    double refPeriod = HsUi * ((2 * fbDiv) / inDiv);
	    if ((refPeriod < DDS_Lo_Limit) || (refPeriod > DDS_Hi_Limit)) continue;

	    // period:   pfdPer = refPer *  N_Count;
	    // Test if PFD period is in range.
	    double pfdPeriod = refPeriod * inDiv;
	    if ((pfdPeriod < PFD_Lo_Limit) || (pfdPeriod > PFD_Hi_Limit)) continue;
	    // Test for jittery PFD period.
	    bool jittery = false;
	    if (pfdPeriod > PFD_Jit_Limit) jittery = true;

	    // We now have a set of Lapis settings that could work, save them for the resolver.
	    // inDiv, fbDiv, subrate, refPeriod, jittery.
	    LapisSetting ls(refPeriod,
			    inDiv,
			    fbDiv,
			    subrate,
			    jittery);

	    LapisSettings[wfNum].insert(ls);

	}
    }
}

// Find the subrate value that puts the user period within the HsUi limits
int32 hsioResolver::getSubRate (float64 userPeriod)
{

    int32 subrate = 0;
    while ((userPeriod > HsUi_Hi_Limit) && (subrate < 6)) {
	userPeriod /= 2.0;
	++subrate;
    }
    return subrate;
}


// ---------------------------------------------------------------------------

ExprValueType ev_HsioClkPeriod (EXPR_FUNC_VARGS)
{
    EXTRACT_EXPR_FUNC_ARGS1_VA (param1, num_params, params);
    ExprValueType final_result = 0.0;    // default return value
    int wf_index = (int)(param1.GetValue ());
    int num_wfs = num_params / 3;
    TR_DEBUG3 (PSEQ_SUPPORT, BIT_12, 0, "ev_HsioClkPeriod - wf_index: %d, num_params: %d, num_wfs: %d", wf_index, num_params, num_wfs);
    if (num_wfs > 0) {
	int    *wf_pgid_array   = (int    *) alloca (num_wfs * sizeof(int));
	double *wf_period_array = (double *) alloca (num_wfs * sizeof(double));
	bool   *wf_pp_array     = (bool   *) alloca (num_wfs * sizeof(bool));
	for (int index = 0; index < num_wfs; index++) {
	    wf_pgid_array  [index] =    (int)(params[(index * 3) + 0] -> GetValue ());
	    wf_period_array[index] = (double)(params[(index * 3) + 1] -> GetValue ());
	    wf_pp_array    [index] =   (bool)(params[(index * 3) + 2] -> GetValue ());
	    TR_DEBUG4 (PSEQ_SUPPORT, BIT_12, 0, "  Pgid: %d, Period: %sS (%sHz), PP: %d", wf_pgid_array[index], feng (wf_period_array[index]), feng (1.0 / wf_period_array[index]), wf_pp_array[index]);
	} // for (int index = 0; ...)
	hsioResolver hsioResolverObject;
	final_result = hsioResolverObject.GetRefClkPeriod (wf_index, num_wfs, wf_pgid_array, wf_period_array, wf_pp_array);
    } // if (num_wfs > 0)
    TR_DEBUG2 (PSEQ_SUPPORT, BIT_12, 0, "  final_result: %sS (%sHz)", feng((double)(final_result.GetValue ())), feng(1.0 / (double)(final_result.GetValue ())));
    return (final_result);
} // ev_HsioClkPeriod ()

// ---------------------------------------------------------------------------

ExprValueType ev_HsioMNSubRate (EXPR_FUNC_VARGS)
{
    EXTRACT_EXPR_FUNC_ARGS1_VA (param1, num_params, params);
    ExprValueType final_result = 0;    // default return value
    int wf_index = (int)(param1.GetValue ());
    int num_wfs = num_params / 3;
    TR_DEBUG3 (PSEQ_SUPPORT, BIT_13, 0, "ev_HsioMNSubRate - wf_index: %d, num_params: %d, num_wfs: %d", wf_index, num_params, num_wfs);
    if (num_wfs > 0) {
	int    *wf_pgid_array   = (int    *) alloca (num_wfs * sizeof(int));
	double *wf_period_array = (double *) alloca (num_wfs * sizeof(double));
	bool   *wf_pp_array     = (bool   *) alloca (num_wfs * sizeof(bool));
	for (int index = 0; index < num_wfs; index++) {
	    wf_pgid_array  [index] =    (int)(params[(index * 3) + 0] -> GetValue ());
	    wf_period_array[index] = (double)(params[(index * 3) + 1] -> GetValue ());
	    wf_pp_array    [index] =   (bool)(params[(index * 3) + 2] -> GetValue ());
	    TR_DEBUG4 (PSEQ_SUPPORT, BIT_13, 0, "  Pgid: %d, Period: %sS (%sHz), PP: %d", wf_pgid_array[index], feng (wf_period_array[index]), feng (1.0 / wf_period_array[index]), wf_pp_array[index]);
	} // for (int index = 0; ...)
	hsioResolver hsioResolverObject;
	final_result = hsioResolverObject.Get_M_N_SubRate (wf_index, num_wfs, wf_pgid_array, wf_period_array, wf_pp_array);
    } // if (num_wfs > 0)
    TR_DEBUG1 (PSEQ_SUPPORT, BIT_13, 0, "  final_result: %08x", (int)(final_result.GetValue ()));
    return (final_result);
} // ev_HsioMNSubRate ()

// ---------------------------------------------------------------------------

ExprValueType ev_HsioHardwarePeriod (EXPR_FUNC_ARGS)
{
    EXTRACT_EXPR_FUNC_ARGS2 (HsioRefClkPeriod, HsioMNSubRate);
    double ref_clk_period   = (double)(HsioRefClkPeriod.GetValue ());
    int    hsio_m_n_subrate =    (int)(HsioMNSubRate.GetValue ());
    TR_DEBUG3 (PSEQ_SUPPORT, BIT_14, 0, "ev_HsioHardwarePeriod -  HsioRefClkPeriod: %sS (%sHz), HsioMNSubRate: 0x%08x", feng (ref_clk_period), feng (1.0 / ref_clk_period), hsio_m_n_subrate);
    int fbDiv   = (hsio_m_n_subrate >> 16) & 0x0F;
    int inDiv   = (hsio_m_n_subrate >>  8) & 0x0F;
    int subRate = (hsio_m_n_subrate >>  0) & 0xFF;
    int subDiv =  (1 << subRate);
    TR_DEBUG3 (PSEQ_SUPPORT, BIT_14, 0, "  inDiv: %d, fbDiv: %d, subDiv: %d", inDiv, fbDiv, subDiv);
    // Compute the actual period back from RefClk and M/N/SubRate values
    ExprValueType final_result = (ref_clk_period * inDiv * subDiv) / (2 * fbDiv);
    TR_DEBUG2 (PSEQ_SUPPORT, BIT_14, 0, "  final_result: %sS (%sHz)", feng((double)(final_result.GetValue ())), feng(1.0 / (double)(final_result.GetValue ())));
    return (final_result);
} // ev_HsioHardwarePeriod ()

// ---------------------------------------------------------------------------

ExprValueType ev_HsioRatioPeriod (EXPR_FUNC_ARGS)
{
    EXTRACT_EXPR_FUNC_ARGS3 (HsioUserPeriod, DigitalUserPeriod, DigitalActualPeriod);
    double hsio_user_period      = (double)(HsioUserPeriod.GetValue ());
    double digital_user_period   = (double)(DigitalUserPeriod.GetValue ());
    double digital_actual_period = (double)(DigitalActualPeriod.GetValue ());
    TR_DEBUG6 (PSEQ_SUPPORT, BIT_15, 0, "ev_HsioRatioPeriod - HsioUserPeriod: %sS (%sHz), DigitalUserPeriod: %sS (%sHz), DigitalActualPeriod: %sS (%sHz)", feng (hsio_user_period), feng (1.0 / hsio_user_period), feng (digital_user_period), feng (1.0 / digital_user_period), feng (digital_actual_period), feng (1.0 / digital_actual_period));
    // Compute the HSIO Ratio Period based on the User/Actual values
    ExprValueType final_result = (hsio_user_period / digital_user_period) * digital_actual_period;
    TR_DEBUG2 (PSEQ_SUPPORT, BIT_15, 0, "  final_result: %sS (%sHz)", feng((double)(final_result.GetValue ())), feng(1.0 / (double)(final_result.GetValue ())));
    return (final_result);
} // ev_HsioRatioPeriod ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
/* ***************************************************************************** */

ExprValueType
WFC_HardwarePeriodOf ( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS1( PrimaryPeriod );
    ExprValueType ret = PrimaryPeriod;
    if (PrimaryPeriod.GetValue() != TR_NO_FLOAT) {
	double activeBasePeriod = EV_CURTP -> Stage3 () -> GetBasePeriod ();
        //	EVW_WFCompiler::ev_HardwarePeriod (PrimaryPeriod.GetValue(), activeBasePeriod);
    }
    return (ret);
}

/* ***************************************************************************** */
