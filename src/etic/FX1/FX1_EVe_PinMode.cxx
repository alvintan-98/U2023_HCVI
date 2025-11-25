/**********************************************************************
     Created:   Rajshri Kumar

     Module:    FX1_EVe_PinMode.cxx

     Description:

     History:

***********************************************************************/

#include <etic/EVe_PinMode.hxx>

#ifdef TPA
#include <pattern_load.h>
#endif

// ETIC_DEFINITIONS(EVe_PinMode);

#if TPA
#define EVr_FX1_LMODE_MASK	0x110337

void EVe_PinMode::
SetPinMode()
{
   Region_Timer rt( "EVe_PinMode::SetPinMode", __FILE__, __LINE__, this );

    reg_names RespReg = FAPFMSK;
    reg_names PecReg  = PEPINFUN;

    int32 perel_data = 0, pemode_data = 0, perly_data = 0;

    RTTS_TRACE5(EV_PIN_MODE,"EVe_PinMode::SetPinMode(%d, Drive Format = %d, DriverMode = %d, StrobeMode = %d, LoadMode = %d)"
		, (int)PinDef, DriveFormat, DriverMode, StrobeMode, LoadMode); 

    ev_PT_section_ssid &AS_ssid = GlobalSectionInfo.GetActiveSectionSSID (); /* Operate on the ssids for active section */
    bool pat_setup_context = (AS_ssid.DigitalControllerType == ev_Dig_PatSetup) ? true : false;

    if (StrobeMode != EV_STROBE_NC) { /* program response board */
        boolean disable_mask = FALSE;
	int32 fapfm_data = 3;
	
	int32 fafmtmd_data = 0x00200000;    // set default strobe mode to "Normal"

	switch(StrobeMode) {
	  case EV_STROBE_NORM:	disable_mask = TRUE;  fapfm_data = 2;	fafmtmd_data = 0x00200000; break;
	  case EV_STROBE_MASK:	disable_mask = FALSE; fapfm_data = 3;	fafmtmd_data = 0x00200000; break;
	  case EV_STROBE_FLOAT:	disable_mask = TRUE;  fapfm_data = 2;	fafmtmd_data = 0x00210000; break;
	  case EV_STROBE_STATE:	disable_mask = TRUE;  fapfm_data = 2;	fafmtmd_data = 0x00220000; break;
	  case EV_STROBE_LEVEL:	disable_mask = TRUE;  fapfm_data = 2;	fafmtmd_data = 0x00210000; break;
	  default:		break;
	}
	evWrite(RespReg, PinDef, fapfm_data);
	ev_PT_PinModeMask_add (RespReg, PinDef, fapfm_data, disable_mask);
	evWrite(FAFMTMD, PinDef, fafmtmd_data);
	ev_PT_PinModeMask_add (FAFMTMD, PinDef, fafmtmd_data);
    }

    if (DriverMode != EV_DRIVER_NC) {

	if ((DisableFixes & EV_DISABLE_PIN_MODE_FIXES) || (DisableFixes & EV_DISABLE_SET_PIN_FIXES)) {
	    evWrite(FAFMTMD, PinDef, 0x20);
	    // Do not add drive pin mode exception to cache when under PatSetup context
	    if (pat_setup_context == false) {
		ev_PT_PinModeMask_add (FAFMTMD, PinDef, 0x20);
	    } // if (pat_setup_context == false)
	}

	int32 fafmtmd_data = 0xC00; // Changed from non-initialzed to intialized, using 0xC00 for the R15.4.1 release. The value
                                    // of 0xC00 was the orginal default value (R15.0.X days) before any pin-mode fixes were 
                                    // introduced - which broke the default value. 
	switch (DriverMode) {
	    case EV_DRIVER_DROFF      : fafmtmd_data = (DisableFixes & EV_DISABLE_PIN_MODE_FIXES) ? 0x800 : 0x022; break;
	    case EV_DRIVER_DRON       : if (!(DisableFixes & EV_DISABLE_PIN_MODE_FIXES)) fafmtmd_data = 0x023; break;
            case EV_DRIVER_ANRZ       :
            case EV_DRIVER_ARZ        :
	    case EV_DRIVER_FRZ        : if (!(DisableFixes & EV_DISABLE_PIN_MODE_FIXES)) fafmtmd_data = 0x020; break;
	    case EV_DRIVER_PRESET_LOW : fafmtmd_data = 0xE00; break;
	    case EV_DRIVER_PRESET_HI  : fafmtmd_data = 0xF00; break;
	    case EV_DRIVER_PRESET_HIZ : fafmtmd_data = 0x800; break;
	    case EV_DRIVER_STATIC_LOW : fafmtmd_data = 0x02B; break;
	    case EV_DRIVER_STATIC_HI  : fafmtmd_data = 0x02F; break;
	    case EV_DRIVER_STATIC_HIZ : fafmtmd_data = 0x022; break;
	    default                   : if (!(DisableFixes & EV_DISABLE_PIN_MODE_FIXES)) fafmtmd_data = 0xC00; break;
	}

	evWrite(FAFMTMD, PinDef, fafmtmd_data);
	// Do not add drive pin mode exception to cache when under PatSetup context
	if (pat_setup_context == false) {
	    ev_PT_PinModeMask_add (FAFMTMD, PinDef, fafmtmd_data);
	} // if (pat_setup_context == false)
	
    }
            
    if (LoadMode != PM_NC) { /* program pin electronics board */
	perel_data = 0;
	switch(LoadMode) {
	  case PULL_UP_PIN:         pemode_data = EVr_PE2_PULL_UP; break;
	  case PULL_DOWN_PIN:       pemode_data = EVr_PE2_PULL_DOWN; break;
	  case NO_TERMINATION:      pemode_data = EVr_PE2_NORMAL; break;
	  case LOAD_ON_PIN:         pemode_data = (DisableFixes & EV_DISABLE_PIN_MODE_FIXES) ? EVr_PE2_LOAD_ON : EVr_PM_LOAD_ON;  break;
	  case LOAD_OFF_PIN:        pemode_data = (DisableFixes & EV_DISABLE_PIN_MODE_FIXES) ? EVr_PE2_LOAD_OFF : EVr_PM_LOAD_OFF;  break;
	  case DRIVE_LOW_PIN:       pemode_data = (DisableFixes & EV_DISABLE_PIN_MODE_FIXES) ? EVr_PE2_DRIVE_LO : EVr_PM_DRIVE_LO; break;
	  case DRIVE_HIGH_PIN:      pemode_data = (DisableFixes & EV_DISABLE_PIN_MODE_FIXES) ? EVr_PE2_DRIVE_HI : EVr_PM_DRIVE_HI; break;
	  case PULL_UP_NO_LOAD:     pemode_data = EVr_PE2_PULL_UP_NL;  break;
	  case PULL_DOWN_NO_LOAD:   pemode_data = EVr_PE2_PULL_DOWN_NL;  break;
	  case DRIVE_LOW_NO_LOAD:   pemode_data = EVr_PE2_DRIVE_LO_NL;  break;
	  case DRIVE_HIGH_NO_LOAD:  pemode_data = EVr_PE2_DRIVE_HI_NL;  break;
	  case DRIVE_ON_NO_LOAD:    pemode_data = EVr_PE2_DRIVE_ON_NL;  break;		/* No change */
	  case VTERM_PIN:
	  case LOAD_VTT: 	    pemode_data = EVr_LOAD_VTT_ENABLE; break;
	  case LOAD_HVTT:           pemode_data = EVr_LOAD_HVTT_ENABLE; break;
	  default:                  break;
	}

	if (perel_data != 0) {
	    evWrite (PEPINFUN, PinDef, perel_data);
	    // Do not add drive pin mode exception to cache when under PatSetup context
	    if (pat_setup_context == false) {
		ev_PT_PinModeMask_add (PEPINFUN, PinDef, perel_data);
	    } // if (pat_setup_context == false)
	}
	if ((pemode_data != 0) && (ev_conf.GetConfigFlags () & EVc_HIPER2_FLAG)) {
	    evWrite (PEMODE, PinDef, pemode_data);
	    // Do not add drive pin mode exception to cache when under PatSetup context
	    if (pat_setup_context == false) {
		ev_PT_PinModeMask_add (PEMODE, PinDef, pemode_data);
	    } // if (pat_setup_context == false)
	}
    }
    RTTS_TRACE0(EV_PIN_MODE,"EVe_PinMode::SetPinMode complete");
} // end of SetPinMode

void EVe_PinMode::
GetPinMode()
{
   Region_Timer rt( "EVe_PinMode::GetPinMode", __FILE__, __LINE__, this );

    RTTS_TRACE8(EV_GET_PIN_MODE,"EVe_PinMode::GetPinMode(%d, 0x%08x, 0x%08x, 0x%08x, 0x%08x,0x%08x, 0x%08x, 0x%08x)", 
		(int)PinDef, &DriveFormat, &DriverMode, &StrobeMode, &LoadMode, &DriverStateHL, &DriverStateIO, &LoadState);

    Error = EVe_NO_ERROR;
    int pemode_data =0;
    reg_names RespReg = FAPFMSK;
    reg_names PecReg  = PEPINFUN;

    if (&StrobeMode != NULL) {
	StrobeMode = EV_STROBE_NC;				/* set default value */
	
	int fapfm_data = evRead(RespReg, PinDef, fapfm_data);
	int fafmtmd_data = evRead(FAFMTMD, PinDef, fafmtmd_data);
	
        fapfm_data = fapfm_data & 0x1;
        fafmtmd_data = (fafmtmd_data & 0x00030000) >> 16;
	
	if (fapfm_data == 1) StrobeMode = EV_STROBE_MASK;
	else {
	    switch (fafmtmd_data) {
	    case 0x0: StrobeMode = EV_STROBE_NORM; break;
	    case 0x1: StrobeMode = EV_STROBE_FLOAT; break;
	    case 0x2: StrobeMode = EV_STROBE_STATE; break;
	    case 0x3: StrobeMode = EV_STROBE_MASK; break;
	    case 0x4: StrobeMode = EV_STROBE_LEVEL; break;
	    }
	}
    }

    if (&DriverMode != NULL) {
	int fafmtmd_data = evRead(FAFMTMD, PinDef, fafmtmd_data) & 0x3;
	switch (fafmtmd_data) {
	  case 0x0: DriverMode = EV_DRIVER_ANRZ; break;
	  case 0x2: DriverMode = EV_DRIVER_DROFF; break;
	  case 0x3: DriverMode = EV_DRIVER_DRON; break;
	  default: DriverMode = EV_DRIVER_NC; break;
	}
    }

    int32 error	= 0;
    if (&LoadMode != NULL) {
	LoadMode = PM_NC;				/* set default value */
	if (ev_conf.GetConfigFlags () & EVc_HIPER2_FLAG) {
	    pemode_data = evRead(PEMODE, PinDef,pemode_data );

	    if (pemode_data == TR_MULTI_INT) {
	    	Error = EVe_MULTI_VALUES;
	    	return;
	    }
	    else {
	    	switch(pemode_data & EVr_FX1_LMODE_MASK) {
	          case EVr_PE2_PULL_UP & EVr_FX1_LMODE_MASK:   		LoadMode = PULL_UP_PIN;    break;
	          case EVr_PE2_PULL_DOWN & EVr_FX1_LMODE_MASK: 		LoadMode = PULL_DOWN_PIN;  break;
	          case EVr_PE2_NORMAL & EVr_FX1_LMODE_MASK:    		LoadMode = NO_TERMINATION; break;
	          case EVr_PE2_LOAD_ON & EVr_FX1_LMODE_MASK:   		LoadMode = LOAD_ON_PIN;    break;
	          case EVr_PE2_LOAD_OFF & EVr_FX1_LMODE_MASK:  		LoadMode = LOAD_OFF_PIN;   break;
	          case EVr_PE2_DRIVE_LO & EVr_FX1_LMODE_MASK:  		LoadMode = DRIVE_LOW_PIN;  break;
	          case EVr_PE2_DRIVE_HI & EVr_FX1_LMODE_MASK:  		LoadMode = DRIVE_HIGH_PIN; break;
	          case EVr_PE2_PULL_UP_NL & EVr_FX1_LMODE_MASK:   	LoadMode = PULL_UP_NO_LOAD;    break;
	          case EVr_PE2_PULL_DOWN_NL & EVr_FX1_LMODE_MASK: 	LoadMode = PULL_DOWN_NO_LOAD;  break;
	          case EVr_PE2_DRIVE_LO_NL & EVr_FX1_LMODE_MASK:  	LoadMode = DRIVE_LOW_NO_LOAD;  break;
	          case EVr_PE2_DRIVE_HI_NL & EVr_FX1_LMODE_MASK:  	LoadMode = DRIVE_HIGH_NO_LOAD; break;
	          case EVr_PE2_DRIVE_ON_NL & EVr_FX1_LMODE_MASK:  	LoadMode = DRIVE_ON_NO_LOAD; break;
		  case EVr_LOAD_VTT_ENABLE & EVr_FX1_LMODE_MASK:     	LoadMode = LOAD_VTT; break;
		  case EVr_LOAD_HVTT_ENABLE & EVr_FX1_LMODE_MASK:     	LoadMode = LOAD_HVTT; break;
		  default: 						LoadMode = PM_NC; break;
		}
	    }
	}
	else {
	    int32 perel_data = evRead(PecReg, PinDef,perel_data );

	    if (perel_data == TR_MULTI_INT) {
	    	Error = EVe_MULTI_VALUES;
	    	return;
	    }
	    else {
	    	perel_data &= EVr_PE_LOAD_MODE_MASK;
	    	switch(perel_data | EVr_PE_LOAD_MODE_WP) {
	          case EVr_PE_PULL_UP:   LoadMode = PULL_UP_PIN;    break;
	          case EVr_PE_PULL_DOWN: LoadMode = PULL_DOWN_PIN;  break;
	          case EVr_PE_NORMAL:    LoadMode = NO_TERMINATION; break;
	          case EVr_PE_LOAD_ON:   LoadMode = LOAD_ON_PIN;    break;
	          case EVr_PE_LOAD_OFF:  LoadMode = LOAD_OFF_PIN;   break;
	          case EVr_PE_DRIVE_LO:  LoadMode = DRIVE_LOW_PIN;  break;
	          case EVr_PE_DRIVE_HI:  LoadMode = DRIVE_HIGH_PIN; break;
		}
	    }
	}
          
    }// if (&LoadMode != NULL)

    if(&LoadState != NULL) {
	LoadState = EV_LOAD_NC;
	pemode_data = evRead(PEMODE, PinDef,pemode_data );
	int pemode_data1 = 0;

	if((pemode_data & 0x7) == 0x1) pemode_data1 = 0x1;
	pemode_data = (pemode_data >> 8) & 0x3;

	if((pemode_data == 0x3) && (pemode_data1 == 0x1)) LoadState = EV_LOAD_XOR;
	else {
	    switch(pemode_data){
	    case 0x0:	LoadState = EV_LOAD_NORM;	break;
	    case 0x1:	LoadState = EV_LOAD_ON;		break;
	    case 0x2:	LoadState = EV_LOAD_OFF;	break;
	    case 0x3:	LoadState = EV_LOAD_DATA;	break;
	    }
	}
    }//if(&LoadState != NULL)
    
     if(&DriverStateHL != NULL) {
	DriverStateHL = EV_DRIVE_NC;
	pemode_data = evRead(PEMODE, PinDef,pemode_data );
	pemode_data = (pemode_data & 0x7);
	switch(pemode_data)
	{
	case 0x0:  DriverStateHL = EV_DRIVE_NORM;	       	break;
	case 0x1:  DriverStateHL = EV_DRIVE_XOR;	       	break;
	case 0x2:  DriverStateHL = EV_DRIVE_LOW;		break;		
	case 0x3:  DriverStateHL = EV_DRIVE_HIGH;		break;
	case 0x4:  DriverStateHL = EV_DRIVE_HIGH;		break;
	case 0x5:  DriverStateHL = EV_DRIVE_LOW;		break;
	case 0x6:  DriverStateHL = EV_DRIVE_PULL_DOWN;		break;
	case 0x7:  DriverStateHL = EV_DRIVE_PULL_UP;		break;
	}
     }//if(&DriverStateHL != NULL)

     if(&DriverStateIO != NULL) {
	DriverStateIO = EV_DRIVE_NC;
	int pemode_data1 = 0 ;
	pemode_data = evRead(PEMODE, PinDef,pemode_data );
	if((pemode_data & 0x7) == 0x1) pemode_data1 = 0x1;
	pemode_data = (pemode_data >> 4) & 0x3;
	if((pemode_data == 0x3) && (pemode_data1 == 0x1))  DriverStateIO = EV_DRIVE_XOR;
	else {
	    switch(pemode_data) {
	    case 0x0:  DriverStateIO = EV_DRIVE_NORM;	break;
	    case 0x1:  DriverStateIO = EV_DRIVE_ON;   	break;
	    case 0x2:  DriverStateIO = EV_DRIVE_OFF;	break;
	    case 0x3:  DriverStateIO = EV_DRIVE_DATA;	break;
	    }
	}
     }//if(&DriverStateIO != NULL)

     RTTS_TRACE7(EV_GET_PIN_MODE,"EVe_PinMode::GetPinMode complete, ( DriveFormat = %d,DriverMode =  %d, StrobeMode = %d, LoadMode = %d,DriverStateHL = %d,DriverStateIO = %d,LoadState = %d)", 
		 DriveFormat, DriverMode, StrobeMode, LoadMode, DriverStateHL, DriverStateIO, LoadState);
} // end of GetPinmode

void EVe_PinMode::
Execute()
{
    if (Action == SET)
	SetPinMode();
    else
	GetPinMode();
}

#endif // TPA
#if !TPA


#endif//!TPA

