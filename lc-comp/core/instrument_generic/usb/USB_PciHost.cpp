/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "USB_PciHost.h" // Assure can compile standalone

#include <fstream>
#include <sstream>
#include <iomanip>
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf().isSimMode()

using namespace LTXC;
using Core::USB_PciHost;

//-----------------------------------------------------------------------
USB_PciHost::USB_PciHost(const std::string &name, int numPorts, 
                         const std::vector<std::string> &portNames,
                         Core::PciDevice *dev):
    HostControl(name), _pci(dev), _usbContext(NULL)
{
    if (numPorts > portNames.size()) {
        std::stringstream detail;
        detail<<"Name="<<name<<" "<<numPorts<<" Ports != "<<portNames.size()<<" Names";
		COSMOS_THROW(Cosmos::RuntimeError, "USB_PciHost: Invalid PortName Table.", detail.str());
    }
    for(int i(0); i<numPorts; ++i)
        _portTbl.push_back(new USB_Port(*this, i, portNames[i]));

    if (_pci) {
        if (_pci->hasInstrInfo())
            updateInstrInfo(_pci->getInstrInfo());
        scanForDevices();
    }
}

USB_PciHost::USB_PciHost(const std::string &name, int numPorts, Core::PciDevice *dev, 
                         const char *portNames):
    HostControl(name), _pci(dev), _usbContext(NULL)
{
    Cosmos::TokenParser pname(portNames, ",");
    for(int i(0); i<numPorts; ++i, pname.next())
        _portTbl.push_back(new USB_Port(*this, i, pname.str(true)));

    if (_pci) {
        if (_pci->hasInstrInfo())
            updateInstrInfo(_pci->getInstrInfo());
        scanForDevices();
    }
}

USB_PciHost::~USB_PciHost()
{
    for(int i(0); i<_portTbl.size(); ++i)
        delete _portTbl[i];
    if (_usbContext)
	libusb_exit(_usbContext);
}

void USB_PciHost::updatePci(PciDevice &p)
{
    _pci = &p;
    if (_pci->hasInstrInfo())
        updateInstrInfo(_pci->getInstrInfo());
    scanForDevices();
}

Core::PciDevice &USB_PciHost::getPci() const
{
    if (_pci) return *_pci;
    return PciDevice::getNullDevice();
}

Core::USB_Port &USB_PciHost::getPortByIndex(int i) const
{
    if (i >= 0 && i < _portTbl.size())
        return *_portTbl[i];
    return USB_Port::getNullPort();
}

void USB_PciHost::registerDevice(Core::USB_Device &dev)
{
    _expectedDevs.push_back(&dev);
}

Core::USB_Port::DevInfoList USB_PciHost::getAttachedDevs(int portId) const
{
    Core::USB_Port::DevInfoList devList;
    for(int i(0); i < _attachedDevs.size(); ++i)
        if (_attachedDevs[i].usbPortN() == portId)
            devList.push_back(&_attachedDevs[i]);
    return devList;
}

//---------------------------------------------------------------------------------------------
namespace {

    //std::regex devMatch("T:\\s*Bus=(\\d?) Lev=\\d? Prnt=\\d? Port=(\\d?) Cnt=\\d? Dev#=\\s*(\\d?) Spd=");
    int matchBusId(const char *cstr) {
        const char *mstr;
        char c,m;
        mstr = "T:";
        while(((m = *mstr++) != 0) && ((c = *cstr++) != 0) && (c == m));
        if ((c == 0) || (m != 0)) return 0; 
        while(((c = *cstr++) != 0) && isspace(c));
        if (c == 0) return 0; 
        mstr = "Bus=";
        while(((m = *mstr++) != 0) && (c == m) && ((c = *cstr++) != 0));
        if ((c == 0) || (m != 0)) return 0; 
        while(isspace(c) && ((c = *cstr++) != 0));
        int busN(0);
        for(; isdigit(c); c = *cstr++) {
            busN *= 10;
            busN += c-'0';
        }
        if (!isspace(c)) return 0; 
        for(int tcnt(0); (c != 'o') && (tcnt < 3); ++tcnt) {
            while(((c = *cstr++) != 0) && (c != 'P'));
            if (c != 'P') return 0;
            c = *cstr++;
        }
        mstr = "ort=";
        while(((m = *mstr++) != 0) && (c == m) && ((c = *cstr++) != 0));
        if ((c == 0) || (m != 0)) return 0; 
        while(isspace(c) && ((c = *cstr++) != 0));
        int portN(0);
        for(; isdigit(c); c = *cstr++) {
            portN *= 10;
            portN += c-'0';
        }
        if (!isspace(c)) return 0; 
        for(int tcnt(0); (c != 'e') && (tcnt < 3); ++tcnt) {
            while(((c = *cstr++) != 0) && (c != 'D'));
            if (c != 'D') return 0;
            c = *cstr++;
        }
        mstr = "ev#=";
        while(((m = *mstr++) != 0) && (c == m) && ((c = *cstr++) != 0));
        if ((c == 0) || (m != 0)) return 0; 
        while(isspace(c) && ((c = *cstr++) != 0));
        int devN(0);
        for(; isdigit(c); c = *cstr++) {
            devN *= 10;
            devN += c-'0';
        }
        if ((c == 0) || !isspace(c)) return 0; 
        
        return Core::USB_DevInfo::calcUsbId(busN, portN, devN);
    }

    //std::regex snMatch("S:\\s*SerialNumber=\\w?:"+iser.str());
    bool parseIdInfo(const char *cstr, const std::string &smatch, Core::InstrumentId::Updater &id) {
        char tcode,c,m;
        tcode = *cstr++;
        if ((tcode != 'P') && (tcode != 'S') && (tcode != 'D')) return false;
        if (*cstr++ != ':') return false;
        while(isspace(c = *cstr++));
        if (c == 0) return false; 
        const char *mstr;

        if (tcode == 'P') { // Extract Vendor/ProdID/Rev
            std::string pnum; // Look for PartNum:V#.P#, Vendor=<V#> ProcID=<P#>
            mstr = "Vendor";
            while(((m = *mstr++) != 0) && (c == m) && ((c = *cstr++) != 0));
            if ((c != '=') || (m != 0)) return false; 
            while(isspace(c = *cstr++));
            for(; (c != 0) && !isspace(c); c = *cstr++) pnum += c;
            pnum += '.';

            if (c == 0) return false;
            while(isspace(c = *cstr++));
            mstr = "ProdID";
            while(((m = *mstr++) != 0) && (c == m) && ((c = *cstr++) != 0));
            if ((c != '=') || (m != 0)) return false; 
            while(isspace(c = *cstr++));
            for(; (c != 0) && !isspace(c); c = *cstr++) pnum += c;
            id.setPartNum(pnum);

            if (c == 0) return false;
            while(isspace(c = *cstr++));
            std::string rev; // Look for Rev=<rev>
            mstr = "Rev";
            while(((m = *mstr++) != 0) && (c == m) && ((c = *cstr++) != 0));
            if ((c != '=') || (m != 0)) return false; 
            while(isspace(c = *cstr++));
            for(; (c != 0) && !isspace(c); c = *cstr++) rev += c;
            id.setRevId(rev);
            
            return false;
        }
        if (tcode == 'D') { // Scan for Cls= to default device ID name.
            while((c != 'C') && ((c = *cstr++) != 0));
            mstr = "ls";
            for(c = *cstr++; ((m = *mstr++) != 0) && (c != 0) && (c == m); c = *cstr++);
            if ((c != '=') || (m != 0)) return false; 
            while(isspace(c = *cstr++));
            int hcode(0);
            for(; (c != 0) && isxdigit(c); c = *cstr++) {
                hcode *= 0x10;
                hcode += isdigit(c) ? ((int)(c-'0')) : ((int)(tolower(c)-'a'+10));
            }
            switch(hcode) {
            case 0x01: id.setParent("Generic"), id.setPartName("Audio");    return false;
            case 0x02: 
            case 0x0A: id.setParent("Generic"), id.setPartName("CDC-Data"); return false;
            case 0x03: id.setParent("Generic"), id.setPartName("HID");      return false;
            case 0x05: id.setParent("Generic"), id.setPartName("JoyStick"); return false;
            case 0x06: id.setParent("Generic"), id.setPartName("Image Device"); return false;
            case 0x07: id.setParent("Generic"), id.setPartName("Printer");  return false;
            case 0x08: id.setParent("Generic"), id.setPartName("Mass Storage");  return false;
            case 0x09: id.setParent("Generic"), id.setPartName("USB-Hub"); return false;
            case 0x0B: id.setParent("Generic"), id.setPartName("Smart Card"); return false;
            case 0x0D: id.setParent("Generic"), id.setPartName("Content Security"); return false;
            case 0x0E: id.setParent("Generic"), id.setPartName("Video"); return false;
            case 0x0F: id.setParent("Generic"), id.setPartName("Health Care"); return false;
            case 0xE0: id.setParent("Generic"), id.setPartName("Wireless Controller"); return false;
            }
            return false;
        }

        if (c == 'S') { // Extract SerialNumber and check with snum;
            mstr = "erialNumber";
            for(c = *cstr++; ((m = *mstr++) != 0) && (c != 0) && (c == m); c = *cstr++);
            if ((c != '=') || (m != 0)) return false; 
            while(isspace(c = *cstr++));
            std::string snum; 
            for(; (c != 0) && !isspace(c); c = *cstr++) snum += c;
            id.setSerialNum(snum);
            return snum == smatch;    // Return true only if SerialNum matches.
        }

        if (c == 'M') { // Extract Manufacturer name
            mstr = "anufacturer";
            for(c = *cstr++; ((m = *mstr++) != 0) && (c != 0) && (c == m); c = *cstr++);
            if ((c != '=') || (m != 0)) return false; 
            while(isspace(c = *cstr++));
            std::string name; 
            for(; (c != 0) && (c != '\n'); c = *cstr++) name += c;
            id.setParent(name);
        }
        else if (c == 'P') { // Extract Product name
            mstr = "roduct";
            for(c = *cstr++; ((m = *mstr++) != 0) && (c != 0) && (c == m); c = *cstr++);
            if ((c != '=') || (m != 0)) return false; 
            while(isspace(c = *cstr++));
            std::string name; 
            for(; (c != 0) && (c != '\n'); c = *cstr++) name += c;
            id.setPartName(name);
        }
        return false;
    }
}

void USB_PciHost::scanForDevices()
{ 
    // The SerialNumber and Port id's are only visible from the '/proc/bus/usb/device' info.
    // Linux sets the USB RootHub device SerialNumber to the PCI Host Bus:Slot.Func ID.
    // ID format = USBBus[16bits]:Port[8Bits]:Device[8bits]
    std::stringstream iser;
    iser<<std::hex<<std::setfill('0')
        <<"0000:"<<std::setw(2)<<getPci().getBus()
        <<":"<<std::setw(2)<<getPci().getSlot()
        <<"."<<getPci().getFunc()
        <<std::dec<<std::setfill(' ');
    std::string rootHubSN(iser.str()); // The serialNum string to match.

    _rootHubs.clear();
    UsbDevList detectDevs;
    USB_DevInfo currDev;
    Core::InstrumentId::Updater idUpd(currDev.accessId());
    bool ourHub(false);
    int newId(0);

    if (LTXC::Core::TesterBusIf().isSimMode())
	return; // Don't scan in SIM to avoid issues with VM's that don't have USB ports
    std::fstream usbProcInfo;
    usbProcInfo.open("/proc/bus/usb/devices", std::ios::in); // Open USB Proc info.
    for(std::string currLine; std::getline(usbProcInfo, currLine); ) {
        if (newId = matchBusId(currLine.c_str())) {
            idUpd.initNames();
            if (ourHub)
                _rootHubs.push_back(currDev); // Save prior device it is our Hub.
            else if (!currDev.empty()) 
                detectDevs.push_back(currDev); // Save prior device it could be connected.

            ourHub = false; // Clear for next device detect.
            currDev.init(newId);
            idUpd.setDefault();
        }
        else 
            ourHub |= parseIdInfo(currLine.c_str(), rootHubSN, idUpd);

        if (!currLine.empty()) {
            currLine += '\n'; // Append newLine.
            currDev.appendProcInfo(currLine);
        }
    }
    idUpd.initNames();
    if (ourHub)
        _rootHubs.push_back(currDev); // Save prior device it is our Hub.
    else if (!currDev.empty())
        detectDevs.push_back(currDev); // Save prior device it could be connected.

    _attachedDevs.clear(); // Find attached devices.
    for(int i(0); i<_rootHubs.size(); ++i) 
        for(int busNum(_rootHubs[i].usbBusN()), j(0); j<detectDevs.size(); ++j)
            if (detectDevs[j].usbBusN() == busNum)
                _attachedDevs.push_back(detectDevs[j]);

    // Now fill in Linux USB info.
    if (!_usbContext) {
	if (libusb_init(&_usbContext) != LIBUSB_SUCCESS) { // Init USB library
	    _usbContext = NULL; // Make sure we know it failed
	    return;
	}
    }
    libusb_device **usbList;
    int numUsb(libusb_get_device_list(_usbContext, &usbList));
    if (numUsb < LIBUSB_SUCCESS) {
	return;
    }
    for (int i(0);i < numUsb;i++) {
	int busNum(libusb_get_bus_number(usbList[i]));
	int devNum(libusb_get_device_address(usbList[i]));
	if (devNum != 1) {// Root Hub is Dev1 by USB spec.
                        for(int j(0); j<_attachedDevs.size(); ++j) 
                            if ((_attachedDevs[j].usbBusN() == busNum) &&
                                (_attachedDevs[j].usbDevN() == devNum)) {
		    _attachedDevs[j].setLinuxInfo(usbList[i]);
                                break;
                            }
                }
	else {
	for(int i(0); i<_rootHubs.size(); ++i) 
	    if (_rootHubs[i].usbBusN() == busNum) // Found our bus.
		_rootHubs[i].setLinuxInfo(usbList[i]); // Set our reference.
	}
    }
    libusb_free_device_list(usbList, 1);

    clearPorts();
    // All info detected scan our expectedDev list and attach to our ports.
    for(int i(0); i<_expectedDevs.size(); ++i) {
        USB_Device &uDev(*_expectedDevs[i]);
        for(int j(0); j<_attachedDevs.size(); ++j) 
            if (uDev.detectDevInfo(*this, _attachedDevs[j])) {
                attachDevice(uDev);
                break; // This device is attached, go to next.
            }
    }
}

//-----------------------------------------------------------------------
USB_PciHost::ErrorMask USB_PciHost::hasError(std::string *msg, bool clr)
{
    return hasError(msg);
}

USB_PciHost::ErrorMask USB_PciHost::hasError(std::string *msg) const
{
    return USB_PciHost::ErrorMask::PCI_NoError;
}

void USB_PciHost::displayConfig(std::ostream &ostr, bool detail, std::string offs) const
{
	std::string emsg;
	int err(hasError(&emsg));
	ostr<<offs<<*this;
    if (getNumPorts()>1) ostr<<" numPorts="<<getNumPorts();
	if (!_pci) ostr<<" **NO PCI DEVICE**";
	else if (_rootHubs.empty()) ostr<<" **NO USB ACCESS**";
	else 
		for(int i(0); i < _rootHubs.size(); ++i)
            ostr<<", Bus"<<std::hex<<_rootHubs[i].usbBusN()
                <<":USB"<<_rootHubs[i].usbType()<<std::dec;
	if (err) ostr <<", Errs:"<<emsg;
	ostr<<std::endl;
    offs += "  ";

    for(int i(0); i < _expectedDevs.size(); ++i) 
        if (!_expectedDevs[i]->isValid())
            ostr<<offs<<_expectedDevs[i]->getParentPort().getName()
                <<": "<<_expectedDevs[i]->getName()<<" not detected ****"
                <<std::endl;

    for(int i(0); i < _attachedDevs.size(); ++i) {
        const USB_DevInfo &dInfo(_attachedDevs[i]);
        int port(dInfo.usbPortN());
        if (port < getNumPorts())
            ostr<<offs<<getPortByIndex(port).getName();
        else
            ostr<<offs<<"Port["<<port<<"]";

        ostr<<":Bus"<<std::hex<<dInfo.usbBusN()<<".Dev"<<dInfo.usbDevN()
            <<"-USB"<<dInfo.usbType()<<std::dec<<" == "<<dInfo.devId()
            <<std::endl;
    }
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const USB_PciHost &dev)
	{
		str<<dev.getName()<<" ID"<<std::setfill('0')<<std::hex
		   <<std::setw(5)<<dev.getPci().getPciId()<<std::setfill(' ')<<std::dec;
		return str;
	}
}}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
