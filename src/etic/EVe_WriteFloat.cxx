// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:  Vincent A. Schommer
// Module:  EVe_WriteFloat.cxx
// Created: December 6, 1994
// Description: RTTS routine for write_float RTLS (Multi-Site Version)
//
// History:
//    12-30-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     3-06-95  vas  Revised to do proper calibration
//     6- 2-95  JFA  Added support for Callbacks, and fixed trace problems.
//     6-12-95  JFA  Fixed problem with value callback.
//     6-12-95  vas  Added check for second TPAT on D50
//     7-02-95  JWY  Added ParamCheck()
//     7-27-95  JWY  fix ParamCheck()
//    10-05-95  vas  Revised for D100 multiple TPAs
//    11-25-96  vas  Added call of TC special function
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//    04-07-97  vas  Revised for Delta NT - retrofit two TPATs (SPR LTXtr08407).
//    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
//    11-05-97  vas  Revised to handle single float value and pgid (SPR LTXtrxxxxx)
//     9-20-04  glm  Add validate functions
//    02-22-05  glm  Update validate to use reg_limits format field

#include <etic/EVe_WriteFloat.hxx>


#ifdef TPA
#include <stdio.h>
#endif

#if !TPA
#endif

ETIC_DEFINITIONS(EVe_WriteFloat);

#if !TPA
EVe_WriteFloat::
EVe_WriteFloat(Action_E action,
	       tr_tpa_number tpa,
	       reg_names reg_name,
	       const EV_Pgid& pin_def,
	       const ev_multi_float& multi_value,
	       float value,
	       const ev_multi_int32& multi_range,
	       int32 range,
	       int32 security_code,
	       const ev_MinorId& minor_id,
	       const char *file,
	       unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    Tpa(tpa),
    RegName(reg_name),
    PinDef(pin_def),
    MultiValue(multi_value),
    Value(value),
    MultiRange(multi_range),
    Range(range),
    SecurityCode(security_code)
{
    COPY_ETIC_DATA(EVe_WriteFloat);
}
#endif


#if !TPA
#include <rtus_stubs.h>
void EVe_WriteFloat::
FormatBreakBefore(char* buf, int buflen) const
{

char line[1024];
char substring[1024];
char lbuf[1024];
ev_SiteNumber site;

    sprintf(buf,"\n");
    sprintf(line,"\twrite_float(");
    /**********/
    if (Tpa != NO_TPA) {
		sprintf(substring,"Tpa = %d, ",Tpa);
		PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    sprintf(substring,"Reg = %s, ",EV_NS(ev_reg_name_to_name(RegName)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Action != WRITEFMT0) {
		const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
		sprintf(substring,"Pins = %s, ", EV_NS(pin_names));
		PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (Action == WRITEFMT0) {
		if (Value == TR_NO_FLOAT)
		    sprintf(substring,"Value = , ");
	else
	    sprintf(substring,"Value = %g, ", Value);
	PackTraceBuffer(buf,line,substring,buflen);
    }
    else {
		sprintf(substring,"Value = [");
ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
boolean FirstValue = TRUE;
		for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		    if (!FirstValue) strcat(substring,",");
		    if (MultiValue.GetValue(site) != TR_NO_FLOAT)
				sprintf(lbuf,"%g", MultiValue.GetValue(site));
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


boolean EVe_WriteFloat::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
        if(Action == WRITE || Action == WRITEFMT0){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef) ||
               BadParameter((reg_names)RegName,Value,PinDef))
               return(FALSE);
        }
    }
    return(TRUE);
}

void EVe_WriteFloat::
CallBackFunc() const
{
   ev_param_union_t f_value;
   ev_SiteNumber site;

   if (reg_limits[RegName].sp_func != NULL) {  // invoke any special function
      if (Action == WRITEFMT0) {
         f_value.fv = Value;
         reg_limits[RegName].sp_func(RegName, (int32)PinDef, f_value);
      } else {
         ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
         for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            f_value.fv = MultiValue.GetValue(site);
            reg_limits[RegName].sp_func(RegName, (int32)PinDef, f_value);
         }
      }
   }
   if (reg_limits[RegName].sp_func_1 != NULL) {  // invoke any special function
      if (Action == WRITEFMT0) {
         f_value.fv = Value;
         reg_limits[RegName].sp_func_1(RegName, (int32)PinDef, f_value.fv, EV_SP_FLOAT);
      } else {
         ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
         for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            f_value.fv = MultiValue.GetValue(site);
            reg_limits[RegName].sp_func_1(RegName, (int32)PinDef, f_value.fv, EV_SP_FLOAT);
         }
      }
   }
}

#endif

#if TPA

void EVe_WriteFloat::
Execute()

    // Micromaster RTTS - Delta Series RTTS
{
    if (CHECK_SECURITY(RegName, SecurityCode)) {         /* if OK to use this register */

	if (Action == WRITE)
	{
	    ev_multi_int32 dummy = 0; 
	    TPAChannelIterator Loop(PinDef, reg_info[RegName].mapped);
	    int32 channel = 0;
	    int32 bvalue = 0; 

	    while ((channel = Loop.Next()) != TR_NULL_PIN) {
		if (second_tpat) {
			if (MultiRange.GetState()!=_NV_)
				bvalue = reg_info[RegName].write_cal(RegName, channel, MultiValue[Loop.Site()], MultiRange[Loop.Site()]);
			else
				bvalue = reg_info[RegName].write_cal(RegName, channel, MultiValue[Loop.Site()], 0);
		    evReg.Write(RegName, channel, bvalue);
		}
		else   /* second TPAT is not present, check for valid 1st TPAT channel */
		    if (!second_tpat && EVr_TPAT_CHAN_CHECK(channel)) {
			if (MultiRange.GetState()!=_NV_)
				bvalue = reg_info[RegName].write_cal(RegName, channel, MultiValue[Loop.Site()], MultiRange[Loop.Site()]);
			else
				bvalue = reg_info[RegName].write_cal(RegName, channel, MultiValue[Loop.Site()], 0);
			evReg.Write(RegName, channel, bvalue);
		    }
	    }
	}
	else if (Action == WRITEFMT0)
	{
	    evWrite(RegName, (evTestCh)0, Value, 0);
	}
	else if (Action == WRITESINGLE)
	{

	    TPAChannelIterator Loop(PinDef, reg_info[RegName].mapped);
	    int32 channel = 0;
	    int32 bvalue = 0; 

	    while ((channel = Loop.Next()) != TR_NULL_PIN) {
		if (second_tpat) {
		    bvalue = reg_info[RegName].write_cal(RegName, channel, Value, Range);
		    evReg.Write(RegName, channel, bvalue);
		}
		else   /* second TPAT is not present, check for valid 1st TPAT channel */
		    if (!second_tpat && EVr_TPAT_CHAN_CHECK(channel)) {
			bvalue = reg_info[RegName].write_cal(RegName, channel, Value, Range);
			evReg.Write(RegName, channel, bvalue);
		    }
	    }
	}
    }
}

#endif  // ifdef TPA

#if !TPA
void
write_float(reg_names reg_name,
	    float value,
	    const ev_MinorId& minor_id,
	    const char *source_file,
	    unsigned32 line_num)
{
    minor_id.Set();

    EVe_WriteFloat* write_float = 
	new EVe_WriteFloat(EVe_WriteFloat::WRITEFMT0,
			   NO_TPA,
			   reg_name,
			   EV_Pgid::NIL,
			   _NV_,
			   value,
			   _NV_I_,
			   0,
			   TR_SECURITY_CODE,
			   minor_id,
			   source_file,
			   line_num);

    if(write_float->ParamCheck()==FALSE){
        write_float->SetStatusBits(EVe_BaseEtic::ParamError);
        write_float->SetParamCheckFail(TRUE);
        return;
    }

    write_float->CallBackFunc();  // invoke any special function
    write_float->DoRPC(FALSE);
}

void
write_float(reg_names reg_name,
            const EV_Pgid& pin_def,
            float value,
            const ev_MinorId& minor_id ,
            const char *source_file ,
            unsigned32 line_num )
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_WriteFloat* write_float =
        new EVe_WriteFloat(EVe_WriteFloat::WRITESINGLE,
                           NO_TPA,
                           reg_name,
                           pin_def,
                           _NV_,
                           value,
						   _NV_I_,
						   0,
                           TR_SECURITY_CODE,
                           minor_id,
                           source_file,
                           line_num);

    if(write_float->ParamCheck()==FALSE){
        write_float->SetStatusBits(EVe_BaseEtic::ParamError);
        write_float->SetParamCheckFail(TRUE);
        return;
    }

    write_float->CallBackFunc();  // invoke any special function
    write_float->DoRPC(FALSE);
}



void
write_float(reg_names reg_name,
            const EV_Pgid& pin_def,
            float value,
			int32 range,
            const ev_MinorId& minor_id ,
            const char *source_file ,
            unsigned32 line_num )
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_WriteFloat* write_float =
        new EVe_WriteFloat(EVe_WriteFloat::WRITESINGLE,
                           NO_TPA,
                           reg_name,
                           pin_def,
                           _NV_,
                           value,
						   _NV_I_,
						   range,
                           TR_SECURITY_CODE,
                           minor_id,
                           source_file,
                           line_num);

    if(write_float->ParamCheck()==FALSE){
        write_float->SetStatusBits(EVe_BaseEtic::ParamError);
        write_float->SetParamCheckFail(TRUE);
        return;
    }

    write_float->CallBackFunc();  // invoke any special function
    write_float->DoRPC(FALSE);
}


void
write_float(tr_tpa_number tpa,
            reg_names reg_name,
            float value,
            const ev_MinorId& minor_id ,
            const char *source_file ,
            unsigned32 line_num )
{
    minor_id.Set();

    EVe_WriteFloat* write_float =
        new EVe_WriteFloat(EVe_WriteFloat::WRITEFMT0,
                           tpa,
                           reg_name,
                           EV_Pgid::NIL,
                           _NV_,
                           value,
                           _NV_I_,
                           0,
                           TR_SECURITY_CODE,
                           minor_id,
                           source_file,
                           line_num);

    if(write_float->ParamCheck()==FALSE){
        write_float->SetStatusBits(EVe_BaseEtic::ParamError);
        write_float->SetParamCheckFail(TRUE);
        return;
    }

    write_float->CallBackFunc();  // invoke any special function
    write_float->DoRPC(FALSE);
}

void
write_float(tr_tpa_number tpa,
            reg_names reg_name,
            const EV_Pgid& pin_def,
            float value,
            const ev_MinorId& minor_id ,
            const char *source_file          ,
            unsigned32 line_num        )
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_WriteFloat* write_float =
        new EVe_WriteFloat(EVe_WriteFloat::WRITESINGLE,
                           tpa,
                           reg_name,
                           pin_def,
                           _NV_,
                           value,
                           _NV_I_,
                           0,
						   TR_SECURITY_CODE,
                           minor_id,
                           source_file,
                           line_num);

    if(write_float->ParamCheck()==FALSE){
        write_float->SetStatusBits(EVe_BaseEtic::ParamError);
        write_float->SetParamCheckFail(TRUE);
        return;
    }

    write_float->CallBackFunc();  // invoke any special function
    write_float->DoRPC(FALSE);
}

#endif //endif !TPA

