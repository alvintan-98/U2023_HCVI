//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Gary Murray
// Module: EVe_Validate.cxx
// Created: Sept 10, 2003
// Description:
//
// HISTORY:
//    09-10-03  glm  Initial release

#include <etic/EVe_Validate.hxx>

#include <RunTimeData.hxx> 
#if !defined(TPA)

void StoreFloatError(reg_names reg, float value, const char *val_name, const EV_Pgid& unit,
                       tr_error_codes_t error, const char *method_name, ev_SiteNumber site = 0)
{
   const char* source_file= __FILE__;
   int line_no            = __LINE__;
   statement_id statement = FIRST_ID;
   char site_str_buf[100], *site_name =&site_str_buf[0];
   char microflow_name[512];
   char min_buff[80];
   char max_buff[80];
   // the following is to remove compiler warnings
   const char *dummy      = val_name;
   const char *dummy_error = method_name;

   if (tr_sp->reset_flag == EVs_RUN_MODE) {
      if (site!=0)
         SetUpSiteName(site_name,site);
      else {
         *site_name = '\0';
	 site = 1;           // default to site 1
      }

      tr_float_t loc_min_limit = -9999.0;
      tr_float_t loc_max_limit = 9999.0;

      microflow_name[0] = '\0';

      switch (error)
      {
         case EVe_LIMIT_ERROR:
	 {
	     EVe_BaseEtic::GetParamCheckLimit(loc_min_limit, loc_max_limit, &reg);
	     strcpy(min_buff,evR_get_float (loc_min_limit, reg_limits[(reg_names) reg].unit_code));
	     strcpy(max_buff,evR_get_float (loc_max_limit, reg_limits[(reg_names) reg].unit_code));
             
             tr_error_handler (ERR_SEVERE, statement, ERR_TR, "VALIDATE_LIMIT_ERROR", 0, source_file, line_no, 
                                EV_NS(evc_RunTime::GetTestObjectName()), (int) ev_RunTime.GetTMColumn(), EV_NS(evc_RunTime::GetTestColTitle((int) ev_RunTime.GetTMColumn())), 
                                EV_NS(method_name), EV_NS(EV_CURTP->GetMajorId()), EV_NS(site_name), EV_NS(microflow_name),
                                EV_NS(val_name), 
                                EV_NS(min_buff),
                                EV_NS(evR_get_float(value,reg_limits[(reg_names) reg].unit_code)),
                                EV_NS(max_buff), 
                                EV_NS(evR_get_pin_name (unit)), EV_NS(site_name));
             return;
	 }
         case EVe_RANGE_FAIL:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_RANGE_FAIL", 0, source_file, line_no, evR_get_float (value, ' '), EV_NS(evR_get_pin_name (unit)),EV_NS(site_name));
         return;

         case EVe_ODD_MUX_PIN:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_ODD_MUX_PIN", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)), EV_CURTP -> GetPinLog (unit,site),EV_NS(site_name));
         return;

         case EVe_MUX_PAIR_USED:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_MUX_PAIR_USED", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)), EV_CURTP -> GetPinLog (unit,site), EV_CURTP -> GetPinLog (unit,site) + 1,EV_NS(site_name));
         return;

         case EVe_STD_LEVELS_ERROR:
         {
	     //EVResource evr (EV_PIN_TYPE);
             if (IS_PIN((int) unit) && (int) unit >= EV_MAX_POSSIBLE_PINS) { /* no constraint check for TCH pgids */
                 return;
             } 
             else {
	     EVe_BaseEtic::GetParamCheckLimit(loc_min_limit, loc_max_limit, &reg);
	     strcpy(min_buff,evR_get_float (loc_min_limit, reg_limits[(reg_names) reg].unit_code));
	     strcpy(max_buff,evR_get_float (loc_max_limit, reg_limits[(reg_names) reg].unit_code));
             tr_error_handler (ERR_SEVERE, statement, ERR_TR, "VALIDATE_STD_LEVELS_ERROR", 0, source_file, line_no, 
                                   EV_NS(evc_RunTime::GetTestObjectName()), (int) ev_RunTime.GetTMColumn(), EV_NS(evc_RunTime::GetTestColTitle((int) ev_RunTime.GetTMColumn())),
                                   EV_NS(method_name), EV_NS(EV_CURTP->GetMajorId()),  EV_NS(site_name), EV_NS(microflow_name),
                                   EV_NS(val_name),
                                   EV_NS(min_buff),
                                   EV_NS(evR_get_float(value,reg_limits[(reg_names) reg].unit_code)),
                                   EV_NS(max_buff),
                                   EV_NS(evR_get_pin_name (unit)), EV_NS(site_name));
	         return;
	    }
         }

         default:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_UNKNOWN", 0, source_file, line_no, reg_limits[reg].name, EV_NS(evR_get_pin_name (unit)), evR_get_float (value, ' '));
         return;
      }
   }
}

void Store2RegError(reg_names reg1,
                      float value1,
                      const char *val1_name,
                      reg_names reg2,
                      float value2,
                      const char *val2_name,
                      float offset,
                      const EV_Pgid& unit,
                      tr_error_codes_t error,
                      const char *method_name,
                      ev_SiteNumber site =0)
{
   const char* source_file= __FILE__;
   int line_no            = __LINE__;
   statement_id statement = FIRST_ID;
   char site_str_buf[100], *site_name =&site_str_buf[0];
   char microflow_name[512];

   // the following is to remove compiler warnings
   const reg_names dummy_reg = reg2;

   if (tr_sp->reset_flag == EVs_RUN_MODE) {
      microflow_name[0] = '\0';

      if (site!=0)
      {
         SetUpSiteName(site_name,site);
      }
      else
      {
         *site_name = '\0';
      }

      switch (error)
      {
         case EVe_LIMIT_ERROR:
         case EVe_LIMIT_FAIL:
                  tr_error_handler (ERR_SEVERE, statement, ERR_TR, "VALIDATE_LIMIT_FAIL", 0, source_file, line_no, 
                                    EV_NS(evc_RunTime::GetTestObjectName()), (int) ev_RunTime.GetTMColumn(), EV_NS(evc_RunTime::GetTestColTitle((int) ev_RunTime.GetTMColumn())), 
                                    EV_NS(method_name), EV_NS(EV_CURTP->GetMajorId()), EV_NS(site_name), EV_NS(microflow_name), 
                                    EV_NS(val1_name), feng(value1), EV_NS(reg_limits[reg1].unit_code), EV_NS(val2_name), feng(value2), EV_NS(reg_limits[reg2].unit_code), 
                                    EV_NS(evR_get_pin_name (unit)), EV_NS(site_name));
         return;

         case EVe_GT_LIMIT_FAIL:	       /* greater than failure */
                  tr_error_handler (ERR_SEVERE, statement, ERR_TR, "VALIDATE_GT_LIMIT_FAIL", 0, source_file, line_no, 
                                    EV_NS(evc_RunTime::GetTestObjectName()), (int) ev_RunTime.GetTMColumn(), EV_NS(evc_RunTime::GetTestColTitle((int) ev_RunTime.GetTMColumn())), 
                                    EV_NS(method_name), EV_NS(EV_CURTP->GetMajorId()), EV_NS(site_name), EV_NS(microflow_name), 
                                    EV_NS(val1_name), feng(value1), EV_NS(reg_limits[reg1].unit_code), EV_NS(val2_name), feng(value2), EV_NS(reg_limits[reg2].unit_code), 
                                    EV_NS(evR_get_pin_name (unit)), EV_NS(site_name),
                                    EV_NS(val1_name), EV_NS(val2_name), feng (offset, 0), EV_NS(reg_limits[reg1].unit_code));
         return;

         case EVe_LT_LIMIT_FAIL:	       /* less than failure */
                  tr_error_handler (ERR_SEVERE, statement, ERR_TR, "VALIDATE_LT_LIMIT_FAIL", 0, source_file, line_no, 
                                    EV_NS(evc_RunTime::GetTestObjectName()), (int) ev_RunTime.GetTMColumn(), EV_NS(evc_RunTime::GetTestColTitle((int) ev_RunTime.GetTMColumn())), 
                                    EV_NS(method_name), EV_NS(EV_CURTP->GetMajorId()), EV_NS(site_name), EV_NS(microflow_name), 
                                    EV_NS(val1_name), feng(value1), EV_NS(reg_limits[reg1].unit_code), EV_NS(val2_name), feng(value2), EV_NS(reg_limits[reg2].unit_code), 
                                    EV_NS(evR_get_pin_name (unit)), EV_NS(site_name),
                                    EV_NS(val1_name), EV_NS(val2_name), feng (offset, 0), EV_NS(reg_limits[reg1].unit_code));
         return;

         case EVe_AGT_LIMIT_FAIL:	       /* absolute greater than failure */
                  tr_error_handler (ERR_SEVERE, statement, ERR_TR, "VALIDATE_AGT_LIMIT_FAIL", 0, source_file, line_no, 
                                    EV_NS(evc_RunTime::GetTestObjectName()), (int) ev_RunTime.GetTMColumn(), EV_NS(evc_RunTime::GetTestColTitle((int) ev_RunTime.GetTMColumn())), 
                                    EV_NS(method_name), EV_NS(EV_CURTP->GetMajorId()), EV_NS(site_name), EV_NS(microflow_name), 
                                    EV_NS(val1_name), feng(value1), EV_NS(reg_limits[reg1].unit_code), EV_NS(val2_name), feng(value2), EV_NS(reg_limits[reg2].unit_code), 
                                    EV_NS(evR_get_pin_name (unit)), EV_NS(site_name),
                                    EV_NS(val1_name), EV_NS(val2_name), feng (offset, 0), EV_NS(reg_limits[reg1].unit_code));
         return;

         case EVe_ALT_LIMIT_FAIL:	       /* absolute less than failure */
                  tr_error_handler (ERR_SEVERE, statement, ERR_TR, "VALIDATE_ALT_LIMIT_FAIL", 0, source_file, line_no, 
                                    EV_NS(evc_RunTime::GetTestObjectName()), (int) ev_RunTime.GetTMColumn(), EV_NS(evc_RunTime::GetTestColTitle((int) ev_RunTime.GetTMColumn())), 
                                    EV_NS(method_name), EV_NS(EV_CURTP->GetMajorId()), EV_NS(site_name), EV_NS(microflow_name), 
                                    EV_NS(val1_name), feng(value1), EV_NS(reg_limits[reg1].unit_code), EV_NS(val2_name), feng(value2), EV_NS(reg_limits[reg2].unit_code), 
                                    EV_NS(evR_get_pin_name (unit)), EV_NS(site_name),
                                    EV_NS(val1_name), EV_NS(val2_name), feng (offset, 0), EV_NS(reg_limits[reg1].unit_code));
         return;

         default:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_UNKNOWN", 0, source_file, line_no, reg_limits[reg1].name, EV_NS(evR_get_pin_name (unit)), evR_get_float (value1, ' '));
         return;
      }
   }
}

void StoreTextError(const char *error_string, const char *method_name, ev_SiteNumber site) {
   const char* source_file= __FILE__;
   int line_no            = __LINE__;
   statement_id statement = FIRST_ID;
   char site_str_buf[100], *site_name =&site_str_buf[0];
   char microflow_name[512];

   if (tr_sp->reset_flag == EVs_RUN_MODE) {

      if (site!=0)
         SetUpSiteName(site_name,site);
      else {
         *site_name = '\0';
	 site = 1;           // default to site 1
      }

      microflow_name[0] = '\0';

      tr_error_handler (ERR_SEVERE, statement, ERR_TR, "VALIDATE_TEXT_ERROR", 0, source_file, line_no, 
                        EV_NS(evc_RunTime::GetTestObjectName()), (int) ev_RunTime.GetTMColumn(), EV_NS(evc_RunTime::GetTestColTitle((int) ev_RunTime.GetTMColumn())), 
                        EV_NS(method_name), EV_NS(EV_CURTP->GetMajorId()), EV_NS(site_name), EV_NS(microflow_name),
                        EV_NS(error_string));
   }
}


boolean InvalidParameter(reg_names reg, float value, const char *val_name, const EV_Pgid& pin_def, const char *method_name)
{
   tr_error_codes_t result;

   result = BadParamFloatChecking(reg,value,pin_def);
   if (result != EVe_NO_ERROR)
   {
      if(tr_sp->reset_flag==EVs_RUN_MODE)
         StoreFloatError(reg,value,val_name,pin_def,result, method_name);
      return TRUE;
   }
   return FALSE;
}

boolean InvalidParameter(reg_names reg1,
             float value1,
             const char *val1_name,
             reg_names reg2,
             float value2,
             const char *val2_name,
             float offset,
             const EV_Pgid& pin_def,
             ev_RTLS_check_mode mode,
             const char *method_name)
{
   tr_error_codes_t result;

   if (!(ev_rtls_id::null_float(value1)))
      if ((result = BadParamFloatChecking(reg1, value1, pin_def)) != EVe_NO_ERROR) {
         if (tr_sp->reset_flag == EVs_RUN_MODE)
            StoreFloatError(reg1, value1, val1_name, pin_def, result, method_name);
         return TRUE;
      }

   if (!(ev_rtls_id::null_float(value2)))
      if ((result = BadParamFloatChecking(reg2, value2, pin_def)) != EVe_NO_ERROR) {
         if (tr_sp->reset_flag == EVs_RUN_MODE)
            StoreFloatError(reg2, value2, val2_name, pin_def, result, method_name);
         return TRUE;
      }

   result =  BadParam2RegChecking(reg1,value1,reg2,value2,offset,pin_def,mode);
   if (result != EVe_NO_ERROR)
   {
      if(tr_sp->reset_flag==EVs_RUN_MODE)
         Store2RegError(reg1,value1,val1_name,reg2,value2,val2_name,offset,pin_def,result,method_name);
      return TRUE;
   }
   return FALSE;
}

#endif

