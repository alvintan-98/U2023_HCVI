/*************************************************************************\
* (c) Copyright 2017-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////
// MATRIX driver for VI1 on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include "UnisonDriver.h"
#include "vi1_mtx.h"
#include "target_name.h"   // SPR 134936 -- this is in the $CUSTOMER_DIR/include
#include "utl_PinML.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/ResourceMemory.h"
#include "testerbus/resource/SiteHelper.h"
#include "config/phx_vi1/VI1Globals.h"
#include "config/phx_vi1/VI1_MatrixDefines.h"
#include "XDB/Phoenix/derived/registers/PHX_VI1.h"

//#define DEBUG_VI1_MTX
//#define DEBUG_VI1_MTX_RELAY_STATE

using namespace LTXC;

class VI1_MTX_PR_GET_PIN_GROUP;

VI1_MTX_PR_GET_PIN_GROUP *g_pVI1PRGetPinGroup(NULL);

void _myatoi( const char *a_buf, unsigned int &a_val )
{
  a_val = 0;
  unsigned int cnt = 0;
  while ( a_buf[cnt] ) {
    a_val *= 10;
    a_val += a_buf[cnt] - '0';
    ++cnt;
  }
}

namespace {
//******************************************************************
//* Local private namespace for our driver properties.

  char const DRIVER_NAME[] = "vi1_mtx";

  typedef std::map <int, unsigned> DmaRsltMap;

  // isGanged() relies on the fact that VI1_PIN_TYPE_INTERPRETER calls UTL_UpdatePinMap() to overwrite pinsrec internal with gang channels
  // notice that at this time UTL_UpdatePinMap() does not update pinsrec tbrsrcitem (still points to master rsrcitem)
  bool isGanged(utl_PinSRec const &psrec) {
    return psrec.GetBoardChannel() >= Phoenix::VI1_MatrixDefines::ChanSize;
  }

  // Classes used to create the MATRIX GDT panels and enumerations.
  class VI1_MTX_GDT_Instrument : public MATRIX_GDT_Instrument {
  public:
    VI1_MTX_GDT_Instrument(int hwtype) : MATRIX_GDT_Instrument(hwtype)
    {
#ifdef DEBUG_VI1_MTX
      std::cout << "\n *****     Created VI1_MTX_GDT_Instrument : hardware type " << hwtype << std::endl;
#endif
    }
    ~VI1_MTX_GDT_Instrument() {}

    void InitializeSpecific();
  };

  // Pin/Cache indexer for the VI1x instrument.
  //  This has multiple dut connections for every instrument channel.
  //  Beware - indexer is not safe to use with serializer. Use _MUX_ properties if a serializer needs to be used.
  class VI1PinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
    const Core::InstrumentTypeInfo *_typeInfo;
  public:
     VI1PinIndexer() : _typeInfo(NULL) {}
    ~VI1PinIndexer() {}

    static int ItemsPerInstr() {
      return Phoenix::VI1_MatrixDefines::ChanSize;
    }

    int GetPinInstance(const utl_PinSRec &ps) const {
      // const Core::ResourceItem &rItem(ps.GetTesterBusResourceItem());
      // int instance(Phoenix::HVVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
      // instance += (rItem.getInstrInfo().getInstanceIndex() * ItemsPerInstr()) + 1;
      // return instance;
      return ( ps.GetInstance() / Phoenix::VI1_MatrixDefines::PortSize );
    }

    int GetNumInstances(int numInstances) const {
      if (_typeInfo) {
        int num(_typeInfo->getInstrumentList().size() * ItemsPerInstr());
        return num;  // Num Cache items is NumBoards * ItemsPerInstrument.
      }
      return numInstances;
    }

    void SetTypeInfo(const Core::InstrumentTypeInfo &tInfo) {
      _typeInfo = &tInfo;
    }

  private: // Disallow copies of any kind;
    VI1PinIndexer(const VI1PinIndexer&) = delete;
    VI1PinIndexer &operator=(const VI1PinIndexer&) = delete;
  };
  VI1PinIndexer  vi1x_indexer;
  const UTL_PROPERTY_PINBASE_INDEXER *vi1Indexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

  //******************************************
  void openMatrixHwRlys(const Core::SitelessHwResource &mtxRsrcs)
  {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::SitelessHwResource allForceRsrcs(Core::Resource("VI1_MtxHw_HF")); // all force resources.
    Core::SitelessHwResource nsRsrc;
    Core::SitelessHwResource tmpRsrc;
    for (Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
#ifdef DEBUG_VI1_MTX
      const Core::InstrumentInfo &iInfo(segItr.getInstrInfo());
      std::cout << " Initializing HW VI1 MATRIX Slot: " << segItr.getSlotId() << " " << iInfo << std::endl;
#endif
      nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
      tmpRsrc = nsRsrc;
      tmpRsrc &= allForceRsrcs; // open force then sense
      reg.setResource(tmpRsrc); // Point to all force relays 
      reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, Phoenix::VI1_MatrixDefines::RelayWEMask); // Open force relays first.
      reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).

      reg.setResource(nsRsrc); // Point to all relays 
      reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, Phoenix::VI1_MatrixDefines::RelayWEMask); // Now open everything.

      // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
      Core::HwStatus::TagPtr tag(reg.getTag(0));
      if (!hwc.isSimMode())
        tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
      hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
    }
  }

  class MatrixPinHelper {
  public:
    MatrixPinHelper() : 
      mtxhfRsrcs(), mtxhsRsrcs(),
      iRelId(-1), mRelId(-1), bsRsrc(0) {
    }
    ~MatrixPinHelper() { }

    // For ganged rsrcs, set isGang to expand mtxRsrcs with slave rsrcs,
    // otherwise mtxRsrcs are not expanded (usefull to readback master rsrc registers only
    void setRItem(const Core::ResourceItem &rItm, bool isGang = false) {
      Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
      iRelId = rItm.getInstrRelativeId();
      bsRsrc = rItm.getInstrInfo().getBaseRsrc();
      mRelId = Phoenix::VI1_MatrixDefines::calcMatrixId(iRelId);
      int const mtxId(mRelId + bsRsrc);
      mtxhfRsrcs = rMgr.getResourceItem(mtxId);
      mtxhsRsrcs = rMgr.getResourceItem(Phoenix::VI1_MatrixDefines::HSRsrcOffs + mtxId);
      if (isGang) { //expand gang rsrcs (accum slave rsrcs)
        int const mtxIdSlave(mtxId + 1);
        mtxhfRsrcs |= rMgr.getResourceItem(mtxIdSlave);
        mtxhsRsrcs |= rMgr.getResourceItem(mtxIdSlave + Phoenix::VI1_MatrixDefines::HSRsrcOffs);
      }
//std::cout<<"setRItem("<<rItm<<", "<<isGang<<") mtxhf="<<mtxhfRsrcs<<", mtxhs="<<mtxhsRsrcs<<std::endl;
    }

    Core::Resource const &mtxhfRsrc() const { return mtxhfRsrcs; } // master & slave
    Core::Resource const &mtxhsRsrc() const { return mtxhsRsrcs; } // master & slave

    // master & slave data are always in sync, thanks to static only gang support, thus only need one rlyData
    int rlyData() const { return Phoenix::VI1_MatrixDefines::calcRlyData(iRelId); }
    int mtxRelIdMaster() const { return mRelId; } // master only
    int baseRsrc() const { return bsRsrc; } // master & slave have identical baseRsrc
  
  private:
    Core::SitelessHwResource mtxhfRsrcs; // hf mtxRsrcs
    Core::SitelessHwResource mtxhsRsrcs; // hs mtxRsrcs
    int iRelId, mRelId, bsRsrc;

    // Disallow copies of any kind;
    MatrixPinHelper(const MatrixPinHelper&) = delete;
    MatrixPinHelper &operator=(const MatrixPinHelper&) = delete;
  };

  // Properties that perform a read need the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS until the method can be re-implemented to avoid
  // performing the read so that bus sequences will not be precluded from using the property with VI1 resources. Methods that depend
  // on Status Poller reads are allowed to be used in bus sequences.

  // criteria for a property to be UTL_PROPERTY_THREAD_SAFE:
  //  - default is not thread safe
  //  - thread safe only for properties that modify hardware with (potentially) at least 2 register accesses
  // Thus not thread safe for noop props, sw only props (cache only...), one reg access props

#if 0
// UTL_PROPERTY_THREAD_SAFE can not be used for properties that use indexer until SPR 155663 is fixed.
// UTL_PROPERTY_THREAD_SAFE can not be used for properties that use UTL_SERIALIZER until the root cause of SPR 166884 is fixed.
#define USE_THREAD_SAFE  UTL_PROPERTY_THREAD_SAFE
#else
#define USE_THREAD_SAFE  UTL_PROPERTY_NORMAL
#endif

  /*************************************************************************/
  /* VI1_MATRIX_PR_STATE BEGIN                                             */
  /*************************************************************************/
  class VI1_MATRIX_PR_STATE : public UTL_PROPERTY_ENUM_PM1D<UTL::MATRIX_PATH> {
  public:
    VI1_MATRIX_PR_STATE ( int maxResourcesPerBucket ) :
      UTL_PROPERTY_ENUM_PM1D<UTL::MATRIX_PATH> (
        MATRIX_PR_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE),
        maxResourcesPerBucket, NO_MATRIX_PATH, *vi1Indexer)
    {
      AddConstraint(MATRIX_PATH_A_HF);      //         1 - 0
      AddConstraint(MATRIX_PATH_B_HF);      //         2 - 1
      AddConstraint(MATRIX_PATH_C_HF);      //         4 - 2
      AddConstraint(MATRIX_PATH_D_HF);      //         8 - 3
      AddConstraint(MATRIX_PATH_ALTA_HF);   //        16 - 4

      AddConstraint(MATRIX_PATH_A_HS);      //      4096 - 12
      AddConstraint(MATRIX_PATH_B_HS);      //      8192 - 13
      AddConstraint(MATRIX_PATH_C_HS);      //     16384 - 14
      AddConstraint(MATRIX_PATH_D_HS);      //     32768 - 15
      AddConstraint(MATRIX_PATH_ALTA_HS);   //     65536 - 16
    }

    enum {
      HS_Shift = 12
    };
  } *VI1MTXPRRelayState;

  /*************************************************************************/
  /* VI1_MTX_PR_PATH_CONNECT BEGIN                                         */
  /*************************************************************************/
  class VI1_MTX_PR_PATH_CONNECT : public UTL_PROPERTY_STRUCT_PINML {
  public:
    VI1_MTX_PR_PATH_CONNECT () :
      UTL_PROPERTY_STRUCT_PINML (
        MATRIX_PR_PATH_CONNECT, 
        //*************************************************************************
        //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
        //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
       static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE)) {
    } 

    void Write (const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value) {
      // get reference to struct
      UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value);

      // convert path from M1D to S
      bool doOverlay = (st.State[*(ActiveSites.Begin())][0] == CONNECT_ON);

      bool progHF(true); // Default to tracking mode.
      bool progHS(true);
      enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];
      UTL_ErrorValueList errors;

      switch (cmode) {
      case MATRIX_MODE_FORCE_ONLY:   progHF=true;  progHS=false;  break;
      case MATRIX_MODE_SENSE_ONLY:   progHF=false; progHS=true;   break;
      case MATRIX_MODE_LOSENSE_ONLY: {
          utl_IPinMLIter piter(pins.Begin());
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MATRIX_MODE_LOSENSE_ONLY not supported",
                        *piter, errors, __FILE__, __LINE__);
          return;
        }
      default: break;
      }

      utl_IPinML othrPins(UTL_GetInternalPinML(st.Pins));
      othrPins.DisableInvalidPins();
      othrPins.SetFilter(utl_HWAttr(VI1_MTX_DRIVER::GetHardwareType()));
      if ((othrPins.GetNumPins()  != pins.GetNumPins()) ||  
          (othrPins.GetNumSites() != pins.GetNumSites())) {
        std::ostringstream detail;
        detail << "NumSites/Pins: 1st PinML= " << pins.GetNumSites() << "/" <<pins.GetNumPins()
               << ", 2nd PinML= " << othrPins.GetNumSites() << "/" << othrPins.GetNumPins();
        UTL_ReportError (UTL_ERR_INVALID_SETUP, "Matrix connection mismatch in PinML dimensions.",
                         NO_SITES, StringS(detail.str().c_str()), __FILE__, __LINE__);
        return;
      }

#ifdef DEBUG_VI1_MTX
      std::cout << "VI1_MTX_PR_PATH_CONNECT " << (doOverlay ? "Overlay" : "") << ", mode= " << cmode << std::endl;
#endif
      Core::ResourceManager &rMgr(Core::ResourceManager::Reference());

      // Calculate SmartMatrix program table.
      MatrixPinHelper pinA, pinB;
      Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteLess), PinSRec iter handles selected site(s).
      Core::SitelessHwResource snsRsrcs; // Sense relays
      Core::SitelessHwResource tmpRsrc;
      typedef Core::SitelessResourceMemory<int> MatrixRelayData;
      MatrixRelayData mtxRelayData; // Organize data by unique values.
      for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
        utl_PinSRec othrPin(othrPins.GetPinRec(piter->GetSite(), piter->GetPinIndex()));
        bool const isGang(isGanged(*piter));
        pinA.setRItem(piter->GetTesterBusResourceItem(), isGang);
        pinB.setRItem(othrPin.GetTesterBusResourceItem(), isGanged(othrPin));
        if (pinA.mtxhfRsrc() != pinB.mtxhfRsrc()) { // Not same Matrix Node, connection is not possible.
          const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(othrPin.GetResource()));
          std::ostringstream detail;
          detail << "Paired Pin: " << othrPin.GetPinName() << ", Site: " << othrPin.GetSite();
          if (rsrcName != 0) detail << ", Resource: " << rsrcName;
          UTL_ReportError (UTL_ERR_INVALID_SETUP, "Incompatible SmartMatrix pin-pair.",
                            *piter, StringS(detail.str().c_str()), __FILE__, __LINE__);
          return;
        }

        if (!doOverlay && mtxRsrcs.hasIntersect(pinA.mtxhfRsrc())) { // Duplicate pin assignment error.
          int aRelId(Phoenix::VI1_MatrixDefines::calcInstrRelId(pinA.mtxRelIdMaster(),
                     mtxRelayData.find(pinA.mtxhfRsrc()).data()));
          const Core::ResourceItem &aRItem(rMgr.getResourceItem(aRelId + pinA.baseRsrc()));
          const utl_PinSRec &assignedPsRec(utl_PinSRec::Lookup(aRItem));
          const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
          std::ostringstream detail;
          detail << "Assigned Pin: " << assignedPsRec.GetPinName() << ", Site: " << assignedPsRec.GetSite();
          if (rsrcName != 0) detail << ", Resource: " << rsrcName;
          UTL_ReportError (UTL_ERR_INVALID_SETUP, "Channel usage error, already assigned to another pin/site.",
                            *piter, StringS(detail.str().c_str()), __FILE__, __LINE__);
          return;
        }

        int rlyData(pinA.rlyData());
        rlyData |= (pinB.rlyData()); // Or in PinB relay control.
        int rlyDataShadow = rlyData;
        rlyDataShadow &= Phoenix::VI1_MatrixDefines::PortMask;

        int instanceA = vi1Indexer->GetPinInstance( *piter );
        unsigned int pin_state = VI1MTXPRRelayState->GetCache (instanceA);

        tmpRsrc = rMgr.getNullResourceItem();
        if (progHS) 
          tmpRsrc |= pinA.mtxhsRsrc();
        snsRsrcs |= tmpRsrc;         // Build up sense rsrcs separately.
        if (progHF) 
          tmpRsrc |= pinA.mtxhfRsrc();

        mtxRelayData.assign(tmpRsrc,rlyData);
        mtxRsrcs |= tmpRsrc; // MtxRsrc is both force / sense.
        // *******
        if (!doOverlay)
          pin_state = NO_MATRIX_PATH; // clear old relay state because that is what no overlay means
        if (progHF)
          pin_state |= rlyDataShadow;
        if (progHS)
          pin_state |= (rlyDataShadow << VI1_MATRIX_PR_STATE::HS_Shift);
#ifdef  DEBUG_VI1_MTX_RELAY_STATE
        printf ( "\t #### VI1_MTX_PR_PATH_CONNECT::Write : instance %3d   pin_state %08X :: rlyData %08X  rlyDataShadow %08X\n", 
                instanceA, pin_state, rlyData, rlyDataShadow );
#endif
        VI1MTXPRRelayState->SetCache (instanceA, pin_state); // update cache
        // *******
      }

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
      // Program path.
      Core::SitelessHwResource nsRsrc;
      Core::Register &reg(hwc.getRegister()); 
      if (!doOverlay) { // If clean path (non overlay) = First, open other force relays.
        for (Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
          nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
          for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
            reg.setResource(valItr.getResource()); // Point to force resources.
            int openOtherRlys(~valItr.data() & Phoenix::VI1_MatrixDefines::RelayWEMask); // OpenData = invert of program control with data = 0.
            reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' force relays.
          }
          reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
        }
        // Now open the sense relays.
        for (Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
          nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
          for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
            reg.setResource(valItr.getResource()); // Point to sense resources.
            int openOtherRlys(~valItr.data() & Phoenix::VI1_MatrixDefines::RelayWEMask); // OpenData = invert of program control with data = 0.
            reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' sense relays.
          }
          reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
        }
      }
      // Close the requested path. Overlay or new path mode. Sense relays first.
      tmpRsrc = mtxRsrcs;
      tmpRsrc -= snsRsrcs; // force rsrcs
      for (Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
        nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
          reg.setResource(valItr.getResource()); // Point to sense resources.
          reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, valItr.data()); // Close sense relays.
        }
        reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
        if (tmpRsrc.empty()) { // In case force only mode, post relayWait here, force loop is empty.
          Core::HwStatus::TagPtr tag(reg.getTag(0));
          if (!hwc.isSimMode())
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
          hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        }
      }
      // Close selected force relays.
      for (Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
        nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
          reg.setResource(valItr.getResource()); // Point to force resources.
          reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, valItr.data()); // Close force relays.
        }
        // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        if (!hwc.isSimMode())
          tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
        hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
      }
    }

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT &value) 
    {
      // get reference to struct
      UTL_MATRIX_PATH_CONNECT_STRUCT &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT &>(value);
      enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];

      UTL_ErrorValueList errors;
      st.State = CONNECT_OFF;

      // Determine matrix nodes that we need to query for data.
      utl_IPinML othrPins(UTL_GetInternalPinML(st.Pins));
      othrPins.DisableInvalidPins();
      othrPins.SetFilter(utl_HWAttr(VI1_MTX_DRIVER::GetHardwareType()));
      if ((othrPins.GetNumPins()  != pins.GetNumPins()) ||
          (othrPins.GetNumSites() != pins.GetNumSites())) {
        std::ostringstream detail;
        detail << "NumSites/Pins: 1st PinML= " << pins.GetNumSites() << "/" << pins.GetNumPins()
               << ", 2nd PinML= " << othrPins.GetNumSites() << "/" << othrPins.GetNumPins();
        UTL_ReportError (UTL_ERR_INVALID_SETUP, "Matrix GetConnectState mismatch in PinML dimensions.",
                NO_SITES, StringS(detail.str().c_str()), __FILE__, __LINE__);
        return;
      }

      // Calculate SmartMatrix nodes that need to be read.
      MatrixPinHelper pinA, pinB;
      Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read (siteless), PinSRec loop handles selected site(s).
      for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
        utl_PinSRec othrPin(othrPins.GetPinRec(piter->GetSite(), piter->GetPinIndex()));
        pinA.setRItem(piter->GetTesterBusResourceItem()); // read master only
        pinB.setRItem(othrPin.GetTesterBusResourceItem()); // read master only
        if (pinA.mtxhfRsrc() == pinB.mtxhfRsrc()) { // Only read if same node, otherwise result is always no-connect.
          switch (cmode) {
          case MATRIX_MODE_LOSENSE_ONLY: {
              UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MATRIX_MODE_LOSENSE_ONLY not supported",
                              *piter, errors, __FILE__, __LINE__);
              return;
            }
          case MATRIX_MODE_SENSE_ONLY:   rdRsrcs |= pinA.mtxhsRsrc();  break;
          default:                       rdRsrcs |= pinA.mtxhfRsrc(); break; // default is Hi-Force.
          }
        }
      }

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
      DmaRsltMap resultMap;
      Core::SitelessHwResource nsRsrc;
      Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
      for (Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
        nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
        for (Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
          dmaBuff.setResource(*rIter);
          dmaBuff.postRead(PHX_VI1x::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
        }
        dmaBuff.doDma();
        dmaBuff.clear();
      }

      // Decode data read for connection Status.
      utl_IPinMLIter piter;
      utl_IRWEnumM1DIter viter(st.State, piter);
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        utl_PinSRec othrPin(othrPins.GetPinRec(piter->GetSite(), piter->GetPinIndex()));
        pinA.setRItem(piter->GetTesterBusResourceItem());
        pinB.setRItem(othrPin.GetTesterBusResourceItem());
        if (pinA.mtxhfRsrc() != pinB.mtxhfRsrc()) {
          *viter = CONNECT_OFF;
        } else {
          unsigned int expData(pinA.rlyData());
          expData |= (pinB.rlyData()); // Or in PinB relay control.
          DmaRsltMap::iterator actItr(resultMap.find(pinA.mtxhfRsrc().getFirstResourceItem().getRsrcNum()));
          if (!hwc.isSimMode()) {
            switch (cmode) {
            case MATRIX_MODE_SENSE_ONLY: actItr = resultMap.find(pinA.mtxhsRsrc().getFirstResourceItem().getRsrcNum()); break;
            default: break;
            }

            if ((actItr != resultMap.end()) && ((((actItr->second & expData) ^ expData) & Phoenix::VI1_MatrixDefines::RelayDataMask) == 0))
              *viter = CONNECT_ON;
            else
              *viter = CONNECT_OFF;
          } else {
            // simulation mode
            const int instanceA = vi1Indexer->GetPinInstance( *piter );
            unsigned int pin_state = VI1MTXPRRelayState->GetCache (instanceA);
            if (cmode == MATRIX_MODE_SENSE_ONLY)
              pin_state >>= VI1_MATRIX_PR_STATE::HS_Shift;

            pin_state &= expData;
            pin_state ^= expData;
            pin_state &= Phoenix::VI1_MatrixDefines::PortMask;

            if (pin_state == 0)
              *viter = CONNECT_ON;
            else
              *viter = CONNECT_OFF;
#ifdef  DEBUG_VI1_MTX_RELAY_STATE
            printf ( "\t #### VI1_MTX_PR_PATH_CONNECT::Read : instance %3d   pin_state %08X :: expData %08X  cmode %08X\n", 
                        instanceA, pin_state, expData, cmode );
#endif
          }
        }
#ifdef DEBUG_VI1_MTX
        std::cout << "VI1_MTX_PR_PATH_CONNECT Read value= " << st.State << ", mode= " << cmode << std::endl;
#endif
      }
    }
  };
  /*************************************************************************/
  /* VI1_MTX_PR_PATH_CONNECT END                                           */
  /*************************************************************************/

  /*************************************************************************/
  /* VI1_MTX_PR_LEAF_OPEN_CLOSE BEGIN                                      */
  /*************************************************************************/
  class VI1_MTX_PR_LEAF_OPEN_CLOSE : public UTL_PROPERTY_STRUCT_PINML {
  public:
    VI1_MTX_PR_LEAF_OPEN_CLOSE () :
      UTL_PROPERTY_STRUCT_PINML (
        MATRIX_PR_LEAF_OPEN_CLOSE , 
        //*************************************************************************
        //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
        //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
        static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE)) {
    } 

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT &value) 
    {
      // get reference to struct
      UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value);

      // convert path from M1D to S
      bool openLeaf = (st.State[*(ActiveSites.Begin())][0] == CONNECT_OFF);

      bool progHF(true); // Default to tracking mode.
      bool progHS(true);
      enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];
      UTL_ErrorValueList errors;

      switch (cmode) {
      case MATRIX_MODE_FORCE_ONLY:   progHF=true;  progHS=false; break;
      case MATRIX_MODE_SENSE_ONLY:   progHF=false; progHS=true;  break;
      case MATRIX_MODE_LOSENSE_ONLY: {
          utl_IPinMLIter piter(pins.Begin());
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MATRIX_MODE_LOSENSE_ONLY not supported",
                          *piter, errors, __FILE__, __LINE__);
          return;
        }
      default: break;
      }

#ifdef DEBUG_VI1_MTX
      std::cout << "VI1_MTX_PR_LEAF_OPEN_CLOSE " << (openLeaf?"Open":"Close") << "leaf, mode= " << cmode << std::endl;
#endif
      Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
      MatrixPinHelper pinA;
      Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteLess), PinSRec iter handles selected site(s).
      Core::SitelessHwResource snsRsrcs; // Sense relays
      Core::SitelessHwResource tmpRsrc;
      typedef Core::SitelessResourceMemory<int> MatrixRelayData;
      MatrixRelayData mtxRelayData; // Organize data by unique values.
      for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
        bool const isGang(isGanged(*piter));
        pinA.setRItem(piter->GetTesterBusResourceItem(), isGang);

        int instanceA = vi1Indexer->GetPinInstance( *piter );
        unsigned int pin_state = VI1MTXPRRelayState->GetCache (instanceA);

        tmpRsrc = rMgr.getNullResourceItem();
        if (progHS) tmpRsrc |= pinA.mtxhsRsrc();
        snsRsrcs |= tmpRsrc;         // Build up sense rsrcs separately.
        if (progHF) tmpRsrc |= pinA.mtxhfRsrc();

        int rlyData(pinA.rlyData());
        int rlyDataShadow = rlyData;
        if (openLeaf) rlyData &= Phoenix::VI1_MatrixDefines::RelayWEMask; // Clear close bits to open
        mtxRelayData.assign(tmpRsrc,rlyData);
        mtxRsrcs |= tmpRsrc;
        // *******
        rlyDataShadow &= Phoenix::VI1_MatrixDefines::RelayDataMask;
        if (progHF) {
          if (!openLeaf)
            pin_state |= rlyDataShadow;  // HF
          else
            pin_state &= ~rlyDataShadow; // disconnect this relay
        }
        if (progHS) {
          if (!openLeaf)
            pin_state |= (rlyDataShadow << VI1_MATRIX_PR_STATE::HS_Shift);  // HS
          else
            pin_state &= ~(rlyDataShadow << VI1_MATRIX_PR_STATE::HS_Shift); // disconnect this relay
        }
#ifdef  DEBUG_VI1_MTX_RELAY_STATE
        printf ( "\t #### VI1_MTX_PR_LEAF_OPEN_CLOSE::Write : instance %3d   pin_state %08X :: rlyData %08X  rlyDataShadow %08X\n", 
                instanceA, pin_state, rlyData, rlyDataShadow );
#endif
        VI1MTXPRRelayState->SetCache (instanceA, pin_state); // update cache
        // *******
      }

      // Program HW.
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
      Core::SitelessHwResource nsRsrc;
      Core::Register &reg(hwc.getRegister()); 
      for (Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
        nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        tmpRsrc = nsRsrc;
        if (openLeaf) tmpRsrc &= snsRsrcs; // Point to sense side (open  sense first).
        else          tmpRsrc -= snsRsrcs; // Point to force side (close force first).
        for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
          reg.setResource(valItr.getResource()); // Point to resources.
          reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, valItr.data()); // Trigger change.
        }
        if (tmpRsrc.any())
          reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
      }
      // Now point to all resources.
      for (Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
        nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
          reg.setResource(valItr.getResource()); // Point to resources.
          reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, valItr.data()); // Trigger change.
        }
        // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        if (!hwc.isSimMode())
          tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
        hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
      }
    }

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT &value) 
    {
      // get reference to struct
      UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT &>(value);
      enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];

      UTL_ErrorValueList errors;
      st.State = CONNECT_OFF;

      // Calculate SmartMatrix nodes that need to be read.
      MatrixPinHelper pinA;
      Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read (siteless), PinSRec loop handles selected site(s).
      for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
        pinA.setRItem(piter->GetTesterBusResourceItem()); // read master only
        switch (cmode) {
        case MATRIX_MODE_LOSENSE_ONLY: {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MATRIX_MODE_LOSENSE_ONLY not supported",
                            *piter, errors, __FILE__, __LINE__);
            return;
          }
        case MATRIX_MODE_SENSE_ONLY:   rdRsrcs |= pinA.mtxhsRsrc(); break;
        default:                       rdRsrcs |= pinA.mtxhfRsrc(); break; // default is Hi-Force.
        }
      }

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
      DmaRsltMap resultMap;
      Core::SitelessHwResource nsRsrc;
      Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
      for (Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
        nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
        for (Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
          dmaBuff.setResource(*rIter);
          dmaBuff.postRead(PHX_VI1x::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
        }
        dmaBuff.doDma();
        dmaBuff.clear();
      }

      // Decode data read for connection Status.
      utl_IPinMLIter piter;
      utl_IRWEnumM1DIter viter(st.State, piter);
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        pinA.setRItem(piter->GetTesterBusResourceItem());
        unsigned int expData(pinA.rlyData());
        DmaRsltMap::iterator actItr(resultMap.find(pinA.mtxhfRsrc().getFirstResourceItem().getRsrcNum()));
        if (!hwc.isSimMode()) {
          switch (cmode) {
          case MATRIX_MODE_SENSE_ONLY:   actItr = resultMap.find(pinA.mtxhsRsrc().getFirstResourceItem().getRsrcNum()); break;
          default: break;
          }

          if ((actItr != resultMap.end()) && ((((actItr->second & expData) ^ expData) & Phoenix::VI1_MatrixDefines::RelayDataMask) == 0))
            *viter = CONNECT_ON;
          else
            *viter = CONNECT_OFF;
        } else {
          // simulation mode
          const int instanceA = vi1Indexer->GetPinInstance( *piter );
          unsigned int pin_state = VI1MTXPRRelayState->GetCache (instanceA);
          if (cmode == MATRIX_MODE_SENSE_ONLY)
            pin_state >>= VI1_MATRIX_PR_STATE::HS_Shift;
          pin_state &= expData;
          pin_state &= Phoenix::VI1_MatrixDefines::PortMask;

          if (pin_state != 0)
            *viter = CONNECT_ON;
          else
            *viter = CONNECT_OFF;
#ifdef  DEBUG_VI1_MTX_RELAY_STATE
          printf ( "\t #### VI1_MTX_PR_LEAF_OPEN_CLOSE::Read : instance %3d   pin_state %08X :: expData %08X  cmode %08X\n", 
                    instanceA, pin_state, expData, cmode );
#endif
        }
      }
#ifdef DEBUG_VI1_MTX
      std::cout << "VI1_MTX_PR_LEAF_GetCONNECT value= " << st.State <<", mode= " << cmode << std::endl;
#endif
    }
  };
  /*************************************************************************/
  /* VI1_MTX_PR_LEAF_OPEN_CLOSE END                                        */
  /*************************************************************************/

  /*************************************************************************/
  /* VI1_MTX_PR_INITIALIZE BEGIN                                           */
  /*************************************************************************/
  class VI1_MTX_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML {
  public:
    VI1_MTX_PR_INITIALIZE ()
      : UTL_PROPERTY_INT_PINML(MATRIX_PR_INITIALIZE, 
			  static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)) {
    }

    void Write (const utl_IPinML& pins, const int& value) 
    {
#ifdef DEBUG_VI1_MTX
      std::cout << "VI1_MTX_PR_INITIALIZE Write value= " << value << std::endl;
#endif
	  if ( UTL_DataSeqManager::getInstance().IsSeqRecording() )
	  {
		  UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "API not supported in bus sequences", UTL_VOID, NO_SITES,
				  "API", /* this->GetName() */ StringS( "Disconnect" ), __FILE__, __LINE__);
		  return;
	  }

      MatrixPinHelper pinA;
      Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs to init (siteless).
      for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
        pinA.setRItem(piter->GetTesterBusResourceItem(), isGanged(*piter));
        mtxRsrcs |= pinA.mtxhfRsrc();
        mtxRsrcs |= pinA.mtxhsRsrc();

        // update the cache
        int instance(vi1Indexer->GetPinInstance(*piter));
        VI1MTXPRRelayState->SetCache(instance, NO_MATRIX_PATH);
      }
      openMatrixHwRlys(mtxRsrcs); // Initialize the referenced resources.
    }
  };
  /*************************************************************************/
  /* VI1_MTX_PR_INITIALIZE END                                             */
  /*************************************************************************/

  /*************************************************************************/
  /* VI1_MTX_PR_RELAYCLOSE                                                 */
  /*************************************************************************/
  class VI1_MTX_PR_RELAYCLOSE : public UTL_PROPERTY_STRUCT_PINML {
  public:
    VI1_MTX_PR_RELAYCLOSE () :
      UTL_PROPERTY_STRUCT_PINML
        (  MATRIX_GDT_PR_RELAYCLOSE ,
           //*************************************************************************
           //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
           //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
           static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)) {
    }

    void Write (const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value)
    {
      const UTL::UTL_MATRIX_RELAY_STATE_STRUCT &strct = (const UTL::UTL_MATRIX_RELAY_STATE_STRUCT&)value;
      if (strct.RelaysId.GetSize(1) != MATRIX_GDT_RELAY_ID_MAX) {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                         "The array size is insufficient to store the MatrixRelay Ids.", 
                         pins.GetPinRec(SITE_1, 0),
                         "Array size",    FloatS(strct.RelaysId.GetSize(1)),
                         "Required size", FloatS(MATRIX_GDT_RELAY_ID_MAX),
                         __FILE__, __LINE__);
        return;
      }    

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
      Core::Register &reg(hwc.getRegister());

      MatrixPinHelper pMapr;
      for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
        const MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);

        // Calculate SmartMatrix program table.
        int hfDat(0), hsDat(0); // Close selected relays.
        if (iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] == MATRIX_GDT_RELAY_ID_A_HF)    
          hfDat |= 0x0101;
        if (iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] == MATRIX_GDT_RELAY_ID_B_HF)    
          hfDat |= 0x0202;
        if (iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] == MATRIX_GDT_RELAY_ID_C_HF)    
          hfDat |= 0x0404;
        if (iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] == MATRIX_GDT_RELAY_ID_D_HF)    
          hfDat |= 0x0808;
        if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] == MATRIX_GDT_RELAY_ID_ALTA_HF) 
          hfDat |= 0x1010;

        if (strct.Mode == MATRIX_MODE_TRACKING) 
          hsDat = hfDat; // Track sense lines if requested.
        if (iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] == MATRIX_GDT_RELAY_ID_A_HS)    
          hsDat |= 0x0101;
        if (iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] == MATRIX_GDT_RELAY_ID_B_HS)    
          hsDat |= 0x0202;
        if (iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] == MATRIX_GDT_RELAY_ID_C_HS)    
          hsDat |= 0x0404;
        if (iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] == MATRIX_GDT_RELAY_ID_D_HS)    
          hsDat |= 0x0808;
        if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] == MATRIX_GDT_RELAY_ID_ALTA_HS) // there is no ALTA_HS so use A_HS instead
          hsDat |= 0x1111;

        pMapr.setRItem(piter->GetTesterBusResourceItem(), isGanged(*piter));
        int instanceA = vi1Indexer->GetPinInstance( *piter );
        unsigned int pin_state = VI1MTXPRRelayState->GetCache (instanceA);

        if (hfDat) {
          reg.setResource(pMapr.mtxhfRsrc()); // Point to force resources.
          reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
          pin_state |= (hfDat & Phoenix::VI1_MatrixDefines::PortMask);
        }
        if (hsDat) {
          reg.setResource(pMapr.mtxhsRsrc()); // Point to Hi-Sense resources.
          reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, hsDat); // Write matrix changes.
          pin_state |= ((hsDat & Phoenix::VI1_MatrixDefines::PortMask) << VI1_MATRIX_PR_STATE::HS_Shift);
        }
#ifdef  DEBUG_VI1_MTX_RELAY_STATE
        printf ( "\t #### VI1_MTX_PR_RELAYCLOSE::Write : instance %3d   pin_state %08X :: hf %08X  hs #08X\n", 
                instanceA, pin_state, hfDat, hsDat );
#endif
        VI1MTXPRRelayState->SetCache(instanceA, pin_state); // update cache
      }
    }

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
      UTL::UTL_MATRIX_RELAY_STATE_STRUCT &strct = (UTL::UTL_MATRIX_RELAY_STATE_STRUCT&)value;
      if (strct.RelaysId.GetSize(1) != MATRIX_GDT_RELAY_ID_MAX) {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                         "The array size is insufficient to store the MatrixRelay Ids.", 
                         pins.GetPinRec(SITE_1, 0),
                         "Array size",    FloatS(strct.RelaysId.GetSize(1)),
                         "Required size", FloatS(MATRIX_GDT_RELAY_ID_MAX),
                         __FILE__, __LINE__);
        return;
      }    
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
      Core::Register &reg(hwc.getRegister());

      // Fill in connection state for each requested pin.
      MatrixPinHelper pMapr;
      for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); piter++) {
        MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);

        // Clear out any prior data in case sv was reused.
        memset(iarr, MATRIX_GDT_RELAY_ID_NONE, (MATRIX_GDT_RELAY_ID_MAX * sizeof(MATRIX_GDT_RELAY_ID)));

        int instanceA = vi1Indexer->GetPinInstance( *piter );
        unsigned int pin_state = VI1MTXPRRelayState->GetCache (instanceA);

        // Calculate SmartMatrix program table.
        pMapr.setRItem(piter->GetTesterBusResourceItem()); // read master only
        reg.setResource(pMapr.mtxhfRsrc()); // Point to force resources.
        int hfDat(reg.read(PHX_VI1x::SPIBUS::SMTX::RLY)); // Read HF matrix node.

        if (hwc.isSimMode())
          hfDat = pin_state & Phoenix::VI1_MatrixDefines::PortMask;

        if (hfDat & 0x01) {
          iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
        }
        if (hfDat & 0x02) {
          iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
        }
        if (hfDat & 0x04) {
          iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
        }
        if (hfDat & 0x08) {
          iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
        }
        if (hfDat & 0x10) {
          iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
        }

        reg.setResource(pMapr.mtxhsRsrc()); // Point to Hi-Sense resources.
        int hsDat(reg.read(PHX_VI1x::SPIBUS::SMTX::RLY)); // Read HS matrix node.
        if (hwc.isSimMode())
          hsDat = (pin_state >> VI1_MATRIX_PR_STATE::HS_Shift) & Phoenix::VI1_MatrixDefines::PortMask;

        if ( (hsDat & 0x11) == 0x01 )  {
          iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
        }
        if (hsDat & 0x02) {
          iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
        }
        if (hsDat & 0x04) {
          iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
        }
        if (hsDat & 0x08) {
          iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
        }
        if ( hsDat & 0x10 )  {
          iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
        }

#if defined ( DEBUG_VI1_MTX ) || defined ( DEBUG_VI1_MTX_RELAY_STATE )
        std::cout << "\t ######  VI1_MTX_PR_RELAYCLOSE::Read pin= " << piter->GetPinName()
                  << " Site[" << piter->GetSite()
                  << "], pin_state=0x" << std::hex << pin_state 
                  << ", hfDat=0x" << std::hex << hfDat 
                  << ", hsDat=0x" << std::hex << hsDat << std::dec << std::endl;
#endif
        if (!hwc.isSimMode()) { // sync cache with hw state in case of mismatch
          pin_state  =  (hfDat & Phoenix::VI1_MatrixDefines::PortMask);
          pin_state |= ((hsDat & Phoenix::VI1_MatrixDefines::PortMask) << VI1_MATRIX_PR_STATE::HS_Shift);
          VI1MTXPRRelayState->SetCache(instanceA, pin_state); // update cache
        }
      }
    }
  };
  /*************************************************************************/
  /* VI1_MTX_PR_RELAYCLOSE END                                             */
  /*************************************************************************/

  /*************************************************************************/
  /* VI1_MTX_PR_RELAYOPEN                                                  */
  /*************************************************************************/
  class VI1_MTX_PR_RELAYOPEN : public UTL_PROPERTY_STRUCT_PINML {
  public:
    VI1_MTX_PR_RELAYOPEN () :
      UTL_PROPERTY_STRUCT_PINML
        ( MATRIX_GDT_PR_RELAYOPEN,
          //*************************************************************************
          //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
          //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
          static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)) {
    }

    void Write (const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value)
    {
      const UTL::UTL_MATRIX_RELAY_STATE_STRUCT &strct = (const UTL::UTL_MATRIX_RELAY_STATE_STRUCT&)value;
      if (strct.RelaysId.GetSize(1) != MATRIX_GDT_RELAY_ID_MAX) {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                         "The array size is insufficient to store the MatrixRelay Ids.", 
                         pins.GetPinRec(SITE_1, 0),
                         "Array size",    FloatS(strct.RelaysId.GetSize(1)),
                         "Required size", FloatS(MATRIX_GDT_RELAY_ID_MAX),
                         __FILE__, __LINE__);
        return;
      }    

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
      Core::Register &reg(hwc.getRegister());

      MatrixPinHelper pMapr;
      for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
        const MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);

        // Calculate SmartMatrix program table.
        int hfDat(0), hsDat(0); // Open selected relays.
        if (iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] == MATRIX_GDT_RELAY_ID_A_HF)    hfDat |= 0x0100;
        if (iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] == MATRIX_GDT_RELAY_ID_B_HF)    hfDat |= 0x0200;
        if (iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] == MATRIX_GDT_RELAY_ID_C_HF)    hfDat |= 0x0400;
        if (iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] == MATRIX_GDT_RELAY_ID_D_HF)    hfDat |= 0x0800;
        if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] == MATRIX_GDT_RELAY_ID_ALTA_HF) hfDat |= 0x1000;

        if (strct.Mode == MATRIX_MODE_TRACKING) hsDat = hfDat; // Track sense lines if requested.
        if (iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] == MATRIX_GDT_RELAY_ID_A_HS)    hsDat |= 0x0100;
        if (iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] == MATRIX_GDT_RELAY_ID_B_HS)    hsDat |= 0x0200;
        if (iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] == MATRIX_GDT_RELAY_ID_C_HS)    hsDat |= 0x0400;
        if (iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] == MATRIX_GDT_RELAY_ID_D_HS)    hsDat |= 0x0800;
        if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] == MATRIX_GDT_RELAY_ID_ALTA_HS) hsDat |= 0x1100; // there is no ALTA_HS so use A_HS instead

        pMapr.setRItem(piter->GetTesterBusResourceItem(), isGanged(*piter));
        int instanceA = vi1Indexer->GetPinInstance( *piter );
        unsigned int pin_state = VI1MTXPRRelayState->GetCache (instanceA);

        if (hfDat) {
          reg.setResource(pMapr.mtxhfRsrc()); // Point to force resources.
          reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
          pin_state &= ~(hfDat >> Phoenix::VI1_MatrixDefines::RelayDataWEShift); // disconnect this relay
        }
        if (hsDat) {
          reg.setResource(pMapr.mtxhsRsrc()); // Point to Hi-Sense resources.
          reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, hsDat); // Write matrix changes.
          pin_state &= ~(hsDat << 4); // disconnect this relay
        }
#ifdef DEBUG_VI1_MTX_RELAY_STATE
        printf ( "\t #### VI1_MTX_PR_RELAYOPEN::Write : instance %3d   pin_state %08X :: hf %08X  hs #08X\n", 
                instanceA, pin_state, hfDat, hsDat );
#endif
        VI1MTXPRRelayState->SetCache(instanceA, pin_state); // update cache
      }
    }

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
      UTL::UTL_MATRIX_RELAY_STATE_STRUCT &strct = (UTL::UTL_MATRIX_RELAY_STATE_STRUCT&)value;
      if (strct.RelaysId.GetSize(1) != MATRIX_GDT_RELAY_ID_MAX) {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, 
                         "The array size is insufficient to store the MatrixRelay Ids.", 
                         pins.GetPinRec(SITE_1, 0),
                         "Array size",    FloatS(strct.RelaysId.GetSize(1)),
                         "Required size", FloatS(MATRIX_GDT_RELAY_ID_MAX),
                         __FILE__, __LINE__);
        return;
      }    

      // Fill in supported state for each requested pin.
      for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
        MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);
        // Clear out any prior data in case sv was reused.
        memset(iarr, MATRIX_GDT_RELAY_ID_NONE, (MATRIX_GDT_RELAY_ID_MAX * sizeof(MATRIX_GDT_RELAY_ID)));
        // Fill in supported relays.
        // Supported HF matrix ports.
        iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
        iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
        iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
        iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
        iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;

        // Supported HS matrix ports.
        iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
        iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
        iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
        iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
        iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
      }
    }
  };
  /*************************************************************************/
  /* VI1_MTX_PR_RELAYOPEN END                                              */
  /*************************************************************************/
} // end of local private namespace.

//******************************************************************
//******************************************************************

/*************************************************************************/
/* VI1_MTX_PR_GET_PIN_GROUP BEGIN                                        */
/*************************************************************************/
class VI1_MTX_PR_GET_PIN_GROUP : public UTL_PROPERTY_STRUCT_PINML {
public:
  VI1_MTX_PR_GET_PIN_GROUP () :
    UTL_PROPERTY_STRUCT_PINML
      ( MATRIX_PR_GET_PIN_GROUP,
        //*************************************************************************
        //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
        //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
        static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)),
    m_iInstance(-1),
    m_resName("")
  {
  }

  void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
  {
    UTL::UTL_MATRIX_GET_PIN_GROUP_STRUCT &strct = (UTL::UTL_MATRIX_GET_PIN_GROUP_STRUCT&)value;
    strct.PinsNames = strct.PinsNames.Erase();

    if (m_iInstance < 0)
      return;

    UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
    int iDescriptorsCount = utlRMgr->GetDescriptorNum();
    UTL_RESOURCE_DESCRIPTOR *pRDcr = NULL;
    for (int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex) {
      UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
      if (pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), UTL_PHX_HWTYPE_VI1)) {
        pRDcr = pTmpRDcr;
      }
    }
    if (!pRDcr)
      return;

    int instance = m_iInstance;
    int instanceStart = (instance / Phoenix::VI1_MatrixDefines::PortSize) * Phoenix::VI1_MatrixDefines::PortSize;
    int instanceLoop = instanceStart + Phoenix::VI1_MatrixDefines::PortSize;

    strct.Pins.Erase();
    strct.PinsNames.Resize( instanceLoop );
    int counter = 0;
    for ( int i = instanceStart; i < instanceLoop; ++i, ++counter ) {
      UTL::StringS strName = pRDcr->GetResourceNameFromInstance( i );

      Core::Resource  myRsrc(strName);
      int resTbl(utl_PinSRec::Lookup(myRsrc.getFirstResourceItem()).GetResource());
      strct.Pins += UTL_GetPinMLFromResources(&resTbl,1);
 
      UTL::StringS pinName = utl_PinSRec::Lookup(myRsrc.getFirstResourceItem()).GetPinName();
      strct.PinsNames[counter] = pinName;
    }
  }

  inline void SetInstance( int a_iInstance ) { m_iInstance = a_iInstance; }
  inline void SetResName( const UTL::StringS &a_resName ) { m_resName = a_resName; }

private:
  int m_iInstance;
  UTL::StringS m_resName;
};
/*************************************************************************/
/* VI1_MTX_PR_GET_PIN_GROUP END                                          */
/*************************************************************************/

/*************************************************************************/
/* VI1_MTX_PR_SET_CURRENT_PIN BEGIN                                      */
/*************************************************************************/
class VI1_MTX_PR_SET_CURRENT_PIN : public UTL_PROPERTY_STRING_S1D {
public:
  VI1_MTX_PR_SET_CURRENT_PIN () :
    UTL_PROPERTY_STRING_S1D
      ( MATRIX_PR_SET_CURRENT_PIN,
        //*************************************************************************
        //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
        //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
        static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)) {
  }

  void Write (const UTL::StringS1D& value)
  {
    UTL::StringS strVal = value[0];
    unsigned int instance;
    _myatoi(strVal, instance);
    int iInstance = (int)instance;
    UTL::StringS resName = value[1];
    if (g_pVI1PRGetPinGroup) {
      g_pVI1PRGetPinGroup->SetInstance(iInstance);
      g_pVI1PRGetPinGroup->SetResName(resName);
    }
  }
};
/*************************************************************************/
/* VI1_MTX_PR_SET_CURRENT_PIN END                                        */
/*************************************************************************/

int VI1_MTX_DRIVER::hwType = 0;

// VI1_MTX_DRIVER class
// driver name is the unique driver directory name
VI1_MTX_DRIVER::VI1_MTX_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "matrix", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwType = RegisterHardwareType(UTL_PHX_HWTYPE_VI1);
}

void VI1_MTX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX")) {
    return; // no tester type found (when no user_config) or unsupported tester type
  }
  // BoardIDs is defined in the UTL_DRIVER base class
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_VI1);
#ifdef DEBUG_VI1_MTX
  std::cout << "VI1_MTX_DRIVER::SetBoardIDs " << UTL_PHX_BOARD_NAME_VI1 << ", OkayToUnload= " << OkayToUnload << std::endl;
#endif
}

void VI1_MTX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
#ifdef DEBUG_VI1_MTX
  std::cout << "@ VI1_MTX_DRIVER::ProcessEvent(" << event << ")" << std::endl;
#endif

  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
  case UTL_DRIVER_EVENT_END_OF_TEST:   // = EOT
    break;

  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
      // turn off (open) all matrix connections
      openMatrixHwRlys(Core::Resource("VI1_MtxHw"));
      break;

  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
      // turn off (open) all matrix connections
      openMatrixHwRlys(Core::Resource("VI1_MtxHw"));
      // Fall through so cache gets updated

  case UTL_DRIVER_EVENT_POWER_CYCLED: 
    {
      // update cache for each mapped VI1 pin
      PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
      if (allPins.Valid()) {
        Core::SiteHelper siteHelper(Core::ResourceManager::Reference().getLoadedSites()); // will cause testerbus LoadedSites to be used for the duration of this scope
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.DisableInvalidPins();
        iPins.SetFilter(hwType);
        for (utl_IPinMLIter piter(iPins.Begin()); !piter.End(); ++piter) {
          int instance = vi1Indexer->GetPinInstance( *piter );
          VI1MTXPRRelayState->SetCache(instance, NO_MATRIX_PATH); // update cache
        }
      }
    }
    break;

  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
  default:
    break;
  }
}

//**************************************************************************************************
namespace {
  // VI1_MTX is a plugin idriver. It is loaded by our instrument ConfigDriver.
  UTL_DRIVER_MANAGER::PluginFactory<VI1_MTX_DRIVER> myFac(DRIVER_NAME);  // Our load-time instantiator.
}

//**************************************************************************************************

void VI1_MTX_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // no tester type found (when no user_config) or unsupported tester type

  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * Phoenix::VI1_MatrixDefines::ChanSize);

  UTL_DRIVER::Initialize( mode );

  Core::Resource  vi1xRsrcs(UTL_PHX_BOARD_NAME_VI1);
  if (vi1xRsrcs.any())
    vi1x_indexer.SetTypeInfo(vi1xRsrcs.getInstrTypeInfo());
  vi1Indexer = &vi1x_indexer;  // Beware - indexer is not safe to use with serializer. Use _MUX_ properties if a serializer needs to be used.

  // resources already registered in idrivers/vi/vi1

  // Register properties here.
  RegisterProperty(new VI1_MTX_PR_PATH_CONNECT());
  RegisterProperty(new VI1_MTX_PR_LEAF_OPEN_CLOSE());
  RegisterProperty(new VI1_MTX_PR_INITIALIZE());
  RegisterProperty(new VI1_MTX_PR_SET_CURRENT_PIN());
  RegisterProperty(g_pVI1PRGetPinGroup = new VI1_MTX_PR_GET_PIN_GROUP());
  RegisterProperty(new VI1_MTX_PR_RELAYCLOSE());
  RegisterProperty(new VI1_MTX_PR_RELAYOPEN());
  RegisterProperty(VI1MTXPRRelayState = new VI1_MATRIX_PR_STATE(maxResourcesPerBucket));

  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new VI1_MTX_GDT_Instrument(hwType));
}

void VI1_MTX_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel(DRIVER_NAME, /* MATRIX_GDT_PANEL_MAIN */0, new UTL_GDT_PANEL("GDT_VI1_MTX_Link", "vi1_mtx.xml", DRIVER_NAME, GetHardwareType()));
}
