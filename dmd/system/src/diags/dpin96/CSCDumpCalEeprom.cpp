//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDumpCalEeprom.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2008 Credence Systems Corporation
//
// Version: 2.0
// 
// Date:	
// Author:  Cheng-Wei Lee 
//
// Description: This file is used to implemented a stand alone software 
//		to dump contents of calibration EEPROM.
//             
//
// 05/28/08 CWL: Created
//

#include <iostream>
#include <signal.h>
#include "CDPIN96Nvm.h"
#include "OutputImpl.h"
#include "CSCOutputHandler.h"
#include "CSCStreamHandler.h"
#include "DPIN96CardImp.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace std;

unsigned int		g_slot;
CSCDPIN96CardImp *	pDPIN96;

//***********************************************************************
//*
//***********************************************************************
void
show_usage()
{

    m_dlog->DLogTestMessage(0, "Usage:  dump_cal_eeprom module slot" );
    m_dlog->DLogTestMessage(0, "        Both module and slot must be specified." );

} // end show_usage

//***********************************************************************
//*
//***********************************************************************
void
get_args(int argc, char *argv[])
{

    char *endptr;

    if (argc != 3) {//at least 2 args
        show_usage();
        exit(-1);
    }

    int module = strtol(argv[1], &endptr, 16 );
    g_slot   = strtol(argv[2], &endptr, 16 );
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    g_slot = translator.physicalCageSlot2systemSlot(module, g_slot);
} // end get_args

//***********************************************************************
//*
//***********************************************************************
void
mySignalHandler(int signum )
{

    // Set JTAG port drive disable
    if(( signum==SIGHUP ) || ( signum==SIGINT ) || ( signum==SIGQUIT )   || 
       ( signum==SIGILL ) || ( signum==SIGTRAP )|| ( signum==SIGABRT )   ||
       ( signum==SIGIOT  )|| ( signum==SIGBUS ) || ( signum==SIGFPE )    ||
       ( signum==SIGUSR1 )|| ( signum==SIGSEGV )|| ( signum==SIGUSR2 )   ||
       ( signum==SIGPIPE )|| ( signum==SIGALRM )|| ( signum==SIGTERM )   ||
       ( signum==SIGTSTP )|| ( signum==SIGTTIN )|| ( signum==SIGTTOU )   ||
       ( signum==SIGXCPU )|| ( signum==SIGXFSZ )|| ( signum==SIGVTALRM ) ||
       ( signum==SIGPROF )|| ( signum==SIGIO )  || ( signum==SIGPOLL )   ||
       ( signum==SIGPWR ) || ( signum==SIGSYS )) {
       pDPIN96->writeDPIN96Reg(0, A_BI_JTAG_CSR, 0x80);
       exit(-1);
    }

} // end mySignalHandler

//***********************************************************************
//*
//***********************************************************************
int
main(int argc, char *argv[])
{

   signal(SIGINT, mySignalHandler);

   CSCSDPIN96Nvm *	nvm;

   CSCOutputImpl *	msg  		= CSCOutputImpl::getInstance();
   CSCOutputHandler *	streamHandler 	= new CSCStreamHandler;

   msg->addHandler(streamHandler);

   try {

     get_args(argc, argv);
   
     CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
     CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
     for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
           if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96)  {
           unsigned int slot        = itr->second.get_m_slot();

           if (slot == g_slot) {
              pDPIN96 = new CSCDPIN96CardImp(itr->second.get_m_instInfoPtr(), slot, "");
	      nvm     = pDPIN96->getNvm();

	      cout << (nvm->dump()).str();
           }
        }
      }	
   }
   catch (CSCErrorException& e) {
       msg->output(csc::Error_T, e.getMessage().data());
   }

   return 0;

} // end main
