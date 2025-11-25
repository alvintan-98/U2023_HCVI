//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Gary Murray
// Module: EVe_Validate.hxx
// Created: September 10, 2003
// Description:
//
// HISTORY:
//    09-10-03  glm  Initial release
//    01-11-05  glm  Add StoreIntError prototype

#if !defined(EVE_VALIDATE_HXX)
#define EVE_VALIDATE_HXX

#if !defined(TPA)
#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <tr_error_codes.h>
#include <Pgid.hxx>
#include <rtls_id.hxx> 

#include <Profiler/Region_Timer.hxx>
#include "evxa/EVX_Types.hxx"

#define VALIDATE_NEED_PARAM_CHECK()    TRUE


boolean InvalidParameter(reg_names reg, 
                         float value, 
                         const char *val_name, 
                         const EV_Pgid&
                         pin_def, 
                         const char *method_name);
#ifdef ORIG_STUFF

boolean InvalidParameter(reg_names reg1,
                         float value1,
                         const char* val1_name,
                         reg_names reg2,
                         float value2,
                         const char* val2_name,
                         float offset,
                         const EV_Pgid& pin_def,
                         ev_RTLS_check_mode mode,
                         const char *method_name);

boolean InvalidParameter(reg_names reg1,
                         float value1,
                         const char* val1_name,
                         reg_names reg2,
                         const ev_multi_float& value2,
                         const char* val2_name,
                         float offset,
                         const EV_Pgid& pin_def,
                         ev_RTLS_check_mode mode,
                         const char *method_name);
#endif

boolean InvalidParameter(reg_names reg1,
                         float value1,
                         const char* val1_name,
                         reg_names reg2,
                         float value2,
                         const char* val2_name,
                         float offset,
                         const EV_Pgid& pin_def,
                         ev_RTLS_check_mode mode,
                         const char *method_name);

boolean InvalidParameter(reg_names reg1,
                         const ev_multi_float& value1,
                         const char* val1_name,
                         reg_names reg2,
                         float value2,
                         const char* val2_name,
                         float offset,
                         const EV_Pgid& pin_def,
                         ev_RTLS_check_mode mode,
                         const char *method_name);

boolean InvalidParameter(reg_names reg1,
                         const ev_multi_float& value1,
                         const char* val1_name,
                         reg_names reg2,
                         const ev_multi_float& value2,
                         const char* val2_name,
                         float offset,
                         const EV_Pgid& pin_def,
                         ev_RTLS_check_mode mode,
                         const char *method_name);
    
boolean InvalidParameter(struct ev_block_struct_t& buff);
      // InvalidParameter (in all its forms above) returns a TRUE
      // if the values passed in are bad, and FALSE otherwise.
void StoreTextError( const char *error_string,
                     const char *method_name,
                     ev_SiteNumber site = 0);

#endif

#endif
