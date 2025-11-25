
//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// File:
//     MPT_DrivePipeMeas.h
//
// Description:
//     Class definition of MPT drive pipeline measurement.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "instruments/mpt/cal/MPT_TCalBase.h"

class MPT_DrivePipeMeas : public MPT_TCalBase
{
 public:
    MPT_DrivePipeMeas();
    virtual ~MPT_DrivePipeMeas();

    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);

 private:
    unsigned int _trefSetting, _trefSetting5nS;
    int _freqSel;
    unsigned int _trefCombinedLoSearch;
    unsigned int _trefCombinedHiSearch;
    unsigned int _linearSearchRange;
    unsigned int _TCalTermCount;

    unsigned int _trefMin, _trefMax;
    unsigned int _tref5psMin,_tref5psMax;
    unsigned int _trefCombinedDeltaMin, _trefCombinedDeltaMax;

    // limits
    unsigned int _clkDivMin, _clkDivMax;
    unsigned int _clkDivDeltaMin, _clkDivDeltaMax ;

    std::string _patSeqName;
    std::string _curFreq;
    int _curFreqNum;

    // to hold the Tref 5ns and 5pS delays
//    struct TRefCalPerPort
//    {
//	int val5nS;
//	int val;
//	bool isPass;
//    };

    void findDrive(const utl_IPinML& iPins);

    // uses 2 registers to search using TREF: TGEN_CTL (10:6, 5nS step) and TREF_CLK_DLY (9:0, 5pS step)
    int locateDrive(int slot, int port, int chan,
		    LTXC::Core::Register & reg,
		    LTXC::Core::HWContext & hwc,
		    int lowEnd, int highEnd, 
		    bool &status,
		    int testId,
		    int simArr[]);

    //Use TREF to find drive edge.
    LTXC::DCVAPI::DiagStatus findDrive(const utl_IPinML& iPins,
				       int testId);
//				       TRefCalPerPort tRefCalPerPort);
    void getSimVals(int simArr1[], int maxIdx, int chNum, bool isDirectionHi);
};
