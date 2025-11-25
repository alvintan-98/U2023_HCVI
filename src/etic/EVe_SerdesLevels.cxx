//
// Copyright (C) LTX-Credence 2009
//               ALL RIGHTS R ESERVED
//
// Author: Charkes Ko
// Module: EVe_SerdesLevels.cxx
// Created: Nov 30, 2009
// Description:
// History:
//    11-30-2009  cko nitial version

#include <etic/EVe_SerdesLevels.hxx>

#include <math.h>

// includes for UTL mapping
//#include "enVisionToUnisonDictionary.h"

//using namespace enVisionToUnison;

ETIC_DEFINITIONS(EVe_SerdesLevels);


EVe_SerdesLevels::
EVe_SerdesLevels(Action_E action,
		 const EV_Pgid& pin_grp,
		 tr_float_t &vil,
		 tr_float_t &vih,
		 tr_float_t &vob,
		 tr_float_t &vcom,
		 tr_float_t &emphasis,
		 tr_float_t &vod,
		 tr_float_t &vref,
		 tr_float_t &equalization,		     
		 const ev_MinorId& minor_id,
		 const char *file, unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    Vil(vil),
    Vih(vih),
    Vob(vob),
    Vcom(vcom),
    Emphasis(emphasis),
    Vod(vod),
    Vref(vref),
    Equalization(equalization),
    PinDef(pin_grp),
    return_val(EVe_NO_ERROR)
{    
    SET_TPA_IDS(pin_grp);      
    COPY_ETIC_DATA(EVe_SerdesLevels);
}


#if !TPA
inline void EVe_SerdesLevels::
GetLevels(  const EV_Pgid & /* pin_def */,
	    tr_float_t &vil,
	    tr_float_t &vih,
	    tr_float_t &vob,
	    tr_float_t &vcom,
	    tr_float_t &emphasis,
	    tr_float_t &vod,
	    tr_float_t &vref,
	    tr_float_t &equalization) const
{
   Region_Timer rt( "GetLevels", __FILE__, __LINE__, 0 );
    boolean first_tpa = TRUE; 

    int tpa_bit	= 1;
    int tpa_index = 0;

    
    if (tpa_bit & TpaIds) {
	if (first_tpa) {
	    first_tpa    = FALSE;
	    vil          = EticPtr[tpa_index]->Vil;
	    vih          = EticPtr[tpa_index]->Vih;
	    vob          = EticPtr[tpa_index]->Vob;
	    vcom         = EticPtr[tpa_index]->Vcom;
	    emphasis     = EticPtr[tpa_index]->Emphasis;
	    vod          = EticPtr[tpa_index]->Vod;
	    vref         = EticPtr[tpa_index]->Vref;
	    equalization = EticPtr[tpa_index]->Equalization;
	    
	}
	else {
	    vil          = TR_MULTI_FLOAT;
	    vih          = TR_MULTI_FLOAT;
	    vob          = TR_MULTI_FLOAT;
	    vcom         = TR_MULTI_FLOAT;
	    emphasis     = TR_MULTI_FLOAT;
	    vod          = TR_MULTI_FLOAT;
	    vref         = TR_MULTI_FLOAT;
	    equalization = TR_MULTI_FLOAT;
	}
    }    
}

boolean EVe_SerdesLevels::
GetReturnVal() const
{
    tr_error_codes_t result = EVe_NO_ERROR;
    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
    if ((tpa_bit & TpaIds) && (EticPtr[tpa_index]->return_val != EVe_NO_ERROR))
        result = EticPtr[tpa_index]->return_val;
    return (result ? FALSE : TRUE);
}

/*
void serdes_levels(  const EV_Pgid &pin_def,
		     tr_float_t vil,
		     tr_float_t vih,
		     tr_float_t vob	,
		     tr_float_t vcom,
		     tr_float_t emphasis,
		     tr_float_t vod,
		     tr_float_t vref,
		     tr_float_t equalization,
		     const ev_MinorId& minor_id,
		     const char *source_file,
		     unsigned32 line_num)
{
    boolean status = TRUE;
    ProfilerTimer pt("serdes_levels driver", __FILE__, __LINE__, 0);
	*/
	//const PinML pins = envToUni(pin_def);
	
	//SERDES.SetVihVil(pins, envToUni(vil), envToUni(vih));
	//SERDES.SetVob(pins, envToUni(vob));
	//SERDES.SetVcom(pins, envToUni(vcom));
	//SERDES.SetEmphasis(pins, envToUni(emphasis));
	//SERDES.SetVod(pins, envToUni(vod));
	//SERDES.SetVref(pins, envToUni(vref));
	//SERDES.SetEqualization(pins, envToUni(equalization));

/*	
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesLevels *levels =
	new EVe_SerdesLevels ( EVe_SerdesLevels::SET,pin_def,
			       vil, vih, vob, vcom, emphasis, vod,
			       vref, equalization, 
			       minor_id, source_file, line_num );
*/
//The below code is commented out to prevent calling IsHSIOPinType function, that
//throws an execption in UNISON
/*
    if( levels->ParamCheck() == FALSE ) {
	levels->SetStatusBits( EVe_BaseEtic::ParamError);
	levels->SetParamCheckFail(TRUE);
	status = FALSE;
	return;
    }*/

//    if( status == TRUE ) {
//	levels->DoRPC (TRUE);
//    }
	
//}

boolean get_serdes_levels(	const EV_Pgid &pin_def,
				tr_float_t &vil,
				tr_float_t &vih,
				tr_float_t &vob	,
				tr_float_t &vcom,
				tr_float_t &emphasis,
				tr_float_t &vod,
				tr_float_t &vref,
				tr_float_t &equalization,
				const ev_MinorId& minor_id,
				const char *source_file,
				unsigned32 line_num )
{

    ProfilerTimer pt( "levels driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesLevels *levels =
	new EVe_SerdesLevels ( EVe_SerdesLevels::GET,pin_def,
			       vil, vih, vob, vcom, emphasis, 
			       vod, vref, equalization, 
			       minor_id, source_file, line_num );
    
    if(levels->ParamCheck()==FALSE){
	levels->SetStatusBits(EVe_BaseEtic::ParamError);
	levels->SetParamCheckFail(TRUE);
	return(FALSE);
    }
    levels->DoRPC(TRUE); 
    levels->GetLevels(pin_def, vil,vih, vob, vcom,
		      emphasis, vod, vref, equalization);
    return levels->GetReturnVal();
}
#endif
