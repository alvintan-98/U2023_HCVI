////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <X11/Xlib.h>
#include <primitives.h>

extern Display* DisplayP;
/////////////////////////////////////////////////////////////////////////////////
 
/////////////////////////////////////////////////////////////////////////////////////
const char *EV_assign_icon_file (ev_type object_type)
{
    switch (object_type)
    {
      case EV_MEMORY_DESCRIPTOR: // LTXsj22493 9-9-98 VG
	{
            char *xdefmd_ph = XGetDefault(DisplayP,"enVision", "MemoryPhoto" );
            if (xdefmd_ph ) return xdefmd_ph;
            else return "memory.pm";
	}
      case EV_MEMORY_BITMAP: // LTXsj22493 9-9-98 VG
	{
            char *xdefbm_ph = XGetDefault(DisplayP,"enVision", "BitmapPhoto" );
            if ( xdefbm_ph ) return  xdefbm_ph;
            else return "bitmap.pm";
	}
      case EV_AXIS:	// 5-17-93 VG
        {
            TR_DEBUG0( GHOST,BIT_4,0,"Before XGetDefault for AxisPhoto");
            char *xdefaxis_ph = XGetDefault(DisplayP,"enVision", "AxisPhoto" );
            if (xdefaxis_ph) return xdefaxis_ph;
            else return "axis.pm";
        }
      case EV_LOADBOARD:	
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for LoadboardPhoto");
            char *xdefloadboard_ph = XGetDefault(DisplayP,"enVision", "LoadboardPhoto" );
            if (xdefloadboard_ph) return xdefloadboard_ph;
            else return "loadboard.pm";
        }
      case EV_PIN:
      case EV_PIN_STATE : // 3-7-95 VG
      case EV_PIN_GROUP:	
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for PinPhoto");
            char *xdefpin_set_ph = XGetDefault(DisplayP,"enVision", "PinPhoto" );
            if (xdefpin_set_ph) return xdefpin_set_ph;
            else return "pin_set.pm";
        }
      case EV_LEVELS:		
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for LevelsPhoto");
            char *xdeflevels_ph = XGetDefault(DisplayP,"enVision", "LevelsPhoto" );
            if (xdeflevels_ph) return xdeflevels_ph;
            else return "levels.pm";
        }
      case EV_MICRO_FLOW:		
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for MicroFlowPhoto");
            char *xdeflevels_ph = XGetDefault(DisplayP,"enVision", "MicroFlowPhoto" );
            if (xdeflevels_ph) return xdeflevels_ph;
            else return "MicroFlow.pm";
        }
      case EV_SPEC: 
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for SpecPhoto");
            char *xdefspec_ph = XGetDefault(DisplayP,"enVision", "SpecPhoto" );
            if (xdefspec_ph) return xdefspec_ph;
            else return "spec.pm";
        }
      case EV_PAT_SEQ:	
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for PatternPhoto");
            char *xdefpattern_ph = XGetDefault(DisplayP,"enVision", "PatternPhoto" );
            if (xdefpattern_ph) return xdefpattern_ph;
            else return "pattern.pm";
        }
      case EV_MID_TEST_METHOD:		
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for TestMethodPhoto");
            char *xdefTM_ph = XGetDefault(DisplayP,"enVision", "TestMethodPhoto" );
            if (xdefTM_ph) return xdefTM_ph;
            else return "miscTM.pm";
        }
      case EV_MASK:		
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for MaskPhoto");
            char *xdefMask_ph = XGetDefault(DisplayP,"enVision", "MaskPhoto" );
            if (xdefMask_ph) return xdefMask_ph;
            else return "mask.pm";
        }
      case EV_CTEST:  // 105616 12-20-2005 MEM
          {
              TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for ConcurrentPhoto");
              char *xdeftest_ph = XGetDefault(DisplayP,"enVision", "ConcurrentPhoto" );
              if (xdeftest_ph) return xdeftest_ph;
              else return "concurrent.pm";
          }
      case EV_ETEST:		
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for ETestPhoto");
            char *xdeftest_ph = XGetDefault(DisplayP,"enVision", "ETestPhoto" );
            if (xdeftest_ph) return xdeftest_ph;
            else return "etest.pm";
        }
      case EV_UTEST:		
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for UTestPhoto");
            char *xdeftest_ph = XGetDefault(DisplayP,"enVision", "UTestPhoto" );
            if (xdeftest_ph) return xdeftest_ph;
            else return "utest.pm";
        }
      case EV_WAVEFORM_TABLE : 
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for CycleFormatPhoto");
            char *xdefcycle_format_ph = XGetDefault(DisplayP,"enVision", "CycleFormatPhoto" );
            if (xdefcycle_format_ph) return xdefcycle_format_ph;
            else return "wave.pm";
        }
      case EV_WFCAPTURE:
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for WFCapturePhoto");
            char *xdefwf_capture_ph = XGetDefault(DisplayP,"enVision", "DefaultPhoto" );
            if (xdefwf_capture_ph) return xdefwf_capture_ph;
            else return "unknown.pm";
        }
      case EV_CALIBRATION:  // added for spr.2293, 11-29-95 VG
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for EV_CALIBRATION ");
            char *cal_ph = XGetDefault(DisplayP,"enVision", "CalibrationPhoto" );
            if (cal_ph) return cal_ph;
            else return "calibration.pm";
        }
      case EV_MSD_OBJ: // 95535 msd work 11-30-04 VG
        {
	  char *msd_ph = XGetDefault(DisplayP, "enVision", "MSDObject");
	  if (msd_ph ) return msd_ph;
	  else return "msd.pm";
        }
      default:
        {
            TR_DEBUG0(GHOST,BIT_4,0,"Before XGetDefault for DefaultPhoto");
            char *xdefdefault_ph = XGetDefault(DisplayP,"enVision", "DefaultPhoto" );
            if (xdefdefault_ph) return xdefdefault_ph;
            else return "unknown.pm";
        }
    }
}





