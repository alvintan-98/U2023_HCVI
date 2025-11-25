#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/Resource.h"
#include "dev/PinSupport.h"
#include "vi100BasicTable.h"
#include "vi100ConfigSupport.h"

//#define SELF_TESTING

namespace LTXC {
    namespace VI100_SUP_LIB {

        void BasicTableInfo::Initialize(const Core::Resource& allVi100Rsrcs) {
            const Cosmos::BitMask& rsrcMask = allVi100Rsrcs.constructMask(false);

            //update the maxYYYs
            maxUniqNdx = rsrcMask.numBits() - 1;  //0-based index
            maxRsrcNum = rsrcMask.last();
            maxInstance = [&allVi100Rsrcs]() -> int {
                int v = 0;
                for (Core::RsrcItemIter rItr(allVi100Rsrcs); !rItr.atEnd(); ++rItr) {
                    const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rItr->getFirstResourceItem());
                    int instance(pinSRec.GetInstance());
                    v = std::max(instance, v);
                }
                return v;
            }();
            maxSlotNum = [&allVi100Rsrcs, this]() -> int {
                int v = 0;
                for (LTXC::Core::SlotRsrcIter slotItr(allVi100Rsrcs); !slotItr.atEnd(); ++slotItr) {
                    int slotId = slotItr.getSlotId();
                    v = std::max(slotId, v);
                }
                return v;
            }();
            maxSegUid = [&allVi100Rsrcs, this]() -> int {
                int v = 0;
                for (LTXC::Core::SegmentRsrcIter segItr(allVi100Rsrcs); !segItr.atEnd(); ++segItr) {
                    int segUid = segItr.getRegisterBus().getUid();
                    v = std::max(segUid, v);
                }
                return v;
            }();

            maxAbsChannelId = maxSlotNum * LTXC::PHX_VI100::MAX_CHANNELS_PER_BOARD_32;
            maxAbsBankId    = maxAbsChannelId / LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK;
            maxAbsSegId     = maxAbsChannelId / LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT;

            //fill-in allSegUid, allSlotId, segUid2Ndx, and slotId2Ndx arrays
            allSlotId.clear();
            allSegUid.clear();
            slotId2Ndx = std::vector<int>(maxSlotNum + 1, -1);
            segUid2Ndx = std::vector<int>(maxSegUid + 1, -1);
            for (LTXC::Core::SlotRsrcIter slotItr(allVi100Rsrcs); !slotItr.atEnd(); ++slotItr) {
                int slotId = slotItr.getSlotId();
                allSlotId.push_back(slotId);
                slotId2Ndx[slotId] = allSlotId.size() - 1; //last index
                for (LTXC::Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr) {
                    int segUid = segItr.getRegisterBus().getUid();
                    allSegUid.push_back(segUid);
                    segUid2Ndx[segUid] = allSegUid.size() - 1; //last index
                }
            }

            //resize tableXXXs to the correct length
            //constexpr int maxNumRsrcsPerBoard = LTXC::PHX_VI100::MAX_CHANNELS_PER_BOARD_32 * LTXC::PHX_VI100::NUM_RESOURCES_PER_CHANNEL;
            R2N = std::vector<int>(maxRsrcNum  + 1, -1);
            N2R = N2I = N2C = std::vector<int>(maxUniqNdx  + 1, -1);
            I2N = std::vector<int>(maxInstance + 1, -1);
            C2N = std::vector<int>((maxSlotNum  + 1) * LTXC::PHX_VI100::MAX_CHANNELS_PER_BOARD_32, -1);
            N2RsrcItemPtr = std::vector<const Core::ResourceItem*>(maxUniqNdx + 1, nullptr);

            // printf("@@:maxInstance: %d\n", maxInstance );
            // printf("@@:maxRsrcNum : %d\n", maxRsrcNum  );
            // printf("@@:maxUniqNdx : %d\n", maxUniqNdx  );
            // printf("@@:maxSlotNum : %d\n", maxSlotNum  );
            // printf("@@:maxSegUid  : %d\n", maxSegUid   );

            //update the content of tableXXXs
            int uniqNdx = 0;
            std::set<int> usedAbsChnId;
#ifdef SELF_TESTING
            int priorRsrcNum = -1;
            std::cout << "enable BasicTableInfo SELF_TESTING" << std::endl;
#endif
            for(Core::RsrcItemIter rItr(allVi100Rsrcs); !rItr.atEnd(); ++rItr, ++uniqNdx) {
                const Core::ResourceItem& rsrcItem = rItr.getResourceItem();
                const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rsrcItem);
                const int instance(pinSRec.GetInstance());
                const int rsrcNum = rItr.getResourceItem().getRsrcNum();
                const int relChnId = VI100ConfigSupport::getRelChannelIdByCal(rsrcItem) - 1;
                const int absChnId = LTXC::PHX_VI100::MAX_CHANNELS_PER_BOARD_32 * rItr.getSlotId() + relChnId;

                R2N[rsrcNum]  = uniqNdx;
                N2R[uniqNdx]  = rsrcNum;
                N2I[uniqNdx]  = instance;
                I2N[instance] = uniqNdx;
                N2C[uniqNdx]  = absChnId;
                if (usedAbsChnId.insert(absChnId).second == true) {
                    C2N[absChnId] = uniqNdx; //portA
#ifdef SELF_TESTING
                    if (rsrcNum % 2)
                        std::cout << "[BasicTableInfo: SELF_TESTING failed]rsrcNum of PortA is not even..." << std::endl;
#endif
                }
                N2RsrcItemPtr[uniqNdx] = &rsrcItem;

#ifdef SELF_TESTING
                if (priorRsrcNum != -1 && priorRsrcNum >= rsrcNum)
                    std::cout << "[BasicTableInfo: SELF_TESTING failed]rsrcNum should grow in rsrcItemIter..." << std::endl;
                priorRsrcNum = rsrcNum;

                if (relChnId < 0 || relChnId > 31) 
                    std::cout << "[[BasicTableInfo: SELF_TESTING failed]]incorrect relChnId: " << relChnId << std::endl;
#endif
            }

            //resize the external tables
            for (auto v: externalInstanceTables)
                v->Resize(maxInstance + 1);
            for (auto v: externalRsrcNumTables)
                v->Resize(maxUniqNdx + 1);
            for (auto v: externalAbsChnIdTables)
                v->Resize((maxUniqNdx + 1)/2);  //portA and portB are same channel
            for (auto v: externalAbsBankIdTables)
                v->Resize((maxUniqNdx + 1)/(2 * 4)); //4 channels are same segment
            for (auto v: externalSegUidTables)
                v->Resize(allSegUid.size());
            
            //init the external tables
            for(Core::RsrcItemIter rItr(allVi100Rsrcs); !rItr.atEnd(); ++rItr, ++uniqNdx) {
                const Core::ResourceItem& rsrcItem = rItr.getResourceItem();
                const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rsrcItem);

                for (auto v: externalInstanceTables)
                    v->InitElem(pinSRec);
                for (auto v: externalRsrcNumTables)
                    v->InitElem(rsrcItem);
                for (auto v: externalAbsChnIdTables)
                    v->InitElem(rsrcItem);
                for (auto v: externalAbsBankIdTables)
                    v->InitElem(rsrcItem);
                //the elements of externalSegUidTables have no InitElem()
            }

            m_bInit = true;
        }

        //testing
        // class XXX1: public RsrcNumTable<Core::Resource> {
        // protected:
        //     void InitElem(const Core::ResourceItem& rsrcItem) override {
        //         operator[](rsrcItem) = rsrcItem;
        //     }
        // } rsrcTable;

        // class XXX2: InstanceTable<const Core::ResourceItem *> {
        //     void InitElem(const utl_PinSRec &utlPin) override {
        //         operator[](utlPin.GetInstance()) = &utlPin.GetTesterBusResourceItem();
        //     }
        // } rsrcItemTable;

    } //end of  namespace VI100_SUP_LIB 
} //end of namespace LTXC
