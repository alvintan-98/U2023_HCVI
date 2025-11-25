// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:  Rajshri Kumar 
// Module:  EVe_IWriteInt.cxx
// Created: 
// Description: RTTS routine for iwrite_int 
//
// History:


#include <etic/EVe_IWriteInt.hxx>

#ifdef TPA
#include <stdio.h>
#endif

#if !TPA
#endif

ETIC_DEFINITIONS(EVe_IWriteInt);

#if !TPA
EVe_IWriteInt::
EVe_IWriteInt(Action_E action,
	       tr_tpa_number tpa,
	       reg_names reg_name,
	       const EV_Pgid& pin_def,
	       const ev_multi_int32& multi_value,
	       int value,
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
    SecurityCode(security_code),
    RepeatCount(0)
{
    SetStatusBits(EVe_BaseEtic::InternalEtic);  /* Makes it work like an RTUS */
    COPY_ETIC_DATA(EVe_IWriteInt);
}
#endif

#if !TPA

boolean EVe_IWriteInt::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
        if(Action == WRITE || Action == WRITEFMT0 || Action == WRITESINGLE){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef))
                return(FALSE);
        }
    }
    return(TRUE);
}

void EVe_IWriteInt::
CallBackFunc() const
{
   ev_param_union_t i_value;
   ev_SiteNumber site;

   if (reg_limits[RegName].sp_func != NULL) {  // invoke any special function
      if ((Action == WRITEFMT0) || (Action == WRITESINGLE)) {
         i_value.iv = Value;
         reg_limits[RegName].sp_func(RegName, (int32)PinDef, i_value);
      } else {
         ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
         for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            i_value.iv =  MultiValue.GetValue(site);
            reg_limits[RegName].sp_func(RegName, (int32)PinDef, i_value);
         }
      }
   }
   if (reg_limits[RegName].sp_func_1 != NULL) {  // invoke any special function
      if ((Action == WRITEFMT0) || (Action == WRITESINGLE)) {
         i_value.iv = Value;
         reg_limits[RegName].sp_func_1(RegName, (int32)PinDef, i_value.iv, EV_SP_INT);
      } else {
         ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
         for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            i_value.iv =  MultiValue.GetValue(site);
            reg_limits[RegName].sp_func_1(RegName, (int32)PinDef, i_value.iv, EV_SP_INT);
         }
      }
   }
}

#endif

#if TPA

void EVe_IWriteInt::
Execute()

    // Micromaster RTTS - Delta Series RTTS
{
    TR_DEBUG6(TR_WRITE_INT, BIT_2, 0,"EVe_IWriteInt(0x%08x): Action = %d RegName = %s PinDef = %d Value=0x%08x (%d)", this, Action,
                reg_info[RegName].name, (int)PinDef, Value, (TRUE ? MultiValue.DebugDump(), 0 : 1));

    if (CHECK_SECURITY(RegName, SecurityCode)) {         /* if OK to use this register */
	do {	// Repeat until RepeatCount is 0 or a reset is done
		switch(Action) {
		    case WRITE :
			{
			    TPAChannelIterator Loop(PinDef, reg_info[RegName].mapped);
			    int32 channel = 0;

			    while ((channel = Loop.Next()) != TR_NULL_PIN) {
				if (second_tpat)
				    evReg.Write(RegName, channel, MultiValue[Loop.Site()]);
				else   /* second TPAT is not present, check for valid 1st TPAT channel */
				    if (!second_tpat && EVr_TPAT_CHAN_CHECK(channel))
					evReg.Write(RegName, channel, MultiValue[Loop.Site()]);
			    }
			}
			break;
		    case WRITEFMT0 :
			{
			    evWrite(RegName, (evTestCh)0, Value);
			}
			break;
		    case WRITESINGLE :
			{
			    TPAChannelIterator Loop(PinDef, reg_info[RegName].mapped);
			    int32 channel = 0;

			    while ((channel = Loop.Next()) != TR_NULL_PIN) {
				if (second_tpat)
				    evReg.Write(RegName, channel, Value);
				else   /* second TPAT is not present, check for valid 1st TPAT channel */
				    if (!second_tpat && EVr_TPAT_CHAN_CHECK(channel))
					evReg.Write(RegName, channel, Value);
			    }
			}
			break;
		    default :
			EV_ASSERT1(FALSE,"EVe_IWriteInt: Unknown Action %d!", Action);
			break;
		}
		if (RepeatCount > 0) {
			RepeatCount--;
		}
	}  while (!ev_tpa_pause_flag && (RepeatCount != 0));
    }
}

#endif  // ifdef TPA

#if !TPA

void
iwrite_int(reg_names reg_name,
	  int value,
	  const ev_MinorId& minor_id,
	  char *source_file,
	  unsigned32 line_num)
{
    minor_id.Set();

    EVe_IWriteInt* iwrite_int = 
	new EVe_IWriteInt(EVe_IWriteInt::WRITEFMT0,
			 NO_TPA,
			 reg_name,
			 EV_Pgid::NIL,
			 _NV_I_,
			 value,
			 TR_SECURITY_CODE,
			 minor_id,
			 source_file,
			 line_num);

    if(iwrite_int->ParamCheck()==FALSE){
        iwrite_int->SetStatusBits(EVe_BaseEtic::ParamError);
        iwrite_int->SetParamCheckFail(TRUE);
        return;
    }

    iwrite_int->CallBackFunc();  // invoke any special function
    iwrite_int->DoRPC(FALSE);
}


void
iwrite_int(reg_names reg_name,
	  const EV_Pgid& pin_def,
	  int value,
	  const ev_MinorId& minor_id,
	  char *source_file,
	  unsigned32 line_num)
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_IWriteInt* iwrite_int = 
	new EVe_IWriteInt(EVe_IWriteInt::WRITESINGLE,
			 NO_TPA,
			 reg_name,
			 pin_def,
			 _NV_I_,
			 value,
			 TR_SECURITY_CODE,
			 minor_id,
			 source_file,
			 line_num);

    if(iwrite_int->ParamCheck()==FALSE){
        iwrite_int->SetStatusBits(EVe_BaseEtic::ParamError);
        iwrite_int->SetParamCheckFail(TRUE);
        return;
    }
    
    iwrite_int->CallBackFunc();  // invoke any special function
    iwrite_int->DoRPC(FALSE);
}


#endif //endif !TPA
