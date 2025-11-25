/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ITA_ConfigCap.h" // Assure can compile standalone.
#include "cap/worker/driver/CapDriverCapability.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/capconnect/TesterBusCap.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include <iomanip>

using namespace LTXC;
using Core::ITA::Cap::ITA_ConfigCap;

//-----------------------------------------------------------------------------
namespace {
	const Cosmos::Token _cfgCapPath("ITA.Config");

	Cosmos::CapImpl::DriverDesc _cfgDescription("\
ITA.Config:  ITA Config area interface.");

	Cosmos::CapImpl::CallbackToken tInit ("Init",  "Issue init to resourced instruments");
	Cosmos::CapImpl::CallbackToken tReset("Reset", "Issue reset to resourced instruments");

	// Instanciate (register) our factory.
	ITA_ConfigCap::Factory _cfgFactory;
}

//-----------------------------------------------------------------------------
ITA_ConfigCap::Factory::Factory():
	CapFactory(_cfgCapPath.str())
{
	if (this != &_cfgFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ITA_ConfigCap::Factory::CapFactory(Eeprom) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverInvokeCallback<ITA_ConfigCap,ITA_ConfigCap::Factory>(tInit, this, &ITA_ConfigCap::instrInit));
	add(new Cosmos::CapDriverInvokeCallback<ITA_ConfigCap,ITA_ConfigCap::Factory>(tReset,this, &ITA_ConfigCap::instrReset));
}

ITA_ConfigCap::Factory::~Factory()
{
}

void ITA_ConfigCap::Factory::doInit(Cosmos::CapContext&)
{
}

void ITA_ConfigCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &ITA_ConfigCap::Factory::getDescription() const 
{
	return _cfgDescription;
}

ITA_ConfigCap *ITA_ConfigCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	ITA_ConfigCap *dvr(static_cast<ITA_ConfigCap*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new ITA_ConfigCap(TesterBusCap::getHWC(cxt)));
	return dvr;
}

//-------------------------------------------------------------------------------
ITA_ConfigCap::ITA_ConfigCap(Core::HWContext &hwc):
	CapDriver(_cfgFactory), _hwc(hwc)
{
}

ITA_ConfigCap::~ITA_ConfigCap()
{
}

//-----------------------------------------------------------------------------
void ITA_ConfigCap::instrInit(const Cosmos::Token&, Cosmos::CapContext&)
{
	for(Core::InstrTypeRsrcIter rItr(_hwc.getResource()); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(_hwc, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		instr.initialize(_hwc);
	}
}

void ITA_ConfigCap::instrReset(const Cosmos::Token&, Cosmos::CapContext&)
{
	for(Core::InstrTypeRsrcIter rItr(_hwc.getResource()); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(_hwc, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		instr.fullReset(_hwc);
	}
}

//-------------------------------------------------------------------------------
