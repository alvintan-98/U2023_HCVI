/*************************************************************************\
* (c) Copyright 2013-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////
// MATRIX driver for HVVI on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include <UnisonDriver.h>
#include "hvvi_mtx.h"
#include "target_name.h"   // SPR 134936 -- this is in the $CUSTOMER_DIR/include
#include "utl_PinML.h"

#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_hvvi/HVVI_MatrixDefines.h"
#include "XDB/Phoenix/derived/registers/HVVI.h"
#include "xseries_hvvi/HVVIGlobals.h"

//#include "config/infrastructures/PhxInfrastruc/globals/UTLPHXResource.h" // including globals/UTLPHXHelpers.h

//#define DEBUG_HVVI_MTX

using namespace LTXC;

UTL_PROPERTY_MANAGER *HVVIMtxPropMan = NULL;

#define MAX_RESOURCES_PER_CHANNEL_HVVI_PHX (6)

class HVVI_MTX_PR_GET_PIN_GROUP;

HVVI_MTX_PR_GET_PIN_GROUP *g_pHVVIPRGetPinGroup(NULL);

void _myatoi( const char *a_buf, unsigned int &a_val )
{
	a_val = 0;
	unsigned int cnt = 0;
	while( a_buf[cnt] )
	{
		a_val *= 10;
		a_val += a_buf[cnt] - '0';
		++cnt;
	}
}

namespace {
    // *****************************************************
    // Pin/Cache indexer for the OSPREY/DiamondX HVVIx instrument.
    // This has multiple dut connections for every instrument channel.
    class HVVIxPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
        const Core::InstrumentTypeInfo *_typeInfo;
    public:
        HVVIxPinIndexer(): _typeInfo(NULL) {}
        ~HVVIxPinIndexer() {}

        static int ItemsPerInstr() {
            return Phoenix::HVVI_MatrixDefines::ChanSize;
        }

        int GetPinInstance(const utl_PinSRec &ps) const {
            // const Core::ResourceItem &rItem(ps.GetTesterBusResourceItem());
            // int instance(Phoenix::HVVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
            // instance += (rItem.getInstrInfo().getInstanceIndex() * ItemsPerInstr()) + 1;
            // return instance;
            return ( ps.GetInstance() / MAX_RESOURCES_PER_CHANNEL_HVVI_PHX );
        }

        int GetNumInstances(int numInstances) const {
            if (_typeInfo)
            {
                int num(_typeInfo->getInstrumentList().size() * ItemsPerInstr());
                return num;  // Num Cache items is NumBoards * ItemsPerInstrument.
            }
            else
                return numInstances;
        }

        void SetTypeInfo(const Core::InstrumentTypeInfo &tInfo) {
            _typeInfo = &tInfo;
        }

    private: // Disallow copies of any kind;
        HVVIxPinIndexer(const HVVIxPinIndexer&) = delete;
        HVVIxPinIndexer &operator=(const HVVIxPinIndexer&) = delete;
    };

    HVVIxPinIndexer hvvix_indexer;
    const UTL_PROPERTY_PINBASE_INDEXER *hvviIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
    // *****************************************************
}

//******************************************************************
//* Local private namespace for our driver properties.
namespace {
    char const IU_NAME[] = "hvvi_mtx";
    char const BOARD_NAME[] = "PHX_HVVI";

	typedef std::map <int, unsigned> DmaRsltMap;

    // Classes used to create the MATRIX GDT panels and enumerations.
    class HVVI_MTX_GDT_Instrument : public MATRIX_GDT_Instrument
    {
    public:
        HVVI_MTX_GDT_Instrument(int hwtype) :
            MATRIX_GDT_Instrument(hwtype) {}
        ~HVVI_MTX_GDT_Instrument() {}

        void InitializeSpecific();
    };

    //******************************************
    void openMatrixHwRlys(const Core::SitelessHwResource &mtxRsrcs){

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        Core::SitelessHwResource allSenseRsrcs(Core::Resource("HVVI_MtxHw_Sense")); // all sense resources.
		Core::SitelessHwResource nsRsrc;
        Core::SitelessHwResource tmpRsrc;
        for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
#ifdef DEBUG_HVVI_MTX
            const LTXC::Core::InstrumentInfo &iInfo(segItr.getInstrInfo());
            std::cout<<" Initializing HW HVVI MATRIX Slot: "<<segItr.getSlotId()<<" "<<iInfo<<std::endl;
#endif
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            tmpRsrc = nsRsrc;
            tmpRsrc &= allSenseRsrcs;
            reg.setResource(tmpRsrc); // Point to all sense relays 
            reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, 0xff00); // Open sense relays first.
            reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).

            reg.setResource(nsRsrc); // Point to all relays 
            reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, 0xff00); // Now open everything.

            // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        }
    }

    class MatrixPinHelper {
        const Core::ResourceItem *iRItem;
        const Core::ResourceItem *mRItem;
        int iRelId, mRelId, bsRsrc;

    public:
        MatrixPinHelper(): 
            iRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            mRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            iRelId(-1), mRelId(-1), bsRsrc(0) { }
        ~MatrixPinHelper() { }

        void setRItem(const Core::ResourceItem &rItm) {
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            iRItem = &rItm; 
            iRelId = rItm.getInstrRelativeId();
            bsRsrc = rItm.getInstrInfo().getBaseRsrc();
			mRelId = Phoenix::HVVI_MatrixDefines::calcMatrixId(iRelId);
			mRItem = &rMgr.getResourceItem(mRelId + bsRsrc);
        }

        const Core::ResourceItem &insRItem() const { return *iRItem; }
        const Core::ResourceItem &mtxRItem() const { return *mRItem; }
        const Core::ResourceItem &hsRItem() const { 
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            return rMgr.getResourceItem(Phoenix::HVVI_MatrixDefines::HSRsrcOffs + mRelId + bsRsrc); }

        const Core::ResourceItem &lsRItem() const { 
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            return rMgr.getResourceItem(Phoenix::HVVI_MatrixDefines::LSRsrcOffs + mRelId + bsRsrc); }

        int   rlyData() const { return Phoenix::HVVI_MatrixDefines::calcRlyData(iRelId); }
        int  mtxRelId() const { return mRelId; }
        int  baseRsrc() const { return bsRsrc; }

    private: // Disallow copies of any kind;
        MatrixPinHelper(const MatrixPinHelper&);
        MatrixPinHelper &operator=(const MatrixPinHelper&);
    };

    /*************************************************************************/
    /* HVVI_MATRIX_PR_STATE BEGIN                                    */
    /*************************************************************************/
    class HVVI_MATRIX_PR_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::MATRIX_PATH>
    {
    public:
        HVVI_MATRIX_PR_STATE (int maxResources):
            UTL_PROPERTY_ENUM_PM1D<UTL::MATRIX_PATH> (MATRIX_PR_STATE, UTL_PROPERTY_CACHE_ONLY, maxResources, NO_MATRIX_PATH, *hvviIndexer)
        {
            AddConstraint(MATRIX_PATH_A_HF);      //        1 - 0
            AddConstraint(MATRIX_PATH_B_HF);      //        2 - 1
            AddConstraint(MATRIX_PATH_C_HF);      //        4 - 2
            AddConstraint(MATRIX_PATH_D_HF);      //        8 - 3
            AddConstraint(MATRIX_PATH_ALTA_HF);   //        16 - 4
            AddConstraint(MATRIX_PATH_ALTB_HF);   //        32 - 5

            AddConstraint(MATRIX_PATH_A_HS);      //        4096 - 12 
            AddConstraint(MATRIX_PATH_B_HS);      //        8192 - 13
            AddConstraint(MATRIX_PATH_C_HS);      //        16384 - 14
            AddConstraint(MATRIX_PATH_D_HS);      //        32768 - 15
            AddConstraint(MATRIX_PATH_ALTA_HS);   //        65536 - 16
            AddConstraint(MATRIX_PATH_ALTB_HS);   //        131072 - 17

            AddConstraint(MATRIX_PATH_A_LS);      //        262144 - 18 
            AddConstraint(MATRIX_PATH_B_LS);      //        524288 - 19
            AddConstraint(MATRIX_PATH_C_LS);      //        1048576 - 20
            AddConstraint(MATRIX_PATH_D_LS);      //        2097152 - 21
            AddConstraint(MATRIX_PATH_ALTA_LS);   //        4194304 - 22
            AddConstraint(MATRIX_PATH_ALTB_LS);   //        8388608 - 23
        }
        enum {
            HS_Shift = 12,
            LS_Shift = 18,
        };
    } *HVVIMTXPRRelayState;

    /*************************************************************************/
    /* HVVI_MTX_PR_PATH_CONNECT BEGIN                                     */
    /*************************************************************************/
    class HVVI_MTX_PR_PATH_CONNECT: public UTL_PROPERTY_STRUCT_PINML{
    public:
        HVVI_MTX_PR_PATH_CONNECT ()
            : UTL_PROPERTY_STRUCT_PINML
              (  MATRIX_PR_PATH_CONNECT, 
                 //*************************************************************************
                 //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
                 //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
                 UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE ))
        {
        } 

        void Write (const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value) 
        {
            // get reference to struct
            UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value);

            // convert path from M1D to S
            bool doOverlay = (st.State[*(ActiveSites.Begin())][0] == CONNECT_ON);

			bool progHF(true); // Default to tracking mode.
			bool progHS(true);
			bool progLS(true);
			enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];
			switch (cmode) {
			case MATRIX_MODE_FORCE_ONLY:   progHF=true;  progHS=false; progLS=false; break;
			case MATRIX_MODE_SENSE_ONLY:   progHF=false; progHS=true;  progLS=false; break;
			case MATRIX_MODE_LOSENSE_ONLY: progHF=false; progHS=false; progLS=true;  break;
			default: break;
			}

            utl_PinML *opm(utl_PinML::GetInternal(st.Pins));
			if (!opm) {
                UTL_ReportError (UTL_ERR_INVALID_SETUP, "Matrix path connection PinML mismatch.",
                                 NO_SITES, StringS("Invalid PinML given as second paramter"), __FILE__, __LINE__);
                return;
			}
            const utl_IPinML& othrPins(opm->GetInternalPinML());
            if ((othrPins.GetNumPins()  != pins.GetNumPins()) ||  
                (othrPins.GetNumSites() != pins.GetNumSites())) {
                std::stringstream detail;
                detail<<"NumSites/Pins: 1st PinML="<<pins.GetNumSites()<<"/"<<pins.GetNumPins()
                      <<", 2nd PinML="<<othrPins.GetNumSites()<<"/"<<othrPins.GetNumPins();
                UTL_ReportError (UTL_ERR_INVALID_SETUP, "Matrix connection mismatch in PinML dimensions.",
                                 NO_SITES, StringS(detail.str().c_str()), __FILE__, __LINE__);
                return;
            }

#ifdef DEBUG_HVVI_MTX
            std::cout << "HVVI_MTX_PR_PATH_CONNECT " << (doOverlay ? "Overlay" : "") <<", mode="<<cmode<< std::endl;
#endif
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

            // Calculate SmartMatrix program table.
            MatrixPinHelper pinA, pinB;
			Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteLess), PinSRec iter handles selected site(s).
			Core::SitelessHwResource snsRsrcs; //  Sense relays
			Core::SitelessHwResource tmpRsrc;
			typedef Core::SitelessResourceMemory<int> MatrixRelayData;
			MatrixRelayData mtxRelayData; // Organize data by unique values.
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
                utl_PinSRec othrPin(othrPins.GetPinRec(piter->GetSite(), piter->GetPinIndex()));

                pinA.setRItem(piter->GetTesterBusResourceItem());
                pinB.setRItem(othrPin.GetTesterBusResourceItem());
                if (&pinA.mtxRItem() != &pinB.mtxRItem()) { // Not same Matrix Node, connection is not possible.
                    const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(othrPin.GetResource()));
                    std::stringstream detail;
                    detail<<"Paired Pin: "<<othrPin.GetPinName()<<", Site: "<<othrPin.GetSite();
                    if (rsrcName != 0) detail<<", Resource: "<<rsrcName;
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, "Non-compatible SmartMatrix pin-pair.",
                                     (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
                    return;
                }

                if (!doOverlay && mtxRsrcs.hasIntersect(pinA.mtxRItem())) { // Duplicate pin assignment error.
                    int aRelId(Phoenix::HVVI_MatrixDefines::calcInstrRelId(pinA.mtxRelId(),
                                                                           mtxRelayData.find(pinA.mtxRItem()).data()));
                    const Core::ResourceItem &aRItem(rMgr.getResourceItem(aRelId + pinA.baseRsrc()));
                    const utl_PinSRec &assignedPsRec(utl_PinSRec::Lookup(aRItem));
                    const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
                    std::stringstream detail;
                    detail<<"Assigned Pin: "<<assignedPsRec.GetPinName()<<", Site: "<<assignedPsRec.GetSite();
                    if (rsrcName != 0) detail<<", Resource: "<<rsrcName;
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, "Channel usage error, already assigned to another pin/site.",
                                     (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
                    return;
                }

                tmpRsrc   = rMgr.getNullResourceItem();
                if (progHS) tmpRsrc |= pinA.hsRItem();
                if (progLS) tmpRsrc |= pinA.lsRItem();
                snsRsrcs |= tmpRsrc;         // Build up sense rsrcs separately.
                if (progHF) tmpRsrc |= pinA.mtxRItem();

                int rlyData(pinA.rlyData());
                rlyData |= (pinB.rlyData()); // Or in PinB relay control.
                int rlyDataShadow = rlyData;
                rlyDataShadow &= ((1 << Phoenix::HVVI_MatrixDefines::PortSize) - 1);

                mtxRelayData.assign(tmpRsrc,rlyData);
                mtxRsrcs |= tmpRsrc; // MtxRsrc is both force / sense.

                // *******
                int instance = hvviIndexer->GetPinInstance(*piter);
                unsigned int pin_state = HVVIMTXPRRelayState->GetCache(instance);

                if (!doOverlay)
                    pin_state = NO_MATRIX_PATH; // clear old relay state because that is what no overlay means
                if (progHF)
                    pin_state |= rlyDataShadow;// Create a unique path; HF
                if (progHS)
                    pin_state |= (rlyDataShadow << HVVI_MATRIX_PR_STATE::HS_Shift); // HS
                if (progLS)
                    pin_state |= (rlyDataShadow << HVVI_MATRIX_PR_STATE::LS_Shift); // LS 

                HVVIMTXPRRelayState->SetCache(instance, pin_state); // update cache
                // *******
            }

            // Program path. 
			Core::SitelessHwResource nsRsrc;
            Core::Register &reg(hwc.getRegister()); 
            if (!doOverlay) { // If clean path (non overlay) = First, open other sense relays.
                for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
					nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                    for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                        reg.setResource(valItr.getResource()); // Point to sense resources.
                        int openOtherRlys(~valItr.data() & 0xff00); // OpenData = invert of program control with data = 0.
                        reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' sense relays.
                    }
                    reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
                }
                // Now open the force relays.
                for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
					nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                    for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                        reg.setResource(valItr.getResource()); // Point to force resources.
                        int openOtherRlys(~valItr.data() & 0xff00); // OpenData = invert of program control with data = 0.
                        reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' force relays.
                    }
                    reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
                }
            }
            // Close the requested path. Overlay or new path mode. Force relays first.
			tmpRsrc = mtxRsrcs;
			tmpRsrc -= snsRsrcs; // Program force only.
            for(Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to force resources.
                    reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, valItr.data()); // Close force relays.
                }
                reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
				if (snsRsrcs.empty()) { // Incase force only mode, post relayWait here, sense loop is empty.
					Core::HwStatus::TagPtr tag(reg.getTag(0));
					tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
					hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
				}
			}
            // Close selected sense relays.
            for(Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to sense resources.
                    reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, valItr.data()); // Close sense relays.
                }
                // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            }
        }

        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT &value) 
        {
            // get reference to struct
            UTL_MATRIX_PATH_CONNECT_STRUCT &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT &>(value);
			enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];

            // Determine matrix nodes that we need to query for data.
            utl_PinML *opm(utl_PinML::GetInternal(st.Pins));
			if (!opm) {
                UTL_ReportError (UTL_ERR_INVALID_SETUP, "Matrix path connection PinML mismatch.",
                                 NO_SITES, StringS("Invalid PinML given as second paramter"), __FILE__, __LINE__);
                return;
			}
            const utl_IPinML& othrPins(opm->GetInternalPinML());
            if ((othrPins.GetNumPins()  != pins.GetNumPins()) ||  
                (othrPins.GetNumSites() != pins.GetNumSites())) {
                std::stringstream detail;
                detail<<"NumSites/Pins: 1st PinML="<<pins.GetNumSites()<<"/"<<pins.GetNumPins()
                      <<", 2nd PinML="<<othrPins.GetNumSites()<<"/"<<othrPins.GetNumPins();
                UTL_ReportError (UTL_ERR_INVALID_SETUP, "Matrix getConnectState mismatch in PinML dimensions.",
                                 NO_SITES, StringS(detail.str().c_str()), __FILE__, __LINE__);
                return;
            }

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

            // Calculate SmartMatrix nodes that need to be read.
            MatrixPinHelper pinA, pinB;
            Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read (siteless), PinSRec loop handles selected site(s).
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
                utl_PinSRec othrPin(othrPins.GetPinRec(piter->GetSite(), piter->GetPinIndex()));

                pinA.setRItem(piter->GetTesterBusResourceItem());
                pinB.setRItem(othrPin.GetTesterBusResourceItem());
                if (&pinA.mtxRItem() == &pinB.mtxRItem()) { // Only read if same node, otherwise result is always no-connect.
					switch (cmode) {
					case MATRIX_MODE_SENSE_ONLY:   rdRsrcs |= pinA.hsRItem();  break;
					case MATRIX_MODE_LOSENSE_ONLY: rdRsrcs |= pinA.lsRItem();  break;
					default:                       rdRsrcs |= pinA.mtxRItem(); break; // default is Hi-Force.
					}
				}
            }

            DmaRsltMap resultMap;
			Core::SitelessHwResource nsRsrc;
            Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
            for(Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
				nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
                for(Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
                    dmaBuff.setResource(*rIter);
                    dmaBuff.postRead(PHX_HVVI::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
                }
                dmaBuff.doDma();
                dmaBuff.clear();
            }

            // Decode data read for connection Status.
            utl_IPinMLIter piter;
            utl_IRWEnumM1DIter viter(st.State, piter);
            for(piter = pins.Begin(); !piter.End(); ++piter) {
                utl_PinSRec othrPin(othrPins.GetPinRec(piter->GetSite(), piter->GetPinIndex()));

                pinA.setRItem(piter->GetTesterBusResourceItem());
                pinB.setRItem(othrPin.GetTesterBusResourceItem());
                if (&pinA.mtxRItem() != &pinB.mtxRItem()) 
                    *viter = CONNECT_OFF;
                else {
                    unsigned int expData(pinA.rlyData());
                    expData |= (pinB.rlyData()); // Or in PinB relay control.
					DmaRsltMap::iterator actItr(resultMap.find(pinA.mtxRItem().getRsrcNum()));
					switch (cmode) {
					case MATRIX_MODE_SENSE_ONLY:   actItr = resultMap.find(pinA.hsRItem().getRsrcNum()); break;
					case MATRIX_MODE_LOSENSE_ONLY: actItr = resultMap.find(pinA.lsRItem().getRsrcNum()); break;
					default: break;
					}

					if ((actItr != resultMap.end()) && ((((actItr->second & expData) ^ expData) & 0xff) == 0))
                        *viter = CONNECT_ON;
                    else 
                        *viter = CONNECT_OFF;
                }
            }
#ifdef DEBUG_HVVI_MTX
            std::cout << "HVVI_MTX_PR_PATH_CONNECT Read value=" << st.State <<", mode="<<cmode<< std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* HVVI_MTX_PR_PATH_CONNECT END                                       */
    /*************************************************************************/

    /*************************************************************************/
    /* HVVI_MTX_PR_LEAF_OPEN_CLOSE BEGIN                                  */
    /*************************************************************************/
    class HVVI_MTX_PR_LEAF_OPEN_CLOSE: public UTL_PROPERTY_STRUCT_PINML{
    public:
        HVVI_MTX_PR_LEAF_OPEN_CLOSE ()
            : UTL_PROPERTY_STRUCT_PINML 
              (  MATRIX_PR_LEAF_OPEN_CLOSE , 
                 //*************************************************************************
                 //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
                 //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
                 UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE ))
        {
        } 

        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT &value) 
        {
             // get reference to struct
            UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT const &>(value);

           // convert path from M1D to S
            bool openLeaf = (st.State[*(ActiveSites.Begin())][0] == CONNECT_OFF);

			bool progHF(true); // Default to tracking mode.
			bool progHS(true);
			bool progLS(true);
			enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];
			switch (cmode) {
			case MATRIX_MODE_FORCE_ONLY:   progHF=true;  progHS=false; progLS=false; break;
			case MATRIX_MODE_SENSE_ONLY:   progHF=false; progHS=true;  progLS=false; break;
			case MATRIX_MODE_LOSENSE_ONLY: progHF=false; progHS=false; progLS=true;  break;
			default: break;
			}

#ifdef DEBUG_HVVI_MTX
            std::cout << "HVVI_MTX_PR_LEAF_OPEN_CLOSE "<< (openLeaf?"Open":"Close") <<"leaf, mode="<<cmode<< std::endl;
#endif
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

            MatrixPinHelper pinA;
			Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteLess), PinSRec iter handles selected site(s).
			Core::SitelessHwResource snsRsrcs; //  Sense relays
			Core::SitelessHwResource tmpRsrc;
			typedef Core::SitelessResourceMemory<int> MatrixRelayData;
            MatrixRelayData mtxRelayData; // Organize data by unique values.
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
                pinA.setRItem(piter->GetTesterBusResourceItem());

                tmpRsrc   = rMgr.getNullResourceItem();
                if (progHS) tmpRsrc |= pinA.hsRItem();
                if (progLS) tmpRsrc |= pinA.lsRItem();
                snsRsrcs |= tmpRsrc;         // Build up sense rsrcs separately.
                if (progHF) tmpRsrc |= pinA.mtxRItem();

                int rlyData(pinA.rlyData());
                int rlyDataShadow = rlyData;
                if (openLeaf) rlyData &= 0xff00; // Clear close bits to open
                mtxRelayData.assign(tmpRsrc,rlyData);
                mtxRsrcs |= tmpRsrc;

                // *******
                rlyDataShadow &= 0xff;
                int instance = hvviIndexer->GetPinInstance(*piter);
                unsigned int pin_state = HVVIMTXPRRelayState->GetCache(instance);

                if (progHF) {
                    if (!openLeaf)
                        pin_state |= rlyDataShadow;  // HF
                    else
                        pin_state &= ~rlyDataShadow; // disconnect this relay
                }
                if (progHS) {
                    if (!openLeaf)
                        pin_state |= (rlyDataShadow << HVVI_MATRIX_PR_STATE::HS_Shift);  // HS
                    else
                        pin_state &= ~(rlyDataShadow << HVVI_MATRIX_PR_STATE::HS_Shift); // disconnect this relay
                }
                if (progLS) {
                    if (!openLeaf)
                        pin_state |= (rlyDataShadow << HVVI_MATRIX_PR_STATE::LS_Shift);  // LS
                    else
                        pin_state &= ~(rlyDataShadow << HVVI_MATRIX_PR_STATE::LS_Shift); // disconnect this relay
                }

                HVVIMTXPRRelayState->SetCache(instance, pin_state); // update cache
                // *******
            }

            // Program HW.
			Core::SitelessHwResource nsRsrc;
            Core::Register &reg(hwc.getRegister()); 
            for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                tmpRsrc = nsRsrc;
                if (openLeaf) tmpRsrc &= snsRsrcs; // Point to sense side (open  sense first).
                else          tmpRsrc -= snsRsrcs; // Point to force side (close force first).
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to resources.
                    reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, valItr.data()); // Trigger change.
                }
				if (tmpRsrc.any())
					reg.write(PHX_HVVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
            }
            // Now point to all resources.
            for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to resources.
                    reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, valItr.data()); // Trigger change.
                }
                // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            }
        }

        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT &value) 
        {
             // get reference to struct
            UTL_MATRIX_PATH_CONNECT_STRUCT const &st = static_cast<UTL_MATRIX_PATH_CONNECT_STRUCT &>(value);
			enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

            // Calculate SmartMatrix nodes that need to be read.
            MatrixPinHelper pinA;
            Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read (siteless), PinSRec loop handles selected site(s).
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
                pinA.setRItem(piter->GetTesterBusResourceItem());
				switch (cmode) {
				case MATRIX_MODE_SENSE_ONLY:   rdRsrcs |= pinA.hsRItem();  break;
				case MATRIX_MODE_LOSENSE_ONLY: rdRsrcs |= pinA.lsRItem();  break;
				default:                       rdRsrcs |= pinA.mtxRItem(); break; // default is Hi-Force.
				}
            }

            DmaRsltMap resultMap;
			Core::SitelessHwResource nsRsrc;
            Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
            for(Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
				nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
                for(Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
                    dmaBuff.setResource(*rIter);
                    dmaBuff.postRead(PHX_HVVI::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
                }
                dmaBuff.doDma();
                dmaBuff.clear();
            }

            // Decode data read for connection Status.
            utl_IPinMLIter piter;
            utl_IRWEnumM1DIter viter(st.State, piter);
            for(piter = pins.Begin(); !piter.End(); ++piter) {
                pinA.setRItem(piter->GetTesterBusResourceItem());
                unsigned int expData(pinA.rlyData());
				DmaRsltMap::iterator actItr(resultMap.find(pinA.mtxRItem().getRsrcNum()));
				switch (cmode) {
				case MATRIX_MODE_SENSE_ONLY:   actItr = resultMap.find(pinA.hsRItem().getRsrcNum()); break;
				case MATRIX_MODE_LOSENSE_ONLY: actItr = resultMap.find(pinA.lsRItem().getRsrcNum()); break;
				default: break;
				}

				if ((actItr != resultMap.end()) && ((((actItr->second & expData) ^ expData) & 0xff) == 0))
                    *viter = CONNECT_ON;
                else 
                    *viter = CONNECT_OFF;
            }
#ifdef DEBUG_HVVI_MTX
            std::cout << "HVVI_MTX_PR_LEAF_GetCONNECT value=" << value <<", mode="<<cmode<< std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* HVVI_MTX_PR_LEAF_OPEN_CLOSE END                                    */
    /*************************************************************************/

    /*************************************************************************/
    /* HVVI_MTX_PR_INITIALIZE BEGIN                                              */
    /*************************************************************************/
    class HVVI_MTX_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
    {
    public:

        HVVI_MTX_PR_INITIALIZE ()
            : UTL_PROPERTY_INT_PINML(MATRIX_PR_INITIALIZE, 
                                    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)) 
        {}

        void Write (const utl_IPinML& pins, const int& value) 
        {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
			Core::Resource sitedUserRsrcs(pins.GetFilteredTesterBusResource()); // User selection is sited.
			Core::HWContext::ResourcePusher rPusher(hwc, sitedUserRsrcs);

            MatrixPinHelper pinA;
            Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs to init (siteless).
            for(Core::RsrcItemIter rItr(sitedUserRsrcs); !rItr.atEnd(); ++rItr) {
                pinA.setRItem(rItr.getResourceItem());
                mtxRsrcs |= pinA.mtxRItem();
                mtxRsrcs |= pinA.hsRItem();
                mtxRsrcs |= pinA.lsRItem();
            }
            openMatrixHwRlys(mtxRsrcs); // Initialize the referenced resources.

            // update cache
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter)
            {
                int instance = hvviIndexer->GetPinInstance(*piter);
                HVVIMTXPRRelayState->SetCache(instance, NO_MATRIX_PATH);  // HF, HS, LS
            }

#ifdef DEBUG_HVVI_MTX
            std::cout << "HVVI_MTX_PR_INITIALIZE Write value=" << value << std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* HVVI_MTX_PR_INITIALIZE END                                                */
    /*************************************************************************/

    /*************************************************************************/
    /* HVVI_MTX_PR_RELAYCLOSE                                  				 */
    /*************************************************************************/
    class HVVI_MTX_PR_RELAYCLOSE : public UTL_PROPERTY_STRUCT_PINML{
    public:
        HVVI_MTX_PR_RELAYCLOSE ()
            : UTL_PROPERTY_STRUCT_PINML
              (  MATRIX_GDT_PR_RELAYCLOSE ,
                 //*************************************************************************
                 //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
                 //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
                 UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE ))
        {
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

            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());
            Core::Register &reg(hwc.getRegister());

			MatrixPinHelper pMapr;
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
				const MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);

				// Calculate SmartMatrix program table.
				int hfDat(0), hsDat(0), lsDat(0); // Close selected relays.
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
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] == MATRIX_GDT_RELAY_ID_ALTB_HF) 
					hfDat |= 0x2020;

				if (strct.Mode == MATRIX_MODE_TRACKING) 
					hsDat = lsDat = hfDat; // Track sense lines if requested.
				if (iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] == MATRIX_GDT_RELAY_ID_A_HS)    
					hsDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] == MATRIX_GDT_RELAY_ID_B_HS)    
					hsDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] == MATRIX_GDT_RELAY_ID_C_HS)    
					hsDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] == MATRIX_GDT_RELAY_ID_D_HS)    
					hsDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] == MATRIX_GDT_RELAY_ID_ALTA_HS) 
					hsDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HS-1] == MATRIX_GDT_RELAY_ID_ALTB_HS) 
					hsDat |= 0x2020;

				if (iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] == MATRIX_GDT_RELAY_ID_A_LS)    
					lsDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] == MATRIX_GDT_RELAY_ID_B_LS)    
					lsDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] == MATRIX_GDT_RELAY_ID_C_LS)    
					lsDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] == MATRIX_GDT_RELAY_ID_D_LS)    
					lsDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] == MATRIX_GDT_RELAY_ID_ALTA_LS) 
					lsDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_LS-1] == MATRIX_GDT_RELAY_ID_ALTB_LS) 
					lsDat |= 0x2020;
				if (iarr[MATRIX_GDT_RELAY_ID_X_LS-1]    == MATRIX_GDT_RELAY_ID_X_LS)    
					lsDat |= 0x4040;

                pMapr.setRItem(piter->GetTesterBusResourceItem());
				if (hfDat) {
					reg.setResource(pMapr.mtxRItem()); // Point to force resources.
					reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
				}
				if (hsDat) {
					reg.setResource(pMapr.hsRItem()); // Point to Hi-Sense resources.
					reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, hsDat); // Write matrix changes.
				}
				if (lsDat) {
					reg.setResource(pMapr.lsRItem()); // Point to Lo-Sense resources.
					reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, lsDat); // Write matrix changes.
				}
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
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());
            Core::Register &reg(hwc.getRegister());

            // Fill in connection state for each requested pin.
			MatrixPinHelper pMapr;
			for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); piter++) {
				MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);

				//Clear out any prior data incase sv was reused.
				memset(iarr, MATRIX_GDT_RELAY_ID_NONE, (MATRIX_GDT_RELAY_ID_MAX * sizeof(MATRIX_GDT_RELAY_ID)));

				// Calculate SmartMatrix program table.
				pMapr.setRItem(piter->GetTesterBusResourceItem());

				reg.setResource(pMapr.mtxRItem()); // Point to force resources.
				int hfDat(reg.read(PHX_HVVI::SPIBUS::SMTX::RLY)); // Read HF matrix node.
				if (hfDat & 0x01) 
				{
					iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
				}
				if (hfDat & 0x02) 
				{
					iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
				}
				if (hfDat & 0x04) 
				{
					iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
				}
				if (hfDat & 0x08) 
				{
					iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
				}
				if (hfDat & 0x10) 
				{
					iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
				}
				if (hfDat & 0x20) 
				{
					iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;
				}

				reg.setResource(pMapr.hsRItem()); // Point to Hi-Sense resources.
				int hsDat(reg.read(PHX_HVVI::SPIBUS::SMTX::RLY)); // Read HS matrix node.
				if (hsDat & 0x01) 
				{
					iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
				}
				if (hsDat & 0x02) 
				{
					iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
				}
				if (hsDat & 0x04) 
				{
					iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
				}
				if (hsDat & 0x08) 
				{
					iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
				}
				if (hsDat & 0x10) 
				{
					iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
				}
				if (hsDat & 0x20) 
				{
					iarr[MATRIX_GDT_RELAY_ID_ALTB_HS-1] = MATRIX_GDT_RELAY_ID_ALTB_HS;
				}

				reg.setResource(pMapr.lsRItem()); // Point to Lo-Sense resources.
				int lsDat(reg.read(PHX_HVVI::SPIBUS::SMTX::RLY)); // Read LS matrix node.

#if 0
				printf( "\t ######  HVVI_MTX_PR_RELAYCLOSE::Read lsDat = %#08X\n", lsDat );
#endif

				if (lsDat & 0x01) 
				{
					iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] = MATRIX_GDT_RELAY_ID_A_LS;
				}
				if (lsDat & 0x02) 
				{
					iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] = MATRIX_GDT_RELAY_ID_B_LS;
				}
				if (lsDat & 0x04) 
				{
					iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] = MATRIX_GDT_RELAY_ID_C_LS;
				}
				if (lsDat & 0x08) 
				{
					iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] = MATRIX_GDT_RELAY_ID_D_LS;
				}
				if (lsDat & 0x10) 
				{
					iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] = MATRIX_GDT_RELAY_ID_ALTA_LS;
				}
				if (lsDat & 0x20) 
				{
					iarr[MATRIX_GDT_RELAY_ID_ALTB_LS-1] = MATRIX_GDT_RELAY_ID_ALTB_LS;
				}
				if (lsDat & 0x40) 
				{
					iarr[MATRIX_GDT_RELAY_ID_X_LS   -1] = MATRIX_GDT_RELAY_ID_X_LS;
				}
        	}
        }
    };
    /*************************************************************************/
    /* HVVI_MTX_PR_RELAYCLOSE END                                    		 */
    /*************************************************************************/

    /*************************************************************************/
    /* HVVI_MTX_PR_RELAYOPEN                                  				 */
    /*************************************************************************/
    class HVVI_MTX_PR_RELAYOPEN : public UTL_PROPERTY_STRUCT_PINML{
    public:
    	HVVI_MTX_PR_RELAYOPEN ()
            : UTL_PROPERTY_STRUCT_PINML
              (  MATRIX_GDT_PR_RELAYOPEN ,
                 //*************************************************************************
                 //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
                 //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
                 UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE ))
        {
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

            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());
            Core::Register &reg(hwc.getRegister());

			MatrixPinHelper pMapr;
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
				const MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);

				// Calculate SmartMatrix program table.
				int hfDat(0), hsDat(0), lsDat(0); // Open selected relays.
				if (iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] == MATRIX_GDT_RELAY_ID_A_HF)    hfDat |= 0x0100;
				if (iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] == MATRIX_GDT_RELAY_ID_B_HF)    hfDat |= 0x0200;
				if (iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] == MATRIX_GDT_RELAY_ID_C_HF)    hfDat |= 0x0400;
				if (iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] == MATRIX_GDT_RELAY_ID_D_HF)    hfDat |= 0x0800;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] == MATRIX_GDT_RELAY_ID_ALTA_HF) hfDat |= 0x1000;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] == MATRIX_GDT_RELAY_ID_ALTB_HF) hfDat |= 0x2000;

				if (strct.Mode == MATRIX_MODE_TRACKING) hsDat = lsDat = hfDat; // Track sense lines if requested.
				if (iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] == MATRIX_GDT_RELAY_ID_A_HS)    hsDat |= 0x0100;
				if (iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] == MATRIX_GDT_RELAY_ID_B_HS)    hsDat |= 0x0200;
				if (iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] == MATRIX_GDT_RELAY_ID_C_HS)    hsDat |= 0x0400;
				if (iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] == MATRIX_GDT_RELAY_ID_D_HS)    hsDat |= 0x0800;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] == MATRIX_GDT_RELAY_ID_ALTA_HS) hsDat |= 0x1000;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HS-1] == MATRIX_GDT_RELAY_ID_ALTB_HS) hsDat |= 0x2000;

				if (iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] == MATRIX_GDT_RELAY_ID_A_LS)    lsDat |= 0x0100;
				if (iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] == MATRIX_GDT_RELAY_ID_B_LS)    lsDat |= 0x0200;
				if (iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] == MATRIX_GDT_RELAY_ID_C_LS)    lsDat |= 0x0400;
				if (iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] == MATRIX_GDT_RELAY_ID_D_LS)    lsDat |= 0x0800;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] == MATRIX_GDT_RELAY_ID_ALTA_LS) lsDat |= 0x1000;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_LS-1] == MATRIX_GDT_RELAY_ID_ALTB_LS) lsDat |= 0x2000;
				if (iarr[MATRIX_GDT_RELAY_ID_X_LS-1]    == MATRIX_GDT_RELAY_ID_X_LS)    lsDat |= 0x4000;

                pMapr.setRItem(piter->GetTesterBusResourceItem());
				if (hfDat) {
					reg.setResource(pMapr.mtxRItem()); // Point to force resources.
					reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
				}
				if (hsDat) {
					reg.setResource(pMapr.hsRItem()); // Point to Hi-Sense resources.
					reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, hsDat); // Write matrix changes.
				}
				if (lsDat) {
					reg.setResource(pMapr.lsRItem()); // Point to Lo-Sense resources.
					reg.write(PHX_HVVI::SPIBUS::SMTX::RLY, lsDat); // Write matrix changes.
				}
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
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
				MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);
				//Clear out any prior data incase sv was reused.
				memset(iarr, MATRIX_GDT_RELAY_ID_NONE, (MATRIX_GDT_RELAY_ID_MAX * sizeof(MATRIX_GDT_RELAY_ID)));
				// Fill in supported relays.
				// Supported HF matrix ports.
				iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
				iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
				iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
				iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
				iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;

				// Supported HS matrix ports.
				iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
				iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
				iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
				iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
				iarr[MATRIX_GDT_RELAY_ID_ALTB_HS-1] = MATRIX_GDT_RELAY_ID_ALTB_HS;

				// Supported LS matrix ports.
				iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] = MATRIX_GDT_RELAY_ID_A_LS;
				iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] = MATRIX_GDT_RELAY_ID_B_LS;
				iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] = MATRIX_GDT_RELAY_ID_C_LS;
				iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] = MATRIX_GDT_RELAY_ID_D_LS;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] = MATRIX_GDT_RELAY_ID_ALTA_LS;
				iarr[MATRIX_GDT_RELAY_ID_ALTB_LS-1] = MATRIX_GDT_RELAY_ID_ALTB_LS;
				iarr[MATRIX_GDT_RELAY_ID_X_LS-1]    = MATRIX_GDT_RELAY_ID_X_LS;
            }
        }
    };
    /*************************************************************************/
    /* HVVI_MTX_PR_RELAYOPEN END                                    */
    /*************************************************************************/
} // end of local private namespace.
//******************************************************************
//******************************************************************

    /*************************************************************************/
    /* HVVI_MTX_PR_GET_PIN_GROUP BEGIN                                  */
    /*************************************************************************/
    class HVVI_MTX_PR_GET_PIN_GROUP : public UTL_PROPERTY_STRUCT_PINML{
    public:
        HVVI_MTX_PR_GET_PIN_GROUP ()
            : UTL_PROPERTY_STRUCT_PINML
              (  MATRIX_PR_GET_PIN_GROUP ,
                 //*************************************************************************
                 //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
                 //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
                 UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE ))
                 , m_iInstance(-1)
                 , m_resName("")
        {
        }

        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
        {
        	UTL::UTL_MATRIX_GET_PIN_GROUP_STRUCT &strct = (UTL::UTL_MATRIX_GET_PIN_GROUP_STRUCT&)value;

        	strct.PinsNames = strct.PinsNames.Erase();

        	if(m_iInstance < 0)
        		return;

        	LTXC::Core::ResourceManager &tbusRMgr(LTXC::Core::ResourceManager::Reference());
        	UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
        	int iDescriptorsCount = utlRMgr->GetDescriptorNum();
        	UTL_RESOURCE_DESCRIPTOR *pRDcr = NULL;
        	for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex)
        	{
        		UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
        		if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), UTL_HWTYPE_HVVI))
        		{
        			pRDcr = pTmpRDcr;
        		}
        	}
        	if(!pRDcr)
        		return;

        	int instance = m_iInstance;

			int instanceStart = (instance / MAX_RESOURCES_PER_CHANNEL_HVVI_PHX) * MAX_RESOURCES_PER_CHANNEL_HVVI_PHX;
			int instanceLoop = instanceStart + MAX_RESOURCES_PER_CHANNEL_HVVI_PHX;

			strct.Pins.Erase();
			strct.PinsNames.Resize( instanceLoop );
        	int counter = 0;
			for( int i = instanceStart; i < instanceLoop; ++i, ++counter )
			{
				UTL::StringS strName = pRDcr->GetResourceNameFromInstance( i );

				Core::Resource  myRsrc(strName);
				int resTbl(utl_PinSRec::Lookup(myRsrc.getFirstResourceItem()).GetResource());
				strct.Pins += UTL_GetPinMLFromResources(&resTbl,1);
        
        UTL::StringS pinName = utl_PinSRec::Lookup(myRsrc.getFirstResourceItem()).GetPinName();
				strct.PinsNames[counter] = pinName;
			}
        }

        inline void SetInstance( int a_iInstance ){ m_iInstance = a_iInstance; }
        inline void SetResName( const UTL::StringS &a_resName ){ m_resName = a_resName; }

    private:
        int m_iInstance;
		UTL::StringS m_resName;
    };
    /*************************************************************************/
    /* HVVI_MTX_PR_GET_PIN_GROUP END                                    */
    /*************************************************************************/

    /*************************************************************************/
    /* HVVI_MTX_PR_SET_CURRENT_PIN BEGIN                                  */
    /*************************************************************************/
    class HVVI_MTX_PR_SET_CURRENT_PIN : public UTL_PROPERTY_STRING_S1D{
    public:
    	HVVI_MTX_PR_SET_CURRENT_PIN ()
            : UTL_PROPERTY_STRING_S1D
              (  MATRIX_PR_SET_CURRENT_PIN ,
                 //*************************************************************************
                 //**** MATRIX driver cannot be threaded due to shared segmentBus / matrixBus topology.
                 //**** Changing to support this requires usage of the TesterBus::HwStateIterator by the properyManager.
                 UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE ))
        {
        }

        void Write (const UTL::StringS1D& value)
        {
        	UTL::StringS strVal = value[0];
        	unsigned int instance;
        	_myatoi(strVal, instance);
        	int iInstance = (int)instance;
        	UTL::StringS resName = value[1];
        	if (g_pHVVIPRGetPinGroup)
        	{
        		g_pHVVIPRGetPinGroup->SetInstance(iInstance);
        		g_pHVVIPRGetPinGroup->SetResName(resName);
        	}
        }
    };
    /*************************************************************************/
    /* HVVI_MTX_PR_SET_CURRENT_PIN END                                    */
    /*************************************************************************/

int HVVI_MTX_DRIVER::hwType = 0;

// HVVI_MTX_DRIVER class
// driver name is the unique driver directory name
HVVI_MTX_DRIVER::HVVI_MTX_DRIVER() :
    UTL_DRIVER("hvvi_mtx", "matrix", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    hwType = RegisterHardwareType(UTL_HWTYPE_HVVI);
}

void HVVI_MTX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME);
#ifdef DEBUG_HVVI_MTX
    std::cout << "HVVI_MTX_DRIVER::SetBoardIDs " << BOARD_NAME << OkayToUnload << std::endl;
#endif
}

void HVVI_MTX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event) {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        // turn off (open) all matrix
        // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
        openMatrixHwRlys(Core::Resource("HVVI_MtxHw")); // get all the resources for the matrix
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        break;
    case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
        // turn off (open) all matrix
        openMatrixHwRlys(Core::Resource("HVVI_MtxHw")); // get all the resources for the matrix
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
    default:
        break;
    }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_hvvi_mtx_driver_instance()
{
    static UTL_DRIVER *mtxDriver = new HVVI_MTX_DRIVER(); // Compiler will make this thread safe 1-time execution.
    return mtxDriver;
}

void HVVI_MTX_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    int maxResources = (40/*LTXC::MAX_PHYSICAL_SLOTS_PER_BUCKET*/ * LTXC::MAX_CHANNELS_PER_BOARD_HVVI);

    UTL_DRIVER::Initialize( mode );

    Core::Resource hvvixRsrcs("PHX_HVVI");
    if (hvvixRsrcs.any())
        hvvix_indexer.SetTypeInfo(hvvixRsrcs.getInstrTypeInfo());
    hvviIndexer = &hvvix_indexer;

	// Register properties here.
    RegisterProperty(new HVVI_MTX_PR_PATH_CONNECT());
    RegisterProperty(new HVVI_MTX_PR_LEAF_OPEN_CLOSE());
    RegisterProperty(new HVVI_MTX_PR_INITIALIZE());
    RegisterProperty(new HVVI_MTX_PR_SET_CURRENT_PIN());
    RegisterProperty(g_pHVVIPRGetPinGroup = new HVVI_MTX_PR_GET_PIN_GROUP());
    RegisterProperty(new HVVI_MTX_PR_RELAYCLOSE());
    RegisterProperty(new HVVI_MTX_PR_RELAYOPEN());
    RegisterProperty(HVVIMTXPRRelayState = new HVVI_MATRIX_PR_STATE(maxResources));

    // register the GDT instrument for the hardware type
    RegisterGDTInstrument(new HVVI_MTX_GDT_Instrument(hwType));

    // get pointer to the property manager
    HVVIMtxPropMan = GetPropertyManager();
}

void HVVI_MTX_GDT_Instrument::InitializeSpecific()
{
    // register the GDT panel for the hardware type
    RegisterPanel("hvvi_mtx", /* MATRIX_GDT_PANEL_MAIN */0, new UTL_GDT_PANEL("GDT_HVVI_MTX_Link", "hvvi_mtx.xml", "hvvi_mtx", GetHardwareType()));
}
