/*************************************************************************\
* (c) Copyright 2016-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RSGenDetector.h" // First include to assure can compile standalone
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/usb/USB_Device.h"
#include "rssgs.h"

#include <netdb.h>

using namespace LTXC;
using RFSystem::RSGenDetector;

namespace {
    int _debugFlags (Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));
    int _defaultConType (Cosmos::EnvAccess::getInt("UTL_RSGenConnType", RSGenDetector::PCIe_Connection));

    //--------------------------------------------------------------------------------------
    // Match mptr to sptr, where sptr has a trailing WhiteSpace character.
    bool matchWs(const char *mptr, const char *sptr, const char **eptr) {
        *eptr = sptr;
        while(true) {
            char x(*mptr++), y(*sptr++);
            if (x == 0) {
                *eptr = sptr;
                return isspace(y);  // 0 is not a space character.
            }
            if (x != y) return false; // This will stop y==0 also.
        }
    }

    //--------------------------------------------------------------------------------------
    typedef std::map <int, std::string> IntAddrMap;
    void parseDhcpLeases(const std::string &baseHostName, IntAddrMap &snNames) {
        char linebuf[1024];
        std::map<std::string, std::string> leaseTable;

        int state(0); // Start looking for lease line.
        std::string addr, name;
        std::ifstream leases("/var/lib/dhcpd/dhcpd.leases");
        while(leases.getline(linebuf, sizeof(linebuf))) {
            const char *sptr(linebuf), *eptr(0);
            char c;
            while(isspace(c = *sptr)) sptr++; // Skip leading spaces.
            if (c == 0) continue;
            if (c == '}') state = 0; // Terminate any lease section when closing brace detected.
            else if (state == 0) { // Looking for "lease <addr> {"
                if (!matchWs("lease", sptr, &eptr)) // Match value with trailing space
                    continue;
                sptr = eptr;
                addr = "";
                while(isspace(c = *sptr++)); // Skip leading spaces.
                if (c == 0) continue;
                addr += c;
                while(((c = *sptr++) != 0) && (!isspace(c)) && (c != '}'))
                    addr += c;  // Extract address
                if (c == 0) continue;
                while (isspace(c)) c = *sptr++;
                if (c == '{' && !addr.empty())
                    state = 1;
            }
            else if (state == 1) {
                if (!matchWs("client-hostname", sptr, &eptr))
                    continue;
                sptr = eptr;
                name = "";
                while(isspace(c = *sptr++)); // Skip leading spaces.
                if (c == 0) continue;
                if (c != '"') continue;
                while(((c = *sptr++) != 0) && (!isspace(c)) && (c != '"'))
                    name += c;  // Extract hostName
                if (c == 0) continue;
                if (c == '"' && !name.empty()) {
                    leaseTable.emplace(addr,name);
                    state = 2; // State2 is a readline and only look for }
                }
            }
        }
        for(auto const &elem : leaseTable) 
            if (elem.second.substr(0,baseHostName.size()) == baseHostName) {
                int serNum(std::stol(elem.second.substr(baseHostName.size(),std::string::npos)));
                if (serNum > 0) snNames.emplace(serNum, elem.first);
        }
    }
    //--------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------
    class RSDetectRoot {
        Cosmos::Mutex _mu;
        std::set<int> _usbSnList;    // USB  generators, this list grows with rescan.
        std::set<int> _pcieSnList;   // PCIe generators (bios detected at boot time)
        std::set<int> _tcpSnList;    // TCP  generators (determined at startup fron DHCP table).
        std::set<int> _knownSnList;  // All known generators
        std::set<int> _sysGenList;   // System Generators (others are transient) IE. HMM 

        std::map<int, RSGenDetector::ConnectionTypes> _snConnTable;
        IntAddrMap _snTcpipTable;

        std::string _detectErrors;
        bool _isSimMode;

        RSDetectRoot():
            _isSimMode(Core::HWContext::isSimMode())
        {
            if (_isSimMode) return;

            try { // probe pci devices (returns list of serial numbers)
                ViStatus status = VI_SUCCESS;
                ViInt32 serial[10] = {0,0,0,0,0,0,0,0,0,0};
                ViInt32 num = 10;
                status = rssgs_enumerate_pcie_devices(0x162F, 0x132E, serial, &num);
                if (status == VI_SUCCESS) 
                    for(int i(0); i < num; ++i) {
                        _pcieSnList.emplace(serial[i]);
                        _knownSnList.emplace(serial[i]);
                    }

                Cosmos::ThreadTagger tagger;
                if (tagger) logIds(tagger, "RFSystem:RSDetector Pcie enumeration:", _pcieSnList);
                if (_debugFlags & 1) logIds(std::cout, "RFSystem:RSDetector Pcie enumeration:", _pcieSnList);

                redetectUsb();

                parseDhcpLeases("rssgs100a", _snTcpipTable);
                if (!_snTcpipTable.empty()) {
                    for(auto const &elem : _snTcpipTable) {
                        _tcpSnList.emplace(elem.first);
                        _knownSnList.emplace(elem.first);
                    }
                    Cosmos::ThreadTagger tagger;
                    if (tagger) logIds(tagger, "RFSystem:RSDetector TCP enumeration:", _tcpSnList);
                    if (_debugFlags & 1) logIds(std::cout, "RFSystem:RSDetector TCP enumeration:", _tcpSnList);
                }
            }
            catch(std::exception &ex) {
                _detectErrors = ex.what();
            }
            catch(...) {
                _detectErrors = "RFSystem:RSDetector PCIe unknown exception detected: errno="+std::to_string(errno);
            }
            Cosmos::BaseException::clearException();

            if (!_detectErrors.empty()) 
                std::cout<<"RFSystem:RSDetector ERRORS="<<_detectErrors<<std::endl;
        }
        ~RSDetectRoot() {
        }

    public:
        static RSDetectRoot &get() {
            static RSDetectRoot *self(new RSDetectRoot); // Compiler assures thread-safe one-time instantiation.
            return *self;
        }

        Cosmos::Mutex &getMutex() { return _mu; }

        bool                 isSimMode()    const { return _isSimMode; }
        const std::set<int> &pcieSnList()   const { return _pcieSnList; }
        const std::set<int> &usbSnList()    const { return _usbSnList; }
        const std::set<int> &tcpSnList()    const { return _tcpSnList; }
        const std::set<int> &sysGenList()   const { return _sysGenList; }
        const std::set<int> &knownSnList()  const { return _knownSnList; }

        void logIds(std::ostream &os, const std::string &header, const std::set<int> &ids) {
            os<<header<<" devs=";
            for(auto id : ids) os<<" "<<id;
            os<< std::endl;
        }
  
        RSGenDetector::ConnectionTypes getConnectionType(int sNum) const {
            auto fitr(_snConnTable.find(sNum));
            if (fitr != _snConnTable.end()) return fitr->second;
            return RSGenDetector::Noop_Connection;
        }

        bool redetectUsb() { 
            if (isSimMode()) return false;

            // This only adds to the USB list.  A USB serialNum that drops will issue a connection error if it drops at runtime.
            Core::USB_DevInfo::UsbDevTable usbTbl(Core::USB_DevInfo::findDevices(0x0aad, 0x0088));
            std::set<int> snSet;
            for(auto const &dev : usbTbl) {
                int snVal(std::stoi(dev.devId().serialNum()));
                if (snVal > 0) snSet.emplace(snVal);
                else if (_debugFlags &1) {
                    std::cout<<"RFSystem:RSDetector USB deviceSN not valid: "
                             <<"SN="<<dev.devId().serialNum()
                             <<" dev="<<dev<<std::endl;
                }
            }
            if (snSet == _usbSnList) 
                return false;

            std::set<int> added;
            std::set<int> disconnected;
            if (_debugFlags & 1) // Only build Disconnected set for logging.
                for(auto const &sn : _usbSnList) 
                    if (!snSet.count(sn)) // Device nolonger detected.
                        disconnected.emplace(sn);
            
            for(auto const &sn : snSet)
                if (!_usbSnList.count(sn)) {
                    if (_debugFlags & 1) added.emplace(sn);
                    _usbSnList.emplace(sn);
                    _knownSnList.emplace(sn);
                }

            Cosmos::ThreadTagger tagger;
            if (tagger) logIds(tagger, "RFSystem:RSDetector USB enumeration:", snSet);
            if (_debugFlags & 1) {
                logIds(std::cout, "RFSystem:RSDetector USB enumeration:", snSet);
                if (!disconnected.empty()) logIds(std::cout, "   Disconnected USB connections:", disconnected);
            }
            return true;
        }

        int getHandle(int sNum, bool sysGen) {
            if ((sNum <= 0) || _isSimMode) return 0;

            Cosmos::CpuTickTime tag0;
            RSGenDetector::ConnectionTypes conType(RSGenDetector::Noop_Connection);
            auto fitr(_snConnTable.find(sNum));
            if (fitr != _snConnTable.end()) conType = fitr->second;
            else {
                if ((_defaultConType == RSGenDetector::PCIe_Connection)  && _pcieSnList.count(sNum))    
                    conType = RSGenDetector::PCIe_Connection;
                else if ((_defaultConType == RSGenDetector::USB_Connection) && _usbSnList.count(sNum))
                    conType = RSGenDetector::USB_Connection;
                else if ((_defaultConType == RSGenDetector::TCPIP_Connection) && _tcpSnList.count(sNum))
                    conType = RSGenDetector::TCPIP_Connection;

                if (conType == RSGenDetector::Noop_Connection) {
                    if      (_pcieSnList.count(sNum)) conType = RSGenDetector::PCIe_Connection;
                    else if (_tcpSnList.count(sNum))  conType = RSGenDetector::TCPIP_Connection;
                    else if (_usbSnList.count(sNum))  conType = RSGenDetector::USB_Connection;
                }
            }
            std::stringstream devId;
            switch(conType) {
            case RSGenDetector::PCIe_Connection:  devId << "PCIE::0x162F::0x132E::"<< sNum << "::INSTR"; break;
            case RSGenDetector::USB_Connection:   devId << "USB::0x0AAD::0x0088::"<< sNum << "::INSTR";  break;
            case RSGenDetector::TCPIP_Connection: devId << "TCPIP::"<<_snTcpipTable[sNum]<<"::5025::SOCKET"; break;
            default:
                if (_debugFlags & 1)
                    std::cout<<"RFSystem:RSDetector getHandle="<<sNum<<" =Noop_Connection"<<std::endl;
                return -1;
            }

            ViSession handle; // open SGS
            //changed 2nd parameter (IdQuery) from 1 to 0, as it is in Wilhelm's code 
            ViStatus status = rssgs_init(const_cast<char*>(devId.str().c_str()), 0, 0, &handle);
            usleep(200000); //sleep for 200ms
        
            //disable error checking
            rssgs_errorCheckState (handle, VI_FALSE);
            usleep(200000); //sleep for 200ms

            int retVal(-1);
            if (status == VI_SUCCESS) { // A valid generator connection.
                _knownSnList.emplace(sNum);
                _snConnTable.emplace(sNum, conType);
                if (conType == RSGenDetector::TCPIP_Connection) {
                    Cosmos::ThreadTagger tagger;
                    if (tagger && !_tcpSnList.count(sNum))
                        tagger<<"RFSystem:RSDetector TCPIP connection: "<<sNum<<std::endl;
                    _tcpSnList.emplace(sNum);
                }
                if (sysGen) _sysGenList.emplace(sNum);
                retVal = handle;
            }

            if (_debugFlags & 1) {
                Cosmos::CpuTickTime tage;
                std::cout<<"RFSystem:RSDetector getHandle: SN="<<sNum<<" == ";
                std::cout<<RSGenDetector::connectionTypeName(conType);
                if (_sysGenList.count(sNum)) std::cout<<", SystemGenerator";
                if (retVal < 0) std::cout<<", ** NotConnected ** Id="<<devId.str();
                else std::cout<<", handle="<<retVal<<", Id="<<devId.str();
                std::cout<<", OpenTime="<<Cosmos::SecondsValue(tage.time(tag0))<<std::endl;
            }

            return retVal;
        }

        const std::set<int> &detect(int serNum) {
            auto fitr(_snConnTable.find(serNum));
            if (fitr != _snConnTable.end()) return _knownSnList; // Already in connection table, return without rescan.

            if (serNum <= 0) // Basic detect without a known generator.
                return _knownSnList; // Return latest knownSnList.

            // Lock in connection type during detect so InstrumentConfig instantiation gets the correct ConnectionType            
            if ((_defaultConType == RSGenDetector::PCIe_Connection)  && _pcieSnList.count(serNum))
                _snConnTable.emplace(serNum, RSGenDetector::PCIe_Connection);

            else if ((_defaultConType == RSGenDetector::USB_Connection) && _usbSnList.count(serNum))
                _snConnTable.emplace(serNum, RSGenDetector::USB_Connection);

            else if ((_defaultConType == RSGenDetector::TCPIP_Connection) && _tcpSnList.count(serNum))
                _snConnTable.emplace(serNum, RSGenDetector::TCPIP_Connection);

            else {
                if (_pcieSnList.count(serNum))
                    _snConnTable.emplace(serNum, RSGenDetector::PCIe_Connection); // Default to PCIe if available.
                else if (_tcpSnList.count(serNum))
                    _snConnTable.emplace(serNum, RSGenDetector::TCPIP_Connection); // TCPIP is second priority.
                else if (_usbSnList.count(serNum)) 
                    _snConnTable.emplace(serNum, RSGenDetector::USB_Connection);
            }
            return _knownSnList; // Return latest knownSnList.
        }
    };
}

//--------------------------------------------------------------------------------------------------------------------
std::set<int> RFSystem::RSGenDetector::transientUsbList()
{
    RSDetectRoot &rsDet(RSDetectRoot::get());
    Cosmos::Mutex::Lock lock(rsDet.getMutex());

    rsDet.redetectUsb(); // USB loadboard gens can come/go so always rescan USB.  System USB gens will be un-affected.

    std::set<int> lbrdList;
    for(auto sn : rsDet.usbSnList()) 
        if (!rsDet.sysGenList().count(sn)) 
            lbrdList.emplace(sn);

    if (_debugFlags & 1) 
        rsDet.logIds(std::cout, "RFSystem:RSDetector transient USB gens:", lbrdList);

    return lbrdList; // List of USB generators not allocated to the system Config setup.
}

//----------------------------------------------------------------------------------------------------------------
const std::set<int> &RFSystem::RSGenDetector::detect(int serNum)
{
    RSDetectRoot &rsDet(RSDetectRoot::get());
    Cosmos::Mutex::Lock lock(rsDet.getMutex());
    return rsDet.detect(serNum);
}

int RFSystem::RSGenDetector::getHandle(int sNum, bool sysGen)
{
    RSDetectRoot &rsDet(RSDetectRoot::get());
    Cosmos::Mutex::Lock lock(rsDet.getMutex());
    return rsDet.getHandle(sNum, sysGen); 
}

RFSystem::RSGenDetector::ConnectionTypes RFSystem::RSGenDetector::getConnectionType(int sNum)
{
    RSDetectRoot &rsDet(RSDetectRoot::get());
    Cosmos::Mutex::Lock lock(rsDet.getMutex());
    return rsDet.getConnectionType(sNum);
}

const char *RFSystem::RSGenDetector::connectionTypeName(RSGenDetector::ConnectionTypes ctype)
{
    switch (ctype) {
    case TCPIP_Connection: return "TCPIP";
    case PCIe_Connection:  return "PCIe";
    case USB_Connection:   return "USB";
    case Noop_Connection:  return "NOOP";
    default:  return "*Unknown*";
    }
}

//----------------------------------------------------------------------------------------------------------------
namespace {
    void parseRSId(ViChar *iStr, unsigned isz, ViChar *oStr, unsigned osz, Core::InstrumentId &rsInfo) {
        if (!isz || !iStr) return;

        int commaCount(0); // parse the generator string, looking for comma's
        std::string manufactureString;
        std::string generatorTypeString;
        std::string generatorIDString;
        std::string generatorFirmware;
        std::string commentField;
        for(unsigned int i(0); i < isz; ++i) {
            char c((char)iStr[i]);
            if (c == 0) break; // Done with scan.
            if ((c == ',') && (commaCount < 4)) commaCount++; // Dont go past comment field.
            else if (commaCount == 0) manufactureString   += c;
            else if (commaCount == 1) generatorTypeString += c;
            else if (commaCount == 2) generatorIDString   += c;
            else if (commaCount == 3) generatorFirmware   += c; // Firmware ID should be last section
            else commentField += c; // Put everything else (unexpected) in the comment
        }
        std::string partNum, serNum;  // Split-out the partNumber / serialNumber from the generatorId.
        for(unsigned int i(0); i < generatorIDString.length(); i++)
            if (generatorIDString[i] == '/') {
                serNum = generatorIDString.substr(i+1,-1);
                break;
            }
            else partNum += generatorIDString[i];
        
        if ((osz > 0) && (oStr != 0) && (oStr[0] != 0)) {
            if (!commentField.empty()) commentField += ", ";
            commentField += "Options:";
            commentField += oStr;
        }

        Core::InstrumentId::Updater saver(rsInfo);
        saver.setParent   (manufactureString);
        saver.setPartName (generatorTypeString);
        saver.setRevId    (generatorFirmware);
        saver.setPartNum  (partNum);
        saver.setSerialNum(serNum);
        saver.setComment  (commentField);
    }
}

//----------------------------------------------------------------------------------------------------------------
bool RFSystem::RSGenDetector::getConfigInfo(int handle, Core::InstrumentId &rsInfo, bool closeHandle)
{
    RSDetectRoot &rsDet(RSDetectRoot::get());
	if (rsDet.isSimMode() || (handle <= 0)) return false;
    Cosmos::Mutex::Lock lock(rsDet.getMutex());

    std::string errMsg;
    ViChar idString[1024];
    ViChar opString[1024];
    bzero(idString, sizeof(idString));
    bzero(opString, sizeof(opString));
    ViStatus status(0);
    Cosmos::CpuTickTime tag0, tag1(0), tag2(0);
    try {
        rssgs_IdentificationQuery(handle, idString);
        tag1.tag();
        rssgs_OptionIdentificationQuery(handle, opString);
        tag2.tag();
        if (closeHandle) rssgs_close(handle);
    }
    catch(std::exception &ex) {
        errMsg = ex.what();
    }
    catch(...) {
        errMsg = "RFSystem:RSDetector::getConfigInfo unknown exception detected: errno="+std::to_string(errno);
    }
    Cosmos::BaseException::clearException();
    Cosmos::CpuTickTime tage;

    if (!errMsg.empty()) 
        std::cout<<"RFSystem:RSDetector::getConfigInfo ERRORS="<<errMsg<<std::endl;

    parseRSId(idString, sizeof(idString), opString, sizeof(opString), rsInfo);
    if (_debugFlags & 1) 
        std::cout<<"RFSystem:RSDetector::RsInfo= "<<rsInfo
                 <<" Times:"<<Cosmos::SecondsValue(tage.time(tag0))
                 <<" == "<<Cosmos::SecondsValue(tag1.time(tag0))
                 <<" "<<Cosmos::SecondsValue(tag2.time(tag1))
                 <<" "<<Cosmos::SecondsValue(tage.time(tag2))
                 <<std::endl;

    return errMsg.empty();
}

//----------------------------------------------------------------------------------------------------------------
bool RFSystem::RSGenDetector::getExtensionInfo(int handle, Core::InstrumentId &rsInfo, bool closeHandle)
{
    RSDetectRoot &rsDet(RSDetectRoot::get());
	if (rsDet.isSimMode() || (handle <= 0)) return false;
    Cosmos::Mutex::Lock lock(rsDet.getMutex());

    std::string errMsg;
    ViChar idString[1024];
    bzero(idString, sizeof(idString));
    ViStatus status(0);
    int trys(0);
    Cosmos::CpuTickTime tag0, tag1(0), tag2(0), tag3(0);
    try {
        ViBoolean connected;
        status = rssgs_GetExtensionRemoteState(handle, &connected);
        if (!connected) {
            status = rssgs_SetExtensionInstScanState(handle, VI_TRUE);
            if (status == VI_SUCCESS) {
                ViInt32 complete;
                status = rssgs_OperationCompleteQuery(handle, &complete);
                if (status == VI_SUCCESS) {
                    ViInt32 sgusFound(0);
                    ViInt32 sguSNs[2];
                    memset(sguSNs, 0, sizeof(sguSNs));
                    status = rssgs_ExtensionInstSerialNumbers(handle, 2, sguSNs, &sgusFound);
                }
            }
            status = rssgs_SetExtensionSelect(handle, 1);
            if (status == VI_SUCCESS) {
                tag1.tag();
                for (int i = 0 ; i < 10 && !connected ; ++i, ++trys) {
                    status = rssgs_GetExtensionRemoteState(handle, &connected);
                    if (!connected) LTXC::Cosmos::MicroSecDelay::wait(50000);
                }
            }
        }
        if (connected) {
            tag2.tag();
            char idCmd[6] = "*IDN?";
            status = rssgs_ExtensionQuery(handle, idCmd, sizeof(idString), idString);
            if (status != VI_SUCCESS) 
                errMsg = "Extension not responding for ID.";
        }
        else errMsg = "Extension not connected";

        tag3.tag();        
        if (closeHandle) rssgs_close(handle);
    }
    catch(std::exception &ex) {
        errMsg = ex.what();
    }
    catch(...) { 
        errMsg = "RFSystem:RSDetector::getExtensionInfo unknown exception detected: errno="+std::to_string(errno);
    }
    Cosmos::BaseException::clearException();
    Cosmos::CpuTickTime tage;

    if (!errMsg.empty()) 
        std::cout<<"RFSystem:RSDetector::getConfigInfo ERRORS="<<errMsg<<std::endl;

    parseRSId(idString, sizeof(idString), 0,0, rsInfo);

    if (_debugFlags & 1) {
        if (!tag1.count()) tag1 = tag0;
        if (!tag2.count()) tag2 = tag1;
        if (!tag3.count()) tag3 = tag2;
        std::cout<<"RFSystem:RSDetector::ExtensionInfo= "<<rsInfo
                 <<" Times:"<<Cosmos::SecondsValue(tage.time(tag0))
                 <<" == "<<Cosmos::SecondsValue(tag1.time(tag0))<<" connectWaits="<<trys
                 <<" "<<Cosmos::SecondsValue(tag2.time(tag1))
                 <<" "<<Cosmos::SecondsValue(tag3.time(tag2))
                 <<" "<<Cosmos::SecondsValue(tage.time(tag3))
                 <<std::endl;
    }

    return errMsg.empty();
}

//-----------------------------------------------------------------------------------------------------------------
