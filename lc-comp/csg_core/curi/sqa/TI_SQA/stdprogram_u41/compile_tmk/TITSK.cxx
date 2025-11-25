static char TITSK_cxx_Sccs_Id[80] = "@(#) TITSK.cxx 1.15 11/29/12 14:31:28   c TI";

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TITSK.cxx                
        VERSION NO.     : 1.15
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 09/09/08 08:01:10
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TITSK.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TITSK.cxx                        ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***        1.2     04/27/00    Make SCCS char unique                ***/
/***  bp    1.3     06/16/00    Changes to wait for ACK/NAK from TW  ***/
/***  dvo   1.4     04/03/01    Changes to eliminate R10.8 warnings  ***/
/***  sa    1.5     04/20/01    Changes for stability in EBT         ***/
/***  dvo   1.6     05/10/01    Eliminate R10.8 warning              ***/
/***  dvo   1.7     06/14/01    Add ExtIntfCommand functions         ***/
/***  dvo   1.8     03/29/04    Declare site (R6 compiler)           ***/
/***  dvo   1.9     03/29/04    Declare site (R6 compiler)           ***/
/***  dvo   1.10    04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***  dvo   1.11    04/01/04    Change loop variable decs to maintain***/
/***                            R6 and pre-R6 compatibility          ***/
/***  dvo   1.12    04/02/04    More compatibility work              ***/
/***  dvo   1.13    05/04/06    Linux compile updates                ***/
/***  dvo   1.14    09/04/08    Changes for R15.2.0 compatibility    *
/***  dvo   1.15    09/09/08    Remove unneeded include ev_iostream.h***/
/***                                                                 ***/
/***********************************************************************/


/*

    Copyright (c) ANDO Electric Corporation
	ALL RIGHT RESERVED

This software is protected by the copyright law as an unpublished work.

This software is proprietary, trade secret and confidential information of
ANDO Electric Corporation and may be disclosed and used only as authorized
in a license agreement authorizing and controlling such use and disclosure.

		ANDO Electeic Corporation
		19-7, KAMATA 4-CHOME, OTA-KU
		TOKYO, 144 JAPAN

		Date	: 20-Mar-1995
		Author	: H.Mase

LTX Co. ltd.
		12.Oct.95  Add Printf for DEBUG.
        25.Jan.96  Change for Multi-site.
        04.Mar.97  JCP Added STB code of 100 so the default message "Illegal STB code
                   from prober" won't display for test complete.
        09-11-97  -JCP-  Changed GetSelectedSites() to GetLocalSelectedSites()
                         in EndOfTest to reduce test time.
        09-22-97  -LDO-  Updated EIM to truly handle Multi-Site probing.
                         Inserted more comments in code for clarity.  Updated the
                         ExtIntfInit procedure to initialize the OccupiedSites and
                         changed multi_number and Coordinate_offset information to
                         correspond to actual site number...consistent with enVision
                         programming standards.  The maximum hardware bin
                         supported in binary category mode is 32 (0...31).  If the
                         hard_bin message returned from enVision is greater than
                         31, then the bin will default to 31.  The method will
                         now be consistent with other EIM standards.  Added
                         support for additional multi-site orientations now
                         available from TSK.  Corrected LOCATION# = 52 to a 14-site
                         identifier per TSK documentation, 52 was coded as a 4-site
                         configuration in the original code.
        03-25-98  -LDO-  Corrected fprintf in On-wafer request command error checking
	                 code which causes the Ev_exec to crash.  The string and
			 integer information were reversed. Improved error reporting
			 from Illegal STB code from prober message for debug purposes.
			 Added STB code of 85 to correct "Illegal STB
			 code from prober" message during a prober stop condition.
			 Also updated the message for STB code 90, which occurs as a
			 result of a STOP command being received.  Corrected STB 91
			 code handling for prober restart condition.  The STB 91
			 condition was not previously supported.  Added STB 64 support
			 to prevent Illegal STB code from prober message.  Added STB 75
			 support to prevent Illegal STB code from prober message. Added
			 comments for the Error code format from STB 76.
        10-09-98  -LDO-  Added support for Lot ID and Wafer ID codes read from prober
                         to be passed back to enVision. There is caveat that has came to
                         light with STB code 91 that has proven to be a problem in some
                         scenarios. If the Prober is stopped during needle cleaning and
                         then restarted, then STB code 91 is issued from the prober. Now
                         there is a conflict in the manner that we handle STB code 91
                         from the prober because it is illegal to treat STB code 91 as
                         a Start_Test during needle cleaning. Further work with TSK
                         Engineering revealed that our handling of STB 91 was a reaction to
                         the STB sequence that occurs as a result of a Manual-End-Of-Test
                         at the prober. The present sequence that does occur on the prober
                         is 
                             Manual_EOT-->STB_90-->Prober_Start-->STB_85-->STB_91

                         The actual sequence that should occur per TSK Engineering
                         is
                             Manual_EOT-->STB_90-->Prober_Start-->STB_85-->STB_91-->STB_67

                         Notice that the present case is the missing "STB 67" code.
                         Therefore, the changes for STB 91 that were introduced in the
                         previous code revision have been removed to prevent the
                         potentially catastrophic condition of a pause during needle
                         clean and then restarting at the prober. TSK Engineering will
                         make a software change to their probers to prevent this scenario
                         from happening. In the normal case of Stop/Start actions at
                         the prober, independent of needle cleaning or probing, the conflict
                         will then no longer exist. Added support to call
                         ExtInfExit followed by ExtIntfInit for STB 75 (prober
                         initialization complete). This will ensure that the tester is
                         in sync with a prober reboot or power cycle off/on, provided the
                         tester EIM was still up and running during this scenario.
                         To recover from a potential pending SRQ that may have ocurred
                         prior to loading the EIM or sometime during ExtIntfInit, i.e.,
                         the prober has issued an SRQ service request that was not acted
                         upon by the tester, then the EIM will now call srq_reinterrupt()
                         prior to exiting ExtIntfInit. The reason this is necessary
                         is related to SRQ functionality described in the gpib.hxx include
                         file notes for srq_reinterrupt() released with enVision software.
                         To recover from a potential GPIB fault, i.e., the tester
                         will not talk data on the GPIB data lines but handles SRQ
                         servicing correctly, the code will now respond by executing a call
                         to the error() function and check for a potential fault. If a
                         fault exists, the message will be output by the "cerr" function.
                         Furthermore, a check is made in STB 85 and STB 90 SRQ handling to
                         clear the error if it exists. This situation could occur if
                         communications between the tester and prober were taking place
                         and somehow were broken, e.g., the GPIB cable was pulled loose
                         during handshaking or a pending SRQ from the prober is present
                         when the GPIB cable is connected and the tester EIM is running.
                         In this corrupt state, the prober and tester communications
                         "hang" and usually require a STOP action at the prober, through a
                         Stop button or Manual-End-of-Test. The tester EIM will now process
                         the STB 90 or STB 85 and check for this error condition. If an
                         error exists an attempt will be made to clear the error prior to
                         the next SRQ request from the prober. Improved the error message
                         reporting for a conflict condition in On-Wafer-Code data received
                         from the prober. Added the ability to set a boolean tsk_debug_to_file
                         and/or tsk_debug_to_stderr variable and output run-time logs to
                         a TSKLOG file in the /tmp directory or to the Xterm where enVision
                         was started. The default condition is no debug logging. Improved
                         the error message reporting for an invalid Location No. for Tester
                         (site configuration) received from the "H" command during ExtIntfInit.
                         A call to error() is now invoked during initialization to report
                         a GPIB error if it exists. This condition can occur if the GPIB
                         cable is not connected, the prober is not available, or the prober
                         has an invalid setup condition or LOCATION DT.-TYPE is not presently
                         supported. If the initialization error occurs because Foreman died,
                         then as Foreman comes back to life the fault will clear on the second
                         call Foreman re-start makes to ExtIntfInit. A check is now made
                         in ExtIntfInput to see if multi_number = 0. If multi_number = 0,
                         then a call to ExtIntfExit followed by ExtIntfInit will occur to
                         ensure that the EIM is really initialized correctly. A message is
                         sent to stderr to indicate a successful GPIB initilization. I have
                         not handled a case where enVision has been loaded with less sites
                         than the prober is configured for because I see this as a gross
                         procedural error that is not worth the effort to code for. Added
                         the include type definitions to <sys/stat.h> and <sys/types.h> to
                         allow the chmod command to compile properly. Added checks on
                         wafer_ID and lot_number to make sure NULL is not passed back to
                         enVision.
        10-26-98  -LDO-  There are circumstances in which the TSK prober and the tester
                         hang after running successfully. In all cases, external GPIB equipment
                         has shown that the TSK can take as high as 1.5 seconds to respond to
                         GPIB queries or between sequential Service Requests.  The default
                         Time-Out for all the underlying GPIB drivers (gpib.hxx) has the
                         Time-Out default set to 1.0 seconds. Clearly, this time is inadequate
                         for TSK behavior. Now there is a call to the timeout() function
                         in ExtIntfInit to program the Time-Out setting to 5.0 seconds. This
                         Time-Out is at least three times longer than our empirical data
                         indicates. After testing this 5.0 second time against our Customer
                         Site experiencing these GPIB lock-ups, there were no lock-up
                         occurrences related to GPIB Time-Out errors. It is important to note
                         that this lengthy time the prober takes to respond to GPIB commands
                         could be construed as an LTX throughput problem since we observe
                         at least four GPIB handshakes with the prober when servicing a
                         Start-Test (Q, O, M, and STB 100). The worse-case time between
                         successive Start-Tests could be as high as 6.0 seconds just due to
                         the TSK prober overhead (assuming 1.5 seconds per response). It
                         is very important that User's do not confuse this TSK overhead
                         as LTX overhead in index time.
         27apr00  buddy  Hardcoded rotation value (ROT=2) into TestWare Write function.
                         Added hostnamestr char* to get tester name into testware by
                         calling enVision function "getTesterName(char * name)".
                         Added function TestWareRead to acknowledge TestWare responses.
         09feb01  NPS    Added changes for listen_message[] buffer increase from 22 to 50.
                         Added changes for wafer_ID to force 15 char length terminated with
                         0xd and 0xa.  Also added translation routine to convert up, down,
                         left, right to 0, 1, 2, 3 for TI's Test Ware product.
	13FEB01 scott_anderson@ltx.com
		  	 added  "program->clearStatus();"call before each "program->" call
			 to verify that socket is clear.  Added error checking after each
			 "program->" call.  Added "case 91:" to start cases.  Added "case 88
			 & case 91 to program->start() call.  Removed case 91 as error.  
			 Case 1100 & case 76 now cause error message to pop up asking they 
			 be set to zero on TSK prober to prevent GPIB hangups, then send stop
  			 to TSK.  Made modifiations to wafer_ID and rotation routines.
     
*/
/*****************************************************************************************

  Module : TITSK.cxx
  Purpose: ExternalInterface file TITSK

 *****************************************************************************************/

#include <stdio.h>
#include <string.h>
#include <gpib.hxx>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/param.h>
#include <tm_globals.h>

const int MAX_SITE = 64;
const int MAX_SITE_PLUSONE = MAX_SITE + 1;

#include "TITSK.hxx"
#include "TITSK.mid"
#include "TestWare.hxx"



//********************************************************************************************
// init_local_member_data()
//*********************************************************************************************
void TITSK::init_local_member_data()
{

}
  
  

void TITSK::ExtIntfInit (ProgramControl *program, const int head)
{
  char    listen_message[198] ;
  int	  message_length ;

  eVt_time tsk_timeout = 5.0;

  wafer_name = new char[wafer_name_len];
  lot_number = new char[lot_number_len];
  wafer_ID = new char[wafer_name_len];
  error_text = new char[error_text_len];


  tsk_debug_to_file   = FALSE ;  // Set this to FALSE for normal operation. Variable in hxx.
  tsk_debug_to_stderr = FALSE ;  // Set this to FALSE for normal operation. Variable in hxx.

  tsktimeptr = &tsklogtime;

  first_die = TRUE;  // set it here as in R6.

  if ( tsk_debug_to_file )
    {
      tsklogptr = fopen ( "/tmp/TSKLOG", "w" ) ; // Open a new file for writing. FILE pointer in hxx.

      if (tsklogptr == NULL )    // Cannot create the TSKLOG file.
	{ 
	  cerr << "TITSK : Error creating \"TSKLOG\" file. Will write to stderr instead!!!\n" ;
	  tsklogptr = stderr ; // Point to stderr when file creation problems exist.
	} // if (tsklogptr == NULL )

      if ( tsklogptr != stderr ) // If TSKLOG file never opened, then don't chmod it.
	{
	  chmod ("/tmp/TSKLOG", 00666) ; // Change file permissions to to prevent User-to-User problems.
	} // if ( tsklogptr != stderr )          
      
      time ( tsktimeptr ) ;
      fprintf ( tsklogptr, "\n%sTITSK::File creation date", ctime ( tsktimeptr ) ) ;
      fflush ( tsklogptr ) ;
 
    } // if ( tsk_debug_to_file )

  fprintf (stderr, "\n\n ExtIntfInit!!!!\n") ;   //*** 12.Oct.95 LTX Japan

  tsk_gpib = new eVt_gpib( eV_gpib_ph_bus, head, head, this) ;	// create the GPIB object
  wafer_total = 0 ;
  multi_number = 0 ;     // Initialize multi-site definition.  Variable now in hxx.
  initDone = TRUE;

  if ( !tsk_gpib->initialize( ) )
    {
      cerr << "Error in initializing GPIB controller for TITSK prober.\n" ;
    }        // if ( !tsk_gpib->initialize( ) )

  if ( tsk_debug_to_file )
    {
      time ( tsktimeptr ) ;
      fprintf ( tsklogptr, "\n%sTITSK::tsk_gpib->initialize( )\n", ctime ( tsktimeptr ) ) ;
      fflush ( tsklogptr ) ;
    } // if ( tsk_debug_to_file )
  if ( tsk_debug_to_stderr )
    {
      time ( tsktimeptr ) ;
      fprintf ( stderr, "\n%sTITSK::tsk_gpib->initialize( )\n", ctime ( tsktimeptr ) ) ;
    } // if ( tsk_debug_to_stderr )

  tsk_gpib->timeout ( tsk_timeout ) ;  // Extend the GPIB time-out for TSK prober behavior.
      if ( tsk_debug_to_file )
      {
        time ( tsktimeptr ) ;
        fprintf ( tsklogptr, "%sTITSK::tsk_gpib->timeout( %.2f seconds)\n", ctime ( tsktimeptr ), (float) tsk_timeout ) ;
        fflush ( tsklogptr ) ;
      } // if ( tsk_debug_to_file )
      if ( tsk_debug_to_stderr )
      {
        time ( tsktimeptr ) ;
        fprintf ( stderr, "%sTITSK::tsk_gpib->timeout( %.2f seconds )\n", ctime ( tsktimeptr ), (float) tsk_timeout ) ;
      } // if ( tsk_debug_to_stderr )

  tsk_gpib->remote_enable( ) ;    // Assert the REN line.
  if ( tsk_debug_to_file )
    {
      time ( tsktimeptr ) ;
      fprintf ( tsklogptr, "%sTITSK::tsk_gpib->remote_enable( )\n", ctime ( tsktimeptr ) ) ;
      fflush ( tsklogptr ) ;
    } // if ( tsk_debug_to_file )
  if ( tsk_debug_to_stderr )
    {
      time ( tsktimeptr ) ;
      fprintf ( stderr, "%sTITSK::tsk_gpib->remote_enable( )\n", ctime ( tsktimeptr ) ) ;
    } // if ( tsk_debug_to_stderr )
 

  // Initialize OccupiedSites array, and Coordinate_offset array.
  int site;
  for ( site = 0; site <= MAX_SITE; site++)
    {
      Coordinate_offset[site].X = 0 ;
      Coordinate_offset[site].Y = 0 ;
    }

  program->clearStatus(); // clear socket
  num_loaded_sites = program->getNumberOfLoadedSites();
  if(program->getStatus() != EVXA::OK) {
	fprintf ( stderr,"Error get number of loaded sites");
	program->clearStatus();
      }

  program->clearStatus(); // clear socket
  loaded_sites = program->getLoadedSites();
  if(program->getStatus() != EVXA::OK) {
	fprintf ( stderr,"Error get loaded sites");
	program->clearStatus();
      }

  use_talk( "H" ) ;
  tsk_gpib->listen( listen_message , message_length ) ;		// Read site configuration information
  if ( tsk_debug_to_file )
    {
      time ( tsktimeptr ) ;
      fprintf ( tsklogptr, "%sTITSK::tsk_gpib->listen( \"H\" ) = %s\n", ctime ( tsktimeptr ), listen_message ) ;
      fflush ( tsklogptr ) ;
    } // if ( tsk_debug_to_file )
  if ( tsk_debug_to_stderr )
    {
      time ( tsktimeptr ) ;
      fprintf ( stderr, "%sTITSK::tsk_gpib->listen( \"H\" ) = %s\n", ctime ( tsktimeptr ), listen_message ) ;
    } // if ( tsk_debug_to_stderr )

  error_exists = tsk_gpib->error( error_code, error_text, TRUE ) ;    // Check to see if an internal GPIB error exists.
  if ( error_exists )    // An internal GPIB error exists.
    {
      initDone = FALSE;
      cerr << "TITSK : " << error_text << "... The error_code is = " << error_code << "\n";
      if ( tsk_debug_to_file )
	{
	  time ( tsktimeptr ) ;
	  fprintf ( tsklogptr,
		    "%sTITSK::tsk_gpib->error( error_code, error_text ) is CODE = %d, TEXT = %s\n", ctime ( tsktimeptr ),
		    error_code, error_text ) ;
	  fflush ( tsklogptr ) ;
	} // if ( tsk_debug_to_file )
    } // if ( error_exists )

  //  The channel location number is stored in message elements 1 and 2, or
  //  in other words, the second and third array locations.  These two
  //  elements return the TSK prober's LOCATION DT-Type number.  Furthermore,
  //  element 1 can be alphabet or numeric, and element 2 can only be numeric.
  //  To understand the number returned, the following table should help 
  //  explain the decoding.

  //  If   0 <= LOCATION# <=  99, then 00 <= LOCATION DT-Type <= 99.
  //  If 100 <= LOCATION# <= 109, then A0 <= LOCATION DT-Type <= A9.
  //  If 110 <= LOCATION# <= 119, then B0 <= LOCATION DT-Type <= B9.
  //  If 120 <= LOCATION# <= 129, then C0 <= LOCATION DT-Type <= C9.
  //  If 130 <= LOCATION# <= 139, then D0 <= LOCATION DT-Type <= D9.
  //  If 140 <= LOCATION# <= 149, then E0 <= LOCATION DT-Type <= E9.
  //  If 150 <= LOCATION# <= 159, then F0 <= LOCATION DT-Type <= F9.
  //  If 160 <= LOCATION# <= 169, then G0 <= LOCATION DT-Type <= G9.
  //  If 170 <= LOCATION# <= 179, then H0 <= LOCATION DT-Type <= H9.
  //  If 180 <= LOCATION# <= 189, then I0 <= LOCATION DT-Type <= I9.
  //  If 190 <= LOCATION# <= 199, then J0 <= LOCATION DT-Type <= J9.
  //  If 200 <= LOCATION# <= 209, then K0 <= LOCATION DT-Type <= K9.
  //  If 210 <= LOCATION# <= 219, then L0 <= LOCATION DT-Type <= L9.
  //  If 220 <= LOCATION# <= 229, then M0 <= LOCATION DT-Type <= M9.
  //  If 230 <= LOCATION# <= 239, then N0 <= LOCATION DT-Type <= N9.
  //  If 240 <= LOCATION# <= 249, then O0 <= LOCATION DT-Type <= O9.
  //  If 250 <= LOCATION# <= 259, then P0 <= LOCATION DT-Type <= P9.
  //  If 260 <= LOCATION# <= 269, then Q0 <= LOCATION DT-Type <= Q9.
  //  If 270 <= LOCATION# <= 279, then R0 <= LOCATION DT-Type <= R9.
  //  If 280 <= LOCATION# <= 289, then S0 <= LOCATION DT-Type <= S9.
  //  If 290 <= LOCATION# <= 299, then T0 <= LOCATION DT-Type <= T9.
  //  If 300 <= LOCATION# <= 309, then U0 <= LOCATION DT-Type <= U9.
  //  If 310 <= LOCATION# <= 319, then V0 <= LOCATION DT-Type <= V9.
  //  If 320 <= LOCATION# <= 329, then W0 <= LOCATION DT-Type <= W9.
  //  If 330 <= LOCATION# <= 339, then X0 <= LOCATION DT-Type <= X9.
  //  If 340 <= LOCATION# <= 349, then Y0 <= LOCATION DT-Type <= Y9.
  //  If 350 <= LOCATION# <= 359, then Z0 <= LOCATION DT-Type <= Z9.
  //  If 360 <= LOCATION# <= 369, then a0 <= LOCATION DT-Type <= a9.
  //  If 370 <= LOCATION# <= 379, then b0 <= LOCATION DT-Type <= b9.
  //  If 380 <= LOCATION# <= 389, then c0 <= LOCATION DT-Type <= c9.
  //  If 390 <= LOCATION# <= 399, then d0 <= LOCATION DT-Type <= d9.
  //  If 400 <= LOCATION# <= 409, then e0 <= LOCATION DT-Type <= e9.
  //  If 410 <= LOCATION# <= 419, then f0 <= LOCATION DT-Type <= f9.
  //  If 420 <= LOCATION# <= 429, then g0 <= LOCATION DT-Type <= g9.
  //  If 430 <= LOCATION# <= 439, then h0 <= LOCATION DT-Type <= h9.
  //  If 440 <= LOCATION# <= 449, then i0 <= LOCATION DT-Type <= i9.
  //  If 450 <= LOCATION# <= 459, then j0 <= LOCATION DT-Type <= j9.
  //  If 460 <= LOCATION# <= 469, then k0 <= LOCATION DT-Type <= k9.
  //  If 470 <= LOCATION# <= 479, then l0 <= LOCATION DT-Type <= l9.
  //  If 480 <= LOCATION# <= 489, then m0 <= LOCATION DT-Type <= m9.
  //  If 490 <= LOCATION# <= 499, then n0 <= LOCATION DT-Type <= n9.
  //  If 500 <= LOCATION# <= 509, then o0 <= LOCATION DT-Type <= o9.
  //  If 510 <= LOCATION# <= 519, then p0 <= LOCATION DT-Type <= p9.
  //  If 520 <= LOCATION# <= 529, then q0 <= LOCATION DT-Type <= q9.
  //  If 530 <= LOCATION# <= 539, then r0 <= LOCATION DT-Type <= r9.
  //  If 540 <= LOCATION# <= 549, then s0 <= LOCATION DT-Type <= s9.
  //  If 550 <= LOCATION# <= 559, then t0 <= LOCATION DT-Type <= t9.
  //  If 560 <= LOCATION# <= 569, then u0 <= LOCATION DT-Type <= u9.
  //  If 570 <= LOCATION# <= 579, then v0 <= LOCATION DT-Type <= v9.
  //  If 580 <= LOCATION# <= 589, then w0 <= LOCATION DT-Type <= w9.
  //  If 590 <= LOCATION# <= 599, then x0 <= LOCATION DT-Type <= x9.
  //  If 600 <= LOCATION# <= 609, then y0 <= LOCATION DT-Type <= y9.
  //  If 610 <= LOCATION# <= 619, then z0 <= LOCATION DT-Type <= z9.

  //  ASCII codes for digits  0-9 are integer 48-57 , or hexadecimal 0x30-0x39.
  //  ASCII codes for letters A-Z are integer 65-90 , or hexadecimal 0x41-0x5A.
  //  ASCII codes for letters a-z are integer 97-122, or hexadecimal 0x61-0x7A.

  int site_configuration = 0;  // Initialize the site_configuration value.

  if ((listen_message[1] >= 0x30) && (listen_message[1] <= 0x39))
    {  // Change ASCII to integer for LOCATION DT-Type 0-99.  0x30 is decimal 48.
      site_configuration = (listen_message[1] - 0x30) * 10 +
	(listen_message[2] - 0x30) ;
    }
  else if ((listen_message[1] >= 0x41) && (listen_message[1] <= 0x5A))
    {  // Change ASCII to integer for LOCATION DT-Type 100-359.  0x37 is decimal 55.
      site_configuration = (listen_message[1] - 0x37) * 10 +
	(listen_message[2] - 0x30) ;
    }
  else if ((listen_message[1] >= 0x61) && (listen_message[1] <= 0x7A))
    {  // Change ASCII to integer for LOCATION DT-Type 360-619.  0x3D is decimal 61.
      site_configuration = (listen_message[1] - 0x3D) * 10 +
	(listen_message[2] - 0x30) ;
    }
  else
    {  // Unknown LOCATION DT-Type defined.

      cerr << "TITSK : The tester GPIB initialization was unsuccessful... " << "\n";
      fprintf(stderr, 
	      "TITSK : Invalid LOCATION No. for Tester received from prober = %c%c\n",
	      listen_message[1], listen_message[2]);
      cerr << "TITSK : This is a CATASTROPHIC condition which must be corrected!!! " << "\n";
      cerr << "TITSK : The tester GPIB must be initialized successfully before testing may begin... " << "\n";
      error_exists = tsk_gpib->error( error_code, error_text, TRUE ) ;    // Check to see if an internal GPIB error exists.
      if ( error_exists )    // An internal GPIB error exists.
	{
	  cerr << "TITSK : The source of the " << error_text << " fault must be corrected first... " << "\n";
	  if ( tsk_debug_to_file )
	    {
	      time ( tsktimeptr ) ;
	      fprintf ( tsklogptr,
			"%sTITSK::tsk_gpib->error( error_code, error_text ) is CODE = %d, TEXT = %s\n", ctime ( tsktimeptr ),
			error_code, error_text ) ;
	      fflush ( tsklogptr ) ;
	    } // if ( tsk_debug_to_file )
	} // if ( error_exists )
      initDone = FALSE;
    }

  switch( site_configuration )
    { // The codes listed are TSK LOCATION# for site configurations.
      // The list is generated from the TSK User's Manual for Control Parameters.
      // The TSK must set the X/Y Increment values under BASIC OPERATIONAL PARAMETER
      // SETTINGS before setting the Multi Probing Setting.
      // The TSK User must set the DEVICE PARAMETER SETTINGS menu for Multi Probing
      // Setting to the correct orientation.  Also, the TSK Location No. for Tester
      // must be set LOCATION DT-Type displayed in the MULTI-SITE PROBING display.

    case  0 : multi_number = 1 ;			// Single site
      break ;
    case  1:
    case  2 :
    case  3 :
    case  4 :
    case  5 :
    case  6 :
    case  7 :
    case  8 :
    case  9 :
    case 10 :
    case 11 :
    case 12 :
    case 13 :
    case 14 :
    case 15 :
    case 16 :
    case 17 :
    case 18 :
    case 19 :
    case 20 :
    case 21 :
    case 22 :
    case 23 :
    case 24 : multi_number = 2 ;			// 2 sites multi
      break ;
    case 35 :
    case 36 :
    case 37 :
    case 38 :
    case 55 :
    case 56 :
    case 57 :
    case 58 : multi_number = 3 ;			// 3 sites multi
      break ;

    case 40 :
    case 41 :
    case 42 :
    case 43 :
    case 44 :
    case 45 :
    case 46 :
    case 47 :
    case 48 :
    case 49 :
    case 74 :
    case 75 :
    case 105:
    case 106:
    case 107:
    case 108:
    case 109:
    case 116: multi_number = 4 ;			// 4 sites multi
      break ;

    case 51 :
    case 53 : multi_number = 5 ;			// 5 sites multi
      break ;
    case 77 :
    case 78 :
    case 79 :
    case 80 : multi_number = 6 ;			// 6 sites multi
      break ;
    case 69 :
    case 81 :
    case 82 :
    case 83 :
    case 84 :
    case 85 :
    case 86 :
    case 87 :
    case 88 :
    case 90 :
    case 103:
    case 111:
    case 118:
    case 120:
    case 121:
    case 122:
    case 123:
    case 124:
    case 129: multi_number = 8 ;			// 8 sites multi
      break ;
    case 27 :
    case 91 :
    case 92 :
    case 93 :
    case 94 : multi_number = 9 ;			// 9 sites multi
      break ;
    case 31 :
    case 33 :
    case 100: multi_number = 10 ;			// 10 sites multi
      break ;
    case 25 :
    case 28 :
    case 29 :
    case 30 :
    case 32 :
    case 67 :
    case 68 :
    case 101:
    case 119: multi_number = 12 ;			// 12 sites multi
      break ;
    case 52 :
    case 102:
    case 112:
    case 117: multi_number = 14 ;			// 14 sites multi
      break ;
    case 26 :
    case 34 :
    case 59 :
    case 60 :
    case 61 :
    case 62 :
    case 63 :
    case 64 :
    case 65 :
    case 66 :
    case 70 :
    case 76 :
    case 89 :
    case 104:
    case 113:
    case 114:
    case 115:
    case 125:
    case 126:
    case 127:
    case 128: multi_number = 16 ;			// 16 sites multi
      break ;
    case 95 :
    case 96 : multi_number = 18 ;			// 18 sites multi
      break ;
    case 98 : multi_number = 20 ;			// 20 sites multi
      break ;
    case 39 :
    case 110: multi_number = 28 ;			// 28 sites multi
      break ;
    case 50 :
    case 54 :
    case 71 :
    case 72 :
    case 130: multi_number = 32 ;			// 32 sites multi
      break ;
    case 97 : multi_number = 36 ;			// 36 sites multi
      break ;
    case 73 : multi_number = 64 ;			// 64 sites multi
      break ;
    default : multi_number = 1 ;			// Single site
      break ;
    }	// switch( site_configuration )

  //create site arrays
  OccupiedSites = new int[multi_number+1];
  selected_sites = new int[multi_number+1];
  x_coords = new int[multi_number+1];
  y_coords = new int[multi_number+1];

  int site_num;
  for(site_num=0; site_num<=multi_number; site_num++) {
    OccupiedSites[site_num] = 0;
    selected_sites[site_num] = 0;
    x_coords[site_num] = 0;
    y_coords[site_num] = 0;
  }

  for( site = 1 ; site <= multi_number ; site++ )	// site = actual site number
    { // Calculate coordinate offset information for the configured sites and save it.
      // The coordinate offset array element index [site] now matches the actual 
      // site it defines.  Note that the X-direction is assigned positive to the
      // right, and the Y-direction is assigned positive going down for the
      // calculations performed here.

      switch( site_configuration )
	{ // In this group, the die are all next to each other, inline, and only 1 coordinate away.
	case  0 : Coordinate_offset[site].X = 0 ;                  // Single die condition.
	  Coordinate_offset[site].Y = 0 ;
	  break ;
	case  1 :
	case 45 :
	case 55 : Coordinate_offset[site].X = (site-1) ;           // Diagonal, Right, Down
	  Coordinate_offset[site].Y = (site-1) ;
	  break ;
	case  2 :
	case 30 :
	case 38 :
	case 44 :
	case 62 :
	case 80 :
	case 84 :
	case 94 : Coordinate_offset[site].X = 0 ;                  // Vertical, Down
	  Coordinate_offset[site].Y = (site-1) ;
	  break ;
	case  3 :
	case 46 :
	case 56 : Coordinate_offset[site].X = (site-1) * -1 ;      // Diagonal, Left, Down
	  Coordinate_offset[site].Y = (site-1) ;
	  break ;
	case  4 :
	case 28 :
	case 31 :
	case 35 :
	case 41 :
	case 51 :
	case 77 :
	case 81 :
	case 91 : Coordinate_offset[site].X = (site-1) * -1 ;      // Horizontal, Left
	  Coordinate_offset[site].Y = 0 ;
	  break ;
	case  5 :
	case 47 :
	case 57 : Coordinate_offset[site].X = (site-1) * -1 ;      // Diagonal, Left, Up
	  Coordinate_offset[site].Y = (site-1) * -1 ;
	  break ;
	case  6 :
	case 32 :
	case 36 :
	case 42 :
	case 78 :
	case 82 :
	case 92 :
        case 115: Coordinate_offset[site].X = 0 ;                  // Vertical, Up
	  Coordinate_offset[site].Y = (site-1) * -1 ;
	  break ;
	case  7 :
	case 48 :
	case 58 : Coordinate_offset[site].X = (site-1) ;           // Diagonal, Right, Up
	  Coordinate_offset[site].Y = (site-1) * -1 ;
	  break ;
	case  8 :
	case 29 :
	case 33 :
	case 37 :
	case 43 :
	case 53 :
	case 61 :
	case 79 :
	case 83 :
	case 93 : Coordinate_offset[site].X = (site-1) ;           // Horizontal, Right
	  Coordinate_offset[site].Y = 0 ;
	  break ;
	  // This group is the remaining 2-site configurations.
	case  9 : Coordinate_offset[site].X = (site-1) * 2 ;       // Diagonal, Double Right, Single Down
	  Coordinate_offset[site].Y = (site-1) ;
	  break ;
	case 10 : Coordinate_offset[site].X = (site-1) * 2 ;       // Diagonal, Double Right, Double Down
	  Coordinate_offset[site].Y = (site-1) * 2 ;
	  break ;
	case 11 : Coordinate_offset[site].X = (site-1) ;           // Diagonal, Single Right, Double Down
	  Coordinate_offset[site].Y = (site-1) * 2 ;
	  break ;
	case 12 : Coordinate_offset[site].X = 0 ;                  // Vertical, Double Down
	  Coordinate_offset[site].Y = (site-1) * 2 ;
	  break ;
	case 13 : Coordinate_offset[site].X = (site-1) * -1 ;      // Diagonal, Single Left, Double Down
	  Coordinate_offset[site].Y = (site-1) * 2 ;
	  break ;
	case 14 : Coordinate_offset[site].X = (site-1) * -2 ;      // Diagonal, Double Left, Double Down
	  Coordinate_offset[site].Y = (site-1) * 2 ;
	  break ;
	case 15 : Coordinate_offset[site].X = (site-1) * -2 ;      // Diagonal, Double Left, Single Down
	  Coordinate_offset[site].Y = (site-1) ;
	  break ;
	case 16 : Coordinate_offset[site].X = (site-1) * -2 ;      // Horizontal, Double Left
	  Coordinate_offset[site].Y = 0 ;
	  break ;
	case 17 : Coordinate_offset[site].X = (site-1) * -2 ;      // Diagonal, Double Left, Single Up
	  Coordinate_offset[site].Y = (site-1) * -1 ;
	  break ;
	case 18 : Coordinate_offset[site].X = (site-1) * -2 ;      // Diagonal, Double Left, Double Up
	  Coordinate_offset[site].Y = (site-1) * -2 ;
	  break ;
	case 19 : Coordinate_offset[site].X = (site-1) * -1 ;      // Diagonal, Single Left, Double Up
	  Coordinate_offset[site].Y = (site-1) * -2 ;
	  break ;
	case 20 : Coordinate_offset[site].X = 0 ;                  // Vertical, Double Up
	  Coordinate_offset[site].Y = (site-1) * -2 ;
	  break ;
	case 21 : Coordinate_offset[site].X = (site-1) ;           // Diagonal, Single Right, Double Up
	  Coordinate_offset[site].Y = (site-1) * -2 ;
	  break ;
	case 22 : Coordinate_offset[site].X = (site-1) * 2 ;       // Diagonal, Double Right, Double Up
	  Coordinate_offset[site].Y = (site-1) * -2 ;
	  break ;
	case 23 : Coordinate_offset[site].X = (site-1) * 2 ;       // Diagonal, Double Right, Single Up
	  Coordinate_offset[site].Y = (site-1) * -1 ;
	  break ;
	case 24 : Coordinate_offset[site].X = (site-1) * 2 ;       // Horizontal, Double Right
	  Coordinate_offset[site].Y = 0 ;
	  break ;
	  // This group is the remaining 4-site configurations.
	case 40 : Coordinate_offset[site].X = (site-1) / 2 ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	case 49 : Coordinate_offset[site].X = (site-1) % 2 ;
	  Coordinate_offset[site].Y = (site-1) / 2 ;
	  break ;
	case 74 : Coordinate_offset[site].X = (site-1) ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	case 75 : Coordinate_offset[site].X = (site-1) % 2 ;
	  Coordinate_offset[site].Y = (site-1) ;
	  break ;
	case 105: if (site <= 2)
	  Coordinate_offset[site].X = (site-1) % 2 ;
	else
	  Coordinate_offset[site].X = 1 - ((site-1) % 2) ;
	Coordinate_offset[site].Y = (site-1) / 2 ;
	break ;
	case 106: Coordinate_offset[site].X = (site-1) / 2 ;
	  Coordinate_offset[site].Y = ((site-1) % 2) * -1 ;
	  break ;
	case 107: Coordinate_offset[site].X = (site-1) % 2 ;
	  Coordinate_offset[site].Y = ((site-1) / 2) * -1 ;
	  break ;
	case 108: Coordinate_offset[site].X = ((site-1) / 2) * -1 ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	case 109: Coordinate_offset[site].X = (site-1) * -1 ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	case 116: Coordinate_offset[site].X = ((site-1) % 2) * -1 ;
	  Coordinate_offset[site].Y = (site-1) / 2 ;
	  break ;
	  // This group is the remaining 8-site configurations.
	case 69 : Coordinate_offset[site].X = (site-1) / 4 ;
	  Coordinate_offset[site].Y = (site-1) % 4 ;
	  break ;
	case 85 : Coordinate_offset[site].X = (site-1) % 4 ;
	  Coordinate_offset[site].Y = (site-1) / 4 ;
	  break ;
	case 86 : Coordinate_offset[site].X = ((site-1) % 4) * -1 ;
	  Coordinate_offset[site].Y = (site-1) / 4 ;
	  break ;
	case 87 : Coordinate_offset[site].X = ((site-1) / 2) * -1 ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	case 88 : Coordinate_offset[site].X = (site-1) / 2 ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	case 90 : Coordinate_offset[site].X = (site-1) / 4 ;
	  Coordinate_offset[site].Y = ((site-1) % 4) * -1 ;
	  break ;
	case 103: if (site <= 4)
	  Coordinate_offset[site].X = ((site-1) % 2) + (((site-1) / 2) * 4);
	else
	  Coordinate_offset[site].X = ((site-1) % 2) + ((((site-1)% 4) / 2) * 4) + 2;
	Coordinate_offset[site].Y = 0 ;
	break ;
	case 111: Coordinate_offset[site].X = (site-1) / 4 ;
	  if (site <= 4)
	    Coordinate_offset[site].Y = (((site-1) % 4) * -1) ;
	  else
	    Coordinate_offset[site].Y = ((site-1) % 4) - 3 ;
	  break ;
	case 118: if (site <= 4)
	  Coordinate_offset[site].X = (((site-1) % 4) / 2);
	else
	  Coordinate_offset[site].X = 1 - (((site-1) % 4) / 2) ;
	if (site <= 6)
	  Coordinate_offset[site].Y = ((site-1) % 4) * -1 ;
	else
	  Coordinate_offset[site].Y = ((site-7) % 4) - 3 ;
	break ;
	case 120: Coordinate_offset[site].X = ((site-1) / 4) * -1 ;
	  Coordinate_offset[site].Y = ((site-1) % 4) * -1 ;
	  break ;
	case 121: if (site <= 6)
	  Coordinate_offset[site].X = (site-1) ;
	else
	  Coordinate_offset[site].X = ((site-1) % 2) - 2 ;
	Coordinate_offset[site].Y = 0 ;
	break ;
	case 122: Coordinate_offset[site].X = (site-1) % 2 ;
	  Coordinate_offset[site].Y = (site-1) / 2 ;
	  break ;
	case 123: Coordinate_offset[site].X = ((site-1) / 4) * 4 ;
	  Coordinate_offset[site].Y = (site-1) % 4 ;
	  break ;
	case 124: Coordinate_offset[site].X = ((site-1) % 2) * 4 ;
	  Coordinate_offset[site].Y = (site-1) / 2 ;
	  break ;
	case 129: if (site <= 2)
	  Coordinate_offset[site].X = (site-1) ;
	else if (site >= 7)
	  Coordinate_offset[site].X = ((site-1) % 2) - 2;
	else
	  Coordinate_offset[site].X = 4 - site;
	if ((site <= 2) || (site >= 7))
	  Coordinate_offset[site].Y = 0 ;
	else
	  Coordinate_offset[site].Y = -1 ;
	break ;
        // This group is the remaining 9-site configurations.
	case 27 : Coordinate_offset[site].X = (site-1) % 3 ;
	  Coordinate_offset[site].Y = (site-1) / 3 ;
	  break ;
	  // This group is the remaining 10-site configurations.
	case 100: Coordinate_offset[site].X = (site-1) / 2 ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	  // This group is the remaining 12-site configurations.
	case 25 : Coordinate_offset[site].X = (site-1) / 6 ;
	  Coordinate_offset[site].Y = (site-1) % 6 ;
	  break ;
	case 67 : Coordinate_offset[site].X = (site-1) % 6 ;
	  Coordinate_offset[site].Y = (site-1) / 6 ;
	  break ;
	case 68 : Coordinate_offset[site].X = ((site-1) % 6) * -1 ;
	  Coordinate_offset[site].Y = (site-1) / 6 ;
	  break ;
	case 101: Coordinate_offset[site].X = (site-1) / 2 ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	case 119: Coordinate_offset[site].X = (site-1) / 6 ;
	  Coordinate_offset[site].Y = ((site-1) % 6) * -1 ;
	  break ;
	  // This group is the remaining 14-site configurations.
	case 52 : Coordinate_offset[site].X = (site-1) % 7 ;
	  Coordinate_offset[site].Y = (site-1) / 7 ;
	  break ;
	case 102: Coordinate_offset[site].X = (site-1) / 2 ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	case 112: Coordinate_offset[site].X = (site-1) / 7 ;
	  if (site <=7)
	    Coordinate_offset[site].Y = ((site-1) % 7) * -1 ;
	  else
	    Coordinate_offset[site].Y = ((site-1) % 7) - 6 ;
	  break ;
	case 117: Coordinate_offset[site].X = ((site-1) % 2) * -1 ;
	  Coordinate_offset[site].Y = (site-1) / 2 ;
	  break ;
	  // This group is the remaining 16-site configurations.
	case 26 : Coordinate_offset[site].X = (site-1) / 8 ;
	  Coordinate_offset[site].Y = (site-1) % 8 ;
	  break ;
	case 34 : Coordinate_offset[site].X = ((site-1) / 8) * -1 ;
	  Coordinate_offset[site].Y = ((site-1) % 8) * -1 ;
	  break ;
	case 59 : Coordinate_offset[site].X = (site-1) % 8 ;
	  Coordinate_offset[site].Y = ((site-1) / 8) * -1 ;
	  break ;
	case 60 : Coordinate_offset[site].X = (site-1) / 2 ;
	  Coordinate_offset[site].Y = (site-1) % 2 ;
	  break ;
	case 63 : Coordinate_offset[site].X = (site-1) % 8 ;
	  Coordinate_offset[site].Y = ((site-1) / 8) * 2 ;
	  break ;
	case 64 : Coordinate_offset[site].X = ((site-1) / 8) * 2 ;
	  Coordinate_offset[site].Y = (site-1) % 8 ;
	  break ;
	case 65 : Coordinate_offset[site].X = (site-1) % 8 ;
	  Coordinate_offset[site].Y = (site-1) / 8 ;
	  break ;
	case 66 : Coordinate_offset[site].X = ((site-1) % 8) * -1 ;
	  Coordinate_offset[site].Y = (site-1) / 8 ;
	  break ;
	case 70 : Coordinate_offset[site].X = (site-1) % 4 ;
	  Coordinate_offset[site].Y = (site-1) / 4 ;
	  break ;
	case 76 : Coordinate_offset[site].X = ((site-1) % 4) * -1 ;
	  Coordinate_offset[site].Y = (site-1) / 4 ;
	  break ;
	case 89 : if (site <=4)
	  {
	    Coordinate_offset[site].X = 0 ;
	    Coordinate_offset[site].Y = (site-1) % 4 ;
	  }
	else if (site >=13)
	  {
	    Coordinate_offset[site].X = 0 ;
	    Coordinate_offset[site].Y = ((site-1) % 4) - 4 ;
	  }
	else
	  {
	    Coordinate_offset[site].X = 1 ;
	    Coordinate_offset[site].Y = 3 - ((site-5) % 8) ;
	  }
	break ;
	case 104: if (site <=4)
	  Coordinate_offset[site].X = ((site-1) / 2) * 4 ;
	else if ((site >=5) && (site <=8))
	  Coordinate_offset[site].X = (((site-5) / 2) * 4) + 1 ;
	else if ((site >=9) && (site <=12))
	  Coordinate_offset[site].X = (((site-9) / 2) * 4) + 3 ;
	else
	  Coordinate_offset[site].X = (((site-13) / 2) * 4) + 2 ;
	Coordinate_offset[site].Y = (site-1) % 2 ;
	break ;
	case 113: Coordinate_offset[site].X = (site-1) / 8 ;
	  if (site <=8)
	    Coordinate_offset[site].Y = ((site-1) % 8) * -1 ;
	  else
	    Coordinate_offset[site].Y = ((site-1) % 8) - 7 ;
	  break ;
	case 114: Coordinate_offset[site].X = (site-1) / 8 ;
	  Coordinate_offset[site].Y = ((site-1) % 8) * -1 ;
	  break ;
	case 125: Coordinate_offset[site].X = ((site-1) / 4) * 2 ;
	  Coordinate_offset[site].Y = (site-1) % 4 ;
	  break ;
	case 126: Coordinate_offset[site].X = ((site-1) % 4) * 2 ;
	  Coordinate_offset[site].Y = (site-1) / 4 ;
	  break ;
	case 127: Coordinate_offset[site].X = ((site-1) / 4) * 3 ;
	  Coordinate_offset[site].Y = (site-1) % 4 ;
	  break ;
	case 128: Coordinate_offset[site].X = ((site-1) % 4) * 3 ;
	  Coordinate_offset[site].Y = (site-1) / 4 ;
	  break ;
	  // This group is the remaining 18-site configurations.
	case 95 : Coordinate_offset[site].X = (site-1) % 9 ;
	  Coordinate_offset[site].Y = ((site-1) / 9) * 2 ;
	  break ;
	case 96 : Coordinate_offset[site].X = ((site-1) / 9) * 2 ;
	  Coordinate_offset[site].Y = (site-1) % 9 ;
	  break ;
	  // This group is the remaining 20-site configurations.
	case 98 : Coordinate_offset[site].X = (site-1) % 5 ;
	  Coordinate_offset[site].Y = ((site-1) / 5) * 2 ;
	  break ;
	  // This group is the remaining 28-site configurations.
	case 39 : Coordinate_offset[site].X = (site-1) % 7 ;
	  Coordinate_offset[site].Y = (site-1) / 7 ;
	  break ;
	case 110: Coordinate_offset[site].X = (site-1) % 7 ;
	  Coordinate_offset[site].Y = ((site-1) / 7) * -1 ;
	  break ;
	  // This group is the remaining 32-site configurations.
	case 50 : Coordinate_offset[site].X = (site-1) % 16 ;
	  Coordinate_offset[site].Y = (site-1) / 16 ;
	  break ;
	case 54 : Coordinate_offset[site].X = (site-1) % 8 ;
	  Coordinate_offset[site].Y = ((site-1) / 8) * -1 ;
	  break ;
	case 71 : Coordinate_offset[site].X = (site-1) % 8 ;
	  Coordinate_offset[site].Y = (site-1) / 8 ;
	  break ;
	case 72 : Coordinate_offset[site].X = (((site-1) % 8) * 2) + (((site-1) / 8) % 2) ;
	  Coordinate_offset[site].Y = (site-1) / 8 ;
	  break ;
	case 130: Coordinate_offset[site].X = (site-1) % 4 ;
	  Coordinate_offset[site].Y = (site-1) / 4 ;
	  break ;
	  // This group is the remaining 36-site configurations.
	case 97 : Coordinate_offset[site].X = (site-1) % 9 ;
	  Coordinate_offset[site].Y = ((site-1) / 9) * 2 ;
	  break ;
	  // This group is the remaining 64-site configurations.
	case 73 : Coordinate_offset[site].X = (((site-1) % 8) * 2) + (((site-1) / 8) % 2) ;
	  Coordinate_offset[site].Y = (site-1) / 8 ;
	  break ;
	  // The configuration is unknown so configure as Single Site.
	default : Coordinate_offset[site].X = 0 ;
	  Coordinate_offset[site].Y = 0 ;
	}        // switch( site_configuration )
    }        // for( site = 1 ; site <= multi_number ; site++ )


  // Align the Coordinate_offset array with the TSK Prober's X/Y Increasing setup.
  // TSK manual states that SET UP SEQUENCE SETTINGS for X/Y Coordinates Increasing directions
  // can be established by the TSK User.  The TSK choices are X = 0:Right, 1:Left and
  // Y = 0:Back, 1:Front.  The map to the Xflip and Yflip variables is shown below.  To align
  // the Coordinate_offset calculations with the TSK configuration, the Coordinate_offset array
  // must be multiplied by the Xflip/Yflip values shown below.  In the condition where the
  // TSK X/Y-Increasing values are set to X-Increasing = Right and Y-Increasing = Back, the
  // LOCATION# and LOCATION DT-Type numbers (in the DEVICE PARAMETER SETTINGS for Multi Probing
  // Setting Display) will be equal to each other, i.e., the Coordinate_offset for X/Y performed
  // above are aligned.

  // EIM X-Increasing | EIM Y-Increasing | TSK X-Increasing | TSK Y-Increasing | Xflip | Yflip
  // -----------------|------------------|------------------|------------------|-------|------
  //      Right       |     Down	   |     Right        |     Back         |  1    |   -1 
  // -----------------|------------------|------------------|------------------|-------|------
  //      Right       |     Down	   |     Right        |     Front        |  1    |    1 
  // -----------------|------------------|------------------|------------------|-------|------
  //      Right       |     Down	   |     Left         |     Back         | -1    |   -1 
  // -----------------|------------------|------------------|------------------|-------|------
  //      Right       |     Down	   |     Left         |     Front        | -1    |    1 
  // -----------------|------------------|------------------|------------------|-------|------
    
  Xflip =  1 ;   // Reserved for multi sites
  Yflip = -1 ;   // Reserves for multi sites

  for ( site = 0; site <= MAX_SITE; site++)
    { // Orient the Coordinate_offsets to match the TSK X/Y increasing directions when the 
      // LOCATION# and LOCATION DT-Type are equal, i.e., TSK X-Increasing = Right and TSK
      // Y-Increasing = Back.  During WaferMap, if the display does not match the actual
      // probing motion and orientation, the TSK User can change the TSK prober's setting
      // for X/Y-Increasing to this default X = Right, Y = Back.  This may be necessary
      // since some LOCATION# codes are unique and do not have mirrored transformations in
      // every coordinate system chosen.
      Coordinate_offset[site].X *= Xflip ;
      Coordinate_offset[site].Y *= Yflip ;
    }

  //enable srq only if this is not entered by ExtIntfInput
  if(InputCallingInit == FALSE)
    tsk_gpib->srq_enable( );

  if ( tsk_debug_to_file )
    {
      time ( tsktimeptr ) ;
      fprintf ( tsklogptr, "%sTITSK::tsk_gpib->srq_enable( )\n", ctime ( tsktimeptr ) ) ;
      fflush ( tsklogptr ) ;
    } // if ( tsk_debug_to_file )
  if ( tsk_debug_to_stderr )
    {
      time ( tsktimeptr ) ;
      fprintf ( stderr, "%sTITSK::tsk_gpib->srq_enable( )\n", ctime ( tsktimeptr ) ) ;
    } // if ( tsk_debug_to_stderr )

}

void TITSK::ExtIntfInput (ProgramControl *program, int head, int hwid, int event)
{
  static char display_str[] = "DISPLAY=:0.0";
  char  sp_status ;
  char  listen_message[50] ;
  char  prober_error[160];
  int   message_length;

  char hostnamestring[BUFSIZE] = "";
  static int  got_name = 0;

  hwid = hwid; event = event;                  // Bogus to eliminate R10.8 compiler warning

  if ( !(got_name) )  getTesterName (hostnamestring) ;       //  27apr00  buddy  Added to get tester name for TestWare

  fprintf (stderr, "\n\n ExtIntfInput!!!!\n") ;   //*** 12.Oct.95 LTX Japan

  //turn off srq's while handling one
  tsk_gpib->srq_enable(0);
  InputCallingInit = TRUE;

  if ( initDone == FALSE ) // Attempt to initialize if ExtIntfInit was never completed successfully.
    {
      // If multi_number == 0, then the EIM was never initialized properly...so try again.
      cerr << "TITSK : The tester GPIB was never initialized properly... " << "\n";
      cerr << "TITSK : initDone = " << initDone << "\n";
      // Ensure that the GPIB communications are in a known state as a safeguard
      // and robustness issue to recover from possible corrupted GPIB condition.
      cerr << "TITSK : Initializing the tester GPIB... " << "\n";
      ExtIntfExit( program, FALSE ) ;
      ExtIntfInit( program, head) ;
    } // if ( multi_number == 0 )

  error_exists = tsk_gpib->error( error_code, error_text, TRUE ) ;    // Check to see if an internal GPIB error exists.
  if ( error_exists )    // An internal GPIB error exists.
    {
      cerr << "TITSK : " << error_text << "... The error_code is = " << error_code << "\n";
      if ( tsk_debug_to_file )
	{
	  time ( tsktimeptr ) ;
	  fprintf ( tsklogptr,
		    "%sTITSK::tsk_gpib->error( error_code, error_text ) is CODE = %d, TEXT = %s\n", ctime ( tsktimeptr ),
		    error_code, error_text ) ;
	  fflush ( tsklogptr ) ;
	} // if ( tsk_debug_to_file )
    } // if ( error_exists )

  if ( tsk_gpib->serial_poll( sp_status ) )
    { // Prober needs service.
      fprintf (stderr, "\n\n sp_status = %d\n", sp_status) ;   //*** 12.Oct.95 LTX Japan

      if ( tsk_debug_to_file )
	{
	  time ( tsktimeptr ) ;
	  fprintf ( tsklogptr, "%sTITSK::tsk_gpib->serial_poll( sp_status ) is DECIMAL = %d, ASCII = %c\n",
		    ctime ( tsktimeptr ), sp_status, sp_status ) ;
	  fflush ( tsklogptr ) ;
	} // if ( tsk_debug_to_file )
      if ( tsk_debug_to_stderr )
	{
	  time ( tsktimeptr ) ;
	  fprintf ( stderr, "%sTITSK::tsk_gpib->serial_poll( sp_status ) is DECIMAL = %d, ASCII = %c\n",
		    ctime ( tsktimeptr ), sp_status, sp_status ) ;
	} // if ( tsk_debug_to_stderr )

      switch( sp_status )
	{ // sp_status contains the value of the STB code -- ASCII integer value.
        case 64 : // Prober GPIB initialization complete
	  cerr << "TITSK : Prober GPIB initialization has completed... " << "\n";
	  break ;
        case 75 : // Prober GPIB initialization end
	  cerr << "TITSK : Prober initialization has ended... " << "\n";
	  // Ensure that the GPIB communications are in a known state as a safeguard
	  // and robustness issue to recover from possible corrupted GPIB condition.
	  cerr << "TITSK : Initializing the tester GPIB... " << "\n";
	  ExtIntfExit( program, FALSE ) ;
	  ExtIntfInit( program, head) ;
	  cerr << "TITSK : The tester GPIB initialization has finished... " << "\n";
	  break ;
        case 70 : // Loading complete, positioned at Start Die in Z down position
         first_die = TRUE;
	case 66 : // Positioned at target in Z down position.
	  use_talk( "Z" ) ;  // Tell prober to Z up so testing may begin.
	  break ;
	case 67 : // Test Start in Z up position.
	case 91 :
	case 88 : // Test start with counting disabled, chuck in Z up position.
	  { // Begin the case 67, 88 processing.

	    if ( first_die )
	      {
		if ( first_wafer )
		  {   // First wafer
		    cerr << "first_wafer" << endl;
		    use_talk( "V" ) ;
		    tsk_gpib->listen( listen_message , message_length ) ;	// Get lot number
		    if ( tsk_debug_to_file )
		      {
			time ( tsktimeptr ) ;
			fprintf ( tsklogptr, "%sTITSK::tsk_gpib->listen( \"V\" ) = %s\n",
				  ctime ( tsktimeptr ), listen_message ) ;
			fflush ( tsklogptr ) ;
		      } // if ( tsk_debug_to_file )
		    if ( tsk_debug_to_stderr )
		      {
			time ( tsktimeptr ) ;
			fprintf ( stderr, "%sTITSK::tsk_gpib->listen( \"V\" ) = %s\n",
				  ctime ( tsktimeptr ), listen_message ) ;
		      } // if ( tsk_debug_to_stderr )

		    strcpy(lot_number, "");
		    if ( listen_message[1] != 0 )  // Only update enVision if message exists.
                      {
			strncpy( lot_number , &listen_message[1] , message_length-2 );
			lot_number[message_length-2] = '\0';
			program->clearStatus(); // clear socket
			if(program->setLotInformation(EVX_LotLotID,lot_number) != EVXA::OK)
			  fprintf(stderr, "Error TITSK setLotInformation LotId\n");
                      }

		    first_wafer = FALSE ;
		  }        // if ( first_wafer )
		use_talk( "b" ) ;
		tsk_gpib->listen( listen_message , message_length ) ;	// Get wafer ID
		if ( tsk_debug_to_file )
		  {
		    time ( tsktimeptr ) ;
		    fprintf ( tsklogptr, "%sTITSK::tsk_gpib->listen( \"b\" ) = %s\n",
			      ctime ( tsktimeptr ), listen_message ) ;
		    fflush ( tsklogptr ) ;
		  } // if ( tsk_debug_to_file )
		if ( tsk_debug_to_stderr )
		  {
		    time ( tsktimeptr ) ;
		    fprintf ( stderr, "%sTITSK::tsk_gpib->listen( \"b\" ) = %s\n",
			      ctime ( tsktimeptr ), listen_message ) ;
		  } // if ( tsk_debug_to_stderr )

		strcpy(wafer_ID, "");
		if ( listen_message[1] != 0 )  // Only update enVision if message exists.
		  {
		    // copy only 15 characters of the wafer ID, skip the b command prefix, and
                    // terminate with 0xd, 0xa, 0x0 as defined by Test Ware.  NPS 02-09-01
		    strncpy( wafer_ID , &listen_message[1] , message_length-2 );
		    wafer_ID[15] = '\0';
		    cerr << "wafer_ID = " << wafer_ID << endl;
		  }

		program->clearStatus(); // clear socket
		if(program->setStartOfWafer(wafer_ID) != EVXA::OK)
		{
		      cerr << "entered setStartOfWafer if" << endl;
		      fprintf(stderr, "Error TITSK setStartOfWafer \n");
		      program->clearStatus();
		}



                // Updated with rotation value by NPS 02-09-01
  		program->clearStatus(); // clear socket
		TestWareWrite("S PROBER=1 PROG=%s ROT=%s TESTER=%s SLID=%s", program->getProgramName(), XlateRotationValue( program ), hostnamestring, wafer_ID );
       		if(program->getStatus() != EVXA::OK) {
		 fprintf ( stderr,"Error get program name");
		 program->clearStatus();
      		}


		first_die = FALSE;
	      }        // if ( first_die )

	    use_talk( "Q" ) ;
	    tsk_gpib->listen( listen_message , message_length ) ;  // Get site 1 current axis
	    if ( tsk_debug_to_file )
	      {
		time ( tsktimeptr ) ;
		fprintf ( tsklogptr, "%sTITSK::tsk_gpib->listen( \"Q\" ) = %s\n",
			  ctime ( tsktimeptr ), listen_message ) ;
		fflush ( tsklogptr ) ;
	      } // if ( tsk_debug_to_file )
	    if ( tsk_debug_to_stderr )
	      {
		time ( tsktimeptr ) ;
		fprintf ( stderr, "%sTITSK::tsk_gpib->listen( \"Q\" ) = %s\n",
			  ctime ( tsktimeptr ), listen_message ) ;
	      } // if ( tsk_debug_to_stderr )
   
	    if ( listen_message[2] == '-' )
	      {
		Ycurrent = ( ((listen_message[3] - 0x30) * 10) +
			     (listen_message[4] - 0x30) ) * -1 ;
	      }        // if ( listen_message[2] == '-' )
	    else
	      {
		Ycurrent = ((listen_message[2] - 0x30) * 100) +
		  ((listen_message[3] - 0x30) * 10) +
		  (listen_message[4] - 0x30) ;
	      }
	    if ( listen_message[6] == '-')
	      {
		Xcurrent = ( ((listen_message[7] - 0x30) * 10) +
			     (listen_message[8] - 0x30) ) * -1 ;
	      }        // if ( listen_message[6] == '-')
	    else
	      {
		Xcurrent = ((listen_message[6] - 0x30) * 100) +
		  ((listen_message[7] - 0x30) * 10) +
		  (listen_message[8] - 0x30) ;
	      }
	    use_talk( "O" ) ;
	    tsk_gpib->listen( listen_message , message_length ) ;  // Get on wafer information
	    if ( tsk_debug_to_file )
	      {
		time ( tsktimeptr ) ;
		fprintf ( tsklogptr, "%sTITSK::tsk_gpib->listen( \"O\" ) = %s\n",
			  ctime ( tsktimeptr ), listen_message ) ;
		fflush ( tsklogptr ) ;
	      } // if ( tsk_debug_to_file )
	    if ( tsk_debug_to_stderr )
	      {
		time ( tsktimeptr ) ;
		fprintf ( stderr, "%sTITSK::tsk_gpib->listen( \"O\" ) = %s\n",
			  ctime ( tsktimeptr ), listen_message ) ;
	      } // if ( tsk_debug_to_stderr )

	    if ( (message_length-2) != (((multi_number-1)/4)+1) )
	      {
		// The On-wafer request command returned a code which is not
		// consistent with the number of sites that were initialized.
		// Remember, there are four sites per character and the "O"
		// is ignored in the calculation.  Notice that listen_message
		// still contains the carriage return character.
		cerr << "TITSK : The tester and prober GPIB communication is corrupted... " << "\n";
		fprintf(stderr, 
			"TITSK:  Multi_number code %d\n,%s  Inconsistent On-wafer information code %s\n",
                        multi_number, "               ", listen_message);

                tsk_gpib->srq_enable();
                InputCallingInit = FALSE;
		return;
	      }  //  if ( (message_length-2) != (((multi_number-1)/4)+1) )
	    else
	      { 
		// Based on listen_message, update OccupiedSites array for
		// this Test Start request.  Notice that the length of the
		// returned code will vary depending on the number of sites
		// that were read from the prober when the EIM initialized.

                int site;
		for( site = 1; site <= multi_number; site++) // multi_number contains number of valid sites
		  {
		    // The low-order nibble in each byte contains information in groups of 4 sites.
		    // The nibble configuration is, reading left-to-right, where n begins at 1,
		    // SiteOnWafer(n+3),SiteOnWafer(n+2),SiteOnWafer(n+1),SiteOnWafer(n).  The
		    // number of bytes that contain site information should equate to
		    // NumBytes = ((multi_number-1)/4) + 1 .

		    OccupiedSites[site] = 
		      ( ( listen_message[((site-1)/4)+1] & (0x01<<((site-1)%4)) ) != 0 ) ? 1:0;

		  }  // for(int site = 1; site <= multi_number; site++)
	      }  // if ( (message_length-2) != (((multi_number-1)/4)+1) )

	    /*
	      | |   | |   | |   | |   LoadedSites    - from TestProgram
                
	      | |   | |   | |   | |   OccupiedSites  - from O command. What the prober
	      thinks it is about to test 
                
	      | |   | |   | |   | |   SelectedSites  - What the tester will test and have
	      a Bin result for
	      */

	    // Determine which sites to be selected (Tested) based on loaded sites
	    // and OccupiedSites array information just computed.
	    // Iterate over sites that are loaded from TestProgram
	    for (int nsite = 1; nsite<=multi_number; nsite++)
	      {
		if (nsite > MAX_SITE)          // make sure prober can support this site
		  break;
		if ((nsite <= num_loaded_sites) && (OccupiedSites[nsite] == 1) && (loaded_sites[nsite] == 1))
		  {
                    selected_sites[nsite] = 1;  // for every OccupiedSite and LoadedSite, add to selected_site
                    
		    // Create X/Y coordinate for the Occupied site
		    x_coords[nsite] = Xcurrent + Coordinate_offset[nsite].X;
		    y_coords[nsite] = Ycurrent + Coordinate_offset[nsite].Y;
		  }
		else 
		  {
		    selected_sites[nsite] = 0;
		    x_coords[nsite] = 0;
		    y_coords[nsite] = 0;
		  } 
	      }

	    //set site information and wafer coords
            program->clearStatus(); // clear socket           
            if(program->setWaferCoords(multi_number+1, selected_sites, x_coords, y_coords) != EVXA::OK)
	      fprintf(stderr, "Error TITSK setWaferCoords\n");

                 
	    gpib_start = TRUE ;

	    if ( ( sp_status == 67 ) || (sp_status == 91) || (sp_status == 88) ) {
	      program->clearStatus(); // clear socket
	      if(program->start(EVXA::NO_WAIT) != EVXA::OK)
		fprintf(stderr, "Error TITSK start\n");
	    }
	    else {
	      program->clearStatus(); // clear socket
	      if(program->restart(EVXA::NO_WAIT) != EVXA::OK)
		fprintf(stderr, "Error TITSK restart\n");
	    }
	  } // End the case 67, 88 processing.
	break ;
        case 69 : // Marking command has been issued.
	  use_talk( "J" ) ;
	  break ;
        case 71 : // Wafer has finished unloading.
	  break ;
        case 100: // The STB code 100 on TSK prober must be set to zero
        case 76 : // The STB code 76 on TSK prober must be set to zero
 	
		putenv(display_str);
        	strcpy(prober_error, "messageTool -title 'Prober Error' -message 'ERROR!!! Received STB code of 76 or 100. ERROR!!!   STB codes 76 & 100 must be set to zero on TSK prober!!!'");      	
		use_talk( "K" ); 
		prober_error[93] = '\n';
		prober_error[94] = '\n';
       		system( prober_error );
		break;			       

        case 87 : // A warning has occurred.
	  use_talk( "E" ) ;
	  tsk_gpib->listen( listen_message , message_length ) ;
	  if ( tsk_debug_to_file )
	    {
	      time ( tsktimeptr ) ;
	      fprintf ( tsklogptr, "%sTITSK::tsk_gpib->listen( \"E\" ) = %s\n",
                        ctime ( tsktimeptr ), listen_message ) ;
	      fflush ( tsklogptr ) ;
	    } // if ( tsk_debug_to_file )
	  if ( tsk_debug_to_stderr )
	    {
	      time ( tsktimeptr ) ;
	      fprintf ( stderr, "%sTITSK::tsk_gpib->listen( \"E\" ) = %s\n",
                        ctime ( tsktimeptr ), listen_message ) ;
	    } // if ( tsk_debug_to_stderr )
                 
	  if ( sp_status == 76 )
	    // Beginning with the format listen_message = ExnnnnCRLF
	    // Format is x = S : System error
	    //           x = E : Error State
	    //           x = O : Operator call
	    //           x = W : Warning condition
	    //           x = I : Information
	    //        nnnn = Error code
	    //          CR = Carriage return
	    //          LF = Line feed
	    cerr << "Error message from TSKAPM90A : " << &listen_message[1] << "\n";
	  else
	    cerr << "Warning message from TSKAPM90A : " << &listen_message[1] << "\n";
	  break ;
        case 80 : // Wafer count increment.
	  wafer_total ++ ;
	  break ;
        case 81 : // Wafer end has been reached.
          TestWareWrite("E PROBER=1");
	  program->clearStatus(); // clear socket
	  if(program->setEndOfWafer() != EVXA::OK)
	    fprintf(stderr, "Error TITSK setEndOfWafer\n");
	  use_talk( "L" ) ;
	  first_die = TRUE ;
	  break ;
        case 82 : // Wafer cassette end.
	  break ;
        case 89 : // Needle cleaning complete.
	  break ;
        case 85 : // Prober has alarm-stopped
        case 90 : // Intended Prober STOP command
	  if ( sp_status == 85 )
	    cerr << "TITSK : Prober has alarm-stopped!!" << "\n";
	  else
	    cerr << "TITSK : Prober received an intentional stop!!" << "\n";

	  error_exists = tsk_gpib->error( error_code, error_text, TRUE ) ; // Check to see if an internal GPIB error exists.
	  if ( error_exists )    // An internal GPIB error exists.
	    {
	      cerr << "TITSK : Clearing " << error_text << " fault..." << "\n";
	      tsk_gpib->error( error_code, error_text, TRUE ) ;     // Attempt to clear the error.
	      if ( tsk_debug_to_file )
		{
		  time ( tsktimeptr ) ;
		  fprintf ( tsklogptr,
			    "%sTITSK::tsk_gpib->error( error_code, error_text, TRUE ) is CODE = %d, TEXT = %s\n", ctime ( tsktimeptr ),
			    error_code, error_text ) ;
		  fflush ( tsklogptr ) ;
		} // if ( tsk_debug_to_file )
	      error_exists = FALSE;   // Reset the error flag.
	    } // if ( error_exists )
    
	  break ;
        case 94 : // The lot has finished.
	  first_wafer = TRUE ;
	  break ;
	default :
	  fprintf(stderr, 
		  "TITSK: Illegal STB code from prober in DECIMAL = %d, ASCII = %c\n",
		  sp_status,sp_status);
	  error_exists = tsk_gpib->error( error_code, error_text, TRUE );
	  if(error_exists ) {//may have lost connection with prober.
	    ExtIntfExit( program, FALSE) ;
	    ExtIntfInit( program, head) ;
	  }
	  break ;
	}        // switch( sp_status )
    }        // if ( tsk_gpib->serial_poll( sp_status ) )
    else {
      //fprintf(stderr, "TITSK: serial_poll = FALSE\n"); // jp
      error_exists = tsk_gpib->error( error_code, error_text, TRUE );
      if(error_exists) { // may have lost connection with prober
        ExtIntfExit( program, FALSE) ;
        ExtIntfInit( program, head) ;
      }
    }

  //turn on srq interrupts
  //fprintf(stderr, "TSK: Input calling srq_enable();\n"); //jp
  tsk_gpib->srq_enable();
  //fprintf(stderr, "TSK: InputCallingInit = FALSE\n"); // jp
  InputCallingInit = FALSE;

  //fprintf(stderr, "TSK: Input calling srq_reinterrupt()\n"); //jp
  tsk_gpib->srq_reinterrupt() ;
  //fprintf(stderr, "TSK: Input at end\n"); //jp

}


void TITSK::ExtIntfExit (ProgramControl *program, boolean last) 
{
  program = program; last = last;                // Bogus to eliminate R10.8 warning
  fprintf (stderr, "\n\n ExtIntfExit!!!!\n") ;   //*** 12.Oct.95 LTX Japan

  if ( tsk_gpib != NULL )
    delete( tsk_gpib ) ;

  if(OccupiedSites != NULL) {
    delete []OccupiedSites;
    OccupiedSites = NULL;
  }
  if(selected_sites != NULL) {
    delete []selected_sites;
    selected_sites = NULL;
  }
  if(x_coords != NULL) {
    delete []x_coords;
    x_coords = NULL;
  }
  if(y_coords != NULL) {
    delete []y_coords;
    y_coords = NULL;
  }

  delete []wafer_name;
  delete []wafer_ID;
  delete []lot_number;
  delete []error_text;

  if ( tsk_debug_to_file )
    {
      time ( tsktimeptr ) ;
      fprintf ( tsklogptr, "%sTITSK::delete( tsk_gpib )\n", ctime ( tsktimeptr ) ) ;
      fflush ( tsklogptr ) ;
      if ( tsklogptr != stderr ) // If TSKLOG file never opened, then don't close it.
	{
	  fclose ( tsklogptr ) ;
	} // if ( tsklogptr != stderr )          
    } // if ( tsk_debug_to_file )
  if ( tsk_debug_to_stderr )
    {
      time ( tsktimeptr ) ;
      fprintf ( stderr, "%sTITSK::delete( tsk_gpib )\n", ctime ( tsktimeptr ) ) ;
    } // if ( tsk_debug_to_stderr )

}


void TITSK::StartTest (ProgramControl *program, const char *text_msg)
{
    program = program; text_msg = text_msg;      // Bogus to eliminate R10.8 warning
    fprintf (stderr, "\n\n StartTest!!!!\n") ;   //*** 12.Oct.95 LTX Japan
    user_reset = FALSE ;
}


void TITSK::EndOfTest (ProgramControl *program,const int array_size,
			     const int site[],const int serial[],const int hwbin[],
			     const int swbin[],const int pass[])

{
    program = program; serial = serial;         // Bogus to eliminate R10.8 warning

  // Must be long enough for MAX_SITE bin_message to prober.  The length is
  // a calculation of the following character requirements.  The "M", the
  // "CR", the "LF", the "Cn" for each site, and a "P/F" for each group of 4
  // sites. The equation can be expressed as shown, with an additional two
  // characters added for a buffer.

      boolean readStatus = FALSE;          //
      int lcounter = 0;

                do                                                       //  27apr00  buddy
                { lcounter++;                                            //
                  readStatus = TestWareRead();                           //  added function call to wait for TestWare
                }                                                        //  response before continuing.  Function
                while (( readStatus != TRUE ) && (lcounter < 3));        //  monitors named pipe /tmp/tester_in

  char  bin_message[(MAX_SITE+(((MAX_SITE-1)/4)+1)+3)+2] ;

  // Note that the array is initialized to all NULL characters to ensure
  // that the bin_message written is NULL terminated.

  for (int jj = 0; jj <= ((MAX_SITE+(((MAX_SITE-1)/4)+1)+3)+2); jj++)
    {
      bin_message[jj] = 0x00;
    }

     fprintf (stderr, "\n\n EndOfTest!!!!\n") ;   //*** 12.Oct.95 LTX Japan

  if ( !gpib_start ) // The EIM cannot bin, a proper StartTest was never received.
    return ;

  gpib_start = FALSE ;  // Reset to force a proper StartTest again.

  if ( user_reset ) // Don't send Test complete if user does reset.
    return ;

  //---- Determine the selected sites and build the bin_message.

  bin_message[0] = 'M' ; // Begin the bin_message with the Marking command.

  int index = 1 ;  // Initialize an element pointer to the bin_message array.
  // Begin at the first element after the 'M' command.  Note
  // that this position is the Pass/Fail information for the
  // first four sites.

  for (int nsite = 1; nsite <= multi_number; nsite++)
    {   // Must generate GPIB data for all sites.

      if (nsite > MAX_SITE)         // make sure prober can support this site
	break;

      if ( (nsite-1) % 4 == 0 )
        { // Generate Pass/Fail word for the next 4 sites.

	  bin_message[index] = 0x40 ; // Initialize the P/F flag for this group
	  // of four sites to a PASS condition.

	  for (int rslt_site = 0; rslt_site <= 3; rslt_site++)
	    { // Examine the next four sites Pass/Fail information.
	      if(( rslt_site + nsite) < array_size) { 
		if ( (site[rslt_site + nsite] == 1) && ( !(pass[rslt_site + nsite] == 1) ) )
		  { // The site is selected and has a FAIL result.
		    bin_message[index] |= ( 0x01<<(rslt_site) );
		  } // The site is selected and has a FAIL result.
	      }
	    } // Examine the next four sites Pass/Fail information.

	  ++index;  // Increment the bin_message element pointer.

        } // Generate Pass/Fail word for the next 4 sites.

      bin_message[index] = 0x40 ;  // Set the site to a dummy bin.

      if(nsite < array_size) {
	if ((site[nsite] == 1) && (OccupiedSites[nsite] == 1))
	  {
	    // If a SelectedSite, then fill in the bin information.
	    if ( hwbin[nsite] <= 0x1F )
	      {   // Hardware category is valid.
		bin_message[index] |= hwbin[nsite] ;
                TestWareWrite("D PROBER=1 X=%d Y=%d SITE=%d BIN=%d SOFTBIN=%d",
                               x_coords[nsite], y_coords[nsite], nsite, hwbin[nsite], swbin[nsite]);

	      }   // Hardware category is valid.

	    else

	      {   // TSKAPM90A in binary category mode allows 32 bins (0..31)
		bin_message[index] |= 0x1F ;
	      }   // TSKAPM90A in binary category mode allows 32 bins (0..31)

	  }   // If a SelectedSite, then fill in the bin information.
      }

      ++index;  // Increment the bin_message element pointer.

    }   // Must generate GPIB data for all sites.

  bin_message[index]   = 0x0d ;  // Add the carriage return to the end.
  // The remaining locations already contain null.

  tsk_gpib->talk( bin_message ) ; // Send the bin_message to the prober, properly terminated.
  if ( tsk_debug_to_file )
    {
      time ( tsktimeptr ) ;
      fprintf ( tsklogptr, "%sTITSK::tsk_gpib->talk( bin_message ) = %s\n", ctime ( tsktimeptr ), bin_message ) ;
      fflush ( tsklogptr ) ;
    } // if ( tsk_debug_to_file )
  if ( tsk_debug_to_stderr )
    {
      time ( tsktimeptr ) ;
      fprintf ( stderr, "%sTITSK::tsk_gpib->talk( bin_message ) = %s\n", ctime ( tsktimeptr ), bin_message ) ;
    } // if ( tsk_debug_to_stderr )

  fprintf(stderr," lcounter := %d\n",lcounter);     // Loop counter debug statement
// Action from the result of TestwareRead. Placed here to allow last device to bin.
  if (lcounter > 1) use_talk( "K" ) ; // Send the prober a stop command. When no data is in testware read pipe, an error exists.  

}

void TITSK::Resetting (ProgramControl *program,const char *text_msg) 
{
    program = program; text_msg = text_msg;      // Bogus to eliminate R10.8 warning
    user_reset = TRUE ;
}

void TITSK::EndOfReset (ProgramControl *program,const char *text_msg)
{
    program = program; text_msg = text_msg;      // Bogus to eliminate R10.8 warning
}

void TITSK::LoadTestProg (ProgramControl *program, const char *text_msg) 
{
    program = program; text_msg = text_msg;      // Bogus to eliminate R10.8 warning
}

void TITSK::EndLoadTestProg (ProgramControl *program,const char *text_msg)
{
    program = program; text_msg = text_msg;      // Bogus to eliminate R10.8 warning
}


const char* TITSK::CompileDate ()
{
	return __DATE__ " " __TIME__;
}

void TITSK::use_talk( const char* message )
{
  fprintf (stderr, "\n\n use_talk!!!!\n") ;   //*** 12.Oct.95 LTX Japan

  char	talk_message[85]	;
  strcpy( talk_message , message ) ;
  int length = strlen( talk_message ) ;
  talk_message[length] = 0xd ;
  talk_message[length+1] = 0x0 ;
  tsk_gpib->talk( talk_message ) ;
  if ( tsk_debug_to_file )
    {
      time ( tsktimeptr ) ;
      fprintf ( tsklogptr, "%sTITSK::tsk_gpib->talk( talk_message ) = %s\n", ctime ( tsktimeptr ), talk_message ) ;
      fflush ( tsklogptr ) ;
    } // if ( tsk_debug_to_file )
  if ( tsk_debug_to_stderr )
    {
      time ( tsktimeptr ) ;
      fprintf ( stderr, "%sTITSK::tsk_gpib->talk( talk_message ) = %s\n", ctime ( tsktimeptr ), talk_message ) ;
    } // if ( tsk_debug_to_stderr )

}

//------------------------------------------------------------------------------
void TITSK::free_local_member_data( void )
{
   // This is to be implemented for local member data.
   if( tsk_gpib ) delete tsk_gpib;
   tsk_gpib = NULL;

   if( wafer_name ) delete[] wafer_name;
   wafer_name = NULL;

   if( OccupiedSites ) delete[] OccupiedSites;
   OccupiedSites = NULL;

   if( selected_sites ) delete[] selected_sites;
   selected_sites = NULL;

   if( x_coords ) delete[] x_coords;
   x_coords = NULL;

   if( y_coords ) delete[] y_coords;
   y_coords = NULL;

   if( lot_number ) delete[] lot_number;
   lot_number = NULL;

   if( wafer_ID ) delete[] wafer_ID;
   wafer_ID = NULL;

   if( tsklogptr != stderr ) fclose( tsklogptr );
   tsklogptr = NULL;

   if( error_text ) delete[] error_text;
   error_text = NULL;
} // TITSK::free_local_member_data */

//------------------------------------------------------------------------------
void TITSK::TestWareWrite( const char *formatstr, ... )
{  char buffer[BUFSIZE];
   int fd;

   va_list argp;
   va_start(argp, formatstr);
   int nPrinted = vsprintf(buffer, formatstr, argp);
   va_end(argp);
   EV_ASSERT2((nPrinted < BUFSIZE), "Overran Buffer at file %s, line %d \n", __FILE__, __LINE__);

   if ((fd = open (TestWareOutput, (O_WRONLY | O_SYNC), FILEMASK)) != -1)  {
     write(fd, buffer, strlen(buffer));
     close(fd);
   }
   else {
     cerr << "Failed to open file " << TestWareOutput << " for writing.\n";
   }
} // TITSK::TestWareWrite */

//------------------------------------------------------------------------------
 boolean TITSK::TestWareRead( void )
 {
    char inbuffer[BUFSIZE];
    int fd;
    int read_size = 0;
    int ddebug_flag = 0;       // Flag to turn on debug mode

    if ( (fd = open (TestWareInput, (O_RDONLY | O_NDELAY))) != -1 )
    {
      read_size = (read(fd, inbuffer, BUFSIZE));
      if ( read_size != 0 )
      {
         close(fd);
	 if (ddebug_flag = 1) 
	    {
		fprintf(stderr, 
	              " Testware buffer dump := %s\n",inbuffer);       // Datalog from this line is "Testware buffer dump := "
	    }				                               // Datalog pipe /tmp/tester_in
         return (TRUE);
      }
      else
      {
         close(fd);
	 if (ddebug_flag = 1) 
	    {
		fprintf(stderr, 
	              " Testware Empty buffer dump, File exists but empty := %s\n",inbuffer);  // Datalog from this line is "Testware Empty buffer dump, File exists but empty := "
	    }				// Datalog pipe /tmp/tester_in
//	  use_talk( "K" ) ;             // Moved to the end of EOT to allow prober to bin before being stoped.
         return (FALSE);
      }
    }
    else
    {
      cerr << "Failed to open Testware buffer file " << TestWareInput << " for reading.\n";
      return (FALSE);
    }

 } // TITSK::TestWareRead */
 
//------------------------------------------------------------------------------
TITSK::CoordinateOffset::CoordinateOffset( void )
   : X( 0 ),
     Y( 0 )
{
} // TITSK::CoordinateOffset::CoordinateOffset */

//------------------------------------------------------------------------------
TITSK::CoordinateOffset::~CoordinateOffset( void )
{
   X = 0;
   Y = 0;
} // TITSK::CoordinateOffset::~CoordinateOffset */

//------------------------------------------------------------------------------
void TITSK::CoordinateOffset::DebugDump( FILE* the_file, int the_indent )
{
    the_file = the_file; the_indent = the_indent;      // Bogus to eliminate R10.8 warning
} // TITSK::CoordinateOffset::DebugDump */




//  This routine will translate the user defined Rotation values of 
//  up, down, left, and right into the value needed by TI's Test Ware.
//  The qterm operational values are lexically searched for "rotation" 
//  and its parameter is used to translate to the numberic.

//  Feb 9, 2001  by Nick Staben, LTX

#define ROTATION    "waferflatrotation"
#define ROT_LEN     sizeof(ROTATION)

const char* TITSK::XlateRotationValue( ProgramControl *program )
{
  int num_opvars, x, y;
  char temp[ROT_LEN];
  char rot_val;

  program->clearStatus(); // clear socket
  num_opvars   = program->getNumOpVars();
  if(program->getStatus() != EVXA::OK) {
	fprintf ( stderr,"Error get number of opvars");
	program->clearStatus();
      }
  program->clearStatus(); // clear socket
  rot_opvars = program->getOpVarList();
  if(program->getStatus() != EVXA::OK) {
	fprintf ( stderr,"Error get opvars");
	program->clearStatus();
      }

  for( x=0; x<num_opvars; x++) {
    strncpy( temp, rot_opvars[x].name, ROT_LEN);
    for( y=0; y<ROT_LEN; y++ ) 
      {
	temp[y] = tolower( temp[y] );
      }
    if( !strcmp(temp, ROTATION ))
      {
  	if( x != num_opvars  ) 
  	{
          rot_val = tolower(rot_opvars[x].value_expression[0]);
        }
        break;
      }
  }
 //send value ROT that Testware is expecting.  scott_anderson@ltx.com
switch (rot_val)
 {
   case 'd':
     cerr << "Wafer flat rotation is down." << endl;
     return "0";
   case 'r':
     cerr << "Wafer flat rotation is to the right." << endl;
     return "1";
   case 'u':
     cerr << "Wafer flat rotation is up." << endl;
     return "2";
   case 'l':
     cerr << "Wafer flat rotation is to the left." << endl;
     return "3";
   default:
    cerr <<"Wafer flat rotation not set!! Default to 'UP'" << endl;
    return "2"; 
  }
}



/*****************************************************************************
* *** ExtIntfSendCommand ***
*
* DESCRIPTION:
*	Called when a client wants to send a command to a device.
*	This is the way commands other than the ones in the EIM can be called.
*	For example: setting/querying temperature.
*****************************************************************************/
void TITSK::ExtIntfSendCommand(ProgramControl *program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid)
{
        int adr = address;                            // Bogus to avoid R10.8 error message
        program = program;                            // Bogus to avoid R10.8 error message
        ExtIntfPort port = port_type;                 // Bogus to avoid R10.8 error message
        int resp = responseNeeded;                    // Bogus to avoid R10.8 error message
        int fidint = fid;                             // Bogus to avoid R10.8 error message
        const char* comdata = commandData;            // Bogus to avoid R10.8 error message
}

/*****************************************************************************
* *** ExtIntfGetData ***
*
* DESCRIPTION:
*	Called when a client wants to get data from a device.
*****************************************************************************/
void TITSK::ExtIntfGetData(ProgramControl *program, const ExtIntfPort port_type, const int address, char *commandData, const int fid)
{
        int adr = address;                            // Bogus to avoid R10.8 error message
        program = program;                            // Bogus to avoid R10.8 error message
        ExtIntfPort port = port_type;                 // Bogus to avoid R10.8 error message
        int fidint = fid;                             // Bogus to avoid R10.8 error message
        strcpy(commandData, "No Data from TITSK");
}
