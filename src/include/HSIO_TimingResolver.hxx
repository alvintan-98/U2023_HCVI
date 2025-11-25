#ifndef HSIO_TimingResolver_hxx
#define HSIO_TimingResolver_hxx
//------------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2010.  All rights reserved.
//
// File: Hsio_TimingResolver.hxx
//
// Created:  Ted Johns,  April, 2010
//
// Purpose: Resolve waveforms to Hsio resources.
//
// History:
//
//
//------------------------------------------------------------------------------

#include <tester_config.h>
#include <set>
#include <map>
#include <bitset>

static const double HsUi_Lo_Limit			= 156.25e-12;
static const double HsUi_Hi_Limit 			= 312.50e-12;
static const double DDS_Lo_Limit 			= 1.999999999999999999e-9;
static const double DDS_Hi_Limit 			= 4.000000000000000001e-9;
static const double PFD_Lo_Limit			= 3.635865192299092088e-9;	// 275.0377 MHz
static const double PFD_Jit_Limit	        	= 1.00e-8; 			// 100.0000 MHz
static const double PFD_Hi_Limit 			= 1.818238018266019132e-8;	// 54.9983 MHz
static const double User_Period_Hi_Limit		= 10.0e-9;
static const int32  MinLapisInDiv			= 2;
static const int32  MaxLapisInDiv			= 10;
static const int32  MinLapisFbDiv			= 3;
static const int32  MaxLapisFbDiv			= 31;

static const int32  DDS_Steps				= 0x10000;			// 16 bit resolution (65536 steps)

class wfData {
public:
    wfData() :
	period(0.0),
	lapisMap(),
	tangleMap(),
	PP(false)
    { /* Intentionally left blank */ }

    float64 period;
    std::bitset<EV_HSIO_MAX_SD_NUM> lapisMap;
    std::bitset<EV_HSIO_MAX_SD_NUM> tangleMap;
    bool PP;
};

class LapisSetting {

public:

    LapisSetting(float64 refPeriod,
		 int32 inDiv,
		 int32 fbDiv,
		 int32 subRate,
		 bool  jittery) :
	refPeriod(refPeriod),
	inDiv(inDiv),
	fbDiv(fbDiv),
	subRate(subRate),
	jittery(jittery) {refPerErr = 0.0;}

    float64 refPeriod;
    int32   inDiv;
    int32   fbDiv;
    int32   subRate;
    bool   jittery;

    mutable float64 refPerErr;	// Never to be part of the sort method

};


// Order the Lapis settings in the set to simplify the final sort.
class LapisSettingSort {
public:
    bool operator() (const LapisSetting& setting1,
		     const LapisSetting& setting2) const {
	    return (setting1.refPeriod < setting2.refPeriod);
    }
};

typedef std::set<LapisSetting, LapisSettingSort> SortedLapisSettings;

class hsioResolver {

public:

    // Return the DDS reference period for a given waveform (user period).
    double GetRefClkPeriod (const int wf_index,
			    const int num_wfs,
			    const int *PgidArray,
			    const double *WaveformArray,
			    const bool *PPArray);

    // Return the packed inDiv, fbDiv, and subrate for a given waveform (user period).
    int32  Get_M_N_SubRate (const int wf_index,
			    const int num_wfs,
			    const int *PgidArray,
			    const double *WaveformArray,
			    const bool *PPArray);


private:
    void  addRefClkErr (int wf, std::bitset<EV_HSIO_MAX_SD_NUM> &tangle);
    void  wfResolver (int wfNum, float64 wf);
    int32 getSubRate (float64 userPeriod);

    SortedLapisSettings LapisSettings[EV_HSIO_MAX_SD_NUM];	// Max of 16 lapii = max of 16 hsio WFs

};

#endif
