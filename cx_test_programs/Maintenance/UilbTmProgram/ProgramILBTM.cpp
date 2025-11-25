// Programs Chicklet with part number, version, revisoin.
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "LbSupport.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "Chicklet.h"

BOOL Program_a_Chicklet ( void )
{
   bool local_Status = TRUE;

   char        part_number[32], 
               version[32], 
               revision[32], 
               Vpart_number[32], 
               Vversion[32], 
               Vrevision[32],
               omsg[256];
   
   int         passFlag=1, 
               ILBTMSlot = 1, 
               i=1,
               flag1=0, 
               flag2=0, 
               flag3=0, 
               flag4=0, 
               flag5=0, 
               flag6=0, 
               flag7=0,
			   flag8=0,
			   flag9=0,
			   flag10=0,
               flag11=0,
               flag12=0;



StiFlashHeader headerILBTM;
StiFlashHeader readbackILBTM;
STISTATUS      ILBTM_NoAck = STISTATUS_OK;

const char     *buff1,
               *buff2,

			   *buff3;



   //enable verify chicklet feature
   BOOL modevar_flag =tester->GetGParmBool("VerifyChicklet");

	//allow user to choose type of chicket

	if (tester->GetParmBool("Chicklet - SSBI & SSBA 956-0290")) 
   {
	   flag1=1;
      sprintf (part_number, "%s", "956-0290");
       tester->DLogTestMessage(1, "Chicklet Type: %s", "SSBI SSBI & SSBA 956-0290");

	}

	if (tester->GetParmBool("Chicklet - OVI/VI16/HVVI/FCS 956-0284"))
   {
		flag2=1;
		sprintf (part_number, "%s", "956-0284");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "OVI/VI16/HVVI/FCS 956-0284");

	}

	if (tester->GetParmBool("Chicklet - PPVI 956-0289-00"))
   {
		flag3=1;
		sprintf (part_number, "%s", "956-0289");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "PPVI 956-0289");

	}

	if (tester->GetParmBool("Chicklet - DSP-HILO 956-0287"))
   {
		flag4=1;
		sprintf (part_number, "%s", "956-0287");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "DSP-HILO 956-0287");

	}

	if (tester->GetParmBool("Chicklet - DSQ 956-0291"))
   {
		flag5=1;
		sprintf (part_number, "%s", "956-0291");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "DSQ 956-0291");

	}

	if (tester->GetParmBool("Chicklet - DPC-HVDP 956-0292"))
   {
		flag6=1;
		sprintf (part_number, "%s", "956-0292");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "DPC-HVDP 956-0292");

	}

	if (tester->GetParmBool("Chicklet - DPC-JUMP 956-1002"))
   {
		flag7=1;
		sprintf (part_number, "%s", "956-1002");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "DPC-JUMP 956-1002");

	}

   	if (tester->GetParmBool("Chicklet - TMBDFX 956-1022"))
   {
		flag8=1;
		sprintf (part_number, "%s", "956-1022");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "TMBDFX 956-1022");

	}
	
if (tester->GetParmBool("Chicklet - QTMU 956-1067"))
   {
		flag9=1;
		sprintf (part_number, "%s", "956-1067");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "QTMU 956-1067");

	}

if (tester->GetParmBool("Chicklet - TMBDIIFX 956-1122"))
   {
		flag10=1;
		sprintf (part_number, "%s", "956-1122");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "TMBDIIFX 956-1122");

	}

   if (tester->GetParmBool("Chicklet - QFVI 956-1105"))
	{
		flag11=1;
		sprintf (part_number, "%s", "956-1105");
		tester->DLogTestMessage(1, "Chicklet Type: %s", "QFVI 956-1105");

	}

   if (tester->GetParmBool("Chicklet - Custom"))

	{

		flag12=1;

		buff3 = tester->GetParmString ("Custom Part No.");
		sprintf (part_number, "%s", buff3);
		tester->DLogTestMessage(1, "Chicklet Type: Custom %s", part_number);

	}

			buff1 = tester->GetParmString ("Chicklet Revision");
   sprintf (revision, "%s", buff1);
   buff2 = tester->GetParmString ("Chicklet Version");
   sprintf (version, "%s", buff2);

   //makes sure user only select one type of chicklet, not multiple of them
   if (flag1+flag2+flag3+flag4+flag5+flag6+flag7+flag8+flag9+flag10+flag11+flag12 != 1) 
   {
		tester->DLogFailMessage(0,0,AUTONUM, "Selection Error", "Please choose ONLY one type of chicket to be programed");
		return FALSE;
	}
	else 
   {
		if (tester->PromptBox ("Click on OK to Start Programming the Chickets !  (OK-Continue CANCEL-ABORT) ", PB_OKCANCEL) == PBR_OK)
      {
         // loops for 8 slots and programs chicklets
			for (i = 1; i <= 8; i++) 
         {
				Chicklet Ilbtm(i);
				ILBTM_NoAck = Ilbtm.WriteId(headerILBTM);
				if (ILBTM_NoAck)
				{
					sprintf (omsg, "Slot %3", i);
					tester->DLogFailMessage(0,0,AUTONUM, omsg, "No ILBTM found");
				}			
				else 
            {
               //write part number, version and revision to eeprom
					headerILBTM.SetPartNumber(part_number);
					headerILBTM.SetBoardRevision(revision);
					headerILBTM.SetBoardVersion(version);

					ILBTM_NoAck = Ilbtm.WriteId(headerILBTM);
					ILBTM_NoAck = Ilbtm.ReadId(readbackILBTM);
					sprintf (Vpart_number, "%s", readbackILBTM.GetPartNumber());
					sprintf (Vversion, "%s", readbackILBTM.GetBoardVersion());
					sprintf (Vrevision, "%s", readbackILBTM.GetBoardRevision());

					//compare with actual information in the eeprom
					if ( strcmp(revision, Vrevision) || strcmp(part_number, Vpart_number) || strcmp(version, Vversion))
					{  
						modevar_flag = FALSE;
						sprintf (omsg, "Slot %3", i);
						tester->DLogFailMessage(i,0,AUTONUM, omsg, "Chicklet readback failure");
						LbLogHeader(i, "Wrote chicklet", headerILBTM);
						LbLogHeader(i, "Read  chicklet", readbackILBTM);
						passFlag = 0;
						local_Status = false;
					}
					else
					{
						LbLogHeader(i, "Verified chicklet", readbackILBTM);
						Ilbtm.WritePort (IO_BIT_0, OFF); // LED "on" indicates ILBTM verified okay
				   }
				}
			}
		}   
      //enable or disable verify chicklet feature according to modevar_flag variable
		if (modevar_flag) 
      {
		if (tester->PromptBox ("Cycle Loadboard Power and Verify Chicklet EEPROM !!!", PB_OKCANCEL) == PBR_OK)
			{
				for (i = 1; i <= 8; i++) 
				{
				Chicklet Ilbtm(i);
               ILBTM_NoAck = Ilbtm.ReadId(headerILBTM);
               if (ILBTM_NoAck == STISTATUS_OK)
               {
				  LbLogHeader(i, "Chicklet", headerILBTM);
               }
               else
               {
					sprintf (omsg, "Slot %3", i);
					tester->DLogFailMessage(i,0,AUTONUM, omsg, "No ACK from Chicklet");
					local_Status = false;
               }
            }
         }
         else 
         // if user clicks on cancel, it exits out of the program
         {	
			tester->DLogFailMessage(0,0,AUTONUM, "ILBTM Programming", "Aborted");
         }
		
      }
		return local_Status;
	}
}


extern "C" TESTAPP_API CCV_STATE ProgramILBTM() 
{   // Load EEPROM To ILB Test Module
//{ TestScape Parameters Auto Generated

//    BOOL chicklet - Custom = GetParmBool ("Chicklet - Custom");
// Enetr 8-character part number for custom chicklet
//    const char* custom Part No. = GetParmString ("Custom Part No.");
//} TestScape Parameters

// Start writing your test function here.
	if (TRUE == tester->GetGParmBool ("FactoryTestMode")) 
   {
		Program_a_Chicklet ();
	}
	return CCV_PASSED;
}

