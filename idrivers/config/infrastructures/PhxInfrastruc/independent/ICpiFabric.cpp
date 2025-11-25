/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "ICpiFabric.h" // 1st include to assure can compile standalone.
#include "core/testerbus/manager/TesterBusIf.h"
#include <fstream>

#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::ICpi::SupportFabric;

namespace {
    class ICpiKernelRev {
        std::string _kRev;
    public:
        ICpiKernelRev() {
            std::ifstream kernReader("/proc/ltxcCpi");
            char buf[256];
            buf[0] = 0;
            if (kernReader && kernReader.getline(buf, sizeof(buf))) {
                std::string tmp(buf);
                _kRev = tmp.substr(tmp.find("rev ")+4);
            }
            else if (Core::TesterBusIf::isSimMode() && (Core::TesterBusIf().getSystemConfiguratorName()!="PHX"))
                _kRev="SimMode";
        }
        ~ICpiKernelRev() { }
        const std::string &get() { return _kRev; }
        ICpiKernelRev(const ICpiKernelRev&) =delete;
        ICpiKernelRev &operator=(const ICpiKernelRev&) =delete;
    };
}

//----------------------------------------------------------------------
SupportFabric::SupportFabric(const Core::InstrumentInfo &iInfo,
							 Phoenix::ClaimablePciDevice &pci, 
                             Phoenix::InstrumentPciFabric::InterfaceType ctype,
							 Phoenix::CpiFpga::LoadPort *lp):
	InstrumentPciFabric(&pci, lp)
{
	establishInterfaceType(ctype);
	finalizeConfig(iInfo);
}

SupportFabric::SupportFabric(Phoenix::ClaimablePciDevice &pci):
	InstrumentPciFabric(&pci)
{
}

SupportFabric::~SupportFabric()
{
}

const std::string &SupportFabric::kernelRev() const
{
    static ICpiKernelRev *kRev(new ICpiKernelRev);
    return kRev->get();
}

//----------------------------------------------------------------------
SupportFabric::ICpi_CodeSpi::ICpi_CodeSpi(Cosmos::Mutex &mu, Core::RegisterBus &bus):
	CpiSpi(mu, 0x2, "ICpiCodeSpi", bus)
{
}

SupportFabric::ICpi_CodeSpi::~ICpi_CodeSpi()
{
}

void SupportFabric::ICpi_CodeSpi::init(Core::HWContext &hwc, int spd, Core::SPI_Bus::SpiMode md)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	using namespace CPIN_ONLY::SEG1::CPIN;
	reg.write(_calcFunc(SPI_CSR), (0xc000 | //(SPI_CSR_INT_FLSH_WE | SPI_CSR_INT_FLSH)); // Select internal flash over-ride.
								   SPI_CSR_PORT_WE | ((_portId+1) << SPI_CSR_PORT_OFFSET)));
	CpiSpi::init(hwc,spd,md);
}

void SupportFabric::ICpi_CodeSpi::disable(Core::HWContext &hwc)
{
	CpiSpi::disable(hwc);
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	using namespace CPIN_ONLY::SEG1::CPIN;
	reg.write(_calcFunc(SPI_CSR), (0x8000 | //(SPI_CSR_INT_FLSH_WE)); // Clear internal flash over-ride.
								   SPI_CSR_PORT_WE));
}

//----------------------------------------------------------------------
