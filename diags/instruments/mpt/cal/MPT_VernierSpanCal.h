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
//             Class defintion for MPT instrument vernier span calibration.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once
#include "instruments/mpt/cal/MPT_TCalBase.h"


class MPT_VernierSpanCal : public MPT_TCalBase
{
	public:
		MPT_VernierSpanCal();
		virtual ~MPT_VernierSpanCal() {};

		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&) {};
		virtual void TaskCleanup(const utl_IPinML&);

	public:
		LTXC::DCVAPI::DiagStatus calibratePort(LTXC::Core::Resource rsrc);
		void findShortestSpan(LTXC::Core::Resource rsrc, double & minSpan,
			unsigned & minDacVal);
		void computeVernierLSB(LTXC::Core::Resource rsrc, unsigned const minDacVal);
};


