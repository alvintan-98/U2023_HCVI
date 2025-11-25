/*!
 * \file rdp_protocol.cpp.cpp
 *
 * \copyright 2006, Credence Systems Corporation, Integration Software Group
 *
 * A typical setup in the configuration file would be as follows:
 *
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

#define CHUCK_DOWN 0
#define CHUCK_UP   1
#define FALSE 0
#define TRUE 1
#define SRQ_SITE_MASK 0x0F
#define CHAR_ENQ (0x05)
#define CHAR_ACK (0x06)
#define CHAR_STX (0x02)
#define CHAR_ETX (0x03)
#define CHAR_NAK (0x0F)
#define RDP_MAX_SITES (8)
//////////////////////////////////////////////////////////////////////////

#if (defined(WIN32) || defined(_WINDOWS))
#else
	void sleep_us(unsigned int nusecs)
	{
		struct timeval tval;
		tval.tv_sec = nusecs / 1000000;
		tval.tv_usec = nusecs % 1000000;
		select(0,NULL,NULL,NULL,&tval);
	}
#endif

//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	long localLotId;
	enum toolTypeId { MT9510Tool,TskTool,EgTool,TelTool,DeltaCastle,SwiftTool};
	toolTypeId myCommsToolId;
	std::string proberID_RDP;
	std::string batchID_RDP;
	std::string waferID_RDP;
	std::string special_EG_BIN_LOOP_CHECK;
	bool boolForEG_Bin_Loop_Check;
	bool debugInfo;
public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
	bool onLotStart(std::string& lotID, long& lotNumber);
	std::string convertFromIntToStdStr(int value)
	{
		char buffer[128];
		sprintf(buffer,"%d",value);
		{
			std::string myStdStr = buffer;
			return (myStdStr);
		}
	}
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "RDP Protocol", "1.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
}

//////////////////////////////////////////////////////////////////////////
//
// User Initialization function.
//
// Here we query the configuation file to see how many sites the equipment
// supports. If the configuration file does not set teh "Sites Supported"
// setting, the default to single site mode.
//

bool theHandler::InitEquipment(void)
{
  long l_nSites = 1;
  std::string value;
  std::string handlerValueStdStr;

	std::string myToolIdString="NONE";
	std::string settingStr="NONE";
//	bool replyBool;
	//directCommand("USES_MT9510" ;
	myCommsToolId=TskTool; // DEFAULT

	debugInfo = FALSE ;
	if(ctrl().getS("PrintDebugInfoOfDriver",settingStr)==TRUE)
	{	if( settingStr.compare("TRUE") == 0 || settingStr.compare("true") == 0)
		{	debugInfo=TRUE;
		}	
	}
	if(debugInfo) printf("\nDEBUG INFO FOR rdp_protocol %s.\n",settingStr.c_str());

	boolForEG_Bin_Loop_Check=FALSE;
	if(ctrl().getS("EG_BIN_LOOP_CHECK",settingStr)==TRUE)
	{	if( settingStr.compare("TRUE") == 0 || settingStr.compare("true") == 0)
		{	boolForEG_Bin_Loop_Check=TRUE;
			if(debugInfo) printf("SPECIAL DEFAULT RDP2 %d.\n",(int)myCommsToolId);
		}	
	}
	if(debugInfo) printf("EG_BIN_LOOP_CHECK:Current String %s.\n",settingStr.c_str());

	if(ctrl().getS("RDP_HANDLER",myToolIdString)==TRUE)
	{
		//sprintf(buf,"%s",myToolIdString.c_
	if(debugInfo) printf("\nTool ID String: %s.\n",myToolIdString.c_str());
	if( myToolIdString.compare("USES_EG") == 0)
		myCommsToolId=EgTool; // DEFAULT
	else
	if( myToolIdString.compare("USES_MT9510") == 0)
		myCommsToolId=MT9510Tool; // DEFAULT
	else
	if( myToolIdString.compare("USES_TEL") == 0)
		myCommsToolId=TelTool; // DEFAULT
	else
	if( myToolIdString.compare("USES_TSK") == 0)
		myCommsToolId=TskTool; // DEFAULT
	else
	if( myToolIdString.compare("USES_SWIFT") == 0)
		myCommsToolId=SwiftTool; // DEFAULT
	else
	if( myToolIdString.compare("USES_DELTACASTLE") == 0)
		myCommsToolId=DeltaCastle; // DEFAULT
	}
	if(debugInfo) printf("Note: myCommsToolId %d.\n",myCommsToolId);

	// Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
	if(!ctrl().getS("Sites Supported", value) ) 
		l_nSites =1;
	else
	{
		for(int i=1;i<=RDP_MAX_SITES;i++) 
			if(convertFromIntToStdStr(i) == value)
				l_nSites = i;
	}
    
    ctrl().sitesSupported(l_nSites);
    // We can use two methods for querying for sites ready, the first is using
    // the serial poll (only if sites supported is 4 or lower), the second is to
    // use the "CE" for RDP / MT9510

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//
// As per the rdp_protocol.cpp, on a start condtion we can issue the "AW!"
// Command.
//

bool theHandler::StartAutoTest(void)
{
    // As this is a start, lets clear the communications first.

    if (!ctrl().clearAllComms()) return false;
    std::string l_reply("");
	/**** BEGIN:::TSK HANDLER SECTION ***/
	/***********TSK ************/
	if(myCommsToolId == TskTool)
	{	std::string l_ID_reply("None");
		proberID_RDP = l_ID_reply;
		std::string buffStd_ID_Cmd("ID"); // prober ID expected ' TEL P-8  '
		if(debugInfo)
			printf("TskID: ID string: %s.\n",buffStd_ID_Cmd.c_str());
		if (ctrl().curiQuery(buffStd_ID_Cmd,l_ID_reply)) // this req. prober status
		{
			proberID_RDP =  l_ID_reply;
		}
		std::string l_reply("");
		std::string buffStd_R_Cmd("?R");
		// reply "C0S0F2R2W2P2E2A2" for IDLE
		// HW received and handler send TS : C3S2F2R1W1P2E2A2
		if(debugInfo)
			printf("TskTool ?R Command: %s.\n",buffStd_R_Cmd.c_str());
		if (!ctrl().curiQuery(buffStd_R_Cmd,l_reply)) // this req. prober status
			return false;
		if(l_reply.length() < 14) 
			return false;
		if(l_reply == "COS0F2R2W2P2E2A2")
		{	std::string buffStd_HW_Cmd("?HW"); // Unloads/load and go to Z-up request command.
			if(debugInfo)
				printf("TskTool ?HW Command: %s.\n",buffStd_HW_Cmd.c_str());
			ctrl().curiWrite(buffStd_HW_Cmd); // no reply
			return false;
		}
		else
		if(l_reply == "C3S2F2R1W1P2E2A2") 
		{	// it is ready to receive the "TS" command-start test
			return true;
		}
		return false;
	}
	/***********TSK ************/
	/**** END:::TSK HANDLER SECTION ***/

	/**** BEGIN:::EG HANDLER SECTION ***/
	/***********EG ************/
	else
	if(myCommsToolId == EgTool)
	{	std::string l_ID_reply("None");
		proberID_RDP = l_ID_reply;
		std::string buffStd_ID_Cmd("ID"); // prober ID expected ' TEL P-8  '
		if(debugInfo)
			printf("EgTool: ID String: %s.\n",buffStd_ID_Cmd.c_str());
		if (ctrl().curiQuery(buffStd_ID_Cmd,l_ID_reply)) // this req. prober status
		{
			proberID_RDP =  l_ID_reply;
		}
		std::string l_reply("");
		std::string buffStd_S_Cmd("?S");
		if(debugInfo)
			printf("EgTool: ?S command string: %s.\n",buffStd_S_Cmd.c_str());
		if (!ctrl().curiQuery(buffStd_S_Cmd,l_reply)) 
		{
			// this req. prober status
			// reply format is SZkWaCO 
			// where k is U or D (Z pos. not in contact position)
			// and a is 1 or 0 
			if(debugInfo)
				printf("EgTool: U/D: REPLY[%s].\n",l_reply.c_str());
			return false;
		}
		if(l_reply.length() < 7) 
			return false;
		if(l_reply[2] == 'U') 
		{ // this case is when the prober is in contact position already
			return true; // ONLY RETURNS TRUE WHEN IS IN THE RIGHT POSITION
		}else
		{	std::string buffStd_Z_up_Cmd("ZU"); // Z-up request
			if(debugInfo)
				printf("ZU command string: %s.\n",buffStd_Z_up_Cmd.c_str());
			ctrl().curiWrite(buffStd_Z_up_Cmd); // no reply
			return false;
		}
		return false;
	}
	/***********EG ************/
	/**** END:::EG HANDLER SECTION ***/

	/***********SWIFT ************/
	/**** BEGIN:::SWIFT HANDLER SECTION ***/

	else
	if(myCommsToolId == SwiftTool)
	{	std::string l_ID_reply("None");
		proberID_RDP = l_ID_reply;
		std::string buffStd_ID_Cmd("?ID"); // prober ID expected 
		if(debugInfo)
			printf("COMMAND: string ?ID: %s.\n",buffStd_ID_Cmd.c_str());
		if (ctrl().curiQuery(buffStd_ID_Cmd,l_ID_reply)) // this req. prober status
		{
			proberID_RDP =  l_ID_reply;
		}

		std::string batchID_reply("");
		std::string buffStd_BN_Cmd("?BN");// batch details sent from SWIFT
		if(debugInfo)
			printf("COMMAND: ?BN string: %s.\n",buffStd_BN_Cmd.c_str());
		if (ctrl().curiQuery(buffStd_BN_Cmd,batchID_reply)) // this req. prober status
		{
			batchID_RDP =  batchID_reply;
		}

		std::string waferSize_reply("");
		std::string buffStd_WS_Cmd("WS"); // WAFER SIZE sent from SWIFT
		if(debugInfo)
			printf("COMMAND: %s.\n",buffStd_WS_Cmd.c_str());
		if (!ctrl().curiQuery(buffStd_WS_Cmd,waferSize_reply)) // this req. prober status
			return false;

		std::string dieSize_reply(""); // die ZIE
		std::string buffStd_DS_Cmd("DS"); // die Size query sent from SWIFT
		if(debugInfo)
			printf("COMMAND: %s.\n",buffStd_DS_Cmd.c_str());
		if (!ctrl().curiQuery(buffStd_DS_Cmd,dieSize_reply)) // this req. prober status
			return false;

		std::string waferNumber_reply("");
		std::string buffStd_WN_Cmd("?WN"); // WAFER ID sent from SWIFT
		if(debugInfo)
			printf("COMMAND: %s.\n",buffStd_WN_Cmd.c_str());
		if (!ctrl().curiQuery(buffStd_WN_Cmd,waferNumber_reply)) // this req. prober status
			return false;
		if(debugInfo)
			printf("REPLY TO ?WN: %s.\n",waferNumber_reply.c_str());
		if(waferNumber_reply.length() > 16) 
			return false;
		else
			waferID_RDP  = waferNumber_reply;
		return true;
	}
	/***********SWIFT ************/
	/**** END:::SWIFT HANDLER SECTION ***/

	/**** BEGIN:::TEL HANDLER SECTION ***/
	/***********TEL ************/
	else
	if(myCommsToolId == TelTool)
	{	std::string l_CD_reply("None");
		proberID_RDP = l_CD_reply;
		std::string buffStd_CD_Cmd("CD"); // prober ID expected ' TEL P-8  '
		if(debugInfo)
			printf("COMMAND: %s.\n",buffStd_CD_Cmd.c_str());
		if (ctrl().curiQuery(buffStd_CD_Cmd,l_CD_reply)) // this req. prober status
		{
			proberID_RDP =  l_CD_reply;
		}
		std::string l_reply("");
		std::string buffStd_CH_Cmd("CH");
		if(debugInfo)
			printf("COMMAND: %s.\n",buffStd_CH_Cmd.c_str());
		if (!ctrl().curiQuery(buffStd_CH_Cmd,l_reply)) // this req. prober status
			// reply format is SZkWaCO 
			// where k is U or D (Z pos. not in contact position)
			// and a is 1 or 0 
			return false;
		if(l_reply.length() < 7) 
			return false;
		if(l_reply[2] == 'U') 
		{ // this case is when the prober is in contact position already
			return true; // ONLY RETURNS TRUE WHEN IS IN THE RIGHT POSITION
		}else
		{	std::string buffStd_AdB_Cmd("AdB"); // Z-up request
			if(debugInfo)
				printf("COMMAND: %s.\n",buffStd_AdB_Cmd.c_str());
			ctrl().curiWrite(buffStd_AdB_Cmd); // no reply
			return false;
		}
		return false;
	}
	/***********TEL ************/
	/**** END:::TEL HANDLER SECTION ***/
	else 
	if(myCommsToolId == MT9510Tool)
	{
		std::string buffStd_AW_Cmd("AW");
		if(debugInfo)
			printf("COMMAND: %s.\n",buffStd_AW_Cmd.c_str());
		if (!ctrl().curiWrite(buffStd_AW_Cmd)) 
			return false;
		return true;
	}
	else 
	if(myCommsToolId == DeltaCastle)
	{
		std::string l_CD_reply("None");
		proberID_RDP = l_CD_reply;
		std::string buffStd_CD_Cmd("CD"); //expected something like this "TRFS 6 v2.5e"
		if(debugInfo)
			printf("COMMAND: %s.\n",buffStd_CD_Cmd.c_str());
		if (ctrl().curiQuery(buffStd_CD_Cmd,l_CD_reply)) // this req. prober status
		{
			proberID_RDP =  l_CD_reply;
		}
		else
			return false;
	return true;
	}
	return false;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{	unsigned long isThisSiteReady = 0;  std::string sitesToTestString("");	 

	if (activeDuts.size() < 1) return false;

	if(myCommsToolId == SwiftTool)
	{   std::string emptyString(""); 
		if(ctrl().curiQuery(emptyString,sitesToTestString)) // this req. prober status
		{	if(debugInfo) printf("Sites to Test for SwiftTool empty Query:%s.\n",sitesToTestString.c_str());
		if(((int)sitesToTestString.find("TS")>=0))
			{	int xPosition=(int)sitesToTestString.find("X="),yPosition=(int)sitesToTestString.find("Y=");
				int xPos=0,yPos=0,dutsValue=0;
				if(debugInfo) printf("POSTIONS: X=%d .... Y=%d.\n",xPosition,yPosition);
				sscanf(sitesToTestString.c_str(),"TSX=%d,Y=%d,D%d",&xPos,&yPos,&dutsValue);
				if(debugInfo) printf("Parse Values %d %d %d.\n",xPos,yPos,dutsValue);

				if(debugInfo) printf("Lot:Sites to Test for SwiftTool empty Query:%s[[%d]].\n",sitesToTestString.c_str(),dutsValue);
				for(int i=0;i<8;i++)
				{	if((dutsValue & (1<<i)))
					{	activeDuts[i] =1;
						if(debugInfo) printf("Loop Values %d .\n",i);
						evt = START_DEVICE;
					}
				}
			} 
		}
	}
	else
	if(myCommsToolId == TskTool)
	{
		std::string l_reply("");
		std::string buffStd_R_Cmd("?R2");
		if(debugInfo)
			printf("COMMAND: %s.\n",buffStd_R_Cmd.c_str());
		if (!ctrl().curiQuery(buffStd_R_Cmd,l_reply)) // this req. prober status
			return false;
		if(l_reply.length() < 14) 
			return false;
					  
		if(l_reply == "C3S2F2R1W1P2E2A2" || // loading/unloading state
			l_reply == "C3S7F1R1W1P1E1A1") ; // testing mode;
		else
		{
			if(debugInfo) printf("TskTool is not ready.\n");
			return false;
		}
		evt = START_DEVICE;
	}
	else if(myCommsToolId == EgTool || myCommsToolId == DeltaCastle || myCommsToolId == TelTool || myCommsToolId == MT9510Tool || myCommsToolId == TskTool)
	{	std::string l_reply("");
		std::string buff_CE_Cmd("CE");
		if(debugInfo)
			printf("COMMAND: %s.\n",buff_CE_Cmd.c_str());
		if (!ctrl().curiQuery(buff_CE_Cmd, l_reply)) 
			return false;

		if(l_reply.length() < 1) 
			return false;
		if(l_reply[0] < '0' || l_reply[0] > '9')
			return false;
		int mlenReply = l_reply.length();
		for(int i=0; i < mlenReply && mlenReply < 16 ;i++)
		{
			// unsigned int value = l_reply.data->
			if(l_reply[i]>='1' &&l_reply[i]<=('9'+32-9)) // up 32 sites it can think ? is 15 and "12" is 12
			{
				int j;
				isThisSiteReady = 0;
				for(j=i; j<mlenReply;j++)
				{
					if(!(l_reply[j]>='1' && l_reply[j]<='9'+32-9)) break; // it may understand that ? is 15 value
					// NOTE::: // it may understand that ? is 15 value
					isThisSiteReady=isThisSiteReady*10;
					isThisSiteReady = isThisSiteReady + (l_reply[i] - '0');
				}
				if(isThisSiteReady < 32)
				{
					activeDuts [isThisSiteReady-1] = 1;
				    evt = START_DEVICE;
				}
				i =j;// next place to look into the string a comma or last char
			}
			else if (l_reply[i] ==','||l_reply[i] =='0');
			else	
			break;
		}
	}
	if(evt != START_DEVICE)
		return false;
	if(debugInfo) printf("Parse Values EVT %d.\n",evt);
	return true; // Get out now.
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//
// Build up the output buffer using the defined protocol.
//
// eg, site 1, bin 4
//     site 3, bin 2
//
// Output A BIN 4 C BIN 2
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    char binBuffer[256];
    long sitesSSSuported = 1;

    sitesSSSuported=ctrl().sitesSupported();
	
    binInfoArray::const_iterator binIter;
	/**** BEGIN:::TSK HANDLER SECTION ***/
	/***********SwiftTool ************/
	if(debugInfo) printf("COMMAND: BinOut Sites Supported %ld.\n",sitesSSSuported);
	if(myCommsToolId == SwiftTool)
	{	long binValues[32]; // max 4 sites
		memset(binValues,sizeof(long)*32,0);
		std::string binOut("EOT"), outputString("EOT");
		if(debugInfo) printf("COMMAND: %s.\n",binOut.c_str());

		int xy = 0;

		for(xy=0;xy<sitesSSSuported;xy++) // (int)binMap.size();xy++)
		{	
				binValues[xy] =0;
		}
		for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) 
		{	binValues[((int)binIter->second.siteNumber)] = ((int)binIter->second.hardBin);
			if(debugInfo) printf("COMMAND: binOut String%s  binValues %ld siteNo %ld hardbin#%ld.\n",binOut.c_str(),binValues[(binIter->second.siteNumber)] ,
					binIter->second.siteNumber, binIter->second.hardBin);
		}	
		
		for(xy=0;xy<sitesSSSuported;xy++) // (int)binMap.size();xy++)
		{	
			if(binValues[xy] != 0)
			{   if (xy != 0) outputString.append(","); // if first value is  non-zero
				sprintf(binBuffer,"%ld",binValues[xy]);
				outputString.append(binBuffer);
			}else
			{	if (xy != 0) outputString.append(","); // if first value is  non-zero
				outputString.append("0");
			}
			// if((xy-1) <sitesSSSuported) outputString.append(",");
			if(debugInfo) printf("COMMAND: BinOut %s.\n",outputString.c_str());
		}
		{
			bool resultOfWrite=false;
			for(int i=0;i<5;i++)
			{	// will try to send the message up to 5 times
				if(ctrl().curiWrite(outputString))
				{
					resultOfWrite = true;
					break;
				}
			}
			return (resultOfWrite);
		}
	}	/**** EDN:::Swift HANDLER SECTION ***/
		/***********SwiftTool ************/

	/**** BEGIN:::TSK HANDLER SECTION ***/
	/***********TSK ************/
	else
	if(myCommsToolId == TskTool)
	{
		std::string l_reply("");
		std::string buffStd_R_Cmd("?R3");
		if(debugInfo)
			printf("COMMAND: %s.\n",buffStd_R_Cmd.c_str());
		if (!ctrl().curiQuery(buffStd_R_Cmd,l_reply)) // this req. prober status
			return false;
		if(l_reply.length() < 14) 
			return false;
					  
		if(! ((l_reply ==  "C3S7F1R1W1P1E1A1") ||
			 (l_reply == "C3S8F1R1W1P1E1A1")) 
			)
			return false;
		
        std::string binOut("TC");
        char sepChar[2];
		memset(sepChar, 0, 2);
		for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) 
		{
			sprintf(binBuffer, "%s%c", sepChar, ('0' + (char)binIter->second.hardBin)); 
			binOut += binBuffer; sepChar[0] = ',';
		}	
        if(debugInfo) printf("COMMAND: %s.\n",binOut.c_str());
        if(!ctrl().curiWrite(binOut) ) return false;
	}
	/***********TSK ************/
	/**** END:::TSK HANDLER SECTION ***/

	else
	if(myCommsToolId == TelTool || myCommsToolId==MT9510Tool || myCommsToolId==EgTool ||myCommsToolId == DeltaCastle)
	{
		if(boolForEG_Bin_Loop_Check==TRUE)
		{	std::string binOut("BA ");
			for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) 
			{
				if(!(binIter==binMap.begin())){sprintf(binBuffer, ";");binOut += binBuffer;} //add a semicolon between bin datum
				std::string l_reply("");
				sprintf(binBuffer, "%d,%d,%d",(int)(binIter->second.siteNumber+1),(int)localLotId++, 
					(int)binIter->second.hardBin); 
				binOut += binBuffer;
				if(debugInfo)
					printf("COMMAND: %s.\n",binOut.c_str());
			}
			if(!ctrl().curiWrite(binOut) )
					return false;
#if (defined(WIN32) || defined(_WINDOWS))
			Sleep(100);
#else
	    		sleep_us(100000);
#endif	
			std::string cmd_CA_resultOfLastCmd("CA");
			std::string replyResFor_CA("");
			if(!ctrl().curiQuery(cmd_CA_resultOfLastCmd,replyResFor_CA) )
					return false;
			if(replyResFor_CA.length() > 2) return false;

			std::string cmd_CV_resultOfLastCmd("CV");
			std::string replyResFor_CV("");
			if(!ctrl().curiQuery(cmd_CV_resultOfLastCmd,replyResFor_CV) )
					return false;

			if(debugInfo) printf("ECHO STRINGS: %s %s.\n",binOut.c_str(),replyResFor_CV.c_str());

			if(((int)replyResFor_CV.find(binOut)) < 0)  // string::npos if nothing is found
				return false;
			else
				return true;

		}
		else
		{
			for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) 
			{
				std::string binOut("");
				std::string l_reply("");
				sprintf(binBuffer, "BA %d,%d,%d",(int)(binIter->second.siteNumber+1),(int)localLotId++, 
					(int)binIter->second.hardBin); 
				binOut += binBuffer;
				if(debugInfo)
					printf("COMMAND: %s.\n",binOut.c_str());

				if(!ctrl().curiWrite(binOut) )
					return false;
			}
		}
	}
	return true;
}

bool theHandler::onLotStart(std::string& lotID, long& lotNumber)
{
	localLotId = 0;
    return true;
}
