/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// Systinven.cpp
// By: Pat Mallon	8/1/01
//
// Program to inventory system, read part numbers and revs.
// Also checks revs against a file if file is available.
// Added check for last cal	3/19/02
// Reformated printout to file	3/19/02
// ========================================================================= 

#include "StdAfx.h"
#include <stdio.h>

#ifdef WIN32 

#include "TestExecApi.h"
#include "SystInven.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter
void CheckInventory();

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
	CheckInventory();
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

#include "SystInven.h"

UNIX_STATIC Dsq*        dsq      = NULL;
UNIX_STATIC Dpc*        dpc      = NULL;
UNIX_STATIC Sba*        sba      = NULL;
UNIX_STATIC StiTesterApi* tester = NULL;


static void TraceMessage (const char * message, const char * objectId = "")
{
    StiTraceForEnvision ( message, STITRACE_DRIVER_CHECKER, STITRACE_STATUS_DEBUG );
};

#endif

void CheckInventory()
{
	char			compositeStr[512];
	char			compositeStr2[512];
	char			seperatorStr[512];		//Seperator For File Header
	char			outFileStr[512];		//Output To File
	char			serialStr[512];
	char			backplanePnStr[20];
	char			boardPnStr[20];
	char			brick[10];
	char			brkTyp[10];
	char			ports[10];
	char			bvStr[2];
	char			brStr[2];
	char			timest[20];
	char			timest1[20];
	char			companyStr[9];
	char			statusStr[10];			//Pass Fail For File
	char			brdName[9];
	char			dlogbrdName[9];
	char			prg1s[20];
	char			prg2s[20];
	char			prg3s[20];
	char			prg4s[20];
	char			prg5s[20];
	char			prg6s[20];
	char			frmRevStr[4];			//
	char			temp[10];
	char			temp2[10];
	char			dlogStr[50];
	char			fpgaPn1[15];
	char			fpgaPn2[15];
	bool			reportOnly = false;
	bool			reportStatus = true;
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
	char computerName[50];
	FILE *outFile;							//File Saved To System									
	FILE *inFile;							//File For Comparing Part Numbers And Revisions
	char outFilePath[80];					//Path To File Saved To System
	char inPath[80];						//Path To File For Comparing Part Numbers And Revisions 
	char altinPath[80];						//Alternet Path To File For Comparing Part Numbers And Revisions
	unsigned long length = 50;
	CCV_STATE calState;
	const char *CCV_STATE_STR[6] = {"FAILED","PASSED","ABORTED","NOT_RUN","INCOMPLETE","NO_CCV"};
	time_t calDate;
	char calDateStr[100];
	char *getCalDate = NULL;
	char intermeddate[50]; 
	char cutDate[50];
	char brdPn8[50];
	TESTHEAD_SLOT_TYPE slotType;

//Get computer name
	sprintf(computerName,"");
#ifdef WIN32
	GetComputerName(computerName,&length);
#else
        FILE *fr;
        system("/usr/bin/hostname > /tmp/tmp_name");
        fr = fopen ("/tmp/tmp_name", "r");
        if (fr)
        {
                fgets(computerName, length, fr);
                fclose(fr);
                system ("rm /tmp/tmp_name");
        }
#endif

//Read BackPlane Header. Bail if you can't.
	currentHeader.SetCompany("");
	STISTATUS status = sba->ReadEEPromHeader  (0,currentHeader,INV_EEPROM_BASE);
	if (status != STISTATUS_OK)
	{
		tester->SetFailed();
		tester->DLog(0,"No Tester Found","Header May Be Blank Or Tester Is Not On.");
		return;
	}

//Used to find Poky or Tester For Bricks
	sprintf(serialStr,"%s",currentHeader.GetSerialNumber());
	sprintf(backplanePnStr,"%s-",currentHeader.GetPartNumber());
	sprintf(bvStr,"%s",currentHeader.GetBoardVersion());
	strcat(backplanePnStr,bvStr);

//Create paths and files from computer name	
	#ifdef WIN32
		sprintf(outFilePath,"c:\\testscape\\testprograms\\systinven\\%s.txt",computerName);
		sprintf(inPath,"t:\\systinvenfiles\\PartRevs.txt");
		sprintf(altinPath,"c:\\testscape\\maintenance\\cx_data\\PartRevs.txt");
	#else
		char dir[512];
		EnvisionGetCalibrationDir(dir);
		length = sprintf(outFilePath,"%sinv_%s",dir,computerName);
		sprintf(&(outFilePath[length-1]),"%s", ".txt");
		sprintf(inPath,"%s%s",dir,"PartRevs.txt");
	#endif

	sprintf(dlogStr,"%s",outFilePath);

	tester->DLog(0,"A record of this report is saved at",dlogStr);

	outFile = fopen(outFilePath,"w");

//Look for infile Used To Compair Part Numbers And Revs
					//On T Drive
	if((inFile = fopen(inPath,"r")) == NULL )
	{
						// Or C Drive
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

#ifndef WIN32
        sprintf(compositeStr, "%s%s\n", "Computer Name: ", computerName);
        fputs( compositeStr,outFile );
#endif

//Header for file saved on system
	sprintf(compositeStr,"%s\n","");
	fputs( compositeStr,outFile );
	sprintf(seperatorStr,"%s\n","----|-------|---------------------------------------------------");
    fputs(  seperatorStr,outFile );
	sprintf(compositeStr,"%s\n","Slot| Stat  | Tests Run And Comments  		     ");
	fputs( compositeStr,outFile );
	fputs( seperatorStr,outFile );

//Start of loop for slots
	for (slot = 0; slot <= 21; slot++)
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
			sprintf(statusStr,"PASSED");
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
		if (status == STISTATUS_OK)
		{
			//fputs( seperatorStr,outFile );
			sprintf(companyStr,"%s",currentHeader.GetCompany());
			sprintf(serialStr,"%s",currentHeader.GetSerialNumber());
			sprintf(bvStr,"%s",currentHeader.GetBoardVersion());
			sprintf(boardPnStr,"%s-",currentHeader.GetPartNumber());
			sprintf(brdPn8,"%s",currentHeader.GetPartNumber());
			sprintf(brStr,"%s",currentHeader.GetBoardRevision());
			sprintf(timest,"%s",currentHeader.GetTimeStamp());
			strcat(boardPnStr,bvStr);
			sprintf(timest1,"");
			strncat(timest1,timest,10);
			sscanf(brStr,"%d",&arevi);
			sscanf(boardPnStr,"%d",&pni);

//Convert Part number string into an int
			sscanf(boardPnStr,"%d %d %d",&pn1,&pn2,&pn3);
			pn1 = abs(pn1)*1000000;
			pn2 = abs(pn2)*100;
			pn3 = abs(pn3);
			apni = pn1+pn2+pn3;

			brdId=StiInstrumentConfig::ValidateBoardId(brdId);
			slotType=StiInstrumentConfig::BoardIdToType(brdId);
			if (slotType==TH_SLOT_DSPHR)
				slotType=StiInstrumentConfig::SlotTypeFromPartNumber(brdPn8);
			sprintf(dlogbrdName,StiInstrumentConfig::GetBoardTypeString(slotType));
			sprintf(dlogStr,"%s Part Number",dlogbrdName);
/*
			//Name the boards for DLOG
			if (brdId == 0x7a)
			{
				sprintf(dlogbrdName,"RF ");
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
				if(!strcmp(boardPnStr,"974-0120-00"))
				{
					sprintf(dlogbrdName,"DIG");
				}
				
				if(!strcmp(boardPnStr,"974-0121-00"))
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
			if (brdId == 0xDD)
			{
				sprintf(dlogbrdName,"PPVI");
			}
			if (brdId == 0xD7)
			{
				sprintf(dlogbrdName,"VI16");
			}

			sprintf(dlogStr,"%s Part Number",dlogbrdName);
			*/
			if(reportOnly)
			{
				sprintf(statusStr,"OK");
				sprintf(compositeStr,"%3i |%-7s| %s %s  S/N %s\n",slot,statusStr,dlogStr,boardPnStr,serialStr);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,apni, U_INT, boardPnStr);
			}
			else
			{

//Search file for part number and revision
				stat = SearchPart(inFile,boardPnStr,brStr,&pni,&revi);
				if (stat == 1)
				{
					sprintf(statusStr,"*FAILED");
					sprintf(dlogStr,"Unknown Part Number");
				}
				sprintf(compositeStr,"%3i |%-7s| %s %s  S/N %s\n",slot,statusStr,dlogStr,boardPnStr,serialStr);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,apni,pni,pni, U_INT, boardPnStr);
			}

//Getting lost after here				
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
				sprintf(statusStr,"*FAILED");	
			}

			sprintf(prg1s,"S/N %s",serialStr);

			if(reportOnly)
			{
				sprintf(statusStr,"OK");
				sprintf(compositeStr,"%3i |%-7s| %s %d\n",slot,statusStr,dlogStr,arevi);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,arevi,U_INT, prg1s);
			}
			else
			{
				sprintf(compositeStr,"%3i |%-7s| %s %d Expect %d\n",slot,statusStr,dlogStr,arevi,revi);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,arevi,revi,revi, U_INT, prg1s);
			}
			
//Check Cal State
			if(slotType == TH_SLOT_SBA || slotType == TH_SLOT_SBC)
			{
				sprintf(dlogStr,"%s No Calibration Required",dlogbrdName);
				sprintf(compositeStr,"%3i |%-7s| %s\n",slot,"NA",dlogStr);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,"");
			}
			else
			{
				calState = IDriver::GetBaseBoard(slot)->GetCalibrated();
				sprintf(dlogStr,"%s Calibration State:  %s",dlogbrdName,CCV_STATE_STR[calState]);
				if(strcmp(CCV_STATE_STR[calState],"NOT_RUN"))
				{
					sprintf(intermeddate,"%s","");
					sprintf(cutDate,"%s","");
					calDate = IDriver::GetBaseBoard(slot)->GetLastCalTime();
                    char tb[32];
					getCalDate = ctime_r( &calDate, tb );	// Convert to ASCII string
					*(getCalDate+25) = 0x00;
					sprintf(intermeddate,"%s",getCalDate);
					strncat(cutDate,intermeddate,24);
					sprintf(calDateStr,"%s",cutDate);
				}
				else
				{
					sprintf(calDateStr,"");
				}
				sprintf(compositeStr,"%3i |%-7s| %s Cal: %s\n",slot,CCV_STATE_STR[calState],dlogbrdName,calDateStr);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,calState, U_INT,calDateStr);
			}

//Read firmware revisions and create labels for file saved on system  
//BackPlane
			if (slotType == TH_SLOT_SBB)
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
			if (slotType == TH_SLOT_SBA)
			{
				sprintf(statusStr,"PASSED");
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
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| SBA Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(frmRevStr,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| SBA Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}	
			}

//Octal VI				
			if (slotType == TH_SLOT_OVI)
			{
				sprintf(statusStr,"PASSED");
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
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| OVI Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(frmRevStr,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| OVI Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}
			}

//AWG and DIG			
			if (slotType == TH_SLOT_DIG || slotType==TH_SLOT_AWG)
			{
				sprintf(statusStr,"PASSED");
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
						sprintf(statusStr,"*FAILED");
						strcat(frmRevStr,"*");
					}
				}

				sba->ReadRegister(slot,0x100,&prg1);
				sprintf(temp,"%d",prg1);
				strcat(prg1s,temp);
				
				sba->ReadRegister(slot,0x180,&prg2);
				sprintf(temp2,"%d",prg2);
				strcat(prg2s,temp2);
				
				if(!strcmp(boardPnStr,"974-0120-00"))
				{
					sprintf(dlogStr,"%s Revision","DIG Bus Interface");
					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| DIG Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
					}
					else
					{
						sprintf(compositeStr,"%3i |%-7s| DIG Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
					}

					sprintf(brdName,"DIG");
					sprintf(dlogStr,"%s Revision","DIG Channel A");
					sprintf(fpgaPn1,"806-0050-00");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| DIG Channel A %s Rev %d\n",slot,statusStr,fpgaPn1,prg1);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"*FAILED");
							strcat(prg1s,"*");
						}
						sprintf(compositeStr,"%3i |%-7s| DIG Channel A %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg1,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
					}
					
					sprintf(dlogStr,"%s Revision","DIG Channel B");
					sprintf(fpgaPn2,"806-0050-00");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| DIG Channel B %s Rev %d\n",slot,statusStr,fpgaPn1,prg2);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg2,U_INT, fpgaPn2);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn2,temp2,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"*FAILED");
							strcat(prg2s,"*");
						}
						sprintf(compositeStr,"%3i |%-7s| DIG Channel B %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg2,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg2,revi,revi, U_INT, fpgaPn2);
					}
				}
				
				if(!strcmp(boardPnStr,"974-0121-00"))
				{
					sprintf(fpgaPn1,"806-0049-00");
					sprintf(dlogStr,"%s Revision","AWG Bus Interface");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| AWG Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
					}
					else
					{
						sprintf(compositeStr,"%3i |%-7s| AWG Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
					}

					sprintf(brdName,"AWG");
					sprintf(dlogStr,"%s Revision","AWG Channel A");
					sprintf(fpgaPn1,"806-0051-00");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| AWG Channel A %s Rev %d\n",slot,statusStr,fpgaPn1,prg1);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"*FAILED");
							strcat(prg1s,"*");
						}
						sprintf(compositeStr,"%3i |%-7s| AWG Channel A %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg1,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
					}
					
					//strcat(temp2,"  806-0051-00");
					sprintf(dlogStr,"%s Revision","AWG Channel B");
					sprintf(fpgaPn2,"806-0051-00");
					
					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| AWG Channel B %s Rev %d\n",slot,statusStr,fpgaPn1,prg2);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg2,U_INT, fpgaPn2);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn2,temp2,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"*FAILED");
							strcat(prg2s,"*");
						}
						sprintf(compositeStr,"%3i |%-7s| AWG Channel B %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg2,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg2,revi,revi, U_INT, fpgaPn2);
					}
				}					
			}

//AWGHR  and DIGHR
			if (slotType == TH_SLOT_DIGHR || slotType==TH_SLOT_AWGHR)
			{
				sprintf(statusStr,"PASSED");
				sprintf(prg1s,"CH A=");
				sprintf(prg2s,"CH B=");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");

				sprintf(fpgaPn1,"***-****-**");

//			Comment when part number will be assigned
				reportStatus=reportOnly;
				reportOnly=1;

				if(!reportOnly)
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(frmRevStr,"*");
					}
				}

				sba->ReadRegister(slot,0x100,&prg1);
				sprintf(temp,"%d",prg1);
				strcat(prg1s,temp);
				
				sba->ReadRegister(slot,0x180,&prg2);
				sprintf(temp2,"%d",prg2);
				strcat(prg2s,temp2);
				
				if(slotType == TH_SLOT_DIGHR)
				{
					sprintf(dlogStr,"%s Revision","DIGHR Bus Interface");
					if(reportOnly) 
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| DIGHR Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
					}
					else
					{
						sprintf(compositeStr,"%3i |%-7s| DIGHR Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
					}

					sprintf(brdName,"DIGHR");
					sprintf(dlogStr,"%s Revision","DIGHR Channel A");
					sprintf(fpgaPn1,"***-****-**");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| DIGHR Channel A %s Rev %d\n",slot,statusStr,fpgaPn1,prg1);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"*FAILED");
							strcat(prg1s,"*");
						}
						sprintf(compositeStr,"%3i |%-7s| DIGHR Channel A %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg1,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
					}
					
					sprintf(dlogStr,"%s Revision","DIGHR Channel B");
					sprintf(fpgaPn2,"***-****-**");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| DIGHR Channel B %s Rev %d\n",slot,statusStr,fpgaPn1,prg2);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg2,U_INT, fpgaPn2);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn2,temp2,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"*FAILED");
							strcat(prg2s,"*");
						}
						sprintf(compositeStr,"%3i |%-7s| DIGHR Channel B %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg2,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg2,revi,revi, U_INT, fpgaPn2);
					}
				}
				
				if(slotType == TH_SLOT_AWGHR)
				{
					sprintf(fpgaPn1,"***-****-**");
					sprintf(dlogStr,"%s Revision","AWGHR Bus Interface");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| AWGHR Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
					}
					else
					{
						sprintf(compositeStr,"%3i |%-7s| AWGHR Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
					}

					sprintf(brdName,"AWGHR");
					sprintf(dlogStr,"%s Revision","AWGHR Channel A");
					sprintf(fpgaPn1,"***-****-**");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| AWGHR Channel A %s Rev %d\n",slot,statusStr,fpgaPn1,prg1);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"*FAILED");
							strcat(prg1s,"*");
						}
						sprintf(compositeStr,"%3i |%-7s| AWGHR Channel A %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg1,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
					}
					
					//strcat(temp2,"  806-0051-00");
					sprintf(dlogStr,"%s Revision","AWGHR Channel B");
					sprintf(fpgaPn2,"***-****-**");
					
					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| AWGHR Channel B %s Rev %d\n",slot,statusStr,fpgaPn1,prg2);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg2,U_INT, fpgaPn2);
					}
					else
					{
						stat = SearchPart(inFile,fpgaPn2,temp2,&pni,&revi);
						if (stat == 1 || stat == 2)
						{
							sprintf(statusStr,"*FAILED");
							strcat(prg2s,"*");
						}
						sprintf(compositeStr,"%3i |%-7s| AWGHR Channel B %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg2,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,prg2,revi,revi, U_INT, fpgaPn2);
					}
				}
				reportOnly=reportStatus;
			}

//  DigHS
			if (slotType == TH_SLOT_DIGHS)
			{
				sprintf(statusStr,"PASSED");
				sprintf(prg1s,"WFMS=");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");

				sprintf(fpgaPn1,"***-****-**");

//			Comment when part number will be assigned
				reportStatus=reportOnly;
				reportOnly=1;

				if(!reportOnly)
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(frmRevStr,"*");
					}
				}

				sba->ReadRegister(slot,0x100,&prg1);
				sprintf(temp,"%d",prg1);
				strcat(prg1s,temp);
				
				sprintf(dlogStr,"%s Revision","DIGHS Bus Interface");
				if(reportOnly) 
				{
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DIGHS Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
				}
				else
				{
					sprintf(compositeStr,"%3i |%-7s| DIGHS Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}

				sprintf(brdName,"DIGHS");
				sprintf(dlogStr,"%s Revision","DIGHS WFMC");
				sprintf(fpgaPn1,"***-****-**");

				if(reportOnly)
				{
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DIGHS WFMS %s Rev %d\n",slot,statusStr,fpgaPn1,prg1);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(prg1s,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| DIGHS WFMS %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg1,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
				}
					
				reportOnly=reportStatus;
			}

//Digital Pin Card
			if (brdId == 0xc1)
			{
				sprintf(statusStr,"PASSED");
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
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DPC Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(frmRevStr,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| DPC Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
					fputs( compositeStr,outFile );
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
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DPC SVM %s Rev %d\n",slot,statusStr,fpgaPn1,prg1);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(prg1s,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| DPC SVM %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg1,revi);
					fputs( compositeStr,outFile );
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
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DPC LVM %s Rev %d\n",slot,statusStr,fpgaPn1,prg2);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg2,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(prg2s,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| DPC LVM %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg2,revi);
					fputs( compositeStr,outFile );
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
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DPC HRAM %s Rev %d\n",slot,statusStr,fpgaPn1,prg3);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg3,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(prg3s,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| DPC HRAM %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg3,revi);
					fputs( compositeStr,outFile );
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
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DPC RRAM %s Rev %d\n",slot,statusStr,fpgaPn1,prg4);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg4,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(prg4s,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| DPC RRAM %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg4,revi);
					fputs( compositeStr,outFile );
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
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DPC TMU SYNC %s Rev %d\n",slot,statusStr,fpgaPn1,prg5);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg5,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(prg5s,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| DPC TMU SYNC %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg5,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg5,revi,revi, U_INT, fpgaPn1);
				}
			}

//Digital Sequencer
			if (brdId == 0xc2)
			{
				sprintf(statusStr,"PASSED");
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
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DSQ Bus Interface %s Rev %d Expect\n",slot,statusStr,fpgaPn1,frmRev);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(frmRevStr,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| DSQ Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}

				sba->ReadRegister(slot,0x10e,&prg1);
				sprintf(temp,"%d",prg1);
				strcat(prg1s,temp);
				sprintf(dlogStr,"%s Revision","DSQ Sequencer");
				sprintf(fpgaPn1,"806-0031-00");
				
				sprintf(statusStr,"PASSED");
				if(reportOnly)
				{
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| DSQ Sequencer %s Rev %d\n",slot,statusStr,fpgaPn1,prg1);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg1,U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,temp,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(prg1s,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| DSQ Sequencer %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,prg1,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,prg1,revi,revi, U_INT, fpgaPn1);
				}
			}

//PPVI
			if (brdId == 0xDD)
			{
				sprintf(statusStr,"PASSED");
				sprintf(prg1s,"");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");
				sprintf(brdName,"PPVI");
				sprintf(dlogStr,"%s Revision","PPVI Bus Interface");
				sprintf(fpgaPn1,"806-0070-00");

				if(reportOnly)
				{
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| PPVI Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAILED");
						strcat(frmRevStr,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| PPVI Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}
			}
//VI16
			if (brdId == 0xD7)
			{
				sprintf(statusStr,"PASSED");
				sprintf(prg1s,"");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");
				sprintf(brdName,"VI16");
				sprintf(dlogStr,"%s Revision","VI16 Bus Interface");
				sprintf(fpgaPn1,"806-0061-00");

				if(reportOnly)
				{
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| VI16 Bus Interface %s Rev %d\n",slot,statusStr,fpgaPn1,frmRev);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"FAILED");
						strcat(frmRevStr,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| VI16 Bus Interface %s Rev %d Expect %d\n",slot,statusStr,fpgaPn1,frmRev,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}
			}
if (brdId != 0xc2)
{fputs( seperatorStr,outFile );}
//Main OutPut for file saved on system 
			//sprintf(outFileStr,"| %4s | %4i | %5s | %12s | %9s | %6s | %5s | %8s | %8s | %8s | %8s | %8s | %8s |\n",
				               //statusStr,slot,brdName,boardPnStr,serialStr,brStr,frmRevStr,prg1s,prg2s,prg3s,prg4s,prg5s,prg6s);
			//fputs(outFileStr,outFile);
			//fputs( seperatorStr,outFile );
		}

//Read TMU Header			
			if (brdId == 0xc2)
			{
				sprintf(statusStr,"PASSED");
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
					sprintf(statusStr,"FAILED");
					sprintf(boardPnStr,"Not Found");
					sprintf(serialStr,"");
					sprintf(bvStr,"");
					sprintf(brStr,"");
					sprintf(dlogStr,"TMU Not Found");
					sprintf(compositeStr,"%3i |%-7s| %s\n",slot,statusStr,dlogStr);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,0, U_INT);
				}
				else
				{
					sprintf(serialStr,"%s",currentHeader.GetSerialNumber());
					sprintf(boardPnStr,"%s-",currentHeader.GetPartNumber());
					sprintf(bvStr,"%s",currentHeader.GetBoardVersion());
					sprintf(brStr,"%s",currentHeader.GetBoardRevision());
					sprintf(timest,"%s",currentHeader.GetTimeStamp());
					strcat(boardPnStr,bvStr);
					sscanf(brStr,"%d",&arevi);

					sscanf(boardPnStr,"%d %d %d",&pn1,&pn2,&pn3);
					pn1 = abs(pn1)*1e6;
					pn2 = abs(pn2)*100;
					pn3 = abs(pn3);
					apni = pn1+pn2+pn3;

					sprintf(dlogStr,"TMU Part Number");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| %s %s  S/N %s\n",slot,statusStr,dlogStr,boardPnStr,serialStr);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,apni,U_INT, boardPnStr);
					}
					else
					{
						stat = SearchPart(inFile,boardPnStr,brStr,&pni,&revi);
						if (stat == 1)
						{
							sprintf(statusStr,"FAILED");
							strcat(boardPnStr,"*");
						}
						sprintf(compositeStr,"%3i |%-7s| %s %s  S/N %s\n",slot,statusStr,dlogStr,boardPnStr,serialStr);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,apni,pni,pni, U_INT, boardPnStr);
					}
					sprintf(dlogStr,"TMU Revision");
					sprintf(statusStr,"PASSED");

					if(reportOnly)
					{
						sprintf(statusStr,"OK");
						sprintf(compositeStr,"%3i |%-7s| %s %d\n",slot,statusStr,dlogStr,arevi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,arevi,U_INT, serialStr);
					}
					else
					{
						if (stat == 2)
						{
							sprintf(statusStr,"FAILED");
							strcat(brStr,"*");	
						}
						sprintf(compositeStr,"%3i |%-7s| %s %d Expect %d\n",slot,statusStr,dlogStr,arevi,revi);
						fputs( compositeStr,outFile );
						tester->DLog(slot,dlogStr,arevi,revi,revi, U_INT, serialStr);
					}
				}
			
//OutPut for TMU					
					//sprintf(outFileStr,"| %4s | %4i | %5s | %12s | %9s | %6s | %5s | %8s | %8s | %8s | %8s | %8s | %8s |\n",
						//statusStr,slot,brdName,boardPnStr,serialStr,brStr,frmRevStr,prg1s,prg2s,prg3s,prg4s,prg5s,prg6s);
					//fputs(outFileStr,outFile);
					//fputs( seperatorStr,outFile );
fputs( seperatorStr,outFile );
			}
	}

//Check For Bricks
		
		if (!strncmp(backplanePnStr,"956-0192-00",12))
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
						sprintf(statusStr,"PASSED");
					}
					sprintf(serialStr,"%s",boxHeader.GetSerialNumber());
					sprintf(boardPnStr,"%s-",boxHeader.GetPartNumber());
					sprintf(bvStr,"%s",boxHeader.GetBoardVersion());
					sprintf(brStr,"%s",boxHeader.GetBoardRevision());
					sprintf(timest,"%s",boxHeader.GetTimeStamp());
					strcat(boardPnStr,bvStr);
					sscanf(brStr,"%d",&arevi);

					sscanf(boardPnStr,"%d %d %d",&pn1,&pn2,&pn3);
					pn1 = abs(pn1)*1e6;
					pn2 = abs(pn2)*100;
					pn3 = abs(pn3);
					apni = pn1+pn2+pn3;

					sprintf(dlogbrdName,"NEW ");
					sprintf(brdName,"NEW");
					if(!strcmp(boardPnStr,"974-0103-00"))
					{
						sprintf(dlogbrdName,"AWG");
						sprintf(brdName,"AWG");
					}
					
					if(!strcmp(boardPnStr,"974-0200-00") || !strcmp(boardPnStr,"974-0108-00"))
					{
						sprintf(dlogbrdName,"SRG");
						sprintf(brdName,"SRG");
					}

					if(!strcmp(boardPnStr,"974-0082-00"))
					{
						sprintf(dlogbrdName,"IQM");
						sprintf(brdName,"IQM");
					}

//Search file for part number and revision
					sprintf(dlogStr,"%s Part Number",dlogbrdName);

					if(reportOnly)
					{
						tester->DLog(box,dlogStr,apni,U_INT, boardPnStr);
					}
					else
					{
						stat = SearchPart(inFile,boardPnStr,brStr,&pni,&revi);
						if (stat == 1)
						{
							sprintf(statusStr,"FAIL");
							strcat(boardPnStr,"*");
							sprintf(dlogStr,"Unknown Part Number");
						}
						tester->DLog(box,dlogStr,apni,pni,pni, U_INT, boardPnStr);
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
					sprintf(outFileStr,"| %4s | %4i | %5s | %12s | %9s | %6s |\n",
									   statusStr,box,brdName,boardPnStr,serialStr,brStr);
					fputs(outFileStr,outFile);
					fputs( seperatorStr,outFile );
				}
				
			}
		}

//  RF 16
	sba->ReadRegister(97,0,&brdId);
	brdId=StiInstrumentConfig::ValidateBoardId(brdId);
	slotType=StiInstrumentConfig::BoardIdToType(brdId);

	if (slotType==TH_SLOT_SBC) //SBC is detected so cage exists
	{

	//Header for file saved on system
	sprintf(compositeStr,"%s\n","");
	fputs( compositeStr,outFile );
	sprintf(compositeStr,"%s\n","              Cage 4  		     ");
	fputs( compositeStr,outFile );
	sprintf(seperatorStr,"%s\n","----|-------|---------------------------------------------------");
    fputs(  seperatorStr,outFile );
	sprintf(compositeStr,"%s\n","Slot| Stat  | Tests Run And Comments  		     ");
	fputs( compositeStr,outFile );
	fputs( seperatorStr,outFile );

	for (slot = 3*OEM_TESTHEAD_SLOTS+1; slot <= 3*OEM_TESTHEAD_SLOTS+ACTUAL_TESTHEAD_SLOTS; slot++)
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
			sprintf(statusStr,"PASSED");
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
		if (status == STISTATUS_OK)
		{
			//fputs( seperatorStr,outFile );
			sprintf(companyStr,"%s",currentHeader.GetCompany());
			sprintf(serialStr,"%s",currentHeader.GetSerialNumber());
			sprintf(bvStr,"%s",currentHeader.GetBoardVersion());
			sprintf(boardPnStr,"%s-",currentHeader.GetPartNumber());
			sprintf(brdPn8,"%s",currentHeader.GetPartNumber());
			sprintf(brStr,"%s",currentHeader.GetBoardRevision());
			sprintf(timest,"%s",currentHeader.GetTimeStamp());
			strcat(boardPnStr,bvStr);
			sprintf(timest1,"");
			strncat(timest1,timest,10);
			sscanf(brStr,"%d",&arevi);
			sscanf(boardPnStr,"%d",&pni);

//Convert Part number string into an int
			sscanf(boardPnStr,"%d %d %d",&pn1,&pn2,&pn3);
			pn1 = abs(pn1)*1000000;
			pn2 = abs(pn2)*100;
			pn3 = abs(pn3);
			apni = pn1+pn2+pn3;

			brdId=StiInstrumentConfig::ValidateBoardId(brdId);
			slotType=StiInstrumentConfig::BoardIdToType(brdId);
			if (slotType==TH_SLOT_DSPHR)
				slotType=StiInstrumentConfig::SlotTypeFromPartNumber(brdPn8);

			sprintf(dlogbrdName,StiInstrumentConfig::GetBoardTypeString(slotType));
			sprintf(dlogStr,"%s Part Number",dlogbrdName);

			if(reportOnly)
			{
				sprintf(statusStr,"OK");
				sprintf(compositeStr,"%3i |%-7s| %s %s  S/N %s\n",slot-96,statusStr,dlogStr,boardPnStr,serialStr);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,apni, U_INT, boardPnStr);
			}
			else
			{

//Search file for part number and revision
				stat = SearchPart(inFile,boardPnStr,brStr,&pni,&revi);
				if (stat == 1)
				{
					sprintf(statusStr,"*FAILED");
					sprintf(dlogStr,"Unknown Part Number");
				}
				sprintf(compositeStr,"%3i |%-7s| %s %s  S/N %s\n",slot-96,statusStr,dlogStr,boardPnStr,serialStr);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,apni,pni,pni, U_INT, boardPnStr);
			}

//Getting lost after here				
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
				sprintf(statusStr,"*FAILED");	
			}

			sprintf(prg1s,"S/N %s",serialStr);

			if(reportOnly)
			{
				sprintf(statusStr,"OK");
				sprintf(compositeStr,"%3i |%-7s| %s %d\n",slot-96,statusStr,dlogStr,arevi);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,arevi,U_INT, prg1s);
			}
			else
			{
				sprintf(compositeStr,"%3i |%-7s| %s %d Expect %d\n",slot-96,statusStr,dlogStr,arevi,revi);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,arevi,revi,revi, U_INT, prg1s);
			}
			
//Check Cal State
			if(slotType == TH_SLOT_SBC || (slotType == TH_SLOT_RF16 && slot %2 != 0))
			{
				sprintf(dlogStr,"%s No Calibration Required",dlogbrdName);
				sprintf(compositeStr,"%3i |%-7s| %s\n",slot-96,"NA",dlogStr);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,"");
			}
			else
			{
				calState = IDriver::GetBaseBoard(slot)->GetCalibrated();
				sprintf(dlogStr,"%s Calibration State:  %s",dlogbrdName,CCV_STATE_STR[calState]);
				if(strcmp(CCV_STATE_STR[calState],"NOT_RUN"))
				{
					sprintf(intermeddate,"%s","");
					sprintf(cutDate,"%s","");
					calDate = IDriver::GetBaseBoard(slot)->GetLastCalTime();
                    char tb[32];
					getCalDate = ctime_r( &calDate, tb );	// Convert to ASCII string
					*(getCalDate+25) = 0x00;
					sprintf(intermeddate,"%s",getCalDate);
					strncat(cutDate,intermeddate,24);
					sprintf(calDateStr,"%s",cutDate);
				}
				else
				{
					sprintf(calDateStr,"");
				}
				sprintf(compositeStr,"%3i |%-7s| %s Cal: %s\n",slot-96,CCV_STATE_STR[calState],dlogbrdName,calDateStr);
				fputs( compositeStr,outFile );
				tester->DLog(slot,dlogStr,calState, U_INT,calDateStr);
			}

//Read firmware revisions and create labels for file saved on system  

//StepBus Adapter
			if (slotType == TH_SLOT_SBC)
			{
				sprintf(statusStr,"PASSED");
				sprintf(prg1s,"");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");
				sprintf(brdName,"SBC");
				sprintf(dlogStr,"%s Revision","SBC Bus Interface");
				sprintf(fpgaPn1,"806-0071-00");

				if(reportOnly)
				{
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| SBC Bus Interface %s Rev %d\n",slot-96,statusStr,fpgaPn1,frmRev);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(frmRevStr,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| SBC Bus Interface %s Rev %d Expect %d\n",slot-96,statusStr,fpgaPn1,frmRev,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}	
			}

			if (slotType == TH_SLOT_RF16)
			{
				sprintf(statusStr,"PASSED");
				sprintf(prg1s,"");
				sprintf(prg2s,"");
				sprintf(prg3s,"");
				sprintf(prg4s,"");
				sprintf(prg5s,"");
				sprintf(prg6s,"");
				sprintf(brdName,"RF16");
				sprintf(dlogStr,"%s Revision","RF16 Bus Interface");
				sprintf(fpgaPn1,"806-0072-00");

				if(reportOnly)
				{
					sprintf(statusStr,"OK");
					sprintf(compositeStr,"%3i |%-7s| RF16 Bus Interface %s Rev %d\n",slot-96,statusStr,fpgaPn1,frmRev);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev, U_INT, fpgaPn1);
				}
				else
				{
					stat = SearchPart(inFile,fpgaPn1,frmRevStr,&pni,&revi);
					if (stat == 1 || stat == 2)
					{
						sprintf(statusStr,"*FAILED");
						strcat(frmRevStr,"*");
					}
					sprintf(compositeStr,"%3i |%-7s| RF16 Bus Interface %s Rev %d Expect %d\n",slot-96,statusStr,fpgaPn1,frmRev,revi);
					fputs( compositeStr,outFile );
					tester->DLog(slot,dlogStr,frmRev,revi,revi, U_INT, fpgaPn1);
				}	
			}
		}
	}
	}

	sprintf(compositeStr,"A record of this report is saved at %s",outFilePath);
	TraceMessage(compositeStr);
	fclose(outFile);
	if(!reportOnly)
	{
		fclose(inFile);
	}
}

// Return values - epnInt=Part Number ebrInt=board Rev  in file
// Returns 0 - OK, 2 - Wrong rev, 1 - part not found
int SearchPart(FILE *File,char aboardPnStr[20],char abrStr[4],int *epnInt,int *ebrInt)
{
	char ebrStr[4];
	char eboardPnStr[20];
	char compositeStr[512];
	int statusStr = 0;
	int pn1,pn2,pn3 = 0;
	int eFbri = 0;
	int aRevi = 0;

	rewind(File);
	sprintf(eboardPnStr,"");

	while (!feof(File))
	{
		fgets(compositeStr,512,File);

		sscanf(compositeStr,"%s" "%s",eboardPnStr,ebrStr);

		if (!strncmp(eboardPnStr,aboardPnStr,12))
		{
			statusStr = 0;
			sscanf(ebrStr,"%d",&eFbri);
			sscanf(abrStr,"%d",&aRevi);
			
			sscanf(eboardPnStr,"%d %d %d",&pn1,&pn2,&pn3);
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
DRIVER_API int Inventory()
{
	int result = 1;		// it always PASS

	dsq=new Dsq;
	sba=new Sba;
	dpc=new Dpc;

	CheckInventory();

	delete dsq;
	delete sba;
	delete dpc;

	return result;
}

#endif
