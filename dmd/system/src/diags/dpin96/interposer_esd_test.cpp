//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: esd_test.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:   Cheng-Wei Lee
//
// Description: The program is used to control ESD interposer board to 
//              perform ESD test.
//             
//
// 12/05/07 CWL: Created
//

/*============================================================================
* #include files
============================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include "CDCCalCommon.h"
#include "CDPIN96Nvm.h"
#include "CDCCalUtil.h"
#include "CSCMessageDriverInterface.h"
#include "CDPIN96RegDef.h"
#include "DPIN96CardImp.h"
#include "DPIN96CalDefs.h"
#include "CErrorException.h"
#include "OutputImpl.h"
#include "CSCStreamHandler.h"
#include "Util.h"
#include "testerbus/manager/TesterBusIf.h"
#if 1
#include "CSCTracer.h"
CSCTracer ld_eep("ld_eep");
#endif

#define	CR159649_FIX			1
#define TESTING_WITH_INTERPOSER         1

using namespace         std;
using namespace         csc;
using namespace         pate;
using namespace         CSC::DMD;

CSCDPIN96CardImp *      pDPIN96;
static UINT32           g_slot;
static UINT32           g_log;
unsigned long           allPinGrp = dpin96::SIG_SysAll;

//******************************************************************
//* 
//******************************************************************
void
display_header()
{

//    printf("Channel     Measurement     Pass/Fail\n");
//    printf("=======    =============    =========\n");

    printf("Channel     Measurement      Lower Limit      Upper Limit     Pass/Fail\n");
    printf("=======    =============    =============    =============    =========\n");
}

#if (!CR159649_FIX)
//******************************************************************
//* 
//******************************************************************
void
display_mesaage_test1()
{

    printf("\n");
    printf("********************************************************\n");
    printf("* This test is used to detect condition of the diode   *\n");
    printf("* for each channel.                                    *\n");
    printf("* Description: PPMU forces 3.0 V and set 12.0 V power  *\n");
    printf("*              source off, measure the current         *\n");
    printf("*              through the diode.                      *\n"); 
    printf("********************************************************\n");
    printf("\n");

}

//******************************************************************
//* 
//******************************************************************
void
display_mesaage_test2()
{

    printf("\n");
    printf("********************************************************\n");
    printf("* This test is used to test 12.0 V power source is ON. *\n");
    printf("* Description: PPMU forces 10.0 V and set 12.0 V power *\n");
    printf("*              source on. If there is no current       *\n");
    printf("*              through the diode, the 12.0 V power     *\n"); 
    printf("*              source is on.                           *\n"); 
    printf("********************************************************\n");
    printf("\n");

}
#endif  // !CR159649_FIX

//******************************************************************
//* 
//******************************************************************
void
display_mesaage_test3()
{

    printf("\n");
    printf("********************************************************\n");
    printf("* This test is used the leakage current of each diode. *\n");
    printf("* Description: PPMU forces 0.0 V and set 12.0 V power  *\n");
    printf("*              source on. measure the current through  *\n");
    printf("*              the diode.                              *\n"); 
    printf("********************************************************\n");
    printf("\n");

}

//******************************************************************
//* 
//******************************************************************
void
show_usage()
{

    cerr << "Usage:  interposer_esd_test [a/p/f] [module] [slot]" << endl;
    cerr << "        p : log pass meesages only." << endl;
    cerr << "        f : log fail meesages only." << endl;
    cerr << "        a : log all meesages." << endl;
    cerr << "        if log flag is not specified," << endl;
    cerr << "        all messages will be logged." << endl;
    cerr << "        If module and slot are specified," << endl;
    cerr << "        module 0 and slot 0 will be used." << endl;

} // end show_usage

//******************************************************************
//* Process the arguments
//******************************************************************
bool
get_args(int argc, char *argv[])
{
    char *endptr;

    g_slot   = 0;
    g_log    = 3;

    if (argc > 1) {
        if ((strcmp(argv[1], "--help") == 0) || 
	    (strcmp(argv[1], "-help") == 0)) {
            show_usage();
            return(false);
        }
        else 
        if (argv[1][0] == 'p') {
           g_log = 1;
        }
        else 
        if (argv[1][0] == 'f') {
           g_log = 2;
        }
        else 
        if (argv[1][0] == 'a') {
           g_log = 3;
        }
    }
    int module(0);
    if (argc > 2) {
        module = strtol(argv[2], &endptr, 16 );
    }
    if (argc > 3) {
       g_slot = strtol(argv[3], &endptr, 16 );
    }
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    g_slot = translator.physicalCageSlot2systemSlot(module, g_slot);
    return(true);

} // end get_args

//******************************************************************
//* Exception handler
//******************************************************************
void
mySignalHandler(int signum )
{

// Set JTAG port drive disable
    if(( signum==SIGHUP )    || ( signum==SIGINT )    || ( signum==SIGQUIT )   || 
       ( signum==SIGILL )    || ( signum==SIGTRAP )   || ( signum==SIGABRT )   ||
       ( signum==SIGIOT  )   || ( signum==SIGBUS )    || ( signum==SIGFPE )    ||
       ( signum==SIGUSR1 )   || ( signum==SIGSEGV )   || ( signum==SIGUSR2 )   ||
       ( signum==SIGPIPE )   || ( signum==SIGALRM )   || ( signum==SIGTERM )   ||
       ( signum==SIGTSTP )   || ( signum==SIGTTIN )   || ( signum==SIGTTOU )   ||
       ( signum==SIGXCPU )   || ( signum==SIGXFSZ )   || ( signum==SIGVTALRM ) ||
       ( signum==SIGPROF )   || ( signum==SIGIO )     || ( signum==SIGPOLL )   ||
       ( signum==SIGPWR )    || ( signum==SIGSYS ))
    {

      pDPIN96->driverEnable(allPinGrp);
      pDPIN96->eot();
      delete pDPIN96;
      exit(-1);
    }

} // end mySignalHandler

//******************************************************************
//* Trun on Scope_TP4
//******************************************************************
void
turnOnTP4(CSCDPIN96CardImp *dpin)
{
    csc::UINT32      mcpage;

    mcpage = dpin96::Page_MemCtrl_1;

    // Scope_TP4
    dpin->writeDPIN96Reg(mcpage, 0x080000C, 1);

} // end turnOnTP4

//******************************************************************
//* Trun off Scope_TP4
//******************************************************************
void
turnOffTP4(CSCDPIN96CardImp *dpin)
{
    csc::UINT32      mcpage;

    mcpage = dpin96::Page_MemCtrl_1;

    // Scope_TP4
    dpin->writeDPIN96Reg(mcpage, 0x080000C, 0);

} // end turnOffTP4
 
//******************************************************************
//* Check whether interposer board exist
//******************************************************************
bool
checkInterposerBoard(CSCDPIN96CardImp *dpin)
{

    csc::UINT32      data;
    csc::UINT32      mcpage;
    csc::UINT32      icpage;

    mcpage = dpin96::Page_MemCtrl_0;
    icpage = dpin96::Page_IC_0;

    // Turn hi at Scope_TP3
    pDPIN96->writeDPIN96Reg(mcpage, 0x080000C, 1);
    // IC_PE_CNT : 0xA00018
    pDPIN96->readDPIN96Reg(icpage, 0x00A00018, data);
    if ((data & 0x00040000) != 0) return(false);

    // Turn lo at Scope_TP3
    pDPIN96->writeDPIN96Reg(mcpage, 0x080000C, 0);
    pDPIN96->readDPIN96Reg(icpage, 0x00A00018, data);
    if ((data & 0x00040000) == 0) return(false);

    return(true);

} // end checkInterposerBoard

//******************************************************************
//* 
//******************************************************************
void
displayMeasData(csc::UINT32 chan, double meas, double val_1, double val_2,
		int pass)
{

   printf("  %2ld       ", chan);
   if (meas >= 0) {
      printf(" %e    ", meas);
   }
   else {
      printf("%e    ", meas);
   }
   if (val_1 >= 0) {
      printf(" %e    ", val_1);
   }
   else {
      printf("%e    ", val_1);
   }
   if (val_2 >= 0) {
      printf(" %e       ", val_2);
   }
   else {
      printf("%e       ", val_2);
   }
   if (pass) printf("Pass\n");
   else      printf("Fail\n");

}  // end displayMeasData

/*============================================================================
* main
============================================================================*/

/*****************************************************************************
* Function:     main
* Description:  main function.
*               Specified here for creating stand-alone debug executable.
*               Embedded users should call xsvfExecute() directly.
* Parameters:   iArgc    - number of command-line arguments.
*               ppzArgv  - array of ptrs to strings (command-line arguments).
* Returns:      int      - Legacy return value:  1 = success; 0 = error.
*****************************************************************************/

int
main(int argc, char *argv[])
{

   int  	pass   	= 1;
   int  	select 	= 0;
   int  	header 	= 0;
#  if (CR159649_FIX)
   double	measure[96];
#  endif

   if (get_args(argc, argv) == false) {
       exit(0);
   }

   signal(SIGINT, mySignalHandler);

   CSCOutputImpl *msg  = CSCOutputImpl::getInstance();

   CSCOutputHandler *streamHandler = new CSCStreamHandler;

   msg->addHandler(streamHandler);

   try {

      // Which instrument (device) to test?  Loop through all boards
      // in the testhead, and test those which are Dpin96 type.
      CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
      CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
      for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
         if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
            CSCDPIN96PlanetATE *        planet;
            CSCSDPIN96Nvm *             nvm;
            IRangeSelect                irange;
            VRangeSelect                vrange;
            unsigned int                slot   = itr->second.get_m_slot();
            double                      meas1;
            double                      meas2;
            double                      voltage;
            double                      check_val_1;
            double                      check_val_2;
            csc::UINT32                 MCRev;
            csc::UINT32                 MCVer;
            csc::UINT32                 MCBuild;
            csc::UINT32                 MCVersion; 

            if (slot == g_slot) {
               csc::UINT32      chan;
               csc::UINT32      start_chan; 
               csc::UINT32      max_chan;
               CSCDCCalUtil *   calUtil   = new CSCDCCalUtil();

               pDPIN96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), slot, "");
               
               pDPIN96->getMCVersion(0, MCRev, MCVer, MCBuild);
               MCVersion = (MCRev << 16) | (MCVer << 8) | MCBuild;
               if (MCVersion < 0x040505) {
                  printf("\n");
                  printf("*******************************************\n");
                  printf("*  Required Minimum MC Firmware is 4.5.5  *\n");
                  printf("*******************************************\n\n");
                  delete calUtil;
                  delete pDPIN96;
                  continue;
               }

#              if (TESTING_WITH_INTERPOSER)
               printf("***********************************\n");
	       printf("* Please load the interposer      *\n");
	       printf("* board on the selected DPIN card.*\n");
               printf("***********************************\n");
	       printf("\n\nReady?");
	       getchar();
 
               if (checkInterposerBoard(pDPIN96) == false) {
                  printf("\n");
                  printf("***********************************\n");
                  printf("*  Interposer board is required.  *\n");
                  printf("***********************************\n\n");
                  delete calUtil;
                  delete pDPIN96;
                  continue;
               }
#              endif // end TESTING_WITH_INTERPOSER

               pDPIN96->init(0); // CWLEE
               calUtil->set_dpin(pDPIN96);
               pDPIN96->sot();
               pDPIN96->driverDisable(allPinGrp);
               printf("\n");
               printf("*******************************************\n");
               printf("****  slot %ld is selected      ****\n", 
                                g_slot);
               printf("*******************************************\n\n");

#	       if (CR159649_FIX)
               for (select = 3; select < 4; select++) {
#	       else
               for (select = 1; select < 4; select++) {
#	       endif
               int  pin_pass;
               header = 0;
               pass   = 1;
               if (select == 3) {
                  //**********************************************************
                  //* The test will trun on 12V power supply and set PPMU 
                  //* to force 0V, the measured current must be less than
                  //* 30 nA. 
                  //**********************************************************
                  turnOnTP4(pDPIN96);
                  vrange      = VRangeSelect_VR1;
                  irange      = IRangeSelect_IR0;
                  voltage     = 0.0;
                  start_chan  = 0;
                  max_chan    = NUM_CH_D96;
#	          if (CR159649_FIX)
                  check_val_1 = -5.0e-9;
                  check_val_2 =  5.0e-9;
#	          else   // CR159649_FIX)
                  check_val_1 = -60.0e-9;
                  check_val_2 =  60.0e-9;
#	          endif  // CR159649_FIX
               }
#	       if (!CR159649_FIX)
               else
               if (select == 2) {
                  //**********************************************************
                  //* The test will turn on 12V power supply and set PPMU 
                  //* to force 10V, the measured current must be less than
                  //* 60 nA. This test is used to verify 12V power supply is
                  //* on, so only a couple of channels will be used to test.
                  //**********************************************************
                  turnOnTP4(pDPIN96);
                  vrange      = VRangeSelect_VR2;
                  irange      = IRangeSelect_IR0;
                  voltage     = 10.0;
                  start_chan  = 5;
                  max_chan    = 8;
                  check_val_1 = -60.0e-9;
                  check_val_2 =  60.0e-9;
               }
               else {
                  //**********************************************************
                  //* The test will turn off 12V power supply and set PPMU
                  //* to force 3V, measure the current cross the diod.
                  //**********************************************************
                  turnOffTP4(pDPIN96);
                  vrange      = VRangeSelect_VR1;
                  irange      = IRangeSelect_IR3;
                  voltage     = 3.0;
                  start_chan  = 0;
                  max_chan    = NUM_CH_D96;
                  check_val_1 = 70.0e-6;
                  check_val_2 = 90.0e-6;
               }
#	       endif  // !CR159649_FIX

               calUtil->initPPmuBankRelays(pDPIN96);
               pDPIN96->setADCRelays(false, 0xFFFFFF);
               pDPIN96->setCalResRelays(false, 0xFF);  // open res from calBus
#              if (TESTING_WITH_INTERPOSER)
               // Do not close any relay to the cal resisters.
#              else
               pDPIN96->setCalResRelays(true, 0x04);    // close res from calBus
#              endif
               calUtil->setPPmuBankRelays(false, 0xFF);// open chs from calBus
               for (chan = 0; chan < NUM_CH_D96; chan++) {
                   pDPIN96->setCalBusFS (chan, false);// open all ch from calBus
                   pDPIN96->setCalBusMon(chan, false);// open all ch from calBus
               }
               pDPIN96->setADCRelays(true, monitor_to_adcin);
               planet = pDPIN96->getpPate();
               nvm    = pDPIN96->getNvm();

               // Wait for 2 seconds.
               // If the waiting period is removed, there is very high chance
               // to fail on the first test pin. 
               CSCUtil::wait(2.000);  // wait for 2 sec.

#	       if (CR159649_FIX)
	       for (int round = 0; round < 2; round++) {
		  if (round == 1) { // The round without interposer board
		     while (1) {
                        printf("***********************************\n");
		        printf("* Please unload the interposer    *\n");
		        printf("* board from the DPIN card.       *\n");
                        printf("***********************************\n");
			printf("\n\nReady?");
			getchar();
			
	               if (checkInterposerBoard(pDPIN96) == false) {
			  break;
		       }
	  	    }
		  }
#	       endif
                  for (chan = start_chan; chan < max_chan; chan++) {
                     pin_pass = 1;
                     planet->setPpmuFiFv(chan, 0);   // Force voltage
                     planet->setPpmuPpmuEn(chan, 1); // Enable PPMU-EN
                     planet->setCalBusFS(chan, true);// Force on/Sense on/
                                                     // CPU_SV on/ SEL_RT_SV off
#                    if (TESTING_WITH_INTERPOSER)
                     planet->loadPateData(chan, A_PE_PPMU_EXT_F_S,
                                         En_Ext_Force_Off | En_Ext_Sense_Off);
#                    else
                     planet->loadPateData(chan, A_PE_PPMU_EXT_F_S,
                                         En_Ext_Force_Off | En_Ext_Sense_On);
#                    endif
                     planet->setPpmuMiMv(chan, 1);   // MI/MV=1,measure current
                     planet->setPpmuLoop(chan, 1);   // Enable loop
                     planet->setPpmuSelMv(chan, 0);  // Sel_MV = 0
                     planet->setPpmuSelMuDiag(chan, 0); // Sel-MU-Diag = 0
                     planet->setPpmuSelMu(chan, 0);     // Sel_MU = 0
                     pDPIN96->setCalBusMon(chan, true); // Connect to monitor
                     pDPIN96->setIRangeByPin(chan, irange);

                     //******************************************************
                     //* Connect bank relays
                     //******************************************************
                     calUtil->setPPmuBankRelays(true, 0x01 << (chan / 24));
                     pDPIN96->setVolt(chan, Level_V_VForce,
                                                VR_range[vrange], voltage);
                     CSCUtil::wait(0.050);  // wait for 50 ms

#                    if (0)
                     {
                        int   counter = 0;
                        while (pDPIN96->startADCConversion() == false) {
                           CSCUtil::wait(0.000050);  // wait for 50 us
                           counter++;
                           if (counter > 20) {
                              printf("Fail to read ADC at channel %ld.\n",chan);
                              goto next;
                           }
                        }
                        pDPIN96->getADCMeasResult(meas1);
                     }
#                    else
                     {
                        meas1 = pDPIN96->cd_adcMeasVolt(20);
                     }
#                    endif
                     meas1 = meas1 * IR_range[irange];
                     meas2 = ((meas1) * (nvm->getPpmuMIGainCor(chan,irange)) +
                                  nvm->getPpmuMIOffsetCor(chan, irange) + 0.0);
#	             if (CR159649_FIX)
		     if (round == 0) {
		        measure[chan] = meas2;
		     }
		     else {
                        if (header == 0) {
                           header = 1;
                           display_header();
			}
			meas2 = measure[chan] - meas2;
                        if ((meas2 < check_val_1) || (meas2 > check_val_2)) {
                           pin_pass = 0;
                           pass = 0;
                        }
                        if (((g_log & 0x01) && (pin_pass)) ||
                            ((g_log & 0x02) && (!pin_pass))) {
                           displayMeasData(chan, meas2, check_val_1,
						check_val_2, pin_pass);
			}
		     }
#	             else // CR159649_FIX

                     if (header == 0) {
                        header = 1;
                        if (select == 1)           display_mesaage_test1();
                        else if (select == 2)      display_mesaage_test2();
                        else if (select == 3)      display_mesaage_test3();
                        display_header();
                     }

                     if ((meas2 < check_val_1) || (meas2 > check_val_2)) {
                         pin_pass = 0;
                         pass = 0;
                     }
                     if (((g_log & 0x01) && (pin_pass)) ||
                         ((g_log & 0x02) && (!pin_pass))) {
                        displayMeasData(chan, meas2, check_val_1, check_val_2,
					pin_pass);
                     }
#	             endif // CR159649_FIX

                     //*******************************************************
                     //* Restore the state
                     //*******************************************************
#                    if (0) 
                     next:
#                    endif
                     calUtil->setPPmuBankRelays(false, 0x01 << (chan / 24));
                     planet->setCalBusFS(chan, false);  // Force off/Sense off
                     planet->setPpmuLoop(chan, 0);      // Enable loop
                     pDPIN96->setCalBusMon(chan, false);// disconnect to monitor
                     planet->setPpmuPpmuEn(chan, 0);    // Disable PPMU-EN
                  }   // for (chan = start_chan; ...
#	       if (CR159649_FIX)
	       }   // for (int round = 0; ...
#	       endif
               if (pass == 1) {
                  if (select == 1) {
                     printf("\n\n******** All diodes work ********\n\n");
                  }
                  else
                  if (select == 2) {
                     printf("\n\n******** 12.0 volt power is ON ********\n\n");
                  }
                  else
                  if (select == 3) {
                     printf("\n\n******** Leakage within the range ********\n\n");
                  }
               }
               else {
                  if (select == 1) {
                     printf("\n\n******** Some diodes fail ********\n\n");
                  }
                  else
                  if (select == 2) {
                     printf("\n\n******** 12.0 volt power is OFF ********\n\n");
                  }
                  else
                  if (select == 3) {
                     printf("\n\n******** Leakage out of the range ********\n\n");
                  }
               }

               }   //  for (select = 1; ...

               pDPIN96->driverEnable(allPinGrp);
               pDPIN96->eot();
               delete calUtil;
               delete pDPIN96;
            }
         }	
      }

      if (pass == 1) {
         if (select == 1) {
            printf("\n\n******** All diodes work ********\n\n");
         }
         else
         if (select == 2) {
            printf("\n\n******** 12.0 volt power is ON ********\n\n");
         }
         else
         if (select == 3) {
            printf("\n\n******** Leakage within the range ********\n\n");
         }
      }
      else {
         if (select == '1') {
            printf("\n\n******** Some diods fail ********\n\n");
         }
         else
         if (select == '2') {
            printf("\n\n******** 12.0 volt power is OFF ********\n\n");
         }
         else
         if (select == '3') {
            printf("\n\n******** Leakage out of the range ********\n\n");
         }
      }

      system("date");

   }
   catch (CSCErrorException& e) {
           msg->output(csc::Error_T, e.getMessage().data());
   }

   return 0;

} // end main
