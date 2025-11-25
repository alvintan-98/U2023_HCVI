/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "USB_Device.h" // Assure can compile standalone

#include <string.h>
#include <sstream>
#include <iomanip>

using namespace LTXC;
using Core::USB_Device;
using Core::USB_DevInfo;

namespace {

    //-----------------------------------------------
    class NullDevice : public USB_Device {
    public:
        NullDevice(): USB_Device("NullUSB_Device", Core::USB_Port::getNullPort()) {}
        ~NullDevice() {}

    private: // Disallow copies of any kind
        NullDevice(const NullDevice&);
        NullDevice &operator=(const NullDevice&);
    };

    class NullUsbInfo {
        libusb_device            *_udev;
    public:
        NullUsbInfo() : _udev(NULL) {}
        ~NullUsbInfo() {}
        libusb_device *get() const { return _udev; }
    private: // Disallow copies of any kind
        NullUsbInfo(const NullUsbInfo&);
        NullUsbInfo &operator=(const NullUsbInfo&);
    };
}

USB_Device &USB_Device::getNullDevice() 
{
    static NullDevice *nullSelf(new NullDevice); // Compiler assures thread safe first-access initialization
    return *nullSelf;
}

//-----------------------------------------------------------------------
USB_Device::USB_Device(const std::string &n, Core::USB_Port &p):
    _name(n), _port(&p)
{
    p.getHost().registerDevice(*this); // Add to expected device list in the host.
}

USB_Device::~USB_Device() 
{
}

//-----------------------------------------------------------------------
USB_DevInfo::USB_DevInfo(libusb_device *d, const libusb_device_descriptor &dsc):
    _usbId(0), _linuxInfo(0)
{
    setLinuxInfo(d, dsc);
}

USB_DevInfo::USB_DevInfo(libusb_device *d): 
    _usbId(0), _linuxInfo(0)
{
    setLinuxInfo(d);
}

USB_DevInfo::USB_DevInfo(): _usbId(0), _linuxInfo(0)
{
    memset(&_devInfo, 0, sizeof(_devInfo));
}

USB_DevInfo::USB_DevInfo(const USB_DevInfo &rhs): 
    _usbId(rhs._usbId), _procInfo(rhs._procInfo), 
    _devId(rhs._devId), _linuxInfo(0), _devInfo(rhs._devInfo)
{
    if (rhs._linuxInfo != 0) // bump ref count for new reference.
        _linuxInfo = libusb_ref_device(rhs._linuxInfo);
}

USB_DevInfo &USB_DevInfo::operator=(const USB_DevInfo &rhs)
{
    if (this != &rhs) {
        _usbId    = rhs._usbId;
        _procInfo = rhs._procInfo;
        _devId    = rhs._devId;
        _devInfo  = rhs._devInfo;
        if (_linuxInfo != rhs._linuxInfo) {
            if (_linuxInfo != 0) libusb_unref_device(_linuxInfo);
            _linuxInfo = (rhs._linuxInfo != 0) ? libusb_ref_device(rhs._linuxInfo) : 0;
        }
    }
    return *this;
}

USB_DevInfo::~USB_DevInfo()
{
    if (_linuxInfo != 0) libusb_unref_device(_linuxInfo);
}

void USB_DevInfo::init(int newId)
{
    _usbId=newId;
    _procInfo.clear();
    _devId = Core::InstrumentId();
    if (_linuxInfo != 0) libusb_unref_device(_linuxInfo);
    _linuxInfo=NULL;
    memset(&_devInfo, 0, sizeof(_devInfo));
}

namespace {
    std::string readDevString(libusb_device_handle *handle, int id) {
        char nBuff[512];
        int nBytes(libusb_get_string_descriptor_ascii(handle, id, (unsigned char*)nBuff, sizeof(nBuff)));
        std::string val;
        for(int i(0); i<nBytes; ++i) val += nBuff[i];
        return val;
    }
}

void USB_DevInfo::setLinuxInfo(libusb_device *d)
{
    if (_linuxInfo != d) {
        struct libusb_device_descriptor dInfo;
        bool doClr(true);
        if (d != 0) {
            int stat(libusb_get_device_descriptor(_linuxInfo, &dInfo));
            if (stat == LIBUSB_SUCCESS) doClr = false;
        }
        if (doClr) memset(&dInfo, 0, sizeof(dInfo));
        setLinuxInfo(d, dInfo);
    }
}

void USB_DevInfo::setLinuxInfo(libusb_device *d, const libusb_device_descriptor &dInfo)
{
    if (_linuxInfo == d) 
        return;

    if (_linuxInfo != 0) libusb_unref_device(_linuxInfo);
    _linuxInfo = (d != 0) ? libusb_ref_device(d) : 0;
    _devInfo   = dInfo;

    if (!_linuxInfo) {
        _devId = Core::InstrumentId();
        _usbId = 0;
        _procInfo.clear();
        return;
    }
    
    if (_usbId == 0)
        _usbId = calcUsbId(libusb_get_bus_number(_linuxInfo),0,libusb_get_device_address(_linuxInfo));
    
    if (_procInfo.empty()) {
        std::stringstream sstr;
        sstr<<"Bus"<<usbBusN()<<"."<<usbDevN()
            <<std::hex<<std::setfill('0')
            <<"="<<std::setw(4)<<_devInfo.idVendor
            <<"."<<std::setw(4)<<_devInfo.idProduct;
        _procInfo = sstr.str();
    }

    if ((_devInfo.iManufacturer != 0) || 
        (_devInfo.iProduct      != 0) || 
        (_devInfo.iSerialNumber != 0)) {
        libusb_device_handle *handle(0);
        int estat(libusb_open(_linuxInfo,&handle));
        if (estat == LIBUSB_SUCCESS) {
            Core::InstrumentId::Updater updr(_devId);
            if (_devInfo.iManufacturer != 0) 
                updr.setSwDriver(readDevString(handle, _devInfo.iManufacturer));
            if (_devInfo.iProduct != 0) {
                updr.setPartName(readDevString(handle, _devInfo.iProduct));
                std::stringstream sstr;
                sstr<<std::hex<<std::setfill('0')
                    <<std::setw(4)<<_devInfo.idVendor
                    <<"."<<std::setw(4)<<_devInfo.idProduct;
                updr.setParent(sstr.str());
            }
            if (_devInfo.iSerialNumber != 0) 
                updr.setSerialNum(readDevString(handle, _devInfo.iSerialNumber));
            libusb_close(handle);
        }
    }
}

libusb_device *USB_DevInfo::linuxInfo() const
{
    return _linuxInfo;
}

const struct libusb_device_descriptor &USB_DevInfo::descriptor() const
{
    return _devInfo;
}

unsigned int USB_DevInfo::usbType() const { 
    return _devInfo.bcdUSB;
}

unsigned int USB_DevInfo::getVendorId() const { 
    return _devInfo.idVendor;
}

unsigned int USB_DevInfo::getDeviceId() const { 
    return _devInfo.idProduct;
}

//-----------------------------------------------------------------------
USB_DevInfo::UsbDevTable USB_DevInfo::findDevices(int vId, int pId)
{
    UsbDevTable devTable;

    static libusb_context *_usbContext(0); // Use local context to avoid issues with other code
    if (_usbContext == 0) {
        int stat1(libusb_init(&_usbContext)); // LIBUSB_SUCCESS) { // Init USB library
        if (stat1 != LIBUSB_SUCCESS) _usbContext = 0;
    }
    if (_usbContext) {
        libusb_device **usbList;
        int numUsb(libusb_get_device_list(_usbContext, &usbList));
        for(int i(0); i < numUsb; i++) {
            struct libusb_device_descriptor devDesc;
            int stat2(libusb_get_device_descriptor(usbList[i], &devDesc));
            if (stat2 == LIBUSB_SUCCESS) {
                bool isMatch((vId == 0) || (devDesc.idVendor == vId));
                if (isMatch)               
                    isMatch = ((pId == 0) || (devDesc.idProduct == pId));
                if (isMatch) 
                    devTable.push_back(USB_DevInfo(usbList[i], devDesc));
            }
        }
    }
    return devTable;
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const USB_DevInfo &dev)
	{
		str<<"UsbBus"<<dev.usbBusN()<<"."<<dev.usbDevN()
           <<" Dev:"<<std::hex<<dev.getVendorId()<<"."<<dev.getDeviceId()<<std::dec;
        if (!dev.devId().partName().empty()) str<<" "<<dev.devId().partName();
        if (!dev.devId().serialNum().empty()) str<<" SN# "<<dev.devId().serialNum();
		return str;
	}
}}
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
