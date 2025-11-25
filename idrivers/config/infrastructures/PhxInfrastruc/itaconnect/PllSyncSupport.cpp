/*************************************************************************\
* (c) Copyright 2024-2024, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "PllSyncSupport.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/itacap/ItaDriverCapability.h"
#include <iomanip>

using namespace LTXC;
using Phoenix::ItaConnect::PllSyncSupport;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _iPllSyncCapPath  ("hw.Phoenix.PllSync");

	Cosmos::CapImpl::DriverDesc _iPllSyncDescription("\
Phoenix::PllSyncSupport:  Provides access to Instrument PllSync setup capabilites.");

	Cosmos::CapImpl::CallbackToken tPllRst("PllReset", "Reset Plls after ClkRef50 change");
	Cosmos::CapImpl::CallbackToken tPllChk("PllCheck", "Check for lock condtion (called at EOT)");
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
PllSyncSupport::Factory::Factory(Core::InstrumentTypeInfo &tInfo):
	ItaFactory(_iPllSyncCapPath.str(), tInfo)
{
	add(new Core::ItaDriverInvokeCallback<PllSyncSupport,Factory>(tPllRst,this,&PllSyncSupport::invokePllReset));
    add(new Core::ItaDriverBCallback<PllSyncSupport,Factory>(tPllChk,this,0,&PllSyncSupport::getPllCheck));
}

PllSyncSupport::Factory::~Factory()
{
}

void PllSyncSupport::Factory::initPll(Core::HWContext &hwc)
{
    Cosmos::CapContext ccxt;
    Core::ItaContext icxt(ccxt);
    Core::HWContext::ResourcePusher pusher(icxt.getHWContext(), hwc.getResource());
    doReset(icxt);
}

void PllSyncSupport::Factory::doInit(Core::ItaContext &cxt)
{
	doReset(cxt);
}

void PllSyncSupport::Factory::doReset(Core::ItaContext &cxt) 
{
	driverTokenHandler(cxt,0)->invokePllReset(Cosmos::Token::emptyToken(), cxt);
}

const Cosmos::CapImpl::DriverDesc &PllSyncSupport::Factory::getDescription() const 
{
	return _iPllSyncDescription;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
PllSyncSupport::PllSyncSupport(PllSyncSupport::Factory &p):
	ItaDriver(p)
{
}

PllSyncSupport::~PllSyncSupport()
{
}

//-----------------------------------------------------------------------------
