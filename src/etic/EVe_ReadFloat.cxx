// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:  Vincent A. Schommer
// Module:  EVe_ReadFloat.cxx
// Created: December 6, 1994
// Description: ETIC for read_float RTLS (Multi-Site Version)
//
// History:
//    12-27-94  vas  Initial version
//     1-08-95  vas  RTLS parameter revisions
//     3-06-95  vas  Revised to do proper calibration
//     5-25-95  JFA  Added support for Callbacks, and fixed trace problems.
//     6-07-95  vas  Added check for second TPAT on D50
//     7-02-95  JWY  Added ParamCheck()
//    10-23-95  vas  Revised for D100 multiple TPAs
//    11-30-95  vas  Revised initialization of ETIC variables
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//    04-07-97  vas  Revised for Delta NT - retrofit two TPATs (SPR LTXtr08407).
//    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
//    09-20-04  glm  Add validate functions
//    02-22-05  glm  Update validate to use reg_limits format field

#include <etic/EVe_ReadFloat.hxx>
#include "include/etic/EVe_Utilities.hxx"


#ifdef TPA
#include <stdio.h>
#endif

#if !TPA
#endif


ETIC_DEFINITIONS(EVe_ReadFloat);

#if !TPA
EVe_ReadFloat::
EVe_ReadFloat(Action_E action,
	      reg_names reg_name,
	      const EV_Pgid& pin_def,
		  const ev_multi_int32& range,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    RegName(reg_name),
    PinDef(pin_def),
    Result(0.0),
	Range(range),
    Format0Result(TR_NO_FLOAT)
{
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_ReadFloat);
}
#endif


#if !TPA
#include <rtus_stubs.h>
void EVe_ReadFloat::
FormatBreakBefore(char* buf, int buflen) const
{

char line[1024];
char substring[1024];
char lbuf[1024];
ev_SiteNumber site;
boolean NoPin = (boolean)(Action == READFMT0);

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\tread_floatt(Register = %s, ",EV_NS(ev_reg_name_to_name(RegName)));
    /**********/
    if (!NoPin) {
		const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
		sprintf(substring,"Pins = %s, ",EV_NS(pin_names));
		PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (NoPin) {
	    if (Format0Result != TR_NO_FLOAT)
		    sprintf(substring,"Result = %g, ", Format0Result);
		else
		    sprintf(substring,"Result = , ");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    else {
	    sprintf(substring,"Result = [");
ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
boolean FirstValue = TRUE;
		for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		    if (!FirstValue) strcat(substring,",");
		    if (Result.GetValue(site) != TR_NO_FLOAT)
			    sprintf(lbuf,"%g",Result.GetValue(site));
			else
			    sprintf(lbuf,"%s", "\0");
			strcat(substring,lbuf);
			FirstValue = FALSE;
		}
		strcat(substring,"], ");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}


boolean EVe_ReadFloat::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
        if(Action == READ){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef)){
                                              //hack
                EVe_ReadFloat *tmp = (EVe_ReadFloat *)this;
                tmp->Result        = TR_NO_FLOAT;
                return(FALSE);
            }
        }
        if(Action == READFMT0){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef)){
                                              //hack
                EVe_ReadFloat *tmp = (EVe_ReadFloat *)this;
                tmp->Format0Result        = TR_NO_FLOAT;
                return(FALSE);
            }
        }
    }
    return(TRUE);
}

float EVe_ReadFloat::
GetFmt0ReturnVal() 
{ 
    return Format0Result; 
}

const ev_multi_float& EVe_ReadFloat::
GetReturnVal() const
{
    static ev_multi_float result = 0.0;
    boolean first_tpa = TRUE;

    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
	if (tpa_bit & TpaIds) {
	    if (first_tpa) {
		first_tpa = FALSE;
		result = EticPtr[tpa_index]->Result;
	    }
	    else
	    {
		ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
		for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
		    if (result[site] != EticPtr[tpa_index]->Result[site]) result[site] = TR_MULTI_FLOAT;
	    }
	}

    return result;
}

#endif

#if TPA

void EVe_ReadFloat::
Execute()

    // Micromaster RTTS - Delta Series RTTS
{
    if (Action == READ)
    {
	// read pin/pins in Pindef across all sites:
	// no pins read: returns TR_NO_FLOAT (per site)
	// if all pins in PinDef do not have same Result: returns TR_MULTI_FLOAT (per site)
	ev_multi_float FirstVal	= TR_NO_FLOAT;
	Result = TR_NO_FLOAT;
	int32 channel = 0;
	int32 binary_value = 0;
	boolean valid_result = TRUE;

	TPAChannelIterator Loop(PinDef, reg_info[RegName].mapped);

	while((channel = Loop.Next()) != TR_NULL_PIN) {
	    valid_result = TRUE;
	    ev_SiteNumber site = Loop.Site();
	    if (site == ev_NoSite) site = 1;
	    if (second_tpat)
		binary_value = evReg.Read(RegName, channel) & ~reg_info[RegName].extend_bits;
	    else   /* second TPAT is not present, check for valid 1st TPAT channel */
		if (!second_tpat && EVr_TPAT_CHAN_CHECK(channel))
		    binary_value = evReg.Read(RegName, channel) & ~reg_info[RegName].extend_bits;
		else
		    valid_result = FALSE;

	    if (valid_result == TRUE) {
		if (binary_value & reg_info[RegName].sign_bit)
		    binary_value |= reg_info[RegName].extend_bits;
		Result[site] = reg_info[RegName].read_cal(RegName, channel, binary_value, Range[site]);
	    }

	    if (FirstVal[site] != TR_NO_FLOAT) {
		if (FirstVal[site] != Result[site]) {
		    Result[site] = TR_MULTI_FLOAT;
		}
	    } else FirstVal[site] = Result[site];
	}
    }
    else
    {
      // read a single format 0 register
	Format0Result = evRead(RegName, (evTestCh)0, Format0Result, 0);
    }
}


#endif  // ifdef TPA

#if !TPA
float
read_float(const reg_names reg_name,
	   const ev_MinorId& minor_id,
	   const char *source_file,
	   unsigned32 line_num)
{
    minor_id.Set();

	ev_multi_int32 dummy = 0; 

    EVe_ReadFloat* etic = 
	new EVe_ReadFloat(EVe_ReadFloat::READFMT0,
			  reg_name,
			  EV_Pgid::NIL,
			  dummy,
			  minor_id,
			  source_file,
			  line_num);

    if(etic->ParamCheck()==FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetFmt0ReturnVal());
    }
    etic->DoRPC(TRUE);

    return (etic->GetFmt0ReturnVal());
}

const ev_multi_float&
read_float(const reg_names reg_name,
	   const EV_Pgid& pin_def,
	   const ev_MinorId& minor_id,
	   const char *source_file,
	   unsigned32 line_num)
{
	ev_multi_int32 dummy = 0; 

    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_ReadFloat* etic = 
	new EVe_ReadFloat(EVe_ReadFloat::READ,
			  reg_name,
			  pin_def,
			  dummy,
			  minor_id,
			  source_file,
			  line_num);

    if(etic->ParamCheck()==FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetReturnVal());
    }
    
    etic->DoRPC(TRUE);

    return (etic->GetReturnVal());
}

float
read_float_first_site(reg_names reg_name,
       const EV_Pgid& pin_def,
       const ev_MinorId& minor_id,
       const char *source_file,
       unsigned32 line_num)
{
   ev_multi_float Value = read_float(reg_name,
                                 pin_def,
                                 minor_id,
                                 source_file,
                                 line_num);
   ev_SiteNumber first_valid_site = GetActiveSites ().GetFirstValidSite ();
   return (Value.GetValue (first_valid_site));
}


#endif //if!TPA
