//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Andy Day
// Module: EVm_TimeSet.cpp
// Created: May 11, 2004
// Description:
//
// History:
//    03-21-2005  tkp    Reworked the code
//    05-11-2004  aday   Initial version
//

#include "Pgid.hxx"
#include "FXConst.h"
#include "MsdPinTS.h"
#include "LowSpeedModeData.h"
#include "Segments.hxx"
#include "string"

// The following array of structures contains the event-specific registers for
// all markers for each drive format for each pattern data (0 or 1).
struct evm_drv_formats_type
{
    reg_names    event_reg[MSD_DRV_MARKER_NUM];
    const char        *name;
} evm_drv_formats[][2] =
{	
   {{FATG1_DNOA, FATG2_DNOA, FATG3_DNOA, FATG4_DNOA, "INIT"}, // data 0
    {FATG1_DNOA, FATG2_DNOA, FATG3_DNOA, FATG4_DNOA, "INIT"}},// data 1


   {{FATG1_ON_H, FATG2_L,    FATG3_H,	 FATG4_DNOA, "SBC" }, // data 0
    {FATG1_ON_L, FATG2_H,    FATG3_L,	 FATG4_DNOA, "SBC" }},// data 1
   {{FATG1_ON_L, FATG2_H,    FATG3_L,	 FATG4_DNOA, "SBCC"}, // data 0
    {FATG1_ON_H, FATG2_L,    FATG3_H,	 FATG4_DNOA, "SBCC"}},// data 1

   {{FATG1_ON_H, FATG2_L,    FATG3_H,	 FATG4_DNOA, "SBO" }, // data 0
    {FATG1_ON_H, FATG2_H,    FATG3_H,	 FATG4_DNOA, "SBO" }},// data 1
   {{FATG1_ON_L, FATG2_H,    FATG3_L,	 FATG4_DNOA, "SBOC"}, // data 0
    {FATG1_ON_L, FATG2_L,    FATG3_L,	 FATG4_DNOA, "SBOC"}},// data 1

   {{FATG1_ON_L, FATG2_L,    FATG3_L,	 FATG4_DNOA, "SBZ" }, // data 0
    {FATG1_ON_L, FATG2_H,    FATG3_L,	 FATG4_DNOA, "SBZ" }},// data 1
   {{FATG1_ON_H, FATG2_H,    FATG3_H,	 FATG4_DNOA, "SBZC"}, // data 0
    {FATG1_ON_H, FATG2_L,    FATG3_H,	 FATG4_DNOA, "SBZC"}},// data 1


   {{FATG1_ON_H, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "PBC" }, // data 0
    {FATG1_ON_L, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "PBC" }},// data 1
   {{FATG1_ON_L, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "PBCC"}, // data 0
    {FATG1_ON_H, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "PBCC"}},// data 1

   {{FATG1_ON_H, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "PBO" }, // data 0
    {FATG1_ON_H, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "PBO" }},// data 1
   {{FATG1_ON_L, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "PBOC"}, // data 0
    {FATG1_ON_L, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "PBOC"}},// data 1

   {{FATG1_ON_L, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "PBZ" }, // data 0
    {FATG1_ON_L, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "PBZ" }},// data 1
   {{FATG1_ON_H, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "PBZC"}, // data 0
    {FATG1_ON_H, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "PBZC"}},// data 1


   {{FATG1_DNOA, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "NRZ" }, // data 0
    {FATG1_DNOA, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "NRZ" }},// data 1
   {{FATG1_DNOA, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "NRZC"}, // data 0
    {FATG1_DNOA, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "NRZC"}},// data 1

   {{FATG1_DNOA, FATG2_L,    FATG3_L,	 FATG4_DNOA, "RZ"  }, // data 0
    {FATG1_DNOA, FATG2_H,    FATG3_L,	 FATG4_DNOA, "RZ"  }},// data 1
   {{FATG1_DNOA, FATG2_H,    FATG3_H,	 FATG4_DNOA, "RZC" }, // data 0
    {FATG1_DNOA, FATG2_L,    FATG3_H,	 FATG4_DNOA, "RZC" }},// data 1

   {{FATG1_DNOA, FATG2_L,    FATG3_H,	 FATG4_DNOA, "RO"  }, // data 0
    {FATG1_DNOA, FATG2_H,    FATG3_H,	 FATG4_DNOA, "RO"  }},// data 1
   {{FATG1_DNOA, FATG2_H,    FATG3_L,	 FATG4_DNOA, "ROC" }, // data 0
    {FATG1_DNOA, FATG2_L,    FATG3_L,	 FATG4_DNOA, "ROC" }},// data 1

   {{FATG1_DNOA, FATG2_L,    FATG3_H,	 FATG4_DNOA, "RC"  }, // data 0
    {FATG1_DNOA, FATG2_H,    FATG3_L,	 FATG4_DNOA, "RC"  }},// data 1
   {{FATG1_DNOA, FATG2_H,    FATG3_L,	 FATG4_DNOA, "RCC" }, // data 0
    {FATG1_DNOA, FATG2_L,    FATG3_H,	 FATG4_DNOA, "RCC" }},// data 1

   {{FATG1_DNOA, FATG2_H,    FATG3_L,	 FATG4_DNOA, "MAN" }, // data 0
    {FATG1_DNOA, FATG2_L,    FATG3_H,	 FATG4_DNOA, "MAN" }},// data 1
   {{FATG1_DNOA, FATG2_L,    FATG3_H,	 FATG4_DNOA, "MANC"}, // data 0
    {FATG1_DNOA, FATG2_H,    FATG3_L,	 FATG4_DNOA, "MANC"}},// data 1

   {{FATG1_DNOA, FATG2_H,    FATG3_L,	 FATG4_DNOA, "CLK" }, // data 0
    {FATG1_DNOA, FATG2_H,    FATG3_L,	 FATG4_DNOA, "CLK" }},// data 1
   {{FATG1_DNOA, FATG2_L,    FATG3_H,	 FATG4_DNOA, "CLKC"}, // data 0
    {FATG1_DNOA, FATG2_L,    FATG3_H,	 FATG4_DNOA, "CLKC"}},// data 1

   {{FATG1_DNOA, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "HI"  }, // data 0
    {FATG1_DNOA, FATG2_H,    FATG3_DNOA, FATG4_DNOA, "HI"  }},// data 1
   {{FATG1_DNOA, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "LO"  }, // data 0
    {FATG1_DNOA, FATG2_L,    FATG3_DNOA, FATG4_DNOA, "LO"  }} // data 1
};

// The following array of structures contains the event-specific registers for
// all markers for each compare strobe format for each pattern data (0 or 1).
struct evm_cmp_strobe_formats_type
{
    reg_names   event_reg[MSD_CMP_MARKER_NUM];
    const char       *name;

} evm_cmp_strobe_formats[][2] =
{	
   {{FATG1_RNOA, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "INIT"   }, // data 0
    {FATG1_RNOA, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "INIT"   }},// data 1

   {{FATG1_ES1L, FATG2_RNOA, FATG3_ES1F, FATG4_RNOA, "CMPPAT" }, // data 0
    {FATG1_ES1H, FATG2_RNOA, FATG3_ES1V, FATG4_RNOA, "CMPPAT" }},// data 1

   {{FATG1_ES1H, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "CMPHI"  }, // data 0
    {FATG1_ES1H, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "CMPHI"  }},// data 1

   {{FATG1_ES1L, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "CMPLO"  }, // data 0
    {FATG1_ES1L, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "CMPLO"  }},// data 1

   {{FATG1_RNOA, FATG2_RNOA, FATG3_ES1F, FATG4_RNOA, "CMPMID" }, // data 0
    {FATG1_RNOA, FATG2_RNOA, FATG3_ES1F, FATG4_RNOA, "CMPMID" }},// data 1

   {{FATG1_RNOA, FATG2_RNOA, FATG3_ES1V, FATG4_RNOA, "CMPVAL" }, // data 0
    {FATG1_RNOA, FATG2_RNOA, FATG3_ES1V, FATG4_RNOA, "CMPVAL" }},// data 1

   {{FATG1_RNOA, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "CMPOFF" }, // data 0
    {FATG1_RNOA, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "CMPOFF" }} // data 1
};

// The following array of structures contains the event-specific registers for
// all markers for each compare window format for each pattern data (0 or 1).
struct evm_cmp_window_formats_type
{
    reg_names   event_reg[MSD_CMP_MARKER_NUM];
    const char       *name;

} evm_cmp_window_formats[][2] =
{	
   {{FATG1_RNOA, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "INIT"   }, // data 0
    {FATG1_RNOA, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "INIT"   }},// data 1

   // This is the original code. After we found the PatgenCX mid/valid compare
   // window bug, we decided to replace those events with strobes.
   //{{FATG1_OW_L, FATG2_CW_L, FATG3_OW_F, FATG4_CW_F, "CMPPAT" }, // data 0
   // {FATG1_OW_H, FATG2_CW_H, FATG3_OW_V, FATG4_CW_V, "CMPPAT" }},// data 1

   {{FATG1_OW_L, FATG2_CW_L, FATG3_ES1F, FATG4_ES2F, "CMPPAT" }, // data 0
    {FATG1_OW_H, FATG2_CW_H, FATG3_ES1V, FATG4_ES2V, "CMPPAT" }},// data 1

   {{FATG1_OW_H, FATG2_CW_H, FATG3_RNOA, FATG4_RNOA, "CMPHI"  }, // data 0
    {FATG1_OW_H, FATG2_CW_H, FATG3_RNOA, FATG4_RNOA, "CMPHI"  }},// data 1

   {{FATG1_OW_L, FATG2_CW_L, FATG3_RNOA, FATG4_RNOA, "CMPLO"  }, // data 0
    {FATG1_OW_L, FATG2_CW_L, FATG3_RNOA, FATG4_RNOA, "CMPLO"  }},// data 1

   {{FATG1_RNOA, FATG2_RNOA, FATG3_OW_F, FATG4_CW_F, "CMPMID" }, // data 0
    {FATG1_RNOA, FATG2_RNOA, FATG3_OW_F, FATG4_CW_F, "CMPMID" }},// data 1

   {{FATG1_RNOA, FATG2_RNOA, FATG3_OW_V, FATG4_CW_V, "CMPVAL" }, // data 0
    {FATG1_RNOA, FATG2_RNOA, FATG3_OW_V, FATG4_CW_V, "CMPVAL" }},// data 1

   {{FATG1_RNOA, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "CMPOFF" }, // data 0
    {FATG1_RNOA, FATG2_RNOA, FATG3_RNOA, FATG4_RNOA, "CMPOFF" }} // data 1
};

EVm_MsdPinTS::EVm_MsdPinTS ()
// This is the shadow constructor.
{
    Init();
}

void EVm_MsdPinTS::Init ()
// This is the shadow initializer.
{
    // Initialize formats:
    DriveFormat = (MSD_DRVFMT)TR_NO_INT;
    CompareFormat = MSD_CMPFMT_OFF;
    CompareType = MSD_CMP_STROBE;

    // Initialize user event timing:
    for (int i = 0; i < MSD_MARKER_EVENT_NUM; i++)
        EventTime[i] = TR_NO_FLOAT;
	    
    // Initialize the marker timing delays:
    memset (TGDTime, 0, sizeof(TGDTime));
    memset (TGCTime, 0, sizeof(TGCTime));

    // Initialize the drive format, because an OFF event with unknown events for
    // TG1..TG3 may produce garbage. We also need that for the GetEventTime
    // function to work properly.
    memcpy (TGDEvent0, evm_drv_formats[0][0].event_reg, sizeof(TGDEvent0));
    memcpy (TGDEvent1, evm_drv_formats[0][1].event_reg, sizeof(TGDEvent1));

    // Initialize the compare format. We need that for the GetEventTime
    // function to work properly.
    memcpy (TGCEvent0, evm_cmp_strobe_formats[0][0].event_reg, sizeof(TGCEvent0));
    memcpy (TGCEvent1, evm_cmp_strobe_formats[0][1].event_reg, sizeof(TGCEvent1));

    // Initialize the dirty flags:
    T0PeriodStatus = C0PeriodStatus = DriveStatus =
    (MSD_UPDATE_STATUS)TR_NO_INT;
    
    // Make sure the compare edges get turned off:
    CompareStatus = MSD_UPDATE_NEEDED;
}
    
void EVm_MsdPinTS::SetDriveFormat (MSD_DRVFMT format)
// Stores the drive format into the shadow. Initializes the marker 
// events in the shadow.
{
    // Save the format:
    DriveFormat = format;
    
    // Initialize the event registers with the format defaults:
    memcpy (TGDEvent0, evm_drv_formats[format][0].event_reg, sizeof(TGDEvent0));
    memcpy (TGDEvent1, evm_drv_formats[format][1].event_reg, sizeof(TGDEvent1));
}

void EVm_MsdPinTS::SetCompareFormat (MSD_CMPFMT format, MSD_CMP_TYPE type)
// Stores the compare format into the shadow. Initializes the marker 
// events in the shadow, i.e. picks up the register names for the format events.
{
    // Save the format:
    CompareFormat = format;
    CompareType = type;

    // Initialize the event registers with the format defaults:
    if (type == MSD_CMP_STROBE)
    {
        memcpy (TGCEvent0, evm_cmp_strobe_formats[format][0].event_reg, sizeof(TGCEvent0));
        memcpy (TGCEvent1, evm_cmp_strobe_formats[format][1].event_reg, sizeof(TGCEvent1));
    }
    else
    {
        // Use the init no-action format for the window and put events
	// if the user specifies timing.
        memcpy (TGCEvent0, evm_cmp_window_formats[0][0].event_reg, sizeof(TGCEvent0));
        memcpy (TGCEvent1, evm_cmp_window_formats[0][1].event_reg, sizeof(TGCEvent1));
    }	
}

void EVm_MsdPinTS::SetEventTime (MSD_MARKER_EVENT event, float time)
// Stores the event time into the shadow and figures out which TG will do it. 
// The drive/compare format needs to be known upfront.
{
    // Save the event time:
    EventTime[event] = time;
    
    // Resolve the event time to a TG time:
    switch (event)
    {
        case MSD_DRV_ON:
	    SetDriveTime (MSD_TD1, time);

            // Check if an ON event needs to be asserted, i.e. if it's not a 
	    // surround-by or precede-by drive format which would have this 
	    // event by default:
            if (GetDriveEvent0(MSD_TD1) == FATG1_DNOA)
            {
                SetDriveEvent0 (MSD_TD1, FATG1_ON);
                SetDriveEvent1 (MSD_TD1, FATG1_ON);
            }	
	    break;

        case MSD_DRV_START:
	    SetDriveTime (MSD_TD2, time);
	    break;

        case MSD_DRV_STOP:
	    SetDriveTime (MSD_TD3, time);
	    break;

        case MSD_DRV_OFF:
	    SetDriveTime (MSD_TD4, time);
    
            // Assert an OFF event since it's not part of any format:
            SetDriveEvent0(MSD_TD4, FATG4_OFF);
            SetDriveEvent1(MSD_TD4, FATG4_OFF);
	    break;

        case MSD_CMP_START:
	    SetCompareTime (MSD_TC1, time);
	    SetCompareTime (MSD_TC3, time);
	    
	    // Assert start events if it's a window format.
	    // We do it here, because we don't know if the window 
	    // will close and open in the same timing set.
	    if (CompareType == MSD_CMP_WINDOW)
	    {
	        SetCompareEvent0 (MSD_TC1, 
		    evm_cmp_window_formats[CompareFormat][0].event_reg[MSD_TC1]);
	        SetCompareEvent1 (MSD_TC1, 
		    evm_cmp_window_formats[CompareFormat][1].event_reg[MSD_TC1]);
	        SetCompareEvent0 (MSD_TC3, 
		    evm_cmp_window_formats[CompareFormat][0].event_reg[MSD_TC3]);
	        SetCompareEvent1 (MSD_TC3, 
		    evm_cmp_window_formats[CompareFormat][1].event_reg[MSD_TC3]);
            }		    
	    break;

        case MSD_CMP_STOP:
	    SetCompareTime (MSD_TC2, time);
	    SetCompareTime (MSD_TC4, time);

	    // Assert stop events if it's a window format.
	    // We do it here, because we don't know if the window 
	    // will close and open in the same timing set.
	    if (CompareType == MSD_CMP_WINDOW)
	    {
	        SetCompareEvent0 (MSD_TC2, 
		    evm_cmp_window_formats[CompareFormat][0].event_reg[MSD_TC2]);
	        SetCompareEvent1 (MSD_TC2, 
		    evm_cmp_window_formats[CompareFormat][1].event_reg[MSD_TC2]);
	        SetCompareEvent0 (MSD_TC4, 
		    evm_cmp_window_formats[CompareFormat][0].event_reg[MSD_TC4]);
	        SetCompareEvent1 (MSD_TC4, 
		    evm_cmp_window_formats[CompareFormat][1].event_reg[MSD_TC4]);
            }		    
	    break;
    default:
        break;
    }
}

