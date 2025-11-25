//
// SPIutil.cpp
//
// The classes declared here provide access to the calibration data
// for one PD3 board through the Unison XML infrastructure
//

//#define SHOW_DEBUG

#include "SPIutil.h"
//#include "config/phx_pd3x/PD3xInstrument.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "core/testerbus/hwaccess/HWContext.h"


using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using namespace std;

namespace {
    bool isSim() {
        static bool _isSim = LTXC::Core::TesterBusIf().isSimMode();
        return _isSim;
    }
}

bool SPIutil::waitStatus(
        Core::Register &reg,
        const std::string &statItem,
        Core::HwStatus::Condition status,
        int timeout,
        int delay)
{
    Core::HwStatus::ItemPtr reset(reg.getStatusItem(statItem).get());
    Core::HwStatus::TagPtr resetTag(reg.getTag(delay));
    if (!Core::TesterBusIf().isSimMode())
        resetTag->append(Core::HwStatus::Event(reset, status), timeout);
    reg.waitForTag(resetTag);
    return reset->isClear();
}

// Check for any selected PMU busy on the global status register.
bool SPIutil::checkBusyStatus(
    const Core::Resource & rsrc,
    const std::string &statItem,
    int timeout,
    const std::string &dbgMsg)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, rsrc);
    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    bool isTimeout(false);
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(*segItr);
        if (!waitStatus(reg, statItem, Core::HwStatus::IsClear, timeout)) {
            std::cout << "Slot: " << (*segItr).getSlotId() << " " << dbgMsg << " timed out. " << std::endl;
            isTimeout = true;
        } 
    }
    return isTimeout;
}

// Build a command word for the Triton / Mt Evans SPI interface.  See
// PE_SPI_CMD in the PDIG functional spec, and also see table 40 (addr space)
// in the ASIC data sheet, available in Agile as 165-3066-00.
// Args:
//   rw   - 0 = read, 1 = write
//   parallel - parallel load (1 = true), used at FPGA level
//   regBit   - register / RAM (1 / 0)
//   central  - central / per-channel (1 / 0)
//   chan     - channel 0-7, if applicable
//   dacFunc  - see ASIC data sheet (e.g. 0 = DC levels)
//   rsrcAddr - see ASIC data sheet (e.g. 0 = FV-0)
unsigned SPIutil::buildPmuCmd(int rw, int parallel, int regBit, int central, int chan, int dacFunc, int rsrcAddr)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;

    unsigned pmuSPICmd =
        (PE_SPI_CMD_RW_WE   | (rw       << PE_SPI_CMD_RW_OFFSET))     |
        (PE_SPI_CMD_PL_WE   | (parallel << PE_SPI_CMD_PL_OFFSET))     |
        (PE_SPI_CMD_REG_WE  | (regBit   << PE_SPI_CMD_REG_OFFSET))    |
        (PE_SPI_CMD_CENT_WE | (central  << PE_SPI_CMD_CENT_OFFSET))   |
        (PE_SPI_CMD_ADDR_WE | (chan     << PE_SPI_CMD_ADDR_OFFSET))   |
        (PE_SPI_CMD_DAC_WE  | (dacFunc  << PE_SPI_CMD_DAC_OFFSET))    |
        (PE_SPI_CMD_RA_WE   | (rsrcAddr << PE_SPI_CMD_RA_OFFSET))     ;
    return pmuSPICmd;
}

// Send a command (i.e. data) to the PMU ASIC for all selected pins.  Use
// buildPmuCmd to construct the pmuSPICmd argument.
void SPIutil::setPmuCmdWrite(const Core::Resource& rsrc, const unsigned pmuSPICmd, const unsigned pmuSPIData)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, rsrc);
    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    if ((pmuSPICmd & (PE_SPI_CMD_RW_WE | PE_SPI_CMD_RW)) != (PE_SPI_CMD_RW_WE | PE_SPI_CMD_RW))
        cout << "Warning: call to " << __func__ << " without write bit set." << endl;

    //Write a PMU SPI command to every PMU IC on the segment.
    if (pmuSPICmd & PE_SPI_CMD_PL) {
        for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            reg.setResource(hwc.getResource());

            reg.write(PE_SPI_WDAT, pmuSPIData);
            reg.write(PE_SPI_CMD, pmuSPICmd);
        }
        checkBusyStatus(rsrc, "PE_BUSY", 50000, "PMU SPI Write, PE_BUSY");
        checkBusyStatus(rsrc, "PMU_SPI_BUSY", 50000, "PMU SPI Write, PMU_SPI_BUSY");

    } else {
        //Write a PMU SPI command every on selected PMU channels on the segment.
        //This will iterate per PMU IC and write to a selected channel at a time on all PMU
        //to avoid having to wait for a command to finish on each individual resource channel.
        //(needs further testing on hw since consecutive write on same PMU could be problematic)
        for (int idxPmuCh = 0; idxPmuCh < 8; ++idxPmuCh) {
            for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
                for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
                    int const chan(rItr.getInstrRelativeId());
                    int const chanPMU(chan%8);

                    if (chanPMU != idxPmuCh)
                        continue;

                    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
                    reg.setResource(hwc.getResource());

                    int valCmd = pmuSPICmd | (chanPMU << PE_SPI_CMD_ADDR_OFFSET);
                    reg.write(PE_SPI_WDAT, pmuSPIData);
                    reg.write(PE_SPI_CMD, valCmd);
                }
            }
            checkBusyStatus(rsrc, "PE_BUSY", 50000, "PMU SPI Write, PE_BUSY");
            checkBusyStatus(rsrc, "PMU_SPI_BUSY", 50000, "PMU SPI Write, PMU_SPI_BUSY");
        }
    }
}

// Send a read command to the PMU ASIC for all selected pins.  Since this is
// reading from hardware, rsrc should resolve to just one pin (PMU channel).
// Use buildPmuCmd to construct the pmuSPICmd argument.
unsigned SPIutil::setPmuCmdRead(const LTXC::Core::Resource& rsrc, const unsigned pmuSPICmd,
    unsigned simVal)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    if (isSim())
        return simVal;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher rsrcPush(hwc, rsrc);
    const Core::Resource groupRsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    unsigned pmuSPIData=0;

    if ((pmuSPICmd & (PE_SPI_CMD_RW_WE | PE_SPI_CMD_RW)) != (PE_SPI_CMD_RW_WE | 0))
        cout << "Warning: call to " << __func__ << " without read bit set." << endl;

    // PL bit (parallel load) not supported at this time.
    {
        // Write a PMU SPI command to the selected channel(s), wait for not
        // busy, then read the SPI data register.
        for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId());
            int const chanPMU(chan%8);

            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(*rItr);

            int valCmd = pmuSPICmd | (chanPMU << PE_SPI_CMD_ADDR_OFFSET);
            reg.write(PE_SPI_CMD, valCmd);
            Cosmos::MicroSecDelay::wait(1000);
            checkBusyStatus(rsrc, "PE_BUSY", 50000, "PMU SPI Read, PE_BUSY");
            checkBusyStatus(rsrc, "PMU_SPI_BUSY", 50000, "PMU SPI Read, PMU_SPI_BUSY");
            reg.setResource(*rItr);
            pmuSPIData = reg.read(PE_SPI_RDAT);
#ifdef SHOW_DEBUG
            cout << "SPI read for " << (*rItr) << " = 0x" << hex << pmuSPIData <<
                dec << endl;
#endif
        }
    }
    // Return data is from last channel in the rsrc group.
    return pmuSPIData;
}

