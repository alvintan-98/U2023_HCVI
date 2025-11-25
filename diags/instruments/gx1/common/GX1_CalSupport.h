#pragma once

/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
// Module:  GX1PpmuCalSupport.h
//
// Purpose: support functions for GX1 ppmu cal
//
// History:
//          20130111 -nbg-  Created.
//
//////////////////////////////////////////////////////////////////////////

#include <vector>

class utl_IPinML; 

namespace DCV { 
   class PinInfoStatusData;

   enum GX1_CalSelect
   {
      GX1_PpmuMV_Cal,
      GX1_PpmuFV_Cal,
      GX1_PpmuMI_Cal,
      GX1_PpmuFI_Cal, 
      GX1_PpmuCVH_Cal,
      GX1_PpmuCVL_Cal,
      GX1_PpmuCI_Cal,
      GX1_LevelsDVH_HV_Cal,
      GX1_LevelsDVH_HS_Cal,
      GX1_LevelsDVH_SS_Cal,
      GX1_LevelsDVL_HV_Cal,
      GX1_LevelsDVL_HS_Cal,
      GX1_LevelsDVL_SS_Cal,
      GX1_LevelsVTT_HV_Cal,
      GX1_LevelsVTT_HS_Cal,
      GX1_LevelsVTT_SS_Cal,
      GX1_LevelsCMPH_Cal,
      GX1_LevelsCMPL_Cal,
      GX1_LevelsPREROUT_Cal,
      GX1_LevelsPREROUT_SS_Cal,
      GX1_LevelsDIMP_Cal,
      GX1_LevelsDIMP_SS_Cal,
      GX1_LevelsRLOAD_Cal,
      GX1_LevelsRLOAD_SS_Cal,
      GX1_LevelsDAC_CTL_Cal,
      GX1_ADCTransfer_Cal,
      GX1_Resistor_Cal,
      GX1_VernierSpanDh_Cal,
      GX1_VernierSpanDl_Cal,
      GX1_VernierSpanIoh_Cal,
      GX1_VernierSpanIol_Cal,
      GX1_VernierSpanSt1a_Cal,
      GX1_VernierSpanSt0a_Cal,
      GX1_VernierSpanSt1b_Cal,
      GX1_VernierSpanSt0b_Cal,
   };

   void GX1InitCalfactors(utl_IPinML iPins, GX1_CalSelect cal_select, int iRange = -1);

   class GX1CalfactorBase
   {
   public:
      std::vector<PinInfoStatusData> pinInfoStatusData1D;//holds all pin data
      std::vector<bool> slotFlag;
      std::vector<bool> passSlot;
	  std::vector<int>	fslot;
	  std::vector<int>	fchan;
     
      GX1CalfactorBase();      
      void GX1SaveCalToFile();      
	  int  GX1GetFailCount() { return(fslot.size()); };
	  int  GX1GetFailSlot(int n) { return(fslot[n]); };
	  int  GX1GetFailChan(int n) { return(fchan[n]); };
      virtual void GX1InitCal(utl_IPinML iPins) = 0;
      virtual int GX1CalcAndStoreCal(int test_id = 0, int range = 0) = 0;
   };


//----------------------------------------------------
//

   class GX1PpmuMVCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);

   };

   class GX1PpmuFVCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };   
   
   class GX1PpmuMICalfactors : public GX1CalfactorBase{
   public:
      int range;

      GX1PpmuMICalfactors(int irange);
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
      void SetRange(int irange);
   };   

   class GX1PpmuFICalfactors : public GX1CalfactorBase{
   public:
      int range;

      GX1PpmuFICalfactors(int irange);
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
      void SetRange(int irange);
   };   

   class GX1PpmuCVHCalfactors : public GX1CalfactorBase{
   public:

      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };   

   class GX1PpmuCVLCalfactors : public GX1CalfactorBase{
   public:

      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };   

   class GX1PpmuCICalfactors : public GX1CalfactorBase{
   public:

      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };   

   class GX1LevelDACCalfactors : public GX1CalfactorBase{
   public:

      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };   

   class GX1LevelHvDVHCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };   

   class GX1LevelHsDVHCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };  

   class GX1LevelSsDVHCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };  

   class GX1LevelHvDVLCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };   

   class GX1LevelHsDVLCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };   

   class GX1LevelSsDVLCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   }; 

   class GX1LevelHvVTTCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };  

   class GX1LevelHsVTTCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };  

   class GX1LevelSsVTTCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };  

   class GX1LevelCMPHCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };  

   class GX1LevelCMPLCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };  

   class GX1LevelDIMPCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   }; 

   class GX1LevelSsDIMPCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   }; 

   class GX1LevelPREROUTCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   }; 

   class GX1LevelSsPREROUTCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   }; 

   class GX1LevelRLOADCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   }; 

   class GX1LevelSsRLOADCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   }; 

   class GX1ADCTransferCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };

   class GX1ResistorCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };

   class GX1SpanCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
	void GX1InitTypeCal(utl_IPinML iPins, GX1_CalSelect type);
   };

#if (0)
   class GX1SpanDlCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };

   class GX1SpanIohCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };

   class GX1SpanIolCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };

   class GX1SpanSt1aCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };

   class GX1SpanSt0aCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };

   class GX1SpanSt1bCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };

   class GX1SpanSt0bCalfactors : public GX1CalfactorBase{
   public:
      void GX1InitCal(utl_IPinML iPins);
      int GX1CalcAndStoreCal(int test_id = 0, int range = 0);
   };
#endif

}//end DCV namespace
