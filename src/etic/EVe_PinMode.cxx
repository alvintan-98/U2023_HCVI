//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_PinMode.cxx
// Created: Dec 01, 1994
// Description:
//
// History:
//    12-22-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     1-19-95  vas  Added EVe_PinMode::Get()
//     5-19-95  JFA  Added support for Callbacks.  Minor trace changes.
//     7-02-95  JWY  Added ParamCheck()
//     7-21-95  BS   Corrected strobe mode for D50
//    10-23-95  vas  Revised for D100 multiple TPAs
//    04-08-97  RST  Added AutoProfiler.
//    07-22-97  vas  Revised for Delta NT (SPR LTXtr12059)
//    01-09-98  vas  Compiler warnings cleanup (SPR LTXtr14591).
//    11-15-99  vas  Added driver ON/OFF support for DNT (SPR LTXun7714).
//    09-25-00  vas  Updated for VX500 (SPR LTXun13224).
//    10-07-02 din Revised for "Pin State" display.(SPR LTXun23250)
//    03-28-03  ss   Updated for Javelin and removed some unused code(LTXun26096)
//    07-30-03  ss   Updated evWrite/evRead to evWriteDigital/evReadDigital to handle SSync Clk Pins.(SRP ID# 76631)
//    03/19/04  mpb  SPR 84437 - Fix problem with spediff_data not being intialized in SetPinMode.
//    04-13-07  glm  Add ProfilerTimer calls


#include <etic/EVe_PinMode.hxx>
#include "include/etic/EVe_Utilities.hxx"

#ifdef TPA
#else
#endif

ETIC_DEFINITIONS(EVe_PinMode);

#ifndef TPA
EVe_PinMode::
EVe_PinMode(Action_E aa,
	    const EV_Pgid& pin_def,
	    ev_RTLS_drive_format_efm drive_format,
	    ev_RTLS_driver_mode driver_mode,
	    ev_RTLS_strobe_mode strobe_mode,
	    ev_RTLS_pin_mode load_mode,
	    ev_RTLS_driver_state driver_state_hl,
	    ev_RTLS_driver_state driver_state_io,
	    ev_RTLS_load_state load_state,
	    const ev_MinorId& minor_id,
	    const char *file, unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(aa),
    PinDef(pin_def),
    DriveFormat(drive_format),
    DriverMode(driver_mode),
    StrobeMode(strobe_mode),
    LoadMode(load_mode),
    DriverStateHL(driver_state_hl),
    DriverStateIO(driver_state_io),
    LoadState(load_state),
    DisableFixes(0)
{

    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_PinMode);
}
#endif


#if !TPA
#include <rtus_stubs.h>
void EVe_PinMode::
FormatBreakBefore(char* buf, int buflen) const
{
    char line[1024];
    char substring[1024];
    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if (Action == GET) strcat(line,"get_");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"pin_mode(%s, ", EV_NS(pin_names));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (DriverMode == TR_NO_INT)
		sprintf(substring,"Driver Mode = , ");
    else
		sprintf(substring,"Driver Mode = %s, ",EV_NS(evR_get_driver_mode(DriverMode)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (StrobeMode == TR_NO_INT)
		sprintf(substring,"Strobe Mode = , ");
    else
		sprintf(substring,"Strobe Mode = %s, ",EV_NS(evR_get_strobe_mode(StrobeMode)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (LoadMode == TR_NO_INT)
		sprintf(substring,"Load Mode = , ");
    else
		sprintf(substring,"Load Mode = %s, ",EV_NS(evR_get_pin_mode(LoadMode)));
    PackTraceBuffer(buf,line,substring,buflen);
    if (DriverStateHL == TR_NO_INT)
	sprintf(substring,"DriverStateHL Mode =,");
    else
	sprintf(substring,"DriverStateHL Mode = %s, ",EV_NS(evR_get_driver_state(DriverStateHL)));
    PackTraceBuffer(buf,line,substring);
    if (DriverStateIO == TR_NO_INT)
	sprintf(substring,"DriverStateIO Mode =,");
    else
	sprintf(substring,"DriverStateIO Mode = %s, ",EV_NS(evR_get_driver_state(DriverStateIO)));
    PackTraceBuffer(buf,line,substring);
    if (LoadState == TR_NO_INT)
	sprintf(substring,"LoadState Mode =,");
    else
	sprintf(substring,"LoadState Mode = %s, ",EV_NS(evR_get_load_state(LoadState)));
    PackTraceBuffer(buf,line,substring);
    
    if (Action == GET) {
		sprintf(substring,"Result = %s, ", EV_NS(Error ? "FALSE" : "TRUE"));
	    PackTraceBuffer(buf,line,substring,buflen);
    }
    
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}


boolean EVe_PinMode::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
        if(Action==GET){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) 
	       )
                return(FALSE);
        }
        if(Action==SET){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) || 
	       BadParameter((reg_names)EVp_DRIVER_MODE,(int)DriverMode,PinDef) ||
               BadParameter((reg_names)EVp_STROBE_MODE,(int)StrobeMode,PinDef) ||
               BadParameter((reg_names)EVp_PIN_MODE,(int)LoadMode,PinDef) ||
               BadParameter((reg_names)EVp_DRIVE_FORMAT_EFM,(int)DriveFormat,PinDef))
                return(FALSE);
        }
    }
    return(TRUE);
}
void EVe_PinMode::
Get(ev_RTLS_drive_format_efm& drive_format,
    ev_RTLS_strobe_mode& strobe_mode,
    ev_RTLS_driver_state& driver_state_HL,
    ev_RTLS_driver_state& driver_state_IO,
    ev_RTLS_load_state& load_state)
{

    boolean first_tpa = TRUE; 
    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
	if (tpa_bit & TpaIds) {
	    if (first_tpa) {
		first_tpa = FALSE;	
		drive_format = EticPtr[tpa_index]->DriveFormat;
		driver_state_HL = EticPtr[tpa_index]->DriverStateHL;
		driver_state_IO = EticPtr[tpa_index]->DriverStateIO;
		strobe_mode = EticPtr[tpa_index]->StrobeMode; 
		load_state = EticPtr[tpa_index]->LoadState; 
	    }
	    else
	    {
		if ((drive_format != EticPtr[tpa_index]->DriveFormat)      ||
		    (strobe_mode != EticPtr[tpa_index]->StrobeMode)        ||
		    ( driver_state_HL!= EticPtr[tpa_index]->DriverStateHL) ||
		    ( driver_state_IO!= EticPtr[tpa_index]->DriverStateIO) ||
		    (load_state != EticPtr[tpa_index]->LoadState))
		    Error = EVe_MULTI_VALUES;
	    }
	}
}

boolean EVe_PinMode::
GetRetVal()
{
    tr_error_codes_t result;

    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) 
	if ((tpa_bit & TpaIds) && (EticPtr[tpa_index]->Error != EVe_NO_ERROR))
	    result = EticPtr[tpa_index]->Error;

    return (result ? FALSE : TRUE);
}

#endif


#if !TPA

boolean
get_pin_mode(const EV_Pgid& pin_def,
	     ev_RTLS_strobe_mode& strobe_mode,
	     ev_RTLS_driver_state& driver_state_HL,
	     ev_RTLS_driver_state& driver_state_IO,
	     ev_RTLS_load_state& load_state,
	     const ev_MinorId& minor_id,
	     const char *source_file, 
	     unsigned32 line_num) 
{
    ProfilerTimer pt( "get_pin_mode driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_PinMode* mode = 
	new EVe_PinMode(EVe_PinMode::GET,
			pin_def,
			EV_DRIVE_EFM_NC,
			EV_DRIVER_NC,
			strobe_mode,
			PM_NC,
			driver_state_HL,
			driver_state_IO,
			load_state,
			minor_id,
			source_file,
			line_num);

    if(mode->ParamCheck()==FALSE){
        mode->SetStatusBits(EVe_BaseEtic::ParamError);
        mode->SetParamCheckFail(TRUE);
        return(FALSE);
    }
    mode->DoRPC(TRUE);

    ev_RTLS_drive_format_efm drive_format;

    mode->Get(drive_format, strobe_mode, driver_state_HL,driver_state_IO, load_state);

    return(mode->GetRetVal());
}
#endif

#if !TPA
void
pin_mode(const EV_Pgid& pin_def,
	 ev_RTLS_driver_mode driver_mode,
	 ev_RTLS_strobe_mode strobe_mode,
	 ev_RTLS_pin_mode load_mode,
	 const ev_MinorId& minor_id,
	 const char *source_file, 
	 unsigned32 line_num)
{
    ProfilerTimer pt( "pin_mode driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_PinMode* mode = 
	new EVe_PinMode(EVe_PinMode::SET,
			pin_def,
			EV_DRIVE_EFM_NC,
			driver_mode,
			strobe_mode,
			load_mode,
			EV_DRIVE_NC,
			EV_DRIVE_NC,
			EV_LOAD_NC,
			minor_id,
			source_file,
			line_num);
    if(mode->ParamCheck()==FALSE){
        mode->SetStatusBits(EVe_BaseEtic::ParamError);
        mode->SetParamCheckFail(TRUE);
        return;
    }
    mode->DoRPC(FALSE);
}

void 
pin_mode(int32 pin_def,
    ev_RTLS_driver_mode driver_mode, 
    ev_RTLS_strobe_mode strobe_mode,
    ev_RTLS_pin_mode load_mode,
    const char * /* source_file */,
    unsigned32 /* line_num */,
    boolean /* param_check */)
{
    pin_mode(EV_Pgid(pin_def),driver_mode,strobe_mode,load_mode);
}

#endif //!TPA    

