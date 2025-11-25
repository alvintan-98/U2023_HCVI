//
//*******************************************************************
//
//	$Workfile: BPMRegDef.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: Aug 1, 2005
//
//
//             
//-------------------------------------------------------------------
//

#if !defined ( __BPM_REGDEF_H__  )
#define __BPM_REGDEF_H__ 


#define	NEW_CODE_FOR_BPM_1_9_3	1

namespace CSC {
    namespace Services {

	    const unsigned int c_BpmVersionAdrs         = 0x0000;

	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmClockCsrAdrs       = 0x0008;
	    const unsigned int c_MaseterClockPresent   = 0x0001;
	    const unsigned int c_100MhzClkLocked       = 0x0002;
	    const unsigned int c_62MhzClkLocked        = 0x0004;
	    const unsigned int c_10MhzRefClkLocked     = 0x0008;
	    const unsigned int c_ForceClk100Fault      = 0x0300;
	    const unsigned int c_ForceClk62Fault       = 0x0C00;
	    const unsigned int c_ForceClk10RefFaul     = 0x3000;


	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmGeneralCsrAdrs      = 0x000C;

	    const unsigned int c_SystemCablePresent     = 0x0008;

#           if (!NEW_CODE_FOR_BPM_1_9_3)
	    // the bit positions prior to rev 1.8.3
	    const unsigned int c_MultiBucketConfig_     = (1 << 0 );
	    const unsigned int c_BucketPositionStart_   = 0x0001;
	    const unsigned int c_BucketPositionMask_    = (3 << c_BucketPositionStart_);

	    // the bit positions starting at rev 1.8.3
	    const unsigned int c_MultiBucketConfig_1_8_3   = (1 << 4);
	    const unsigned int c_BucketPositionStart_1_8_3 = 0x0002;
	    const unsigned int c_BucketPositionMask_1_8_3  = (3 << c_BucketPositionStart_1_8_3);

	    extern unsigned int c_MultiBucketConfig;
	    extern unsigned int c_BucketPositionMask;
	    extern unsigned int c_BucketPositionStart;
#           else // !NEW_CODE_FOR_BPM_1_9_3
	    const unsigned int c_MultiBucketConfig     = (1 << 0 );
	    const unsigned int c_BucketPositionStart   = 0x0001;
	    const unsigned int c_BucketPositionMask    = (3 << c_BucketPositionStart);
#           endif // !NEW_CODE_FOR_BPM_1_9_3

	    const unsigned int c_BucketSpareWriteEnable   = 0x0200;
	    const unsigned int c_BucketSpare0utPutEnable  = 0x0C00;
	    const unsigned int c_BucketSpare0utPutDisable = 0x0800;

	    const unsigned int c_BusSpareWriteEnable   = 0x2000;
	    const unsigned int c_BusSpare0utPutEnable  = 0xC000;
	    const unsigned int c_BusSpare0utPutDisable = 0x8000;

	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmResetAdrs          = 0x0004;
	    const unsigned int c_BPM_RESET             = 0x1;

	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmFanCtrlAdrs        = 0x0010;
	    const unsigned int c_FAN_CTRL_WRT_ENABLE   = 0x80;
	    
	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmFanRateAdrs        = 0x0014;

	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmSyncAdrs             = 0x001C;
	    const unsigned int c_BPM_SYNC_FAN_RATE       = 0x1;
	    const unsigned int c_BPM_SYNC_POWER_DOWN     = 0x2;
	    const unsigned int c_BPM_SYNC_SYS_POWER_DOWN = 0x4;
	    const unsigned int c_BPM_SYNC_TEMP_FAULT     = 0x8;

	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmUtilPowerEnableAdrs = 0x0028;
	    const unsigned int c_BPM_ENABLE_UTIL_POWER  = 0x3;
	    const unsigned int c_BPM_FORCE_UTIL_POWER   = 0xC;

	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmPageAdrs           = 0x00FC;
	    const unsigned int c_BpmJtagCsrAdrs        = 0x0020;

	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmEventDelayAdrs             = 0x0200;
	    const unsigned int c_BPM_ENABLE_EVENT_DELAY_WRITE  = 0x110;     // in page 1
	    const unsigned int c_MaxEventDelayCount            = 15;

	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmEventLogicAndEn0Adrs  = 0x0420;
	    const unsigned int c_BpmEventLogicAndEn1Adrs  = 0x0460;
	    const unsigned int c_BpmEventLogicAndEn2Adrs  = 0x04A0;
	    const unsigned int c_BpmEventLogicAndEn3Adrs  = 0x04E0;
	    const unsigned int c_BpmEventLogicAndEn4Adrs  = 0x0520;
	    const unsigned int c_BpmEventLogicAndEn5Adrs  = 0x0560;
	    const unsigned int c_BpmEventLogicAndEn6Adrs  = 0x05A0;
	    const unsigned int c_BpmEventLogicAndEn7Adrs  = 0x05E0;
	    const unsigned int c_BpmEventLogicAndEn8Adrs  = 0x0620;
	    const unsigned int c_BpmEventLogicAndEn9Adrs  = 0x0660;
	    const unsigned int c_BpmEventLogicAndEn10Adrs = 0x06A0;
	    const unsigned int c_BpmEventLogicAndEn11Adrs = 0x06E0;
	    const unsigned int c_BpmEventLogicAndEn12Adrs = 0x0720;
	    const unsigned int c_BpmEventLogicAndEn13Adrs = 0x0760;
	    const unsigned int c_BpmEventLogicAndEn14Adrs = 0x07A0;
	    const unsigned int c_BpmEventLogicAndEn15Adrs = 0x07E0;


	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmEventLogicOrEn0Adrs  = 0x0400;
	    const unsigned int c_BpmEventLogicOrEn1Adrs  = 0x0440;
	    const unsigned int c_BpmEventLogicOrEn2Adrs  = 0x0480;
	    const unsigned int c_BpmEventLogicOrEn3Adrs  = 0x04C0;
	    const unsigned int c_BpmEventLogicOrEn4Adrs  = 0x0500;
	    const unsigned int c_BpmEventLogicOrEn5Adrs  = 0x0540;
	    const unsigned int c_BpmEventLogicOrEn6Adrs  = 0x0580;
	    const unsigned int c_BpmEventLogicOrEn7Adrs  = 0x05C0;
	    const unsigned int c_BpmEventLogicOrEn8Adrs  = 0x0600;
	    const unsigned int c_BpmEventLogicOrEn9Adrs  = 0x0640;
	    const unsigned int c_BpmEventLogicOrEn10Adrs = 0x0680;
	    const unsigned int c_BpmEventLogicOrEn11Adrs = 0x06C0;
	    const unsigned int c_BpmEventLogicOrEn12Adrs = 0x0700;
	    const unsigned int c_BpmEventLogicOrEn13Adrs = 0x0740;
	    const unsigned int c_BpmEventLogicOrEn14Adrs = 0x0780;
	    const unsigned int c_BpmEventLogicOrEn15Adrs = 0x07C0;

	    //--------------------------------------------------
	    //
	    const unsigned int c_BpmEventOutRbAdrs         = 0x0040;
	    const unsigned int c_BpmEventInRbAdrs          = 0x0060;
	    const unsigned int c_BpmEventRoutingSelectAdrs = 0x0200;

	    // the starting index of selecting the logical events
	    // in the events routing mux
	    const unsigned int c_eventRutingSelectWriteEn             = 0x100;
	    const unsigned int c_eventRoutingSelectLogicalEventsStart = 192; // 0xc0
	    const unsigned int c_eventRoutingSelectGrnd               = 240; // 0xF0

	    const unsigned int c_eventIntoBpmSyncModeSelectWriteEn    = 0x1000;
	    const unsigned int c_eventsIntoBpmAsynchronous            = 0x0800;
	    const unsigned int c_eventsIntoBpmSynchronous             = 0x0000;

	    const unsigned int c_eventOutOfBpmSyncModeSelectWriteEn   = 0x0400;
	    const unsigned int c_eventsOutOfBpmAsynchronous           = 0x0200;
	    const unsigned int c_eventsOutOfBpmSynchronous            = 0x0000;

	    const unsigned int c_logicalBlockOutSyncModeSlctOffset    = 0x7;
	    const unsigned int c_logicalBlockOutSyncModeSelectWriteEn = 0x8000;
	    const unsigned int c_logicalBlockOutAsynchronous          = 0x4000;
	    const unsigned int c_logicalBlockOutSynchronous           = 0x0000;

	    // when setting up the enables for the logical events
	    // to set the enable for events 112 to 114 we need 
	    // a write enable 
	    const unsigned int c_evnts112To114WriteEn                 = 0x008; 

	    // the number of events such as triggers that can be generated
	    // and recived per instrument.
	    const unsigned int c_NumberOfEventsPerInstrument    = 10;

	    // the THMB is considered as intrument 10. 
	    // the other 10 instrumnts in a module go from 0 to 9.
	    const unsigned int c_thmbInstrumentNumber           = 10;
	    const unsigned int c_LogicalEventSrcInstrument      = c_thmbInstrumentNumber + 1;

	    // used to indecate an outgoing event should be connected to ground
	    const unsigned int c_GroundSrcInstrument            = c_LogicalEventSrcInstrument + 1; 

	    // the number of events passed through the THMB
	    const unsigned int c_NumberOfThmbEvents             = 15;

	    // the number of events genereted by oring/anding 
            // of the events that are generated from the instruments.
	    // these 16 events are genereted in the BPM fpga 
            // by oring/anding any of the 100 events from the instruments
	    // and the 15 events from the thmb.
	    const unsigned int c_NumberOfLogicalEvents         = 16;


	    const unsigned int c_NumberOfEnableRregisters      = 8; // the number of event registers per event
	                                                   // each event has 115 event enables ie
	                                                   // 16 enables in 7 of the registers
	                                                   // and 3 more in the 8 register. The enable
	                                                   // bits are used to allow oring / anding of
                                                           // the events from the instruments and thmb 

	    const unsigned int defaultDelay                   = 1;

    } // namespace Services
} // namespace CSC

#endif  // __BPM_REGDEF_H__


