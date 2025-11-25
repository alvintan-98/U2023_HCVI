////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: FX1_timecal_StdCal.cxx
// Created: February 25, 2005
// Description:
//          Code for RTLS ev_StandardTiming.
//
// History:
//            050225  -mpb- Created from VX6 file.
//            060626  -mpb- SPR 108877 - Modify code to reduce stack usage.
//            060731  -mpb- SPR 109283 - Add function to check compare cal factor spreads.
//            061006  -mpb- SPR 110099 - Add init of DataClass for TP_LengthCal object.
//            080626  -mpb- SPR 120508 - Add init of TimeSearchOptions.
//
////////////////////////////////////////////////////////////////////////////////////

#include <unistd.h>  //For sleep

#if !defined(RTLS_STUBS_H)
#endif

#if !defined(EVE_WRITE_INT_HXX)
#endif

#if !defined(DIAGCRITERIA_HXX)
#endif

#if !defined(TIMECAL_HXX)
#endif

#if !defined(TIMECAL_DEFS_HXX)
#endif

#if !defined(TIMECAL_DATA_HXX)
#endif

#if !defined(TIMECAL_TPCAL_HXX)
#endif

#if !defined(TIMECAL_VERN_HXX)
#endif

#if !defined(TIMECAL_LENGTH_HXX)
#endif

#if !defined(TIMECAL_COMPALIGN_HXX)
#endif

#if !defined(TIMECAL_DRIVEALIGN_HXX)
#endif

#if !defined(GROUPOFFSETS_CLASS_HXX)
#endif

#if !defined(EVE_TIMESEARCH_HXX)
#include <etic/EVe_TimeSearch.hxx>  //for TimeCalSearchOptions
#endif

#if !defined(EVM_TMU_HXX)
#endif

#if !defined(TIMECAL_TMU_HXX)
#include <timecal_TMU.hxx>
#endif

#if !defined(EVC_RUNTIME_HXX)
#endif

#include "FXTMU_Calibration.hxx"
#include <verilogSim.hxx>

#include "IDrivers.h"
#include "InitTester.h"



//using namespace Core;
#include "support_lib/include/xs/XS_Utilities.h"  // For XS_VerifyPinGroup

#include "dev/UTLTesterBusTranslator.h"

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"

using namespace LTXC;

//#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoard.h" // Loadboard Instrument type.
//#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"

extern void PurgeFocusCalFiles ();

//
// Start this class with a pointer to a dynamically allocated
// object and when this class goes out of scope the object
// will be deleted
class EVc_StdCalCleanUp
{
   private:
      EVc_VernCalClass *VernCal;
      EVc_SlewCalClass *PinSlewCal;
      EVc_LB_LengthClass *LB_LengthCal;
      EVc_TP_LengthClass *TP_LengthCal;
      EVc_CompAlignClass *CompAlign;
      EVc_DriveAlignClass *DriveAlign;
      EVc_GroupOffsetClass *GroupCal;
      EVc_TCalDataClass *TCalData;
      EVc_PinAttrs *PinAttrs;
      EVc_TCalPrims *TCalPrims;
      EVc_TPTCalClass *TPLoadBoard;
      CalDLOG* DLOG;
   public:
      EVc_StdCalCleanUp(EVc_VernCalClass *VernCal_arg,
                  EVc_SlewCalClass *PinSlewCal_arg,
                  EVc_LB_LengthClass *LB_LengthCal_arg,
                  EVc_TP_LengthClass *TP_LengthCal_arg,
                  EVc_CompAlignClass *CompAlign_arg,
                  EVc_DriveAlignClass *DriveAlign_arg,
                  EVc_GroupOffsetClass *GroupCal_arg,
                  EVc_TCalDataClass *TCalData_arg,
                  EVc_PinAttrs *PinAttrs_arg,
                  EVc_TCalPrims *TCalPrims_arg,
                  EVc_TPTCalClass *TPLoadBoard_arg,
                  CalDLOG* DLOG_arg) :
                  VernCal(VernCal_arg),
                  PinSlewCal(PinSlewCal_arg),
                  LB_LengthCal(LB_LengthCal_arg),
                  TP_LengthCal(TP_LengthCal_arg),
                  CompAlign(CompAlign_arg),
                  DriveAlign(DriveAlign_arg),
                  GroupCal(GroupCal_arg),
                  TCalData(TCalData_arg),
                  PinAttrs(PinAttrs_arg),
                  TCalPrims(TCalPrims_arg),
                  TPLoadBoard(TPLoadBoard_arg),
                  DLOG(DLOG_arg) {}

      ~EVc_StdCalCleanUp();
};

EVc_StdCalCleanUp::~EVc_StdCalCleanUp()
{
   if (VernCal) delete VernCal;
   if (PinSlewCal) delete PinSlewCal;
   if (LB_LengthCal) delete LB_LengthCal;
   if (TP_LengthCal) delete TP_LengthCal;
   if (CompAlign) delete CompAlign;
   if (DriveAlign) delete DriveAlign;
   if (GroupCal) delete GroupCal;
   if (TCalData) delete TCalData;
   if (PinAttrs) delete (PinAttrs);
   if (TCalPrims) delete TCalPrims;
   if (TPLoadBoard) delete TPLoadBoard;
   if (DLOG) delete DLOG;
};

//Utility function to determine if the board is an FXTMP (TMU with direct path
//DUT inputs).
// Returns true if it's FXTMP, false otherwise.
static BOOL isFXTMP(unsigned int crate)
{
   static const unsigned int tmuSlot[4] = {17, 49, 81, 113};
   //this pointer is needed to access TMBD functions
   StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);

   return( tmbdfx->FxTMUGoodForBurst (tmuSlot[crate]) );
}

BOOL isLoadBardInstalled(EV_Pgid inPins,int module,EVc_TPTCalClass *TPLoadBoard)
{

	 Core::Resource handlerRsrc("LoadBoardHandler");
	  if (handlerRsrc.empty()) {
	    std::cout << "No LoadBoardHandler found" << std::endl;
	    return FAIL;
	  }

	  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	  Core::Instrument *lbrd = NULL;
	  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	  for (Core::SlotRsrcIter sltItr(handlerRsrc); !sltItr.atEnd(); ++sltItr) {
	    CommonSys::LoadBoard *lb(dynamic_cast<CommonSys::LoadBoard*> (&sltItr.getInstrument()));
	    if (!lb)
	      continue; // Can't happen; even a "NotPresent" loadboard is a LoadBoard
	    CommonSys::LoadBoard::HwInterface &lbrdIf(lb->getHwInterface());
	    int mod;
	    translator.systemSlot2physicalCageSlot(lbrdIf.getProvider().getSlotId(), mod);
	    if (mod != module)
	      continue;

	    // Redetect, in case the loadboard(s) were changed recently
	    Core::Instrument *inst(&lbrdIf.getHandler());
	    CommonSys::LoadBoardHandler *handler(dynamic_cast<CommonSys::LoadBoardHandler*>(inst));
	    Core::HWContext::ResourcePusher HandlerPusher(hwc, handlerRsrc);
	    handler->initialize(hwc);

	    Core::HWContext::ResourcePusher LoadboardPusher(hwc, *sltItr);
	    if (lbrdIf.isLbrdPresent(hwc))
	      lbrd = lb;
	    break;
	  }
	  if (!lbrd) {
	    std::cout << "No loadboard detected for module " << module << std::endl;
	    return FAIL;
	  }
	  Core::InstrumentId instID = lbrd->getId();
	 // set loadboard type
	  if ((lbrd->getName().find("FX_TPCAL3") != std::string::npos))
		   TPLoadBoard->_tpcal_lb_pn = FXTPCAL3;     // S/N of the LBTP
	 else
		  if ((lbrd->getName().find("FX_TPCAL2") != std::string::npos))
			  TPLoadBoard->_tpcal_lb_pn = FXTPCAL2;     // S/N of the LBTP
		  else
		 	  if ((lbrd->getName().find("FX_TPCAL") != std::string::npos))
		 			  TPLoadBoard->_tpcal_lb_pn = FXTPCAL;     // S/N of the LBTP
		 	 else
				  if ((lbrd->getName().find("MX20C_TPCAL") != std::string::npos))
						  TPLoadBoard->_tpcal_lb_pn = MX20CTPCAL;     // S/N of the LBTP
	  //check HS resources
		bool wrongLB = false;
	  	const UTL::PinML tmpPinML(UTL_GetPinMLFromPgid(inPins));
	   	const utl_IPinML tmp_IPinML(UTL_GetInternalPinML(tmpPinML));
	   	const Core::Resource groupRsrc(tmp_IPinML.GetFilteredTesterBusResource());
	   	Core::Resource const hsResources("TH_PECHS");
	   	Core::Resource r(groupRsrc);
	   	r &= hsResources;

   		if ((lbrd->getName().find("FX_TPCAL3") != std::string::npos) || (lbrd->getName().find("FX_TPCAL2") != std::string::npos))
   			{
				wrongLB = false;
				if (r.any()) {
						// 'r' is not empty, so there are PECHS pins to be tested.
					if (lbrd->getName().find("FX_TPCAL3") != std::string::npos)
						wrongLB = false;
					else
						wrongLB = true;
				}

   			}
   			else
   				wrongLB = true;

	    if (wrongLB)
	    {
	        printf("This system has TH_PECHS cards that require an FX_TPCAL3 "
	               "board but a different type of FX_TPCAL was found!\n" );
	        if (diagUseHW())
					return FAIL;
	    }


	  printf("Found LBTP %s P/N = %s\n", lbrd->getName().c_str(),instID.partNum().c_str());
	  return TRUE;
}

int32 ev_StandardTiming(int thnum, evc_Pgid *inpins,
                        evc_Pgid *composite_pins,
                        boolean, CalOptInfo options)
{




	EV_Pgid inPins = *inpins;
   XS_VerifyPinGroup (inPins);


   EV_Pgid compPins = *composite_pins;
   XS_VerifyPinGroup (compPins);
   boolean Cal_Result = TRUE;  //Assume PASS

   Time_Cal_Type cal_type   = options.tctype;

   CalDLOG* DLOG = new CalDLOG;  //Create datalog object

   char DLOGdatastr[1024];
   memset(DLOGdatastr, (char)0, sizeof(DLOGdatastr));

   char temp_message[1024];
   memset(temp_message, char(0), sizeof(temp_message));

   const int32 hw_baseline = ev_ts->UserConfig.GetBaseline();

  // sprintf(DLOGdatastr,"%s",EV_NS(evc_RunTime::GetTestObjectName()));

   sprintf(DLOGdatastr,"%s",options.calTaskName);

   DLOG->DLOGflt.printf("Running %s\n", DLOGdatastr);

   FcalModeVector dummyModes(0);  //Dummy

   EVc_PinAttrs *PinAttrs = new EVc_PinAttrs(inPins, compPins, EVf_DiagCal, dummyModes, 0);
   EVc_TCalPrims *TCalPrims = new EVc_TCalPrims(*PinAttrs);
   EVc_TPTCalClass *TPLoadBoard = new EVc_TPTCalClass(*PinAttrs, *TCalPrims, DLOG);
   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   EVc_VernCalClass *VernCal = NULL;
   EVc_SlewCalClass *PinSlewCal = NULL;
   EVc_LB_LengthClass *LB_LengthCal = NULL;
   EVc_TP_LengthClass *TP_LengthCal = NULL;
   EVc_CompAlignClass *CompAlign = NULL;
   EVc_DriveAlignClass *DriveAlign = NULL;
   EVc_GroupOffsetClass *GroupCal = NULL;
   EVc_TCalDataClass *TCalData = NULL;
   int adapter_Rev = 0;
   evc_RunTime::GetEX2HFiAdapter(adapter_Rev);
   if (adapter_Rev != 0)
   {
      char tempbuf[80];
      sprintf (tempbuf, "***ERROR*** EX->HFi Adapter installed.  Cannot run standard cal!");
      tr_error_handler (CONTINUE, TIMING_CAL, TR, "!ERROR_1_STR", 0, NULL, -1, tempbuf);
      printf("***ERROR*** EX->HFi Adapter installed.  Cannot run standard cal!\n");
      boolean debugMe = FALSE;
      if (TR_DEBUG(TIMING_CAL, BIT_21, FALSE))
      {
         char reseat_str_qstn[256];
         sprintf(reseat_str_qstn,"\n***DEBUG***\n EX->HFi Adapter installed.  Do you wish to continue for DEBUG purposes?\n");
         debugMe = boolean(tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (reseat_str_qstn)));
      }
      DLOG->SetTestTitle("EX->HFi Adapter check");
      DLOG->DLOGflt.fail();

      if (!debugMe)
         return(FALSE);
   }

   if (options.span_adjust)
      VernCal = new EVc_VernCalClass(*PinAttrs, *TCalPrims, DLOG);

   if (options.rf_cal)
      PinSlewCal = new EVc_SlewCalClass(*PinAttrs, *TCalPrims, DLOG);

   if (options.lb_cal)
      LB_LengthCal = new EVc_LB_LengthClass(*PinAttrs, *TCalPrims, DLOG);

   if (options.length_cal)
      TP_LengthCal = new EVc_TP_LengthClass(*PinAttrs, *TCalPrims, *TPLoadBoard, DLOG);

   if (options.comp_align)
      CompAlign = new EVc_CompAlignClass(*PinAttrs, *TCalPrims, *TPLoadBoard, DLOG);

   if (options.drive_align)
      DriveAlign = new EVc_DriveAlignClass(*PinAttrs, *TCalPrims, DLOG);

   if (options.group_offsets)
      GroupCal = new EVc_GroupOffsetClass(*PinAttrs, *TCalPrims, *TPLoadBoard, DLOG);

   TCalData = new EVc_TCalDataClass(*PinAttrs, *TCalPrims,
                              VernCal, PinSlewCal,
                              LB_LengthCal, TP_LengthCal,
                              CompAlign, DriveAlign,
                              GroupCal,
                              DLOG);

   // When this object goes out of scope, the destructor will free all of these dynamically
   // allocated objects.
   EVc_StdCalCleanUp StdCalCleanUp (VernCal, PinSlewCal, LB_LengthCal, TP_LengthCal, CompAlign,
                                    DriveAlign, GroupCal, TCalData, PinAttrs, TCalPrims, TPLoadBoard,
                                    DLOG);

   if ((options.lb_cal) && (LB_LengthCal != NULL))
      LB_LengthCal->SetTCalDataPtr(TCalData);

   if ((options.length_cal) && (TP_LengthCal != NULL))
      TP_LengthCal->SetTCalDataPtr(TCalData);

   if ((options.comp_align) && (CompAlign != NULL))
      CompAlign->SetTCalDataPtr(TCalData);

   if ((options.drive_align) && (DriveAlign != NULL))
      DriveAlign->SetTCalDataPtr(TCalData);

   if (TPLoadBoard != NULL)
      TPLoadBoard->SetTCalDataPtr(TCalData);

   if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
      tr_write_int(BASE_PER, ~0, 0, 0); /* Force Base Period to default */

   if (!TCalData->EVc_CalAction(EVc_ChequeStdFiles))
      return FALSE;

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   TCalPrims->EVc_CalAction(EVc_PreCalInit);
   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   TCalPrims->EVc_CalAction(EVc_LoadTimeCalPat);  //Set up timimg cal patterns.
   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   TCalData->EVc_CalAction(EVc_ReadSysInfoFile);  //Just try to read the file for now
   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   TCalData->EVc_CalAction(EVc_ReadUserFocusFile);  //Read values from timing_th1 file
   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   PinAttrs->EVc_CalAction(EVc_GatherSysInfo);  //Get system board IDs, etc.
   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   TCalData->EVc_CalAction(EVc_CheckBoards);
   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   TimeCalSearchOptions::create()->SetUseCalibratedValues(FALSE);  //Reset flag to run searches calibrated

   //If we're running TMU cal or verify then don't run the following section
   if ((!options.ctmu_cal) && (!options.ctmu_vrf) && (!options.tmu_dp_cal) && (!options.tmu_dp_vrf))
   {
     //   if (PinAttrs->EVc_CalAction(EVc_CheckPinGroups) == FALSE)
     //      return FALSE;
     //   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     TCalData->EVc_CalAction(EVc_InitPinRTD);  // Reset pin RTD values to default

     // The LBTP has been removed by a previous flowtool node.

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
       {
	 pin_mode (*inpins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
	 disconnect_pins (*inpins, (ev_RTLS_relays)(MEAS_RELAY | DCL_RELAY),  0, __FILE__, __LINE__, (boolean)FALSE);
       }

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     // -------------------------- Vernier / VCO Cal -----------------------------
     // --------------------------------------------------------------------------

     if (options.span_adjust)
       {
	 if (!VernCal->Execute())
	   {
	     Cal_Result = FALSE;
	     DLOG->DLOGflt.printf("VCO Cal Failed!\n");
	   }

	 TCalData->EVc_CalAction(EVc_InitPinRTD);  // Reset pin RTD values to default
       }

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     // ------------------- Rise / Fall Slew Deskew ------------------------------
     // --------------------------------------------------------------------------

     if (options.rf_cal)
       {
	 if (!PinSlewCal->Execute())
	   {
	     Cal_Result = FALSE;
	     DLOG->DLOGflt.printf("Rise Fall Cal Failed!\n");
	   }
       }

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     //We need to measure the lengths from the DCL node to the pogo pin before we install the LBTP.
     if (options.lb_cal || options.length_cal || options.comp_align)
       {
	 boolean TeePeeOK = FALSE;
	 boolean recheck = FALSE;;
	 boolean calcont = FALSE;
	 if (options.lb_cal)
	   {
	     //Find the lengths from the DCL node to the pogo pin.  We need to do this first because the rest of the
	     //calibrations need the LBTP installed
	     if (!LB_LengthCal->Execute())
	       Cal_Result = FALSE;

	     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
	   }  //if (options.lb_cal)

	 if (options.length_cal || options.comp_align)
	   {
	     sleep(1);  //Wait for system to catch up.

	     // The TiePoint loadbboard (LBTP) has been installed by a previous flowtool node.
	     if(isLoadBardInstalled(inPins,0,TPLoadBoard)==FALSE) //if (TPLoadBoard->EVc_Init_LBTP())
	       {
	    	 return FALSE;
	       }
	     TPLoadBoard->EVc_SetupShortedLB();

	     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

	     if (diagUseHW())
	       {
		 boolean save_fail_bucket[PINS_PER_TPA];

		 //Save fail status of all pins
		 for (int32 pincnt = 0; pincnt < PINS_PER_TPA; pincnt++)
		   {
		     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

		     save_fail_bucket[pincnt] = PinAttrs->GetData(EVc_FailBucket, pincnt);
		   }

		 tr_write_int(DCLCR, *inpins, 0x54A, 0);
		 TeePeeOK = TPLoadBoard->EVc_CheckTPContinuity();

		 while(!TeePeeOK)
		   {
		     char reseat_str_qstn[256];

		     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

		     sprintf(reseat_str_qstn,"\n***ERROR***\n LBTP continuity test failed on testhead #%d\nIf you wish to try again, reseat the loadboard and then click YES", thnum);
		     recheck = boolean(tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (reseat_str_qstn)));

		     if (recheck)
		       {
			 TeePeeOK = TPLoadBoard->EVc_CheckTPContinuity();

			 if (TeePeeOK)
			   {  //If continuity is OK after reseat, restore pin fail status to pre-continuity check condition.
			     for (int32 pincont = 0; pincont < PINS_PER_TPA; pincont++)
			       {
				 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
				 PinAttrs->StuffData(EVc_FailBucket, pincont, save_fail_bucket[pincont]);
			       }
			   }
		       }
		     else
		       {
			 char datastr[256];

			 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

			 sprintf(datastr, "\n********Do you wish to continue with Length Calibration anyway?????*******");
			 calcont = boolean(tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (datastr)));

			 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

			 if (!calcont)
			   {
			     //Save cal factors generated to this point and abort timing cal
			     Cal_Result = FALSE;

			     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

			     if (options.span_adjust)
			       {
				 TCalData->EVc_CalAction(EVc_WriteSysInfoFile);  //Save system info file
			       }

			     return(Cal_Result);
			   }
			 else  //Continue with calibration regardless of continuity failures.
			   break;
		       }

		     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

		   }  //while(!TeePeeOK)

		 //If there is a TeePee continuity failure and the user decides
		 //to continue anyway, mark cal as failing so the bad pins show up in the summary.
		 if (!TeePeeOK)
		   Cal_Result = FALSE;
	       }  //if (diagUseHW())
	   }  //if (options.length_cal || options.comp_align)

	 if (options.length_cal)
	   {
	     if (!TP_LengthCal->Execute())
	       {
		 Cal_Result = FALSE;
		 printf("LBTP Length Measurement Failed!\n");
	       }

	     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
	   }

	 if (options.comp_align)
	   {
	     if (!CompAlign->Execute())
	       {
		 Cal_Result = FALSE;
		 printf("CompAlign Failed!\n");
	       }

	     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
	   }
       }  //if (options.lb_cal || options.length_cal || options.comp_align)

     if (options.drive_align)
       {
	 if (!options.comp_align) ;//Do we need to load anything else in?

	 if (!DriveAlign->Execute())
	   {
	     Cal_Result = FALSE;
	     printf("DriveAlign Failed!\n");
	   }
	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
       }

     boolean length_comp_drive = (options.length_cal && options.comp_align && options.drive_align);

     TCalData->EVc_CalAction(EVc_UploadCalData);  //Upload cal data from objects to TCalData class

     if (length_comp_drive || options.group_offsets)
       {
	 TCalData->EVc_CalAction(EVc_Normalize);
	 if (!TCalData->CheckCompFactorSpread())
	   Cal_Result = FALSE;
	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

       }

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     TCalData->EVc_CalAction(EVc_UploadPinRTD);  // Upload in pin RTD values

     // ************************************************************************************
     // Now save the cal files
     // ************************************************************************************
     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     if (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))
       TCalData->EVc_CalAction(EVc_DisplayTables);

     if (options.savecal)
       {
	 TCalData->EVc_CalAction(EVc_WriteSysInfoFile);

	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

	 if (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))
	   TCalData->EVc_CalAction(EVc_DisplayTables);

	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

	 //Save standard cal file (normal factors with default LB offset) in timing_thx
	 TCalData->EVc_CalAction(EVc_SaveStdCalFactors);

	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
       }  //if options.savecal
     else if (options.ctmu_cal)
       {
	 DLOG->DLOGflt.printf("\n****************************************************\n");
	 DLOG->DLOGflt.printf("****************************************************\n");
	 DLOG->DLOGflt.printf("** WARNING:  Cal files have not been saved due to **\n");
	 DLOG->DLOGflt.printf("** the SaveCalFile option being set to FALSE.     **\n");
	 DLOG->DLOGflt.printf("****************************************************\n");
	 DLOG->DLOGflt.printf("****************************************************\n\n");
       }

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     if (options.group_offsets)
       {
	 boolean file_load_OK = TRUE;

	 DLOG->DLOGflt.printf("\n****************************************************\n");
	 DLOG->DLOGflt.printf("****************************************************\n");
	 DLOG->DLOGflt.printf("********** Measuring 64-pin Group Offsets **********\n");
	 DLOG->DLOGflt.printf("****************************************************\n");
	 DLOG->DLOGflt.printf("****************************************************\n\n");

	 //If we're not running either of these we need to ask the user to install the LBTP
	 if ((!options.length_cal) && (!options.comp_align) &&
	     (!options.ctmu_cal) && (!options.ctmu_vrf))
	   {
	     // This is for debug, when the Group Offset cal is selected by itself.
	     sprintf(temp_message, "Please install the timing calibration loadboard on testhead #%d\n", thnum);
             if (!getenv("ev_TcalNoPrompt"))
                tr_error_handler (CONTINUE, TIMING_CAL, TR, "!ERROR_1_STR", 0, NULL, -1, temp_message);
	   }

	 if (!TCalData->EVc_CalAction(EVc_LoadStandardCalFile))  //Load in new cal factors
	   {
	     printf("Couldn't load cal factors from file!  Group offset not run!\n");
	     file_load_OK = FALSE;
	     Cal_Result = FALSE;
	   }

	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

	 if (file_load_OK)
	   {
	     //         boolean relay_LB = TPLoadBoard->GetData(EVc_RelayLbFound);
		 if(!isLoadBardInstalled(inPins,0,TPLoadBoard)) return FALSE;

	     if (!GroupCal->Execute(options.savecal))  //, relay_LB))
	       {
		 Cal_Result = FALSE;
		 printf("MeasGroupOffset Failed!\n");
	       }
	   }

	 if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
	   disconnect_pins (*composite_pins, (ev_RTLS_relays)(DCL_RELAY),  0, __FILE__, __LINE__, FALSE );  // Open relays on all pins.

	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
       }  //if (options.group_offsets)

     TCalData->EVc_CalAction(EVc_NormalizeDiag);
     if (!TCalData->CheckCompFactorSpread())
       Cal_Result = FALSE;

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     if (options.savecal)
       {
	 TCalData->EVc_CalAction(EVc_SaveDiagCalFactors);

	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
       }

     TCalData->EVc_CalAction(EVc_NormalizeDiagMux);
     if (!TCalData->CheckCompFactorSpread())
       Cal_Result = FALSE;

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     if (options.savecal)
       {
	 TCalData->EVc_CalAction(EVc_SaveDiagMuxCalFactors);

	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
       }

     //Load tables with normal factors + LB offset + group offsets
     TCalData->EVc_CalAction(EVc_NormalizeGroup);
     if (!TCalData->CheckCompFactorSpread())
       Cal_Result = FALSE;

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     if (options.savecal)
       {
	 //Save standard cal file (normal factors with default LB offset) in timing_thx
	 TCalData->EVc_CalAction(EVc_SaveStdCalFactors);

	 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
       }

     if (!TCalData->EVc_CalAction(EVc_LoadStandardCalFile))  //Load in new cal factors
       Cal_Result = FALSE;

     if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

     if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE))  // 8000
       TCalData->EVc_CalAction(EVc_DumpCharInfo);

     // Since we have recalibrated, all user Focus Cal files are now out of date.
     // delete them all to save disk space.
     PurgeFocusCalFiles();

   }  //Non-TMU block

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   //=======================================================================
   //TMU Calibration performed here
   if ((options.ctmu_cal) || (options.ctmu_vrf))
   {
     bool installedTMU[TMU_Board_Count];

     EVm_InstalledTMUs(installedTMU);

     if (installedTMU[0] || installedTMU[1] || installedTMU[2] || installedTMU[3] || !diagUseHW())
     {
         EVc_TMU_CalClass CalTMU(*PinAttrs, *TCalPrims, *TPLoadBoard, *TCalData, DLOG);

         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

#if 0
	          if (!length_comp_drive || !options.group_offsets)
         {
            TCalData->EVc_CalAction(EVc_NormalizeGroup);  //Normalize to pogo pin
            if (!TCalData->CheckCompFactorSpread())
               Cal_Result = FALSE;
         }
#endif

	    // A TPCAL(2 or 3) loadboard has been installed by a previous Flowtool node.

            if (diagUseHW())
            {
            	if(isLoadBardInstalled(inPins,0,TPLoadBoard)==FALSE) //TPLoadBoard->EVc_Setup_LBTP();  //thnum);
            		return FALSE;


               if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

               TPLoadBoard->EVc_SetupShortedLB();  //Short all composite pins together

               if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

               boolean calcont = FALSE;
               boolean recheck = FALSE;
               boolean TeePeeOK = FALSE;
               boolean save_fail_bucket[PINS_PER_TPA];

               //Save fail status of all pins
               int32 pincnt = 0;
               for ( pincnt = 0; pincnt < PINS_PER_TPA; pincnt++)
               {
                  save_fail_bucket[pincnt] = PinAttrs->GetData(EVc_FailBucket, pincnt);
                  if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
               }

              TeePeeOK = TPLoadBoard->EVc_CheckTPContinuity();

              while(!TeePeeOK)
              {
                 char reseat_str_qstn[256];

                 if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                 sprintf(reseat_str_qstn,"\n***ERROR***\n LBTP continuity test failed on testhead #%d\nIf you wish to try again, reseat the loadboard and then click YES", thnum);
                 recheck = boolean(tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (reseat_str_qstn)));

                 if (recheck)
                 {
                    TeePeeOK = TPLoadBoard->EVc_CheckTPContinuity();

                    if (TeePeeOK)
                    {  //If continuity is OK after reseat, restore pin fail status to pre-continuity check condition.
                       for (int32 pincont = 0; pincont < PINS_PER_TPA; pincont++)
                       {
                          PinAttrs->StuffData(EVc_FailBucket, pincnt, save_fail_bucket[pincont]);
                          if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
                       }
                    }
                 }
                 else
                 {
                    char datastr[256];

                    if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                    sprintf(datastr, "\n********Do you wish to continue with TMU Calibration anyway?????*******");
                    calcont = boolean(tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (datastr)));

                    if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

                    if (!calcont)
                    {
                       Cal_Result = FALSE;
                       return(Cal_Result);
                    }
                    else  //Continue with calibration regardless of continuity failures.
                       break;
                 }
              }  //while(!TeePeeOK)
           } //if (diagUseHW())
//        }  //if ((!options.length_cal || !options.comp_align))

        if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

        if ((options.ctmu_cal)) {
           if (!CalTMU.Execute()) {    // CTMU installed, go cal it
               Cal_Result = FALSE;
           }
        }
        if ((options.ctmu_vrf)) {
           if (!CalTMU.tmu_verify(options.ctmu_vrf_mux)) {
               Cal_Result = FALSE;
           }
        }

        if (tr_sp->reset_flag != EVs_RUN_MODE)  return FALSE;
      }  // if (EV_TMU_pointer != NULL)
      else  // TMU not accessible
      {
          DLOG->DLOGflt.printf("###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  \n\n");
          DLOG->DLOGflt.printf("###WARNING###:  TMU Cal / Ver not done because TMU hardware not detected \n\n");
          DLOG->DLOGflt.printf("###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  \n\n");
      }
   }  //TMU Cal/Vrf block

   if (PinAttrs->EVc_CalAction(EVc_CheckFailPins))  //SPR 102930 - Check for failing pins after normalization.
      Cal_Result = FALSE;

   if (Cal_Result)
      DLOG->DLOGflt.printf("\nTiming Calibration complete. All pins Passed.\n");
   else
   {
      bool tmu_cal_vrf = ((options.ctmu_cal) || (options.ctmu_vrf)) ? true : false;
      if (tmu_cal_vrf)
         PinAttrs->EVc_CalAction(EVc_ListFailPinsTMU);
      else
         PinAttrs->EVc_CalAction(EVc_ListFailPins);
   }


   //TMU Direct Path DC Calibration performed here
   if ((options.tmu_dp_cal) || (options.tmu_dp_vrf))
   {
     bool installedTMU[TMU_Board_Count];

     EVm_InstalledTMUs(installedTMU);

     // If it's not an FXTMP, then we can't do direct path cal, so set
     // installedTMU[i] to false, regardless of what we were told by
     // EVm_InstalledTMUs().
     for (unsigned int i0=0; i0<4; i0++) {
        if (! isFXTMP(i0)) {
           installedTMU[i0] = FALSE;
        }
     }

     if (installedTMU[0] || installedTMU[1] || installedTMU[2] || installedTMU[3] || !diagUseHW())
     {
         FXTMU_Calibration CalTMU(thnum, options.tmu_dp_vrf);

         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         // A UILB has been installed by a previous Flowtool node.
           // This will run either cal or verify, depending on how the xtor
           // was called.
           if (!CalTMU.Execute(&inPins)) {
               Cal_Result = FALSE;
           }

        if (tr_sp->reset_flag != EVs_RUN_MODE)  return FALSE;

        if (Cal_Result) {
           DLOG->DLOGflt.printf("\nDirect Path DC Calibration complete. All pins Passed.\n");
        }

      }  // if  installedTMU[]
   }

#if 0
   //TODO:  TMUPinAttrs
   else {
      PinAttrs->EVc_CalAction(EVc_ListFailPins);
   }
#endif

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   //fix so tver runs twice   deg
//   TCalData->EVc_RestoreInitialCondition();

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

//   if (diagUseHW())
//      system_reset(INIT_HW, __FILE__, __LINE__, FALSE);

   if (!TCalData->EVc_CalAction(EVc_LoadDiagCalFile))  //LTXun22229 - Make sure that diagnostic cal file is loaded
      Cal_Result = FALSE;                             //             at the end of timing cal.

   DLOG->DLOGflt.displayTestSummary();

   return(Cal_Result);
}//ev_StandardTiming


