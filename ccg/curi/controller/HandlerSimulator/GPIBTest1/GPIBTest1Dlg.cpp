// GPIBTest1Dlg.cpp : implementation file
//

#include "stdafx.h"
#include <string>
#include <map>
#include <list>
using namespace std;
#include <constants.h>
#include "GPIBTest1.h"
#include "GPIBTest1Dlg.h"
#include "DialogPropertiesForGPIB.h"
#include "ni488.h"
#include ".\gpibtest1dlg.h"
#include <process.h>
#include "cmos_PrecisionTimer.h"
#include "ni_ttl_interface.h"
#include ".\GPIBParameters.h"
#include ".\genericrs232driver.h"
#include ".\rs232parameters.h"
#include ".\HelpInstructions.h"
#include ".\XmlFileTools.h"

#define CHAR_ENQ (0x05)
#define CHAR_ACK (0x06)
#define CHAR_STX (0x02)
#define CHAR_ETX (0x03)
#define CHAR_NAK (0x0F)

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
int Dev;

typedef map<std::string,std::string> StringMapList;
typedef list<std::string> StringList;
extern CGPIBTest1App theApp;

int        Num_Instruments,            // Number of instruments on GPIB
           PAD,                        // Primary address
           SAD,                        // Secondary address
           loop;                       // Loop counter
Addr4882_t Instruments[32],            // Array of primary addresses
           Result[31];                 // Array of listen addresses
char ErrorMnemonic[21][5] = {"EDVR", "ECIC", "ENOL", "EADR", "EARG",
                             "ESAC", "EABO", "ENEB", "EDMA", "",
                             "EOIP", "ECAP", "EFSO", "", "EBUS",
                             "ESTB", "ESRQ", "", "", "", "ETAB"};

int processRS232Messages(genericRS232driver *localRS232port, CGeneralParameters* myLocalRS232Pars, std::string bufferString);
void sendGPIBMessage(int deviceDescriptor, int myReplyType,int* mesgCounter, CGeneralParameters *myLocalGPIBPars, char* messageReply);

void GPIBCleanup(int ud, char* ErrorMsg)
{
	char strErr[1000];
	sprintf(strErr, "Error : %s\nibsta = 0x%x iberr = %d (%s)\n",
            ErrorMsg, ibsta, iberr, ErrorMnemonic[iberr]);
	MessageBox(NULL,strErr,"Warning",MB_OK);
    ibonl (ud, 0);
}

int getHexValue(char *hexString) // the format of the string must be 0x??h
{
	int hexValue= 0x00;
	int tLen; tLen= (int)strlen(hexString);
	std::string myHexStdStr(hexString);
	// sscanf(hexString,"%d",hexValue);
	//myHexStdStr
	for(int i=0;i<tLen;i++)
	{
		switch(hexString[i])
		{
			case '0':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
            case '6':
			case '7':
			case '8':
			case '9':
				hexValue=hexValue*16+(hexString[i]-'0');
				break;
				
			case 'A':
			case 'B':
			case 'C':
			case 'D':
			case 'E':
			case 'F':
				hexValue=hexValue*16+(10+hexString[i]-'A');
				break;
			case 'a':
			case 'b':
			case 'c':
			case 'd':
			case 'e':
			case 'f':
				hexValue=hexValue*16+(hexString[i]-'a');
				break;
		}
	}
	
	return (hexValue);
}
std::string getInputMesg(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString("InMessage=");
	int pos1,pos2;
	s.find(findingString);
	if((pos1=(int)s.find(findingString))>=0 )
	{
		pos2= (int)s.find("¿",pos1+findingString.length()-1);
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

std::string getText_Mesg(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString("TEXT:");
	int pos1,pos2;
	//s.find(findingString);
	if((pos1=(int)s.find(findingString))>=0 )
	{
		pos2= (int)s.length();
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

std::string getSRQ_Mesg(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString("SRQ:");
	int pos1,pos2;
	//s.find(findingString);
	if((pos1=(int)s.find(findingString))>=0 )
	{
		pos2= (int)s.length();
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

std::string getSOTMesg(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString("SOT=");
	int pos1,pos2;
	s.find(findingString);
	if((pos1=(int)s.find(findingString))>0 )
	{
		pos2= (int)s.find("¿",pos1+findingString.length()-1);
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

std::string getEquipmentString(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString(":");
	int pos1,pos2;
	s.find(findingString);
	if((pos1=(int)s.find(findingString))>0 )
	{
		pos2= (int)s.length();
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

std::string getReplyMesg(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString("OutMessage=");
	int pos1,pos2;
	s.find(findingString);
	if((pos1=(int)s.find(findingString))>0 )
	{
		pos2= (int)s.find("¿",pos1+findingString.length()-1);
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

std::string getEntryStateMesg(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString("EntryState=");
	int pos1,pos2;
	s.find(findingString);
	if((pos1=(int)s.find(findingString))>0 )
	{
		pos2= (int)s.find("¿",pos1+findingString.length()-1);
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

std::string getNewStateMesg(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString("NewState=");
	int pos1,pos2;
	s.find(findingString);
	if((pos1=(int)s.find(findingString))>0 )
	{
		pos2= (int)s.find("¿",pos1+findingString.length()-1);
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

std::string getStatusInMsg(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString("StatusLabel=");
	int pos1,pos2;
	s.find(findingString);
	if((pos1=(int)s.find(findingString))>0 )
	{
		pos2= (int)s.find("¿",pos1+findingString.length()-1);
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

std::string getReplyType(std::string s)
{
	// {"InMessage=*IDN?;OutMessage=TEL GPIB:1;StatusLabel=ID OF HANDLER;ReplyType=TEXT;"}	std::basic_string<char,std::char_traits<char>,std::allocator<char> >
	std::string resp("");
	std::string findingString("ReplyType=");
	int pos1,pos2;
	s.find(findingString);
	if((pos1=(int)s.find(findingString))>0 )
	{
		pos2= (int)s.find("¿",pos1+findingString.length()-1);
		pos1 = pos1+(int)findingString.length();
		resp = s.substr(pos1,pos2-pos1);
	}
	return resp;
}

int getReplyCode(std::string s)
{
	int code=0;
	if(((int)s.find("TEXT"))>= 0)
		code=0;
	else 
	if(((int)s.find("SRQ"))>= 0)
		code=1;
	return (code);
}

int processGPIBMessages(int deviceDescriptor, CGeneralParameters* myLocalGPIBPars, char* bufferChar)
{
	static int mesgCounter=0;
	StringList localCollSettings; // set container for int/string values
	int result=-1; 
	char messageReply[STRING_LEN1];
	int myReplyType=0;

	static StringList messageLog;

	memset(messageReply,'\0',sizeof(char)*127);
	if(strlen(bufferChar) > 0) // only when there is non-empty message
	{
		int lenOfBufferChar = (int) strlen(bufferChar);
		int count=0;
		if(lenOfBufferChar >= 3)
		{
			if(bufferChar[lenOfBufferChar-1] == 0x0D || bufferChar[lenOfBufferChar-1] ==0x0A)
				bufferChar[lenOfBufferChar-1]=0x00;
			if(bufferChar[lenOfBufferChar-2] == 0x0D || bufferChar[lenOfBufferChar-2] ==0x0A)
				bufferChar[lenOfBufferChar-2]=0x00;
			lenOfBufferChar = (int) strlen(bufferChar);
		}
		strcpy(messageReply,"ERROR");
		std::string newEntryStr;
		newEntryStr.append(">>>>LAST MESSAGE:");
		newEntryStr.append(bufferChar);
		myLocalGPIBPars->currentIncomingMessage.push_back(newEntryStr);

		StringList::iterator coll_pos;
		for(coll_pos=myLocalGPIBPars->localIncomingMesgMapList.begin(); 
				coll_pos != myLocalGPIBPars->localIncomingMesgMapList.end(); ++coll_pos)
		{
			std::string s;
			std::string f;
			f = getInputMesg(coll_pos->data());
			s = coll_pos->data();
			if ( (f.find(bufferChar) == 0) && ((int)f.length()-1) < lenOfBufferChar)
			{
				std::string replyMsg=getReplyMesg(s);
				std::string statusMsg= getStatusInMsg(s);
				std::string replyTypeStr=getReplyType(s);
				std::string entryStateStr = getEntryStateMesg(s);
				std::string newStateStr = getNewStateMesg(s);

				// both entry state and new state must exist
				if(entryStateStr.length()>0 && newStateStr.length() > 0)
				{
					int curStaLen = (int)myLocalGPIBPars->currentState.length();
					int entryStaLen = (int)entryStateStr.length();
					if (entryStateStr.find(myLocalGPIBPars->currentState)==0 &&
					myLocalGPIBPars->currentState.length() == entryStateStr.length()) 
					{
						myLocalGPIBPars->currentState.clear(); 
						myLocalGPIBPars->currentState.append(newStateStr);
						strcpy(messageReply,replyMsg.c_str());
						myLocalGPIBPars->currentIncomingMessage.push_back(s);
						myLocalGPIBPars->lastStatusIncomingMessage.clear();
						myLocalGPIBPars->lastStatusIncomingMessage.append(statusMsg);
						messageLog.push_front(s);
						myReplyType = getReplyCode(replyTypeStr);
						break;	
					}
				}
				else
				{
					strcpy(messageReply,replyMsg.c_str());
					myLocalGPIBPars->currentIncomingMessage.push_back(s);

						myLocalGPIBPars->lastStatusIncomingMessage.clear();
						myLocalGPIBPars->lastStatusIncomingMessage.append(statusMsg);

					messageLog.push_front(s);
					myReplyType = getReplyCode(replyTypeStr);

					break;
				}
			}
		}	
	}
	else
	{
		std::string newEntryStr;
		newEntryStr.append(">>>>LAST MESSAGE: FORCED REPLY.");
		newEntryStr.append(messageReply);
		myLocalGPIBPars->currentIncomingMessage.push_back(newEntryStr);
	}
	if(strcmp("ERROR",messageReply) != 0)
		sendGPIBMessage(deviceDescriptor, myReplyType, &mesgCounter, myLocalGPIBPars,messageReply);

	return (result);
}

UINT MyThreadProc_for_GPIB_Handler( LPVOID pParam )
{	
	static char buffer[STRING_LEN1];
	static int panelHandle;
	bool receivedMessage=false;
	int firstLoop = 0; int counterForRestart=0;int counterForRestart2=0;
	char newLine[3] = "\r\n";
	CGeneralParameters* myGPIBPars = (CGeneralParameters*)pParam;
	Dev = ibfind ("gpib0");  	// Open a session to the GPIB board  

	myGPIBPars->currentState.clear();
	myGPIBPars->currentState.append("IDLE");
    if (ibsta & ERR || Dev == -1)
	{
			MessageBox(NULL,"Process Stoped Open GPIB Board Error.","Warning",MB_OK);
			myGPIBPars->stopIT = true;
			myGPIBPars->threadRunning = false;
			return(Dev);
	}
	ibrsc (Dev, 0);  // Release system control   
	ibpad (Dev, myGPIBPars->myGPIB_Parameters.boardID);	// Change primary address from 0 to the configuration selection
	ibtmo(Dev, T1s); // timeout is 1 second
    ibconfig(Dev,IbcSC ,0x0); // release system control when 0. 
	ibeos (Dev, 0x140A); // defined end of string (char) in this case 0x0A
	ibconfig(Dev,IbcPPollTime,T1s); // AUTO POLL every 1 second(s)
	ibconfig(Dev,IbcAUTOPOLL,T1s); // AUTO POLL every 1 second(s)
	while(receivedMessage == false)
	{
		int ibwaitResult;
		ibwaitResult= ibwait (Dev, TIMO); 	
		memset((void*)buffer,0,(int)(sizeof(char)*(STRING_LEN1-2)));
		if(myGPIBPars->stopIT)
		{
			MessageBox(NULL,"Process Stopped by user.","Warning",MB_OK);
			myGPIBPars->threadRunning = false;
			exit(1);
			return 1;
		}

		// Update Status variable        	      
		// Wait until non-controller is listener and ATN line is dropped.
		if ((ibsta&LACS)&&(!(ibsta&ATN)))//&&(ibsta&RQS) )// && (!(ibsta&TIMO)) )         
		{         
			ibrd (Dev, buffer, STRING_LEN1);   // Read data bytes         
			buffer[ibcnt] = 0x00;   // Add linefeed and 0 to string.         
			buffer[ibcnt + 1] = 0;  
			if(strlen(buffer) <= 0)
			{ // FORCING START OF TEST
				if( (counterForRestart++)%3 == 0)
				{
					if(myGPIBPars->AutoStartOnOff == true)
					{
						char tempString[20] = "STA!";
						int wrtCode = processGPIBMessages(Dev,myGPIBPars,tempString);
					} 
				}
			}
			else
				int wrtCode = processGPIBMessages(Dev,myGPIBPars,buffer);
		}else   // first if	      
		if ((ibsta&TACS)&&(!(ibsta&ATN)))// &&(ibsta&RQS)) //  && (!(ibsta&TIMO)) )         
		{	            
			//ibrd (Dev, buffer, 100);   // Read data bytes         
			buffer[ibcnt] = 0x00;   // Add linefeed and 0 to string.         
			buffer[ibcnt + 1] = 0;  
			if(strlen(buffer) <= 0)
			{ // FORCING START OF TEST
				if( (counterForRestart2++)%3 == 0)
				{
					if(myGPIBPars->AutoStartOnOff == true)
					{
						char tempString[20] = "STA!";
						int wrtCode = processGPIBMessages(Dev,myGPIBPars,tempString);
					} 
				}
			}
		}   // second if   }   
		// while	
		if(myGPIBPars->STO_request == true)
		{
			char tempString[20] = "STA!";
			//int	wrtCode =ibwrt(Dev,tempString,(long)(3));
			myGPIBPars->STO_request = false;
			int wrtCode = processGPIBMessages(Dev,myGPIBPars,tempString);
		}
		if( myGPIBPars->EOW_request == true)
		{
			char tempString[20] = "EOW";
			myGPIBPars->EOW_request = false;
			int wrtCode = processGPIBMessages(Dev,myGPIBPars,tempString);
		}
		if(myGPIBPars->forcedStateRequest == true)
		{

			std::string tempStdStr = (">>>New State: ");
			tempStdStr.append(myGPIBPars->forcedStateRequestString);
			myGPIBPars->currentIncomingMessage.push_back(tempStdStr);
			myGPIBPars->set_newLineOfInfo(true); // s->newLineOfInfo = true;
			myGPIBPars->forcedStateRequest = false;
			myGPIBPars->currentState.clear(); 
			myGPIBPars->currentState.append(myGPIBPars->forcedStateRequestString);
		}
		if(myGPIBPars->forcedReplyRequest == true)
		{ int myReplyType =0; int mesgCounter=0;
			char *messageReply;
			int lengthOfMessageReply = (int)myGPIBPars->forcedReplyRequestString.length() +2;
			messageReply = (char*) malloc(sizeof(char)*lengthOfMessageReply);
////
			std::string tempStdStr = (">>>FORCED REPLY REQUEST: ");
			myGPIBPars->currentIncomingMessage.push_back(tempStdStr);
			myGPIBPars->set_newLineOfInfo(true); // s->newLineOfInfo = true;
////
			myGPIBPars->forcedReplyRequest = false;
			int pos =(int)myGPIBPars->forcedReplyRequestString.find("TEXT");
			if(pos>=0 )  
			{	myReplyType=0;
				std::string tempStdString;tempStdString.clear(); tempStdString.append(myGPIBPars->forcedReplyRequestString);
				tempStdString=getText_Mesg(tempStdString);
				sprintf(messageReply,"%s",tempStdString.c_str());
			}
			else
			{	myReplyType=1;
				std::string tempStdString;tempStdString.clear(); tempStdString.append(myGPIBPars->forcedReplyRequestString);
				tempStdString=getSRQ_Mesg(tempStdString);
				sprintf(messageReply,"%s",tempStdString.c_str());
			}
			sendGPIBMessage(Dev, myReplyType, &mesgCounter, myGPIBPars,messageReply);
		}
	// TODO: Add your control notification handler code here
	}
    return 0;   // thread completed successfully
}

UINT MyThreadProc_for_RS232_Handler( LPVOID pParam )
{
	static int panelHandle;
	bool receivedMessage=false;

	CGeneralParameters* myRS232Pars = (CGeneralParameters*)pParam;
	genericRS232driver *myRS232port;
	myRS232port = new genericRS232driver;
	myRS232Pars->currentState.clear();
	myRS232Pars->currentState.append("IDLE");

	if(myRS232port->initComms() == -1)
	{
		MessageBox(NULL,"Unable to open COMM PORT.","Fatal Error!!!",MB_OK);
		exit(1);
	}

	while(receivedMessage == false)
	{
		std::string incomingMessage;
		incomingMessage.clear();
		if(myRS232Pars->stopIT)
		{
			MessageBox(NULL,"Process Stopped by user.","Warning",MB_OK);
			myRS232Pars->threadRunning = false;
			exit(1);
			return 1;
		}
		if(myRS232Pars->STO_request == true)
		{
			char tempString[20] = "STA!";
			myRS232Pars->STO_request = false;
			std::string thisReplyMesg(tempString);
			myRS232port->commsWrite(thisReplyMesg);
			processRS232Messages(myRS232port,myRS232Pars,thisReplyMesg);
		}
/////////////////////// ^^^^^^^^^^^^
		if(myRS232Pars->forcedStateRequest == true)
		{

			std::string tempStdStr = (">>>New State: ");
			tempStdStr.append(myRS232Pars->forcedStateRequestString);
			myRS232Pars->currentIncomingMessage.push_back(tempStdStr);
			myRS232Pars->set_newLineOfInfo(true); // s->newLineOfInfo = true;
			myRS232Pars->forcedStateRequest = false;
			myRS232Pars->currentState.clear(); 
			myRS232Pars->currentState.append(myRS232Pars->forcedStateRequestString);
		}
		if(myRS232Pars->forcedReplyRequest == true)
		{ int myReplyType =0; int mesgCounter=0;
			char *messageReply;
			int lengthOfMessageReply = (int)myRS232Pars->forcedReplyRequestString.length() +2;
			messageReply = (char*) malloc(sizeof(char)*lengthOfMessageReply);
			myRS232Pars->forcedReplyRequest = false;
			int pos =(int)myRS232Pars->forcedReplyRequestString.find("TEXT");
			if(pos>=0 )  
			{	myReplyType=0;
				std::string tempStdString;tempStdString.clear(); tempStdString.append(myRS232Pars->forcedReplyRequestString);
				tempStdString=getText_Mesg(tempStdString);
				sprintf(messageReply,"%s",tempStdString.c_str());
				//processRS232Messages(myRS232port,myRS232Pars,incomingMessage);
				myRS232Pars->set_newLineOfInfo(true); // s->newLineOfInfo = true;
				myRS232port->commsWrite(messageReply);
			}
			else
			{
				MessageBox(NULL,"ERROR in ForceReply it is not a TEXT.",messageReply,MB_OK);
				// DO NOT SEND ANYTHING ERROR	};
			}
//			sendGPIBMessage(Dev, myReplyType, &mesgCounter, myGPIBPars,messageReply);
		}

////////////////////// ^^^^^^^^^^^^^^^
		if(myRS232port->commsRead(incomingMessage))
		{
			if(incomingMessage.length() > 0)
			{
				int wrtCode = processRS232Messages(myRS232port,myRS232Pars,incomingMessage);
			} // Send data across the bus.         
		}   // second if   }   
	}
	// while	
	delete myRS232port;
    return 0;   // thread completed successfully
}

// CAboutDlg dialog used for App About

void doReadPort(PVOID param);
void doRead_RS232Port(PVOID param);

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// CGPIBTest1Dlg dialog



CGPIBTest1Dlg::CGPIBTest1Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CGPIBTest1Dlg::IDD, pParent)
	, m_binSite1(0)
	, m_binSite2(0)
	, m_binSite3(0)
	, m_binSite4(0)
	,configFileLoaded(false)
	,capableToRunAgain(true)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_sendCommandEdit = "";
		deviceID_GPIB =0;
//	strcpy(this->myDlgHandlersPars.currentIncomingMessage.front().c_str()," Unknown");
	myDlgHandlersPars.currentIncomingMessage.push_back("INIT");
//	strcpy(this->myDlgHandlersPars.lastStatusIncomingMessage," NONE.");
	myDlgHandlersPars.lastStatusIncomingMessage.clear();
	myDlgHandlersPars.lastStatusIncomingMessage.append(" NONE.");

	this->myDlgHandlersPars.equipmentType=std::string(" UNKNOWN.");
	myIncomingMesgMapList.clear();
}


BEGIN_MESSAGE_MAP(CGPIBTest1Dlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_FIND_INSTR, OnBnClickedFindInstr)
	ON_BN_CLICKED(IDC_BUTTON_START, OnBnClickedButton_Start)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_CONFIG, OnBnLoadConfig)
	ON_BN_CLICKED(IDC_BUTTON_STOP, OnBnClickedButtonStop)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
	ON_BN_CLICKED(IDC_SOT_BUTTON, OnBnClickedSotButton)
	ON_MESSAGE(WM_USER_READ_UPDATE1, OnReadTTL)
	ON_MESSAGE(WM_USER_EOT_COMPLETE, OnEotComplete)
	ON_BN_CLICKED(IDC_AUTO_TEST_BUTTON, OnBnClickedAutoTestButton)
	ON_BN_CLICKED(IDC_EOW_BUTTON, OnBnClickedEowButton)
	ON_BN_CLICKED(IDC_BUTTON_HELP, OnBnClickedButtonHelp)
	ON_CBN_SELCHANGE(IDC_COMBO_REPLY, OnCbnSelchangeComboReply)
	ON_CBN_SELCHANGE(IDC_COMBO_STATE, OnCbnSelchangeComboState)
	ON_CBN_EDITUPDATE(IDC_COMBO_STATE, OnCbnModifyComboState)
	ON_CBN_EDITUPDATE(IDC_COMBO_REPLY, OnCbnModifyComboReply)
	ON_BN_CLICKED(IDC_FORCE_STATE_BTN, OnBnClickedForceStateBtn)
	ON_BN_CLICKED(IDC_FORCE_REPLY_BTN, OnBnClickedForceReplyBtn)
	ON_STN_CLICKED(IDC_STATIC_SELECTED_HANDLER, OnStnClickedStaticSelectedHandler)
	ON_CBN_EDITCHANGE(IDC_COMBO_EQUIPLIST, OnCbnEditchangeComboEquiplist)
	ON_CBN_SELCHANGE(IDC_COMBO_EQUIPLIST, OnCbnSelchangeComboEquiplist)
	ON_CBN_EDITUPDATE(IDC_COMBO_EQUIPLIST, OnCbnEditupdateComboEquiplist)
	ON_CBN_KILLFOCUS(IDC_COMBO_EQUIPLIST, OnCbnKillfocusComboEquiplist)
	ON_BN_CLICKED(IDC_BUTTON_START_OF_TEST, OnBnClickedButtonStartOfTest)
	ON_BN_CLICKED(IDC_BUTTON_AUTOSTART_ON_OFF, OnBnClickedButtonAutoStartOnOff)
END_MESSAGE_MAP()


// CGPIBTest1Dlg message handlers

BOOL CGPIBTest1Dlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	myDlgHandlersPars.threadRunning=false;
	myDlgHandlersPars.STO_request = false;
	myDlgHandlersPars.AutoStartOnOff =false;
	myDlgHandlersPars.stopIT = false;
	myDlgHandlersPars.forcedReplyRequest = false;
	myDlgHandlersPars.forcedStateRequest = false;
	myDlgHandlersPars.forcedReplyRequestString.clear();
	myDlgHandlersPars.forcedStateRequestString.clear();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	set_fonts();
	m_eotSignal = 0x8000;
	m_autoTest = false;

	ShowWindow(SW_SHOWNORMAL);

	myEquipmentMapList.clear();
	std::string handlerConfFile("c:\\cred_apps\\config\\handlerConfiguration.xml");
	loadConfigEquipmentListIntoDialog(handlerConfFile);
	// loadConfigInfo(handlerConfFile);

	return true;  // return TRUE  unless you set the focus to a control
}

void CGPIBTest1Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CGPIBTest1Dlg::OnPaint() 
{	
GetDlgItem(IDC_STATIC_HANDLER_LAST_MESSAGE)->SetWindowText((this->myDlgHandlersPars.lastStatusIncomingMessage).c_str());
	GetDlgItem(IDC_STATIC_EQUIP_TYPE)->SetWindowText((this->myDlgHandlersPars.equipmentType.c_str()));

	if(this->myDlgHandlersPars.get_newLineOfInfo()==true)
	{
		if(((int)this->myDlgHandlersPars.currentIncomingMessage.front().length()) >0 &&
			((int)this->myDlgHandlersPars.currentIncomingMessage.size()) != 0 )

			GetDlgItem(IDC_STATIC_HANDLER_STATUS1)->SetWindowText(this->myDlgHandlersPars.currentIncomingMessage.front().c_str());
		for(coll_pos=myDlgHandlersPars.currentIncomingMessage.begin(); coll_pos != myDlgHandlersPars.currentIncomingMessage.end(); ++coll_pos)
		{
			std::string f;
			f =  coll_pos->data(); 
			m_mesgListBox.AddString(f.c_str());
		}	 
		GetDlgItem(IDC_STATIC_HANDLER_STATE)->SetWindowText(myDlgHandlersPars.currentState.c_str());

		//m_timingInfoEdit.SetWindowText(l_readData);
		this->myDlgHandlersPars.newLineOfInfo=false;
		/// CLEAR LIST
		this->myDlgHandlersPars.currentIncomingMessage.clear();	
		CDialog::OnPaint();
	}

	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CGPIBTest1Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CGPIBTest1Dlg::OnBnClickedFindInstr()
{
	// TODO: Add your control notification handler code here
	char tempString[1000];
    SendIFC(GPIB0);
    if (ibsta & ERR)
    {
	   MessageBox("Unable to open GPIB board.","WARNING",MB_OK);
       GPIBCleanup(GPIB0, "Unable to open board");
       return ;
    }

	 for (loop = 0; loop < 30; loop++) {
       Instruments[loop] = (Addr4882_t)(loop + 1);
    }
    Instruments[30] = NOADDR;


    printf("Finding all instruments on the bus...\n\n");

    FindLstn(GPIB0, Instruments, Result, 31);
    if (ibsta & ERR)
    {
       GPIBCleanup(GPIB0, "Unable to issue FindLstn call");
        return ;
    }

/*
 *  ibcntl contains the actual number of addresses stored in the
 *  Result array. Assign the value of ibcntl to the variable
 *  Num_Instruments. Print the number of instruments found.
 */

    Num_Instruments = ibcntl;

	sprintf(tempString,"Number of instruments found = %d\n\n", Num_Instruments);
	MessageBox(tempString,"Message",MB_OK);
/*
 *  The Result array contains the addresses of all the instruments
 *  found by FindLstn. Use the constant NOADDR, as defined in
 *  NI488.H, to signify the end of the array.
 */
    Result[Num_Instruments] = NOADDR;
/*
 *  Print out each instrument's PAD and SAD, one at a time.
 *
 *  Establish a FOR loop to print out the information. The variable
 *  LOOP will serve as a counter for the FOR loop and as the index
 *  to the array Result.
 */

    for (loop = 0; loop < Num_Instruments; loop++)
    {

       /*
        *  The low byte of the instrument address is the primary
        *  address. Assign the variable PAD the primary address of the
        *  instrument. The macro GetPAD, defined in NI488.H, returns
        *  the low byte of the instrument address.
        */

           PAD = GetPAD(Result[loop]);

       /*
        *  The high byte of the instrument address is the secondary
        *  address. Assign the variable SAD the primary address of the
        *  instrument. The macro GetSAD, defined in NI488.H, returns
        *  the high byte of the instrument address.
        */

           SAD = GetSAD(Result[loop]);

           if (SAD == NO_SAD)
           {
			sprintf(tempString,"The instrument at Result[%d]: PAD = %d SAD = NONE\n",
                      loop, PAD);
			MessageBox(tempString,"Message",MB_OK);
           }
           else
           {
			sprintf(tempString,"The instrument at Result[%d]: PAD = %d SAD = %d\n",
                      loop, PAD, SAD);
			MessageBox(tempString,"Message",MB_OK);
           }

    }      /*  End of FOR loop */

#define BDINDEX               0       // Board Index
#define PRIMARY_ADDR_OF_DMM   22      // Primary address of device
#define NO_SECONDARY_ADDR     0       // Secondary address of device
#define TIMEOUT               T100ms  // Timeout value = 10 seconds
#define EOTMODE               1      // Enable the END message
#define EOSMODE               0      // Disable the EOS mode

	char ReadBuffer[ARRAYSIZE + 1];  // Read data buffer

	Dev = ibdev (BDINDEX, PRIMARY_ADDR_OF_DMM, NO_SECONDARY_ADDR,
                T1s, EOTMODE, EOSMODE);

    if (ibsta & ERR)
    {
       GPIBCleanup(Dev, "Unable to open device");
       return ;
    }
	
    ibwrt (Dev, "*IDN?", 5L);
    if (ibsta & ERR)
    {
       GPIBCleanup(Dev, "Unable to write to device");
    //   return ;
    }
    ibrd (Dev, ReadBuffer, ARRAYSIZE);
    if (ibsta & ERR)
    {
       GPIBCleanup(Dev, "Unable to read data from oscilloscope");
       return ;
    }
    ReadBuffer[ibcntl] = '\0';
    printf("Returned string:  %s\n", ReadBuffer);

	sprintf(tempString,"Returned string:  %s\n", ReadBuffer);
	MessageBox(tempString,"Message",MB_OK);

    ibwrt (Dev, "*TST?", 5L);
    if (ibsta & ERR)
    {
       GPIBCleanup(Dev, "Unable to write to device");
    //   return ;
    }
    ibrd (Dev, ReadBuffer, ARRAYSIZE);

	// std::string eerr;
	//(ReadBuffer);
	
    if (ibsta & ERR)
    {
       GPIBCleanup(Dev, "Unable to read data from oscilloscope");
       return ;
    }
    ReadBuffer[ibcntl] = '\0';
    printf("Returned string:  %s\n", ReadBuffer);

/*  Take the board offline.                                                 */

    ibonl (GPIB0, 0);
}

void CGPIBTest1Dlg::getElementValue(char *stringToBeProcessed, char* elementStr, char* valueFound)
{			
	int pos =0;
	char *foundStr; char *maxPtrValueFor_foundStr;
	int originalStringLen;
	foundStr = NULL;
	valueFound[0] = 0x00;
	originalStringLen = (int) strlen(stringToBeProcessed);
	foundStr=strstr(stringToBeProcessed,elementStr);
	maxPtrValueFor_foundStr = (char*)(foundStr+originalStringLen);
	if( foundStr != NULL)
	{   
		char newString[MAXLEN_FOR_STRING];
		// pos = (int)strcspn(foundStr,"\"");
		while(foundStr[0] != '\"') foundStr++; // find the " quotaion
		foundStr++; // jump one more character
//		foundStr = (foundStr+(int)strcspn(foundStr,"\"")+1); // to point after the quote
		while(!( (foundStr[0+pos]) == '\"' 
			|| (foundStr == NULL) 
			|| (foundStr >= (maxPtrValueFor_foundStr) )
			))
		{	
			newString[pos++] = foundStr[0+pos];
			newString[pos] = '\0';
		}
		newString[pos]= 0x00;
		foundStr = (foundStr+pos);
		if(strlen(newString) > 0)
			strcpy(valueFound,newString);
	}
}

std::string CGPIBTest1Dlg::getNegOrPos(std::string& stringV1)
{
	int posNeg,posPos,posPulse,posCtrl;
	std::string stringS1("null");
	posNeg = (int) stringV1.find("NEGATIVE");
	posPos = (int) stringV1.find("POSITIVE");
	posCtrl = (int) stringV1.find("CTRL");
	posPulse = (int) stringV1.find("PULSE");
	if(posNeg + posCtrl > 14)
		stringS1.assign(stringV1.substr(posNeg,posCtrl-posNeg));
	else if(posNeg + posPulse > 14)
		stringS1.assign(stringV1.substr(posNeg,posPulse-posNeg));
	else if(posPos + posCtrl > 14)
		stringS1.assign(stringV1.substr(posPos,posCtrl-posPos));
	else if(posPos + posPulse > 14)
		stringS1.assign(stringV1.substr(posPos,posPulse-posPos));

	stringV1=stringV1;
	return (stringV1);
}

std::string CGPIBTest1Dlg::getCtrlString(std::string& stringV1)
{
	int pos1=(int)stringV1.find("["),pos2=(int)stringV1.find("]");
	stringV1.assign(stringV1.substr(pos1+1,pos2-(pos1+1)));
	stringV1=stringV1;
	return (stringV1);
}

std::string CGPIBTest1Dlg::getReadWriteOutInString(std::string& stringV1)
{
	int pos1;
	std::string stringResult("");

	pos1 = (int)stringV1.find("READ");
	if(pos1 >= 0)
		stringResult.assign("READ");

	pos1 = (int)stringV1.find("WRITE");
	if(pos1 >= 0)
		stringResult.assign("WRITE");

	pos1 = (int)stringV1.find("OUTPUT");
	if(pos1 >= 0)
		stringResult.assign("OUTPUT");

	pos1 = (int)stringV1.find("INPUT");
	if(pos1 >= 0)
		stringResult.assign("INPUT");

	return (stringResult);
}


std::string CGPIBTest1Dlg::getPortLineOfString(std::string& stringV1)
{
	int pos1=(int)stringV1.find("["),pos2=(int)stringV1.find("]");
	std::string stringV2(stringV1.substr(pos1+1,pos2-(pos1+1)));
	if( pos1 < 0 && pos2 <0)
		return(std::string(""));
	return (stringV2);
}
std::string CGPIBTest1Dlg::getValueOfToken(std::string& token)
{
	std::string null("");

	std::string findTokenStr;
	// findTokenStr.append("token=");
	findTokenStr.clear();
	findTokenStr.append(token);

	for(coll_pos=coll_Settings.begin(); coll_pos != coll_Settings.end(); ++coll_pos)
	{
		std::string f;
		std::string s;
		f = coll_pos->data();
		int pos=(int)f.find(findTokenStr);
		if(pos >= 0)
		{
			s =	coll_pos->data();
			return(s);
		}
	}	
	return (null);
}

// loadConfigEquipmentListIntoDialog
void CGPIBTest1Dlg::loadConfigEquipmentListIntoDialog(std::string& fileName)
{
	FILE *stream=NULL;
	int i=0,pos=0;
	counterMesgTable=0;
	
	bool insideSelected=false;
	bool deviceID_Found=false;
	XmlFileTools* xmlTools = new XmlFileTools;
	XmlFileTools xmlFileTools2;
	if(!(xmlTools->validateXMLFile(fileName) ) )
	{
			char message[256];
			sprintf(message,"INVALID XML file %s.",fileName.c_str());
			MessageBox(message,"FAILED TO OPEN FILE!",MB_OK);
			exit(1);
			return;
	}
	else
	{
		myEquipmentMapList.clear();  
		xmlTools->loadConfigEquipmentListXMLFile(fileName,myEquipmentMapList);
		if(myEquipmentMapList.size() > 0)
		{
			CComboBox *equipComboBox;
			equipComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_EQUIPLIST);
			// equipComboBox->S
			equipComboBox->Clear();
			StringMapList::iterator mapListPos;
			for(mapListPos=myEquipmentMapList.begin(); mapListPos != myEquipmentMapList.end(); ++mapListPos)
			{
				std::string f,s;
				s =  mapListPos->first;
				f =	mapListPos->second ;
				std::string rTest=getEquipmentString(s);
				equipComboBox->AddString(s.c_str());
			}	 
			equipComboBox->SetCurSel(0);
		}
	}
}

void CGPIBTest1Dlg::loadConfigInfo(std::string& fileName)
{
	FILE *stream=NULL;
	int i=0,pos=0;
	counterMesgTable=0;
	
	bool insideSelected=false;
	bool deviceID_Found=false;
	XmlFileTools* xmlTools = new XmlFileTools;
	XmlFileTools xmlFileTools2;
	if(!(xmlTools->validateXMLFile(fileName) ) )
	{
			char message[256];
			sprintf(message,"INVALID XML file %s.",fileName.c_str());
			MessageBox(message,"FAILED TO OPEN FILE!",MB_OK);
			exit(1);
			return;
	}
	else
	{
		myIncomingMesgMapList.clear();
		std::string thisSelection;
		thisSelection.clear();
		CComboBox *equipComboBox;
		equipComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_EQUIPLIST);
		CString selCstr;
		equipComboBox->GetWindowText(selCstr);
		thisSelection.append(selCstr);

		CComboBox *stateComboBox,*replyComboBox;
		stateComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_STATE);
		replyComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_REPLY);
		stateComboBox->ResetContent(); replyComboBox->ResetContent();
		myIncomingMesgMapList.clear();
		if(xmlTools->loadConfigXMLFile(fileName,myIncomingMesgMapList,thisSelection))
		{
			xmlTools->copyCGeneralParameters(&myDlgHandlersPars);
			xmlTools->copyInternalColl_Settings(this->coll_Settings,this->myIncomingMesgMapList);
			myDlgHandlersPars.currentIncomingMessage.push_back("INIT.");
			myDlgHandlersPars.lastStatusIncomingMessage.clear();
			myDlgHandlersPars.lastStatusIncomingMessage.append(" NONE.");
		}

	}
	GetDlgItem(IDC_STATIC_SELECTED_HANDLER)->SetWindowText(myDlgHandlersPars.equipmentName.c_str());
	GetDlgItem(IDC_STATIC_EQUIP_TYPE)->SetWindowText(myDlgHandlersPars.equipmentType.c_str());

	if(this->myDlgHandlersPars.equipmentType.find("TTL") == 0)
	{
		Enable_TTL_Windows(true);
	}
	else
	{
		Enable_TTL_Windows(false);
		
	}

	return;
}

void CGPIBTest1Dlg::OnBnLoadConfig()
{
	StringList localStateList,localReplyList;
	std::string handlerConfFile("c:\\cred_apps\\config\\handlerConfiguration.xml");
	loadConfigInfo(handlerConfFile);
}

void CGPIBTest1Dlg::OnBnClickedButton_Start()
{
	StringMapList localMapList_States;
	StringMapList localMapList_Reply;
	localMapList_States.clear();
	localMapList_Reply.clear();
	int countState=0, countReply=0;

	CGeneralParameters* pNewObject;
	pNewObject = &myDlgHandlersPars;

	if(capableToRunAgain == false) return;

	myDlgHandlersPars.STO_request = false;
	if(configFileLoaded == false)
	{
		std::string handlerConfFile("c:\\cred_apps\\config\\handlerConfiguration.xml");
		loadConfigInfo(handlerConfFile);
		counterMesgTable = myDlgHandlersPars.lenOftableForMessages;
		configFileLoaded = true;
	}

	if(this->myDlgHandlersPars.equipmentType.find("GPIB") == 0)
	{
		if(pNewObject->threadRunning == false)
		{
			//GetDlgItem(IDC_STATIC_TTL_GROUP)->SetProperty();

			pNewObject= &myDlgHandlersPars;
			pNewObject->lenOftableForMessages=0;
			pNewObject->main_hWnd = m_hWnd;
			pNewObject->myGPIB_Parameters.pad=
				myDlgHandlersPars.myGPIB_Parameters.boardID;
			pNewObject->myGPIB_Parameters.sad = NO_SECONDARY_ADDR;
			pNewObject->myGPIB_Parameters.tmo = T100ms;
			pNewObject->myGPIB_Parameters.eos = EOSMODE;
			pNewObject->myGPIB_Parameters.eot = EOTMODE;  
			pNewObject->lenOftableForMessages = counterMesgTable;
			
			if(!copyStringList(pNewObject->localIncomingMesgMapList,this->myIncomingMesgMapList))
			{
				MessageBox("List of Messages were not loaded correnctly! Exit(1)","Error!",MB_OK);
				exit(1);
			}
			strncpy(pNewObject->terminationString,"\r\n",2);
			pNewObject->terminationString[2] = 0x00;
			pNewObject->terminationString[3] = 0x00;

			pNewObject->stopIT = false;
			pNewObject->threadRunning = true;
			capableToRunAgain = false;
			Enable_TTL_Windows(FALSE);
			AfxBeginThread(MyThreadProc_for_GPIB_Handler, (LPVOID)pNewObject);
		}
		else
		{
			Enable_TTL_Windows(FALSE);
			MessageBox("There is already 1 thread running!","NOTE",MB_OK);
		}
	}
	else
	if(this->myDlgHandlersPars.equipmentType.find("RS232") == 0)
	{
		if(counterMesgTable >0 && 
			counterMesgTable < 256 &&pNewObject->threadRunning == false)
		{

			pNewObject->lenOftableForMessages=0;
			pNewObject->main_hWnd = m_hWnd;
			pNewObject->lenOftableForMessages = counterMesgTable;

			if(!copyStringList(pNewObject->localIncomingMesgMapList,this->myIncomingMesgMapList))
			{
				MessageBox("List of Messages were not loaded correnctly! Exit(1)","Error!",MB_OK);
				exit(1);
			}

			pNewObject->stopIT = false;
			pNewObject->threadRunning = true;
			Enable_TTL_Windows(FALSE);
			capableToRunAgain = false;
			AfxBeginThread(MyThreadProc_for_RS232_Handler, (LPVOID)pNewObject);
		}
		else
		{
			Enable_TTL_Windows(FALSE);
			MessageBox("There is already 1 thread running!","NOTE",MB_OK);
		}
	}
	else
	if((int)(this->myDlgHandlersPars.equipmentType.find("TTL")) == 0)
	{
		std::string stringSOT = this->getValueOfToken(std::string("SOT"));
		std::string stringSOTPortLine=this->getPortLineOfString(stringSOT);
		std::string stringSOT_InOutString=this->getReadWriteOutInString(stringSOT);
		{	CString l_readData;
			l_readData.Format("SOT:%s.",stringSOTPortLine.c_str());// localCount++,(unsigned long) wParam, (unsigned long) lParam,0x00);
			this->m_mesgListBox.AddString(l_readData);
		}

		std::string stringSOT_SYNC(this->getValueOfToken(std::string("SOT SYNC")));
		std::string stringSOT_SYNCPorLine=(this->getPortLineOfString(stringSOT_SYNC));
		std::string outputStringDEV(getValueOfToken(std::string("Device")));
		searchStringAndReplace	(std::string(stringSOTPortLine),
								std::string("port"),
								std::string(outputStringDEV+std::string("/port")) // it should be DEV3/port ??
								);

		std::string outputsStringPar1;
		outputStringDEV =this->myDlgHandlersPars.equipmentDevice;
		if(outputStringDEV.find("DEV") >= 0)
			outputsStringPar1=searchStringAndReplace(std::string(stringSOTPortLine),
			std::string("port"), std::string(outputStringDEV+std::string("/port")) );// it should be DEV3/port ??
		else if(stringSOTPortLine.find("port") >= 0 || stringSOTPortLine.find("PORT") >= 0)
			outputsStringPar1=std::string("Dev1/") + stringSOTPortLine;
		else
			outputsStringPar1=std::string("Dev1/port1");

		bool negativeSOT=true;
		int posPOSITIVE = (int)stringSOT.find("POSITIVE");
		if((int)(stringSOT.find("POSITIVE")) >= 0) negativeSOT=false;
		if((int)(stringSOT.find("positive")) >= 0) negativeSOT=false;
		
		std::string outputsSOT_SYNCStringPar1;
		if(outputStringDEV.find("DEV") >= 0)
			outputsSOT_SYNCStringPar1= searchStringAndReplace(std::string(stringSOT_SYNCPorLine),
					std::string("port"),std::string(outputStringDEV+std::string("/port"))); // it should be DEV3/port ??
		else
		if(stringSOTPortLine.find("port") >= 0 || stringSOTPortLine.find("PORT") >= 0)
			outputsSOT_SYNCStringPar1=std::string("Dev1/") + stringSOT_SYNCPorLine;
		else
			outputsSOT_SYNCStringPar1=std::string("Dev1/port3/line0");

		std::string actualOutStr = outputsStringPar1 + " , " + outputsSOT_SYNCStringPar1;
		createOutputPort("outputs", actualOutStr,negativeSOT);

		// EOW section
		std::string stringEOW = this->getValueOfToken(std::string("EOW"));
		std::string stringEOWPortLine=this->getPortLineOfString(stringEOW);
		std::string stringEOW_InOutString=this->getReadWriteOutInString(stringEOW);
		
		std::string actualEOWOutStr = searchStringAndReplace(std::string(stringEOWPortLine),
			std::string("port"),
			std::string(outputStringDEV+std::string("/port")) // it should be DEV3/port ??
			);

		createOutputPort("outputsEOW", actualEOWOutStr,negativeSOT);
		

		{ // EOT check and definition BLOCK
			std::string stringEOT = this->getValueOfToken(std::string("EOT"));
			std::string stringEOTPortLine=this->getPortLineOfString(stringEOT);
			std::string stringEOT_InOutString=this->getReadWriteOutInString(stringEOT);

			std::string outputsEOT_StringPar1;
			if(outputStringDEV.find("DEV") >= 0)
				outputsEOT_StringPar1=
					searchStringAndReplace
						(std::string(stringEOTPortLine),
						std::string("port"),
						std::string(outputStringDEV+std::string("/port")) // it should be DEV3/port ??
						);
			else
			if(stringEOTPortLine.find("port") >= 0 || stringEOTPortLine.find("PORT") >= 0)
				outputsEOT_StringPar1=std::string("Dev1/") + stringEOTPortLine;
			else
				outputsEOT_StringPar1=std::string("Dev1/port0:Dev1/port1");
			// READER PORT
			capableToRunAgain = false;
			m_readerPort =  new CReadPortThread(*this, m_hWnd, outputsEOT_StringPar1, WM_USER_READ_UPDATE1);
			// MessageBox("About to start thread");
			_beginthread(doReadPort, 0, (void *)(m_readerPort));
		}	
	}
	else
	{
		MessageBox("NOT GPIB","NOTE",MB_OK);
	}

	int r = (int)this->myDlgHandlersPars.equipmentType.find("TTL");
	if((int)(this->myDlgHandlersPars.equipmentType.find("TTL")) < 0)
	{
		CComboBox *stateComboBox;
		stateComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_STATE);
		CComboBox *replyComboBox;
		replyComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_REPLY);

		this->GetDlgItem(IDC_FORCE_STATE_BTN)->EnableWindow(true);
		this->GetDlgItem(IDC_FORCE_REPLY_BTN)->EnableWindow(true);
		this->GetDlgItem(IDC_COMBO_STATE)->EnableWindow(true);
		this->GetDlgItem(IDC_COMBO_REPLY)->EnableWindow(true);

		for(this->coll_pos= this->myIncomingMesgMapList.begin(); 
			this->coll_pos != this->myIncomingMesgMapList.end();
			this->coll_pos++)
		{
			std::string s = coll_pos->data();

			std::string replyMsg=getReplyMesg(s);
			std::string statusMsg= getStatusInMsg(s);
			std::string replyTypeStr=getReplyType(s);
			std::string entryStateStr = getEntryStateMesg(s);
			std::string newStateStr = getNewStateMesg(s);
			std::string inputMsg = getInputMesg(s);

			if(entryStateStr.length() > 0)
			{
				localMapList_States.insert(make_pair(entryStateStr,inputMsg));
			}
			if(replyMsg.length() > 0 && replyTypeStr.length()>0)
			{
				std::string replyStringPlusType;
				replyStringPlusType.clear();
				replyStringPlusType.append(replyTypeStr);
				replyStringPlusType.append(":");
				replyStringPlusType.append(replyMsg);
				localMapList_Reply.insert(make_pair(replyStringPlusType,inputMsg));
			}
		}

		StringMapList::iterator mapListPos;

		for(mapListPos= localMapList_States.begin(); 
			mapListPos != localMapList_States.end();
			mapListPos++)
		{
			std::string s;
			std::string f;
			f =  mapListPos->first;
			s =	mapListPos->second ;

			stateComboBox->AddString(f.c_str());
		}

		for(mapListPos= localMapList_Reply.begin(); 
			mapListPos != localMapList_Reply.end();
			mapListPos++)
		{
			std::string s;
			std::string f;
			f =  mapListPos->first;
			s =	mapListPos->second ;
			replyComboBox->AddString(f.c_str());
		}
	}
}

void CGPIBTest1Dlg::OnBnClickedButtonStop()
{
	this->GetDlgItem(IDC_FORCE_STATE_BTN)->EnableWindow(false);
	this->GetDlgItem(IDC_FORCE_REPLY_BTN)->EnableWindow(false);
	this->GetDlgItem(IDC_COMBO_STATE)->EnableWindow(false);
	this->GetDlgItem(IDC_COMBO_REPLY)->EnableWindow(false);
	myDlgHandlersPars.stopIT = true;
	capableToRunAgain = true;
	Enable_TTL_Windows(FALSE);
	MessageBox("Request to stop received!","Warning",MB_OK);
	configFileLoaded=false;
	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK1, m_site1);
	DDX_Control(pDX, IDC_CHECK2, m_site2);
	DDX_Control(pDX, IDC_CHECK3, m_site3);
	DDX_Control(pDX, IDC_CHECK4, m_site4);
	DDX_Control(pDX, IDC_CHECK5, m_site5);
	DDX_Control(pDX, IDC_CHECK6, m_site6);
	DDX_Control(pDX, IDC_CHECK7, m_site7);
	DDX_Control(pDX, IDC_CHECK8, m_site8);
	DDX_Control(pDX, IDC_LIST1, m_mesgListBox);
	
	DDX_Text(pDX, IDC_BINBOX1, m_binSite1);
	DDX_Text(pDX, IDC_BINBOX2, m_binSite2);
	DDX_Text(pDX, IDC_BINBOX3, m_binSite3);
	DDX_Text(pDX, IDC_BINBOX4, m_binSite4);
	//{{AFX_DATA_MAP(CInputDlg)
	//}}AFX_DATA_MAP
}

void CGPIBTest1Dlg::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	OnCancel();
}

void CGPIBTest1Dlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	OnOK();
}

void CGPIBTest1Dlg::SetHandlerStatus(char *strStatus)
{	
}

void CGPIBTest1Dlg::OnBnClickedSotButton()
{
	// TODO: Add your control notification handler code here
	unsigned int startSites = 0x00;

	if (m_site1.GetCheck() == BST_CHECKED) startSites |= 0x01;
	if (m_site2.GetCheck() == BST_CHECKED) startSites |= 0x02;
	if (m_site3.GetCheck() == BST_CHECKED) startSites |= 0x04;
	if (m_site4.GetCheck() == BST_CHECKED) startSites |= 0x08;
	if (m_site5.GetCheck() == BST_CHECKED) startSites |= 0x10;
	if (m_site6.GetCheck() == BST_CHECKED) startSites |= 0x20;
	if (m_site7.GetCheck() == BST_CHECKED) startSites |= 0x40;
	if (m_site8.GetCheck() == BST_CHECKED) startSites |= 0x80;

#if 0
	char buf1[1024];
	sprintf(buf1, "0x%08X               =", startSites);
	
	MessageBox (// GetFocus(),
            buf1,
            buf1,
            MB_OK | MB_SYSTEMMODAL);
#endif
	// true says send SOT signal aswell.
	writeToPort("outputs", startSites, "");
	{
	//	 for(unsigned int i=0; i< 2;i++)
	//	{
	//		writeToPort("outputs", startSites, "");
	//		Sleep(1000);
	//	}
	}
}

LRESULT CGPIBTest1Dlg::OnReadTTL(WPARAM wParam, LPARAM lParam)
{
	static int localCount=0;
	//if (!m_autoTest) 
	{
		CString l_readData;
		l_readData.Format("<%4d>%10duS:\t0x%X\r\n", localCount++,(unsigned long) wParam, (unsigned long) lParam,0x00);
		this->myDlgHandlersPars.newLineOfInfo=true;
		this->m_mesgListBox.AddString(l_readData);
	}

	// Now check Binning:
	if (!(lParam & m_eotSignal)) {
		unsigned long bin, lBin = (((unsigned long)lParam | m_eotSignal) ^ (unsigned long)-1);
		bin = lBin & 0x000F;	m_binSite1 = bin;
		bin = ((lBin & 0x00F0) >> 4);	m_binSite2 = bin;
		bin = ((lBin & 0x0F00) >> 8);	m_binSite3 = bin;
		bin = ((lBin & 0xF000) >> 12);	m_binSite4 = bin;
	}
	else {
		this->myDlgHandlersPars.newLineOfInfo=true;
		PostMessage(WM_USER_EOT_COMPLETE, 0, 0);
	}

	UpdateData(FALSE);

	if (!m_autoTest) {

	}

	return 0;
}

LRESULT CGPIBTest1Dlg::OnEotComplete(WPARAM wParam, LPARAM lParam)
{
	if (m_autoTest) {
		Sleep(500);
		OnBnClickedSotButton();
	}
	return 0;
}



void CGPIBTest1Dlg::set_fonts(void)
{
	static int first = 1;

	if (!first) return;

	LOGFONT lf;
    lf.lfWidth = 0; 
    lf.lfEscapement = 0; 
    lf.lfOrientation = 0; 
    lf.lfItalic = FALSE; 
    lf.lfUnderline = FALSE; 
    lf.lfStrikeOut = FALSE; 
    lf.lfOutPrecision = OUT_TT_PRECIS; 
    lf.lfClipPrecision = CLIP_DEFAULT_PRECIS; 
    lf.lfQuality = PROOF_QUALITY; 
    lf.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE; 
	
	// Create the fonts for the Edit box.
	
	lf.lfHeight = 100;
	lf.lfWeight = FW_NORMAL;
	lf.lfCharSet = ANSI_CHARSET;
	_tcscpy(lf.lfFaceName, _T("Courier New"));
	
	m_TimeInfoFont.CreatePointFontIndirect(&lf);

	_tcscpy(lf.lfFaceName, _T("MS Sans Serif"));
	lf.lfHeight = 480;
	lf.lfWeight = FW_BOLD;
	m_BinInfoFont.CreatePointFontIndirect(&lf);
		
	
// Set the fonts for the different sections of the dialog box.
	GetDlgItem(IDC_BINBOX1)->SetFont(&m_BinInfoFont);
	GetDlgItem(IDC_BINBOX2)->SetFont(&m_BinInfoFont);
	GetDlgItem(IDC_BINBOX3)->SetFont(&m_BinInfoFont);
	GetDlgItem(IDC_BINBOX4)->SetFont(&m_BinInfoFont);
}

void doRead_RS232Port(PVOID param)
{
	genericRS232driver *myRS232port;
	myRS232port = new genericRS232driver;
	myRS232port->initComms();
	myRS232port->commsWrite("WE");
	delete myRS232port;
}
void doReadPort(PVOID param)
{
	if (param == NULL) _endthread();

	CReadPortThread *portReader = (CReadPortThread *)param;

	if (!portReader->ttl().createInputPort(portReader->portData(), portReader->portData())) portReader->doEndThread();

	if (portReader->endThread()) MessageBox(GetFocus(), "Setup Failed For TTL Hardware.", "Post", MB_OK);

	cmos_PrecisionTimer l_timer;

	while (!portReader->endThread()) {
		unsigned long l_readData = 0;
		if (portReader->ttl().readFromPort(portReader->portData(), l_readData)) {
			if (l_readData != portReader->readData()) {
				portReader->readData(l_readData);
				l_timer.mark();
				const _TIMEVAL_ &l_diff = l_timer.getDiffTime();
				unsigned long l_dTime = (l_diff.tv_sec * 1000000) + l_diff.tv_usec;

				try {
					PostMessage(portReader->mainWnd(), portReader->postTo(), (WPARAM) l_dTime, (LPARAM) l_readData);
				} catch (...) {}
			}
		}
		Sleep(100);
	}

	_endthread();
}

void CGPIBTest1Dlg::OnBnClickedAutoTestButton()
{
	// TODO: Add your control notification handler code here
	if (m_autoTest) {
		m_autoTest = false;
		GetDlgItem(IDC_SOT_BUTTON)->EnableWindow(TRUE);
	} else {
		m_autoTest = true;
		GetDlgItem(IDC_SOT_BUTTON)->EnableWindow(FALSE);
		PostMessage(WM_USER_EOT_COMPLETE, 0, 0);
	}
}


int processRS232Messages(genericRS232driver *localRS232port, CGeneralParameters* myLocalRS232Pars, std::string bufferString)
{
	int result=-1;
	static int inMesgCount=0;
	char* bufferChar;
	bufferChar = (char*) malloc(bufferString.length()*sizeof(char));
	sprintf(bufferChar,"%s",bufferString.c_str());
	
	static StringList messageLog;

	char messageReply[128];
	if(strlen(bufferChar) > 0) // only when there is non-empty message
	{

		int lenOfBufferChar = (int) strlen(bufferChar);
		int count=0;

		strcpy(messageReply,"ERROR");
//		strcpy(myLocalRS232Pars->currentIncomingMessage,"LAST MESSAGE:");
//		strcat(myLocalRS232Pars->currentIncomingMessage,bufferChar);

		std::string newEntryStr;
		newEntryStr.append("LAST MESSAGE:");
		newEntryStr.append(bufferChar);
		myLocalRS232Pars->currentIncomingMessage.push_back(newEntryStr);

		messageLog.push_back(messageReply); // log into if there is an unexpected message anyway.
		StringList::iterator coll_pos;

		for(coll_pos=myLocalRS232Pars->localIncomingMesgMapList.begin(); 
				coll_pos != myLocalRS232Pars->localIncomingMesgMapList.end(); ++coll_pos)
		{
			std::string s;
			std::string f;
			f = getInputMesg(coll_pos->data());
			s =	coll_pos->data();
			if ( (f.find(bufferChar) == 0) && ((int)f.length()-1) < lenOfBufferChar)
			{
				std::string replyMsg=getReplyMesg(s);
				std::string statusMsg= getStatusInMsg(s);
				std::string replyTypeStr=getReplyType(s);
				std::string entryStateStr = getEntryStateMesg(s);
				std::string newStateStr = getNewStateMesg(s);


				if(entryStateStr.length()>0)
				{
					int curStaLen = (int)myLocalRS232Pars->currentState.length();
					int entryStaLen = (int)entryStateStr.length();
					if (entryStateStr.find(myLocalRS232Pars->currentState)==0 &&
					myLocalRS232Pars->currentState.length() == entryStateStr.length()) 
					{
						myLocalRS232Pars->currentState.clear(); 
						myLocalRS232Pars->currentState.append(newStateStr);
						myLocalRS232Pars->currentIncomingMessage.push_back(s);

						strcpy(messageReply,replyMsg.c_str());
						// myLocalRS232Pars->currentIncomingMessage.push_back(f);
						myLocalRS232Pars->lastStatusIncomingMessage.append(statusMsg);

						messageLog.push_front(s);
						break;	
					}
				}
				else
				{
					myLocalRS232Pars->lastStatusIncomingMessage.clear();
					myLocalRS232Pars->lastStatusIncomingMessage.append(statusMsg);			
					messageLog.push_front(s);
					myLocalRS232Pars->currentIncomingMessage.push_back(s);
					strcpy(messageReply,replyMsg.c_str());
					break;
				}
			}
		}
	}
	if(strlen(messageReply) > 0)
	{
		if(strcmp(messageReply,"ERROR") == 0)
		{
			std::string newEntryStr;
			newEntryStr.append("(NOT EXPECTED)");
			newEntryStr.append(bufferChar);
			myLocalRS232Pars->currentIncomingMessage.push_back(newEntryStr);
		}
		else
		{
			std::string thisReplyMesg(messageReply);
			localRS232port->commsWrite(thisReplyMesg);
			myLocalRS232Pars->set_newLineOfInfo(true); // s->newLineOfInfo = true;
		}
		myLocalRS232Pars->set_newLineOfInfo(true); // s->newLineOfInfo = true;
		PostMessage(myLocalRS232Pars->main_hWnd,WM_PAINT,NULL,NULL);		// SetFocus();
	}
	return (result);
}

void CGPIBTest1Dlg::OnBnClickedButtonHelp()
{
	CHelpInstructions myHelpDlg;
	myHelpDlg.DoModal();
	// TODO: Add your control notification handler code here
}

// this function disable the TTL buttons and input/output entry points while the TTL is options are not configured
bool CGPIBTest1Dlg::Enable_TTL_Windows(bool enableB)
{
	m_site1.EnableWindow(enableB);
	m_site2.EnableWindow(enableB);
	m_site3.EnableWindow(enableB);
	m_site4.EnableWindow(enableB);
	m_site5.EnableWindow(enableB);
	m_site6.EnableWindow(enableB);
	m_site7.EnableWindow(enableB);
	m_site8.EnableWindow(enableB);

	GetDlgItem(IDC_SOT_BUTTON)->EnableWindow(enableB);
	GetDlgItem(IDC_AUTO_TEST_BUTTON)->EnableWindow(enableB);
	GetDlgItem(IDC_EOW_BUTTON)->EnableWindow(true);	 // true for TTL and GPIB 

	this->GetDlgItem(IDC_BUTTON_LOAD_CONFIG)->EnableWindow(!enableB);
	this->GetDlgItem(IDC_BUTTON_START)->EnableWindow(!enableB);
	this->GetDlgItem(IDC_BUTTON_STOP)->EnableWindow(!enableB);
	this->GetDlgItem(IDC_BUTTON_START_OF_TEST)->EnableWindow(!enableB);
	this->GetDlgItem(IDC_BUTTON_AUTOSTART_ON_OFF)->EnableWindow(!enableB);

	this->GetDlgItem(IDC_FORCE_STATE_BTN)->EnableWindow(false);
	this->GetDlgItem(IDC_FORCE_REPLY_BTN)->EnableWindow(false);
	this->GetDlgItem(IDC_COMBO_STATE)->EnableWindow(false);
	this->GetDlgItem(IDC_COMBO_REPLY)->EnableWindow(false);
//	this->GetDlgItem(IDC_FORCE_STATE_GROUP)->EnableWindow(false);
//	this->GetDlgItem(IDC_FORCE_REPLY_GROUP)->EnableWindow(false);

	return false;
}

std::string CGPIBTest1Dlg::searchStringAndReplace(std::string& actualString, 
												  std::string& searchStr, 
												  std::string& replaceStr)
{
	int currPos=0,prevPos=0;
	std::string resultOfOpString("");

	currPos = (int)actualString.find(searchStr);
	bool firstTime=true;
	while(currPos >= 0)
	{
		if(firstTime == true)
			resultOfOpString.append(actualString.substr(prevPos,currPos));
		else
			resultOfOpString.append(actualString.substr(prevPos+searchStr.length(),currPos-(prevPos+searchStr.length()) ) );
		resultOfOpString.append(replaceStr);
		prevPos = currPos;
		currPos = (int)(actualString.find(searchStr,prevPos+searchStr.length() ) );
		if(currPos < 0)
			resultOfOpString.append(actualString.substr(prevPos+searchStr.length(),actualString.length()-prevPos) ) ;
		firstTime=false;

	}
	if(resultOfOpString.length() > 0)
		return resultOfOpString;
	else
		return actualString;
}

void CGPIBTest1Dlg::OnCbnSelchangeComboReply()
{
	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::OnCbnSelchangeComboState()
{
	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::OnCbnModifyComboState()
{	int curSel;
	CComboBox *stateComboBox; 
	stateComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_STATE);
	curSel = stateComboBox->GetCurSel();
	if(curSel < 0) curSel=0;
	stateComboBox->SetCurSel(curSel);
	// TODO: Add your control notification handler code here
}
void CGPIBTest1Dlg::OnCbnModifyComboReply()
{	int curSel;
	CComboBox *replyComboBox;
	replyComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_REPLY);
	curSel = replyComboBox->GetCurSel();
	if(curSel < 0) curSel=0;
	replyComboBox->SetCurSel(curSel);
	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::OnBnClickedForceStateBtn()
{
	// TODO: Add your control notification handler code here
	int curSel;
	CComboBox *stateComboBox;
	stateComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_STATE);
	curSel = stateComboBox->GetCurSel();
	if(curSel < 0) curSel=0;
	stateComboBox->SetCurSel(curSel);
	CString myCstr;
	stateComboBox->GetWindowText(myCstr);
	std::string myStdString(myCstr);

	myDlgHandlersPars.forcedStateRequest = true;
	myDlgHandlersPars.forcedStateRequestString.clear();
	myDlgHandlersPars.forcedStateRequestString.append(myStdString);
}

void CGPIBTest1Dlg::OnBnClickedForceReplyBtn()
{
	// TODO: Add your control notification handler code here
	int curSel;
	CComboBox *replyComboBox;
	replyComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_REPLY);
	curSel = replyComboBox->GetCurSel();
	if(curSel < 0) curSel=0;
	replyComboBox->SetCurSel(curSel);
	CString myCstr;
	replyComboBox->GetWindowText(myCstr);
	std::string myStdString(myCstr);

	myDlgHandlersPars.currentIncomingMessage.clear();
	myDlgHandlersPars.currentIncomingMessage.push_back("FORCED REPLY MESSAGE.");
	myDlgHandlersPars.currentIncomingMessage.push_back(myStdString);

	myDlgHandlersPars.forcedReplyRequest = true;
	myDlgHandlersPars.forcedReplyRequestString.clear();
	myDlgHandlersPars.forcedReplyRequestString.append(myStdString);
}


void sendGPIBMessage(int deviceDescriptor, int myReplyType,int* mesgCounter, CGeneralParameters *myLocalGPIBPars, char* messageReply)
{
	if(strlen(messageReply) > 0)
	{
		char localString[255];
		*mesgCounter++;
		sprintf(localString,"Mesg#%d:In[%s]:Reply[%s]",*mesgCounter,myLocalGPIBPars->currentIncomingMessage.front().c_str(),messageReply);
		strcat(messageReply,myLocalGPIBPars->terminationString);
		if( myReplyType == 0)
		{
			ibwrt(deviceDescriptor,messageReply,(long)strlen(messageReply));
		}
		else
		{
			int rspIntValue=getHexValue(messageReply);
			ibrsv(deviceDescriptor,rspIntValue);
		}

		if(strncmp(messageReply,"ERROR",5) == 0)
			myLocalGPIBPars->currentIncomingMessage.push_back("??:UNEXPECTED MESSAGE.");

		myLocalGPIBPars->set_newLineOfInfo(true); // s->newLineOfInfo = true;
		PostMessage(myLocalGPIBPars->main_hWnd,WM_PAINT,NULL,NULL);
	}
}

void CGPIBTest1Dlg::OnStnClickedStaticSelectedHandler()
{
	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::OnCbnEditchangeComboEquiplist()
{
	int currSelection=0;
	if(myEquipmentMapList.size() > 0)
	{
		CComboBox *equipComboBox;
		equipComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_EQUIPLIST);
		currSelection=equipComboBox->GetCurSel();
		equipComboBox->Clear();
		StringMapList::iterator mapListPos;
		for(mapListPos=myEquipmentMapList.begin(); mapListPos != myEquipmentMapList.end(); ++mapListPos)
		{
			std::string f,s;
			s =  mapListPos->first;
			f =	mapListPos->second ;
			std::string rTest=getEquipmentString(s);
			equipComboBox->AddString(s.c_str());
		}	 
		equipComboBox->SetCurSel(0);
		equipComboBox->RedrawWindow();
		equipComboBox->SetCurSel(currSelection);
	}
	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::OnCbnSelchangeComboEquiplist()
{
	std::string thisSelection;
	thisSelection.clear();
	CComboBox *equipComboBox;
	equipComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_EQUIPLIST);
	CString se;
	equipComboBox->GetWindowText(se);
	thisSelection.append(se);

	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::OnCbnEditupdateComboEquiplist()
{
	int currSelection=0;
	if(myEquipmentMapList.size() > 0)
	{
		CComboBox *equipComboBox;
		equipComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_EQUIPLIST);
		currSelection=equipComboBox->GetCurSel();
		equipComboBox->Clear();
		StringMapList::iterator mapListPos;
		for(mapListPos=myEquipmentMapList.begin(); mapListPos != myEquipmentMapList.end(); ++mapListPos)
		{
			std::string f,s;
			s =  mapListPos->first;
			f =	mapListPos->second ;
			std::string rTest=getEquipmentString(s);
			equipComboBox->AddString(s.c_str());
		}	 
		equipComboBox->SetCurSel(0);
		equipComboBox->RedrawWindow();
		equipComboBox->SetCurSel(currSelection);
	}
	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::OnCbnKillfocusComboEquiplist()
{
	int currSelection=0;
	if(myEquipmentMapList.size() > 0)
	{
		CComboBox *equipComboBox;
		equipComboBox = (CComboBox*) this->GetDlgItem(IDC_COMBO_EQUIPLIST);
		currSelection=equipComboBox->GetCurSel();
		equipComboBox->Clear();
		StringMapList::iterator mapListPos;
		for(mapListPos=myEquipmentMapList.begin(); mapListPos != myEquipmentMapList.end(); ++mapListPos)
		{
			std::string f,s;
			s =  mapListPos->first;
			f =	mapListPos->second ;
			std::string rTest=getEquipmentString(s);
			equipComboBox->AddString(s.c_str());
		}	 
		equipComboBox->SetCurSel(0);
		equipComboBox->RedrawWindow();
		equipComboBox->SetCurSel(currSelection);
	}
	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::OnBnClickedButtonStartOfTest()
{
	myDlgHandlersPars.STO_request = true;
	// TODO: Add your control notification handler code here
}

void CGPIBTest1Dlg::OnBnClickedButtonAutoStartOnOff()
{
	if(this->myDlgHandlersPars.AutoStartOnOff == true)
	{
        myDlgHandlersPars.AutoStartOnOff =false;
		this->GetDlgItem(IDC_BUTTON_AUTOSTART_ON_OFF)->SetWindowText("Auto Start is OFF");
	}
	else
	{
		myDlgHandlersPars.AutoStartOnOff = true;
		this->GetDlgItem(IDC_BUTTON_AUTOSTART_ON_OFF)->SetWindowText("Auto Start is ON");
	}
	// TODO: Add your control notification handler code here
}


void CGPIBTest1Dlg::OnBnClickedEowButton()
{
	if((int)(this->myDlgHandlersPars.equipmentType.find("GPIB")) == 0)
	{  //
		CString myCstr("__RESERVED_STATE_END_OF_WAFER");
		std::string myStdString(myCstr);
		myDlgHandlersPars.forcedStateRequest = true;
		myDlgHandlersPars.forcedStateRequestString.clear();
		myDlgHandlersPars.forcedStateRequestString.append(myStdString);
	}
	else // TTL
	{
		writeToPortEow("outputsEOW");
	}
}
