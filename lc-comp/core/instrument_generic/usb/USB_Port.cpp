/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include <map>
#include "testerbus/instrument/InstrumentInfo.h"
#include "cosmlib/exception/Exceptions.h"
#include "USB_Device.h"

#include <sstream>

using namespace LTXC;
using Core::USB_Port;

namespace {

    //-----------------------------------------------
    class NullPort : public USB_Port {
    public:
        NullPort(): USB_Port(USB_Port::HostControl::getNullHost(), 0, "NullUSB_Port") {}
        ~NullPort() {}

    private: // Disallow copies of any kind
        NullPort(const NullPort&);
        NullPort &operator=(const NullPort&);
    };

    //-----------------------------------------------
    class NullHost : public USB_Port::HostControl {
    public:
        NullHost(): HostControl("NullUSB_Host") {}
        ~NullHost() {}

        void scanForDevices() { }
        void registerDevice(Core::USB_Device&) {}

    private: // Disallow copies of any kind.
        NullHost(const NullHost&);
        NullHost &operator=(const NullHost&);
    };

    //-----------------------------------------------
    std::string createPortName(const USB_Port::HostControl &h, int i, const std::string &n) {
        if (!n.empty()) return n;

        std::stringstream nn;
        nn<<h.getName()<<"_P"<<i;
        return nn.str();
    }
}

//-----------------------------------------------------------------------
USB_Port::HostControl::HostControl(const std::string &n, const Core::InstrumentInfo *i):
    _name(n), _instrInfo(i)
{
}

USB_Port::HostControl::~HostControl()
{
}

USB_Port::HostControl &USB_Port::HostControl::getNullHost() 
{
    static NullHost *nullSelf(new NullHost); // Compiler assures thread safe first-access initialization
    return *nullSelf;
}

USB_Port &USB_Port::HostControl::getPortByName(const std::string &n) const
{
    for(int i(0); i<getNumPorts(); ++i) {
        USB_Port &p(getPortByIndex(i));
        if (p.getName() == n) return p;
    }
    return getNullPort();
}

void USB_Port::HostControl::attachDevice(Core::USB_Device &d)
{
    USB_Port &port(d.getParentPort());
    if (&port != &getNullPort())
        port._devList.push_back(&d);
}

void USB_Port::HostControl::clearPorts()
{
    for(int i(0); i<getNumPorts(); ++i) {
        USB_Port &p(getPortByIndex(i));
        // This clears the reference so the hostScan can (re)establish the connection.
        p._devList.clear(); // Rem dev objects are owned by config objects.  
    }
}

void USB_Port::HostControl::updateInstrInfo(const Core::InstrumentInfo &i)
{
    if (_instrInfo == 0) _instrInfo = &i;
    else if (_instrInfo != &i) {
        std::stringstream detail;
        detail<<"UsbHost:"<<getName()<<" assigned Instrument="<<*_instrInfo
              <<", new Instrument="<<i;
 		COSMOS_THROW(Cosmos::RuntimeError, "USB_HostController Instrument already set.", detail.str());
    }
}

const Core::InstrumentInfo &USB_Port::HostControl::getInstrInfo() const
{
    if (_instrInfo) return *_instrInfo;
    return InstrumentInfo::getNullInfo();
}

bool USB_Port::HostControl::hasInstrInfo() const
{
    return _instrInfo != 0;
}

USB_Port::DevInfoList USB_Port::HostControl::getAttachedDevs(int) const
{
    return DevInfoList();
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
USB_Port::USB_Port(USB_Port::HostControl &p, int i, const std::string &n): 
    _name(createPortName(p,i,n)), _id(i), _parent(p)
{
}

USB_Port::~USB_Port()
{
}

USB_Port &USB_Port::getNullPort() 
{
    static NullPort *nullSelf(new NullPort); // Compiler assures thread safe first-access initialization
    return *nullSelf;
}

USB_Port::DevInfoList USB_Port::attachedDevices() const
{
    return _parent.getAttachedDevs(_id);
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
