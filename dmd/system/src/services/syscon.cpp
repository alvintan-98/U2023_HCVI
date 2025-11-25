//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 5 $
//   $Date: 6/22/05 3:24p $
//   $Author: rtai $
//
//****************************************************************************
//
//   $Workfile: main.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:	1.0
//
//   Date:		06/16/05
//
//   Author:	Regine Tai
//
//   Description:  This program is to display system configuration. The executable
//                 is syscon. 
//
//-----------------------------------------------------------------------------
#include <iostream>
#include "CSCTHConfigMap.h"
#include "CSCMessageDriverInterface.h"
#include "CInstrumentManager.h"
#include "CDeviceException.h"
#include "OutputImpl.h"
#include "CSCStreamHandler.h"
#include "CInstrumentManager.h"
#include "CSCHostInfo.h"
#include "CSCTesterResourceLock.h"
#include "CdbDefaultCol.h"
#include "CscDmdApi.h"
#include "CSCFirmwareRevision.h"
#include "DIBUType.h"
#include "CSCOddBoardIdEeprom.h"

using namespace std;
using namespace csc;

int MAXLEN=76;
enum DisplayMode {
    DISP_STANDARD   = 0x0,
    DISP_ALL        = 0x1,
    DISP_TESTER     = 0x2,
    XMLFILE         = 0x4
};

// global variables
string xmlFileName = "syscon.xml";
string bpmSerialNo = "", bpmPartNo = "";
unsigned int bpmVerNo = 0, bpmRevNo = 0;
string thmbSerialNo = "", thmbPartNo = "";
unsigned int thmbVerNo = 0, thmbRevNo = 0;
string dmcSerialNo = "", dmcPartNo = "";
unsigned int dmcVerNo = 0, dmcRevNo = 0;

string getTesterMode() {

    string mode;
    CSCTHConfigMap  *config = CSCTHConfigMap::getInstance();
    csc::teOnlineMode thOnLineMode = config->get_THConfigMode();
    if( thOnLineMode == csc::keOnline ){
        mode = "online";
    } else if( thOnLineMode == csc::keSimulation ){
        mode  = "simulation";
    } else {
        mode = "offline";
    }
    return mode;
}

void getBpmBoardInfo(unsigned int module)
{
    CSCOddBrdEepromInterface *p = new CSCOddBrdEepromInterface();
    char buf1[64], buf2[64];

#if 0  // for testing
    memset(buf1, 0, sizeof(char)*64);
    memset(buf2, 0, sizeof(char)*64);
    switch (module) {
        case 0: 
             strcpy(buf1, "671-000-000");
             strcpy(buf2, "S00000");
             break; 
        case 1: 
             strcpy(buf1, "671-000-001");
             strcpy(buf2, "S00001");
             break; 
        case 2: 
             strcpy(buf1, "671-000-002");
             strcpy(buf2, "S00002");
             break; 
        case 3: 
             strcpy(buf1, "671-000-003");
             strcpy(buf2, "S00003");
             break; 
    }
    p->setPartNumber(module, buf1);
    p->setSerialNumber(module, buf2);
#endif

    memset(buf1, 0, sizeof(char)*64);
    memset(buf2, 0, sizeof(char)*64);

    p->getPartNumber(module, buf1);
    bpmPartNo = buf1;

    p->getSerialNumber(module, buf2);
    bpmSerialNo = buf2;
  
    p->getVersionNumber(module, bpmVerNo);
    p->getRevisionNumber(module, bpmRevNo);

    delete p;
}

void getThmbBoardInfo()
{
    int module = CSC::Services::Dibu::c_BpmThmbModuleNumber;
    CSCOddBrdEepromInterface *p = new CSCOddBrdEepromInterface();
    char buf1[64], buf2[64];

#if 0  // for testing
    memset(buf1, 0, sizeof(char)*64);
    memset(buf2, 0, sizeof(char)*64);
    switch (module) {
        case 0: 
             strcpy(buf1, "672-000-000");
             strcpy(buf2, "S200000");
             break; 
        case 1: 
             strcpy(buf1, "672-000-001");
             strcpy(buf2, "S200001");
             break; 
        case 2: 
             strcpy(buf1, "672-000-002");
             strcpy(buf2, "S200002");
             break; 
        case 3: 
             strcpy(buf1, "672-000-003");
             strcpy(buf2, "S200003");
             break; 
    }
    p->setPartNumber(module, buf1);
    p->setSerialNumber(module, buf2);
#endif

    memset(buf1, 0, sizeof(char)*64);
    memset(buf2, 0, sizeof(char)*64);

    p->getPartNumber(module, buf1);
    thmbPartNo = buf1;
  
    p->getSerialNumber(module, buf2);
    thmbSerialNo = buf2;

    p->getVersionNumber(module, thmbVerNo);
    p->getRevisionNumber(module, thmbRevNo);

    delete p;
}

// The DMC board info is not available yet
void getDmcBoardInfo()
{
#if 0
    int module = CSC::Services::Dibu::c_BpmClockModuleNumber;
    CSCOddBrdEepromInterface *p = new CSCOddBrdEepromInterface();
    char buf[64];
    memset(buf, 0, sizeof(char)*64);

    p->getSerialNumber(module, buf);
    dmcSerialNo = buf;

    memset(buf, 0, sizeof(char)*64);
    p->getPartNumber(module, buf);
    dmcPartNo = buf;
  
    p->getVersionNumber(module, dmcVerNo);
    p->getRevisionNumber(module, dmcRevNo);

    delete p;
#endif
}


std::string getBpmVersion(unsigned int module)
{
    return CSCFirmwareRevision::getInstance()->getBpmVersion(module);
}

std::string getThmbVersion()
{
    return CSCFirmwareRevision::getInstance()->getThmbVersion();
}

std::string getDmcVersion()
{
    return CSCFirmwareRevision::getInstance()->getDmcVersion();
}

std::string remove_spaces(const std::string &str)
{
    const char *ptr;
    char tmp[256], *tmpPtr;
    ptr = str.c_str();
    tmpPtr = tmp;
    memset(tmp, 0, sizeof(char)*256); 
    while (*ptr) {
        if (*ptr != ' ') {
           *tmpPtr++ = *ptr++;
        } else {
           ptr++;
        }
    }
    *tmpPtr = '\0';
    string result = tmp;
    return result;
}

void outputToXMLFile(unsigned short mode)
{
    CSCCmdResult::initXML();
    CSCCdbDefaultCol *syscon = new CSCCdbDefaultCol;
    CSCCdbSoftwareDepends *hostInfo = new CSCCdbSoftwareDepends;
    char data[256];

    hostInfo->setAttribute("HOSTNAME", CSCHostInfo::getHostName());
    hostInfo->setAttribute("KERNALVERSION", CSCHostInfo::getKernelVersion());
    hostInfo->setAttribute("OSVERSION", CSCHostInfo::getOsVersion());
    char *dmdVersion = getenv("DMD_VERSION");
    if (dmdVersion) {
        hostInfo->setAttribute("VERSION", dmdVersion);
    } else {
        hostInfo->setAttribute("VERSION", CSCHostInfo::getDmdVersion());
    }
    hostInfo->setAttribute("CPUSPEED", CSCHostInfo::getCpuSpeed());
    hostInfo->setAttribute("CACHESIZE", CSCHostInfo::getCacheSize());
    hostInfo->setAttribute("MEMTOTAL", CSCHostInfo::getMemTotal());
    hostInfo->setAttribute("MEMFREE", CSCHostInfo::getMemFree());
    hostInfo->setAttribute("SWAPTOTAL", CSCHostInfo::getSwapTotal());
    hostInfo->setAttribute("SWAPFREE", CSCHostInfo::getSwapFree());
    hostInfo->setAttribute("DISKTOTAL", CSCHostInfo::getDiskTotal());
    hostInfo->setAttribute("DISKFREE", CSCHostInfo::getDiskFree());
    hostInfo->setAttribute("MODE", getTesterMode());

    syscon->setSoftwareDeps(hostInfo);
   
    csc::teInstrumentType type;
    string name, partNum;
    unsigned int module, slot;
    unsigned int count = 0;
    unsigned int prev_module = CSC::DMD::UNUSED_LONG;
    CSCTHConfigMap  *config = CSCTHConfigMap::getInstance();

    for (unsigned int i=0; i<config->get_m_configMapSize() ; i++)  {
       const CSCTHConfigMap::SlotConfigMap& entry1 = config->getConfigMapEntry(i) ;
       type = entry1.get_m_instrumentType();
       name = getInstrumentName(entry1.get_m_instrumentType());
       module = entry1.get_m_module();
       slot = entry1.get_m_slot();
       if ( (module != prev_module) && (!(getBpmVersion(module).empty())) ) {
	   // Print the BPM info
           CSCCdbInstDeps *bpmInfo = new CSCCdbInstDeps;
           CSCCdbInstHwRev *bpmHwRev = new CSCCdbInstHwRev;
           CSCCdbInstFwRev *bpmFwRev = new CSCCdbInstFwRev;
           ltoStr(module, data);
           bpmInfo->setAttribute("MODULE", data);
	   if (CSC::Services::Dibu::DIBUType::bpTriggerLinesAreStar()) {
	     bpmInfo->setAttribute("NAME", "BPMSTAR");
	   } else {
	     bpmInfo->setAttribute("NAME", "BPMBUS");
	   }
           getBpmBoardInfo(module);
           bpmInfo->setAttribute("PART", bpmPartNo);
           bpmInfo->setAttribute("SERIAL", bpmSerialNo);
           bpmFwRev->setAttribute("BPM", remove_spaces(getBpmVersion(module)));
           bpmHwRev->addFwRev(bpmFwRev);
           bpmInfo->addHwRev(bpmHwRev);
           syscon->addInstDeps(bpmInfo);
       }
       prev_module = module;
       // get each firware revision per board
       CSCTHConfigMap::SlotConfigMap& entry = config->getConfigMapByModSlot(module, slot);
       count = entry.get_num_FW_Rev();

       // check which kind of DPIN96, then print the board name accordingly
       if (type == keInstrumentType_DPin96) {
           partNum = entry.get_m_cardNum().substr(0, 8);
           string version = entry.get_m_cardNum().substr(9,2);
           if (partNum == "671-5450") {
               name = "DD1096-16";
           } else if (partNum == "671-7419") {
               if (version == "50") {
                name = "DD1096-64";
               }
               else {
                name = "DD1096-32";
               }
           }
       } 

       CSCCdbInstDeps *THInfo = new CSCCdbInstDeps;
       CSCCdbInstHwRev *hwRev = new CSCCdbInstHwRev;
       CSCCdbInstFwRev *fwRev = new CSCCdbInstFwRev;
       ltoStr(module, data);
       THInfo->setAttribute("MODULE", data);
       ltoStr(slot, data);
       THInfo->setAttribute("SLOT", data);
       THInfo->setAttribute("NAME", name);
       THInfo->setAttribute("PART", entry.get_m_cardNum());
       THInfo->setAttribute("SERIAL", entry.get_m_serialNum());
	   //include, or not, calibration info
       if( mode & DISP_ALL 
           && type == keInstrumentType_DPin96 )
        {
            std::string calDescription;
            CSCInstrumentManager::getIMInstance()->getCalDescription(
                module, 
                slot, 
                calDescription );
                
            THInfo->setAttribute("CALINFO", calDescription);
        }

       string FW_name, FW_rev;
       for (unsigned int idx = 0; idx<count; idx++) {
           entry.get_m_FW_Rev(idx, FW_name, FW_rev);
           fwRev->setAttribute(FW_name, remove_spaces(FW_rev)); 
       }
       hwRev->addFwRev(fwRev);
       THInfo->addHwRev(hwRev);
       syscon->addInstDeps(THInfo);

    }

    // NOTE: Per James Jula; Put these last because they may require the BPM's to be loaded first!!
    string dmcVer = getDmcVersion();
    if (!dmcVer.empty()) {
        CSCCdbInstDeps *dmcInfo = new CSCCdbInstDeps;
        CSCCdbInstHwRev *dmcHwRev = new CSCCdbInstHwRev;
        CSCCdbInstFwRev *dmcFwRev = new CSCCdbInstFwRev;
        dmcFwRev->setAttribute("DMC", remove_spaces(dmcVer));
	// CMI needs to know the difference between the new and old DMC.
	// Currently the only way to tell is if the firmware starts with a '1'. Yuck!!
	if (remove_spaces(dmcVer)[0] == '1') {
	  // CR 127385 per Greg Illes: This board will be phased out so use DMC for the other 
	  dmcInfo->setAttribute("NAME", "DMCp");
	} else {
	  // CR 127385 per Greg Illes: This board will remain in the supply chain so use DMC
	  dmcInfo->setAttribute("NAME", "DMC");
	}
        getDmcBoardInfo();
        dmcInfo->setAttribute("PART", dmcPartNo);
        dmcInfo->setAttribute("SERIAL", dmcSerialNo);
        dmcHwRev->addFwRev(dmcFwRev);
        dmcInfo->addHwRev(dmcHwRev);
        syscon->addInstDeps(dmcInfo);
    }
    string thmbVer = getThmbVersion();
    if (!thmbVer.empty()) {
        CSCCdbInstDeps *thmbInfo = new CSCCdbInstDeps;
        CSCCdbInstHwRev *thmbHwRev = new CSCCdbInstHwRev;
        CSCCdbInstFwRev *thmbFwRev = new CSCCdbInstFwRev;
        thmbInfo->setAttribute("NAME", "THMB");
        getThmbBoardInfo();
        thmbInfo->setAttribute("PART", thmbPartNo);
        thmbInfo->setAttribute("SERIAL", thmbSerialNo);
        thmbFwRev->setAttribute("THMB", remove_spaces(thmbVer));
        thmbHwRev->addFwRev(thmbFwRev);
        thmbInfo->addHwRev(thmbHwRev);
        syscon->addInstDeps(thmbInfo);
    }

    syscon->toXMLFile(xmlFileName);
    delete syscon;
}

void printHeader(unsigned short dispMode)
{
    cout << "  #" << " "
         << "Slot" << " "
         << "Board Name" << " "
         << "Version" << " "
         << "Revision" << " "
         << "DeviceID" << " "
         << " Part Number " << " "
         << " FPGA Revision " << " ";

    if (dispMode & DISP_ALL) {
        cout << " Timing " << " " 
            << " Vendor " << " " 
            << "Serial Number";
    }
    cout << endl;

    cout << string(3,'=') << " "
         << string(4,'=') << " "
         << string(10,'=') << " "
         << string(7,'=') << " "
         << string(8,'=') << " "
         << string(8,'=') << " "
         << string(13,'=') << " "
         << string(15,'=') << " ";

    if (dispMode & DISP_ALL) {
        cout<< string(8,'=') << " "
            << string(8,'=') << " "
            << string(13,'=') << " ";
    }
    cout << endl;
}

void printChassisHeader(unsigned short dispMode, unsigned module)
{
    cout << endl;
    cout << string((MAXLEN/2) - 6, '-');
    cout << " Chassis " << right << setw(2) << dec << module << " ";
    cout << string((MAXLEN/2) - 6, '-') << endl; 
    
    printHeader(dispMode);

    string name = "BPM";
    string partNum, vendorID="6192", serialNum;
    string bpmVer = getBpmVersion(module);
    if (!bpmVer.empty()) {
        if (CSC::Services::Dibu::DIBUType::bpTriggerLinesAreStar()) {
            name = name + " (Star)";
        } else {
            name = name + " (Bus)";
        }
        getBpmBoardInfo(module);
        cout << setw(3) << " " << " " 
               << setw(4) << " " << " "
               << setw(10) << right << name << " "
               << setw(7) << bpmVerNo << " "
               << setw(8) << bpmRevNo << " "
               << setw(8) << " " << " "
               << setw(13) << bpmPartNo.substr(0, 12) << " "
               << setw(15) << right << bpmVer << " ";
       
         if (dispMode & DISP_ALL) {               
             cout << setw(8) << " " << " "
                    << setw(8) << showbase << vendorID << " "
                    << setw(13) << right << bpmSerialNo.substr(0, 12);
         }
         cout  << endl << endl;
     }
}

void printThmbInfo(unsigned short dispMode)
{
    string thmbVersion = getThmbVersion();
    if (thmbVersion.empty()) { 
        return;
    }
    string name = "THMB";
    string partNum, vendorID="6192", serialNum;
    getThmbBoardInfo();
    cout << setw(3) << " " << " " 
               << setw(4) << " " << " "
               << setw(10) << right << name << " "
               << setw(7) << thmbVerNo << " "
               << setw(8) << thmbRevNo << " "
               << setw(8) << " " << " "
               << setw(13) << thmbPartNo.substr(0,12) << " "
               << setw(15) << right << thmbVersion << " ";
       
     if (dispMode & DISP_ALL) {
         cout << setw(8) << " " << " "
                << setw(8) << showbase << vendorID << " "
                << setw(13) << right << thmbSerialNo.substr(0, 12);
     }
     cout  << endl;
}

void printDmcInfo(unsigned short dispMode)
{
    string dmcVersion = getDmcVersion();
    if (dmcVersion.empty()) { 
        return;
    }
    cout << endl;
    printHeader(dispMode); 
    string name = "DMC";
    string partNum, vendorID="6192", serialNum;
    getDmcBoardInfo();
    cout << setw(3) << " " << " " 
               << setw(4) << " " << " "
               << setw(10) << right << name << " "
               << setw(7) << dmcVerNo << " "
               << setw(8) << dmcRevNo << " "
               << setw(8) << " " << " "
               << setw(13) << dmcPartNo.substr(0,12) << " "
               << setw(15) << right << dmcVersion << " ";
       
     if (dispMode & DISP_ALL) {
         cout << setw(8) << " " << " "
                << setw(8) << showbase << vendorID << " "
                << setw(13) << right << dmcSerialNo.substr(0, 12);
     }
     cout  << endl;
}

int printTestHeadInfo(unsigned short dispMode)
{                    

    CSCTHConfigMap  *config = CSCTHConfigMap::getInstance();

    cout << string(MAXLEN, '=') << endl;
    cout << string((MAXLEN-21)/2, ' ') << "TEST HEAD INFORMATION" << string((MAXLEN-21)/2, ' ') << endl; 
    cout << string(MAXLEN, '=') << endl;
    cout << "Tester Mode  : " << getTesterMode() << endl; 

    printDmcInfo(dispMode);
    printThmbInfo(dispMode);

    csc::teInstrumentType type;
    string name, partNum;
    unsigned int module, slot;
    unsigned int prev_module = CSC::DMD::UNUSED_LONG;
    unsigned int count = 0;
    for (unsigned int i=0; i<config->get_m_configMapSize() ; i++)  {

       const CSCTHConfigMap::SlotConfigMap& entry1 = config->getConfigMapEntry(i) ;
       type = entry1.get_m_instrumentType();
       name = getInstrumentName(entry1.get_m_instrumentType());
       module = entry1.get_m_module();
       slot = entry1.get_m_slot();
       if (module != prev_module) {
           printChassisHeader(dispMode, module);
       }
       // show each firware revision per board
       CSCTHConfigMap::SlotConfigMap& entry = config->getConfigMapByModSlot(module, slot);
       count = entry.get_num_FW_Rev();

       // check which kind of DPIN96, then print the board name accordingly
       if (type == keInstrumentType_DPin96) {
           partNum = entry.get_m_cardNum().substr(0, 8);
           string version = entry.get_m_cardNum().substr(9,2);
           if (partNum == "671-5450") {
               name = "DD1096-16";
           } else if (partNum == "671-7419") {
               if (version == "50") {
                name = "DD1096-64";
               }
               else {
                name = "DD1096-32";
               }
           }
       } 
       string FW_name, FW_rev, FW_info;
       if (count > 0) {
           entry.get_m_FW_Rev(0, FW_name, FW_rev);
           FW_info = FW_name + "=" + FW_rev;
       }

       cout << setw(3) << right << dec << i+1 << " " 
               << setw(4) << slot << " "
               << setw(10) << setiosflags(ios::left) << name << " "
               << setw(7) << entry.get_m_instrumentVer() << " "
               << setw(8) << entry.get_m_instrumentRev() << " "
               << setw(8) << entry.get_m_deviceID() << " "
               << setw(13) << entry.get_m_cardNum() << " "
               << setw(15) << right << FW_info << " ";

       
       if (dispMode & DISP_ALL) {
            std::string calDescription = "";
            CSCInstrumentManager::getIMInstance()->getCalDescription(
                module, 
                slot, 
                calDescription );
                     
           cout << setw(8) << calDescription << " "
                << setw(8) << showbase << entry.get_m_vendorID() << " "
                << setw(13) << entry.get_m_serialNum();
       }
       cout  << endl;

       for (unsigned int idx = 1; idx<count; idx++) {
           entry.get_m_FW_Rev(idx, FW_name, FW_rev);
           FW_info = FW_name + "=" + FW_rev;
           cout << string(60, ' ') << setw(15) << right << FW_info << endl;
       }
       prev_module = module;
       
    }

    return 0;
}

void printHostInfo(unsigned short dispMode)
{
    if (dispMode & DISP_TESTER) {
        return;
    } 
    cout << endl;
    cout << string(MAXLEN, '=') << endl;
    cout << string((MAXLEN-16)/2, ' ') << "HOST INFORMATION" << string((MAXLEN-16)/2, ' ') << endl; 
    cout << string(MAXLEN, '=') << endl;
    cout << "Host Name        : " << CSCHostInfo::getHostName() << endl;
    cout << "OS Information   : " << "Linux Kernel " << CSCHostInfo::getKernelVersion()
         << " ( Red Hat Linux " << CSCHostInfo::getOsVersion() << " )" << endl;
    cout << "DMD Software Ver : " << CSCHostInfo::getDmdVersion() << endl;
    cout << "CPU Speed        : " << CSCHostInfo::getCpuSpeed() << " MHz" << endl;
    cout << "Cache Size       : " << CSCHostInfo::getCacheSize() << endl;
    cout << "Memory Size      : " << setw(13) << left << CSCHostInfo::getMemTotal() << " Total, "  
         << setw(13) << CSCHostInfo::getMemFree() << " Free" << endl;
    cout << "Swap Size        : " << setw(13) << CSCHostInfo::getSwapTotal() << " Total, "  
         << setw(13) << CSCHostInfo::getSwapFree() << " Free" << endl;
    cout << "Disk Size        : " << setw(13) << CSCHostInfo::getDiskTotal() << " Total, "  
         << setw(13) << CSCHostInfo::getDiskFree() << " Free" << endl;
    cout << "Date & Time      : " << CSCHostInfo::getDateTime() << endl;
}

int main(int argc, char *argv[])                                   
{
   CSCOutputImpl *msg = CSCOutputImpl::getInstance();
   CSCOutputHandler *streamHandler = new CSCStreamHandler;

   msg->addHandler(streamHandler);

   unsigned short mode = DISP_STANDARD;
   unsigned short currentArgIndex = 1;
   bool isError = false;
   
    if(argc > 1)
    {
        isError = true;
    
        if (argc >= currentArgIndex + 1)
        {
            if ((strcmp(argv[currentArgIndex],"-t") == 0) || (strcmp(argv[currentArgIndex],"--show-tester") == 0)) 
            {
                isError = false;
                ++currentArgIndex;
                    
                mode |= DISP_TESTER;
            } 
        }
    
        if (argc >= currentArgIndex + 1)
        {
            if ((strcmp(argv[currentArgIndex],"-a") == 0) || (strcmp(argv[currentArgIndex],"--show-all") == 0)) 
            {
                isError = false;
                ++currentArgIndex;
                    
                mode |= DISP_ALL;
                MAXLEN = 108;
            } 
        }
	   
        if (argc >= currentArgIndex + 1)
        {
            if ((strcmp(argv[currentArgIndex],"-x") == 0) || (strcmp(argv[currentArgIndex],"--output-xml") == 0)) 
            {	
                isError = false;
                ++currentArgIndex;
                    
                mode |= XMLFILE;
                if (argc >= currentArgIndex + 1) 
                {
                    xmlFileName = argv[currentArgIndex];
                    ++currentArgIndex;
                }
            } 
        }
    }

   if( isError //no arguments are processed
	   || currentArgIndex != argc )//error in arguments
   {
	   cout << "Usage: syscon [Option] [File]" << endl;
	   cout << "Display the system information and test head configuration" << endl << endl;
	   cout << "Option:" << endl;
	   cout << "-a,             --show-all      Show all information. Could be used together with -x" << endl;
	   cout << "-h,             --help          Help    " << endl;
	   cout << "-t,             --show-tester   Show test head configuration only" << endl << endl;
	   cout << "-x [file name], --output-xml    Output in xml file format by given a file name or syscon.xml is generated." << endl;
	   cout << "                                Calibration info is generated, if -a is specified.(example: -a -x [file name])" << endl<< endl;
	   return 0;
   }

  // Check if dmd_exe is running
   CSCTesterResourceLock lock;
   	try
    	{
    		lock.setLock(true);
    	}
    	catch(CSCErrorResourceLockException &e)
    	{
            cout<<"dmd_exe is running; try later"<<endl;
            exit(-1);
        }


   try {
       CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
       
       pIManager->setBoardInfoToTHConfig();

       if (mode & XMLFILE) {
           outputToXMLFile(mode);
       } else {
           printHostInfo(mode);
           printTestHeadInfo(mode);
       }
   }
   catch (CSCErrorException& e) {
      msg->output(csc::Error_T, e.getMessage().data());
   }
   CSCException::clearException();

   lock.setLock(false);

   delete streamHandler;
   return 0;
}
