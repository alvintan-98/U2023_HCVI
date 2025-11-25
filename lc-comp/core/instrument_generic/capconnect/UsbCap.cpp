/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "UsbCap.h" // Assure can compile standalone.
#include "testerbus/instrument/InstrumentInfo.h"
#include "instrument_generic/usb/USB_Device.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

using namespace LTXC;
using Core::InstrGeneric::Cap::UsbPortCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _usbCapPath  ("InstrGeneric.USB");

	Cosmos::CapImpl::DriverDesc _usbDescription("\
InstrGeneric::USB:  Provides access to an Instrument UsbPort.");

	Cosmos::CapImpl::CallbackToken tName ("Name",    "UsbPort name");
	Cosmos::CapImpl::CallbackToken tPath ("Path",    "Parent instrument name");

	Cosmos::CapImpl::CallbackToken tDevS ("Device",   "Select Usb device by UsbId");
	Cosmos::CapImpl::CallbackToken tPInfo("ProcInfo", "Retrieve Proc info of selected device");
	Cosmos::CapImpl::CallbackToken tUBusN("BusNum",   "Retrieve USB bus number of selected device");
	Cosmos::CapImpl::CallbackToken tUDevN("DevNum",   "Retrieve USB device number of selected device");

	// Instanciate (register) our factories.
	UsbPortCap::Factory     _usbFactory;
}

//-----------------------------------------------------------------------------
UsbPortCap::Factory::Factory(): CapFactory(_usbCapPath.str())
{
	if (this != &_usbFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(UsbPort) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverSCallback<UsbPortCap,UsbPortCap::Factory>(tName,this,0,&UsbPortCap::getName));
	add(new Cosmos::CapDriverSCallback<UsbPortCap,UsbPortCap::Factory>(tPath,this,0,&UsbPortCap::getPath));

	Cosmos::CapDriverAnyCallback<UsbPortCap,UsbPortCap::Factory> *devCb;
	add(devCb = new Cosmos::CapDriverAnyCallback<UsbPortCap,UsbPortCap::Factory>(tDevS,this));
	devCb->addI(&UsbPortCap::selDevId,&UsbPortCap::getDevId,0,&UsbPortCap::getDevIds);
	devCb->addS(0,&UsbPortCap::getDName);

	add(new Cosmos::CapDriverSCallback<UsbPortCap,UsbPortCap::Factory>(tPInfo,this,0,&UsbPortCap::getPInfo));
	add(new Cosmos::CapDriverICallback<UsbPortCap,UsbPortCap::Factory>(tUBusN,this,0,&UsbPortCap::getUBusN));
	add(new Cosmos::CapDriverICallback<UsbPortCap,UsbPortCap::Factory>(tUDevN,this,0,&UsbPortCap::getUDevN));
}

UsbPortCap::Factory::~Factory()
{
}

void UsbPortCap::Factory::doInit(Cosmos::CapContext&)
{
}

void UsbPortCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &UsbPortCap::Factory::getDescription() const 
{
	return _usbDescription;
}

UsbPortCap *UsbPortCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	UsbPortCap *dvr(static_cast<UsbPortCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" UsbPort not available"), 
					  "Area must be obtained from an Instrument object");
}

const Cosmos::CapRoute::Node *UsbPortCap::Factory::stuff(Cosmos::CapContext &cxt, Core::USB_Port &up)
{
	cxt.setDriver(&_usbFactory, new UsbPortCap(up));
	return _usbFactory.getRouteNode(_usbCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
UsbPortCap::UsbPortCap(Core::USB_Port &p):
	CapDriver(_usbFactory), _usb(p), _selectedDev(0)
{
}

UsbPortCap::~UsbPortCap()
{
}

//-----------------------------------------------------------------------------
void UsbPortCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _usb.getName();
}

void UsbPortCap::getPath(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	try {
        val = _usb.getHost().getInstrInfo().getPathName();
	}
	catch (...) {
		val = "";
	}
	Cosmos::BaseException::clearException();
}

//--------------------------------------------------------------------------------------------		
void UsbPortCap::selDevId(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool) 
{
	_selectedDev = 0;
    USB_Port::DevInfoList dlist(_usb.attachedDevices());
    for(int i(0); i<dlist.size(); ++i) 
        if (dlist[i]->usbId() == val) {
            _selectedDev = dlist[i];
            return;
        }

    std::stringstream detail;
    try {
        detail<<_usb.getHost().getInstrInfo().getPathName()<<"::";
    }
    catch(...) {
    }
	Cosmos::BaseException::clearException();
    detail<<_usb.getName()<<" Dev UsbId="<<val;
    COSMOS_USER_THROW(Cosmos::RuntimeError, 
                      (cxt.getAreaName()+" Usb device not available."), detail.str());
}

void UsbPortCap::getDevIds(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
	USB_Port::DevInfoList dlist(_usb.attachedDevices());
	arr.resize(dlist.size());
	for(int i(0); i<dlist.size(); ++i)
		arr[i] = dlist[i]->usbId();
}

void UsbPortCap::getDevId(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
    if (_selectedDev) val = _selectedDev->usbId();
	else val = 0;
}

void UsbPortCap::getDName(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	if (_selectedDev) val = _selectedDev->devId().getFullName();
	else val.clear();
}

void UsbPortCap::getPInfo(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	if (_selectedDev) val = _selectedDev->procInfo();
	else val.clear();
}

void UsbPortCap::getUBusN(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	if (_selectedDev) val = _selectedDev->usbBusN();
	else val = -1;
}

void UsbPortCap::getUDevN(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	if (_selectedDev) val = _selectedDev->usbDevN();
	else val = -1;
}

//--------------------------------------------------------------------------------------------
