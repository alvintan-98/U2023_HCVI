/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ImaEventFabric.h"			// Assure can compile standalone
#include "config/infrastructures/PhxInfrastruc/configurator/PciFabric.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "testerbus/capconnect/TesterBusCap.h"

using namespace LTXC;
using Phoenix::ImaEventFabric;

namespace {
    class DmdxImaFabFac : public Cosmos::CapFactory {
        Cosmos::CapImpl::CallbackToken _tAlgnChk;
        Cosmos::CapImpl::DriverDesc _dDescr;
        ImaEventFabric *_par;
    public:
        DmdxImaFabFac(const DmdxImaFabFac&) = delete;
        DmdxImaFabFac &operator=(const DmdxImaFabFac&) = delete;
        ~DmdxImaFabFac() {}

        void chkAlign(const Cosmos::Token&, bool &val, Cosmos::CapContext &ctx) {
            Core::HWContext &hwc(Core::TesterBusCap::getHWC(ctx));
            Core::Resource allRsrcs("AllSystemResources");
            Core::HWContext::ResourcePusher push(hwc, allRsrcs);
            val = _par->checkAlignment(hwc, Core::ConfigDisplay::ExtraRaw);
        }

        DmdxImaFabFac *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
        const Cosmos::CapImpl::DriverDesc &getDescription() const { return _dDescr; }
        void doInit(Cosmos::CapContext&) {}
        void doReset(Cosmos::CapContext&) {}

        DmdxImaFabFac(ImaEventFabric *fab):
            CapFactory("TesterBus.DmdX"), 
            _tAlgnChk("CheckAlignment", "Check EventAlignment for all slots."),
            _dDescr("Dmdx provides access to EventAlignment checker."),
            _par(fab)
        {
            add(new Cosmos::CapFactoryBCallback<DmdxImaFabFac>(_tAlgnChk,this,0,&DmdxImaFabFac::chkAlign));
        }
    };
}

//-----------------------------------------------------------------------
ImaEventFabric::ImaEventFabric(const Core::InstrumentInfo &i):
	_iInfo(i), _pciFabric(0)
{
    static DmdxImaFabFac *fabCap(new DmdxImaFabFac(this));
    (void) fabCap;
}

ImaEventFabric::~ImaEventFabric()
{
}

const Core::InstrumentInfo &ImaEventFabric::getInstrInfo() const
{
	return _iInfo;
}


bool ImaEventFabric::isMaster() const 
{
//    std::cout << " ImaEventFabric::isMaster() imaId = " << getPciFabric().imaId() << " linkedIma = " << getPciFabric().linkedIma();
//    if ( getPciFabric().linkedIma())
//        std::cout << " linkedIma Id = " <<  getPciFabric().linkedIma()->imaId();
//    std::cout << " isMaster = " << getPciFabric().isMasterIma() << std::endl;
     return getPciFabric().isMasterIma();
}

//-----------------------------------------------------------------------
Phoenix::PciFabric &ImaEventFabric::getPciFabric() const
{
	if (_pciFabric) return *_pciFabric;

	COSMOS_THROW(Cosmos::RuntimeError, 
				 "Phoenix::ImaEventFabric Config Error", "PciFabric not set.");
}

void ImaEventFabric::setPciFabric(PciFabric &pci)
{
	if (_pciFabric) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::ImaEventFabric Config Error", "PciFabric already set");

	if (&pci.getInstrInfo() != &_iInfo) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::ImaEventFabric Config Error", "InstrumentInfo mis-match");

	_pciFabric = &pci;

	std::stringstream iname;
	iname<<"IMA"<<pci.imaId();
	_imaName = iname.str();
}

//-----------------------------------------------------------------------
