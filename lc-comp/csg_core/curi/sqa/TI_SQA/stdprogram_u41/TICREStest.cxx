/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TICREStest.cxx                
        VERSION NO.     : 1.38
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 11/10/10 14:29:18
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TICREStest.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TICREStest.cxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho      1.0     06/13/02    First release of TICREStest       ***/
/***  hho      1.1     06/13/02    Add comments                      ***/
/***  hho      1.2     06/13/02    Add comments                      ***/
/***  hho      1.3     06/19/02    Change all CREStest to TICREStest ***/
/***  hho      1.4     06/27/02    Add Worst_pin_max/min and         ***/
/***                               min/max_resistance parameters to  ***/
/***                               analysis. Add TICREStest icon.    ***/
/***                               Change current_pmu function from  ***/
/***                               POWER_UP to APPLY.                ***/
/***  hho      1.5     07/23/02    Update the module to output       ***/
/***                               min/max_worst_pin for multiple    ***/
/***                               columns.  The output pin for these***/
/***                               parameters will be displayed only ***/
/***                               for single site.  However,        ***/
/***                               the min/max_worst_pin output will ***/
/***                               be datalogged  for multi-site.    ***/
/***                               Added mean resistance, standard   ***/
/***                               deviation and three-sigma         ***/
/***                               statistical analysis to output    ***/
/***                               parameter list.                   ***/ 
/***  hho      1.6     08/09/02    1. Add the option to turn on/off  ***/
/***                               the stat_analysis_output.         ***/
/***                               2. Initialize the stat. analysis  ***/
/***                               parameters.                       ***/
/***                               3. Add the EVt_ABS to             ***/
/***                               Global.meas_range when verify the ***/
/***                               invalid result of V1 or V2 meas.  ***/ 
/***                               4. Only one limit, either         ***/
/***                               Low_limit or Hi_limit is needed   ***/
/***                               for PASS/FAIL result. Unspecified ***/
/***                               Lo_limit will be default to 0Ohm. ***/
/***                               Unspecified Hi_limit will be      ***/
/***                               default to 100Ohms.               ***/
/***  hho      1.7     09/16/02    Turn off datalog to dataviewer    ***/
/***                               when STDF dataloging is used.     ***/
/***  hho      1.8     06/20/03    Add the Filename argument to the  ***/
/***                               analysis section to allow sending ***/
/***                               outputs to a file.                ***/
/***                               Change the ClampLo level on the   ***/
/***                               level function to accomodate the  ***/
/***                               different level on VX4: from      ***/
/***                               -3.0V to -2.5V                    ***/   
/***  hho      1.9     12/16/03    Add multisite to Worst_pin_max_arg***/
/***                               and Worst_pin_min_arg.            ***/
/***  hho      1.10    12/16/03    Updated comments                  ***/
/***  mdu      1.11    03/10/03    Mahesh's VX4 updates added        ***/
/***  dvo      1.12    03/29/04    Make Globals actually global to   ***/
/***                               avoid R6 compiler in-line warning ***/
/***  dvo      1.14    04/01/04    Change loop variable decs to      ***/
/***                               maintain R6 / pre-R6 compatibility***/
/***  dvo      1.15    04/02/04    More compatibility work           ***/
/***  dvo      1.16    04/04/04    More work on compatibility        ***/
/***  mdu      1.17    04/23/04    Update to add Max_allowed_current ***/
/***  hho      1.18    05/21/04    Add Dlog enums argument to print  ***/
/***                               to dataviewer independent from    ***/
/***                               the dataloging of EVC_Runtime.    ***/
/***                               Add Post_process_expression arg.  ***/
/***  hho      1.19    04/06/05    Enable the dataviewer printout    ***/
/***                               when STDF dataloging is used.     ***/
/***                               The dataviewer printout on/off    ***/
/***                               can be controlled by the Dlog enum.**/
/***  hho      1.20    06/15/05    Add the support for FX1 tester.   ***/
/***  hho      1.21    07/08/05    Add TWDPLCRESData function.       ***/
/***                               By default TWDatalog argument =   ***/
/***                               FALSE, no TW data will be sent.   ***/
/***                               If TWDatalog argument = TRUE, send***/
/***                               the following data to testware:   ***/
/***                               1.'CR'_<test column #>_<pin name> ***/ 
/***                                  & per pin measurement.         ***/
/***                               2.'CRESMAX'_<test column #> &     ***/ 
/***                                  column's CRESMAX value.        ***/
/***                               3.'CRESMIN'_<test column #> &     ***/ 
/***                                  column's CRESMIN value.        ***/
/***                               4.'CRESAVG'_<test column #> &     ***/ 
/***                                  column's CRESAVG value.        ***/
/***                               5.'CRESSTDDEV'_<test column #> &  ***/ 
/***                                  column's CRESSTDDEV value.     ***/
/***  hho      1.22    08/10/05    Use TI Global variable TIScreenPrint*/
/***                               to determine dataviewer printout. ***/
/***                               Read string variable CRESInstance ***/
/***                               from specs & add to testware send.***/
/***                               Change TWDatalog arg. from boolean***/
/***                               to enums: OFF, ON & ON_with_PPID. ***/
/***                               Add the RelayPinControl option to ***/
/***                               support SPARC CRES test & send    ***/
/***                               CRES data to testware.            ***/
/***  hho      1.23    08/12/05    Add the default return string "0" ***/
/***                               when CRESInstance is not specified.**/
/***  hho      1.24    08/17/05    Update ReadGlobSpec to handle the ***/
/***                               undefined CRESInstance variable.  ***/
/***  hho      1.25    09/02/05    Update to prevent a fail when CRES***/
/***                               low limit is left blank.          ***/
/***                               Enhance low and high limit        ***/
/***                               handling for multi-site.          ***/
/***  hho      1.26    09/26/05    Change Forced current arguments to***/
/***                               single site values instead of     ***/
/***                               multi-site. This change requires  ***/
/***                               forced current for all sites to   ***/
/***                               have the same values.             ***/
/***  dvo      1.27    09/27/05    Change include TWPDLexterns.cxx   ***/
/***                               to TWPDLexterns.hxx               ***/
/***  hho      1.28    10/14/05    Update PPMU sections: use         ***/
/***                               voltage_ppmu to force -2.5V; use  ***/
/***                               current_ppmu to set ppmu to 0uA;  ***/
/***                               set IOL of programmable load to   ***/
/***                               0uA; use IOH of programmable load ***/
/***                               to force current.                 ***/
/***  hho      1.29    11/21/05    Comment out -2.5V voltage_ppmu    ***/
/***                               force on the 2nd voltage meas.    ***/
/***  dvo      1.30    05/30/06    Update for Linux                  ***/
/***  hho      1.31    08/29/06    Update ReadGlobSpec for Linux     ***/
/***  hho      1.32    09/11/06    Redefine Globals.meas_range to    ***/
/***                               Max_expected_voltage if this input***/
/***                               is specified; else default to 2V. ***/
/***                               Apply negative Force current on   ***/
/***                               all PPMU, PMU & Load instruments. ***/
/***  hho      1.33    01/18/07    Update the check for Analysis_pins***/
/***  dvo      1.34    09/04/08    Changes for R15.2 compatibility   ***/
/***  mdua     1.35    04/03/09    Update to support FX2 and remove  ***/
/***                               the tester dependent statements.  ***/
/***  mdua     1.36    08/10/09    Change VREF value for levels func.***/
/***                               call for DNT, VX500 and VX4 from  ***/
/***                               GetMinConstraint((reg_names)EVp_VREF*/
/***                               back to -2.5V.                    ***/
/***  rhq      1.37    04/28/10    PinMode fixes for R15.4.x support ***/
/***  mdua     1.38    11/10/10    Limit PinNames to 30 chars for TW ***/
/***                                                                 ***/
/***********************************************************************/

//################################################################################
//
//   Copyright (C) LTX 1999-2000.  All rights reserved.
//
//   Created:  Jose Avila,  Date 10-30-99
//   Updated:  Mahesh Dua and Ramana Rao, Date 06-27-02
//   Module : TICREStest.cxx
//   Purpose:  Custom resistance Test Method for TI Contact Resistance tests.
//   History:
//    06-13-02  -HH- First release of TICREStest.
//                   This method tests the Contact Resistance of each IO pin.
//                   If the input force currents are less than 50mA, the current 
//                   loads will be use to force the currents and the ppmu will
//                   be used to parallelly measure voltage on each IO pin.
//                   The ppmu will measure voltage 1 on the IO pins with the 
//                   1st Force Current. The ppmu again will measure voltage 2
//                   with the 2nd Force Current.  TICREStest method then takes 
//                   the delta of the Measure Voltages divides by the delta of
//                   the Force Current and computes the resistance for each pin.
//                   If the input force currents are 50mA or more, PMU will be
//                   used to force the currents and measure the voltages on the
//                   io pins.  The same 2 passes force currents and measure
//                   voltages will be performed by the PMU resource.
//                   If the ppmu are used, the test will be done parallely and faster.
//                   If the pmu is used, the test will be done serially and slower.
//
//    06-19-02  -HH- Change all CREStest variable to TICREStest.  
//    06-27-02  -HH- Add Worst_pin_max/min and min/max_resistance parameters to
//                   Analysis section of test method for dataloging purpose.
//                   Add TICREStest icon.  In the characterization section, 
//                   change current_pmu function from POWER_UP to APPLY.
//    07-23-02  -HH- Update the module to output min/max_worst_pin for multiple
//                   columns.  The output pin for these parameters will be displayed 
//                   only for single site.  However, the min/max_worst_pin output 
//                   will be datalogged  for multi-site.  Added mean resistance, 
//                   standard deviation and three-sigma statistical analysis to output 
//                   parameter list.   
//    08-09-02 -HH-  1. Add the option to turn on/off the stat_analysis_output. 
//                   2. Initialize the stat. analysis parameters.
//                   3. Add the EVt_ABS to Global.meas_range when verify the 
//                      invalid result of V1 or V2 meas.
//                   4. Only one limit, either Low_limit or Hi_limit is needed 
//                      for PASS/FAIL result. Unspecified Lo_limit will be default to 0Ohm.
//                      Unspecified Hi_limit will be default to 100Ohms.
//    09-16-02 -HH-  Turn off datalog to dataviewer when STDF dataloging is used.
//    06-20-03 -HH-  Add the Filename argument to the analysis section to allow sending 
//                   outputs to a file.                
//                   Change the ClampLo level on the level function to accomodate the 
//                   different level on VX4: from -3.0V to -2.5V                       
//    12-16-03 -HH-  Add multisite to Worst_pin_max_arg and Worst_pin_min_arg.
//    12-16-03 -HH-  Updated comments.
//    03-10-03 -MD-  Mahesh's VX4 updates added        
//    03-29-04 -DO-  Make Globals actually global to avoid R6 compiler in-line warning
//    04-01-04 -DO-  Change loop variable decs to maintain R6 / pre-R6 compatibility
//    04-02-04 -DO-  More compatibility work 
//    04-04-04 -DO-  More work on compatibility  
//    04-23-04 -MD-  Update to add Max_allowed_current argument 
//    05-21-04 -HH-  Add Dlog enums argument to print to dataviewer independent from 
//                   the dataloging of EVC_Runtime. 
//                   Add Post_process_expression arg. 
//    04-06-05 -HH-  Enable the dataviewer printout when STDF dataloging is used. 
//                   The dataviewer printout on/off can be controlled by the Dlog enum. 
//    06-15-05 -HH-  Add the support for FX1 tester. 
//    07-08-05 -HH-  Add TWDPLCRESData function.       
//                   By default TWDatalog argument = FALSE, no testware data will be sent.
//                   If TWDatalog argument = TRUE, send the following data to testware:   
//                   1.'CR'_<test column #>_<pin name> & per pin measurement.         
//                   2.'CRESMAX'_<test column #> & column's CRESMAX value.        
//                   3.'CRESMIN'_<test column #> & column's CRESMIN value.        
//                   4.'CRESAVG'_<test column #> & column's CRESAVG value.        
//                   5.'CRESSTDDEV'_<test column #> & column's CRESSTDDEV value.     
//    08-10-05 -HH-  1.  Adding TIPI request:
//                   TICREStest will read TIGlobal variable "TIScreenPrint" state 
//                   to determine whether to turn TICREStest output to the dataviewer 
//                   ON/OFF.  The state of the TIScreenPrint variable can be changed 
//                   from "TRUE" to "FALSE" or vice versa by the tpfusion Production 
//                   menu with the option "P" or from the spectool.  TICREStest will 
//                   no longer uses Dlog argument to control the Dataviewer printout. 
//                   a. Since TIScreenPrint variable can only have either TRUE or FALSE, 
//                      there is only 2 options: 
//                      - If TIScreenPrint is TRUE, all data (PASS and FAIL) will be 
//                        sent to Dataviewer. 
//                      - If TIScreenPrint is FALSE, no data will be sent to Dataviewer. 
//                   b. To avoid breaking the existing test programs which uses the 
//                      Dlog argument to control the Dataviewer printout, the Dlog 
//                      argument will remain in the standard TICREStest just as a place holder. 
//                   c.  For new Jazz generated test program: 
//                      - Jazz will no need to print out the Dlog expression in the 
//                        TICREStest test object. 
//                   
//                   2.  Adding ASIC request:
//                   TICREStest will send per-pin-measurement and composite data 
//                   (CRESMIN, CRESMAX, CRESAVG, CRESSTDDEV) to testware bases on 
//                   the TWDatalog argument.TICREStest will read the test program 
//                   Global variable "CRESInstance", PPID from the AdapterBoard, 
//                   and PinName to create the per pin testware variable name. 
//                   a. TWDatalog argument will have 3 options: 
//                      - OFF: no testware send
//                      - ON : send data to testware in the following standard 
//                        naming convention: 
//                        CR_<CRESInstance>_<test object column #>_<Pin Name> 
//                        CRESMIN_<CRESInstance>_<test object column #> 
//                        CRESMAX_<CRESInstance>_<test object column #> 
//                        CRESAVG_<CRESInstance>_<test object column #> 
//                        CRESSTDDEV_<CRESInstance>_<test object column #> 
//                      - ON_with_PPID: send data to testware in the following 
//                        naming convention: 
//                        CR_<CRESInstance>_<test object column #>_<PPID>_<Pin Name> 
//                        CRESMIN_<CRESInstance>_<test object column #> 
//                        CRESMAX_<CRESInstance>_<test object column #> 
//                        CRESAVG_<CRESInstance>_<test object column #> 
//                        CRESSTDDEV_<CRESInstance>_<test object column #> 
//                   b. CRESInstance will be defaulted to string "0". 
//                      - For existing test programs that do not have Global variable 
//                        "CRESInstance", the testware variable will use string "0" 
//                        for CRESInstance field. 
//                      - With test program with CRESInstance value is blank, 
//                        TICREStest will use "0" for CRESInstance field. 
//                   c. Jazz needs to add variable "CRESInstance" in the Global spec 
//                      and mask the spec accordingly with the Instance string  for 
//                      each TICREStest occurence. 
//                   
//                   3.  SPARC request:
//                   TICREStest will add an argument "RelayPinControl".  This argument 
//                   will be mainly used by SPARC group.  SPARC uses relays to connect 2 
//                   device pins to the same PEC.  The pin names for these 2 pins will 
//                   be seperated by 2 underscores "__",  for example, Pin1__Pin2.  
//                   When Relay A is ON,  testware variable will use Pin1.  When Relay B 
//                   is ON, testware variable will use Pin2. 
//                   a. There are 3 options in RelayPinControl argument: 
//                      - NonRelay: non-SPARC / TI standard 
//                      - RelayA  : Relay A is ON 
//                      - RelayB  : Relay B is ON 
//                   b.  TICREStest will default this argument to "NonRelay" option. 
//                   c.  Jazz needs to add the RelayPinControl argument and default 
//                       this argument to "NonRelay" option in the TICREStest test 
//                       object for non-SPARC test programs. 
//    08-12-05 -HH-  Add the default return string "0" when CRESInstance is not 
//                   specified.
//    08-17-05 -HH-  Update ReadGlobSpec to handle the undefined CRESInstance variable. 
//    09-02-05 -HH-  Update to prevent a fail when CRES low limit is left blank.  
//                   Enhance low and high limit handling for multi-site. 
//    09-26-05 -HH-  Change Forced current arguments to single site type instead of
//                   multi-site. This change is needed as a workaround since there is 
//                   a bug in EVt_ABS is unable to take the absolute of the negative 
//                   current which resulted in the negative current is not allowed 
//                   error message.  This change requires forced current for all sites 
//                   to have the same values. 
//    09-27-05 -HH-  Change include TWPDLexterns.cxx to TWPDLexterns.hxx.
//    10-14-05 -HH-  Update PPMU sections: use voltage_ppmu to force -2.5V; 
//                   use current_ppmu to set ppmu to 0uA; set IOL of programmable 
//                   load to 0uA; use IOH of programmable load to force current.
//                   These changes were made to prevent the bogus/small voltage
//                   measurements from the ppmu.
//    11-21-05 -HH-  Comment out -2.5V voltage_ppmu force on the 2nd voltage meas. 
//    08-29-06 -HH-  Update ReadGlobSpec for Linux. 
//    09-11-06 -HH-  Redefine Globals.meas_range to Max_expected_voltage if this input
//                   is specified; else default Globals.meas_range to 2V.
//                   Apply negative Force current on all PPMU, PMU & Load instruments.
//    01-18-07 -HH-  Update the check for Analysis_pins.
//    04-03-09 mdua  Update to support FX2 and remove the tester dependent statements.
//    08-10-09 mdua  Change VREF value for levels func. call for DNT, VX500 and VX4 from
//                   GetMinConstraint((reg_names)EVp_VREF back to -2.5V.
//################################################################################



#include "TICREStest.hxx"
#include "TICREStest.mid"
#include <math.h>
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

#define BUFFER_DATA_SIZE 1024
#define BUFSIZE  256

//######## Globals:
class ev_RM_Context : public ev_TM_LocalContext {
public:
    boolean     using_PMU;
    int Averages;
    tr_float_t  I1, I2, meas_range, meas_delay, max_I, max_V, min_V, min_V_clamp, max_V_clamp;
    evc_Pgid    LastPgid, setup_FI_load_pins, setup_FI_ppmu_pins, setup_MV_ppmu_pins, setup_FI_cpmu_pins, setup_MV_cpmu_pins;
    evc_PecResourceGroups  FIMV_groups;
    void Resolve_FIMV_pins(evc_Pgid& pins);
    ev_RM_Context();
    ~ev_RM_Context();
};
ev_RM_Context::ev_RM_Context() : ev_TM_LocalContext(),  I1(0.0), I2(0.0), meas_range(0.0), meas_delay(0.0),max_I(TR_NO_FLOAT),max_V(TR_NO_FLOAT),min_V(TR_NO_FLOAT), min_V_clamp(TR_NO_FLOAT), max_V_clamp(TR_NO_FLOAT),LastPgid(),
setup_FI_load_pins(), setup_FI_ppmu_pins(), setup_MV_ppmu_pins(), setup_FI_cpmu_pins(), setup_MV_cpmu_pins(), FIMV_groups(), Averages(5),using_PMU(FALSE){ };

ev_RM_Context::~ev_RM_Context() { };


void ev_RM_Context::Resolve_FIMV_pins(evc_Pgid& pins) {
   if (pins != LastPgid) {
       get_FIMV_pins(FIMV_groups, pins, max_I, max_V, min_V, min_V_clamp, max_V_clamp);
       if ( ev_ts->TesterHWConfig.tester_config.valid_baseline_for_ppmu_fi  && evC_TesterType == EVX_VX4
            && FIMV_groups.getF_PPMU().Valid() && FIMV_groups.getM_PPMU().Valid() && !FIMV_groups.getF_Load().Valid() 
	    && max_I != TR_NO_FLOAT && max_I >= evc_RunTime::GetMinConstraint((reg_names)EVp_IOH, pins) 
	    && max_I <= evc_RunTime::GetMaxConstraint((reg_names)EVp_IOL, pins)   && EVt_ABS(max_I) >= 100.0e-6 ) {      
	    ////override to use loads if PPMU was used for legacy behavior
               evc_Pgid fppmu = FIMV_groups.getF_PPMU();
               FIMV_groups.setF_Load(fppmu);
               evc_Pgid temp1;
               FIMV_groups.setF_PPMU(temp1);

       }
       else if (evC_TesterType == EVX_VX4 && FIMV_groups.getF_CPMU().Valid() && FIMV_groups.getM_CPMU().Valid() 
            && !FIMV_groups.getF_Load().Valid() && !FIMV_groups.getM_PPMU().Valid() 
	    && max_I != TR_NO_FLOAT && max_I >= evc_RunTime::GetMinConstraint((reg_names)EVp_IOH, pins) 
	    && max_I <= evc_RunTime::GetMaxConstraint((reg_names)EVp_IOL, pins)   && EVt_ABS(max_I) >= 100.0e-6 ) {      
	    ////override to use loads if CPMU was used for legacy behavior
		evc_Pgid fcpmu = FIMV_groups.getF_CPMU();
                FIMV_groups.setF_Load(fcpmu);
		evc_Pgid mcpmu = FIMV_groups.getM_CPMU();
                FIMV_groups.setM_PPMU(mcpmu);
		evc_Pgid temp1;
        	evc_Pgid temp2;
                FIMV_groups.setF_CPMU(temp1);
		FIMV_groups.setM_CPMU(temp2);

       }   
       if (!LastPgid.Valid()) {
           setup_FI_load_pins = FIMV_groups.getF_Load(); // Cache this column's LOAD setup pins.
           setup_FI_ppmu_pins = FIMV_groups.getF_PPMU(); // Cache this column's PPMU setup pins.
           setup_FI_cpmu_pins = FIMV_groups.getF_CPMU(); // Cache this column's PMU setup pins.
           setup_MV_ppmu_pins = FIMV_groups.getM_PPMU(); // Cache this column's PPMU setup pins.
           setup_MV_cpmu_pins = FIMV_groups.getM_CPMU(); // Cache this column's PMU setup pins.
       }
        LastPgid = pins;
   }
}


//##################################cprintf##################################
//#                                                                         #
//#  This function outputs the results to dataviewer and also logs to file  #
//#  if it exists.                                                          #
//#                                                                         #
//###########################################################################

static void cprintf( FILE* out_file, const char* format, ... ) {

   va_list arg_pointer;
   char    buffer[BUFFER_DATA_SIZE];
   // Get the variable argument list and send it off to sprintf to create our output line.
   va_start( arg_pointer, format );
   vsprintf( buffer, format, arg_pointer );
   va_end( arg_pointer );
   if( out_file != ( FILE* )NULL ) {
     fprintf( out_file, buffer );
     fflush( out_file );
   }

} //End of cprintf 

//############################EVt_open_out_file##############################
//#                                                                         #
//#  This function opens the output file in absolute/relative path entered  #
//#  by user. Creates backup of the earlier log file if existed.            #
//#                                                                         #
//###########################################################################

static FILE* EVt_open_out_file( const char* Filename, const char* file, const int line ) {

   FILE* log_file = ( FILE * )NULL;
   char  pathname [BUFFER_DATA_SIZE] = "";
   if( Filename[0] == '/' ) { //Absolute path
     if( Filename[strlen( Filename ) - 1] == '/' ) { // Absolute Path only
       sprintf( EVt_msg, "File name(%s) is not complete.\n It is required to log results", Filename );
       EVm_error( EVt_msg,__FILE__, __LINE__ );
       return( NULL );
     }
     else
       ( void )sprintf( pathname, "%s", Filename );
   }
   else { //relative path
     char dir[BUFFER_DATA_SIZE] = "";
     strcpy( dir, EV_CURTP->GetDir() );
     int ii;
     for( ii = strlen( dir ); ii > 0; ii-- )
       if( dir[ii] == '/' )
	 break;
     dir[ii + 1] = '\0'; // Remove file name
     if ( Filename[strlen( Filename ) - 1] == '/' ) { // Relative Path only
        sprintf( EVt_msg, "File name(%s) is not complete.\n It is required to log results",Filename );
        EVm_error( EVt_msg,__FILE__, __LINE__ );
        return( NULL );
     }
     else  // Relative Path and file name
      ( void )sprintf( pathname, "%s%s", dir, Filename );
   }
   if( ( log_file = fopen( pathname, "a+" ) ) == ( FILE* )NULL ) {  // Open file in append mode
     ( void )sprintf( EVt_msg, "Unable to open log file '%s'.", EV_NS( pathname ) );
     EVm_error( EVt_msg, file, line );
     return( NULL );
   }
   return( log_file );

} // End of EVt_open_out_file

//######################################################################### 
//#                                                                       #
//#  This Function sends CRES values to testware.                         #
//#                                                                       #
//#########################################################################

boolean TWPDLCRESData( char* name, EV_Float value, const char* units, ev_SiteNumber site ) {
  int rowindexoffset = (int) lastTWDataType;       

  evc_Log ControlLog (TWPDLControlName, TRUE);   
  TWPDLControlData = &ControlLog;

  evc_Log Log (TWPDLRecordName, TRUE);	         
  TWPDLData = &Log;

  if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue)                      
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) {   
      return LogData(TWPDLData, name, value, TWMinimumData, units, site);
    }

  return FALSE;

} 

//######################################################################### 
//#                                                                       #
//#  This Function reads value from specs                                 #
//#                                                                       #
//#########################################################################

static int ReadGlobSpec(const char * Flag, char * OutputStr ) {
   char ExprToRecieve[BUFSIZE];
   double result = 0.0;
   if (!TR_SymbolExists(Flag)) {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }   
   else if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       if( strcmp(ExprToRecieve, "???") == 0 || strcmp(ExprToRecieve, "") == 0 )
          strcpy(OutputStr, "0");
       else
          strcpy(OutputStr, ExprToRecieve);
       return (int)result;
   }
   else {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }
}

//########################################################### TICREStest_meas
//#                                                                       #
//#  Function to be invoked by characterization routine.                  #
//#                                                                       #
//#########################################################################

static const ev_multi_float TICREStest_meas(evc_Pgid&  Test_pins) {

  ev_SiteIterator  EVs_ActiveIter(&EVs_ACTIVE_SITES);
  ev_SiteInfo      present_sites = EV_CURTP->GetActiveSites();
  ev_multi_float   total_measurement = (ev_multi_float)TR_NO_FLOAT, measurement;
  ev_RM_Context*   Globals = (ev_RM_Context*) EVt_TM_LocalContext();

  if (EVt_CONNECTED_TO_TESTER) {

    Globals->Resolve_FIMV_pins(Test_pins);
    evc_Pgid FI_load_pins = Globals->FIMV_groups.getF_Load();
    evc_Pgid FI_ppmu_pins = Globals->FIMV_groups.getF_PPMU();
    evc_Pgid FI_cpmu_pins = Globals->FIMV_groups.getF_CPMU();
    evc_Pgid MV_ppmu_pins = Globals->FIMV_groups.getM_PPMU();
    evc_Pgid MV_cpmu_pins = Globals->FIMV_groups.getM_CPMU();
   if (FI_load_pins.Valid() && MV_ppmu_pins.Valid()) {
        levels(FI_load_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,0.0,0.0,
	       EVt_NEG_ABS(Globals->I1), EVt_NEG_ABS(Globals->I1), 
               evC_TesterType <= EVX_VX4 ? -2.5 : evc_RunTime::GetMinConstraint((reg_names)EVp_VREF, FI_load_pins), 
	       evc_RunTime::GetMinConstraint((reg_names)EVp_TCLO, FI_load_pins), 
	       evc_RunTime::GetMaxConstraint((reg_names)EVp_TCHI, FI_load_pins), "I1_setup", __FILE__, __LINE__);
        measurement = measure_voltage_ppmu(MV_ppmu_pins, Globals->meas_range, 
                                           Globals->Averages, Globals->meas_delay, 
                                           "TICREStest_meas1", __FILE__, __LINE__);

        ev_SiteNumber EVs_site;
        for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next() )
              total_measurement[EVs_site] = measurement[EVs_site];
        levels(FI_load_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,0.0,0.0,
               EVt_NEG_ABS(Globals->I2), EVt_NEG_ABS(Globals->I2), 
               evC_TesterType <= EVX_VX4 ? -2.5 : evc_RunTime::GetMinConstraint((reg_names)EVp_VREF, FI_load_pins), 
	       evc_RunTime::GetMinConstraint((reg_names)EVp_TCLO, FI_load_pins), 
	       evc_RunTime::GetMaxConstraint((reg_names)EVp_TCHI, FI_load_pins), "I2_setup", __FILE__, __LINE__);
        measurement = measure_voltage_ppmu(MV_ppmu_pins, Globals->meas_range, 
                                           Globals->Averages, Globals->meas_delay, 
                                           "TICREStest_meas2", __FILE__, __LINE__);
        for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next())
              total_measurement[EVs_site] = (EVt_ABS(measurement[EVs_site]) - EVt_ABS(total_measurement[EVs_site])) 
                                                   / (EVt_ABS(Globals->I2) - EVt_ABS(Globals->I1));
   }
   if (FI_ppmu_pins.Valid() && MV_ppmu_pins.Valid() ) {
        disconnect_pins(FI_ppmu_pins, DCL,0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
        current_ppmu(FI_ppmu_pins, EVt_NEG_ABS(Globals->I1),EVt_NEG_ABS(Globals->I1), 
                                 EVt_NEG_ABS(Globals->meas_range), EVt_ABS(Globals->meas_range), 
                                 APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);
        	       
        measurement = measure_voltage_ppmu(MV_ppmu_pins, Globals->meas_range, 
                                           Globals->Averages, Globals->meas_delay, 
                                           "TICREStest_meas1", __FILE__, __LINE__);

        ev_SiteNumber EVs_site;
        for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next() )
              total_measurement[EVs_site] = measurement[EVs_site];
	disconnect_pins(FI_ppmu_pins, DCL,0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
        current_ppmu( FI_ppmu_pins, EVt_NEG_ABS(Globals->I2),EVt_NEG_ABS(Globals->I2), 
                                 EVt_NEG_ABS(Globals->meas_range), EVt_ABS(Globals->meas_range), 
                                 APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);

        measurement = measure_voltage_ppmu(MV_ppmu_pins, Globals->meas_range, 
                                           Globals->Averages, Globals->meas_delay, 
                                           "TICREStest_meas2", __FILE__, __LINE__);
        for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next())
              total_measurement[EVs_site] = (EVt_ABS(measurement[EVs_site]) - EVt_ABS(total_measurement[EVs_site])) 
                                                   / (EVt_ABS(Globals->I2) - EVt_ABS(Globals->I1)) ;
   }
   if (FI_cpmu_pins.Valid() && MV_cpmu_pins.Valid()) {
        ev_SiteNumber EVs_site;
        for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
          set_active_sites(EVs_site, __FILE__, __LINE__, "TICREStest_setup");
          disconnect_pins(FI_cpmu_pins , DCL, 0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
	  
          current_pmu(FI_cpmu_pins, EVt_NEG_ABS(Globals->I1), EVt_NEG_ABS(Globals->I1), Globals->meas_range, 
                      EVt_NEG_ABS(Globals->meas_range), EVt_ABS(Globals->meas_range), 
                      APPLY, 500e-6, "TICREStest_setup", __FILE__, __LINE__);
          measurement[EVs_site] = measure_voltage_pmu(MV_cpmu_pins, Globals->meas_range, Globals->Averages, 
                                                      Globals->meas_delay, RSEQ_SWAP_FROM, 
                                                      "TICREStest_meas1", __FILE__, __LINE__);
          total_measurement[EVs_site] = measurement[EVs_site];
          current_pmu(FI_cpmu_pins, (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, 
                      TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 0e-6, "TICREStest_setup", __FILE__, __LINE__);
          		      
        }
        for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
          set_active_sites(EVs_site, __FILE__, __LINE__, "TICREStest_setup");
          disconnect_pins(FI_cpmu_pins, DCL, 0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
	  
          current_pmu(FI_cpmu_pins, EVt_NEG_ABS(Globals->I2), EVt_NEG_ABS(Globals->I2), Globals->meas_range, 
                      EVt_NEG_ABS(Globals->meas_range), EVt_ABS(Globals->meas_range), 
                      APPLY, 500e-6, "TICREStest_setup", __FILE__, __LINE__);
          measurement[EVs_site] = measure_voltage_pmu(MV_cpmu_pins, Globals->meas_range, Globals->Averages, 
                                                      Globals->meas_delay, RSEQ_SWAP_FROM, 
                                                      "TICREStest_meas2", __FILE__, __LINE__);
          current_pmu(FI_cpmu_pins, (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, 
                      TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 0e-6, 
                      "TICREStest_setup", __FILE__, __LINE__);		      
	      
        } 
        for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next())
          total_measurement[EVs_site] = (EVt_ABS(measurement[EVs_site]) - EVt_ABS(total_measurement[EVs_site])) 
                                               / (EVt_ABS(Globals->I2) - EVt_ABS(Globals->I1));
   }
   set_active_sites(present_sites, __FILE__, __LINE__, "TICREStest_reset");
  }
  else total_measurement = EVt_simulated_user_result;
  //----- Return measurement:
  return(total_measurement);

}  // End of TICREStest_meas

//########################################################### TICREStest_char
//#                                                                       #
//#  Acquire actual measurement.                                          #
//#                                                                       #
//#########################################################################

static const float TICREStest_char(evc_Pgid&  char_test_pins) {

  ev_multi_float measurement = TICREStest_meas(char_test_pins);
  ev_SiteIterator EVs_Iter(&EVs_ACTIVE_SITES);
  return(measurement[EVs_Iter.Start()]);

}  // End of TICREStest_char
    
//################################################################# Execute
//#                                                                       #
//#  This is the actual main TestMethod function, where execution starts  #
//#                                                                       #
//#########################################################################
#define column Globals.Column
  
ev_multi_int32 TICREStest::Execute() {

  Region_Timer rt("TICREStest::Execute", __FILE__, __LINE__, 0);
  TICREStest_ARGUMENT_ARRAYS;
  #pragma disable_warn
  ev_RM_Context Globals;
  #pragma enable_warn
  ev_multi_int32  TM_result = PASS;

  //############## Run common initialization routines:
  ev_SiteIterator  EVs_ActiveIter(&EVs_ACTIVE_SITES);
  ev_SiteNumber    active_site= EVs_ActiveIter.Start();

  for (column = 0; column < number_of_columns; column++) {
     //Initialize output arrays   
     min_resistance_arg[column] = TR_NO_FLOAT;
     max_resistance_arg[column] =  TR_NO_FLOAT;
     Mean_Resistance_arg[column] =  TR_NO_FLOAT;
     Standard_Deviation_arg[column] =  TR_NO_FLOAT;
     Three_Sigma_High_arg[column] =  TR_NO_FLOAT;
     Three_Sigma_Low_arg[column] =  TR_NO_FLOAT;
     Worst_pin_max_arg[column] = TR_NULL_PIN;
     Worst_pin_min_arg[column] = TR_NULL_PIN;
  }  
  EV_TMData ColIter((evm_BaseTestMethod*)this, number_of_columns, Test_enable_arg, Test_pins_arg, NULL,
            Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
            TM_RESISTANCE, "TICREStest", __FILE__, __LINE__, Test_result_arg, &TM_result,EV_TestAndDut);
 
//############## Execute the loop through each column...

   for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
     Region_Timer rt1("TICREStest::Execute -- Column Loop", __FILE__, __LINE__, 0);
     FILE* out_file;
     if( Filename_arg[column].isEmpty() == 0 )
        out_file = EVt_open_out_file( Filename_arg[column], __FILE__, __LINE__ ); // output file for log
     else
        out_file = NULL;

    
     if (Stat_Analysis_Output_arg[column] == TR_NO_INT) {
	    Stat_Analysis_Output_arg[column] = TRUE; // By default standard devion, mean and Three sigma are calculated
     }
     
    
     //############## Perform test...
     Globals.I1         = Forced_current_1_arg[column];
     Globals.I2         = Forced_current_2_arg[column];
     Globals.meas_range = Max_expected_voltage_arg[column] != TR_NO_FLOAT ? Max_expected_voltage_arg[column] : 2;
     Globals.meas_delay = Measurement_delay_arg[column];
     Globals.Averages   = Measurement_averages_arg[column];
     Globals.max_I = EVt_NEG_ABS(Forced_current_2_arg[column]); //maximum force current
     Globals.min_V = EVt_NEG_ABS(Globals.meas_range);
     Globals.max_V = EVt_ABS(Globals.meas_range);
     Globals.min_V_clamp = EVt_NEG_ABS(Globals.meas_range);
     Globals.max_V_clamp = EVt_ABS(Globals.meas_range);
     Globals.LastPgid = evc_Pgid(); // Initialize setup pins cache flag.
     
     Globals.Resolve_FIMV_pins(Test_pins_arg[Globals.Column]); 
     
     char resource[15] = "";


     //----- Change return result, if in simulator:
     if (!EVt_CONNECTED_TO_TESTER)
          EVt_simulated_user_result = (Simulator_measurement_arg[column] == TR_NO_FLOAT)
                                       ? 0.0 : Simulator_measurement_arg[column];
     
     //----- Setup levels, if requested:
     if (Test_enable_arg[column] != FLOW_ONLY && Levels_setup_arg[column] != NULL)
         ev_RunTime.ExecuteColumnSetup (column, Levels_setup_arg[column]);

     char OutStr[BUFSIZE] = "";
     char CRESInstance[BUFSIZE] = "";
     boolean TIScreenPrint = ReadGlobSpec("TIScreenPrint", OutStr); 
     ReadGlobSpec("CRESInstance", OutStr); 
     strcpy(CRESInstance, OutStr); 
     
     //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
     ev_multi_int32  MF_result;
     TM_result = PASS;  // Initialize variable
     if (Test_enable_arg[column] == DEFAULT_EXECUTION
	 || Test_enable_arg[column] == ON_FAIL_ONLY_EXECUTION
	 || Test_enable_arg[column] == UNCONDITIONAL_EXECUTION
	 || Test_enable_arg[column] == FLOW_AFTER_PRESET
	 || Test_enable_arg[column] == FLOW_ONLY)

	 TM_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
     //----- Turn drivers ON (ANRZ), and loads to NORM (the Load sources the current, so keep the termination circuit on the pin when the driver turns off):

     if (Globals.setup_FI_load_pins.Valid()) {
     	 if (evC_TesterType == EVX_FX1) { // Separate Driver setup from Load setup -- see ERT126997.
             pin_mode(Globals.setup_FI_load_pins, EV_DRIVER_NC, EV_STROBE_NORM, NO_TERMINATION, "TICREStest_setup", __FILE__, __LINE__);
             pin_mode(Globals.setup_FI_load_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, PM_NC, "TICREStest_setup", __FILE__, __LINE__);
         }
         else
             pin_mode(Globals.setup_FI_load_pins, EV_DRIVER_ANRZ, EV_STROBE_NORM, NO_TERMINATION, "TICREStest_setup", __FILE__, __LINE__);
     }
//----- Turn drivers ON (ANRZ), and loads to OFF (the PPMU/PMU sources the current, so keep the termination circuit off the pin when the driver turns off):
     if (Globals.setup_FI_ppmu_pins.Valid()) {
     	 if (evC_TesterType == EVX_FX1) { // Separate Driver setup from Load setup -- see ERT126997.
	     pin_mode(Globals.setup_FI_ppmu_pins, EV_DRIVER_NC, EV_STROBE_NORM, LOAD_OFF_PIN, "TICREStest_setup", __FILE__, __LINE__);
	     pin_mode(Globals.setup_FI_ppmu_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, PM_NC, "TICREStest_setup", __FILE__, __LINE__);
     	 }
     	 else
	     pin_mode(Globals.setup_FI_ppmu_pins, EV_DRIVER_ANRZ, EV_STROBE_NORM, LOAD_OFF_PIN, "TICREStest_setup", __FILE__, __LINE__);
     }
     if (Globals.setup_FI_cpmu_pins.Valid()) {
     	 if (evC_TesterType == EVX_FX1) { // Separate Driver setup from Load setup -- see ERT126997.
	     pin_mode(Globals.setup_FI_cpmu_pins, EV_DRIVER_NC, EV_STROBE_NORM, LOAD_OFF_PIN, "TICREStest_setup", __FILE__, __LINE__);
	     pin_mode(Globals.setup_FI_cpmu_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, PM_NC, "TICREStest_setup", __FILE__, __LINE__);
     	 }
     	 else
	     pin_mode(Globals.setup_FI_cpmu_pins, EV_DRIVER_ANRZ, EV_STROBE_NORM, LOAD_OFF_PIN, "TICREStest_setup", __FILE__, __LINE__);
     }

     set_pins(Test_pins_arg[column], LS_OFF, "Loads_setup", __FILE__, __LINE__);
     
     //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
     if (Test_enable_arg[column] == FLOW_AFTER_SETUP) {
	    MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
	    EVs_UPDATE_TM_RESULT(MF_result);
     }
     
     //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& START ACTUAL TEST:
     if (Test_enable_arg[column] != FLOW_ONLY) {
	    ev_multi_float first_meas[1024];
	    ev_multi_float measurement[1024];
	    ev_multi_float mean_resistance = 0.0;
	    ev_multi_float sum_resistance = 0.0;
	    ev_multi_float sum_resistance_squares = 0.0;
	    ev_multi_float count = 0.0;
	    ev_SiteInfo present_sites = EV_CURTP->GetActiveSites();
            if (Max_allowed_current_arg[column] == TR_NO_FLOAT) { // if Max_allowed_current is blank do serial measurements
               if (Globals.setup_FI_ppmu_pins.Valid()) {  //use PPMU only
	          strcpy(resource,"PPMU");
		  Globals.using_PMU = FALSE;
	          disconnect_pins(Globals.setup_FI_ppmu_pins, DCL,0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
                  for (int pin_counter = 0; ; pin_counter++) { 
                    evc_Pgid    Pin_test = EVt_next_pin(Globals.setup_FI_ppmu_pins, pin_counter);
                    if (!Pin_test.Valid())
                         break;  // End of pin group
                    current_ppmu(Pin_test, EVt_NEG_ABS(Forced_current_1_arg[column]),
                                 EVt_NEG_ABS(Forced_current_1_arg[column]), 
                                 EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                 APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);
                    (void)test_voltage_ppmu(Pin_test, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                            -2.0, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_DONT_CARE, 
                                            column * 10000 + 1, __FILE__, __LINE__);
                    EVe_BaseEtic::ResultFloat(Pin_test, first_meas[pin_counter]);
                    current_ppmu(Pin_test,(ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, 
                                 TR_NO_FLOAT, REMOVE, 0e-6, "TICREStest_PPMU_reset", __FILE__, __LINE__);
                    if ((Globals.setup_FI_ppmu_pins).IsPin())
                       break;  // Single pin group
                  } // End of for (pin_counter = 0; ... loop
               }
               else if (Globals.setup_FI_load_pins.Valid()){ //Use Loads and PPMU
	          strcpy(resource,"Loads");
		  Globals.using_PMU = FALSE;		  
                  for (int pin_counter = 0; ; pin_counter++) {
                       evc_Pgid    Pin_test = EVt_next_pin(Globals.setup_FI_load_pins, pin_counter);
                       if (!Pin_test.Valid())
                            break;  // End of pin group
                       voltage_ppmu(Pin_test, -2.5, TR_NO_FLOAT, APPLY, 500e-6, "TICREStest_PPMU_voltage_setup", __FILE__, __LINE__);

                       current_ppmu(Pin_test, 0e-6,TR_NO_FLOAT, 
                               TR_NO_FLOAT, TR_NO_FLOAT, 
                               APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);

                       levels(Pin_test, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                              0.0, 0.0, 
                              EVt_NEG_ABS(Globals.I1), EVt_NEG_ABS(Globals.I1), 
                              evC_TesterType <= EVX_VX4 ? -2.5 : evc_RunTime::GetMinConstraint((reg_names)EVp_VREF, Pin_test), 
	                      evc_RunTime::GetMinConstraint((reg_names)EVp_TCLO, Pin_test), 
	                      evc_RunTime::GetMaxConstraint((reg_names)EVp_TCHI, Pin_test), "I1_setup", __FILE__, __LINE__);
                       (void)test_voltage_ppmu(Pin_test, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                               -2.0, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_DONT_CARE, 
                                               column * 10000 + 1, __FILE__, __LINE__);
                       EVe_BaseEtic::ResultFloat(Pin_test, first_meas[pin_counter]);
                       levels(Pin_test, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                              0.0, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                              TR_NO_FLOAT, "I1_setup", __FILE__, __LINE__);
                       current_ppmu(Pin_test,(ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, 
                                 TR_NO_FLOAT, REMOVE, 0e-6, "TICREStest_PPMU_reset", __FILE__, __LINE__);

                       if ((Globals.setup_FI_load_pins).IsPin())
		                  break;  // Single pin group
                  } // End of for (pin_counter = 0; ... loop
               }
            }
            else if(Max_allowed_current_arg[column] != TR_NO_FLOAT) { // if Max_allowed_current is not blank do parallel measurements
               if (Globals.setup_FI_ppmu_pins.Valid() && Globals.setup_MV_ppmu_pins.Valid() ) {//Use PPMU only
	          strcpy(resource,"PPMU");
	          Globals.using_PMU = FALSE;
                  disconnect_pins(Globals.setup_FI_ppmu_pins, DCL,0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
                  current_ppmu(Globals.setup_FI_ppmu_pins, EVt_NEG_ABS(Forced_current_1_arg[column]),
                                 EVt_NEG_ABS(Forced_current_1_arg[column]), 
                                 EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                 APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);
		 (void)test_voltage_ppmu(Globals.setup_MV_ppmu_pins, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                       -2.0, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_DONT_CARE, 
                                       column * 10000 + 1, __FILE__, __LINE__);
                 for (int pin_counter = 0; ; pin_counter++) { // Save values
                   evc_Pgid    Pin_test = EVt_next_pin(Globals.setup_MV_ppmu_pins, pin_counter);
                   if (!Pin_test.Valid())
                      break;  // End of pin group
                   EVe_BaseEtic::ResultFloat(Pin_test, first_meas[pin_counter]);
                  //----- Terminate loop if single pin or fail:
                   if ((Globals.setup_MV_ppmu_pins).IsPin())
                      break;  // Single pin group
                 } // End of for (pin_counter = 0; ... loop
                 current_ppmu(Globals.setup_FI_ppmu_pins,(ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                               REMOVE, 0e-6, "TICREStest_PPMU_reset", __FILE__, __LINE__);
               }
               else if (Globals.setup_FI_load_pins.Valid() && Globals.setup_MV_ppmu_pins.Valid()){ //Use loads and PPMU 
	          strcpy(resource,"Loads");
                  Globals.using_PMU = FALSE;
                  voltage_ppmu(Globals.setup_FI_load_pins, -2.5, TR_NO_FLOAT, APPLY, 500e-6, "TICREStest_PPMU_voltage_setup", __FILE__, __LINE__);

                  current_ppmu(Globals.setup_FI_load_pins, 0e-6,TR_NO_FLOAT, 
                               TR_NO_FLOAT, TR_NO_FLOAT, 
                               APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);

                  levels(Globals.setup_FI_load_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                         0.0, 0.0, 
                         EVt_NEG_ABS(Globals.I1), EVt_NEG_ABS(Globals.I1), 
                         evC_TesterType <= EVX_VX4 ? -2.5 : evc_RunTime::GetMinConstraint((reg_names)EVp_VREF, Globals.setup_FI_load_pins), 
	                 evc_RunTime::GetMinConstraint((reg_names)EVp_TCLO, Globals.setup_FI_load_pins), 
	                 evc_RunTime::GetMaxConstraint((reg_names)EVp_TCHI, Globals.setup_FI_load_pins), "I1_setup", __FILE__, __LINE__); 
               
               (void)test_voltage_ppmu(Globals.setup_MV_ppmu_pins, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                       -2.0, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_DONT_CARE, 
                                       column * 10000 + 1, __FILE__, __LINE__);
               for (int pin_counter = 0; ; pin_counter++) { // Save values
                  evc_Pgid    Pin_test = EVt_next_pin(Globals.setup_MV_ppmu_pins, pin_counter);
                  if (!Pin_test.Valid())
                      break;  // End of pin group
                  EVe_BaseEtic::ResultFloat(Pin_test, first_meas[pin_counter]);
                  //----- Terminate loop if single pin or fail:
                  if ((Globals.setup_MV_ppmu_pins).IsPin())
                      break;  // Single pin group
               } // End of for (pin_counter = 0; ... loop
               current_ppmu(Globals.setup_FI_load_pins,(ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                               REMOVE, 0e-6, "TICREStest_PPMU_reset", __FILE__, __LINE__);
              }
	   }			       
           if (Globals.setup_FI_cpmu_pins.Valid() && Globals.setup_MV_cpmu_pins.Valid()) { // Use PMU
	    strcpy(resource,"PMU");
	    Globals.using_PMU = TRUE;
            ev_SiteNumber EVs_site;
            for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
               set_active_sites(EVs_site, __FILE__, __LINE__, "TICREStest_setup");
               disconnect_pins(Globals.setup_FI_cpmu_pins, DCL,0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
               current_pmu(Globals.setup_FI_cpmu_pins, EVt_NEG_ABS(Forced_current_1_arg[column]), EVt_NEG_ABS(Forced_current_1_arg[column]), 
                           Globals.meas_range, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                           APPLY, 500e-6, "TICREStest_setup", __FILE__, __LINE__);
               test_voltage_pmu(Globals.setup_MV_cpmu_pins, EVt_NEG_ABS(Globals.meas_range),EVt_ABS(Globals.meas_range),
                                Globals.meas_range, Globals.Averages,Globals.meas_delay, RSEQ_SWAP_FROM, EV_DONT_CARE, 
                                column * 10000 + 1, __FILE__, __LINE__);
               for (int pin_counter = 0; ; pin_counter++) { // Save values
                  evc_Pgid    Pin_test = EVt_next_pin(Globals.setup_MV_cpmu_pins, pin_counter);
                  if (!Pin_test.Valid())
                      break;  // End of pin group
                  EVe_BaseEtic::ResultFloat(Pin_test, first_meas[pin_counter]);
                  //----- Terminate loop if single pin or fail:
                  if ((Globals.setup_MV_cpmu_pins).IsPin())
                      break;  // Single pin group
               }
               current_pmu(Globals.setup_FI_cpmu_pins, (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, 
                           TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 0e-6, "TICREStest_setup", __FILE__, __LINE__);
            }// End of for (EVs_site...
            //---- Re-activate sites:
	     set_active_sites(present_sites, __FILE__, __LINE__, "TICREStest_reset");
	   }
         
        //----- Breakpoint if used:
	    EVt_breakpoint(BIT_2, "after first voltage measurement", column);
	 
	    //----- Setup second current and measure again: 
            if (Max_allowed_current_arg[column] == TR_NO_FLOAT) {// if Max_allowed_current is blank do serial measurements
               if (Globals.setup_FI_ppmu_pins.Valid()) { //Use PPMU only
	          strcpy(resource,"PPMU");
		  Globals.using_PMU = FALSE;
                  disconnect_pins(Globals.setup_FI_ppmu_pins, DCL,0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
                  for (int pin_counter = 0; ; pin_counter++) { 
                       evc_Pgid    Pin_test = EVt_next_pin(Globals.setup_FI_ppmu_pins, pin_counter);
                       if (!Pin_test.Valid())
                           break;  // End of pin group
                       current_ppmu( Pin_test, EVt_NEG_ABS(Forced_current_2_arg[column]),
                                     EVt_NEG_ABS(Forced_current_2_arg[column]), 
                                     EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                     APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);
                       (void)test_voltage_ppmu(Pin_test, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                               -2.0, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_DONT_CARE, 
                                               column * 10000 + 2, __FILE__, __LINE__);
                       EVe_BaseEtic::ResultFloat(Pin_test, measurement[pin_counter]);
                       current_ppmu( Pin_test, (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                                     REMOVE, 0e-6, "TICREStest_PPMU_reset", __FILE__, __LINE__);
                       if (Globals.setup_FI_ppmu_pins.IsPin())
		                  break;  // Single pin group
                  } // End of for (pin_counter = 0; ... loop
               }
               else if (Globals.setup_FI_load_pins.Valid()){ //Use Loads and PPMU
	          strcpy(resource,"Loads");
		  Globals.using_PMU = FALSE;
                  for (int pin_counter = 0; ; pin_counter++) { 
                       evc_Pgid    Pin_test = EVt_next_pin(Globals.setup_FI_load_pins, pin_counter);
                       if (!Pin_test.Valid())
                          break;  // End of pin group
                       //voltage_ppmu(Pin_test, -2.5, TR_NO_FLOAT, APPLY, 500e-6, "TICREStest_PPMU_voltage_setup", __FILE__, __LINE__);

                       current_ppmu(Pin_test, 0e-6,TR_NO_FLOAT, 
                               TR_NO_FLOAT, TR_NO_FLOAT, 
                               APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);

                       levels(Pin_test, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                              0.0, 0.0, 
                              EVt_NEG_ABS(Globals.I2), EVt_NEG_ABS(Globals.I2), 
                              evC_TesterType <= EVX_VX4 ? -2.5 : evc_RunTime::GetMinConstraint((reg_names)EVp_VREF, Pin_test), 
	                      evc_RunTime::GetMinConstraint((reg_names)EVp_TCLO, Pin_test), 
	                      evc_RunTime::GetMaxConstraint((reg_names)EVp_TCHI, Pin_test), "I2_setup", __FILE__, __LINE__); 
                       (void)test_voltage_ppmu(Pin_test, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                               -2.0, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_DONT_CARE, 
                                               column * 10000 + 2, __FILE__, __LINE__);
                       EVe_BaseEtic::ResultFloat(Pin_test, measurement[pin_counter]);
                       levels(Pin_test, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                              0.0, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                              TR_NO_FLOAT, "I2_setup", __FILE__, __LINE__);
                       current_ppmu( Pin_test, (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                                     REMOVE, 0e-6, "TICREStest_PPMU_reset", __FILE__, __LINE__);

                       if ((Globals.setup_FI_load_pins).IsPin())
                          break;  // Single pin group
                  } // End of for (pin_counter = 0; ... loop
               }
            }
            else if(Max_allowed_current_arg[column] != TR_NO_FLOAT){// if Max_allowed_current is not blank do parallel measurements
               if (Globals.setup_FI_ppmu_pins.Valid() && Globals.setup_MV_ppmu_pins.Valid() ) {//Use PPMU only
	          strcpy(resource,"PPMU");
	          Globals.using_PMU = FALSE;
                  disconnect_pins(Globals.setup_FI_ppmu_pins, DCL,0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
                  current_ppmu( Globals.setup_FI_ppmu_pins, EVt_NEG_ABS(Forced_current_2_arg[column]),
                                 EVt_NEG_ABS(Forced_current_2_arg[column]), 
                                 EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                 APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);
                  (void)test_voltage_ppmu( Globals.setup_MV_ppmu_pins, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                       -2.0, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_DONT_CARE, 
                                       column * 10000 + 2, __FILE__, __LINE__);
                  for (int pin_counter = 0; ; pin_counter++) { // Save values
                     evc_Pgid    Pin_test = EVt_next_pin( Globals.setup_MV_ppmu_pins, pin_counter);
                     if (!Pin_test.Valid())
                       break;  // End of pin group
                     EVe_BaseEtic::ResultFloat(Pin_test, measurement[pin_counter]);
                     //----- Terminate loop if single pin or fail:
                     if ((Globals.setup_MV_ppmu_pins).IsPin())
                       break;  // Single pin group
                  } // End of for (pin_counter = 0; ... loop
                  current_ppmu(  Globals.setup_FI_ppmu_pins, (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                                REMOVE, 0e-6, "TICREStest_PPMU_reset", __FILE__, __LINE__);				 
               }
               else if (Globals.setup_FI_load_pins.Valid() && Globals.setup_MV_ppmu_pins.Valid()){ //Use loads and PPMU 
                  //voltage_ppmu(Test_pins_arg[column], -2.5, TR_NO_FLOAT, APPLY, 500e-6, "TICREStest_PPMU_voltage_setup", __FILE__, __LINE__);
                  strcpy(resource,"Loads");
		  Globals.using_PMU = FALSE;
                  current_ppmu(Globals.setup_FI_load_pins, 0e-6,TR_NO_FLOAT, 
                               TR_NO_FLOAT, TR_NO_FLOAT, 
                               APPLY, 500e-6, "TICREStest_PPMU_setup", __FILE__, __LINE__);

                  levels(Globals.setup_FI_load_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                         0.0, 0.0, 
                         EVt_NEG_ABS(Globals.I2), EVt_NEG_ABS(Globals.I2), 
                         evC_TesterType <= EVX_VX4 ? -2.5 : evc_RunTime::GetMinConstraint((reg_names)EVp_VREF, Globals.setup_FI_load_pins), 
	                 evc_RunTime::GetMinConstraint((reg_names)EVp_TCLO, Globals.setup_FI_load_pins), 
	                 evc_RunTime::GetMaxConstraint((reg_names)EVp_TCHI, Globals.setup_FI_load_pins), "I2_setup", __FILE__, __LINE__); 
               (void)test_voltage_ppmu(Globals.setup_MV_ppmu_pins, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                                       -2.0, Globals.Averages, Measurement_delay_arg[column], RSEQ, EV_DONT_CARE, 
                                       column * 10000 + 2, __FILE__, __LINE__);
               for (int pin_counter = 0; ; pin_counter++) { // Save values
                  evc_Pgid    Pin_test = EVt_next_pin(Globals.setup_MV_ppmu_pins, pin_counter);
                  if (!Pin_test.Valid())
                       break;  // End of pin group
                  EVe_BaseEtic::ResultFloat(Pin_test, measurement[pin_counter]);
                  //----- Terminate loop if single pin or fail:
                  if ((Globals.setup_MV_ppmu_pins).IsPin())
                       break;  // Single pin group
               } // End of for (pin_counter = 0; ... loop
               current_ppmu( Globals.setup_FI_load_pins, (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                                REMOVE, 0e-6, "TICREStest_PPMU_reset", __FILE__, __LINE__);
              }				
            }

           if (Globals.setup_FI_cpmu_pins.Valid() && Globals.setup_MV_cpmu_pins.Valid()) { // Use PMU
	    strcpy(resource,"PMU");
	    Globals.using_PMU = TRUE;

            ev_SiteNumber EVs_site;
            for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
               set_active_sites(EVs_site, __FILE__, __LINE__, "TICREStest_setup");
               disconnect_pins(Globals.setup_FI_cpmu_pins, DCL, 0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
               current_pmu(Globals.setup_FI_cpmu_pins, EVt_NEG_ABS(Forced_current_2_arg[column]), EVt_NEG_ABS(Forced_current_2_arg[column]), 
                           Globals.meas_range, EVt_NEG_ABS(Globals.meas_range), EVt_ABS(Globals.meas_range), 
                           APPLY, 500e-6, "TICREStest_setup", __FILE__, __LINE__);
               test_voltage_pmu(Globals.setup_MV_cpmu_pins, EVt_NEG_ABS(Globals.meas_range),EVt_ABS(Globals.meas_range),
                                Globals.meas_range, Globals.Averages,Globals.meas_delay, RSEQ_SWAP_FROM, EV_DONT_CARE, 
                                column * 10000 + 1, __FILE__, __LINE__);
               for (int pin_counter = 0; ; pin_counter++) { // Save values
                  evc_Pgid    Pin_test = EVt_next_pin(Globals.setup_MV_cpmu_pins, pin_counter);
                  if (!Pin_test.Valid())
                       break;  // End of pin group
                  EVe_BaseEtic::ResultFloat(Pin_test, measurement[pin_counter]);
                  //----- Terminate loop if single pin or fail:
                  if ((Globals.setup_MV_cpmu_pins).IsPin())
                       break;  // Single pin group
               }
               current_pmu(Globals.setup_FI_cpmu_pins, (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                           TR_NO_FLOAT, REMOVE, 0e-6, "TICREStest_setup", __FILE__, __LINE__);
            }// End of for (EVs_site...
            //---- Re-activate sites:
            set_active_sites(present_sites, __FILE__, __LINE__, "TICREStest_reset");
           }

        //----- Compute resistance and test for each pin:
        boolean   header2 = TRUE;
        boolean   fileheader2 = TRUE;
        int number_pin_data = Analysis_pins_arg[column].NumPins();
        ev_ArrayFloat* array_data[ev_MaxSite];
        if (Analysis_pins_arg[column].Valid()) {
          Per_pin_measurements_arg[column].SetNumPoints(number_pin_data);
          ev_SiteNumber EVs_site;
          for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next())
             array_data[EVs_site] = Per_pin_measurements_arg[column].GetFloatArray(EVs_site);
          for (int pin = 0; ; pin++) {
             evc_Pgid  Pin = Analysis_pins_arg[column].GetPgid(pin);
             if (!Pin.Valid())
                  break;  // End of pin group
             for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next())
                  array_data[EVs_site][pin] = TR_NO_FLOAT;
          }
        }
	 
        boolean printoutput = TRUE;
        const int maxdlogs = 10;
        EVO_DLMid1d *immed = EV_CURTP -> GetImmediateArray();
        EVO_DLMid1d *buff = EV_CURTP -> GetBufferedArray();
        for ( int dlogN = 0; dlogN < maxdlogs ; dlogN++ ) {
          if ( immed != NULL ) { 
            if ( strstr(EV_NS((*immed)[dlogN].dref() -> GetName()), "STDF") != NULL) {
               printoutput = FALSE;
               break;
            }
          }
          if ( buff != NULL ) { 
            if( strstr(EV_NS((*buff)[dlogN].dref() -> GetName()), "STDF" ) != NULL) {
                printoutput = FALSE;
                break;
            }
          }
        }	

        ev_SiteNumber EVs_site;
        boolean ret_status = FALSE;
        char testwarestring[512];
        testwarestring[0] = '\0';
        char pinbuff[512];
        pinbuff[0] = '\0';
        char tw_pinbuff[31];
        tw_pinbuff[0] = '\0';
	
        char tempbuff[512];
        tempbuff[0] = '\0';
        char ppidstr[512];
        ppidstr[0] = '\0';
        char tempstr[512];
        tempstr[0] = '\0';
        int32 ii = 0;
        int32 jj = 0;
        const char * ppidstrptr;
        char res = 'P';

        for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {

          ev_multi_float max_value = (ev_multi_float) 0.0;
          ev_multi_float min_value = (ev_multi_float) 999.0;
          boolean header = TRUE;
          boolean fileheader1 = TRUE;    		     

          for (int pin_counter = 0; ; pin_counter++) {

            evc_Pgid Pin_test = EVt_next_pin(Test_pins_arg[column], pin_counter);
            if (!Pin_test.Valid())
                break;  // End of pin group
            //----- Make pass/fail decision:
            float  test_value;
            if (EVt_CONNECTED_TO_TESTER) { 
               test_value = ( (EVt_ABS(Globals.I2) - EVt_ABS(Globals.I1)) > 1e-20 )
                            ? ( (EVt_ABS(measurement[pin_counter][EVs_site]) - EVt_ABS(first_meas[pin_counter][EVs_site])) /
                              (EVt_ABS(Globals.I2) - EVt_ABS(Globals.I1)) ) 
                            : 999;
               if (!Globals.using_PMU) {
                  if ((first_meas[pin_counter][EVs_site] < -2.0) ||  (measurement[pin_counter][EVs_site] < -2.0)) 
                       test_value = 999; 
               }
               else {
                  if ( (first_meas[pin_counter][EVs_site] >= EVt_ABS(Globals.meas_range)) 
                     ||(measurement[pin_counter][EVs_site] >= EVt_ABS(Globals.meas_range)) ) 
                        test_value = 999; 
               }
            }
            else test_value = EVt_simulated_user_result;
		 
            if (Analysis_pins_arg[column].Valid()) {
               int pin;
               for ( pin = 0; ; pin++) {
                  evc_Pgid Pin = Analysis_pins_arg[column].GetPgid(pin);
                  if (!Pin.Valid())
                       break;  // End of pin group
                  if (Pin == Pin_test){
                      array_data[EVs_site][pin] = test_value;
                      break;
                  }
               }
            }
            char* nexttoken = NULL;
            int kk = 0;

            strcpy( tempbuff, ((EV_Pgid)Pin_test).GetExprString() );
            if(RelayPinControl_arg[column] == 1){
              for( kk = 0; kk < strlen(tempbuff); kk++ ){
                if( tempbuff[kk] == '_' && tempbuff[kk+1] == '_' ){
                   tempbuff[kk] = '\0';
                   break;
                }
                else
                  continue;
              }
              strcpy(pinbuff,tempbuff);
            }
            else if(RelayPinControl_arg[column] == 2){

              if( (nexttoken = strstr( tempbuff, "__" ))!= NULL )
                 strcpy(pinbuff, &nexttoken[2]);
              else
                 strcpy(pinbuff,tempbuff);
            }
            else if(RelayPinControl_arg[column] == 0){
              strcpy(pinbuff,tempbuff);
            }


            if(((High_limit_arg[column][EVs_site] != TR_NO_FLOAT) && (test_value > High_limit_arg[column][EVs_site])) || 
               ((Low_limit_arg[column][EVs_site] != TR_NO_FLOAT) && (test_value < Low_limit_arg[column][EVs_site]))) {
               res = 'F'; 		
            }
            else {
               res = 'P';
            }
		 
            //----- Print to measurements to DataViewer if TIScreenPrint is TRUE.
            if (TIScreenPrint)  {
               fflush(stdout);
               if(header)fprintf(stdout,"\n\n\nP/F\tSITE\tPIN NAME\tFORCE I1\tFORCE I2\tMEASURE V1\tMEASURE V2\tCOMPUTED RES\tRESOURCE\tTEST\tCOLUMN\n");
               fflush(stdout);
               if(header)fprintf(stdout,"----------------------------------------------------------------------------------------------------------------------------------------------------------\n");
               fflush(stdout);
               fprintf(stdout,"%c\t%d\t%8s\t%fA\t%fA\t%fV\t%fV\t%fOhms\t%s\t\t%s\t%s\n",res,EVs_site,
                              ((EV_Pgid)Pin_test).GetExprString(),EVt_NEG_ABS(Globals.I1),EVt_NEG_ABS(Globals.I2),
                              first_meas[pin_counter][EVs_site],measurement[pin_counter][EVs_site],test_value,
                              EV_NS(resource),EV_NS(evc_RunTime::GetTestObjectName()),EV_NS(evc_RunTime::GetTestColTitle(column)));
               fflush(stdout);
               header = FALSE;
               header2 = TRUE;
            }
	    
		 
            if (TWDatalog_arg[column] == 1) {
	       sprintf( testwarestring, "CR_%s_%d_", CRESInstance, column );

            }
            if (TWDatalog_arg[column] == 2) {
               int devicepinid = (int) Pin_test;
               PackagePin *pkgpin = EV_CURTP->GetPackagePin(devicepinid);
               ppidstrptr = pkgpin->GetPPID();
               if(strlen(ppidstrptr) == 0)
                  strcpy(tempstr,"0");  
               else
                  strcpy(tempstr,ppidstrptr);
               if(strtok(tempstr," ")) {
                  for (ii=0,jj=0;ii<=strlen(tempstr);ii++){
                    if(tempstr[ii]!=' ') {
                      ppidstr[jj]=tempstr[ii];
                      jj++;
                    }
                  }
                  ppidstr[jj]='\0';
               }
	       sprintf( testwarestring, "CR_%s_%d_%s_", CRESInstance, column, ppidstr);
            }
	    
	    for(kk=0 ; pinbuff[kk] != '\0' && kk < (TWNameLen - strlen(testwarestring)); ++kk)
	    	tw_pinbuff[kk] = pinbuff[kk];
			    
	    tw_pinbuff[kk] = '\0';
	    strcat( testwarestring, tw_pinbuff );
	    ret_status = TWPDLCRESData( testwarestring, test_value, "Ohm", EVs_site );

            //----- Print to measurements to file
            if( out_file != ( FILE* )NULL ) {
               if(fileheader1)cprintf(out_file,"\n\n\nP/F\tSITE\tPIN NAME\tFORCE I1\tFORCE I2\tMEASURE V1\tMEASURE V2\tCOMPUTED RES\tRESOURCE\tTEST\tCOLUMN\n");
               if(fileheader1)cprintf(out_file,"----------------------------------------------------------------------------------------------------------------------------------------------------------\n");
               cprintf(out_file,"%c\t%d\t%8s\t%fA\t%fA\t%fV\t%fV\t%fOhms\t%s\t\t%s\t%s\n",res, EVs_site,
                                ((EV_Pgid)Pin_test).GetExprString(),EVt_NEG_ABS(Globals.I1),EVt_NEG_ABS(Globals.I2),
                                first_meas[pin_counter][EVs_site],measurement[pin_counter][EVs_site],test_value,
                                EV_NS(resource),EV_NS(evc_RunTime::GetTestObjectName()),EV_NS(evc_RunTime::GetTestColTitle(column)));
               fileheader1 = FALSE;
               fileheader2 = TRUE;
            }
		 
            // Calculation for standard deviation and Three sigma if Quality_Paramters flag is set TRUE
            if (Stat_Analysis_Output_arg[column] == TRUE) {
               sum_resistance[EVs_site] += test_value;
               count[EVs_site]++;
               sum_resistance_squares[EVs_site]+= test_value*test_value;
            }
            //----- Record min/max resistance values  
		 
            if (test_value > max_value[EVs_site]) {
               max_value[EVs_site] = test_value;
               max_resistance_arg[column][EVs_site] = max_value[EVs_site];
               Worst_pin_max_arg[column][EVs_site]  = Pin_test;
            }
		 
            if (test_value <= min_value[EVs_site]) {
               min_value[EVs_site] = test_value;
               min_resistance_arg[column][EVs_site] = min_value[EVs_site];
               Worst_pin_min_arg[column][EVs_site] = Pin_test;
            }
            //----- Terminate loop if single pin or fail:
            if ((Test_pins_arg[column]).IsPin())
               break;  // Single pin group
            } // End of for (pin_counter = 0; ... loop
	     
            if(((High_limit_arg[column][EVs_site] != TR_NO_FLOAT) && (max_value[EVs_site] > High_limit_arg[column][EVs_site])) || 
               ((Low_limit_arg[column][EVs_site] != TR_NO_FLOAT) && (min_value[EVs_site] < Low_limit_arg[column][EVs_site]))) {
               TM_result[EVs_site] = FAIL;
               res = 'F'; 		
            }
            else {
               TM_result[EVs_site] = PASS;
               res = 'P';
            }
            //----- Print the measurements to DataViewer 
            if (TIScreenPrint) { 
               fflush(stdout);
               if(header2)fprintf(stdout,"\n%-5s""%-5s""%-20s""%-25s""%-20s""%-25s\n","P/F","Site","Worst Min Pin","Worst Min Value (Ohms)","Worst Max Pin","Worst Max Value (Ohms)\n");
               fflush(stdout);
               if(header2)fprintf(stdout,"--------------------------------------------------------------------------------------------------\n"); 
               fflush(stdout);
               fprintf(stdout,"%-5c""%-5d""%-20s""%-25f""%-20s""%-25f\n",res,EVs_site,
                              EV_NS(((EV_Pgid)Worst_pin_min_arg[column][EVs_site]).GetExprString()),min_resistance_arg[column][EVs_site],
                              EV_NS(((EV_Pgid)Worst_pin_max_arg[column][EVs_site]).GetExprString()),max_resistance_arg[column][EVs_site]);           
               fflush(stdout);
               header2 = FALSE;
            }

            //----- Print to measurements to file 
            if( out_file != ( FILE* )NULL ) { 
               if(fileheader2)cprintf(out_file,"\n\n%-5s""%-5s""%-20s""%-25s""%-20s""%-25s\n","P/F","Site","Worst Min Pin","Worst Min Value (Ohms)","Worst Max Pin","Worst Max Value (Ohms)");
               if(fileheader2)cprintf(out_file,"\n--------------------------------------------------------------------------------------------------\n"); 
               cprintf(out_file,"%-5c""%-5d""%-20s""%-25f""%-20s""%-25f\n",res,EVs_site,
                                EV_NS(((EV_Pgid)Worst_pin_min_arg[column][EVs_site]).GetExprString()),min_resistance_arg[column][EVs_site],
                                EV_NS(((EV_Pgid)Worst_pin_max_arg[column][EVs_site]).GetExprString()),max_resistance_arg[column][EVs_site]);           
               fileheader2 = FALSE;
            }
            if (TWDatalog_arg[column] == 1 || TWDatalog_arg[column] == 2) {
               sprintf( testwarestring, "CRESMIN_%s_%d", CRESInstance, column );
               ret_status = TWPDLCRESData( testwarestring, min_resistance_arg[column][EVs_site], "Ohm", EVs_site );
               sprintf( testwarestring, "CRESMAX_%s_%d", CRESInstance, column );
               ret_status = TWPDLCRESData( testwarestring, max_resistance_arg[column][EVs_site], "Ohm", EVs_site );
            }

        } // End of site
	 
        // Evaluate standard deviation and three Sigma
        if (Stat_Analysis_Output_arg[column] == TRUE) {
          for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
            Mean_Resistance_arg[column][EVs_site] =  sum_resistance[EVs_site]/count[EVs_site];
            Standard_Deviation_arg[column][EVs_site] = (ev_multi_float)sqrt (EVt_ABS(((count[EVs_site] * sum_resistance_squares[EVs_site]) 
                                                                             - (sum_resistance[EVs_site]*sum_resistance[EVs_site]))
                                                                             / (count[EVs_site]*(count[EVs_site] - 1.0))));
            Three_Sigma_High_arg[column][EVs_site] = (3.0 * Standard_Deviation_arg[column][EVs_site]) + Mean_Resistance_arg[column][EVs_site];
            Three_Sigma_Low_arg[column][EVs_site] = EVt_ABS(Mean_Resistance_arg[column][EVs_site] - (3.0 * Standard_Deviation_arg[column][EVs_site]));
            if (TIScreenPrint) {
               fflush(stdout);
               fprintf(stdout,"\n\n%-5s""%-15s""%-20s""%-25s""%-20s\n","Site","Mean (Ohms)","Std Deviation","3Sigma High","3Sigma Low");
               fflush(stdout);
               fprintf(stdout,"\n--------------------------------------------------------------------------------------------------\n"); 
               fprintf(stdout,"%-5d""%-15f""%-20f""%-25f""%-20f\n",EVs_site,Mean_Resistance_arg[column][EVs_site],
                              Standard_Deviation_arg[column][EVs_site],Three_Sigma_High_arg[column][EVs_site], 
                              Three_Sigma_Low_arg[column][EVs_site]);
            }

            //----- Print to measurements to file
            if (out_file != ( FILE* )NULL ) {
               cprintf(out_file,"\n\n%-5s""%-15s""%-20s""%-25s""%-20s\n","Site","Mean (Ohms)","Std Deviation","3Sigma High","3Sigma Low");
               cprintf(out_file,"\n--------------------------------------------------------------------------------------------------\n"); 
               cprintf(out_file,"%-5d""%-15f""%-20f""%-25f""%-20f\n",EVs_site,Mean_Resistance_arg[column][EVs_site],
                                Standard_Deviation_arg[column][EVs_site],Three_Sigma_High_arg[column][EVs_site], 
                                Three_Sigma_Low_arg[column][EVs_site]);
            }
            if (TWDatalog_arg[column] == 1 || TWDatalog_arg[column] == 2) {
               sprintf( testwarestring, "CRESAVG_%s_%d", CRESInstance, column );
               ret_status = TWPDLCRESData( testwarestring, Mean_Resistance_arg[column][EVs_site], "Ohm", EVs_site );
               sprintf( testwarestring, "CRESSTDDEV_%s_%d", CRESInstance, column );
               ret_status = TWPDLCRESData( testwarestring, Standard_Deviation_arg[column][EVs_site], "Ohm", EVs_site );
            }
          }
        }
      }
     //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& END ACTUAL TEST.
     
     //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
     if (Test_enable_arg[column] == FLOW_AFTER_MEASUREMENT) {
        MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
        EVs_UPDATE_TM_RESULT(MF_result);
     }
     
     if (Test_enable_arg[column] != FLOW_ONLY) {
        //############## Log results, if selected...
        if (EVt_log_this_column(column, __FILE__, __LINE__) && !EVt_log_data(column, TICREStest_meas, __FILE__, __LINE__))
            EVs_END_TEST(TRUE, TRUE, FALSE);
	 
        //############## Perform characterization, if selected...
        if ((Characterization_enable_arg[column] || Characterization_enable_1_arg[column]
            || Characterization_enable_2_arg[column] || Characterization_enable_3_arg[column]
            || Characterization_enable_4_arg[column]) 
            && !EVt_characterization( Characterization_enable_arg[column], BINARY, Micro_flow_control_arg[column], NULL,
                                      Characterization_enable_1_arg[column], BINARY, Micro_flow_control_1_arg[column], NULL,
                                      Characterization_enable_2_arg[column], BINARY, Micro_flow_control_2_arg[column], NULL,
                                      Characterization_enable_3_arg[column], BINARY, Micro_flow_control_3_arg[column], NULL,
                                      Characterization_enable_4_arg[column], BINARY, Micro_flow_control_4_arg[column], NULL,
                                      EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY, 
                                      EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY, column, 
                                      TICREStest_char, "Resistance measurement", "Ohm", __FILE__, __LINE__))
          EVs_END_TEST(TRUE, TRUE, FALSE);
          if (evC_TesterType <= EVX_VX4 && !Globals.using_PMU) {
            levels(Test_pins_arg[column], TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 0.0, 
                   TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, 
                   "I1_setup", __FILE__, __LINE__);
            voltage_ppmu(Test_pins_arg[column], _NC_, TR_NO_FLOAT, REMOVE, 0.0, "TICREStest_PPMU_reset", __FILE__, __LINE__);
          }

          if (evC_TesterType > EVX_VX4 || Globals.using_PMU)
            connect_pins(Test_pins_arg[column], DCL, 0.0, "Pin_connections_connect", __FILE__, __LINE__);

          //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
          if (Test_enable_arg[column] ==  FLOW_AT_END) {
            MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
            EVs_UPDATE_TM_RESULT(MF_result);
          }
     } // End of if (Test_enable_arg...

     if( out_file != ( FILE* )NULL ) {
         fclose( out_file );
     } 
  } // for AutoProfiler -- column loop
  set_active_sites(active_site, __FILE__, __LINE__, "site_reset");
  EVt_TM_conclusion();
  return(EVs_global_result);

} // End of TICREStest::Execute

//############################################################ RTParamCheck
//#  RunTime Parameter check function, to check integrity of user inputs. #
//#########################################################################

evm_ReturnValue TICREStest::RTParamCheck( boolean &result )
{
    TICREStest_ARGUMENT_ARRAYS;
    ev_RM_Context Globals;
    ev_multi_int32 TM_result = NO_TEST;
    result = TRUE;
    EV_TMData ColIter((evm_BaseTestMethod*)this, number_of_columns, Test_enable_arg, Test_pins_arg, NULL,
            Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
            TM_RESISTANCE, "TICREStest", __FILE__, __LINE__, Test_result_arg, &TM_result,EV_TestAndDut);
//############## Execute the loop through each column...
    EV_TMPCheckIter PIter(ColIter);
    for (Globals.Column = PIter.Start(); !PIter.Done(); Globals.Column = PIter.Next()) {
    ev_SiteIterator Site_loop(&EV_CURTP->GetActiveSites());
//----- Check additional errors, if enabled:
        if (Test_enable_arg[Globals.Column][Site_loop.Start()] != FLOW_ONLY ) {
          if(EVt_float_argument_missing(Forced_current_1_arg[column], "Forced_current_1", column, __FILE__, __LINE__)
            || EVt_float_argument_missing(Forced_current_2_arg[column], "Forced_current_2", column, __FILE__,__LINE__)
            || EVt_both_limits_missing(Low_limit_arg[column], High_limit_arg[column], column,__FILE__,__LINE__)){
            PIter.SetResult(PARAM_FAIL); // Global result is set here as well.
            result = FALSE;
          } 
          else if (EVt_ABS(Forced_current_1_arg[column]) >= EVt_ABS(Forced_current_2_arg[column]) ) {
	    EVt_column_error(" Forced_current_1_arg should always be less than Forced_current_2_arg.", column, __FILE__, __LINE__);
            PIter.SetResult(PARAM_FAIL); // Global result is set here as well.
            result = FALSE;
            
          }
          else if( (EVt_ABS(Forced_current_1_arg[column]) <  1e-3  ) || (EVt_ABS(Forced_current_2_arg[column]) <  1e-3 ) ) {
	    EVt_column_error(" Forced_current_1_arg OR Forced_current_2_arg value is not allowed. \n\t The absolute value must be programmed as >= 1mA ", column, __FILE__, __LINE__);
            PIter.SetResult(PARAM_FAIL); // Global result is set here as well.
            result = FALSE;
          }
          else if (Measurement_averages_arg[column] < 1 || Measurement_averages_arg[column] > 100) {
	    EVt_column_error("Measurement_averages value must be an integer between 1 and 100, inclusive.", column, __FILE__, __LINE__);
            PIter.SetResult(PARAM_FAIL); // Global result is set here as well.
            result = FALSE;
          }
          else 
            PIter.SetResult(NO_TEST);
            
        }
        else
            PIter.SetResult(NO_TEST);

    }
    TM_result = PIter.GetFinalResult(); // UnLoadColumns executes here as well.
    return(TM_result);
} // TICREStest::RTParamCheck */

//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################

boolean TICREStest::ParamCheck() {

     TICREStest_ARGUMENT_ARRAYS;
     ev_RM_Context Globals;
     //----- Run initialization routine:
     EV_TMData ColIter((evm_BaseTestMethod*)this, number_of_columns, Test_enable_arg, Test_pins_arg, NULL,
            Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
            TM_RESISTANCE, "TICREStest", __FILE__, __LINE__, Test_result_arg, NULL);

//############## Execute the loop through each column...
    for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
        Globals.meas_range = Max_expected_voltage_arg[column] != TR_NO_FLOAT ? Max_expected_voltage_arg[column] : 2;

        Globals.using_PMU = EVt_pmu_required_for_voltage(Forced_current_1_arg[column], EVt_NEG_ABS(Globals.meas_range),EVt_ABS(Globals.meas_range),Test_pins_arg[column]) || 
	                    EVt_pmu_required_for_voltage(Forced_current_2_arg[column], EVt_NEG_ABS(Globals.meas_range),EVt_ABS(Globals.meas_range),Test_pins_arg[column]); 
        int NumPins = Test_pins_arg[column].NumPins();
							 
        if (Max_allowed_current_arg[column] != TR_NO_FLOAT && !Globals.using_PMU) {
            if (NumPins*EVt_ABS(Forced_current_1_arg[column]) > EVt_ABS(Max_allowed_current_arg[column])) {
                sprintf(EVt_msg, " Forced_current_1 value is too high."
                                 "\n\n\t DIVIDE THE TEST PINS IN MORE TEST COLUMNS\n\t\tOR "
                                 "\n\t Program the absolute value as:"
                                 "\n\t NumPins * Forced_current_1 <= Max_allowed_current. ");
                EVt_column_error( EVt_msg, column, __FILE__, __LINE__);
                Test_result_arg[column] = PARAM_FAIL;
                return(FALSE);
            }
            if (NumPins*EVt_ABS(Forced_current_2_arg[column]) > EVt_ABS(Max_allowed_current_arg[column])) {
                sprintf(EVt_msg, " Forced_current_2 value is too high."
                                 "\n\n\t DIVIDE THE TEST PINS IN MORE TEST COLUMNS\n\t\tOR "
                                 "\n\t Program the absolute value as:"
                                 "\n\t NumPins * Forced_current_2 <= Max_allowed_current. " ); 
                EVt_column_error(EVt_msg, column, __FILE__, __LINE__);
                Test_result_arg[column] = PARAM_FAIL;
                return(FALSE);
            }

        }

     //----- Entry objects:
     if (EVt_incorrect_pin_type(Test_pins_arg[column], EVt_DUT_PINS, "Test_pins", column, __FILE__, __LINE__)
	 //----- Check Max_allowed_current and Max_expected_current values:
	 || EVt_invalid_float_value(Max_expected_voltage_arg[column], "Max_expected_voltage", 
            EVt_pmu_voltage_constraint(Globals.using_PMU), 0, "V", Test_pins_arg[column], column, __FILE__, __LINE__)
	 //----- Check Measurement_delay value:
	 || EVt_negative_meas_delay(Measurement_delay_arg[column], column, __FILE__, __LINE__)
	 //----- Verify Levels_input is of type Levels:
	 || EVt_invalid_levels_object((Levels*)Levels_setup_arg[column], column, __FILE__, __LINE__)
	 //----- Check Analysis argument:
	 || EVt_invalid_analysis_arguments(EVt_DUT_PINS, column, __FILE__, __LINE__, SEARCH_FAIL)
	 //----- Check Characterization arguments:
	 || EVt_invalid_char_arguments(Characterization_enable_arg[column], Characterization_enable_1_arg[column], 
            Characterization_enable_2_arg[column], Characterization_enable_3_arg[column], 
            Characterization_enable_4_arg[column], EVt_DUT_PINS, column, __FILE__, __LINE__))
        return(FALSE);
     if (Globals.using_PMU && EVt_invalid_float_value(EVt_ABS(Forced_current_1_arg[column]), "Forced_current_1", 
            EVt_pmu_current_constraint(), -3, "A", Test_pins_arg[column], column, __FILE__, __LINE__))
         return(FALSE);
     if (Globals.using_PMU && EVt_invalid_float_value(EVt_ABS(Forced_current_2_arg[column]), "Forced_current_2", 
            EVt_pmu_current_constraint(), -3, "A", Test_pins_arg[column], column, __FILE__, __LINE__))
        return(FALSE);
     //----- Check Forced_current values:
     if (evC_TesterType <= EVX_VX4 && !Globals.using_PMU && EVt_invalid_float_value(EVt_ABS(Forced_current_1_arg[column]), "Forced_current_1", 
            (reg_names)EVp_IOL, -3, "A", Test_pins_arg[column], column, __FILE__, __LINE__))
        return(FALSE);
     if (evC_TesterType <= EVX_VX4 && !Globals.using_PMU && EVt_invalid_float_value(EVt_ABS(Forced_current_2_arg[column]), "Forced_current_2", 
            (reg_names)EVp_IOL, -3, "A", Test_pins_arg[column], column, __FILE__, __LINE__))
        return(FALSE);
    
    
//----- Do one site at a time:
     ev_SiteIterator EVs_Iter(&EVs_LOADED_SITES);
     ev_SiteNumber EVs_site;
     for ( EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next()) {
        //----- Check Low_limit and High_limit values: 
        if (EVt_negative_limits(Low_limit_arg[column][EVs_site], High_limit_arg[column][EVs_site], column, __FILE__, __LINE__))
           return(FALSE);
        float  highest_current_force = (float)
                                       ( (Forced_current_1_arg[column] == TR_NO_FLOAT) 
                                          ? Forced_current_2_arg[column]
                                          : ( (Forced_current_2_arg[column] == TR_NO_FLOAT) 
                                               ? Forced_current_1_arg[column]
                                               : ( (EVt_ABS(Forced_current_1_arg[column]) > EVt_ABS(Forced_current_2_arg[column]) )
                                                    ? Forced_current_1_arg[column] 
                                                    : Forced_current_2_arg[column]) ) );
        if ( ( (Low_limit_arg[column][EVs_site] != TR_NO_FLOAT) && 
               (EVt_invalid_float_value( (Low_limit_arg[column][EVs_site] * highest_current_force), "Low_limit (in V)", 
                                          EVt_pmu_voltage_constraint(Globals.using_PMU), 0, "V", 
                                          Test_pins_arg[column], column, __FILE__, __LINE__) ) )
          || ( (High_limit_arg[column][EVs_site] != TR_NO_FLOAT) && 
               (EVt_invalid_float_value( (High_limit_arg[column][EVs_site] * highest_current_force), "High_limit (in V)", 
                                          EVt_pmu_voltage_constraint(Globals.using_PMU), 0, "V", 
                                          Test_pins_arg[column], column, __FILE__, __LINE__) ) ) )
          return(FALSE);
     }
    }
    return(TRUE);

} // End of TICREStest::ParamCheck


//############################################################### MakeReady
//#                                                                       #
//#  This function is executed at load time.                              #
//#                                                                       #
//#########################################################################

void TICREStest::MakeReady(EVt_MethodStages stage) {

     TICREStest_ARGUMENT_ARRAYS;
     ev_RM_Context Globals;
    
     EV_TMData ColIter((evm_BaseTestMethod*)this, number_of_columns, Test_enable_arg, Test_pins_arg, NULL,
            Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
            TM_RESISTANCE, "TICREStest", __FILE__, __LINE__, Test_result_arg, NULL);
   //############## Run common initialization routine:
     EVt_MakeReady_init(this, stage, Test_pins_arg, Levels_setup_arg, &ColIter);

} // End of TICREStest::MakeReady

//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#                                                                       #
//#########################################################################

const char* TICREStest::CompileDate() {
    return(__DATE__ " " __TIME__);
} // End of TICREStest::CompileDate
