 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIRead_Efuse_Chain.cxx                
        VERSION NO.     : 1.17
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 09/23/08 15:54:21
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIRead_Efuse_Chain.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIRead_Efuse_Chain.cxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     07/23/02    First release of TIRead_Efuse_Chain  ***/
/***  hho   1.2     11/12/02    Add the VX4 capability for log ptr   ***/
/***                            and memory fail log                  ***/
/***  hho   1.3     11/15/02    Update the filename code from NULL to **/
/***                            "" to work with VX4 OS               ***/
/***  hho   1.4     12/11/02    Revert to use NULL for the filename  ***/
/***                            for OS prior to VX4                  ***/
/***  hho   1.5     05/08/03    Change the method of string handling ***/
/***                            for Efuse_Chain and objectname to    ***/
/***                            be compatible with VX4 OS.           ***/
/***  hho   1.6    06/20/03     Disable TSSMODE to allow only SVM    ***/
/***                            pattern to be used with this test    ***/
/***                            method.                              ***/ 
/***  hho   1.7    11/05/03     Added the multi-site capability.     ***/
/***  hho   1.8    12/09/03     Remove the inttostr function and use ***/
/***                            sprintf statement instead of inttostr***/
/***  dvo   1.9    03/29/04     Fixes for R6 compiler                ***/
/***  hho   1.10   05/17/05     Add the register read for VX6/FX1.   ***/
/***                            Remove inttostr function declaration.***/
/***  hho   1.11   07/06/06     Add the Hex string output register.  ***/
/***                            Add dummy outputs for simulation mode.**/
/***  hho   1.12   07/21/06     Correct algorithm in PrintToHexStr fnc**/
/***                            Change the method of string handling ***/
/***                            to prevent string crashes.           ***/
/***  hho   1.13   08/15/06     Update the simulation value.         ***/
/***  hho   1.14   09/01/06     Move the declaration of HexStr       ***/
/***                            outside the site loop to prevent     ***/
/***                            crashes.                             ***/
/***                            Move the declaration & initialization***/
/***                            of word, maxword & address inside of ***/
/***                            the site loop to properly set the    ***/
/***                            value of word to prevent incorrect   ***/
/***                            output for 2nd site.                 ***/
/***                            Update PrintToHexStr to make the     ***/
/***                            string handling more robust.         ***/
/***  hho   1.15   09/01/06     Add the check to make sure dbit has  ***/
/***                            value of 0 or 1.                     ***/
/***  dvo   1.16   09/04/08     Fixes for R15.2.0 compatibility      ***/
/***  hho   1.17   09/23/08     To properly handle the single-pin    ***/
/***                            pingroup in R15.2 OS, use NumPins()  ***/
/***                            to determine the status of           ***/
/***                            serial_scan & use EVt_next_pin to get***/
/***                            1st pin in a single-pin pingroup.    ***/
/***********************************************************************/


//******************************************************************************
//
//  Author : Hong Ho and Ramana Rao, Date 07-23-02
//  Purpose: Custom Method to test the Read Efuse Chain for the TI test
//           programs.
//  History:
//	07-23-02  -HH-	First release of TIRead_Efuse_Chain.
//  11-12-02  -HH-  Add the VX4 capability for log ptr and memory fail log
//  11-15-02  -HH-  Update the filename code from NULL to "" to work with VX4 OS
//  12-11-02  -HH-  Revert to use NULL for the filename for OS prior to VX4
//  05-08-03  -HH-  Change the method of string handling for Efuse_Chain and 
//                  objectname to be compatible with VX4 OS.
//  06-20-03  -HH-  Disable TSSMODE to allow only SVM pattern to be used 
//                  with this test method.
//  11-05-03  -HH-  Mahesh added the multi-site capability.
//  12-09-03  -HH-  Remove the inttostr function and use sprintf statement instead 
//                  of inttostr.
//  05-17-05  -HH-  Add the register read for VX6/FX1. 
//                  Remove inttostr function declaration.
//  07-06-06  -HH-  Add the Hex string output register. 
//                  Add dummy outputs for simulation mode.
//  07-21-06  -HH-  Correct algorithm in PrintToHexStr fnc. 
//                  Change the method of string handling to prevent string crashes.
//  08-15-06  -HH-  Update the simulation value. 
//  09-01-06  -HH-  Move the declaration of HexStr outside the site loop to prevent
//                  crashes.
//                  Move the declaration & initialization of word, maxword & address 
//                  inside of the site loop to properly set the value of word to 
//                  prevent incorrect output for 2nd site.
//                  Update PrintToHexStr to make the string handling more robust.
//  09-01-06  -HH-  Add the check to make sure dbit has value of 0 or 1.
//  09-23-08  -HH-  To properly handle the single-pin pingroup in R15.2 OS, 
//                  use NumPins() to determine the status of serial_scan & 
//                  use EVt_next_pin to get 1st pin in a single-pin pingroup.
//******************************************************************************

#include "TIRead_Efuse_Chain.hxx"
#include "TIRead_Efuse_Chain.mid"
#include "tm_globals.hxx"

#define BUFFER_DATA_SIZE 1024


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
     for(  ii = strlen( dir ); ii > 0; ii-- )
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
   if( (log_file = fopen( pathname, "a+" ) ) == ( FILE* )NULL ) {  // Open file in append mode
     ( void )sprintf( EVt_msg, "Unable to open log file '%s'.", EV_NS( pathname ) );
     EVm_error( EVt_msg, file, line );
     return( NULL );
   }
   return( log_file );
} // End of EVt_open_out_file


static void PrintToHexStr(EV_String& str, int32 numbits, int32 *Word) {

  int32 tmpword = 0;
  int ii;
  int jj;
  
  if (numbits > 0) {
    str = "";
    for (ii=0; ii<numbits; tmpword=0) {
      for (jj=0; jj<32; jj++, ii++) { 
        if (ii < numbits) 
            tmpword |= (Word[ii] & 0x00000001) << (31-jj);
      }
      str.concatSprintf("%x-", tmpword);
    }
    //Remove the trailing '-' and add a '\n'
    int pos = str.locate('-', 0, 1);
    if(pos >= 0) str.truncate(pos);
  }
}

//################################################################# Execute
//#                                                                       #
//#  This is the actual main MicroFlowMethod function.                    #
//#                                                                       #
//#########################################################################

ev_multi_int32 TIRead_Efuse_Chain::Execute(void) {

//############## Run common initialization routine:
    if (!EVt_MF_initialization((evm_BaseMFMethod*)this, TM_FUNCTIONAL, "TIRead_Efuse_Chain"))
       return(PARAM_FAIL);

    boolean serial_scan = (boolean)(Readback_pins.NumPins() == 1);

    if (EVt_PARAM_CHECK_ON) {
       if (EVt_NUMBER_OF_PATTERN_STOPS == 0) {
           EVm_error("Pattern Sequence entry object is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
           return(PARAM_FAIL);
       }
	  //----- Check pattern indexes://Parameter check needs to be done after MF initialization 
       if ( EVm_invalid_pattern_index(First_word_index, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(Second_word_index_or_Start_cycle, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(Third_word_index, TRUE,__FILE__,__LINE__)
	     || !serial_scan && EVm_invalid_pattern_index(Fourth_word_index, TRUE,__FILE__,__LINE__))
           return( PARAM_FAIL ); 

	//----- Check additional errors, if enabled:
       if (serial_scan && (Second_word_index_or_Start_cycle == TR_NO_INT )) {
           EVm_error("Starting cycle is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
           return(PARAM_FAIL);
       }

	//----- Check limit pairs:
       if (!(Readback_pins.Valid())) {
           EVm_error("No Readback_pins specified.  They are required.", __FILE__, __LINE__);
           return(PARAM_FAIL);
       }

    } //end run-time param-check

    FILE* out_file;
    if( filename.isEmpty() == 0 )
      out_file = EVt_open_out_file( filename, __FILE__, __LINE__ ); // output file for log
    else
      out_file = NULL;

   //############## Start the actual execution...
   ev_multi_evc_ArrayId  Efuse_Chain_data;
   ev_multi_int32        MF_result = (ev_multi_int32)PASS;
   ev_SiteIterator       EVs_ActiveIter(&EVs_ACTIVE_SITES);
   ev_SiteInfo           present_sites = EVs_ACTIVE_SITES;
   ev_SiteNumber         EVs_site;

   (void)Efuse_Chain_data.SetNumPoints(Max_bit); 
   int32 *Word = new int32[Max_bit];

// TSSMODE set Vx250 = 16 if the presvious pattern execution was DVM or Vx250 = 0 if the previous pattern execution as SVM.  This allows the test method to work with both DVM or SVM.
// boolean         Vx250 = (boolean)(read_int((reg_names)TSSMODE, "Read VX mode", __FILE__, __LINE__) & 0x10);


    for (EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
        set_active_sites(EVs_site, __FILE__, __LINE__, "TIRead_Efuse_Chain");

        int   word = 0;       
        int   maxword = 4;
        int   address;


//----  Loop through the 3 locations and extract the data:
        while (word < maxword && EVt_CONNECTED_TO_TESTER) {
            switch (word){
                case 0:address=First_word_index;break;
                case 1:address=Second_word_index_or_Start_cycle;break;
                case 2:address=Third_word_index;break;
                case 3:address=Fourth_word_index;break;
            }
            execute_patterns(address, TRUE, "Step to failing vector", __FILE__, __LINE__);
         //   test_patterns(address, EV_PATT_NORM, EV_EX_PASS, TR_NO_INT, TR_NO_FLOAT,"Step to failing vector" , __FILE__, __LINE__);   // etic_test_patterns will print pattern failure to dataviewer - not recommended.

//---- Read log memory for fails:
            if (serial_scan) {
                evc_Pgid Readback_serial_pin = EVt_next_pin(Readback_pins, 0);
                int vector = Second_word_index_or_Start_cycle; /* For scan mode we need to know where the data actually starts and we borrow this parameter for this */
                for (int bit_counter = 0; bit_counter < Max_bit; bit_counter++) { 

#if defined (VX250) || defined (VX500)
                    write_int((reg_names)FALOGP, Readback_serial_pin, (vector + bit_counter), "Set RLM pointer", __FILE__, __LINE__);
                    ev_multi_int tmp_resplog = read_int((reg_names)FALOGD, Readback_serial_pin, "Read RLM", __FILE__, __LINE__);  // 8 tester cycles
                    int          resplog_8cycles = tmp_resplog[EVs_site];
                    int          shift = ((vector + bit_counter ) % 8) * 4;  // 8 cycles per read, 4 bits per cycle
                    int          resplog_1cycle = (resplog_8cycles >> shift) & 0x3;   // 1 tester cycle (2 dut cycles in vx250) only care on 2 LSB
            //---- Debug        fprintf(stdout,"COUNT=%d,VECTOR=%d,READ=%08x, BIT=%d, SHIFT=%d\n",bit_counter,(vector + bit_counter) % 1024,resplog_8cycles,resplog_1cycle,shift);
                    if (resplog_1cycle != 0)
                         Efuse_Chain_data.SetIntValue(1, bit_counter, EVs_site);
                    else Efuse_Chain_data.SetIntValue(0, bit_counter, EVs_site);

// Disable the capability of response log the die id data with DVM
//          if (resplog_1cycle==0x2 && (!Vx250 || (resplog_1cycle & ((vector % 1) ? 0x2 : 0x1))))
//                Efuse_Chain_data.SetIntValue(1, bit_counter, EVs_site);
//          else  Efuse_Chain_data.SetIntValue(0, bit_counter, EVs_site);
#elif defined (VX4)
                    write_int((reg_names)LGPTR, Readback_serial_pin, (vector + bit_counter), "Set RLM pointer", __FILE__, __LINE__);
                    ev_multi_int tmp_resplog = read_int((reg_names)FAILSD8, Readback_serial_pin, "Read RLM", __FILE__, __LINE__);  // 8 channels information
                    int          resplog_8channels = tmp_resplog[EVs_site];
                    int          tester_channel = Readback_serial_pin.GetTCNum (EVs_site);
                    int          shift = (tester_channel % 8) * 4;  // 8 channels per read, 4 bits per cycle, only lower 2 bits set
                    int          resplog_1cycle = (resplog_8channels >> shift) & 0x3;   // 1 tester cycle (1 dut cycles in vx250 as well) only care on 2 LSB
		    //---- Debug        fprintf(stdout,"COUNT=%d,VECTOR=%d,READ=%08x, BIT=%d, SHIFT=%d\n",bit_counter,(vector + bit_counter) % 1024,resplog_8channels,resplog_1cycle,shift);
                    if (resplog_1cycle != 0)
                         Efuse_Chain_data.SetIntValue(1, bit_counter, EVs_site);
                    else Efuse_Chain_data.SetIntValue(0, bit_counter, EVs_site);
#elif defined (VX6)
                    write_int((reg_names)LGPTR, Readback_serial_pin, (vector + bit_counter), "Set RLM pointer", __FILE__, __LINE__);
                    ev_multi_int tmp_resplog = read_int((reg_names)FAILSD8, Readback_serial_pin, "Read RLM", __FILE__, __LINE__);  // 8 channels information
                    int          resplog_8channels = tmp_resplog[EVs_site];
                    int          tester_channel = Readback_serial_pin.GetTCNum (EVs_site);
                    int          shift = (tester_channel % 8) * 4;  // 8 channels per read, 4 bits per cycle, only lower 2 bits set
                    int          resplog_1cycle = (resplog_8channels >> shift) & 0xF;   // 1 tester cycle (1 dut cycles in vx250 as well) only care on 2 LSB
		    //---- Debug        fprintf(stdout,"COUNT=%d,VECTOR=%d,READ=%08x, BIT=%d, SHIFT=%d\n",bit_counter,(vector + bit_counter) % 1024,resplog_8channels,resplog_1cycle,shift);
                    if (resplog_1cycle != 0)
                         Efuse_Chain_data.SetIntValue(1, bit_counter, EVs_site);
                    else Efuse_Chain_data.SetIntValue(0, bit_counter, EVs_site);
		    
#endif
	            }
                break;  // Only runs the pattern once
            } // end if(serial_scan)

            else {
                int vector = read_int((reg_names)TSTCA, "Read test count", __FILE__, __LINE__);
                for (int pin_counter = 0; pin_counter < Readback_pins.NumPins(); pin_counter++) {
                    evc_Pgid pin = EVt_next_pin(Readback_pins, pin_counter);

#if defined (VX250) || defined (VX500)
                    write_int((reg_names)FALOGP, pin, (vector-1), "Set RLM pointer", __FILE__, __LINE__);
                    ev_multi_int tmp_resplog = read_int((reg_names)FALOGD, pin, "Read RLM", __FILE__, __LINE__);  // 8 tester cycles
                    int          resplog_8cycles = tmp_resplog[EVs_site];
                    int          shift = ((vector - 1) % 8) * 4;  // 8 cycles per read, 4 bits per cycle
                    int          resplog_1cycle = (resplog_8cycles >> shift) & 0x3;   // 1 tester cycle (2 dut cycles in vx250) only care on 2 LSB
		    //---- Notice that D15=msb...D0=lsb so array[15]=D15, array[14]=D14, array[0]=D0, ect...
		    //printf("DEBUG: resplog_1cycle,resplog_8cycles = %d,%d\n",resplog_1cycle,resplog_8cycles);
                    if (resplog_1cycle != 0)
                         Efuse_Chain_data.SetIntValue(1, pin_counter+word*(Max_bit/maxword), EVs_site);
                    else Efuse_Chain_data.SetIntValue(0, pin_counter+word*(Max_bit/maxword), EVs_site);

// Disable the capability of response log the die id data with DVM
//                    if (resplog_1cycle && (!Vx250 || (resplog_1cycle & ((vector % 1) ? 0x2 : 0x1))))
//                         Efuse_Chain_data.SetIntValue(1, pin_counter+word*(Max_bit/maxword), EVs_site);
//                    else Efuse_Chain_data.SetIntValue(0, pin_counter+word*(Max_bit/maxword), EVs_site);

#elif defined (VX4)
                    write_int((reg_names)LGPTR, pin, (vector-1), "Set RLM pointer", __FILE__, __LINE__);
                    ev_multi_int tmp_resplog = read_int((reg_names)FAILSD8, pin, "Read RLM", __FILE__, __LINE__);  // 8 channels information
                    int          resplog_8channels = tmp_resplog[EVs_site];
                    int          tester_channel = pin.GetTCNum (EVs_site);
                    int          shift = (tester_channel % 8) * 4;  // 8 channels per read, 4 bits per cycle, only lower 2 bits set
                    int          resplog_1cycle = (resplog_8channels >> shift) & 0x3;   // 1 tester cycle (1 dut cycles in vx250 as well) only care on 2 LSB
		    //---- Notice that D15=msb...D0=lsb so array[15]=D15, array[14]=D14, array[0]=D0, ect...
		    //printf("DEBUG: resplog_1cycle,resplog_8channels = %d,%d\n",resplog_1cycle,resplog_8channels);
                    if (resplog_1cycle != 0)
                         Efuse_Chain_data.SetIntValue(1, pin_counter+word*(Max_bit/maxword), EVs_site);
                    else Efuse_Chain_data.SetIntValue(0, pin_counter+word*(Max_bit/maxword), EVs_site);
#elif defined (VX6)
                    write_int((reg_names)LGPTR, pin, (vector-1), "Set RLM pointer", __FILE__, __LINE__);
                    ev_multi_int tmp_resplog = read_int((reg_names)FAILSD8, pin, "Read RLM", __FILE__, __LINE__);  // 8 channels information
                    int          resplog_8channels = tmp_resplog[EVs_site];
                    int          tester_channel = pin.GetTCNum (EVs_site);
                    int          shift = (tester_channel % 8) * 4;  // 8 channels per read, 4 bits per cycle, only lower 2 bits set
                    int          resplog_1cycle = (resplog_8channels >> shift) & 0xF;   // 1 tester cycle (1 dut cycles in vx250 as well) only care on 2 LSB
		    //---- Notice that D15=msb...D0=lsb so array[15]=D15, array[14]=D14, array[0]=D0, ect...
		    //printf("DEBUG: resplog_1cycle,resplog_8channels = %d,%d\n",resplog_1cycle,resplog_8channels);
                    if (resplog_1cycle != 0)
                         Efuse_Chain_data.SetIntValue(1, pin_counter+word*(Max_bit/maxword), EVs_site);
                    else Efuse_Chain_data.SetIntValue(0, pin_counter+word*(Max_bit/maxword), EVs_site);
	    
#endif
                }
                word++;
            }
        } // End of while.
    } // End of site loop


    set_active_sites(present_sites, __FILE__, __LINE__, "TIRead_Efuse_Chain");
    char *objectname = new char[40];
    objectname[0] = '\0';
    EVO_MicroFlow* MicroFlowObj = (EVO_MicroFlow*) EV_CURTP -> GetActiveMicroFlow();
    int row = evc_RunTime:: GetActiveMicroFlowRow();
    sprintf (objectname, "%s",EV_NS(MicroFlowObj -> GetName()));

 
    char  start_date_stamp[25] = "";
    time_t start_time = time( ( time_t * )0 );
    struct tm *sts = localtime( &start_time );
    strftime( start_date_stamp, sizeof( start_date_stamp ), "%a %b %d %T %Y", sts );

    if(Datalog){
       fprintf(stdout,"\n*********************************Efuse_Chain data***********************\n");
       fprintf(stdout,"Efuse Chain Microflow object name   : %s\n",EV_NS(objectname));
       fprintf(stdout,"Microflow Row no                    : %d\n", row);
       fprintf(stdout,"**************************************************************************\n");
    }
    if(out_file != NULL) {
       fprintf(out_file,"\n*********************************Efuse_Chain data***********************\n");
       fprintf(out_file,"Efuse Chain Microflow object name   : %s\n",EV_NS(objectname));
       fprintf(out_file,"Microflow Row no                    : %d\n", row);
       fprintf(out_file,"Operator time                       : %s\n", start_date_stamp);
       fprintf(out_file,"***************************************************************************\n");
    }

    EV_String HexStr("");
    
    for ( EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {

        set_active_sites(EVs_site, __FILE__, __LINE__, "TIRead_Efuse_Chain");

        if (Datalog) {
          fflush(stdout);
          fprintf(stdout,"Site %d: ", EVs_site);
        }
        if(out_file != NULL) {
          fflush(stdout);      
          fprintf(out_file,"Site %d: ", EVs_site);
        }

        if (!EVt_CONNECTED_TO_TESTER) { // simulation mode   
          Efuse_Chain[EVs_site] = "10101011110011011110111100000000";
          HexReg[EVs_site] = "0xABCD-EF00";
        }
        else { // EVt_CONNECTED_TO_TESTER 

          HexReg[EVs_site] = "0x";
          Efuse_Chain[EVs_site] = "";
          char temp_reg_str[2] = "";
          int32 dbit = 0;
        
          for (int32 bit_cntr = 0; bit_cntr < Max_bit; bit_cntr++) {
              strcpy(temp_reg_str, "");
              dbit = (int)Efuse_Chain_data.GetFloatValue(bit_cntr, EVs_site);
              if(( dbit == 0 ) || ( dbit == 1 )) {
                Word[bit_cntr] = dbit;
                sprintf(temp_reg_str, "%d", dbit);
              } 
              else {
                printf("dbit is too big...<%d\t%x>\n",dbit,dbit);
                dbit = 0;
                Word[bit_cntr] = dbit;
                sprintf(temp_reg_str, "%d", dbit);
              }
              Efuse_Chain[EVs_site] += temp_reg_str;
          }

          PrintToHexStr(HexStr, Max_bit, Word);
          HexReg[EVs_site] += HexStr.getSafeString();
       
        } // EVt_CONNECTED_TO_TESTER 
        
     
        printf("%s\n", HexReg[EVs_site].getSafeString());
          
        for (int32 bit_cntr = 0; bit_cntr < Max_bit; bit_cntr++) {
          if (Datalog) {
             fprintf(stdout,"%c", Efuse_Chain[EVs_site][bit_cntr]); 
             if (Max_bit == (bit_cntr +1)) fprintf(stdout, "\n");
          }
          if (out_file != NULL) {
             fprintf(out_file,"%c", Efuse_Chain[EVs_site][bit_cntr]); 
             if (Max_bit == (bit_cntr +1)) fprintf(out_file, "\n");
          }
        }
    } // end Site loop

    delete [] Word;              
    set_active_sites(present_sites, __FILE__, __LINE__, "TIRead_Efuse_Chain");	 
    if( out_file != ( FILE* )NULL ) { fclose( out_file ); }
    if(objectname != NULL)  delete objectname;
    
    
    //----- Successful completion:
    EVm_MF_conclusion();
    return(MF_result);

} // TIRead_Efuse_Chain::Execute

//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################
boolean TIRead_Efuse_Chain::ParamCheck(void) {
    
      if (Max_bit == TR_NO_INT ) {
          EVm_error("Efuse chain length is not specified.\n\tIt is required to perform this test.", __FILE__, __LINE__);
          return(PARAM_FAIL); 
      }
      return(TRUE);
} // TIRead_Efuse_Chain::ParamCheck

//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#                                                                       #
//#########################################################################
const char* TIRead_Efuse_Chain::CompileDate(void) {

    return( __DATE__ " " __TIME__ );
} // TIRead_Efuse_Chain::CompileDate

