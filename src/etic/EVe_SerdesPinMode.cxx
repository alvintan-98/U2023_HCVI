//
// Copyright (C) LTX-Credence 1009 
//               ALL RIGHTS RESERVED
//
// Author: Charles Ko
// Module: EVe_SerdesPinMode.cxx
// Created: Nov 20, 2009 
// Description:
//
// History:


#include <etic/EVe_SerdesPinMode.hxx>

#ifdef TPA
//#include <rtts_stubs.h>
//#include <param_interchange.h>
#include <reg_exceptions.h>
#else
#endif

ETIC_DEFINITIONS(EVe_SerdesPinMode);

#ifndef TPA
EVe_SerdesPinMode::
EVe_SerdesPinMode( Action_E aa,
                   const EV_Pgid& pin_def,
		   ev_RTLS_serdes_drv_mode  driver_mode,
		   ev_RTLS_serdes_cmp_mode  compare_mode,
		   ev_RTLS_serdes_load_mode load_mode,
		   ev_RTLS_serdes_vcom_mode vcom_mode,
		   ev_RTLS_serdes_jitter_mode jitter_mode,
		   const ev_MinorId& minor_id,
		   const char *file, unsigned32 line)

  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(aa),
    PinDef(pin_def),
    DriverMode(driver_mode),
    CompareMode(compare_mode),
    LoadMode(load_mode),
    VComMode(vcom_mode),
    JitterMode(jitter_mode)
{
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_SerdesPinMode);
}
#endif

#if !TPA

extern boolean IsHSIOPinType(const EV_Pgid& pin_def, const char *funcName );

boolean EVe_SerdesPinMode::
ParamCheck() const
{
    boolean ret = TRUE;
 

    if(ETIC_NEED_PARAM_CHECK()) {
        
	if( !IsHSIOPinType(PinDef, "EVe_SerdesPinMode::ParamCheck" )) 
	    ret = FALSE;
	
	if( BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
	    ret = FALSE;
    }
    return ret;
}


void EVe_SerdesPinMode::
Get(ev_RTLS_serdes_drv_mode&  driver_mode,
    ev_RTLS_serdes_cmp_mode&  compare_mode, 
    ev_RTLS_serdes_load_mode& load_mode,
    ev_RTLS_serdes_vcom_mode& vcom_mode,
    ev_RTLS_serdes_jitter_mode& jitter_mode  )
{
        
    int tpa_bit   = 1;
    int tpa_index = 0;
    
    if (tpa_bit & TpaIds) {
	    driver_mode     = EticPtr[tpa_index]->DriverMode; 
	    compare_mode    = EticPtr[tpa_index]->CompareMode; 
	    load_mode       = EticPtr[tpa_index]->LoadMode; 
	    vcom_mode       = EticPtr[tpa_index]->VComMode;
	    jitter_mode       = EticPtr[tpa_index]->JitterMode;
    }
    
}



boolean EVe_SerdesPinMode::
GetRetVal()
{
    tr_error_codes_t result;
    
    int tpa_bit   = 1;
    int tpa_index = 0;
    
    if ((tpa_bit & TpaIds) && (EticPtr[tpa_index]->Error != EVe_NO_ERROR))
	result = EticPtr[tpa_index]->Error;
    
    return (result ? FALSE : TRUE);
}

#endif


#if !TPA
boolean
get_serdes_pin_mode(  const EV_Pgid& pin_def,
		      ev_RTLS_serdes_drv_mode  &driver_mode,
		      ev_RTLS_serdes_cmp_mode  &compare_mode,
		      ev_RTLS_serdes_load_mode &load_mode,
		      ev_RTLS_serdes_vcom_mode &vcom_mode,
		      ev_RTLS_serdes_jitter_mode &jitter_mode,
		      const ev_MinorId& minor_id,
		      const char *source_file, 
		      unsigned32 line_num) 
{
    ProfilerTimer pt( "get_serdes_pin_mode driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesPinMode* mode = 
        new EVe_SerdesPinMode( EVe_SerdesPinMode::GET,
			       pin_def,
			       driver_mode,
			       compare_mode,
			       load_mode,
			       vcom_mode,
			       jitter_mode,
			       minor_id,
			       source_file,
			       line_num );

    if(mode->ParamCheck()==FALSE ){
        mode->SetStatusBits(EVe_BaseEtic::ParamError);
        mode->SetParamCheckFail(TRUE);
        return(FALSE);
    }
    mode->DoRPC(TRUE);

    mode->Get(driver_mode, compare_mode, load_mode, vcom_mode, jitter_mode);
    return(mode->GetRetVal());
}

//void
/*serdes_pin_mode(const EV_Pgid& pin_def,
		ev_RTLS_serdes_drv_mode driver_mode,
		ev_RTLS_serdes_cmp_mode compare_mode,
		ev_RTLS_serdes_load_mode load_mode,
		ev_RTLS_serdes_vcom_mode vcom_mode,
		ev_RTLS_serdes_jitter_mode jitter_mode,
		const ev_MinorId& minor_id,
		const char *source_file, 
		unsigned32 line_num)
{
    ProfilerTimer pt( "serdes_pin_mode driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesPinMode* mode = 
        new EVe_SerdesPinMode(EVe_SerdesPinMode::SET,
                              pin_def,
                              driver_mode,
                              compare_mode,
                              load_mode,
			      vcom_mode,
			      jitter_mode,
                              minor_id,
                              source_file,
                              line_num);
							  // Throws an execption in UOPSB
							  */
/*
    if(mode->ParamCheck()==FALSE){
        mode->SetStatusBits(EVe_BaseEtic::ParamError);
        mode->SetParamCheckFail(TRUE);
        return;
		}*/
//    mode->DoRPC(TRUE);
//}


#endif //!TPA    
