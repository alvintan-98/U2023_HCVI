//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// stack_utils.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef STACK_UTILS_HXX
#define STACK_UTILS_HXX

#include "target_name.h"

#ifdef  __x86_64__  // 32_to_64_porting
  #define MFWIDTH "16"
  #define MFWIDTHP "18"
#else
  #define MFWIDTH "8"
  #define MFWIDTHP "10"
#endif

class BaseSymbol;
class ev_multi_double;
//class ev_multi_int; //typedefed to ev_multi_int32
class ev_multi_int32;  
class ev_multi_boolean;
class ev_multi_float;
class EV_multi_Float;
class evc_ArrayId;
class ev_multi_str;

class EVX_CadStack
{
  public:

};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

