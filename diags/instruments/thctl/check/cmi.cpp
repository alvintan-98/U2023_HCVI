//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2016 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//*************************************************************************************
#include <unistd.h>
#include "cmi.h"
//#include "system/diag/SYSTEMDiag.h"
#include "TestIDRegistry.h"			// for localRegistry[]
#include "dev/DcvApiDiagSupport.h"
#include "stdlib.h"


using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC;


void CmiServiceTask::InitParams()
{
  if( DCVTrace )
    std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;
  AddCharParameter("sleep", "sleep",  static_cast<UnsignedS>(1));
  AddCharParameter("noload", "noload",  static_cast<StringS>("-noload"));
  AddCharParameter("filename", "filename",  static_cast<StringS>(""));
}

void 
CmiServiceTask::DCVTaskExecute()
{
    m_dlog->useRegistry(localRegistry);
    GenericDlog::DLogTestTitle("cmiService Chk");

    int sleepTime = 1;
    DCVAPI::DiagSupportAPI::GetCharParameter("sleep", sleepTime);
    const char *_noload;
    char noload[256];
    DCVAPI::DiagSupportAPI::GetCharParameter("noload", _noload);
    strncpy(noload, _noload, 256);

    // filename may be blank.
    const char *_filename;
    char filename[1024];
    DCVAPI::DiagSupportAPI::GetCharParameter("filename", _filename);
    strncpy(filename, _filename, 1024);

    char cmd[2048];
    snprintf(cmd, 2048, "cmiService %s %s", noload, filename );
    cout << "running command " << cmd << "." << endl;
    system(cmd);
    sleep(sleepTime);

		const utl_IPinML iPins = GetTaskConfiguredPins();
		utl_IPinMLIter iPinItr = iPins.Begin();
		for ( ; !iPinItr.End(); ++iPinItr) {
			// THCTL has 1 pin per slot, so this pin loop should dlog just once per
			// slot.
			int slot = (*iPinItr).GetBoardSlot();
			GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
		}

    return ;
} // end CmiServiceTask::DCVTaskExecute()
