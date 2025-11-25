#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/Resource.h"
#include "dev/PinSupport.h"
#include "config/phx_fpvi/FPVI_MatrixDefines.h"
#include "BasicTable.h"

// #define SELF_TESTING

namespace LTXC {
  namespace FPVI_LIB {
    enum {
      Invalid = -1,
    };

    void BasicTableInfo::Initialize(const Core::Resource& allFpviRsrcs) {
      const Cosmos::BitMask& rsrcMask = allFpviRsrcs.constructMask(false);

      //update the maxYYYs
      maxUniqNdx = rsrcMask.numBits() - 1;  //0-based index
      maxRsrcNum = rsrcMask.last();
      maxInstance = [&allFpviRsrcs]() -> int {
        int v = 0;
        for (Core::RsrcItemIter rItr(allFpviRsrcs); !rItr.atEnd(); ++rItr) {
          const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rItr->getFirstResourceItem());
          int instance(pinSRec.GetInstance());
          v = std::max(instance, v);
        }
        return v;
      }();
      maxSlotNum = [&allFpviRsrcs, this]() -> int {
        int v = 0;
        for (LTXC::Core::SlotRsrcIter slotItr(allFpviRsrcs); !slotItr.atEnd(); ++slotItr) {
          int slotId = slotItr.getSlotId();
          v = std::max(slotId, v);
        }
        return v;
      }();

      //fill-in allSlotId, and slotId2Ndx arrays
      allSlotId.clear();
      slotId2Ndx = std::vector<int>(maxSlotNum + 1, Invalid);
      for (LTXC::Core::SlotRsrcIter slotItr(allFpviRsrcs); !slotItr.atEnd(); ++slotItr) {
        int slotId = slotItr.getSlotId();
        allSlotId.push_back(slotId);
        slotId2Ndx[slotId] = allSlotId.size() - 1; //last index
      }

      //resize tableXXXs to the correct length
      //constexpr int maxNumRsrcsPerBoard = LTXC::FPVI::MAX_CHANNELS_PER_BOARD_32 * LTXC::FPVI::NUM_RESOURCES_PER_CHANNEL;
      R2N = std::vector<int>(maxRsrcNum + 1, Invalid);
      N2R = N2I = N2C = std::vector<int>(maxUniqNdx  + 1, Invalid);
      I2N = std::vector<int>(maxInstance + 1, Invalid);
      C2N = std::vector<int>((maxSlotNum + 1) * LTXC::PHX_FPVI::NUM_CHANNELS_PER_BOARD_FPVI, Invalid);
      N2RsrcItemPtr = std::vector<const Core::ResourceItem*>(maxUniqNdx + 1, nullptr);

      // debug
      // printf("@@:maxInstance: %d\n", maxInstance );
      // printf("@@:maxRsrcNum : %d\n", maxRsrcNum  );
      // printf("@@:maxUniqNdx : %d\n", maxUniqNdx  );
      // printf("@@:maxSlotNum : %d\n", maxSlotNum  );

      //update the content of tableXXXs
      int uniqNdx = 0;
      std::set<int> usedAbsChnId;
#ifdef SELF_TESTING
      int priorRsrcNum = Invalid;
      std::cout << "enable BasicTableInfo SELF_TESTING" << std::endl;
#endif
      auto assign = [] (std::vector<int> &values, unsigned idx, int val, const std::string &msg) {
        if (idx < values.size()) {
          values[idx]  = val;
        }
#ifdef SELF_TESTING
        else {
          std::cout << "[BasicTableInfo: SELF_TESTING failed] " << msg << idx << "\n";
        }
#endif
      };

      for (Core::RsrcItemIter rItr(allFpviRsrcs); !rItr.atEnd(); ++rItr, ++uniqNdx) {
        const Core::ResourceItem& rsrcItem = rItr.getResourceItem();
        const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rsrcItem);
        const int instance(pinSRec.GetInstance());
        const int rsrcNum = rItr.getResourceItem().getRsrcNum();
        const int relChnId = LTXC::PHX_FPVI::FPVI_MatrixDefines::calcChanId(rsrcItem.getInstrRelativeId());
        const int absChnId = LTXC::PHX_FPVI::NUM_CHANNELS_PER_BOARD_FPVI * rItr.getSlotId() + relChnId;

        // all resource relative hash values must be valid for mapping
        // matrix resource has instance = -1 and not be included into consideration
        if (instance < 0 || rsrcNum < 0 || relChnId < 0 || absChnId < 0) {
          continue;
        }

        assign(R2N, rsrcNum , uniqNdx , "invalid rsrcNum" );
        assign(N2R, uniqNdx , rsrcNum , "invalid uniqNdx" );
        assign(N2I, uniqNdx , instance, "invalid uniqNdx" );
        assign(I2N, instance, uniqNdx , "invalid instance");
        assign(N2C, uniqNdx , absChnId, "invalid uniqNdx" );

        if (usedAbsChnId.insert(absChnId).second == true) {
          assign(C2N, absChnId, uniqNdx, "invalid absChnId");
        }

        if (uniqNdx < static_cast<int>(N2RsrcItemPtr.size())) {
          N2RsrcItemPtr[uniqNdx]  = &rsrcItem;
        }
#ifdef SELF_TESTING
        else {
          std::cout << "[BasicTableInfo: SELF_TESTING failed] invalid uniqNdx," << uniqNdx << "\n";
        }
#endif

#ifdef SELF_TESTING
        if (priorRsrcNum != Invalid && priorRsrcNum >= rsrcNum) {
          std::cout << "[BasicTableInfo: SELF_TESTING failed] rsrcNum should grow in rsrcItemIter...\n";
        }
        priorRsrcNum = rsrcNum;

        if (relChnId < 0 || relChnId > 8) {
          std::cout << "[BasicTableInfo: SELF_TESTING failed] incorrect relChnId: " << relChnId << "\n";
        }
#endif
      }

      //resize the external tables
      const unsigned numChannelResources(LTXC::PHX_FPVI::NUM_RESOURCES_PER_CHANNEL_FPVI);
      for (auto v: instanceInitHelpers)
        v->Resize(maxInstance + 1);
      for (auto v: rsrcNumInitHelpers)
        v->Resize(maxUniqNdx + 1);
      for (auto v: absChIdInitHelpers)
        v->Resize((maxUniqNdx + numChannelResources - 1) / numChannelResources);

      //init the external tables
      for (Core::RsrcItemIter rItr(allFpviRsrcs); !rItr.atEnd(); ++rItr, ++uniqNdx) {
        const Core::ResourceItem& rsrcItem = rItr.getResourceItem();
        const utl_PinSRec &pinSRec = utl_PinSRec::Lookup(rsrcItem);

        for (auto v: instanceInitHelpers)
          v->InitElem(pinSRec);
        for (auto v: rsrcNumInitHelpers)
          v->InitElem(rsrcItem);
        for (auto v: absChIdInitHelpers)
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
  } // FPVI_LIB
} // LTXC
