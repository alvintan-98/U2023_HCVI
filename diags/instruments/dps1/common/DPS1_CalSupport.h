#pragma once

/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
// Module:  DPS1_CalSupport.h
//
// Purpose: support functions for DPS1 cal
//
// History:
//          11/25/2015 -  Created.
//
//////////////////////////////////////////////////////////////////////////

#include <vector>

class utl_IPinML; 

namespace DCV { 
   class PinInfoStatusData;

	static const double EXTRA_OFFSET			= 0.08;			// 80 mA

   enum DPS1_CalSelect
   {
      DPS1_IClamp_Cal,
      DPS1_Resistor_Cal,
   };

   void DPS1InitCalfactors(utl_IPinML iPins, DPS1_CalSelect cal_select, int iRange = -1);

   class DPS1CalfactorBase
   {
   public:
      std::vector<PinInfoStatusData> pinInfoStatusData1D;//holds all pin data
      std::vector<bool> slotFlag;
      std::vector<bool> passSlot;
	  std::vector<int>	fslot;
	  std::vector<int>	fchan;
     
      DPS1CalfactorBase();   
	  int  DPS1GetFailCount()		{ return(fslot.size()); };
	  int  DPS1GetFailSlot(int n)	{ return(fslot[n]); };
	  int  DPS1GetFailChan(int n)	{ return(fchan[n]); };

      virtual void	DPS1InitCal(utl_IPinML iPins) = 0;
      virtual int	DPS1CalcAndStoreCal(int test_id = 0, int range = 0) = 0;
   };


//----------------------------------------------------
//

   class DPS1IClampCalfactors : public DPS1CalfactorBase{
   public:
      void	DPS1InitCal(utl_IPinML iPins);
      int	DPS1CalcAndStoreCal(int test_id = 0, int range = 0);

   };

}//end DCV namespace
