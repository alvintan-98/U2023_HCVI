/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// Systinven.cpp
// By: Pat Mallon	8/1/01
//
// Program to inventory system, read part numbers and revs.
// Also checks revs against a file.
// ========================================================================= 

#include "StdAfx.h"
#include <stdio.h>

#ifdef WIN32 

#include "TestExecApi.h"
#include "CheckRevs.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter
void CheckInventory(int slotNum);

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
	CheckInventory(1);
//End of tests
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

#endif

#ifndef WIN32

#include "../../Source/IDrivers/Dsq/Dsq.h"
#include "../../Source/IDrivers/Dpc/Dpc.h"
#include "../../Source/IDrivers/Sba/Sba.h"

#include "../../Source/IDrivers/Dsq/DsqIDriver.h"
#include "../../Source/IDrivers/Dpc/DpcIDriver.h"


#include "TestExec.h"
#include "TraceMessage.h"
#include "DLog.h"

#include "CheckRevs.h"

UNIX_STATIC Dsq*        dsq      = NULL;
UNIX_STATIC Dpc*        dpc      = NULL;
UNIX_STATIC Sba*        sba      = NULL;
UNIX_STATIC StiTesterApi* tester = NULL;


static void TraceMessage (const char * message, const char * objectId = "")
{
    StiTraceForEnvision ( message, STITRACE_DRIVER_CHECKER, STITRACE_STATUS_DEBUG );
};

#endif

void CheckInventory(int slotNum)
{
	char			compositeStr[512];
	char			compositeStr2[512];
	char			seperatorStr[512];
	char			outPutStr[512];
	char			serialStr[512];
	char			backplanepnStr[20];
	char			pnStr[20];
	char			brick[10];
	char			brkTyp[10];
	char			ports[10];
	char			bvStr[2];
	char			brStr[2];
	char			timest[20];
	char			timest1[20];
	char			companyStr[9];
	char			statusStr[10];
	char			brdName[9];
	char			dlogbrdName[9];
	char			prg1s[10];
	char			prg2s[10];
	char			prg3s[10];
	char			prg4s[10];
	char			prg5s[10];
	char			prg6s[10];
	char			frmRevStr[4];
	char			temp[10];
	char			temp2[10];
	char			dlogStr[50];
	char			fpgaPn1[15];
	char			fpgaPn2[15];
	bool			reportOnly = false;
	int				slot;
	int				box;
	int				i;
	int				revi;
	int				arevi = 0;
	int				pni,pn1,pn2,pn3 = 0;
	int				apni = 0;
	int				stat;
	unsigned short  bricks;
	unsigned short  frmRev;
	unsigned short  brdId;
	unsigned short  prg1;
	unsigned short  prg2;
	unsigned short  prg3;
	unsigned short  prg4;
	unsigned short  prg5;
	unsigned short  prg6;
	bool			odd;
	StiFlashHeader	currentHeader;
	StiFlashHeader	boxHeader;
	unsigned short reg_read,reg_read_mask;
	unsigned short mask;
	PBoardRegDef	regAddr;

	FILE *outFile;
	FILE *inFile;
	char fullPath[80];
	char altfullPath[80];
	char computerName[50];
	char inPath[80];
	char altinPath[80];
	unsigned long length = 50;

//Get computer name
	sprintf(computerName,"");
	GetComputerName(computerName,&length);

//Read BackPlane Header
	currentHeader.SetCompany("");
	STISTATUS status = sba->ReadEEPromHeader  (0,currentHeader,INV_EEPROM_BASE);
	if (status != STISTATUS_OK)
	{
		tester->SetFailed();
		tester->DLog(0,"No Tester Found","Backplane Header May Be Blank. Or Tester Is Not On.");
		return;
	}
	sprintf(serialStr,"%s",currentHeader.GetSerialNumber());
	sprintf(backplanepnStr,"%s-",currentHeader.GetPartNumber());
	sprintf(bvStr,"%s",currentHeader.GetBoardVersion());
	strcat(backplanepnStr,bvStr);

//Create paths and files from computer name	
	#ifdef WIN32
		//sprintf(fullPath,"t:\\systinvenfiles\\%s.txt",serialStr);
		sprintf(fullPath,"c:\\testscape\\testprograms\\systinven\\%s.txt",computerName);
		sprintf(inPath,"t:\\systinvenfiles\\PartRevs.txt");
		sprintf(altinPath,"c:\\testscape\\maintenance\\cx_data\\PartRevs.txt");
	#else
		char dir[512];
		EnvisionGetCalibrationDir(dir);
		sprintf(fullPath,"%sinv_%s.txt",dir,serialStr);
		sprintf(inPath,"%s%s",dir,"PartRevs.txt");
	#endif

	sprintf(dlogStr,"%s",fullPath);

	tester->DLog(0,"A record of this report is saved at",dlogStr);

	outFile = fopen(fullPath,"w");
//Look for infile
	if((inFile = fopen(inPath,"r")) == NULL )
	{
		if((inFile = fopen(altinPath,"r")) == NULL )
		{
			reportOnly = true;
		}
		else
		{
			reportOnly = false;
		}
	}
	else
	{
		reportOnly = false;
	}

//Header for file saved on system
	sprintf(compositeStr,"%s\n","");
	fputs( compositeStr,outFile );
	sprintf(seperatorStr,"%s\n","|------|------|-------|--------------|-----------|--------|-------|----------|----------|----------|----------|----------|----------|");
    fputs(  seperatorStr,outFile );
	sprintf(compositeStr,"%s\n","| Stat | Slot | Board |      Part    |   Serial  |  BOARD |  BIF  |   PRG1   |   PRG2   |   PRG3   |   PRG4   |   PRG5   |   PRG6   |");
	fputs( compositeStr,outFile );
	sprintf(compositeStr,"%s\n","|      | Num. | Name  |     Number   |   Number  |   REV. |  REV. |   REV.   |   REV.   |   REV.   |   REV.   |   REV.   |   REV.   |");
    fputs( compositeStr,outFile );
	fputs( seperatorStr,outFile );

//Start of loop for slots
	slot = 6;//for (slot = 0; slot <= 21; slot++)
	{
		prg1 = prg2 = prg3 = prg4 = prg5 = prg6 = arevi = pni = stat = 0;
		
		sprintf(brdName,"NEW");
		sprintf(dlogbrdName,"NEW");
		if(reportOnly)
		{
			sprintf(statusStr,"OK");
		}
		else
		{
			sprintf(statusStr,"PASS");
		}

//Get Board ID and FirmWare Rev
		sba->ReadRegister(slot,0,&brdId);
		sba->ReadRegister(slot,1,&frmRev);
		frmRev = frmRev>>8;
//Convert FirmWare Rev from int to string
		sprintf(frmRevStr,"%d",frmRev);

//Read Board Header
		currentHeader.SetCompany("");
		STISTATUS status = sba->ReadEEPromHeader  (slot,currentHeader,INV_EEPROM_BASE);
		if (status != STISTATUS_OK)
		{
			sprintf(brdName,"EMPTY");
			//tester->DLog(slot,brdName, "");
		}
		else
		{
			sprintf(companyStr,"%s",currentHeader.GetCompany());
			sprintf(serialStr,"%s",currentHeader.GetSerialNumber());
			sprintf(bvStr,"%s",currentHeader.GetBoardVersion());
			sprintf(pnStr,"%s-",currentHeader.GetPartNumber());
			sprintf(brStr,"%s",currentHeader.GetBoardRevision());
			sprintf(timest,"%s",currentHeader.GetTimeStamp());
			strcat(pnStr,bvStr);
			sprintf(timest1,"");
			strncat(timest1,timest,10);
			sscanf(brStr,"%d",&arevi);
			sscanf(pnStr,"%d",&pni);

//Convert Part number string into an int
			sscanf(pnStr,"%d %d %d",&pn1,&pn2,&pn3);
			pn1 = abs(pn1)*1e6;
			pn2 = abs(pn2)*100;
			pn3 = abs(pn3);
			apni = pn1+pn2+pn3;

//Name the boards for DLOG
			if (brdId == 0x7a)
			{
				sprintf(dlogbrdName,"BPL");
			}
			if (brdId == 0x79)
			{
				sprintf(dlogbrdName,"SBA");
			}
			if (brdId == 0x89)
			{
				sprintf(dlogbrdName,"OVI");
			}
			if (brdId == 0x9e)
			{
				if(!strcmp(pnStr,"974-0120-00"))
				{
					sprintf(dlogbrdName,"DIG");
				}
				
				if(!strcmp(pnStr,"974-0121-00"))
				{
					sprintf(dlogbrdName,"AWG");
				}
			}
			if (brdId == 0xc1)
			{
				sprintf(dlogbrdName,"DPC");
			}
			if (brdId == 0xc2)
			{
				sprintf(dlogbrdName,"DSQ");
			}

			sprintf(dlogStr,"%s Part Number",dlogbrdName);
			
			if(reportOnly)
			{
				tester->DLog(slot,dlogStr,apni, U_INT, pnStr);
			}
			else
			{
//Search file for part number and revision
				stat = SearchPart(inFile,pnStr,brStr,&pni,&revi);
				if (stat == 1)
				{
					sprintf(statusStr,"FAIL");
					strcat(pnStr,"*");
					sprintf(dlogStr,"Unknown Part Number");
				}

				tester->DLog(slot,dlogStr,apni,pni,pni, U_INT, pnStr);
			}
				
			if (!strncmp(dlogStr,"Unknown Part Number",12))
			{
				sprintf(dlogStr,"Revision Also Unknown ");
			}
			else
			{
				sprintf(dlogStr,"%s Revision",dlogbrdName);
			}
		
			if (stat == 2)
			{
				sprintf(statusStr,"FAIL");
				strcat(brStr,"*");	
			}

			sprintf(prg1s,"S/N %s",serialStr);

			if(reportOnly)
			{
				tester->DLog(slot,dlogStr,arevi,U_INT, prg1s);
			}
			else
			{
				tester->DLog(slot,dlogStr,arevi,revi,revi, U_INT, prg1s);
			}
		}	
//Read firmware revisions and create labels for file saved on system  
//BackPlane
			if (brdId == 0x7a)
			{
				sprintf(prg1s,"");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");
				sprintf(brdName,"BPL");
				sprintf(frmRevStr,"");
			}
//StepBus Adapter
			if (brdId == 0x79)
			{
				sprintf(prg1s,"");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");
				sprintf(brdName,"SBA");
				sprintf(dlogStr,"%s Revision","SBA Bus Interface");
				sprintf(fpgaPn1,"806-0068-00");

				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(frmRevStr,"*");
					}
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}	
			}
//Octal VI				
			if (brdId == 0x89)
			{
				sprintf(prg1s,"");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");
				sprintf(brdName,"OVI");
				sprintf(dlogStr,"%s Revision","OVI Bus Interface");
				sprintf(fpgaPn1,"806-0048-00");
				
				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(frmRevStr,"*");
					}
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}
			}
//AWG and DIG			
			if (brdId == 0x9e)
			{
				sprintf(prg1s,"CH A=");
				sprintf(prg2s,"CH B=");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");

				sprintf(fpgaPn1,"806-0049-00");

				if(!reportOnly)
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(frmRevStr,"*");
					}
				}

				sba->ReadRegister(slot,0x100,&prg1);
				sprintf(temp,"%d",prg1);
				strcat(prg1s,temp);
				
				sba->ReadRegister(slot,0x180,&prg2);
				sprintf(temp2,"%d",prg2);
				strcat(prg2s,temp2);
				
				if(!strcmp(pnStr,"974-0120-00"))
				{
					sprintf(dlogStr,"%s Revision","DIG Bus Interface");
					if(reportOnly)
					{
						tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
					}
					else
					{
						tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
					}

					sprintf(brdName,"DIG");
					sprintf(dlogStr,"%s Revision","DIG Channel A");
					sprintf(fpgaPn1,"806-0050-00");

					if(reportOnly)
					{
						tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"FAIL");
							strcat(prg1s,"*");
						}
						tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
					}
					
					sprintf(dlogStr,"%s Revision","DIG Channel B");
					sprintf(fpgaPn2,"806-0050-00");
					if(reportOnly)
					{
						tester->DLog(slot,dlogStr,prg2,U_INT, fpgaPn2);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn2,temp2,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"FAIL");
							strcat(prg2s,"*");
						}
						tester->DLog(slot,dlogStr,prg2,revi,revi, U_INT, fpgaPn2);
					}
				}
				
				if(!strcmp(pnStr,"974-0121-00"))
				{
					sprintf(fpgaPn1,"806-0049-00");
					sprintf(dlogStr,"%s Revision","AWG Bus Interface");

					if(reportOnly)
					{
						tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
					}
					else
					{
						tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
					}

					sprintf(brdName,"AWG");
					sprintf(dlogStr,"%s Revision","AWG Channel A");
					sprintf(fpgaPn1,"806-0051-00");

					if(reportOnly)
					{
						tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"FAIL");
							strcat(prg1s,"*");
						}
						tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
					}
					
					//strcat(temp2,"  806-0051-00");
					sprintf(dlogStr,"%s Revision","AWG Channel B");
					sprintf(fpgaPn2,"806-0051-00");
					
					if(reportOnly)
					{
						tester->DLog(slot,dlogStr,prg2,U_INT, fpgaPn2);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn2,temp2,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"FAIL");
							strcat(prg2s,"*");
						}
						tester->DLog(slot,dlogStr,prg2,revi,revi, U_INT, fpgaPn2);
					}
				}					
			}
//Digital Pin Card
			if (brdId == 0xc1)
			{
				sprintf(prg1s,"SVM=");
				sprintf(prg2s,"LVM=");
				sprintf(prg3s,"HRAM=");
				sprintf(prg4s,"RRAM=");
				sprintf(prg5s,"TMU=");
				sprintf(prg6s,"");
				sprintf(brdName,"DPC");
				
				sprintf(dlogStr,"%s Revision","DPC Bus Interface");
				sprintf(fpgaPn1,"806-0062-00");

				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,frmRev,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(frmRevStr,"*");
					}
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}

				mask = 0xFF00;
				reg_read = GETREG (dpc, slot, DPC_SVM_STATUS);
				reg_read_mask  = (reg_read & mask) >> 8;
				regAddr  = GETADDR ( dpc, slot, DPC_SVM_STATUS);
				prg1 = reg_read_mask;
				sprintf(temp,"%d",prg1);
				strcat(prg1s,temp);
				sprintf(dlogStr,"%s Revision","DPC SVM");
				sprintf(fpgaPn1,"806-0063-00");

				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(prg1s,"*");
					}
					tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
				}

				mask = 0xFF00;
				reg_read = GETREG (dpc, slot, DPC_LVM_STATUS);
				reg_read_mask  = (reg_read & mask) >> 8;
				regAddr  = GETADDR ( dpc, slot, DPC_LVM_STATUS);
				prg2 = reg_read_mask;
				sprintf(temp,"%d",prg2);
				strcat(prg2s,temp);
				sprintf(dlogStr,"%s Revision","DPC LVM");
				sprintf(fpgaPn1,"806-0064-00");

				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,prg2,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(prg2s,"*");
					}
				tester->DLog(slot,dlogStr,prg2,revi,revi, U_INT, fpgaPn1);
				}
				
				mask = 0xFF00;
				reg_read = GETREG (dpc, slot, DPC_HRAM_STATUS);
				reg_read_mask  = (reg_read & mask) >> 8;
				regAddr  = GETADDR ( dpc, slot, DPC_HRAM_STATUS);
				prg3 = reg_read_mask;
				sprintf(temp,"%d",prg3);
				strcat(prg3s,temp);
				sprintf(dlogStr,"%s Revision","DPC HRAM");
				sprintf(fpgaPn1,"806-0065-00");

				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,prg3,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(prg3s,"*");
					}
					tester->DLog(slot,dlogStr,prg3,revi,revi, U_INT, fpgaPn1);
				}

				mask = 0xFF00;
				reg_read = GETREG (dpc, slot, DPC_RRAM_STATUS);
				reg_read_mask  = (reg_read & mask) >> 8;
				regAddr  = GETADDR ( dpc, slot, DPC_RRAM_STATUS);
				prg4 = reg_read_mask;
				sprintf(temp,"%d",prg4);
				strcat(prg4s,temp);
				sprintf(dlogStr,"%s Revision","DPC RRAM");
				sprintf(fpgaPn1,"806-0066-00");

				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,prg4,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(prg4s,"*");
					}
					tester->DLog(slot,dlogStr,prg4,revi,revi, U_INT, fpgaPn1);
				}

				mask = 0xFF00;
				reg_read = GETREG (dpc, slot, DPC_TMU_SYNC_STATUS);
				reg_read_mask  = (reg_read & mask) >> 8;
				regAddr  = GETADDR ( dpc, slot, DPC_TMU_SYNC_STATUS);
				prg5 = reg_read_mask;
				sprintf(temp,"%d",prg5);
				strcat(prg5s,temp);
				sprintf(dlogStr,"%s Revision","DPC TMU SYNC");
				sprintf(fpgaPn1,"806-0067-00");

				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,prg5,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(prg5s,"*");
					}
					tester->DLog(slot,dlogStr,prg5,revi,revi, U_INT, fpgaPn1);
				}
			}
//Digital Sequencer
			if (brdId == 0xc2)
			{
				sprintf(prg1s,"SEQ=");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");
				sprintf(brdName,"DSQ");
				sprintf(dlogStr,"%s Revision","DSQ Bus Interface");
				sprintf(fpgaPn1,"806-0060-00");

				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,frmRev,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(frmRevStr,"*");
					}
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}

				sba->ReadRegister(slot,0x10e,&prg1);
				sprintf(temp,"%d",prg1);
				strcat(prg1s,temp);
				sprintf(dlogStr,"%s Revision","DSQ Sequencer");
				sprintf(fpgaPn1,"806-0031-00");

				if(reportOnly)
				{
					tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(prg1s,"*");
					}
					tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
				}
			}

//Main OutPut for file saved on system 
			sprintf(outPutStr,"| %4s | %4i | %5s | %12s | %9s | %6s | %5s | %8s | %8s | %8s | %8s | %8s | %8s |\n",
				               statusStr,slot,brdName,pnStr,serialStr,brStr,frmRevStr,prg1s,prg2s,prg3s,prg4s,prg5s,prg6s);
			fputs(outPutStr,outFile);
			fputs( seperatorStr,outFile );

//Read TMU Header			
			if (brdId == 0xc2)
			{
				sprintf(prg1s,"");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");
				sprintf(brdName,"TMU");
				sprintf(frmRevStr,"");

				currentHeader.SetCompany("");
				STISTATUS status = dsq->ReadTmuEEPromHeader(slot,currentHeader);
				if (status != STISTATUS_OK)
				{
					tester->SetFailed();
					sprintf(statusStr,"FAIL");
					sprintf(pnStr,"Not Found");
					sprintf(serialStr,"");
					sprintf(bvStr,"");
					sprintf(brStr,"");
					sprintf(dlogStr,"TMU Not Found");
					tester->DLog(slot,dlogStr,0, U_INT);
				}
				else
				{
					sprintf(serialStr,"%s",currentHeader.GetSerialNumber());
					sprintf(pnStr,"%s-",currentHeader.GetPartNumber());
					sprintf(bvStr,"%s",currentHeader.GetBoardVersion());
					sprintf(brStr,"%s",currentHeader.GetBoardRevision());
					sprintf(timest,"%s",currentHeader.GetTimeStamp());
					strcat(pnStr,bvStr);
					sscanf(brStr,"%d",&arevi);

					sscanf(pnStr,"%d %d %d",&pn1,&pn2,&pn3);
					pn1 = abs(pn1)*1e6;
					pn2 = abs(pn2)*100;
					pn3 = abs(pn3);
					apni = pn1+pn2+pn3;

					sprintf(dlogStr,"TMU Part Number");

					if(reportOnly)
					{
						tester->DLog(slot,dlogStr,apni,U_INT, pnStr);
					}
					else
					{
						stat = SearchPart(inFile,pnStr,brStr,&pni,&revi);
						if (stat == 1)
						{
							sprintf(statusStr,"FAIL");
							strcat(pnStr,"*");
						}
						tester->DLog(slot,dlogStr,apni,pni,pni, U_INT, pnStr);
					}
					sprintf(dlogStr,"TMU Revision");

					if(reportOnly)
					{
						tester->DLog(slot,dlogStr,arevi,U_INT, serialStr);
					}
					else
					{
						if (stat == 2)
						{
							sprintf(statusStr,"FAIL");
							strcat(brStr,"*");	
						}
						tester->DLog(slot,dlogStr,arevi,revi,revi, U_INT, serialStr);
					}
				}

//OutPut for TMU					
					sprintf(outPutStr,"| %4s | %4i | %5s | %12s | %9s | %6s | %5s | %8s | %8s | %8s | %8s | %8s | %8s |\n",
						statusStr,slot,brdName,pnStr,serialStr,brStr,frmRevStr,prg1s,prg2s,prg3s,prg4s,prg5s,prg6s);
					fputs(outPutStr,outFile);
					fputs( seperatorStr,outFile );
			}
	}
//Check For Bricks
		
		if (!strncmp(backplanepnStr,"956-0192-00",12))
		{
			fputs("\n",outFile);
		}
		else
		{
			tester->DLog(0,"","");
			tester->DLog(0,"BRICKS","Number And Position");
			fputs("\n",outFile);
		                      fputs("            BRICKS\n",outFile);
			sprintf(compositeStr,"%s\n","|-----------------------------|");
			fputs(compositeStr,outFile);
			sprintf(compositeStr,"%s\n","| Position |  Type  |  Ports  |");
			fputs(compositeStr,outFile);
			sprintf(compositeStr,"%s\n","|----------|--------|---------|");
			fputs(compositeStr,outFile);
	
			for(i = 0x10; i <= 0x110; i += 0x100)
			{
				sprintf(brkTyp,"NONE");
				sprintf(ports,"");
				if(i == 0x10)
				{
					sprintf(brick,"Left");
					odd = TRUE;
				}
				else
				{
					sprintf(brick,"Right");
					odd = FALSE;
				}

				sba->ReadRegister(0,i,&bricks);
				bricks = bricks>>8;
				if (bricks == 0x8)
				{
					sprintf(brkTyp,"Vector");
					if (odd)
					{
						sprintf(ports,"1,3,5,7");
					}
					else
					{
						sprintf(ports,"2,4,6,8");
					}
				}
				sprintf(compositeStr,"| %8s | %6s | %7s |\n",brick,brkTyp,ports);
				sprintf(compositeStr2,"%s %s %s",brick,brkTyp,ports);
				
				if (bricks == 0x28)
				{
					sprintf(brkTyp,"Vector");
					if (odd)
					{
						sprintf(ports,"1,3,5");
					}
					else
					{
						sprintf(ports,"2,4,6");
					}
				}
					sprintf(compositeStr,"| %8s | %6s | %7s |\n",brick,brkTyp,ports);
					sprintf(compositeStr2,"%s %s %s",brick,brkTyp,ports);
					
				if (bricks == 0x09)
				{
					sprintf(brkTyp,"Vector");
					if (odd)
					{
						sprintf(ports,"1,3");
					}
					else
					{
						sprintf(ports,"2,4");
					}
				}
					sprintf(compositeStr,"| %8s | %6s | %7s |\n",brick,brkTyp,ports);
					sprintf(compositeStr2,"%s %s %s",brick,brkTyp,ports);
					
				if (bricks == 0x0f)
				{
					sprintf(brkTyp,"Vector");
					if (odd)
					{
						sprintf(ports,"1");
					}
					else
					{
						sprintf(ports,"2");
					}
				}
					sprintf(compositeStr,"| %8s | %6s | %7s |\n",brick,brkTyp,ports);
					sprintf(compositeStr2,"%s  %s",brick,brkTyp,ports);
					
				tester->DLog(0,compositeStr2,ports);
				fputs(compositeStr,outFile);
			
				sprintf(compositeStr,"%s\n","|----------|--------|---------|");
				fputs(compositeStr,outFile);
			}	
		}

// Read Rack
		stat = 0;
		for (box = 1; box <= 14; box++)
		{
			if(sba->FlashIdPresent(box))
				stat = 1;
		}

		if (stat)
		{
			tester->DLog(0,"","");
			fputs("\n",outFile);
			tester->DLog(0,"RACK","");

//Header for file saved on network
			sprintf(seperatorStr,"%s\n","|------|------|-------|--------------|-----------|--------|");
								  fputs("                         RACK\n",outFile);
			fputs( seperatorStr,outFile );
			sprintf(compositeStr,"%s\n","| Stat | Box  | Board |      Part    |   Serial  |  BOARD |");
			fputs( compositeStr,outFile );

			sprintf(compositeStr,"%s\n","|      | Num. | Name  |     Number   |   Number  |   REV. |");
			fputs( compositeStr,outFile );

			
			fputs( seperatorStr,outFile );


			for (box = 1; box <= 14; box++)
			{
				stat = 0;
				status = sba->ReadBoxFlashHeader(box, boxHeader);
				if (status == STISTATUS_OK)
				{
					if(reportOnly)
					{
						sprintf(statusStr,"OK");
					}
					else
					{
						sprintf(statusStr,"PASS");
					}
					sprintf(serialStr,"%s",boxHeader.GetSerialNumber());
					sprintf(pnStr,"%s-",boxHeader.GetPartNumber());
					sprintf(bvStr,"%s",boxHeader.GetBoardVersion());
					sprintf(brStr,"%s",boxHeader.GetBoardRevision());
					sprintf(timest,"%s",boxHeader.GetTimeStamp());
					strcat(pnStr,bvStr);
					sscanf(brStr,"%d",&arevi);

					sscanf(pnStr,"%d %d %d",&pn1,&pn2,&pn3);
					pn1 = abs(pn1)*1e6;
					pn2 = abs(pn2)*100;
					pn3 = abs(pn3);
					apni = pn1+pn2+pn3;

					sprintf(dlogbrdName,"NEW ");
					sprintf(brdName,"NEW");
					if(!strcmp(pnStr,"974-0103-00"))
					{
						sprintf(dlogbrdName,"AWG");
						sprintf(brdName,"AWG");
					}
					
					if(!strcmp(pnStr,"974-0200-00") || !strcmp(pnStr,"974-0108-00"))
					{
						sprintf(dlogbrdName,"SRG");
						sprintf(brdName,"SRG");
					}

					if(!strcmp(pnStr,"974-0082-00"))
					{
						sprintf(dlogbrdName,"IQM");
						sprintf(brdName,"IQM");
					}

//Search file for part number and revision
					sprintf(dlogStr,"%s Part Number",dlogbrdName);

					if(reportOnly)
					{
						tester->DLog(box,dlogStr,apni,U_INT, pnStr);
					}
					else
					{
						stat = SearchPart(inFile,pnStr,brStr,&pni,&revi);
						if (stat == 1)
						{
							sprintf(statusStr,"FAIL");
							strcat(pnStr,"*");
							sprintf(dlogStr,"Unknown Part Number");
						}
						tester->DLog(box,dlogStr,apni,pni,pni, U_INT, pnStr);
					}

					if (!strncmp(dlogStr,"Unknown Part Number",12))
					{
						sprintf(dlogStr,"Revision Also Unknown ");
					}
					else
					{
						sprintf(dlogStr,"%s Revision",dlogbrdName);
					}
					
					if (stat == 2)
					{
						sprintf(statusStr,"FAIL");
						strcat(brStr,"*");	
					}
					
					sprintf(prg1s,"S/N %s",serialStr);
					
					if(reportOnly)
					{
						tester->DLog(box,dlogStr,arevi,U_INT, prg1s);
					}
					else
					{
						tester->DLog(box,dlogStr,arevi,revi,revi, U_INT, prg1s);
					}
//Output for RACK
					sprintf(outPutStr,"| %4s | %4i | %5s | %12s | %9s | %6s |\n",
									   statusStr,box,brdName,pnStr,serialStr,brStr);
					fputs(outPutStr,outFile);
					fputs( seperatorStr,outFile );
				}
				
			}
		}

	sprintf(compositeStr,"A record of this report is saved at %s",fullPath);
	TraceMessage(compositeStr);
	fclose(outFile);
	if(!reportOnly)
	{
		fclose(inFile);
	}
}


int SearchPart(FILE *File,char apnStr[20],char abrStr[4],int *epnInt,int *ebrInt)
{
	char ebrStr[4];
	char epnStr[20];
	char compositeStr[512];
	int statusStr = 0;
	int pn1,pn2,pn3 = 0;
	int eFbri = 0;
	int aRevi = 0;

	rewind(File);
	sprintf(epnStr,"");

	while (!feof(File))
	{
		fgets(compositeStr,512,File);

		sscanf(compositeStr,"%s" "%s",epnStr,ebrStr);

		if (!strncmp(epnStr,apnStr,12))
		{
			statusStr = 0;
			sscanf(ebrStr,"%d",&eFbri);
			sscanf(abrStr,"%d",&aRevi);
			
			sscanf(epnStr,"%d %d %d",&pn1,&pn2,&pn3);
			pn1 = abs(pn1)*1e6;
			pn2 = abs(pn2)*100;
			pn3 = abs(pn3);

			*epnInt = pn1+pn2+pn3;

			if (eFbri == aRevi)
			{
				statusStr = 0;
			}
			else
			{			
				statusStr = 2;
			}
			break;
		}
		else
		{
			*epnInt = 0;
			statusStr = 1;
		}
	}
	
	*ebrInt = eFbri;

	return (statusStr);		
}


#ifndef WIN32
DRIVER_API void Inventory()
{
	dsq=new Dsq;
	sba=new Sba;
	dpc=new Dpc;

	CheckInventory();

	delete dsq;
	delete sba;
	delete dpc;
}

#endif