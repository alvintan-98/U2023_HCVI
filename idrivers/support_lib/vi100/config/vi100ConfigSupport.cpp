#include "vi100ConfigSupport.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UTL_OA_Profiler.h"

using namespace LTXC::PHX_VI100::SEG1::VIC;

enum: int { INVALID = LTXC::VI100_SUP_LIB::VI100ConfigSupport::INVALID };

namespace {
    using namespace LTXC;

    static_assert(2 == PHX_VI100::NUM_RESOURCES_PER_CHANNEL, "it should reach the boundary");


    // r: resourceItem
    // x: instrRelId
    // y: relChannelId
    // z: resourceItemList index
    // 
    // mapping:
    //   z = x + 1
    //   y = x/2 + 1
    // misc.:
    //   if (x % 2 == 0) it's portA
    //   if (x % 2 == 1) it's portB
    // validation:
    //   r.getRsrcNum() != -1
    //   x >= 0
    //   y > 0 && y <= slotNumChannels(r)
    //   z > 0 && z < size of resourcItemList(r)
    int instrRelId2ListNdx(int const instrRelId) 
    {
        return (instrRelId >= 0) ? (instrRelId + 1) : INVALID;
    }

    int instrRelId2RelChannelId(int const instrRelId)
    {
        return (instrRelId >= 0) ? (instrRelId / PHX_VI100::NUM_RESOURCES_PER_CHANNEL + 1) : INVALID;
    }

    Core::Resource getVI100Resource() 
    {
        Core::Resource rsrc(PHX_VI100::UTL_PHX_HWTYPE_VI100_16);
        rsrc += Core::Resource(PHX_VI100::UTL_PHX_HWTYPE_VI100_32);
        return rsrc;
    }
}

namespace LTXC {
    namespace VI100_SUP_LIB {

        bool isDMDx()
        {
            static bool isDMDxMode(false);
            static bool done(false);
            if (!done) {
                done = true;
                std::string const& tester_type(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
                if (tester_type == "PHX")
                    isDMDxMode = true;
            }
            return isDMDxMode;
        }

        bool isDxV()
        {
            static bool isDxVMode(false);
            static bool done(false);
            if (!done) {
                done = true;
                isDxVMode =  (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
            }
            return isDxVMode;   
        }

        bool isCalBypass()
        {
            // All resources have the same setting by the config driver in sim or FW reset value.
            // All VI100 boards in the configuration are running the same FW in terms of CAL_BYPASS state.
            // We made an implementation presumption that this is true and thus only look at 1 resource.
            static bool calBypass(false);
            static bool done(false);
            if (!done) {
                using namespace LTXC::Core;
                done = true;
                Core::HWContext &hwc(HWContext::getCurrentThreadHWContext());
                Core::Register &reg(hwc.getRegister());
                Core::Resource vi100Rsrc = getVI100Resource();
                Core::RsrcItemIter rItr(vi100Rsrc);
                reg.setResource(rItr->getFirstResourceItem());
                calBypass =  ((reg.read(FCM_CSR) & FCM_CSR_CAL_BYPASS) == FCM_CSR_CAL_BYPASS);
            }
            return calBypass;
        }

        void enableCalBypass()
        {
            using namespace LTXC::Core;
            Core::HWContext &hwc(HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            Core::Resource vi100Rsrc = getVI100Resource();
            for (Core::SegmentRsrcIter segItr(vi100Rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr); 
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE | (1 << FCM_CSR_CAL_BYPASS_OFFSET));
            }
        }

        void disableCalBypass()
        {
            using namespace LTXC::Core;
            Core::HWContext &hwc(HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            Core::Resource vi100Rsrc = getVI100Resource();
            for (Core::SegmentRsrcIter segItr(vi100Rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr); 
                reg.write(FCM_CSR, FCM_CSR_CAL_BYPASS_WE /*| (0 << FCM_CSR_CAL_BYPASS_OFFSET)*/);
            }
        }

        int VI100ConfigSupport::getSlotNumChannels(Core::ResourceItem const& rsrcItem) {
            if (rsrcItem.getRsrcNum() == -1) return INVALID;
            int numChannels = (rsrcItem.getInstrument().getResourceItemList().size() - 1) / PHX_VI100::NUM_RESOURCES_PER_CHANNEL;
#ifdef SELF_TESTING
            assert(numChannels == PHX_VI100::MAX_CHANNELS_PER_BOARD_16 || numChannels == PHX_VI100::MAX_CHANNELS_PER_BOARD_32);
#endif
            return numChannels;
        }

        int VI100ConfigSupport::getRelChannelIdByCal(Core::ResourceItem const& rsrcItem)
        {
            if (rsrcItem.getRsrcNum() == -1) return INVALID;
            const int instrRelId = rsrcItem.getInstrRelativeId();
            return instrRelId2RelChannelId(instrRelId);
        }

        int VI100ConfigSupport::getRelChannelId(const int instrRelId)
        {
            if (instrRelId < 0) return INVALID;
            return instrRelId2RelChannelId(instrRelId);
        }

        Core::ResourceItem const &VI100ConfigSupport::getChannelFirstRsrcItemByCal(Core::ResourceItem const &rsrcItem)
        {
            if (rsrcItem.getRsrcNum() == -1) return rsrcItem;
            const int instrRelId = rsrcItem.getInstrRelativeId();
            static_assert((0xFFFFFFFF & ~1) == 0xFFFFFFFE, "clear the 0th bit");
            const int ndx = instrRelId2ListNdx(instrRelId & ~1);
            if (ndx == INVALID) return rsrcItem;
            return *(rsrcItem.getInstrument().getResourceItemList()[ndx]);
        }

        Core::ResourceItem const &VI100ConfigSupport::getChannelOffsetRsrcItemByCal(Core::ResourceItem const &rsrcItem, int chnOffset)
        {
            if (chnOffset == 0) return rsrcItem;

            if (rsrcItem.getRsrcNum() == -1) return rsrcItem;
            const int instrRelId   = rsrcItem.getInstrRelativeId();
            const int relChannelId = instrRelId2RelChannelId(instrRelId);
            const int numChannels  = getSlotNumChannels(rsrcItem);
            const int targetRelChannelId = relChannelId + chnOffset;
            if (targetRelChannelId < 1 || targetRelChannelId > numChannels) return rsrcItem;
            const int targetInstrRelId = instrRelId + chnOffset * PHX_VI100::NUM_RESOURCES_PER_CHANNEL;
            const int ndx = instrRelId2ListNdx(targetInstrRelId);
            if (ndx == INVALID) return rsrcItem;
            return *(rsrcItem.getInstrument().getResourceItemList()[ndx]);
        }

        bool VI100ConfigSupport::getAllRsrcNumsOfSameChannel (Core::ResourceItem const& rsrcItem, int (&rsrcNums)[PHX_VI100::NUM_RESOURCES_PER_CHANNEL])
        {
            if (rsrcItem.getRsrcNum() == -1) return false;
            const int instrRelId = rsrcItem.getInstrRelativeId();
            static_assert((0xFFFFFFFF & ~1) == 0xFFFFFFFE, "clear the 0th bit");
            const int ndx = instrRelId2ListNdx(instrRelId & ~1);
            if (ndx == INVALID) return false;
            int base = rsrcItem.getInstrument().getBaseRsrc();
            rsrcNums[0] = base + rsrcItem.getInstrument().getResourceItemList()[ndx]->getInstrRelativeId();
            rsrcNums[1] = base + rsrcItem.getInstrument().getResourceItemList()[ndx+1]->getInstrRelativeId();
            return true;
        }

        bool VI100ConfigSupport::getAllRsrcNumsOfSameChannel(Core::ResourceItem const& rsrcItem, int chnOffset, int (&rsrcNums)[PHX_VI100::NUM_RESOURCES_PER_CHANNEL]) 
        {
            if (chnOffset == 0) return getAllRsrcNumsOfSameChannel(rsrcItem, rsrcNums);

            if (rsrcItem.getRsrcNum() == -1) return false;
            const int instrRelId   = rsrcItem.getInstrRelativeId();
            const int relChannelId = instrRelId2RelChannelId(instrRelId);
            const int numChannels  = getSlotNumChannels(rsrcItem);
            const int targetRelChannelId = relChannelId + chnOffset;
            if (targetRelChannelId < 1 || targetRelChannelId > numChannels) return false;
            const int targetInstrRelId = instrRelId + chnOffset * PHX_VI100::NUM_RESOURCES_PER_CHANNEL;
            static_assert((0xFFFFFFFF & ~1) == 0xFFFFFFFE, "clear the 0th bit");
            const int ndx = instrRelId2ListNdx(targetInstrRelId & ~1);
            if (ndx == INVALID) return false;
            int base = rsrcItem.getInstrument().getBaseRsrc();
            rsrcNums[0] = base + rsrcItem.getInstrument().getResourceItemList()[ndx]->getInstrRelativeId();
            rsrcNums[1] = base + rsrcItem.getInstrument().getResourceItemList()[ndx+1]->getInstrRelativeId();
            return true;
        }

        VI100ConfigSupport::PORT VI100ConfigSupport::getPort(Core::ResourceItem const& rsrcItem) 
        {
            if (rsrcItem.getRsrcNum() == -1) return PORT::NO_MATRIX_PATH;
            const int instrRelId = rsrcItem.getInstrRelativeId();
            return (instrRelId & 1) ? PORT::MATRIX_PATH_B_HF : PORT::MATRIX_PATH_A_HF;
        }

        Core::ResourceItem const &VI100ConfigSupport::getChannelPortRsrcItem(Core::ResourceItem const &rsrcItem, PORT port)
        {
            if (rsrcItem.getRsrcNum() == -1) return rsrcItem;
            if (port != PORT::MATRIX_PATH_B_HF && port != PORT::MATRIX_PATH_A_HF) return rsrcItem;
            const int instrRelId = rsrcItem.getInstrRelativeId();
            static_assert((0xFFFFFFFF & ~1) == 0xFFFFFFFE, "clear the 0th bit");
            const int offset = (port == PORT::MATRIX_PATH_B_HF) ? 1 : 0 ;
            const int ndx = instrRelId2ListNdx((instrRelId & ~1) + offset);
            if (ndx == INVALID) return rsrcItem;
            return *(rsrcItem.getInstrument().getResourceItemList()[ndx]);
        }

        bool VI100ConfigSupport::hasMezzanineBoard(int slotId)
        {
            using namespace LTXC::Core;
            using namespace LTXC::PHX_VI100::SEG1::CPIN;
            Core::HWContext &hwc(HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
            const unsigned seg1 = 1;
            if (instr) {
                if (instr->getId().partNum() != PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) {
                    return false; // not VI100_32
                }
                Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
                reg.setRegisterBus(regBus);

                unsigned regVal (reg.read(GPIO));
                if (regVal & GPIO_GPIO1_RX) {       // GPIO_GPIO1_RX should be 0, otherwise reset to 0 and read again
                    reg.write(GPIO, GPIO_GPIO1_WE); // write 0 to GPIO_GPIO1_RX and GPIO_GPIO1_WDAT
                    regVal = reg.read(GPIO);        // read GPIO again
                }

                if (regVal & GPIO_GPIO1_RDAT)       // 0: mezzanine exist, 1: missing mezzanine
                    return false;
                else
                    return true;
            }
            else
                return false;
        }

        BoardType VI100ConfigSupport::getBoardTypeBySlotId(int slotId)
        {
            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotId));
            if (instr) {
                int variationId = std::stoul (instr->getId().variationId(), nullptr, 0);
                if (instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16) {
                    if (variationId >= PHX_VI100::MINIMUM_NEW_VI100_16_VARIATION_ID)
                        return BoardType::VI100_16_BOARD;
                }
                else if (instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) {
                    if (variationId >= PHX_VI100::MINIMUM_NEW_VI100_32_VARIATION_ID)
                        return BoardType::VI100_32_BOARD;
                }
            }

            return BoardType::UNKNOWN;
        }
    } //end of namespace VI100_SUP_LIB
} //end of namespace LTXC
