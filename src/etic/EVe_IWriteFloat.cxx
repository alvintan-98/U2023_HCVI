// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:    Rajshri Kumar 
// Module:    EVe_IWriteFloat.cxx
// Created:  
// Description: RTTS routine for write_float RTLS (Multi-Site Version)
//
// History:


#include <etic/EVe_IWriteFloat.hxx>

#ifdef TPA
#include <stdio.h>
#endif

#if !TPA
#endif

ETIC_DEFINITIONS(EVe_IWriteFloat);

#if !ETIC
#if !TPA
EVe_IWriteFloat::
EVe_IWriteFloat(Action_E action,
	       tr_tpa_number tpa,
	       reg_names reg_name,
	       const EV_Pgid& pin_def,
	       const ev_multi_float& multi_value,
	       float value,
	       const ev_multi_int32& multi_range,
	       int32 range,
	       int32 security_code,
	       const ev_MinorId& minor_id,
	       char *file,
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
    SetStatusBits(EVe_BaseEtic::InternalEtic);  /* Makes it work like an RTUS */  
    COPY_ETIC_DATA(EVe_IWriteFloat);
}
#endif
#endif

#if !TPA

boolean EVe_IWriteFloat::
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

void EVe_IWriteFloat::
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

void EVe_IWriteFloat::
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
iwrite_float(reg_names reg_name,
	    const EV_Pgid& pin_def,
	    const ev_multi_float& value,
	    const ev_MinorId& minor_id,
	    char *source_file,
	    unsigned32 line_num)
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_IWriteFloat* iwrite_float = 
	new EVe_IWriteFloat(EVe_IWriteFloat::WRITE,
			   NO_TPA,
			   reg_name,
			   pin_def,
			   value,
			   TR_NO_FLOAT,
			   _NV_I_,
			   TR_NO_INT,
			   TR_SECURITY_CODE,
			   minor_id,
			   source_file,
			   line_num);

    if(iwrite_float->ParamCheck()==FALSE){
        iwrite_float->SetStatusBits(EVe_BaseEtic::ParamError);
        iwrite_float->SetParamCheckFail(TRUE);
        return;
    }

    iwrite_float->CallBackFunc();  // invoke any special function
    iwrite_float->DoRPC(FALSE);
}


void
iwrite_float(reg_names reg_name,
            const EV_Pgid& pin_def,
            float value,
            const ev_MinorId& minor_id ,
            char *source_file ,
            unsigned32 line_num )
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_IWriteFloat* iwrite_float =
        new EVe_IWriteFloat(EVe_IWriteFloat::WRITESINGLE,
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

    if(iwrite_float->ParamCheck()==FALSE){
        iwrite_float->SetStatusBits(EVe_BaseEtic::ParamError);
        iwrite_float->SetParamCheckFail(TRUE);
        return;
    }

    iwrite_float->CallBackFunc();  // invoke any special function
    iwrite_float->DoRPC(FALSE);
}




#endif //endif !TPA

