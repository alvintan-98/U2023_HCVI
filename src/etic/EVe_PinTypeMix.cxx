//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_PinTypeMix.cxx
// Created: Jan 16, 1995
// Description:
//
// History:
//     5-24-95  JFA  Added support for Callbacks, and fixed trace problems.
//     7-02-95  JWY  Added ParamCheck()
//     7-13-95  JWY  fix return value for ParamCheck()
//    04-08-97  RST  Added AutoProfiler.
//    08-31-04  glm  Added validate functions
//     8-14-07  LDO  Added HighVoltage pin type support.

#include <etic/EVe_PinTypeMix.hxx>
#include "include/Profiler/Region_Timer.hxx"
#include "include/etic/EVe_Utilities.hxx"

ETIC_DEFINITIONS(EVe_PinTypeMix);

#if !TPA
EVe_PinTypeMix::
EVe_PinTypeMix(const EV_Pgid& pin_def,
	       const ev_pintype_states_t& states,
	       const ev_MinorId& minor_id,
	       const char *file,
	       unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    PinDef(pin_def),
    States(states),
    Result()
{
    COPY_ETIC_DATA(EVe_PinTypeMix);
}
#endif

#if !TPA

ev_pintype_states_t::ev_pintype_states_t( void )
         : DpsVRng1( FALSE ),
           DpsVRng2( FALSE ),
           DpsVRng3( FALSE ),
           Power( FALSE ),
           DC( FALSE ),
           DCRef( FALSE ),
           HighPower( FALSE ),
           Normal( FALSE ),
           Muxed( FALSE ),
           Resource( FALSE ),
           CbitPin( FALSE ),
           Reserved( FALSE ),
           Output( FALSE ),
           Input( FALSE ),
           Bidirect( FALSE ),
           PullUp( FALSE ),
           PullDown( FALSE ),
           NoTerm( FALSE ),
           PatTrigger1( FALSE ),
           PatTrigger2( FALSE ),
           DutTrigger( FALSE ),
           SyncClock( FALSE ),
           NullPin( FALSE ),
           FreeRunning( FALSE ),
           Gated( FALSE ),
           LoadOnPin( FALSE ),
           LoadOffPin( FALSE ),
           DriveLowPin( FALSE ),
           DriveHighPin( FALSE ),
           Pec2XPin( FALSE ),
           Pec3XPin( FALSE ),
           SerDesPin( FALSE ),
           HighVoltagePin( FALSE )
            {};


void EVe_PinTypeMix::
FormatBreakBefore(char *buf, int buflen) const
{

char line[1024];
char substring[1024];

    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(buf,"\n\tpin_type_mix(%s, Types: ",EV_NS(pin_names));
	sprintf(line,"%s", "\0");
    /**********/
    if (States.Power) {
		sprintf(substring," Power(");
boolean First = TRUE;
	    if (States.DpsVRng1) {
			strcat(substring,"DpsVRng1");
            First = FALSE;
        }
	    if (States.DpsVRng2) {
	    	if (!First) strcat(substring," ");
			strcat(substring,"DpsVRng2");
            First = FALSE;
		}
	    if (States.DpsVRng3) {
	    	if (!First) strcat(substring," ");
			strcat(substring,"DpsVRng3");
		}
		strcat(substring,")");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.DC) {
		sprintf(substring," DC");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.DCRef) {
		sprintf(substring," DCRef");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.HighPower) {
		sprintf(substring," HighPower");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.SyncClock) {
		sprintf(substring," SyncClock(");
boolean First = TRUE;
	    if (States.FreeRunning) {
			strcat(substring,"FreeRunning");
            First = FALSE;
	    }
	    if (States.Gated) {
	    	if (!First) strcat(substring," ");
			strcat(substring,"Gated");
	    }
		strcat(substring,")");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.Muxed) {
		sprintf(substring," Muxed");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.Normal) {
		sprintf(substring," Normal");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.PatTrigger1) {
		sprintf(substring," PatTrigger1");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.PatTrigger2) {
		sprintf(substring," PatTrigger2");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.DutTrigger) {
		sprintf(substring," DutTrigger");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.Resource) {
		sprintf(substring," Resource");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.Normal || States.PatTrigger1 || States.PatTrigger2
       || States.DutTrigger || States.Resource) {
	    if (States.Output) {
			sprintf(substring," Output");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	    if (States.Input) {
			sprintf(substring," Input");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	    if (States.Bidirect) {
			sprintf(substring," Bidirectional");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	}
    if (States.Normal || States.PatTrigger1 || States.PatTrigger2
       || States.DutTrigger || States.Resource || States.SyncClock) {
	    if (States.PullUp) {
			sprintf(substring," PullUp");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	    if (States.PullDown) {
			sprintf(substring," PullDown");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	    if (States.NoTerm) {
			sprintf(substring," NoTerm");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	    if (States.LoadOnPin) {
			sprintf(substring," LoadOn");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	    if (States.LoadOffPin) {
			sprintf(substring," LoadOff");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	    if (States.DriveLowPin) {
			sprintf(substring," DriveLow");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	    if (States.DriveHighPin) {
			sprintf(substring," DriveHigh");
			PackTraceBuffer(buf,line,substring,buflen);
	    }
	}
    if (States.CbitPin) {
		sprintf(substring," Cbit");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.Pec2XPin) {
		sprintf(substring," Pec2X");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.Pec3XPin) {
		sprintf(substring," Pec3X");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.NullPin) {
		sprintf(substring," Null");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.SerDesPin) {
		sprintf(substring," SerDes");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    if (States.HighVoltagePin) {
		sprintf(substring," HighVoltage");
		PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
	sprintf(substring,", Result = %s, ", EV_NS((Result.GetValue(1)) ? "TRUE" : "FALSE"));
	PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}


boolean EVe_PinTypeMix::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef)){
            EVe_PinTypeMix *tmp = (EVe_PinTypeMix *)this;
            tmp->Result         = FALSE; 
            return(FALSE);
        }
    }
    return(TRUE);
}

static int
evR_bit_count(unsigned x)
{
   Region_Timer rt( "evR_bit_count", __FILE__, __LINE__, 0 );
    int bitcount;
    for (bitcount = 0; x != 0; x >>= 1)
        if (x & 01)
            bitcount++;
    return bitcount;
}

void EVe_PinTypeMix::
Process()
{
   Region_Timer rt( "EVe_PinTypeMix::Process", __FILE__, __LINE__, this );
    int mix_count  = 0;	
    int32 pin_flag = EV_CURTP->GetPinFlag(PinDef);
    boolean* flag  = (boolean*)&States;
			// This is an absolutely gross hack that I'm forwarding
			// from the old rtls only until a better solution can be
			// figured out.

    unsigned int test_bit = 0x1;
    int NumBools = sizeof (States) / sizeof (boolean);
    for (int ii = 0; (ii < NumBools) && (ii < 32); ii++, test_bit <<= 1)
    {
	if (pin_flag & test_bit) 
	    flag[ii] = TRUE;
	else 
	    flag[ii] = FALSE;
	
	TR_DEBUG3(PIN_TYPE_MIX,BIT_0,0,
		  "test_bit  = 0x%8X, flag[%d]) = %d",
		  test_bit, ii, flag[ii]);
    }
    if (States.DC || States.HighPower) // LTXun10801 - A DC PinType must look like a power PinType
    {
	States.Power = TRUE;
    }
    if ((evR_bit_count(pin_flag & PT_TFIELD) > 1)
	|| (evR_bit_count(pin_flag & PT_DFIELD) > 1)
	|| (evR_bit_count(pin_flag & PT_MFIELD) > 1))
    {
        Result = TRUE;
    }
    else
	Result = FALSE; 
}

const ev_pintype_states_t EVe_PinTypeMix::
GetStates() const 
{ 
    return States; 
}

#endif

#if TPA
void EVe_PinTypeMix::
Execute()
{
}
#endif

#if !TPA
const ev_multi_boolean&  EVe_PinTypeMix::
IsMix() 
{ 
    return Result; 
}
    
const ev_multi_boolean&
pin_type_mix(const EV_Pgid& pin_def,
	     ev_pintype_states_t& states,
	     const ev_MinorId& minor_id,
	     const char *source_file,
	     unsigned32 line_num)
{
   Region_Timer rt( "pin_type_mix", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_PinTypeMix* etic = 
	new EVe_PinTypeMix(pin_def,
			   states,
			   minor_id,
			   source_file,
			   line_num);

    if(etic->ParamCheck()==FALSE){
                etic->SetStatusBits(EVe_BaseEtic::ParamError);
                etic->SetParamCheckFail(TRUE);
                return(etic->IsMix());
    }
    etic->Process();
    etic->DoRPC(FALSE);
    states = etic->GetStates(); 
    return etic->IsMix();
}


#endif //if !TPA
