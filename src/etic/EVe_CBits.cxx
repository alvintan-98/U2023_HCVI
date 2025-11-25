//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_CBits.cxx
// Created: Dec 15, 1994
// Description:
//
// History:
//    12-29-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     1-16-95  vas  RTLS "get_cbits" function parameter changes
//     1-31-95  vas  Corrected coding errors
//     2-18-95  vas  Revised to use class CBitValue
//     2-21-95  vas  Corrected error in CBIT shift counter
//     2-22-95  vas  Corrected code for Delta Series
//     5-15-95  JFA  Added support for Callbacks.  Added trace for get_cbits.
//     6-30-95  JWY  Added ParamCheck()
//    10-24-95  vas  Revised for D100 multiple TPAs
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//    04-08-97  RST  Added AutoProfiler.
//     5-18-01  JFA  Updated traceback.
//     8-19-04  glm  Add validate functions
//     4-18-07  glm  Added ProfilerTimers

#include <etic/EVe_CBits.hxx>
#include "include/etic/EVe_Utilities.hxx"


#ifdef TPA
#include <reg_exceptions.h>
#endif

#define CBITS_PER_WORD 32

ETIC_DEFINITIONS(EVe_CBits);

#if !TPA
EVe_CBits::
EVe_CBits(Action_E action,
	  const EV_Pgid& pin_def,
	  const CBitValue& value,
	  const ev_MinorId& minor_id,
	  const char *file,
	  unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    BitPattern(value)
{
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_CBits);
}

EVe_CBits::
EVe_CBits(Action_E action,
	  const EV_Pgid& pin_def,
	  const ev_MinorId& minor_id,
	  const char *file,
	  unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def)
{
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_CBits);
}

EVe_CBits::
EVe_CBits(Action_E action,
	  const EV_Pgid& pin_def,
	  const EV_Pgid& pin_def_extra,
	  const ev_MinorId& minor_id,
	  const char *file,
	  unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    PinDefExtra(pin_def_extra)
{
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_CBits);
}

EVe_CBits::
EVe_CBits(Action_E action,
	  const EV_Pgid& pin_def,
          const word* set,
          const int setLength,
	  const ev_MinorId& minor_id,
	  const char *file,
	  unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    CloseListLength(setLength)
{
    memcpy(CloseList, set, setLength * sizeof (word));
    
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_CBits);
}
#endif

;

CBitValue::
CBitValue(int v0, int v1, int v2, int v3)
{
   memset( Value, 0, sizeof( Value ));
    Value[0] = v0;
    Value[1] = v1;
    Value[2] = v2;
    Value[3] = v3; 
}

CBitValue::
CBitValue(const CBitValue& value)
{
   memset( Value, 0, sizeof( Value ));
    for (int ii = 0; ii < NUM_WORDS; ii++)
	Value[ii] = value.Value[ii]; 
}

CBitValue::
CBitValue(int value[CBitValue::NUM_WORDS])
{
   memset( Value, 0, sizeof( Value ));
    for (int ii = 0; ii < NUM_WORDS; ii++)
	Value[ii] = value[ii]; 
}

CBitValue::
~CBitValue()
{
}

const CBitValue& CBitValue::
operator=(const CBitValue& value)
{
    if (this != &value)
    {
	for (int ii = 0; ii < NUM_WORDS; ii++)
	    Value[ii] = value.Value[ii];
    }
    return *this;
}

int& CBitValue::
operator[](int index)
{
    return Value[index];
}

const int& CBitValue::
operator[](int index) const
{
    return Value[index];
}

CBitValue CBitValue::
operator&(const CBitValue& value) const
{
    CBitValue rval;
    for (int ii = 0; ii < NUM_WORDS; ii++)
	rval.Value[ii] = Value[ii] & value.Value[ii];
    return rval;
}

CBitValue CBitValue::
operator|(const CBitValue& value) const
{
    CBitValue rval;
    for (int ii = 0; ii < NUM_WORDS; ii++)
	rval.Value[ii] = Value[ii] | value.Value[ii];
    return rval;
}

CBitValue CBitValue::
operator~() const
{
    CBitValue rval;
    for (int ii = 0; ii < NUM_WORDS; ii++)
	rval.Value[ii] = ~Value[ii];
    return rval;
}

const CBitValue& CBitValue::
operator&=(const CBitValue& value)
{
    *this = *this & value;
    return *this;
}

const CBitValue& CBitValue::
operator|=(const CBitValue& value)
{
    *this = *this | value;
    return *this;
}

CBitValue::
operator int() const 
{ 
    return Value[0]; 
}

int *CBitValue::GetArray()
{ 
    return Value; 
}

#if !TPA
void EVe_CBits::
FormatBreakBefore(char* buf, int buflen) const
{
char line[1024];
char substring[1024];

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if (Action == GET) strcat(line,"get_");
    else strcat(line,"set_");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"cbits(%s, ",EV_NS(pin_names));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    sprintf(substring,"Bit_pattern = 0x%X",BitPattern[0]);
    strcat(substring,"), ");
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}


boolean EVe_CBits::
ParamCheck() const
{
   if(ETIC_NEED_PARAM_CHECK())
   {
      if(Action == GET)
      {
         if(BadParameter((reg_names)EVp_CBITS_DEF,(int)PinDef,PinDef))
         {
            EVe_CBits *tmp = (EVe_CBits *)this;
            CBitValue tmp_value;
            tmp->BitPattern = tmp_value; 
            return(FALSE);
         }
      }
      if(Action == SET)
      {
         if(BadParameter((reg_names)EVp_CBITS_DEF,(int)PinDef,PinDef))
            return(FALSE);
      }
   }
   return(TRUE);
}

const CBitValue& EVe_CBits::
Get()
{
   Region_Timer rt( "EVe_CBits::Get", __FILE__, __LINE__, this );
    static CBitValue bitpattern;

    boolean first_tpa = TRUE; 
    int tpa_bit	= 1;
    
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
	if (tpa_bit & TpaIds) {
	    if (first_tpa) {
		first_tpa = FALSE;
		bitpattern = EticPtr[tpa_index]->BitPattern;
	    }
	    else
		bitpattern |= EticPtr[tpa_index]->BitPattern;
	}
    return bitpattern;
}

#endif

#if TPA


#endif

#if !TPA






const CBitValue&
get_cbits(const EV_Pgid& pin_def,
	  const ev_MinorId& minor_id,
	  const char *source_file,
	  unsigned32 line_num)
{
    ProfilerTimer pt( "get_cbits driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    CBitValue bit_pattern;
    EVe_CBits* etic = 
	new EVe_CBits(EVe_CBits::GET,
		      pin_def,
		      bit_pattern,
		      minor_id,
		      source_file,
		      line_num);

    if(etic->ParamCheck()==FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->Get());
    }
    etic->DoRPC(TRUE);
    return (etic->Get());
}


#endif //if !TPA
