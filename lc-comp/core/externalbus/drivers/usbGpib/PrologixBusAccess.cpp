/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PrologixBusAccess.h"
#include "PrologixInstanceController.h"
#include <sstream>
#include <iomanip>
#include <cstring>
#include <unistd.h>
#include <dirent.h>
#include <termios.h>
#include <sys/poll.h>
#include "externalbus/utils/Utilities.h"
using namespace LTXC;
using namespace LTXC::ExtItf;
/** @cond DONT_SHOW_ANONYMOUS_NAMESPACE */
namespace {
    bool extraPrologixDebug(false);
    struct valueVerify {
        std::string type;
        int min;
        int max;
        int defValue;
        tcflag_t termDefSetting;
        valueVerify(const std::string &vType, int vMin, int vMax, int vDefValue) :
         type(vType), min(vMin), max(vMax), defValue(vDefValue), termDefSetting(0) {};
        valueVerify(const std::string &vType, tcflag_t defSetting) :
         type(vType), min(0), max(0), defValue(0), termDefSetting(defSetting) {};
    };
    const std::string _addr("addr");
    const std::string _int_type("int");
    const int _addr_min(0);
    const int _addr_max(30);
    const int _addr_def(22);
    const std::string _addr_def_str("22");
    valueVerify addrVerify(_int_type, _addr_min, _addr_max, _addr_def);
    
    const std::string _auto("auto");
    const int _auto_min(0);
    const int _auto_max(1);
    const int _auto_def(0);
    const std::string _auto_def_str("0");
    valueVerify autoVerify(_int_type, _auto_min, _auto_max, _auto_def);
    
    const std::string _savecfg("savecfg");
    const int _savecfg_min(0);
    const int _savecfg_max(1);
    const int _savecfg_def(0);
    const std::string _savecfg_def_str("0");
    valueVerify savecfgVerify(_int_type, _savecfg_min, _savecfg_max, _savecfg_def);
    
    const std::string _eoi("eoi");
    const int _eoi_min(0);
    const int _eoi_max(1);
    const int _eoi_def(1);
    const std::string _eoi_def_str("1");
    valueVerify eoiVerify(_int_type, _eoi_min, _eoi_max, _eoi_def);

    const std::string _eos("eos");
    const int _eos_min(0);
    const int _eos_max(3);
    const int _eos_def(3); // CR + LF
    const std::string _eos_def_str("3");
    valueVerify eosVerify(_int_type, _eos_min, _eos_max, _eos_def);

    const std::string _eot_char("eot_char");
    const int _eot_char_min(0);
    const int _eot_char_max(255);
    const int _eot_char_def(10);
    const std::string _eot_char_def_str("10");
    valueVerify eot_charVerify(_int_type, _eot_char_min, _eot_char_max, _eot_char_def);
    
    const std::string _eot_enable("eot_enable");
    const int _eot_enable_min(0);
    const int _eot_enable_max(1);
    const int _eot_enable_def(0);
    const std::string _eot_enable_def_str("0");
    valueVerify eot_enableVerify(_int_type, _eot_enable_min, _eot_enable_max, _eot_enable_def);

    const std::string _mode("mode");
    const int _mode_min(0);
    const int _mode_max(1);
    const int _mode_def(1);
    const std::string _mode_def_str("1");
    valueVerify modeVerify(_int_type, _mode_min, _mode_max, _mode_def);

    const std::string _read_tmo_ms("read_tmo_ms");
    const int _read_tmo_ms_min(1);
    const int _read_tmo_ms_max(3000);
    const int _read_tmo_ms_def(500);
    const std::string _read_tmo_ms_def_str("500");
    valueVerify read_tmo_msVerify(_int_type, _read_tmo_ms_min, _read_tmo_ms_max, _read_tmo_ms_def);

    const std::string _readdr("READDR");
    const std::string _readdr_type(_int_type);
    const int64_t _readdr_def(0);
    const int64_t _readdr_min(0);
    const int64_t _readdr_max(1);
    const std::string _readdr_def_str("0");
    valueVerify readdrVerify(_readdr_type, _readdr_min, _readdr_max, _readdr_def);

    const std::string _spoll_tmo("SerialPollTimeout");
    const std::string _spoll_tmo_type(_int_type);
    const int64_t _spoll_tmo_def(400);
    const int64_t _spoll_tmo_min(30);
    const int64_t _spoll_tmo_max(5000);
    const std::string _spoll_tmo_def_str("400");
    valueVerify spollTmoVerify(_spoll_tmo_type, _spoll_tmo_min, _spoll_tmo_max, _spoll_tmo_def);

    const std::string _eosRd("EOS Read");
    const std::string _eosRd_type(_int_type);
    const int64_t _eosRd_def(10);
    const int64_t _eosRd_min(0);
    const int64_t _eosRd_max(255);
    const std::string _eosRd_def_str("10");
    valueVerify eosRdVerify(_eosRd_type, _eosRd_min, _eosRd_max, _eosRd_def);

    const std::string _continueReadTmo("Continue Read Timeout");
    const std::string _continueReadTmo_type(_int_type);
    const int64_t _continueReadTmo_def(1);
    const int64_t _continueReadTmo_min(1);
    const int64_t _continueReadTmo_max(550);
    const std::string _continueReadTmo_def_str("1");
    valueVerify continueReadTmoVerify(_continueReadTmo_type, _continueReadTmo_min, _continueReadTmo_max, _continueReadTmo_def);
 
    std::map<std::string, valueVerify> values =
    {
        {_addr, addrVerify},
        {_auto, autoVerify},
        {_eoi, eoiVerify},
        {_eos, eosVerify},
        {_eot_char, eot_charVerify},
        {_eot_enable, eot_enableVerify},
        {_mode, modeVerify},
        {_read_tmo_ms, read_tmo_msVerify},
        {_readdr, readdrVerify},
        {_spoll_tmo, spollTmoVerify},
        {_eosRd, eosRdVerify},
        {_continueReadTmo, continueReadTmoVerify}
    };
    const char LF(0x0A);
    const char CR(0x0D);
    
    void setString(std::string &setStr, std::string &value) {
        std::string tempStr(setStr);
        setStr.clear();
        std::ostringstream tempStream;
        tempStream <<"++"<<tempStr;
        tempStream <<" "<<value;
        setStr = tempStream.str();
        value.clear();
        tempStream.str("");
        tempStream.clear();
        tempStream <<"++"<<tempStr;
        value = tempStream.str();
    }
    
    void appendTermination(std::string &buffer) {
        // append CRLF to end of buffer as serial termination
        buffer += CR;
        buffer += LF;
    }
    
    void reduceSerialString(const std::string &buffer, std::string &newbuf) {
        // delete CRLF at end of buffer as it was serial termination
        newbuf = buffer;
        // This part removes /r/n from the Serial(USB) response.
        std::string::size_type crlf_found=newbuf.find_last_of('\r');
        if(crlf_found!=std::string::npos)
            newbuf.erase(crlf_found,1);
        crlf_found=newbuf.find_last_of('\n');
        if(crlf_found!=std::string::npos)
            newbuf.erase(crlf_found,1);
    }


    configItem addrItem {_addr, _int_type, _addr_def_str};
    configItem autoItem {_auto, _int_type, _auto_def_str};
    configItem eoiItem {_eoi, _int_type, _eoi_def_str};
    configItem eosItem {_eos, _int_type, _eos_def_str};
    configItem eot_charItem {_eot_char, _int_type, _eot_char_def_str};
    configItem eot_enableItem {_eot_enable, _int_type, _eot_enable_def_str};
    configItem modeItem {_mode, _int_type, _mode_def_str};
    configItem read_tmo_msItem {_read_tmo_ms, _int_type, _read_tmo_ms_def_str};
    configItem readdrItem { _readdr, _readdr_type, _readdr_def_str};
    configItem spollTmoItem { _spoll_tmo, _spoll_tmo_type, _spoll_tmo_def_str};
    configItem eosRdItem { _eosRd, _eosRd_type, _eosRd_def_str};
    
    BusConfigList configCache {{ addrItem, autoItem, eoiItem, eosItem, eot_charItem, eot_enableItem, modeItem, read_tmo_msItem, readdrItem, spollTmoItem, eosRdItem }};

    BusConfigList debugConfigCache {{ addrItem, autoItem, eoiItem, eosItem, eot_charItem, eot_enableItem, modeItem, read_tmo_msItem}};

    struct termios _origTermSettings { 0, 0, 0, 0 };
    struct termios _termSettings { 0, 0, 0, 0 };
}
/** @endcond */

PrologixBusAccess::PrologixBusAccess(PrologixInstanceController &busInstance, int number) : BusAccess(busInstance, configCache) , _fileDes(busInstance.getFileDes()), m_readdr(false), m_termString("10"), m_continueReadTmo(10), _number(number)
{
    
    saveCurrentSettings();
    {
        Semaphore::Lock semLock(static_cast<PrologixInstanceController &>(getBusInstance()).getSemaphore());
        getBusInstance().setConfigList(configCache);
        if (extraPrologixDebug) std::cout<<utilities::getTimeStamp()<<": in Prologix constructor about to update H/W config with semaphore"<<std::endl;
        updateHwConfig(true, false);
        if (extraPrologixDebug) std::cout<<utilities::getTimeStamp()<<": in Prologix constructor updated H/W config with semaphore"<<std::endl;
    }
}

PrologixBusAccess::~PrologixBusAccess() {
  reset();
}

bool PrologixBusAccess::setGPIBAddress(const int addr) {
    bool retVal(false);
    int configNum(0);
    auto econfigItr(_configCache.end());
    for (auto configItr(_configCache.begin()); !retVal && (configItr != econfigItr); ++configItr) {
        if ((*configItr).setting.compare(_addr) == 0) {
            std::string addrStr("");
            std::ostringstream addrStream;
            addrStream << addr;
            addrStr = addrStream.str(); 
            configItem newAddrSetting { _addr, _int_type, addrStr };
            if (isValidItem(newAddrSetting)) {
                (*configItr).value = addrStr;
                retVal = true;
            }
            break;
        }
    }
    return retVal;
}

const int PrologixBusAccess::getGPIBAddress() const {
    auto econfigItr(_configCache.end());
    for (auto configItr(_configCache.begin()); configItr != econfigItr; ++configItr) {
        if ((*configItr).setting.compare(_addr) == 0) {
            return std::stoi((*configItr).value);
        }
    }
    return -1;
}

void PrologixBusAccess::drain() const {
    tcdrain(_fileDes);
}

void PrologixBusAccess::saveTerminalSettings() {
    tcgetattr(_fileDes, &_origTermSettings);
    struct termios l_term { 0, 0, 0, 0 };
    // Save previous term attributes and restore later.
    tcgetattr(_fileDes, &l_term);

    // Now set it to good settings
    l_term.c_iflag &= ~(ICRNL | INLCR); // turn off translating CR to LF and LF to CR.
    l_term.c_lflag &= ~(ISIG | ICANON | ECHO | ECHOE); // turn off signals, connical, echo, and erase mode.
    tcsetattr(_fileDes, TCSANOW, &l_term);
}

void PrologixBusAccess::saveCurrentSettings() {
    saveTerminalSettings();
    cacheAdapterSettings();
}

void PrologixBusAccess::reset() {
    restorePrologixSettings();
    tcsetattr(_fileDes, TCSANOW, &_origTermSettings);
}

void PrologixBusAccess::restorePrologixSettings() {
        std::stringstream ssaddr;
        ssaddr << "++addr ";
        ssaddr << _cachedPrologixSettings.oldPad;
        writeSerial(ssaddr.str());

        std::stringstream ssauto;
        ssauto << "++auto ";
        ssauto << _cachedPrologixSettings.oldAuto;
        writeSerial(ssauto.str());

        std::stringstream sseoi;
        sseoi << "++eoi ";
        sseoi << _cachedPrologixSettings.oldEoiVal;
        writeSerial(sseoi.str());

        std::stringstream sseos;
        sseos << "++eos ";
        sseos << _cachedPrologixSettings.oldEosVal;
        writeSerial(sseos.str());

        std::stringstream sseoten;
        sseoten << "++eot_enable ";
        sseoten << _cachedPrologixSettings.oldEOTEnable;
        writeSerial(sseoten.str());

        std::stringstream sseotchar;
        sseotchar << "++eot_char ";
        sseotchar << _cachedPrologixSettings.oldEOTChar;
        writeSerial(sseotchar.str());

        std::stringstream ssmode;
        ssmode << "++mode ";
        ssmode << _cachedPrologixSettings.oldMode;
        writeSerial(ssmode.str());

        std::stringstream ssrdtmo;
        ssrdtmo << "++read_tmo_ms ";
        ssrdtmo << _cachedPrologixSettings.oldReadTmo;
        writeSerial(ssrdtmo.str());
}

void PrologixBusAccess::cacheAdapterSettings() {
        std::string rdVal("");
        rdVal.clear();
        writeSerial("++addr");
        rdVal = readSerial();
        reduceSerialString(rdVal, _cachedPrologixSettings.oldPad);


        rdVal.clear();
        writeSerial("++auto");
        rdVal = readSerial();
        reduceSerialString(rdVal, _cachedPrologixSettings.oldAuto);

        rdVal.clear();
        writeSerial("++eoi");
        rdVal = readSerial();
        reduceSerialString(rdVal, _cachedPrologixSettings.oldEoiVal);

        rdVal.clear();
        writeSerial("++eos");
        rdVal = readSerial();
        reduceSerialString(rdVal, _cachedPrologixSettings.oldEosVal);

        rdVal.clear();
        writeSerial("++eot_enable");
        rdVal = readSerial();
        reduceSerialString(rdVal, _cachedPrologixSettings.oldEOTEnable);

        rdVal.clear();
        writeSerial("++eot_char");
        rdVal = readSerial();
        reduceSerialString(rdVal, _cachedPrologixSettings.oldEOTChar);

        rdVal.clear();
        writeSerial("++mode");
        rdVal = readSerial();
        reduceSerialString(rdVal, _cachedPrologixSettings.oldMode);

        rdVal.clear();
        writeSerial("++read_tmo_ms");
        rdVal = readSerial();
        reduceSerialString(rdVal, _cachedPrologixSettings.oldReadTmo);
}

bool PrologixBusAccess::isValidItem(const configItem &config) {
    std::map<std::string, valueVerify>::const_iterator verifyItr = values.find(config.setting);
    if (verifyItr == values.end()) return false;
    valueVerify thisSetting = verifyItr->second;

    if(thisSetting.type.compare(config.valueType) != 0) return false;

    int value = std::stoi(config.value);
    if (thisSetting.type.compare(_int_type) == 0) { // verify range
        if ((value > thisSetting.max) || (value < thisSetting.min)) return false;
    } else { // don't know what type of setting this is
        return false;
    }
    return true;
}

bool PrologixBusAccess::isValid(const BusConfigList &config) {
    if (config.size() != _configCache.size()) return false;
    auto itrEnd(config.cend());
    for (auto itr = config.begin(); itr != itrEnd; ++itr) {
        if (!isValidItem(*itr)) return false;
    }
    return true;
}

bool PrologixBusAccess::writeConfig(const configItem &config, bool verify) {
    bool result(true);
    int value(std::stoi(config.value));
    std::string setStr(config.setting);
    std::string verStr(config.value);

    if (config.setting.compare(_readdr) == 0) {
        m_readdr = (value == 0) ? false : true;
        return true;
    }

    if (config.setting.compare(_spoll_tmo) == 0) {
        m_spoll_tmo = value;
        return true;
    }

    if (config.setting.compare(_eosRd) == 0) {
        m_termString = config.value;
        return true;
    }

    if (config.setting.compare(_continueReadTmo) == 0) {
        m_continueReadTmo = value;
        return true;
    }

    if (config.valueType.compare(_int_type) == 0) {
        setString(setStr, verStr);
        std::string ver("");
        writeSerial(setStr);
    } else result = false;
    return result;
}

bool PrologixBusAccess::writeSerial(const std::string &value) const {
    bool result(false);
    std::string writeVal(value);
    appendTermination(writeVal); // this is the serial termination to get to adapter
    if (extraPrologixDebug) std::cout<<utilities::getTimeStamp()<<": in writeSerial: writing \""<<writeVal<<"\""<<std::endl;
    result = -1 < ::write(_fileDes, writeVal.c_str(), writeVal.size());
    return result;

}

std::string PrologixBusAccess::readSerial(int spollTmo) const {
    int success(0), len(0);
    bool done(false);
    std::string retVal("");
    int loop(3000);
    do {
        Cosmos::MicroSecDelay::wait(10);
        std::string tempBuffer = readSerialPort(spollTmo);
        success = tempBuffer.length() - 1;
        if ((success > 0) && (((tempBuffer[success] == '\n') && (tempBuffer[success - 1] == '\r')))) {
            done = true;
            if (extraPrologixDebug) {
                std::cout<<"read "<<(success + 1)<<" characters. characters read:"<<std::endl;
                for (int ndx(0); ndx <= success; ++ndx)
                    std::cout<<"\'"<<std::hex<<tempBuffer[ndx]<<"\'";
                std::cout<<std::endl;
            }
        }
        else if ((success == 0) && (tempBuffer[success] == '\n') && retVal.empty()) {
            // need to clear out serial buffer if we only read linefeed
            // don't add to buffer, keep reading
            done = false;
            ++loop;
            continue;
        }
        else if (tempBuffer[success] == '\r') {
            std::string tempRead = readSerialPort(spollTmo);
            if (tempRead[tempRead.length()-1] == '\n')
                done = true;
            tempBuffer.append(tempRead);
        }
        retVal.append(tempBuffer);
        spollTmo = m_continueReadTmo;
    } while (--loop && (done == false));
    if (extraPrologixDebug) {
                std::cout<<utilities::getTimeStamp()<<": final readSerial "<<retVal.length()<<" characters. characters read:";
                for (size_t ndx(0); (retVal.length() > 0) && (ndx <= retVal.length()); ++ndx)
                    std::cout<<"\'"<<retVal[ndx]<<"\'";
                std::cout<<std::endl;
    }
    return retVal;
}

std::string PrologixBusAccess::readSerialPort(const int tmo) const {
    std::string retStr("");
    const int bufferSize(256);
    char buffer[bufferSize], bufferTemp[bufferSize];
    int retVal = 0;
    memset(buffer, '\0', bufferSize);  // clear the memory before reading into it.
    struct timespec tv;
    tv.tv_sec = tmo / 1000;
    tv.tv_nsec =  (tmo % 1000) * 1000000;
    fd_set l_watchFd, l_errFd;
    int selMask = 0;
    int cnt = 1000;

    if (tmo == 0) {
        retVal = ::read(_fileDes, buffer, bufferSize);
        if (extraPrologixDebug) std::cout<<"last-ditch effort to read got \""<<buffer<<"\""<<std::endl;;
        return buffer;
    }

    do {
        FD_ZERO(&l_watchFd);
        FD_ZERO(&l_errFd);
        FD_SET(_fileDes, &l_watchFd);
        FD_SET(_fileDes, &l_errFd);
        errno = 0;
        selMask = pselect((1+(int)_fileDes), &l_watchFd, NULL, &l_errFd, &tv, NULL);
        if (selMask < 0) {
        }
    } while ((selMask < 0) && (EINTR == errno));
    if (selMask < 0)
        perror("pselect: ");
    else if ((selMask > 0) && (FD_ISSET(_fileDes, &l_watchFd))) {
        int loop(5);
        do {
            errno = 0;
            retVal = ::read(_fileDes, buffer, bufferSize);
            if (retVal > 0) {
                buffer[retVal] = '\0';
            }
            if (extraPrologixDebug) {
                std::cout << std::endl << " read " << buffer << std::endl;
                std::cout << " hex: ";
                for (int i = 0; i < retVal+1; ++i) {
                    std::cout<<"\'"<<std::hex<<buffer[i]<<"\' ";
                }
                std::cout << std::endl;
            }
        } while (--loop && (retVal < 1) && (EINTR == errno));
        if (!loop && ((retVal < 1) && (EINTR == errno)))
            if (extraPrologixDebug) std::cout<<"inner failsafe"<<std::endl;
    }
    else if ((selMask > 0) && (FD_ISSET(_fileDes, &l_errFd))) {
        if (extraPrologixDebug) {
            std::cout << "Entered into l_errFd condition" << std::endl;
        }
    }
    return buffer;
}

void PrologixBusAccess::interfaceClear() const {
    writeSerial("++ifc");
}

void PrologixBusAccess::deviceClear(bool fullClear) {
    if (fullClear)
        writeSerial("++ifc");
    else {
        Semaphore::Lock semLock(static_cast<PrologixInstanceController &>(getBusInstance()).getSemaphore());
        if (extraPrologixDebug) std::cout<<utilities::getTimeStamp()<<": deviceClear got semaphore"<<std::endl;
        updateHwConfig(true, false);
        Cosmos::MicroSecDelay::wait(500);
        writeSerial("++clr");
        if (extraPrologixDebug) std::cout<<utilities::getTimeStamp()<<": deviceClear releases semaphore"<<std::endl;
    }
}

int PrologixBusAccess::getReadTmo() const {
    auto econfigItr(_configCache.end());
    for (auto configItr(_configCache.begin()); configItr != econfigItr; ++configItr) {
        if ((*configItr).setting.compare(_read_tmo_ms) == 0) {
            return std::stoi((*configItr).value);
        }
    }
    return -1;
}

void PrologixBusAccess::configDump(std::ostream& stream) {
    Semaphore::Lock semLock(static_cast<PrologixInstanceController &>(getBusInstance()).getSemaphore());

    stream<<"****PrologixBus Config Settings Begin****"<<std::endl;
    for (auto config : debugConfigCache) {
        stream<<config.setting<<":";
        std::string setting(config.setting), value("");
        setString(setting, value);
        writeSerial(value);
        value = readSerial();
        reduceSerialString(value, value);
        stream<<value<<std::endl;
    }
    stream<<_readdr<<":"<<(m_readdr?"YES":"NO")<<std::endl;
    stream<<_spoll_tmo<<":"<<m_spoll_tmo<<std::endl;
    stream<<"Termination Character(hex):"<<m_termString<<std::endl;
    stream<<"Continued Read Timeout(ms):"<<m_continueReadTmo<<std::endl;
    stream<<"****PrologixBus Config Settings End****"<<std::endl;

}

SemaphoreHelper PrologixBusAccess::getSemaphoreHelper() {
    Semaphore::Lock semLock(static_cast<PrologixInstanceController &>(getBusInstance()).getSemaphore());
    updateHwConfig(true, false);
    return SemaphoreHelper(static_cast<PrologixInstanceController &>(getBusInstance()).getSemaphore());
}
