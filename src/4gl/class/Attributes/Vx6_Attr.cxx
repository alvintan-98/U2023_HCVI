/***************************************************************************
        Copyright (C) LTX Corporation 2000. All rights reserved.

        Module: Vx6_Attr.cxx

        Created: Ravi Kant

        Date: 12/8/2003

        Purpose: Implement the Vx6 attribute class

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:
//////////////////////////////////////////////////////////////
        History:

 ***************************************************************************/

#include <stdio.h>
#include <Vx6_Attr.hxx>
//#include "include/Vx6_AttrTable.hxx"
#include "include/PinAttr.hxx"

#if defined (PHASE_TPA)
        /* The MRI compiler is not handling enumerated types correctly */
        /* the work arround is to put "enum" in front of them -MMS 10/15/93 */
#define MRI_ENUM_PATCH enum
#else
#define MRI_ENUM_PATCH
#endif /* PHASE_TPA */

static evTestChAttr FXHV_BoardAttr (evAttr_PECFX, evAttr_PECHV);
static evTestChAttr HSHD_BoardAttr (evAttr_PECHS, evAttr_PECHD);
static evTestChAttr HVHSHD_BoardAttr (evAttr_PECHV, evAttr_PECHS, evAttr_PECHD);

/*-------------------------------------------
	Vx6_Attr::constructor
  -------------------------------------------*/
Vx6_Attr::Vx6_Attr (const Vx6_Attr & other)
{
  word[0] = other.word[0]; 
  word[1] = other.word[1]; 
  word[2] = other.word[2]; 
  word[3] = other.word[3];
}

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) 
/* These are not available on TPA */
Vx6_Attr::Vx6_Attr ( const TS_Attr & other  )
{ 
  word[0] = other.Word (0);
  word[1] = other.Word (1); 
  word[2] = other.Word (2); 
  word[3] = other.Word (3); 
}

#endif /* PHASE_EXEC_LIB || PHASE_EV_LIB || PHASE_TM || PHASE_EXEC_TOOLS || PHASE_EV_TOOLS || PHASE_BUILD_PREP */
/* class Vx6_Attr */
	
/*-------------------------------------------
	Vx6_Attr::operator=
  -------------------------------------------*/
Vx6_Attr & Vx6_Attr::
operator = (const Vx6_Attr & other) {
    word[0] = other.word[0];
    word[1] = other.word[1];
    word[2] = other.word[2];
    word[3] = other.word[3];
    return *this;
}

/*-------------------------------------------
	Vx6_Attr::operator&
  -------------------------------------------*/
Vx6_Attr & Vx6_Attr::
operator &= (const Vx6_Attr & other) {
    word[0] &= other.Word (0);
    word[1] &= other.Word (1);
    word[2] &= other.Word (2);
    word[3] &= other.Word (3);
    return *this;
}

/*-------------------------------------------
	Vx6_Attr::operator|
  -------------------------------------------*/
Vx6_Attr & Vx6_Attr::
operator |= (const Vx6_Attr & other) {
    word[0] |= other.Word (0);
    word[1] |= other.Word (1);
    word[2] |= other.Word (2);
    word[3] |= other.Word (3);
    return *this;
}

/*-------------------------------------------
	Vx6_Attr::operator==
  -------------------------------------------*/
boolean Vx6_Attr::
 operator == (const Vx6_Attr & other) const
{
    if ((word[0] == other.word[0]) && (word[1] == other.word[1]) && (word[2] == other.word[2]) && (word[3] == other.word[3]))
	return TRUE;

    if ((VAttrType () != other.VAttrType ()) || (VDriveEvents () != other.VDriveEvents ()) || (VCompareEvents () != other.VCompareEvents ()) || 
		(VDrvLS () != other.VDrvLS ()) || (VCmpLS () != other.VCmpLS ()) ||
		(VCalMode () != other.VCalMode ())) {
	return FALSE;
    }

    if (VAttrType () && (AttrType () != other.AttrType ())) {
	return FALSE;
    }

			/* Events */
    if (VTGD1Events () && (TGD1Events () != other.TGD1Events ())) {
	return FALSE;
    }
    if (VTGD2Events () && (TGD2Events () != other.TGD2Events ())) {
	return FALSE;
    }
    if (VTGD3Events () && (TGD3Events () != other.TGD3Events ())) {
	return FALSE;
    }
    if (VTGD4Events () && (TGD4Events () != other.TGD4Events ())) {
	return FALSE;
    }

			/* Events */
    if (VTGR1Events () && (TGR1Events () != other.TGR1Events ())) {
	return FALSE;
    }
    if (VTGR2Events () && (TGR2Events () != other.TGR2Events ())) {
	return FALSE;
    }
    if (VTGR3Events () && (TGR3Events () != other.TGR3Events ())) {
	return FALSE;
    }
    if (VTGR4Events () && (TGR4Events () != other.TGR4Events ())) {
	return FALSE;
    }
    
			/* Drive LS */
    if (VSyncMode () && (GetSyncMode () != other.GetSyncMode ())) {
	return FALSE;
    }
    if (VMuxMode () && (MuxMode () != other.MuxMode ())) {
	return FALSE;
    }
    if (VDrvEnable () && (DrvEnable () != other.DrvEnable ())) {
	return FALSE;
    }

			/* Compare LS */
    if (VCmpEnable () && (CmpEnable () != other.CmpEnable ())) {
	return FALSE;
    }
    if (VRespState () && (RespState () != other.RespState ())) {
	return FALSE;
    }
    if (VLoadMode () && (LoadMode () != other.LoadMode ())) {
	return FALSE;
    }
    if (VCmpDiffMode () && (CmpDiffMode () != other.CmpDiffMode ())) {
	return FALSE;
    }

    if (VHiperMode () && (HiperMode () != other.HiperMode ())) {
	return FALSE;
    }
    if (VDnRnMode () && (DnRnMode () != other.DnRnMode ())) {
	return FALSE;
    }
    if (VWaveformDirection () && (WaveformDirection () != other.WaveformDirection ())) {
	return FALSE;
    }

		 	/* Calibration */
    if (VCalMode () && (CalMode () != other.CalMode ())) {
	return FALSE;
    }
    return TRUE;
}

/*-------------------------------------------
	Vx6_Attr::operator!=
  -------------------------------------------*/
boolean Vx6_Attr::
 operator != (const Vx6_Attr & other) const
{
    return boolean (!(*this == other));
}

/*-------------------------------------------
	Vx6_Attr::Zap()
  -------------------------------------------*/
void Vx6_Attr::
Zap ()
{
    word[0] = word[1] = word[2] = word[3] = 0;
}

/*-------------------------------------------
	Vx6_Attr::SetComplete()
  -------------------------------------------*/
void Vx6_Attr::
SetComplete (ev_AttrSection range)
{
    Vx6_Attr other (0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);	/* This will set every Valid bit */

    if (range & (AttrDrvFormat | AttrCmpFormat)) {
	VDriveEvents (other.VDriveEvents ());
	VCompareEvents (other.VCompareEvents ());
    }

    if (range & AttrDrvLoSpeed) {
	VHiperMode (other.VHiperMode ());
    }

    if (range & AttrDrvLoSpeed) {
	VDrvLS (other.VDrvLS ());
    }

    if (range & AttrCmpLoSpeed) {
	VCmpLS (other.VCmpLS ());
    }

    if (range & AttrCalSection) {
	VCalMode (other.VCalMode ());
    }

    if (range & AttrLSSection) {
        VMuxMode(other.VMuxMode());
    }
}

/*-------------------------------------------
	Vx6_Attr::Complete()
  -------------------------------------------*/
boolean Vx6_Attr::
Complete (ev_AttrSection range) const
{
    Vx6_Attr other (0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff);	/* This will set every Valid bit */

    if (range & (AttrDrvFormat | AttrCmpFormat)) {
	if ((VDriveEvents () != other.VDriveEvents ()) ||
	    (VCompareEvents () != other.VCompareEvents ())) {
	    return FALSE;
	}
    }

    if (range & AttrDrvLoSpeed) {
	if (VHiperMode () != other.VHiperMode ()) {
	    return FALSE;
	}
    }

    if (range & AttrDrvLoSpeed) {
	if (VDrvLS () != other.VDrvLS ()) {
	    return FALSE;
	}
    }

    if (range & AttrCmpLoSpeed) {
	if (VCmpLS () != other.VCmpLS ()) {
	    return FALSE;
	}
    }

    if (range & AttrCalSection) {
	if (VCalMode () != other.VCalMode ()) {
	    return FALSE;
	}
    }

    if (range & AttrLSSection) {
        if (VMuxMode () != other.VMuxMode()) {
	    return FALSE;
	}
    }

    return TRUE;
}

/*-------------------------------------------
	Vx6_Attr::Pemode()
  -------------------------------------------*/
unsigned Vx6_Attr::
Pemode () const
{
    int32 ret = EVr_PE2_NORMAL;
    if (VLoadMode ()) {
	switch (LoadMode ()) {
	    case Lnorm:
		ret = EVr_PE2_NORMAL;
		break;
	    case Loff:
		ret = EVr_PE2_LOAD_OFF;
		break;
	    case Lon:
		ret = EVr_PE2_LOAD_ON;
		break;
	    case Dlow:
		ret = EVr_PE2_DRIVE_LO;
		break;
	    case Pull_down:
		ret = EVr_PE2_PULL_DOWN;
		break;
	    case Dhigh:
		ret = EVr_PE2_DRIVE_HI;
		break;
	    case Pull_up:
		ret = EVr_PE2_PULL_UP;
		break;
	    case PDownNoLoad:
	    case ZRTD_Pull_down:
		ret = EVr_PE2_PULL_DOWN_NL;     // For ZRTD program PULL_DOWN_NL
		break;
	    case PUpNoLoad:
	    case ZRTD_Pull_up:
		ret = EVr_PE2_PULL_UP_NL;       // For ZRTD program PULL_UP_NL
		break;
	    case LVtt:
		ret = EVr_LOAD_VTT_ENABLE;
		break;
            case LHVtt:
                ret = EVr_LOAD_HVTT_ENABLE;	// HV: High Voltage Mode enable (only for PECHS/HD). 1=High Voltage Drive mode
                break;
	    default:
		break;
	}
    }

    /*
     * HELP - Low Voltage mode needs a home
     *
     */
      
//     ret |= (EVr_PEMODE_LV_WP | EVr_PEMODE_DRIVE_WP);
//     if (VDriverMode()) {
// 	switch (DriverMode()) {
// 	    case LVMode:
// 		ret |= EVr_PEMODE_LV_BIT;
// 		break;
// 	    case LVHighSpeed:
//          case ReLatch_DDR:
// 		ret |= (EVr_PEMODE_LV_BIT | EVr_PEMODE_DRIVER_ON);
// 		break;
// 	    case HVMode:
// 	    default:
// 		break;
// 	}
//     }

    return ret;
}

/*-------------------------------------------
	Vx6_Attr::DclcrDiffWithCmpDiff()
  -------------------------------------------*/
#ifdef TPA
unsigned Vx6_Attr::
DclcrDiffWithCmpDiff (int t_pin, bool CmpDiffByPinModes) const
{
    unsigned ret = 0;
    evTestChAttr *tchAttrPtr = GetAttrForTesterCh (t_pin);
    if ((tchAttrPtr != NULL) && (tchAttrPtr -> IsAnyAttrFlagSet (HVHSHD_BoardAttr) == true)) {
	ret = 0x00800000;	// By default reset the DM bits
	if (VHiperMode () == TRUE) {
	    switch (HiperMode ()) {
		case HNorm:   break;
		case DDiff:   ret |= 0x00100000; break;
		case DLoV:    break; /* Not supported */
		case DVLDiff: break; /* Not supported */
		default: break;
	    } // switch (HiperMode ())
	} // if (VHiperMode () == TRUE)
	if (CmpDiffByPinModes == true) {
	    ret |= 0x00080000;	// By default reset the CM bits
	    if (VCmpDiffMode () == TRUE) {
		switch (CmpDiffMode ()) {
		    case CNoDiff: break;
		    case CDiff:   ret |= 0x00010000; break;
		    default: break;
		} // switch (CmpDiffMode ())
	    } // if (VCmpDiffMode () == TRUE)
	} // if (CmpDiffByPinModes == true)
    } // if ((tchAttrPtr != NULL) && ...)
    return ret;
}
#endif

// /*-------------------------------------------
// 	Vx6_Attr::Pediff()
//   -------------------------------------------*/
// unsigned Vx6_Attr::
// #if defined(TPA)
// Pediff (int pin) const
// #else
// Pediff (int) const
// #endif
// {
//     unsigned int ret = 0x9090;  // Reset reclock, compare mode, invert, and drive mode by default
//     if (VMuxMode () && (MuxMode () == Muxed)) {
//         ret |= 0x900;           // Set Compare Mux mode
//     }
// #if defined(TPA)
//     if (((pin & 0x1) == 0) && (VHiperMode())) {
//         switch (HiperMode ()) {
// 	    case DVLDiff:      return (ret | 0x48);
//             case DDiff:         return (ret | 0x42);
//             case HNorm:         return (ret);
// 	    case DLoV:          // HELP - low voltage mode is only supported with differential drive
//             default:
// 		break;
//         }
//     }
// #endif
// }

// /*-------------------------------------------
// 	Vx6_Attr::Pediff(unsigned)
//   -------------------------------------------*/
// void Vx6_Attr::
// Pediff (unsigned int bits)
// {
//     VMuxMode (TRUE);
//     if ((bits & 0x900) || (bits & 0xD00)) { // Check for Compare Mux mode (normal and zrtd modes)
//         MuxMode (Muxed);
//     }
//     VHiperMode(TRUE);
//     if (( bits & 0x48) == 0x48) {
// 	HiperMode(DVLDiff);
//     }
//     else if (( bits & 0x42) == 0x42) {
//     	HiperMode(DDiff);
//     }
//     else {
// 	HiperMode(HNorm);
//     }
// }

#define EVe_SPEDIFF_ATTR_DDIFF_BITS   (EVr_SPEDIFF_DRIVE_INV_DATA_MASK | EVr_SPEDIFF_DRIVE_MUX_DATA_MASK)
#define EVe_SPEDIFF_ATTR_DVLDIFF_BITS (EVe_SPEDIFF_ATTR_DDIFF_BITS | EVr_SPEDIFF_DRIVE_LV_DATA_MASK)

#if !TPA
#endif

/*-------------------------------------------
	Vx6_Attr::FafmtmdCmp()
  -------------------------------------------*/
unsigned Vx6_Attr::
FafmtmdCmp () const
{
    unsigned ret = 0x00200000;			// Setup write protect.
    if (VCmpEnable ()) {
	Cmp_enable enable = CmpEnable ();
	switch (enable) {
	    case Con:
	    case SS_Clk:
	    case DDSS_Clk:
            case SS_DDR:
            case DDSS_DDR:
            case SS_SDR_Rise:
            case SS_SDR_Fall:
		// ret |= 0x00200000;		// same as write protect above
		break;
	    case MaskActive: 		
		ret |= 0x00010000;	
		break;
	    case MaskFloat: 		
		ret |= 0x00020000;	
		break;
	    case Coff:
	    default:		
		ret |= 0x00030000;	
		break;
	}
    }
    return ret;
}

/*-------------------------------------------
	Vx6_Attr::FafmtmdDrv()
  -------------------------------------------*/
unsigned Vx6_Attr::
FafmtmdDrv () const
{
    unsigned ret = 0x20;					// Setup write protect.
    if (VDrvEnable ()) {
	Drv_enable enable = DrvEnable ();
	switch (enable) {
	    case Don: 		
            case Aclock: 
                ret |= 0x3;	
		break;
	    case Doff: 		
		ret |= 0x2;	
		break;
        default: break;
	}
    }
    if (VDataEnable ()) {
	Data_enable enable = DataEnable ();
	switch (enable) {
	    case Drlow: 		
		ret |= 0x8;	
		break;
	    case Drhigh: 		
		ret |= 0xC;	
		break;
	}
    }
    return ret;
}

/*-------------------------------------------
	Vx6_Attr::Vxscmd()
  -------------------------------------------*/
unsigned Vx6_Attr::
Vxscmd (int t_pin) const
{
    unsigned ret = (0x2 << (2 * (t_pin & 0x3)));	// By default reset the channel out of Sync Clock mode
    if (VSyncClock () && (GetSyncType () != AttrNonSync)) {
	switch (GetSyncMode ()) {
	    case AttrSyncFreeRun: 		// Free Run Mode: Once ENTG goes true, sync clock will output 
		ret |= 0x00000600;		// until this mode is written OFF.
		break;
	    case AttrSyncGated:		// Slave Mode, Reload PSEN & TG at start of each period. 				
		ret |= 0x00000500;
		break;
	    case AttrSyncContinuous:  	// HELP - we don't have continous mode in VX6 ??
	    default:
		ret |= 0x00000400;	// Default : PGEN Mode
		break;
	}
	// stuff the sync clock channel information.
        ret |= (0x1 << (2 * (t_pin & 0x3)));
    }
    return ret;
}

/*-------------------------------------------
	Vx6_Attr::Vxscmd()
  -------------------------------------------*/
#ifdef TPA
unsigned Vx6_Attr::
Pstmux (int t_pin) const
{
    unsigned ret = 0;
    evTestChAttr *tchAttrPtr = GetAttrForTesterCh (t_pin);
    if ((tchAttrPtr != NULL) && (tchAttrPtr -> IsAnyAttrFlagSet (HSHD_BoardAttr) == true)) {
	ret = 0xA0000000;	// By default reset the HD and HC bits
	if (VMuxMode () && (MuxMode () == QuadMuxed)) {
	    ret |= 0x10000000;	// Enable the HD bit for 4-way mux (HC would be enabled by Capture Driver)
	} // if (VMuxMode () && ...)
    } // if ((tchAttrPtr != NULL) && ...)
    return ret;
}
#endif

#if defined (TPA)
/*-------------------------------------------
	Vx6_Attr::Tgmode(int)
  -------------------------------------------*/
unsigned Vx6_Attr::
Tgmode (int t_pin) const
{
    unsigned ret = 0x4800;                        /* by default reset HFM and MUX MODE */
	ret = 0x00814800;	// by default set Non-MUX, reset Mix-Signal-Format mode, set Normal mode, reset MUXM mode (not used on FX1)
	if (VMuxMode () && (MuxMode () == Muxed)) {
	    ret |= 0x00700000;	// set both Drive and Compare mux
	}
	if (VAttrType () && (AttrType () == AttrMSD)) {
	    unsigned msf_mode_bits = 0x00008000;	// by default set Mixed Signal Format (MSF) Mode
	    if (VTimingMode () && (TimingMode () == Emr)) {
		// Under EMR mode, for PEC's using FX1 Patgen, we use the VLSI mode, hence reset the msd_mode_bits
		// On PEC's using FX2 Patgen, we use the MSD mode.
		evTestChAttr *t_pin_attr = ev_conf.GetTesterChannelAttr (t_pin);
		if ((t_pin_attr != NULL) && (t_pin_attr -> IsAnyAttrFlagSet (FXHV_BoardAttr) == true)) {
		    msf_mode_bits = 0;
		} // if ((t_pin_attr != NULL) && ...)
	    } // if (VTimingMode () && ...)
	    ret |= msf_mode_bits;
	}
	if (VHFMode()) {
	    switch (HFMode()) {
		case HFMNorm:
		    ret |= 0x4000;
		    break;
		    /*
		     * There is no DMM mode in hardware, instead use the TMM mode to emulate DMM mode.
		     */
		case DMM:
		    ret |= 0x7000;  // use TMM mode
		    break;
		case TMM:
		    ret |= 0x7000;
		    break;
		case QMM:
		    ret |= 0x6000;
		    break;
		    /* Ravi - QMMFDR will be added as a part of separate project */
		default:
		    ret |= 0x4000;
		    break;
	    } // switch (HFMode())
	} // if (VHFMode())
    return ret;
}
#endif

/*-------------------------------------------
	Vx6_Attr::GetSetupValue (int t_pin)
  -------------------------------------------*/
unsigned Vx6_Attr::
GetSetupAttr () const
{
    unsigned return_value = 0;
    if (VDnRnMode () == TRUE) {
	switch (DnRnMode ()) {
	    case D4R0:  return_value |= 0x18000000; break;
	    case D3R1:  return_value |= 0x14000000; break;
	    case D2R2:  return_value |= 0x10000000; break;
	    case D3R1b: return_value |= 0x1C000000; break;
	}
	if (VAttrType () && (AttrType () == AttrNorm)) {
	    return_value |= 0x03000000;
	}
    }
    if (VMuxMode () && (MuxMode () == QuadMuxed)) {
	// For QuadMux to work, need to also set SETUP.VD6SEL = 10 : VD[6:3]  PTSA[3:0]
	return_value |= 0x03000000;
    }
    return (return_value);
}


#if defined (TPA)
/*-------------------------------------------
	Vx6_Attr::GetSetupValue (int t_pin)
  -------------------------------------------*/
unsigned Vx6_Attr::
Setup (int t_pin) const
{
    unsigned return_value = 0;
    // Check whether DnRn needs to be programmed
    if (VDnRnMode () == TRUE) {
	// Check whether the tester channel is programmed in 32 TCH mode.
	// We do not need to program the DnRn, if the board/channel is in 16 TCH mode.
	evTestChAttr *t_pin_attr = ev_conf.GetTesterChannelAttr (t_pin);
	if ((t_pin_attr != NULL) && (t_pin_attr -> IsAttrFlagSet (evAttr_MD32CH) == true)) {
	    switch (DnRnMode ()) {
		case D4R0:  return_value |= 0x18000000; break;
		case D3R1:  return_value |= 0x14000000; break;
		case D2R2:  return_value |= 0x10000000; break;
		case D3R1b: return_value |= 0x1C000000; break;
	    } // switch (DnRnMode ())
	    // Under VLSI 32 TCH mode, need to also set SETUP.VD6SEL = 10 : VD[6:3]  PTSA[3:0]
	    if (VAttrType () && (AttrType () == AttrNorm)) {
		return_value |= 0x03000000;
	    } // if (VAttrType () && ...)
	} // if (((t_pin_attr != NULL) && ...))
    } // if (VDnRnMode () == TRUE)
    if (VMuxMode () && (MuxMode () == QuadMuxed)) {
	// For QuadMux to work, need to also set SETUP.VD6SEL = 10 : VD[6:3]  PTSA[3:0]
	return_value |= 0x03000000;
    } // if (VMuxMode () && ...)
    return (return_value);
}
#endif


#if defined (TPA)
/*-------------------------------------------
	Vx6_Attr::Msfmm (int t_pin)
  -------------------------------------------*/
unsigned Vx6_Attr::
Msfmm (int t_pin) const
{
    unsigned return_value = EVr_MSFMM_DRIVE_OFF_AT_RECEIVE; // For MSDI the default MSDMM is DriveOff at Receive

    if (VTimingMode () && (TimingMode () == Ignore)) {
	return_value = 0xFFFFFFFF; // Mask all the marker events
    } // if (VTimingMode () && ...)
    else {
	// Check whether MSFMM needs to change based on DnRn setting and whether t_pin is in 32 TCH mode or not
	if (VDnRnMode () == TRUE) {
	    // Check whether the tester channel is programmed in 32 TCH mode.
	    // We do not need to program the DnRn, if the board/channel is in 16 TCH mode.
	    evTestChAttr *t_pin_attr = ev_conf.GetTesterChannelAttr (t_pin);
	    if (t_pin_attr != NULL) {
		if (t_pin_attr -> IsAttrFlagSet (evAttr_MD32CH) == true) {
		    switch (DnRnMode ()) {
			case D4R0:  return_value = 0xFFFFFFF0; break;
			case D3R1:  return_value = 0xFFD8FFF8; break;
			case D2R2:  return_value = 0xFFCEFFFC; break;
			case D3R1b: return_value = 0xFFE4FFF4; break;
		    } // switch (DnRnMode ())
		} // if (t_pin_attr -> IsAttrFlagSet (evAttr_MD32CH) == true)
	    } // if (t_pin_attr != NULL)
	} // if (VDnRnMode () == TRUE)
    } // else part of if (VTimingMode () && ...)
    return (return_value);
}
#endif
/*-------------------------------------------
	Vx6_Attr::id()
  -------------------------------------------*/
const char *Vx6_Attr::
id () const
{
    static char buffer[8][40];
    static int index;
    index = (index + 1) & 0x7;
    sprintf (buffer[index], "%08x:%08x:%08x:%08x", word[0], word[1], word[2], word[3]);
    return buffer[index];
}				       /* id() */

#if PHASE_EXEC_LIB | PHASE_EV_LIB | 0


/*-------------------------------------------
	Vx6_Attr::ReportLoSpeedError()
  -------------------------------------------*/
#define MAX_ERR_LINES	8


/*-------------------------------------------
	Vx6_Attr::Major()
  -------------------------------------------*/

#define DRV_TG1_SHIFT  15
#define DRV_TG2_SHIFT  10
#define DRV_TG3_SHIFT  5

static TransMajorId sync_majors[Vx6_TranslationTable::NonSync] = {
    Vx6_Attr::SingleSyncMajor,			// Data 1, single sync using TG1/TG2. 
    Vx6_Attr::SingleSyncMajor << DRV_TG3_SHIFT,	// Data 1, single sync using TG3/TG4.
    Vx6_Attr::SingleSyncMajor << DRV_TG2_SHIFT,	// Data 0, single sync using TG1/TG2.
    Vx6_Attr::SingleSyncMajor << DRV_TG1_SHIFT,	// Data 0, single sync using TG3/TG4.
    Vx6_Attr::DualSyncMajor,			// Data 1, dual sync.
    Vx6_Attr::DualSyncMajor << DRV_TG3_SHIFT,	// Data 0, dual sync.
};

extern int ev_Vx6_sync_types[Vx6_TranslationTable::NonSync][EVT_MaxNumMarkers];    // Defined in file Vx6_TranslationTable.cxx

TransMajorId Vx6_Attr::
DriveMajor () const {

    if (VSyncClock ()) {
        return sync_majors[0];
    }

    unsigned tg1 = TGD1Events();
    unsigned tg2 = TGD2Events();
    unsigned tg3 = TGD3Events();
    unsigned tg4 = TGD4Events();

    unsigned evts = (((tg1 > LowIfZero) ? NoAction : (tg1 << DRV_TG1_SHIFT)) |
		     ((tg2 > LowIfZero) ? NoAction : (tg2 << DRV_TG2_SHIFT)) |
		     ((tg3 > LowIfZero) ? NoAction : (tg3 << DRV_TG3_SHIFT)) |
		     ((tg4 > LowIfZero) ? NoAction : (tg4)));

    return TransMajorId (evts);
}

#define DRV_TG1_MASK 0x000F8000
#define DRV_TG2_MASK 0x00007C00
#define DRV_TG3_MASK 0x000003E0
#define DRV_TG4_MASK 0x0000001F

#define CMP_TG1_SHIFT  15
#define CMP_TG2_SHIFT  10
#define CMP_TG3_SHIFT  5

TransMajorId Vx6_Attr::
CompareMajor () const {

    unsigned tg1 = TGR1Events();
    unsigned tg2 = TGR2Events();
    unsigned tg3 = TGR3Events();
    unsigned tg4 = TGR4Events();

    tg1 = (tg1 < FirstCompareEvent) ? NoAction : ((tg1 - FirstCompareEvent) << CMP_TG1_SHIFT);
    tg2 = (tg2 < FirstCompareEvent) ? NoAction : ((tg2 - FirstCompareEvent) << CMP_TG2_SHIFT);
    tg3 = (tg3 < FirstCompareEvent) ? NoAction : ((tg3 - FirstCompareEvent) << CMP_TG3_SHIFT);
    tg4 = (tg4 < FirstCompareEvent) ? NoAction :  (tg4 - FirstCompareEvent);
    return TransMajorId (tg1 | tg2 | tg3 | tg4);
}


#define CMP_TG1_MASK 0x000F8000
#define CMP_TG2_MASK 0x00007C00
#define CMP_TG3_MASK 0x000003E0
#define CMP_TG4_MASK 0x0000001F



/*-------------------------------------------
	Vx6_Attr::SetDefaults()
  -------------------------------------------*/
#endif // PHASE_EXEC_LIB | PHASE_EV_LIB | PHASE_ART
