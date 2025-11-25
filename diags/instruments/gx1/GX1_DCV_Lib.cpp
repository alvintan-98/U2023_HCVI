
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2013 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Ming Fu
// Module : GX1_DCV_Lib.cpp
// Created: 03/27/2013
// Description:
//             GX1 code for OnLibraryLoad and OnLibraryUnload.
//
// History:
//            04/30/2013  -skirk- added timing calibration tasks
//            03/27/2013  -mfu- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "check/GX1_Checker.h"
#include "check/GX1_VernierFIFOTest.h"
#include "check/GX1_EventBus.h"
#include "dc_cal/GX1_ResistorCal.h"
#include "dc_cal/GX1_CleanSuperSpeed.h"
#include "dc_cal/GX1_AdcCal.h"
#include "dc_cal/GX1_FVTool.h"
#include "dc_cal/GX1_ForceCurrentCal.h"
#include "dc_cal/GX1_MeasureCurrentCal.h"
#include "dc_cal/GX1_ForceVoltageCal.h"
#include "dc_cal/GX1_MeasureVoltageCal.h"
#include "dc_cal/GX1_ClampVoltageCal.h"
#include "dc_cal/GX1_ClampCurrentCal.h"
#include "dc_cal/GX1_DriveLevelCal.h"
#include "dc_cal/GX1_ComparatorLevelCal.h"
#include "dc_cal/GX1_CurrentComplianceVrf.h"
#include "dc_cal/GX1_DriverImpedanceCal.h"
#include "dc_cal/GX1_PreROutCal.h"
#include "dc_cal/GX1_RLoadCal.h"
#include "dc_cal/GX1_DacCtrlCal.h"
#include "dc_cal/GX1_InitDacCtrl.h"
#include "dc_cal/GX1_CurrentVrf.h"
#include "dc_cal/GX1_CurrentLeakageChk.h"

#include "t_cal/GX1_VernierSpanCal.h"
#include "t_cal/GX1_FixtureCal.h"
#include "t_cal/GX1_IncidentEdge_DriveAlign.h"
#include "t_cal/GX1_TCal_DriveAlignment.h"
#include "t_cal/GX1_TCal_CompareAlignment.h"
#include "t_cal/GX1_TimingVerify.h"
#include "common/GX1_CalfileTask.h"
#include "t_cal/GX1_Manual_DriveAlign_Vfy.h"
#include "t_cal/GX1_TCal_FB_ContinuityTest.h"



// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is 
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

	// ======================================
	// Checker tasks
	// ======================================

	taskFactory.Register<PowerMonitorTest>                  ("PowerMonitorTest");  

	taskFactory.Register<Spearlet_BistTest>                 ("Spearlet_BistTest");
	taskFactory.Register<GX1_BistTest>                      ("GX1_BistTest");

	taskFactory.Register<CaptureMemoryTest>                 ("CaptureMemoryTest");
	taskFactory.Register<VmcMemoryTest>                     ("VmcMemoryTest");

	taskFactory.Register<SpearHydrantTest>                     ("SpearHydrantTest");

//	taskFactory.Register<GX1_DataBusTest>                   ("GX1_DataBusTest");  
	taskFactory.Register<GX1_StableTemperature>             ("GX1_StableTemperature");  
	taskFactory.Register<GX1_DeltaTemperature>              ("GX1_DeltaTemperature");  

	taskFactory.Register<Spearlet_RegisterTest>             ("Spearlet_RegisterTest");  
	taskFactory.Register<GX1_RegisterTest>                  ("GX1_RegisterTest");  
	taskFactory.Register<GX1_RegisterSmasher>                  ("GX1_RegisterSmasher");  

	taskFactory.Register<Spearlet_AdcTest>                  ("Spearlet_AdcTest");
//	taskFactory.Register<GX1_AdcTest>                       ("GX1_AdcTest");

	taskFactory.Register<Spearlet_DutIo>                    ("Spearlet_DutIo");
	taskFactory.Register<GX1_DutIo>                    		("GX1_DutIo");
	taskFactory.Register<GX1_DgsTest>                    	("GX1_DgsTest");

//	taskFactory.Register<GX1_CalResistorTest>               ("GX1_Cal_ResistorTest");

	taskFactory.Register<GX1_TemperatureTest>               ("GX1_TemperatureTest");  

	taskFactory.Register<GX1_DataPathTest>                  ("GX1_DataPathTest");  

	taskFactory.Register<GX1_PatternTest>                   ("GX1_PatternTest");  
	taskFactory.Register<GX1_VernierFIFOTest>               ("GX1_VernierFIFOTest");  

	taskFactory.Register<GX1_CurrentLeakageChk>             ("GX1_CurrentLeakageChk");  

	taskFactory.Register<HeatSinkTest>                      ("HeatSinkTest");  
	taskFactory.Register<ChkCleanup>                        ("ChkCleanup");  

	taskFactory.Register<GX1_EnableDutSafeMode>             ("GX1_EnableDutSafeMode");  
	taskFactory.Register<GX1_DisableDutSafeMode>            ("GX1_DisableDutSafeMode");  
	taskFactory.Register<GX1_EventBus>                      ("GX1_EventBus");

	// ======================================
	// Cal tasks
	// ======================================    

	taskFactory.Register<GX1_VernierSpanCal>  	            ("GX1_VernierSpanCal");
	taskFactory.Register<GX1_FixtureCal>       	            ("GX1_FixtureCal");
	taskFactory.Register<GX1_IncidentEdge_DriveAlign>       ("GX1_IncidentEdge_DriveAlign");
	taskFactory.Register<GX1_TCal_DriveAlignment>         	("GX1_TCal_DriveAlignment");
	taskFactory.Register<GX1_TCal_CompareAlignment>       	("GX1_TCal_CompareAlignment");
	taskFactory.Register<GX1_ResistorCal>         			("GX1_ResistorCal");
	taskFactory.Register<GX1_AdcCal>         				("GX1_AdcCal");
	taskFactory.Register<GX1_ForceCurrentCal>        		("GX1_ForceCurrentCal");
	taskFactory.Register<GX1_MeasureCurrentCal>      		("GX1_MeasureCurrentCal");
	taskFactory.Register<GX1_ForceVoltageCal>      			("GX1_ForceVoltageCal");
	taskFactory.Register<GX1_MeasureVoltageCal>      		("GX1_MeasureVoltageCal");
	taskFactory.Register<GX1_ClampVoltageCal>      			("GX1_ClampVoltageCal");
	taskFactory.Register<GX1_ClampCurrentCal>      			("GX1_ClampCurrentCal");
	taskFactory.Register<GX1_DriveLevelCal>      			("GX1_DriveLevelCal");
	taskFactory.Register<GX1_ComparatorLevelCal>      		("GX1_ComparatorLevelCal");
	taskFactory.Register<GX1_PreROutCal>      		        ("GX1_PreROutCal");
	taskFactory.Register<GX1_DriverImpedanceCal>      		("GX1_DriverImpedanceCal");
	taskFactory.Register<GX1_RLoadCal>      		        ("GX1_RLoadCal");
	taskFactory.Register<GX1_DacCtrlCal>      		        ("GX1_DacCtrlCal");
	taskFactory.Register<GX1_CleanSuperSpeed>      		    ("GX1_CleanSuperSpeed");
	taskFactory.Register<GX1_InitDacCtrl>      		        ("GX1_InitDacCtrl");

	// ======================================
	// Verify tasks
	// ======================================   
	taskFactory.Register<GX1_PpmuRiseTimeChk>               ("GX1_PpmuRiseTimeChk");  
	taskFactory.Register<GX1_TimingVerify>                  ("GX1_TimingVerify");
	taskFactory.Register<GX1_Manual_DriveAlign_Vfy>         ("GX1_Manual_DriveAlign_Vfy");
	taskFactory.Register<GX1_CurrentVrf>      		        ("GX1_CurrentVrf");
	taskFactory.Register<GX1_FVTool>                        ("GX1_FVTool");  
	taskFactory.Register<GX1_CurrentComplianceVrf>      	("GX1_CurrentComplianceVrf");
	taskFactory.Register<GX1_TCal_FB_Continuity>      	     ("GX1_TCal_FB_Continuity");
	//taskFactory.Register<GX1_Quick_CompareAlign_Vfy>      ("GX1_Quick_CompareAlign_Vfy");

	// ======================================
	// Common tasks
	// ======================================   
	taskFactory.Register<GX1_LoadDefaultCal>        ("GX1_LoadDefaultCal"      );
	taskFactory.Register<GX1_LoadCal>               ("GX1_LoadCal"             );
	taskFactory.Register<GX1_SaveCal>               ("GX1_SaveCal"             );

	return true;
}

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
	return true;
}
