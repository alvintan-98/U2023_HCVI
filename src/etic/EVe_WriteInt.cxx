// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:  Vincent A. Schommer
// Module:  EVe_WriteInt.cxx
// Created: December 6, 1994
// Description: RTTS routine for write_int RTLS (Multi-Site Version)
//
// History:
//    12-30-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     6- 2-95  JFA  Added support for Callbacks, and fixed trace problems.
//     6-12-95  JFA  Fixed problem with value callback.
//     6-12-95  vas  Added check for second TPAT on D50
//     7-02-95  JWY  Added ParamCheck()
//    10-05-95  vas  Revised for D100 multiple TPAs
//    11-25-96  vas  Added call of TC special function
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//    04-07-97  vas  Revised for Delta NT - retrofit two TPATs (SPR LTXtr08407).
//    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
//    01-09-98  vas  Compiler warnings cleanup (SPR LTXtr14591).
//     9-20-04  glm  Add validate functions
//    02-22-05  glm  Update validate to use reg_limits format field

#include <etic/EVe_WriteInt.hxx>


#ifdef TPA
#include <stdio.h>
#endif

#if !TPA
#endif

ETIC_DEFINITIONS(EVe_WriteInt);

#if !TPA
EVe_WriteInt::
EVe_WriteInt(Action_E action,
	       tr_tpa_number tpa,
	       reg_names reg_name,
	       const EV_Pgid& pin_def,
	       const ev_multi_int32& multi_value,
	       int value,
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
    SecurityCode(security_code),
    RepeatCount(0)
{
    COPY_ETIC_DATA(EVe_WriteInt);
}
#endif

#if !TPA
#include <rtus_stubs.h>
void EVe_WriteInt::
FormatBreakBefore(char *buf,int buflen) const
{

char line[1024];
char substring[1024];
char lbuf[1024];
ev_SiteNumber site;

    sprintf(buf,"\n");
    sprintf(line,"\twrite_int(");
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
		if (Value == TR_NO_INT)
		    sprintf(substring,"Value = , ");
		else
		    sprintf(substring,"Value = %d (0x%08x), ", Value, Value);
		PackTraceBuffer(buf,line,substring,buflen);
    }
    else {
		sprintf(substring,"Value = [");
ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
boolean FirstValue = TRUE;
		for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		    if (!FirstValue) strcat(substring,",");
		    if (MultiValue.GetValue(site) != TR_NO_INT)
				sprintf(lbuf,"%d (0x%08x)", MultiValue.GetValue(site), MultiValue.GetValue(site));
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

boolean EVe_WriteInt::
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

void EVe_WriteInt::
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

void EVe_WriteInt::
Execute()

    // Micromaster RTTS - Delta Series RTTS
{
    TR_DEBUG6(TR_WRITE_INT, BIT_2, 0,"EVe_WriteInt(0x%08x): Action = %d RegName = %s PinDef = %d Value=0x%08x (%d)", this, Action,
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
			EV_ASSERT1(FALSE,"EVe_WriteInt: Unknown Action %d!", Action);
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
write_int(reg_names reg_name,
	  int value,
	  const ev_MinorId& minor_id,
	  const char *source_file,
	  unsigned32 line_num)
{
    minor_id.Set();

    EVe_WriteInt* write_int = 
	new EVe_WriteInt(EVe_WriteInt::WRITEFMT0,
			 NO_TPA,
			 reg_name,
			 EV_Pgid::NIL,
			 _NV_I_,
			 value,
			 TR_SECURITY_CODE,
			 minor_id,
			 source_file,
			 line_num);

    if(write_int->ParamCheck()==FALSE){
        write_int->SetStatusBits(EVe_BaseEtic::ParamError);
        write_int->SetParamCheckFail(TRUE);
        return;
    }

    write_int->CallBackFunc();  // invoke any special function
    write_int->DoRPC(FALSE);
}
void
write_int(tr_tpa_number tpa,
      reg_names reg_name,
      int value,
      const ev_MinorId& minor_id,
      const char *source_file,
      unsigned32 line_num)
{
    minor_id.Set();

    EVe_WriteInt* write_int = 
    new EVe_WriteInt(EVe_WriteInt::WRITEFMT0,
             tpa,
             reg_name,
             EV_Pgid::NIL,
             _NV_I_,
             value,
             TR_SECURITY_CODE,
             minor_id,
             source_file,
             line_num);

    if(write_int->ParamCheck()==FALSE){
        write_int->SetStatusBits(EVe_BaseEtic::ParamError);
        write_int->SetParamCheckFail(TRUE);
        return;
    }
    
    write_int->CallBackFunc();  // invoke any special function
    write_int->DoRPC(FALSE);
}

void
write_int(tr_tpa_number tpa,
      reg_names reg_name,
      const EV_Pgid& pin_def,
      int value,
      const ev_MinorId& minor_id,
      const char *source_file,
      unsigned32 line_num)
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_WriteInt* write_int = 
    new EVe_WriteInt(EVe_WriteInt::WRITESINGLE,
             tpa,
             reg_name,
             pin_def,
             _NV_I_,
             value,
             TR_SECURITY_CODE,
             minor_id,
             source_file,
             line_num);

    if(write_int->ParamCheck()==FALSE){
        write_int->SetStatusBits(EVe_BaseEtic::ParamError);
        write_int->SetParamCheckFail(TRUE);
        return;
    }
    
    write_int->CallBackFunc();  // invoke any special function
    write_int->DoRPC(FALSE);
}

void
write_int(reg_names reg_name,
	  const EV_Pgid& pin_def,
	  int value,
	  const ev_MinorId& minor_id,
	  const char *source_file,
	  unsigned32 line_num)
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_WriteInt* write_int = 
	new EVe_WriteInt(EVe_WriteInt::WRITESINGLE,
			 NO_TPA,
			 reg_name,
			 pin_def,
			 _NV_I_,
			 value,
			 TR_SECURITY_CODE,
			 minor_id,
			 source_file,
			 line_num);

    if(write_int->ParamCheck()==FALSE){
        write_int->SetStatusBits(EVe_BaseEtic::ParamError);
        write_int->SetParamCheckFail(TRUE);
        return;
    }
    
    write_int->CallBackFunc();  // invoke any special function
    write_int->DoRPC(FALSE);
}
#endif //endif !TPA
