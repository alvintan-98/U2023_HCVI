// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:  Vincent A. Schommer
// Module:  EVe_ReadInt.cxx
// Created: December 6, 1994
// Description: ETIC for read_float RTLS (Multi-Site Version)
//
// History:
//    12-30-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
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

#include <etic/EVe_ReadInt.hxx>
#include "include/etic/EVe_Utilities.hxx"


#ifdef TPA
#include <stdio.h>
#endif

#if !TPA
#endif

ETIC_DEFINITIONS(EVe_ReadInt);

extern int evC__HWBBUSx( );

#if !TPA
EVe_ReadInt::
EVe_ReadInt (Action_E action,
	      reg_names reg_name,
	      const EV_Pgid& pin_def,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    RegName(reg_name),
    PinDef(pin_def),
    Result(0),
    Format0Result(TR_NO_INT),
    RepeatCount(0)
{
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_ReadInt);
}
#endif


#if !TPA
#include<rtus_stubs.h>
void EVe_ReadInt::
FormatBreakBefore(char *buf,int buflen)const
{

char line[1024];
char substring[1024];
char lbuf[1024];
ev_SiteNumber site;
boolean NoPin = (boolean)(Action == READFMT0);

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\tread_int(Register = %s, ",EV_NS(ev_reg_name_to_name(RegName)));
    /**********/
    if (!NoPin) {
		const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
		sprintf(substring,"Pins = %s, ",EV_NS(pin_names));
		PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (NoPin) {
	    if (Format0Result != TR_NO_INT)
		    sprintf(substring,"Result = %d (0x%08x), ", Format0Result, Format0Result);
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
		    if (Result.GetValue(site) != TR_NO_INT)
	            sprintf(lbuf,"%d (0x%08x)", Result.GetValue(site),Result.GetValue(site));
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


boolean EVe_ReadInt::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
        if(Action == READ){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef)){
                EVe_ReadInt *tmp = (EVe_ReadInt *)this;
                tmp->Result      = TR_NO_INT;
                return(FALSE);
            }
        }
        if(Action == READFMT0){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef)){
                EVe_ReadInt *tmp = (EVe_ReadInt *)this;
                tmp->Format0Result      = TR_NO_INT;
                return(FALSE);
            }
        }
        
    }
    return(TRUE);
}

const ev_multi_int32& EVe_ReadInt::
GetReturnVal() const
{
    static ev_multi_int32 result = 0;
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
		    if (result[site] != EticPtr[tpa_index]->Result[site]) result[site] = TR_MULTI_INT;
	    }
	}

    return result;
}

int EVe_ReadInt::
GetFmt0ReturnVal()
{ 
    if (RegName == _HWBBUSD) {
    EVe_ReadInt *tmp = (EVe_ReadInt *)this;
    unsigned short data = evC__HWBBUSx ();
    tmp->Format0Result = (int)data;
    return tmp->Format0Result;
    }
  return Format0Result;
 }

#endif

#if TPA

void EVe_ReadInt::
Execute()

    // Micromaster RTTS - Delta Series RTTS
{
    do { // Repeat (RepeatCount) times. If RepeatCount is less than 0, then Repeat Util Reset
	    if (Action == READ)
	    {
	      // read pin/pins in Pindef across all sites:
		  // no pins read: returns TR_NO_INT (per site)
		  // if all pins in PinDef do not have same value: returns TR_MULTI_INT (per site)
		TPAChannelIterator Loop(PinDef, reg_info[RegName].mapped);
		int32 channel = 0;

		ev_multi_int32 FirstVal;
		for (int cnt = 0; cnt <= ev_MaxSite; cnt++) {
		    FirstVal[cnt] = TR_NO_INT;
		    Result[cnt] = TR_NO_INT;
		}

		while ((channel = Loop.Next()) != TR_NULL_PIN) {
		    ev_SiteNumber site = Loop.Site(); 
			if (site == ev_NoSite) site = 1;
		    if (second_tpat)
			Result[site] = evReg.Read(RegName, channel);
		    else   /* second TPAT is not present, check for valid 1st TPAT channel */
			if (!second_tpat && EVr_TPAT_CHAN_CHECK(channel))
			    Result[site] = evReg.Read(RegName, channel);
			else
			    Result[site] = TR_NO_INT;

		    if (FirstVal[site] != TR_NO_INT) {
			if (FirstVal[site] != Result[site]) {
			    Result[site] = TR_MULTI_INT;
			}
		    } else FirstVal[site] = Result[site];
		}
	    }
	    else
	    {
	      // read a single format 0 register
		Format0Result = evRead(RegName, (evTestCh)0, Format0Result);
	    }
	    if (RepeatCount > 0) {
		RepeatCount--;
	    }
	} while (!ev_tpa_pause_flag && (RepeatCount != 0));
}
#endif  // ifdef TPA

#if !TPA
int
read_int(reg_names reg_name,
	 const ev_MinorId& minor_id,
	 const char *source_file,
	 unsigned32 line_num)
{
    minor_id.Set();

    EVe_ReadInt* etic = 
	new EVe_ReadInt(EVe_ReadInt::READFMT0,
			reg_name,
			EV_Pgid::NIL,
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

const ev_multi_int32&
read_int(reg_names reg_name,
	 const EV_Pgid& pin_def,
	 const ev_MinorId& minor_id,
	 const char *source_file,
	 unsigned32 line_num)
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_ReadInt* etic = 
	new EVe_ReadInt(EVe_ReadInt::READ,
			reg_name,
			pin_def,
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

int
read_int_first_site(reg_names reg_name,
             const EV_Pgid& pin_def,
             const ev_MinorId& minor_id,
             const char *source_file,
             unsigned32 line_num)
{
   ev_multi_int32 Value = read_int(reg_name,
                                 pin_def,
                                 minor_id,
                                 source_file,
                                 line_num);
   ev_SiteNumber first_valid_site = GetActiveSites ().GetFirstValidSite ();
   return (Value.GetValue (first_valid_site));
}


#endif //endif !TPA
