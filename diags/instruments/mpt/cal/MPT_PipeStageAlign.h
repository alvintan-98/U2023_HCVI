//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//             Class defintion for MPT instrument pipe stage calibration.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "instruments/mpt/cal/MPT_TCalBase.h"

class MPT_PipeStageAlign : public MPT_TCalBase
{
 public:
    MPT_PipeStageAlign();
    virtual ~MPT_PipeStageAlign() {};

    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);

    void setupFailMask(LTXC::Core::Register &reg, int chNum);

    void findSpread(std::map<int, signed int> &inDat, signed int &spread);

    void initFailRead(const LTXC::Core::Resource rsrc,
		      std::map<int, bool> &txStat,
		      std::map<int, bool> &atxStat,
		      bool portSrch = false);


    void searchAllPorts(const LTXC::Core::Resource rsrc, unsigned int searchReg,
			std::map<int, signed int> &txVals,
			std::map<int, signed int> &atxVals);

    void findInitialDelay(const LTXC::Core::Resource rsrc);

    void setupForPhase(const LTXC::Core::Resource rsrc, signed int clkDlySt);

    void charAllPorts(const LTXC::Core::Resource rsrc, unsigned int searchReg);

    LTXC::DCVAPI::DiagStatus alignPipePhase(const utl_IPinML&, bool run533Only = false);
    LTXC::DCVAPI::DiagStatus alignPipeData(const utl_IPinML&);
};
