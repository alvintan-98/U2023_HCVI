 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIRead_Die_Id.cxx                
        VERSION NO.     : 1.14
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 09/22/08 19:36:02
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIRead_Die_Id.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIRead_Die_Id.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     02/14/01    First release of ReadDieID           ***/
/***  dvo   1.2     04/30/01    Eliminate R10.8 strict warning msg   ***/
/***  hho   1.3     08/24/01    Added Bitorder field for DieID bit   ***/ 
/***                            reversed feature per TDL spec.	     ***/
/***  hho   1.4	    09/04/01    Added revision comments              ***/
/***  hho   1.5,6   04/16/02    Removed %1024 from write_int when    ***/
/***                            Set_RLM_pointer.  The default        ***/
/***                            response log in VX250 hardware is 1K ***/ 
/***                            & in VX500 hardware is 2K.           ***/ 
/***                            Mod 1024 on VX250 is redundant and   ***/
/***                            override the default on the VX500.   ***/
/***  hho   1.7	    08/28/02    1. Add the DieID_UserArray to support***/
/***                               devices with non-std dieid        ***/
/***                               definition.                       ***/
/***                            2. Move the ParamCheck for invalid   ***/
/***                               pattern index and Readback_pins   ***/
/***                               from ParamCheck section to Execute***/
/***                               section to eliminate the false    ***/
/***                               error message pop-up when change  ***/
/***                               the input parameters in the uflow.***/
/***  hho   1.8     11/12/02    Add the VX4 capability for log ptr   ***/
/***                            and memory fail log                  ***/
/***  hho   1.9     06/20/03    Disable TSSMODE to allow only SVM    ***/
/***                            pattern to be used with this test    ***/
/***                            method.                              ***/ 
/***  dvo   1.10    01/23/04    Remove extraneous CNTL-M characters  ***/
/***  msh   1.11    01/15/04    Remove bogus old-style (const) casts ***/
/***                            on calls to EVm_invalid_pattern_index***/
/***                            which wrongly and to no effect       ***/
/***                            declares pattern_index as const int. ***/
/***                            Compile failed in SC5.0 w/ 4.x compat***/
/***  hho   1.12    05/17/05    Add the register read for VX6/FX1.   ***/
/***  dvo   1.13    05/30/06    Update for Linux                     ***/
/***  hho   1.14    09/22/08    To properly handle the single-pin    ***/
/***                            pingroup in R15.2 OS, use NumPins()  ***/
/***                            to determine the status of           ***/
/***                            serial_scan & use EVt_next_pin to get***/
/***                            1st pin in a single-pin pingroup.    ***/
/***********************************************************************/


//******************************************************************************
//
//  Author : Jose' Avila, 1999-10-30
//  Purpose: Custom Method to test the Die Id for the TI test programs.
//  History:
//    6-19-2000  -JFA-  Added support for serial data.
//    1-18-2001  -HH-   Modified to TI standard Die_Id
//    			        See attached dieid.txt for details on the bit registers.
//			            Also add input field for Technology
//    8-24-2001  -HH-   Added Bitorder field for DieID bit reversed feature 
//			            per TDL spec.
//    4-16-2002  -HH-   Removed %1024 from write_int when Set_RLM_pointer.  
//                      The default response log in VX250 hardware is 1K & 
//                      in VX500 hardware is 2K.  Mod 1024 on VX250 is redundant
//                      and override the default on the VX500.
//    8-28-2002  -HH-   1. Add the DieID_UserArray to support devices with 
//                         non-std dieid definition.  
//                      2. Move the ParamCheck for invalid pattern index and 
//                         Readback_pins from ParamCheck section to Execute
//                         section to eliminate the false error message 
//                         pop-up when change the input parameters in the uflow.
//    11-12-02  -HH-    Add the VX4 capability for log ptr and memory fail log
//    06-20-03  -HH-    Disable TSSMODE to allow only SVM pattern to be used 
//                      with this test method.
//    05-17-05  -HH-    Add the register read for VX6/FX1. 
//    09-22-08  -HH-    To properly handle the single-pin pingroup in R15.2 OS, 
//                      use NumPins() to determine the status of serial_scan & 
//                      use EVt_next_pin to get 1st pin in a single-pin pingroup.
//
//******************************************************************************

#include "TIRead_Die_Id.hxx"
#include "TIRead_Die_Id.mid"
#include "tm_globals.hxx"

int  Maxbit = 64;

//################################################################# Execute
//#                                                                       #
//#  This is the actual main MicroFlowMethod function.                    #
//#                                                                       #
//#########################################################################
ev_multi_int32 TIRead_Die_Id::Execute(void) {

//############## Run common initialization routine:
    if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIRead_Die_Id"))
        return(PARAM_FAIL);

    boolean serial_scan = (boolean)(Readback_pins.NumPins() == 1);

    if (EVt_PARAM_CHECK_ON) {
     if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
        EVm_error("Pattern Sequence entry object is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
        return(PARAM_FAIL);
     }
	//----- Check pattern indexes://Parameter check needs to be done after MF initialization 
     if ( EVm_invalid_pattern_index(First_word_index,TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(Second_word_index_or_count, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(Third_word_index, TRUE,__FILE__,__LINE__)
	     || !serial_scan &&  EVm_invalid_pattern_index(Fourth_word_index, TRUE,__FILE__,__LINE__))  
	     return(PARAM_FAIL); 

	//----- Check additional errors, if enabled:
     if (serial_scan && (Second_word_index_or_count == TR_NO_INT ))  {
         EVm_error("Starting cycle is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
         return(PARAM_FAIL); 
     }
	//----- Check limit pairs:
     if (!(Readback_pins.Valid())) {
         EVm_error("No Readback_pins specified.  They are required.", __FILE__, __LINE__);
         return(PARAM_FAIL);
     }
    }
    
    //############## Start the actual execution...
    ev_multi_int32  MF_result = (ev_multi_int32)PASS;
    ev_SiteIterator EVs_ActiveIter(&EVs_ACTIVE_SITES);
    ev_SiteInfo     present_sites = EVs_ACTIVE_SITES;
    (void)Die_Id_data.SetNumPoints(Maxbit);

// TSSMODE set Vx250 = 16 if the presvious pattern execution was DVM or Vx250 = 0 if the previous pattern execution as SVM.  This allows the test method to work with both DVM or SVM.
//	boolean         Vx250 = (boolean)(read_int((reg_names)TSSMODE, "Read VX mode", __FILE__, __LINE__) & 0x10);
	
    for (ev_SiteNumber EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
      set_active_sites(EVs_site, __FILE__, __LINE__, "Site_setup");
      int     word = 0;       
      int     maxword = 4;
      int     address;
	    
      //----  Loop through the 3 locations and extract the data:
      while (word < maxword && EVt_CONNECTED_TO_TESTER) {
        switch (word) {
            case 0:address=First_word_index;break;
            case 1:address=Second_word_index_or_count;break;
            case 2:address=Third_word_index;break;
            case 3:address=Fourth_word_index;break;
        }
        execute_patterns(address, TRUE, "Step to failing vector", __FILE__, __LINE__);
        //   test_patterns(address, EV_PATT_NORM, EV_EX_PASS, TR_NO_INT, TR_NO_FLOAT,"Step to failing vector" , __FILE__, __LINE__)2;   // etic_test_patterns will print pattern failure to dataviewer - not recommended.
		
        //---- Read log memory for fails:
        if (serial_scan) {

            evc_Pgid Readback_serial_pin = EVt_next_pin(Readback_pins, 0);
            int  vector = Second_word_index_or_count ; /* For scan mode we need to know where the data actually starts and we borrow this parameter for this */

		    for (int bit_counter = 0; bit_counter < Maxbit; bit_counter++) {
#if defined (VX250) || defined (VX500)
               write_int((reg_names)FALOGP, Readback_serial_pin, (vector + bit_counter), "Set RLM pointer", __FILE__, __LINE__);
		       ev_multi_int32  tmp_resplog = read_int((reg_names)FALOGD, Readback_serial_pin, "Read RLM", __FILE__, __LINE__);  // 8 tester cycles
		       int             resplog_8cycles = tmp_resplog[EVs_site];
		       int             shift = ((vector + bit_counter ) % 8) * 4;  // 8 cycles per read, 4 bits per cycle
		       int             resplog_1cycle = (resplog_8cycles >> shift) & 0x3;   // 1 tester cycle (2 dut cycles in vx250) only care on 2 LSB
		    //---- Debug       fprintf(stdout,"COUNT=%d,VECTOR=%d,READ=%08x, BIT=%d, SHIFT=%d, VX250=%d\n",bit_counter,(vector + bit_counter) % 1024,resplog_8cycles,resplog_1cycle,shift,Vx250);
		       if (resplog_1cycle != 0)
			         Die_Id_data.SetIntValue(1, bit_counter, EVs_site);
		       else  Die_Id_data.SetIntValue(0, bit_counter, EVs_site);

// Disable the capability of response log the die id data with DVM
//                 if (resplog_1cycle==0x2 && (!Vx250 || (resplog_1cycle & ((vector % 1) ? 0x2 : 0x1))))
//                       Die_Id_data.SetIntValue(1, bit_counter, EVs_site);
//                 else  Die_Id_data.SetIntValue(0, bit_counter, EVs_site);
#elif defined (VX4)
		       write_int((reg_names)LGPTR, Readback_serial_pin, (vector + bit_counter), "Set RLM pointer", __FILE__, __LINE__);
		       ev_multi_int32  tmp_resplog = read_int((reg_names)FAILSD8, Readback_serial_pin, "Read RLM", __FILE__, __LINE__);  // 8 channels information
		       int             resplog_8channels = tmp_resplog[EVs_site];
		       int             tester_channel = Readback_serial_pin.GetTCNum (EVs_site);
		       int             shift = (tester_channel % 8) * 4;  // 8 channels per read, 4 bits per cycle, only lower 2 bits set
		       int             resplog_1cycle = (resplog_8channels >> shift) & 0x3;   // 1 tester cycle (1 dut cycles in vx250 as well) only care on 2 LSB
		    //---- Debug       fprintf(stdout,"COUNT=%d,VECTOR=%d,READ=%08x, BIT=%d, SHIFT=%d\n",bit_counter,(vector + bit_counter) % 1024,resplog_8channels,resplog_1cycle,shift);
		       if (resplog_1cycle != 0)
			         Die_Id_data.SetIntValue(1, bit_counter, EVs_site);
		       else  Die_Id_data.SetIntValue(0, bit_counter, EVs_site);
#elif defined (VX6)
		       write_int((reg_names)LGPTR, Readback_serial_pin, (vector + bit_counter), "Set RLM pointer", __FILE__, __LINE__);
		       ev_multi_int    tmp_resplog = read_int((reg_names)FAILSD8, Readback_serial_pin, "Read RLM", __FILE__, __LINE__);  // 8 channels information
		       int             resplog_8channels = tmp_resplog[EVs_site];
		       int             tester_channel = Readback_serial_pin.GetTCNum (EVs_site);
		       int             shift = (tester_channel % 8) * 4;  // 8 channels per read, 4 bits per cycle, only lower 4 bits set
		       int             resplog_1cycle = (resplog_8channels >> shift) & 0xF;   // 1 tester cycle (1 dut cycles in VX6/FX1 as well) only care on 4 LSB
		    //---- Debug       fprintf(stdout,"COUNT=%d,VECTOR=%d,READ=%08x, BIT=%d, SHIFT=%d\n",bit_counter,(vector + bit_counter) % 1024,resplog_8channels,resplog_1cycle,shift);
		       if (resplog_1cycle != 0)
			         Die_Id_data.SetIntValue(1, bit_counter, EVs_site);
		       else  Die_Id_data.SetIntValue(0, bit_counter, EVs_site);
#endif
	        }   // end for loop
            break;  // Only runs the pattern once
        }         // end  if (serial_scan)
        else {
	        int    vector = read_int((reg_names)TSTCA, "Read test count", __FILE__, __LINE__);
	        for (int pin_counter = 0; pin_counter < Readback_pins.NumPins(); pin_counter++) {
	           evc_Pgid            pin = EVt_next_pin(Readback_pins, pin_counter);
#if defined (VX250) || defined (VX500)
               write_int((reg_names)FALOGP, pin, (vector-1), "Set RLM pointer", __FILE__, __LINE__);
		       ev_multi_int32      tmp_resplog = read_int((reg_names)FALOGD, pin, "Read RLM", __FILE__, __LINE__);  // 8 tester cycles
		       int                 resplog_8cycles = tmp_resplog[EVs_site];
		       int                 shift = ((vector - 1) % 8) * 4;  // 8 cycles per read, 4 bits per cycle
		       int                 resplog_1cycle = (resplog_8cycles >> shift) & 0x3;   // 1 tester cycle (2 dut cycles in vx250) only care on 2 LSB
		    //---- Notice that D15=msb...D0=lsb so array[15]=D15, array[14]=D14, array[0]=D0, ect...
		    //printf("DEBUG: resplog_1cycle,resplog_8cycles = %d,%d\n",resplog_1cycle,resplog_8cycles);
		       if (resplog_1cycle != 0)
			         Die_Id_data.SetIntValue(1, pin_counter+word*(Maxbit/maxword), EVs_site);
		       else  Die_Id_data.SetIntValue(0, pin_counter+word*(Maxbit/maxword), EVs_site);

// Disable the capability of response log the die id data with DVM
//               if (resplog_1cycle && (!Vx250 || (resplog_1cycle & ((vector % 1) ? 0x2 : 0x1))))
//			       Die_Id_data.SetIntValue(1, pin_counter+word*16, EVs_site);
//               else    Die_Id_data.SetIntValue(0, pin_counter+word*16, EVs_site);
#elif defined (VX4)
		       write_int((reg_names)LGPTR, pin, (vector-1), "Set RLM pointer", __FILE__, __LINE__);
		       ev_multi_int32      tmp_resplog = read_int((reg_names)FAILSD8, pin, "Read RLM", __FILE__, __LINE__);  // 8 channels information
		       int                 resplog_8channels = tmp_resplog[EVs_site];
		       int                 tester_channel = pin.GetTCNum (EVs_site);
		       int                 shift = (tester_channel % 8) * 4;  // 8 channels per read, 4 bits per cycle, only lower 2 bits set
		       int                 resplog_1cycle = (resplog_8channels >> shift) & 0x3;   // 1 tester cycle (1 dut cycles in vx250 as well) only care on 2 LSB
		    //---- Notice that D15=msb...D0=lsb so array[15]=D15, array[14]=D14, array[0]=D0, ect...
		    //printf("DEBUG: resplog_1cycle,resplog_8channels = %d,%d\n",resplog_1cycle,resplog_8channels);
		       if (resplog_1cycle != 0)
			         Die_Id_data.SetIntValue(1, pin_counter+word*(Maxbit/maxword), EVs_site);
		       else  Die_Id_data.SetIntValue(0, pin_counter+word*(Maxbit/maxword), EVs_site);
#elif defined (VX6)
		       write_int((reg_names)LGPTR, pin, (vector-1), "Set RLM pointer", __FILE__, __LINE__);
		       ev_multi_int        tmp_resplog = read_int((reg_names)FAILSD8, pin, "Read RLM", __FILE__, __LINE__);  // 8 channels information
		       int                 resplog_8channels = tmp_resplog[EVs_site];
		       int                 tester_channel = pin.GetTCNum (EVs_site);
		       int                 shift = (tester_channel % 8) * 4;  // 8 channels per read, 4 bits per cycle, only lower 4 bits set
		       int                 resplog_1cycle = (resplog_8channels >> shift) & 0xF;   // 1 tester cycle (1 dut cycles in VX6/FX1 as well) only care on 4 LSB
		    //---- Notice that D15=msb...D0=lsb so array[15]=D15, array[14]=D14, array[0]=D0, ect...
		    //printf("DEBUG: resplog_1cycle,resplog_8channels = %d,%d\n",resplog_1cycle,resplog_8channels);
		       if (resplog_1cycle != 0)
			         Die_Id_data.SetIntValue(1, pin_counter+word*(Maxbit/maxword), EVs_site);
		       else  Die_Id_data.SetIntValue(0, pin_counter+word*(Maxbit/maxword), EVs_site);
#endif
            }        // end for loop
            word++;
     }
 } // End of while.
     

	    if (EVt_CONNECTED_TO_TESTER )  {

        //************************************************************//
        //******** Parse 64 bit array into meaningful pieces *********//
        //************************************************************//
  
        //********************* Initialize Vars **********************//
          Die_Id_lot[EVs_site]      = 0;
          Die_Id_wafer[EVs_site]    = 0;
          Die_Id_fab[EVs_site]      = 0;
          Die_Id_x[EVs_site]        = 0;
          Die_Id_y[EVs_site]        = 0;
          Die_Id_resvcode[EVs_site] = 0;
          Die_Id_tstcode[EVs_site]  = 0;
          Die_Id_rambit[EVs_site]   = 0;
          Die_Id_revcode[EVs_site]  = 0;
          Die_Id_chksum[EVs_site]   = FALSE;
      
	    if (DieID_UserArray.IsValid()) {
            int maxelement = Maxbit-1;
            int element = 0;
            int temp_Die_Id_data1 = 0;
            ev_multi_evc_ArrayId  Mod_Die_Id_data;
            (void) Mod_Die_Id_data.SetNumPoints(Maxbit); 
            
            for (int i = element; i <= maxelement; i++) {
                temp_Die_Id_data1 = (int) Die_Id_data.GetFloatValue((int)DieID_UserArray.GetDisplayValue (i,EVs_site),EVs_site);
                Mod_Die_Id_data.SetIntValue(temp_Die_Id_data1,i,EVs_site);
            }
            Die_Id_data = Mod_Die_Id_data;
          }
	    else {
		if (Bitorder == 1) { //* If Bitorder is MSB else Bitorder is default to LSB. LSB bitorder is 0. MSB bitorder is 1. 
		    int maxbit = 63;
		    int bit = 0;
		    for (int swapbit = maxbit; swapbit >= 32; swapbit--, bit++) { 
	                int temp_Die_Id_data = (int) Die_Id_data.GetFloatValue(swapbit,EVs_site);
	                int temp_Die_Id_data2 = (int) Die_Id_data.GetFloatValue(bit,EVs_site);
	                Die_Id_data.SetIntValue(temp_Die_Id_data, bit,EVs_site); 
	                Die_Id_data.SetIntValue(temp_Die_Id_data2, swapbit,EVs_site); 
		    }
		}    
	    }
	    
	    if (Technology == 1) {  //* C035 technolgy calculation
		
		//********************* Get x Coordinate *********************//
		for (int xbit_cntr = 7; xbit_cntr >= 0; xbit_cntr--)    
		{
		    Die_Id_x[EVs_site] = (int)(Die_Id_x[EVs_site]*2 + Die_Id_data.GetFloatValue(xbit_cntr,EVs_site));
		}
		
		//********************* Get y Coordinate *********************//
		for (int ybit_cntr = 15; ybit_cntr >= 8; ybit_cntr--)   
		{
		    Die_Id_y[EVs_site] = (int)(Die_Id_y[EVs_site]*2 + Die_Id_data.GetFloatValue(ybit_cntr,EVs_site));
		}
		
		//********************** Get Wafer Number **********************//
		for (int wbit_cntr = 21; wbit_cntr >= 16; wbit_cntr--)   
		{
		    Die_Id_wafer[EVs_site] = (int)(Die_Id_wafer[EVs_site]*2 + Die_Id_data.GetFloatValue(wbit_cntr,EVs_site));
		}
		
		//********************* Get Lot Number *********************//
		for (int lbit_cntr = 45; lbit_cntr >= 22; lbit_cntr--)     
		{
		    Die_Id_lot[EVs_site] = (int)(Die_Id_lot[EVs_site]*2 + Die_Id_data.GetFloatValue(lbit_cntr,EVs_site));
		}
		
		//*********************** Get Fab Code ***********************//
		for (int fbit_cntr = 48; fbit_cntr >= 46; fbit_cntr--)
		{
		    Die_Id_fab[EVs_site] = (int)(Die_Id_fab[EVs_site]*2 + Die_Id_data.GetFloatValue(fbit_cntr,EVs_site));
		}
		
        //*********************** Get Revision Code ***********************//
		for (int revcode_cntr = 52; revcode_cntr >= 49; revcode_cntr--)
		{
		    Die_Id_revcode[EVs_site] = (int)(Die_Id_revcode[EVs_site]*2 + Die_Id_data.GetFloatValue(revcode_cntr,EVs_site));
		}
		
		//************** Get Test Code / Memory Fail *********************//
		for (int tbit_cntr = 53; tbit_cntr >= 53; tbit_cntr--)
		{
		    Die_Id_tstcode[EVs_site] = (int)(Die_Id_tstcode[EVs_site]*2 + Die_Id_data.GetFloatValue(tbit_cntr,EVs_site));
		}
		
		//*********************** Get Mem Repair Code ***********************//
		for (int rambit_cntr = 54; rambit_cntr >= 54; rambit_cntr--)
		{
		    Die_Id_rambit[EVs_site] = (int)(Die_Id_rambit[EVs_site]*2 + Die_Id_data.GetFloatValue(rambit_cntr,EVs_site));
		}  
		
		//*********************** Get Reserved Code ***********************//
		for (int rbit_cntr = 55; rbit_cntr >= 55; rbit_cntr--)
		{
		    Die_Id_resvcode[EVs_site] = (int)(Die_Id_resvcode[EVs_site]*2 + Die_Id_data.GetFloatValue(rbit_cntr,EVs_site));
		}
		
	    } //* end if (Technology == 1)

	    else {   // *** (Technology == 0), C05 Technology
		
		//********************* Get x Coordinate *********************//
		for (int xbit_cntr = 7; xbit_cntr >= 0; xbit_cntr--)    //* C05 Technology (MSB:LSB)
		{
		    Die_Id_x[EVs_site] = (int)(Die_Id_x[EVs_site]*2 + Die_Id_data.GetFloatValue(xbit_cntr,EVs_site));
		}
		
		//********************* Get y Coordinate *********************//
		for (int ybit_cntr = 15; ybit_cntr >= 8; ybit_cntr--)   //* C05 Technology
		{
		    Die_Id_y[EVs_site] = (int)(Die_Id_y[EVs_site]*2 + Die_Id_data.GetFloatValue(ybit_cntr,EVs_site));
		}
		
		//********************** Get Wafer Number **********************//
		for (int wbit_cntr = 21; wbit_cntr >= 16; wbit_cntr--)   //* C05 Technology
		{
		    Die_Id_wafer[EVs_site] = (int)(Die_Id_wafer[EVs_site]*2 + Die_Id_data.GetFloatValue(wbit_cntr,EVs_site));
		}
		
		//********************* Get Lot Number *********************//
		for (int lbit_cntr = 45; lbit_cntr >= 22; lbit_cntr--)     //* C05 Technology
		{
		    Die_Id_lot[EVs_site] = (int)(Die_Id_lot[EVs_site]*2 + Die_Id_data.GetFloatValue(lbit_cntr,EVs_site));
		}
		
		//*********************** Get Fab Code ***********************//
		for (int fbit_cntr = 48; fbit_cntr >= 46; fbit_cntr--)
		{
		    Die_Id_fab[EVs_site] = (int)(Die_Id_fab[EVs_site]*2 + Die_Id_data.GetFloatValue(fbit_cntr,EVs_site));
		}
		
		//*********************** Get Reserved Code ***********************//
		for (int rbit_cntr = 50; rbit_cntr >= 49; rbit_cntr--)
		{
		    Die_Id_resvcode[EVs_site] = (int)(Die_Id_resvcode[EVs_site]*2 + Die_Id_data.GetFloatValue(rbit_cntr,EVs_site));
		}
		
		//*********************** Get Test Code ***********************//
		for (int tbit_cntr = 52; tbit_cntr >= 51; tbit_cntr--)
		{
		    Die_Id_tstcode[EVs_site] = (int)(Die_Id_tstcode[EVs_site]*2 + Die_Id_data.GetFloatValue(tbit_cntr,EVs_site));
		}
		
		//*********************** Get Ram Repair Code (Col,Row,Mem Fail) ***********************//
		for (int rambit_cntr = 55; rambit_cntr >= 53; rambit_cntr--)
		{
		    Die_Id_rambit[EVs_site] = (int)(Die_Id_rambit[EVs_site]*2 + Die_Id_data.GetFloatValue(rambit_cntr,EVs_site));
		}  
	    } //* end if (Technology == 0)
	 
	    
	    //********************* Calculate Chksum *********************//
	    int dbit0=(int)Die_Id_data.GetFloatValue(0,EVs_site);
	    int dbit1=(int)Die_Id_data.GetFloatValue(1,EVs_site);
	    int dbit2=(int)Die_Id_data.GetFloatValue(2,EVs_site);
	    int dbit3=(int)Die_Id_data.GetFloatValue(3,EVs_site);
	    int dbit4=(int)Die_Id_data.GetFloatValue(4,EVs_site);
	    int dbit5=(int)Die_Id_data.GetFloatValue(5,EVs_site);
	    int dbit6=(int)Die_Id_data.GetFloatValue(6,EVs_site);
	    int dbit7=(int)Die_Id_data.GetFloatValue(7,EVs_site);
	    int dbit8=(int)Die_Id_data.GetFloatValue(8,EVs_site);
	    int dbit9=(int)Die_Id_data.GetFloatValue(9,EVs_site);
	    int dbit10=(int)Die_Id_data.GetFloatValue(10,EVs_site);
	    int dbit11=(int)Die_Id_data.GetFloatValue(11,EVs_site);
	    int dbit12=(int)Die_Id_data.GetFloatValue(12,EVs_site);
	    int dbit13=(int)Die_Id_data.GetFloatValue(13,EVs_site);
	    int dbit14=(int)Die_Id_data.GetFloatValue(14,EVs_site);
	    int dbit15=(int)Die_Id_data.GetFloatValue(15,EVs_site);
	    int dbit16=(int)Die_Id_data.GetFloatValue(16,EVs_site);
	    int dbit17=(int)Die_Id_data.GetFloatValue(17,EVs_site);
	    int dbit18=(int)Die_Id_data.GetFloatValue(18,EVs_site);
	    int dbit19=(int)Die_Id_data.GetFloatValue(19,EVs_site);
	    int dbit20=(int)Die_Id_data.GetFloatValue(20,EVs_site);
	    int dbit21=(int)Die_Id_data.GetFloatValue(21,EVs_site);
	    int dbit22=(int)Die_Id_data.GetFloatValue(22,EVs_site);
	    int dbit23=(int)Die_Id_data.GetFloatValue(23,EVs_site);
	    int dbit24=(int)Die_Id_data.GetFloatValue(24,EVs_site);
	    int dbit25=(int)Die_Id_data.GetFloatValue(25,EVs_site);
	    int dbit26=(int)Die_Id_data.GetFloatValue(26,EVs_site);
	    int dbit27=(int)Die_Id_data.GetFloatValue(27,EVs_site);
	    int dbit28=(int)Die_Id_data.GetFloatValue(28,EVs_site);
	    int dbit29=(int)Die_Id_data.GetFloatValue(29,EVs_site);
	    int dbit30=(int)Die_Id_data.GetFloatValue(30,EVs_site);
	    int dbit31=(int)Die_Id_data.GetFloatValue(31,EVs_site);
	    int dbit32=(int)Die_Id_data.GetFloatValue(32,EVs_site);
	    int dbit33=(int)Die_Id_data.GetFloatValue(33,EVs_site);
	    int dbit34=(int)Die_Id_data.GetFloatValue(34,EVs_site);
	    int dbit35=(int)Die_Id_data.GetFloatValue(35,EVs_site);
	    int dbit36=(int)Die_Id_data.GetFloatValue(36,EVs_site);
	    int dbit37=(int)Die_Id_data.GetFloatValue(37,EVs_site);
	    int dbit38=(int)Die_Id_data.GetFloatValue(38,EVs_site);
	    int dbit39=(int)Die_Id_data.GetFloatValue(39,EVs_site);
	    int dbit40=(int)Die_Id_data.GetFloatValue(40,EVs_site);
	    int dbit41=(int)Die_Id_data.GetFloatValue(41,EVs_site);
	    int dbit42=(int)Die_Id_data.GetFloatValue(42,EVs_site);
	    int dbit43=(int)Die_Id_data.GetFloatValue(43,EVs_site);
	    int dbit44=(int)Die_Id_data.GetFloatValue(44,EVs_site);
	    int dbit45=(int)Die_Id_data.GetFloatValue(45,EVs_site);
	    int dbit46=(int)Die_Id_data.GetFloatValue(46,EVs_site);
	    int dbit47=(int)Die_Id_data.GetFloatValue(47,EVs_site);
	    int dbit48=(int)Die_Id_data.GetFloatValue(48,EVs_site);
	    int dbit49=(int)Die_Id_data.GetFloatValue(49,EVs_site);
	    int dbit50=(int)Die_Id_data.GetFloatValue(50,EVs_site);
	    int dbit51=(int)Die_Id_data.GetFloatValue(51,EVs_site);
	    int dbit52=(int)Die_Id_data.GetFloatValue(52,EVs_site);
	    int dbit53=(int)Die_Id_data.GetFloatValue(53,EVs_site);
	    int dbit54=(int)Die_Id_data.GetFloatValue(54,EVs_site);
	    int dbit55=(int)Die_Id_data.GetFloatValue(55,EVs_site);
	    int dbit56=(int)Die_Id_data.GetFloatValue(56,EVs_site);
	    int dbit57=(int)Die_Id_data.GetFloatValue(57,EVs_site);
	    int dbit58=(int)Die_Id_data.GetFloatValue(58,EVs_site);
	    int dbit59=(int)Die_Id_data.GetFloatValue(59,EVs_site);
	    int dbit60=(int)Die_Id_data.GetFloatValue(60,EVs_site);
	    int dbit61=(int)Die_Id_data.GetFloatValue(61,EVs_site);
	    int dbit62=(int)Die_Id_data.GetFloatValue(62,EVs_site);
	    int dbit63=(int)Die_Id_data.GetFloatValue(63,EVs_site);
	    
	    if (((dbit56) == ((0+dbit21+dbit22+dbit23+dbit24+dbit25+dbit26+dbit27+dbit28+dbit29+
                               dbit30+dbit31+dbit32+dbit33+dbit34+dbit35+dbit36+dbit37+dbit38+
                               dbit39+dbit40+dbit41+dbit42+dbit43+dbit44+dbit45+dbit46+dbit47+
                               dbit48+dbit49+dbit50+dbit51+dbit52+dbit53+dbit54+dbit55) % 2) )
		
		&& ( (dbit57) == ((0+dbit6+dbit7+dbit8+dbit9+dbit10+dbit11+dbit12+dbit13+dbit14+
				   dbit15+dbit16+dbit17+dbit18+dbit19+dbit20+dbit36+dbit37+dbit38+
				   dbit39+dbit40+dbit41+dbit42+dbit43+dbit44+dbit45+dbit46+dbit47+
				   dbit48+dbit49+dbit50+dbit51+dbit52+dbit53+dbit54+dbit55) % 2) )
		
		&& ( (dbit58) == ((0+dbit1+dbit2+dbit3+dbit4+dbit5+dbit11+dbit12+dbit13+dbit14+dbit15+
				   dbit16+dbit17+dbit18+dbit19+dbit20+dbit26+dbit27+dbit28+dbit29+
				   dbit30+dbit31+dbit32+dbit33+dbit34+dbit35+dbit46+dbit47+dbit48+
				   dbit49+dbit50+dbit51+dbit52+dbit53+dbit54+dbit55) % 2) )
		
		&& ( (dbit59) == ((0+dbit0+dbit2+dbit3+dbit4+dbit5+dbit7+dbit8+dbit9+dbit10+dbit15+
				   dbit16+dbit17+dbit18+dbit19+dbit20+dbit22+dbit23+dbit24+dbit25+
				   dbit30+dbit31+dbit32+dbit33+dbit34+dbit35+dbit40+dbit41+dbit42+
				   dbit43+dbit44+dbit45+dbit52+dbit53+dbit54+dbit55) % 2) )
		
		&& ( (dbit60) == ((0+dbit0+dbit1+dbit3+dbit4+dbit5+dbit6+dbit8+dbit9+dbit10+dbit12+
				   dbit13+dbit14+dbit18+dbit19+dbit20+dbit21+dbit23+dbit24+dbit25+
				   dbit27+dbit28+dbit29+dbit33+dbit34+dbit35+dbit37+dbit38+dbit39+
				   dbit43+dbit44+dbit45+dbit49+dbit50+dbit51+dbit55) % 2) )
		
		&& ( (dbit61) == ((1+dbit0+dbit1+dbit2+dbit4+dbit5+dbit6+dbit7+dbit9+dbit10+dbit11+
				   dbit13+dbit14+dbit16+dbit17+dbit20+dbit21+dbit22+dbit24+dbit25+
				   dbit26+dbit28+dbit29+dbit31+dbit32+dbit35+dbit36+dbit38+dbit39+
				   dbit41+dbit42+dbit45+dbit47+dbit48+dbit51+dbit54) % 2) )
		
		&& ( (dbit62) == ((1+dbit0+dbit1+dbit2+dbit3+dbit5+dbit6+dbit7+dbit8+dbit10+dbit11+
				   dbit12+dbit14+dbit15+dbit17+dbit19+dbit21+dbit22+dbit23+dbit25+
				   dbit26+dbit27+dbit29+dbit30+dbit32+dbit34+dbit36+dbit37+dbit39+
				   dbit40+dbit42+dbit44+dbit46+dbit48+dbit50+dbit53) % 2) )
		
		&& ( (dbit63) == ((1+dbit0+dbit1+dbit2+dbit3+dbit4+dbit6+dbit7+dbit8+dbit9+dbit11+
				   dbit12+dbit13+dbit15+dbit16+dbit18+dbit21+dbit22+dbit23+dbit24+
				   dbit26+dbit27+dbit28+dbit30+dbit31+dbit33+dbit36+dbit37+dbit38+
				   dbit40+dbit41+dbit43+dbit46+dbit47+dbit49+dbit52) % 2) ) )
		
		Die_Id_chksum[EVs_site] = TRUE;
	    else Die_Id_chksum[EVs_site] = FALSE;
	    }
	    else // Simulation Mode
	    {
		Die_Id_lot      = 1234567;
		Die_Id_wafer    = 99;
		Die_Id_fab      = 9;
		Die_Id_x        = 999;
		Die_Id_y        = 999;
		Die_Id_resvcode = 99;
		Die_Id_tstcode  = 99;
		Die_Id_rambit   = 9;
		Die_Id_revcode  = 99;
		Die_Id_chksum   = TRUE;
	
	    }
	    /*	    fflush (stdout);
	    fprintf (stdout, "\nSite     : %d\nLot id   : %d\nWafer id : %d\nFab id   : %d\n",EVs_site, Die_Id_lot[EVs_site],Die_Id_wafer[EVs_site],Die_Id_fab[EVs_site]);
	    fflush (stdout);*/
	    set_active_sites(present_sites, __FILE__, __LINE__, "Imeas_reset");
	} // End of site loop
	//---- Re-activate sites:

	
	//----- Successful completion:
	EVm_MF_conclusion();
	return(MF_result);
} // TIRead_Die_Id::Execute

//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################
boolean TIRead_Die_Id::ParamCheck(void) {
    
    if (DieID_UserArray.IsValid()) {
	    if(DieID_UserArray.GetNumPoints() > Maxbit) {
	        EVm_error("User dieID array has more than 64 cells. It needs to be exactly 64 cells.", __FILE__, __LINE__);
	        return(PARAM_FAIL);
	    }	
	    else if (DieID_UserArray.GetNumPoints() < Maxbit) {
	        EVm_error("User dieID array has less than 64 cells. It needs to be exactly 64 cells.", __FILE__, __LINE__);
	        return(PARAM_FAIL);
	    }
    }
    return(TRUE);
} // TIRead_Die_Id::ParamCheck

//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#                                                                       #
//#########################################################################
const char* TIRead_Die_Id::CompileDate(void) {

    return( __DATE__ " " __TIME__ );
} // TIRead_Die_Id::CompileDate

