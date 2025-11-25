// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1ChkEEProm.cpp
// Description: Padps1ChkEEProm DCV source file
//

#include "Padps1ChkEEProm.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]

#include "FlashHeader.h"
#include "StepBusIo.h"
//#include "LbSupport.h"


#include "dev/UTLSysSupport.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"

using namespace DCV;
using namespace std;

namespace
{

////////////////////////////////////////////////////////////
// Generic logging function for any board (loadboard or instrument),
// to print EEprom information to the DataViewer.
void lbLogHeader(long slotNum, const char *boardName, const StiFlashHeader &eeprom)
{
    char msg[512];
	msg[0] = '\0';
	if (slotNum != -1)
		sprintf(msg, "Slot %3ld ", slotNum);
	if (boardName)
	{
		char nameMsg[512];
		sprintf(nameMsg, "%-12s ", boardName);
		strcat(msg, nameMsg);
	}

	char partVersRevMsg[512];
	sprintf(partVersRevMsg, "PartNumber: %s Version: %s Revision: %s",
		eeprom.GetPartNumber(),
		eeprom.GetBoardVersion(),
		eeprom.GetBoardRevision());
	strcat(msg, partVersRevMsg);

	// This code avoids printing Serial Numbers
	// which are all blanks(" "), all zeros("0"),
	// non-printable, or NULL
	const char *sn = eeprom.GetSerialNumber();
	if (sn && *sn && isalnum(*sn))
	{
		// Serial Number is non-null, non-empty,
		// and starts with an alphanumeric: a-zA-Z0-9
		// (therefore is not blank)
		BOOL printTheSerialNumber = FALSE;
		while (*sn)
		{
			// Serial Number is not printable: don't try
			if (!isprint(*sn)) {
				printTheSerialNumber = FALSE;
				break;
			}
			if (*sn++ != '0') {
				printTheSerialNumber = TRUE;
			}
		}
		if (printTheSerialNumber)
		{
			strcat(msg, " Serial#: ");
			strcat(msg, eeprom.GetSerialNumber());
		}
	}

     DCV::GenericDlog::DLogTestMessage(slotNum, msg);

} // end LbLogHeader(slot, boardName, eeprom)

};

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkEEProm::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkEEProm::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkEEProm::Execute(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Execute")
   if (TaskSetupPass == false) return(DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   GenericDlog::useRegistry(PADPS1_ck_Registry);
   GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   utl_IPinMLIter piter;
   int slotNum, prevSlot(-1);
   for (piter = iPins.Begin() ; !piter.End() ; piter++)
   {
       slotNum = (*piter).GetBoardSlot();
       if (slotNum != prevSlot)
       {
	   StiFlashHeader eeprom;
//	   STISTATUS status = ReadEEPromHeader(slot, eeprom);
	   ReadEEPromHeader(slotNum, eeprom);

	   DCV::GenericDlog::DLog(0,
				  slotNum, 0,
				  0, 0, 0, 0,
				  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,   //HEX16,
				  "PADPS1 EEPROM Read", 0);

	   lbLogHeader(slotNum, "PADPS1", eeprom);

	   prevSlot = slotNum;
       }
   }

/*
 
bool TestEEProm (UINT slot)
{
    static const char *HCOVI_part_number = "974-1014";
    BOOL passFlag = TRUE;
    
    tester->DLogTestTitle("hcovi_ck: EEPROM");

    hcovi->BoardInit (slot);
    WaitmSec (10);

    StiFlashHeader eeprom;
    STISTATUS status = hcovi->ReadEEPromHeader(slot, eeprom);
	if ((status == STISTATUS_ERROR) ||
        (strcmp(HCOVI_part_number, eeprom.GetPartNumber ())))
    {
        tester->DLogFailMessage(slot, 0, HCOVICHK_AUTONUM, "HcOvi Checker", "HcOvi ID EEPROM NOT PROGRAMMED");
        passFlag = FALSE;
    }
    else 
    {
        tester->DLog(HCOVICHK_AUTONUM, "Hcovi EEPROM read", STISTATUS_OK, STISTATUS_OK, STISTATUS_OK, U_INT, "", slot, 0);
		LbLogHeader(slot, "HcOvi", eeprom);
    }

    g_passFlag &= passFlag;
    return passFlag;
} 
 
*/
    // Trace
    DCV_TRACE_VAR("TaskPassed", TaskPassed);
    DCV_TRACE_END("Execute")

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkEEProm::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkEEProm::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






