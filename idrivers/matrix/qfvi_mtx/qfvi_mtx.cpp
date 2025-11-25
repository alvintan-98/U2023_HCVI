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
// MATRIX driver for QFVI on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include <UnisonDriver.h>
#include "qfvi_mtx.h"
#include "target_name.h"   // SPR 134936 -- this is in the $CUSTOMER_DIR/include
#include "utl_PinML.h"

#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_qfvi/QFVI_MatrixDefines.h"
#include "XDB/Phoenix/derived/registers/QFVI.h"
#include "xseries_qfvi/QFVIGlobals.h"

//#include "config/infrastructures/PhxInfrastruc/globals/UTLPHXResource.h" // including globals/UTLPHXHelpers.h

//#define DEBUG_QFVI_MTX

using namespace LTXC;

UTL_PROPERTY_MANAGER *QFVIMtxPropMan = NULL;

#define MAX_PHYSICAL_SLOTS_PER_BUCKET (20)  //
#define MAX_CHANNELS_PER_BOARD_QFVI_PHX (8) // 8 physical channels per QFVI board
#define MAX_HIGH_RESOURCES_PER_CHANNEL_QFVI_PHX (6) // 6 high resources per QFVI channel
#define MAX_LOW_RESOURCES_PER_CHANNEL_QFVI_PHX (6)  // 6 low resources  per QFVI channel
#define OEM_TOTAL_SLOTS     (4 * 32)

#define MAX_RESOURCES_PER_CHANNEL_QFVI_PHX (6)

class QFVI_MTX_PR_GET_PIN_GROUP;

QFVI_MTX_PR_GET_PIN_GROUP *g_pQFVIPRGetPinGroup(NULL);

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
	// Pin/Cache indexer for the OSPREY/DiamondX QFVIx instrument.
	//  This has multiple dut connections for every instrument channel.
	//  The default UTL_Resource has 96 instances per board, which really only has 8 channels.
	//   This object handles this mapping.
	class QFVIxPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
		const Core::InstrumentTypeInfo &_typeInfo;
	public:
		QFVIxPinIndexer(const Core::InstrumentTypeInfo &tInfo): _typeInfo(tInfo) {}
		~QFVIxPinIndexer() {}

		static int ItemsPerInstr() {
			return Phoenix::QFVI_MatrixDefines::ChanSize;
		}

		int GetPinInstance(const utl_PinSRec &ps) const {
			const Core::ResourceItem &rItem(ps.GetTesterBusResourceItem());
			int instance(Phoenix::QFVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
			instance += (rItem.getInstrInfo().getInstanceIndex() * ItemsPerInstr());
			return instance;
		}

		int GetNumInstances(int numInstances) const {
			int num(_typeInfo.getInstrumentList().size() * ItemsPerInstr());
			return num;  // Num Cache items is NumBoards * ItemsPerInstrument.
		}

	private: // Disallow copies of any kind;
		QFVIxPinIndexer(const QFVIxPinIndexer&);
		QFVIxPinIndexer &operator=(const QFVIxPinIndexer&);
	};
	const UTL_PROPERTY_PINBASE_INDEXER *qfviIndexer(&UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
// *****************************************************
}

//******************************************************************
//* Local private namespace for our driver properties.
namespace {
    char const IU_NAME[] = "qfvi_mtx";
    char const BOARD_NAME[] = "PHX_QFVI";

	typedef std::map <int, unsigned> DmaRsltMap;

    // Classes used to create the MATRIX GDT panels and enumerations.
    class QFVI_MTX_GDT_Instrument : public MATRIX_GDT_Instrument
    {
    public:
        QFVI_MTX_GDT_Instrument(int hwtype) :
            MATRIX_GDT_Instrument(hwtype) {}
        ~QFVI_MTX_GDT_Instrument() {}

        void InitializeSpecific();
    };


    //******************************************
    void openMatrixHwRlys(const Core::SitelessHwResource &mtxRsrcs){

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        Core::SitelessHwResource allSenseRsrcs(Core::Resource("QFVI_MtxHw_Sense")); // all sense resources.
		Core::SitelessHwResource nsRsrc;
        Core::SitelessHwResource tmpRsrc;
        for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
#ifdef DEBUG_QFVI_MTX
            const LTXC::Core::InstrumentInfo &iInfo(segItr.getInstrInfo());
            std::cout<<" Initializing HW QFVI MATRIX Slot: "<<segItr.getSlotId()<<" "<<iInfo<<std::endl;
#endif
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            tmpRsrc = nsRsrc;
            tmpRsrc &= allSenseRsrcs;
            reg.setResource(tmpRsrc); // Point to all sense relays 
            reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, 0xff00); // Open sense relays first.
            reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).

            reg.setResource(nsRsrc); // Point to all relays 
            reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, 0xff00); // Now open everything.

            // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        }
    }

    class MatrixPinHelper {
        const Core::ResourceItem *_iRItem;
        const Core::ResourceItem *_hfRItem;
        const Core::ResourceItem *_hsRItem;
        const Core::ResourceItem *_lfRItem;
        const Core::ResourceItem *_lsRItem;
        int iRelId, mRelId, bsRsrc;

    public:
        MatrixPinHelper(): 
            _iRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _hfRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _hsRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _lfRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _lsRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            iRelId(-1), mRelId(-1), bsRsrc(0) { }
        ~MatrixPinHelper() { }

        void setRItem(const Core::ResourceItem &rItm) {
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            _iRItem = &rItm; 
            iRelId = rItm.getInstrRelativeId();
            bsRsrc = rItm.getInstrInfo().getBaseRsrc();
			mRelId = Phoenix::QFVI_MatrixDefines::calcMatrixId(iRelId);
			int mBas(mRelId + bsRsrc);
			if (isLowForce()) mBas -= Phoenix::QFVI_MatrixDefines::HLRsrcOffs;
			_hfRItem = &rMgr.getResourceItem(mBas);
			_hsRItem = &rMgr.getResourceItem(mBas + Phoenix::QFVI_MatrixDefines::FSRsrcOffs);
			mBas += Phoenix::QFVI_MatrixDefines::HLRsrcOffs;
			_lfRItem = &rMgr.getResourceItem(mBas);
			_lsRItem = &rMgr.getResourceItem(mBas + Phoenix::QFVI_MatrixDefines::FSRsrcOffs);
        }

        const Core::ResourceItem &insRItem() const { return *_iRItem; }
        const Core::ResourceItem &mtxRItem() const { return isLowForce() ? *_lfRItem : *_hfRItem; }
        const Core::ResourceItem &snsRItem() const { return isLowForce() ? *_lsRItem : *_hsRItem; }
        const Core::ResourceItem &hfRItem()  const { return *_hfRItem; }
        const Core::ResourceItem &hsRItem()  const { return *_hsRItem; }
        const Core::ResourceItem &lfRItem()  const { return *_lfRItem; }
        const Core::ResourceItem &lsRItem()  const { return *_lsRItem; }

        int   rlyData() const { return Phoenix::QFVI_MatrixDefines::calcRlyData(iRelId); }
        int  mtxRelId() const { return mRelId; }
        int  baseRsrc() const { return bsRsrc; }

        bool isLowForce() const { return Phoenix::QFVI_MatrixDefines::isLoForce(iRelId); }

    private: // Disallow copies of any kind;
        MatrixPinHelper(const MatrixPinHelper&);
        MatrixPinHelper &operator=(const MatrixPinHelper&);
    };

    /*************************************************************************/
    /* QFVI_MATRIX_PR_STATE BEGIN                                    */
    /*************************************************************************/
    class QFVI_MATRIX_PR_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::MATRIX_PATH>
    {
    public:
        QFVI_MATRIX_PR_STATE ( int maxResources ):
            UTL_PROPERTY_ENUM_PM1D<UTL::MATRIX_PATH> (
                MATRIX_PR_STATE, UTL_PROPERTY_CACHE_ONLY,
                maxResources, MATRIX_PATH_A_HF, *qfviIndexer)
        {
            AddConstraint(MATRIX_PATH_A_HF);    //    1
            AddConstraint(MATRIX_PATH_B_HF);    //    2
            AddConstraint(MATRIX_PATH_C_HF);    //    4
            AddConstraint(MATRIX_PATH_D_HF);    //    8
            AddConstraint(MATRIX_PATH_ALTA_HF); //   16
            AddConstraint(MATRIX_PATH_ALTB_HF); //   32
            AddConstraint(MATRIX_PATH_A_LF);    //   64
            AddConstraint(MATRIX_PATH_B_LF);    //  128
            AddConstraint(MATRIX_PATH_C_LF);    //  256
            AddConstraint(MATRIX_PATH_D_LF);    //  512
            AddConstraint(MATRIX_PATH_ALTA_LF); // 1024
            AddConstraint(MATRIX_PATH_ALTB_LF); // 2048
        }
    } *QFVIMTXPRRelayState;

    /*************************************************************************/
    /* QFVI_MTX_PR_PATH_CONNECT BEGIN                                     */
    /*************************************************************************/
    class QFVI_MTX_PR_PATH_CONNECT: public UTL_PROPERTY_STRUCT_PINML{
    public:
        QFVI_MTX_PR_PATH_CONNECT ()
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

			bool progF(true); // Default to tracking mode.
			bool progS(true);
			enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];
			switch (cmode) {
			case MATRIX_MODE_LOSENSE_ONLY: return; // Quietly skip operation, does not apply
			case MATRIX_MODE_FORCE_ONLY:   progF=true;  progS=false; break;
			case MATRIX_MODE_SENSE_ONLY:   progF=false; progS=true;  break;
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

#ifdef DEBUG_QFVI_MTX
            std::cout << "QFVI_MTX_PR_PATH_CONNECT " << (doOverlay ? "Overlay" : "") <<", mode="<<cmode<< std::endl;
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
                    int aRelId(Phoenix::QFVI_MatrixDefines::calcInstrRelId(pinA.mtxRelId(),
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

                if (progS) {
					tmpRsrc   = pinA.snsRItem();
					snsRsrcs |= tmpRsrc;         // Build up sense rsrcs separately.
				}
                else tmpRsrc  = rMgr.getNullResourceItem();
                if (progF) tmpRsrc |= pinA.mtxRItem();

                int rlyData(pinA.rlyData());
                rlyData |= (pinB.rlyData()); // Or in PinB relay control.
                mtxRelayData.assign(tmpRsrc,rlyData);
                mtxRsrcs |= tmpRsrc; // MtxRsrc is both force / sense.
                // *******
                if (progF)
                {
                	int instance = qfviIndexer->GetPinInstance( *piter );
                	unsigned int pin_state = QFVIMTXPRRelayState->GetCache (instance);
                	rlyData &=  0x3f;
                	if (pinA.isLowForce())
                		rlyData = rlyData << 6;
                	if (doOverlay)
                		pin_state |= rlyData;
                	else
                		pin_state = rlyData;// Create a unique path

                	QFVIMTXPRRelayState->SetCache (instance, pin_state); // update cache
                }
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
                        reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' sense relays.
                    }
                    reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
                }
                // Now open the force relays.
                for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
					nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                    for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                        reg.setResource(valItr.getResource()); // Point to force resources.
                        int openOtherRlys(~valItr.data() & 0xff00); // OpenData = invert of program control with data = 0.
                        reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' force relays.
                    }
                    reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
                }
            }
            // Close the requested path. Overlay or new path mode. Force relays first.
			tmpRsrc  = mtxRsrcs;
			tmpRsrc -= snsRsrcs; // Program force only.
            for(Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to force resources.
                    reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, valItr.data()); // Close force relays.
                }
                reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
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
                    reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, valItr.data()); // Close sense relays.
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
            DmaRsltMap resultMap;
			if (cmode != MATRIX_MODE_LOSENSE_ONLY) { // Skip if LOSense only, it does not apply.
				Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read (siteless), PinSRec iter handles selected site(s).
				for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
					utl_PinSRec othrPin(othrPins.GetPinRec(piter->GetSite(), piter->GetPinIndex()));

					pinA.setRItem(piter->GetTesterBusResourceItem());
					pinB.setRItem(othrPin.GetTesterBusResourceItem());
					if (&pinA.mtxRItem() == &pinB.mtxRItem()) { // Only read if same node, otherwise result is always no-connect.
						if (cmode == MATRIX_MODE_SENSE_ONLY) 
							rdRsrcs |= pinA.snsRItem(); 
						else 
							rdRsrcs |= pinA.mtxRItem(); // default is Hi-Force.
					}
				}

				Core::SitelessHwResource nsRsrc;
				Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
				for(Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
					nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
					for(Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
						dmaBuff.setResource(*rIter);
						dmaBuff.postRead(PHX_QFVI::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
					}
					dmaBuff.doDma();
					dmaBuff.clear();
				}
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
					if (cmode == MATRIX_MODE_SENSE_ONLY)
						actItr = resultMap.find(pinA.snsRItem().getRsrcNum());

					if ((actItr != resultMap.end()) && ((((actItr->second & expData) ^ expData) & 0xff) == 0))
                        *viter = CONNECT_ON;
                    else 
                        *viter = CONNECT_OFF;
                }
            }
#ifdef DEBUG_QFVI_MTX
            std::cout << "QFVI_MTX_PR_PATH_GetCONNECT value=" << st.State <<", mode="<<cmode<< std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* QFVI_MTX_PR_PATH_CONNECT END                                       */
    /*************************************************************************/

    /*************************************************************************/
    /* QFVI_MTX_PR_LEAF_OPEN_CLOSE BEGIN                                  */
    /*************************************************************************/
    class QFVI_MTX_PR_LEAF_OPEN_CLOSE: public UTL_PROPERTY_STRUCT_PINML{
    public:
        QFVI_MTX_PR_LEAF_OPEN_CLOSE ()
            : UTL_PROPERTY_STRUCT_PINML 
              (  MATRIX_PR_LEAF_OPEN_CLOSE , 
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
            bool openLeaf = (st.State[*(ActiveSites.Begin())][0] == CONNECT_OFF);

			bool progF(true); // Default to tracking mode.
			bool progS(true);
			enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];
			switch (cmode) {
			case MATRIX_MODE_LOSENSE_ONLY: return; // Quietly skip operation, does not apply
			case MATRIX_MODE_FORCE_ONLY:   progF=true;  progS=false; break;
			case MATRIX_MODE_SENSE_ONLY:   progF=false; progS=true;  break;
			default: break;
			}

#ifdef DEBUG_QFVI_MTX
            std::cout << "QFVI_MTX_PR_LEAF_OPEN_CLOSE "<< (openLeaf?"Open":"Close") <<"leaf, mode="<<cmode<< std::endl;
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

                if (progS) {
					tmpRsrc   = pinA.snsRItem();
					snsRsrcs |= tmpRsrc;         // Build sense rlys separately.
				}
				else tmpRsrc  = rMgr.getNullResourceItem();
                if (progF) tmpRsrc |= pinA.mtxRItem();

                int rlyData(pinA.rlyData());
                int rlyData1 = rlyData;
                if (openLeaf) rlyData &= 0xff00; // Clear close bits to open
                mtxRelayData.assign(tmpRsrc,rlyData);
                mtxRsrcs |= tmpRsrc;
                //*******
                if (progF)
                {
                	int instance = qfviIndexer->GetPinInstance( *piter );
                	unsigned int pin_state = QFVIMTXPRRelayState->GetCache (instance);
                	rlyData1 &=  0x3f;
                	if (pinA.isLowForce())
                		rlyData1 = rlyData1 << 6;
                	if (!openLeaf)
                		pin_state |= rlyData1;  // connect
                	else
                		pin_state &= ~rlyData1;   // disconnect this relay

                	QFVIMTXPRRelayState->SetCache (instance, pin_state);
                }
                //*******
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
                    reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, valItr.data()); // Trigger change.
                }
				if (tmpRsrc.any())
					reg.write(PHX_QFVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
            }
            // Now point to all resources.
            for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to resources.
                    reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, valItr.data()); // Trigger change.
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
			DmaRsltMap resultMap;
			if (cmode != MATRIX_MODE_LOSENSE_ONLY) { // Skip if LOSense onlye, it does not apply.
				Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read (siteless), PinSRec iter handles selected site(s).
				for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
					pinA.setRItem(piter->GetTesterBusResourceItem());
					if (cmode == MATRIX_MODE_SENSE_ONLY)
						rdRsrcs |= pinA.snsRItem();
					else
						rdRsrcs |= pinA.mtxRItem(); // Default is force connection
				}

				Core::SitelessHwResource nsRsrc;
				Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
				for(Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
					nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
					for(Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
						dmaBuff.setResource(*rIter);
						dmaBuff.postRead(PHX_QFVI::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
					}
					dmaBuff.doDma();
					dmaBuff.clear();
				}
			}

            // Decode data read for connection Status.
            utl_IPinMLIter piter;
            utl_IRWEnumM1DIter viter(st.State, piter);
            for(piter = pins.Begin(); !piter.End(); ++piter) {
                pinA.setRItem(piter->GetTesterBusResourceItem());
                unsigned int expData(pinA.rlyData());
				DmaRsltMap::iterator actItr(resultMap.find(pinA.mtxRItem().getRsrcNum()));
				if (cmode == MATRIX_MODE_SENSE_ONLY)
					actItr = resultMap.find(pinA.snsRItem().getRsrcNum());

				if ((actItr != resultMap.end()) && ((((actItr->second & expData) ^ expData) & 0xff) == 0))
                    *viter = CONNECT_ON;
                else 
                    *viter = CONNECT_OFF;
            }
#ifdef DEBUG_QFVI_MTX
            //	std::cout << "QFVI_MTX_PR_LEAF_GetCONNECT value=" << value <<", mode="<<cmode<< std::endl;
            std::cout << "QFVI_MTX_PR_LEAF_GetCONNECT value=" <<", mode="<<cmode<< std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* QFVI_MTX_PR_LEAF_OPEN_CLOSE END                                    */
    /*************************************************************************/

    /*************************************************************************/
    /* QFVI_MTX_PR_INITIALIZE BEGIN                                              */
    /*************************************************************************/
    class QFVI_MTX_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
    {
    public:

        QFVI_MTX_PR_INITIALIZE ()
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
                mtxRsrcs |= pinA.snsRItem();
                if (!pinA.isLowForce()) {  // Assure low side tracking resources are included.
                    mtxRsrcs |= pinA.lfRItem();
                    mtxRsrcs |= pinA.lsRItem();
                }
            }
            openMatrixHwRlys(mtxRsrcs); // Initialize the referenced resources.

            // update the cache
        	for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter)
        	{
        		int instance = qfviIndexer->GetPinInstance( *piter );
        		QFVIMTXPRRelayState->SetCache (instance, 0x0);  //  HF, LF
        	}

#ifdef DEBUG_QFVI_MTX
            std::cout << "QFVI_MTX_PR_INITIALIZE Write value=" << value << std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* QFVI_MTX_PR_INITIALIZE END                                                */
    /*************************************************************************/

    /*************************************************************************/
    /* QFVI_MTX_PR_RELAYCLOSE                                  				 */
    /*************************************************************************/
    class QFVI_MTX_PR_RELAYCLOSE : public UTL_PROPERTY_STRUCT_PINML{
    public:
        QFVI_MTX_PR_RELAYCLOSE ()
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
				int hfDat(0), lfDat(0), hsDat(0), lsDat(0); // Close selected relays.
				if (iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] == MATRIX_GDT_RELAY_ID_A_HF)    hfDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] == MATRIX_GDT_RELAY_ID_B_HF)    hfDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] == MATRIX_GDT_RELAY_ID_C_HF)    hfDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] == MATRIX_GDT_RELAY_ID_D_HF)    hfDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] == MATRIX_GDT_RELAY_ID_ALTA_HF) hfDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] == MATRIX_GDT_RELAY_ID_ALTB_HF) hfDat |= 0x2020;

				if (iarr[MATRIX_GDT_RELAY_ID_A_LF   -1] == MATRIX_GDT_RELAY_ID_A_LF)    lfDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_LF   -1] == MATRIX_GDT_RELAY_ID_B_LF)    lfDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_LF   -1] == MATRIX_GDT_RELAY_ID_C_LF)    lfDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_LF   -1] == MATRIX_GDT_RELAY_ID_D_LF)    lfDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_LF-1] == MATRIX_GDT_RELAY_ID_ALTA_LF) lfDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_LF-1] == MATRIX_GDT_RELAY_ID_ALTB_LF) lfDat |= 0x2020;

				if (strct.Mode == MATRIX_MODE_TRACKING) hsDat = hfDat, lsDat = lfDat; // Track sense lines if requested.
				if (iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] == MATRIX_GDT_RELAY_ID_A_HS)    hsDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] == MATRIX_GDT_RELAY_ID_B_HS)    hsDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] == MATRIX_GDT_RELAY_ID_C_HS)    hsDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] == MATRIX_GDT_RELAY_ID_D_HS)    hsDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] == MATRIX_GDT_RELAY_ID_ALTA_HS) hsDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HS-1] == MATRIX_GDT_RELAY_ID_ALTB_HS) hsDat |= 0x2020;

				if (iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] == MATRIX_GDT_RELAY_ID_A_LS)    lsDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] == MATRIX_GDT_RELAY_ID_B_LS)    lsDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] == MATRIX_GDT_RELAY_ID_C_LS)    lsDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] == MATRIX_GDT_RELAY_ID_D_LS)    lsDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] == MATRIX_GDT_RELAY_ID_ALTA_LS) lsDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_LS-1] == MATRIX_GDT_RELAY_ID_ALTB_LS) lsDat |= 0x2020;

                pMapr.setRItem(piter->GetTesterBusResourceItem());
				if (hfDat) {
					reg.setResource(pMapr.hfRItem()); // Point to hi-force resources.
					reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
				}
				if (lfDat) {
					reg.setResource(pMapr.lfRItem()); // Point to lo-force resources.
					reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, lfDat); // Write matrix changes.
				}
				if (hsDat) {
					reg.setResource(pMapr.hsRItem()); // Point to Hi-Sense resources.
					reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, hsDat); // Write matrix changes.
				}
				if (lsDat) {
					reg.setResource(pMapr.lsRItem()); // Point to Lo-Sense resources.
					reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, lsDat); // Write matrix changes.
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
        
				reg.setResource(pMapr.hfRItem());
				int hfDat(reg.read(PHX_QFVI::SPIBUS::SMTX::RLY)); // Read Hi-Force matrix node.
				if (hfDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
				if (hfDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
				if (hfDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
				if (hfDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
				if (hfDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
				if (hfDat & 0x20) iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;

				reg.setResource(pMapr.hsRItem());
				int hsDat(reg.read(PHX_QFVI::SPIBUS::SMTX::RLY)); // Read Hi-Sense matrix node.
				if (hsDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
				if (hsDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
				if (hsDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
				if (hsDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
				if (hsDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
				if (hsDat & 0x20) iarr[MATRIX_GDT_RELAY_ID_ALTB_HS-1] = MATRIX_GDT_RELAY_ID_ALTB_HS;

				reg.setResource(pMapr.lfRItem());
				int lfDat(reg.read(PHX_QFVI::SPIBUS::SMTX::RLY)); // Read Lo-Force matrix node.
				if (lfDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_LF   -1] = MATRIX_GDT_RELAY_ID_A_LF;
				if (lfDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_LF   -1] = MATRIX_GDT_RELAY_ID_B_LF;
				if (lfDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_LF   -1] = MATRIX_GDT_RELAY_ID_C_LF;
				if (lfDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_LF   -1] = MATRIX_GDT_RELAY_ID_D_LF;
				if (lfDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_LF-1] = MATRIX_GDT_RELAY_ID_ALTA_LF;
				if (lfDat & 0x20) iarr[MATRIX_GDT_RELAY_ID_ALTB_LF-1] = MATRIX_GDT_RELAY_ID_ALTB_LF;

				reg.setResource(pMapr.lsRItem());
				int lsDat(reg.read(PHX_QFVI::SPIBUS::SMTX::RLY)); // Read Lo-Sense matrix node.
				if (lsDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] = MATRIX_GDT_RELAY_ID_A_LS;
				if (lsDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] = MATRIX_GDT_RELAY_ID_B_LS;
				if (lsDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] = MATRIX_GDT_RELAY_ID_C_LS;
				if (lsDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] = MATRIX_GDT_RELAY_ID_D_LS;
				if (lsDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] = MATRIX_GDT_RELAY_ID_ALTA_LS;
				if (lsDat & 0x20) iarr[MATRIX_GDT_RELAY_ID_ALTB_LS-1] = MATRIX_GDT_RELAY_ID_ALTB_LS;
        	}
        }
    };
    /*************************************************************************/
    /* QFVI_MTX_PR_RELAYCLOSE END                                    		 */
    /*************************************************************************/

    /*************************************************************************/
    /* QFVI_MTX_PR_RELAYOPEN                                  				 */
    /*************************************************************************/
    class QFVI_MTX_PR_RELAYOPEN : public UTL_PROPERTY_STRUCT_PINML{
    public:
    	QFVI_MTX_PR_RELAYOPEN ()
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
				int hfDat(0), lfDat(0), hsDat(0), lsDat(0); // Open selected relays.
				if (iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] == MATRIX_GDT_RELAY_ID_A_HF)    hfDat |= 0x0100;
				if (iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] == MATRIX_GDT_RELAY_ID_B_HF)    hfDat |= 0x0200;
				if (iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] == MATRIX_GDT_RELAY_ID_C_HF)    hfDat |= 0x0400;
				if (iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] == MATRIX_GDT_RELAY_ID_D_HF)    hfDat |= 0x0800;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] == MATRIX_GDT_RELAY_ID_ALTA_HF) hfDat |= 0x1000;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] == MATRIX_GDT_RELAY_ID_ALTB_HF) hfDat |= 0x2000;

				if (iarr[MATRIX_GDT_RELAY_ID_A_LF   -1] == MATRIX_GDT_RELAY_ID_A_LF)    lfDat |= 0x0100;
				if (iarr[MATRIX_GDT_RELAY_ID_B_LF   -1] == MATRIX_GDT_RELAY_ID_B_LF)    lfDat |= 0x0200;
				if (iarr[MATRIX_GDT_RELAY_ID_C_LF   -1] == MATRIX_GDT_RELAY_ID_C_LF)    lfDat |= 0x0400;
				if (iarr[MATRIX_GDT_RELAY_ID_D_LF   -1] == MATRIX_GDT_RELAY_ID_D_LF)    lfDat |= 0x0800;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_LF-1] == MATRIX_GDT_RELAY_ID_ALTA_LF) lfDat |= 0x1000;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_LF-1] == MATRIX_GDT_RELAY_ID_ALTB_LF) lfDat |= 0x2000;

				if (strct.Mode == MATRIX_MODE_TRACKING) hsDat = hfDat, lsDat = lfDat; // Track sense lines if requested.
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

                pMapr.setRItem(piter->GetTesterBusResourceItem());
				if (hfDat) {
					reg.setResource(pMapr.hfRItem()); // Point to hi-force resources.
					reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
				}
				if (lfDat) {
					reg.setResource(pMapr.lfRItem()); // Point to lo-force resources.
					reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, lfDat); // Write matrix changes.
				}
				if (hsDat) {
					reg.setResource(pMapr.hsRItem()); // Point to Hi-Sense resources.
					reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, hsDat); // Write matrix changes.
				}
				if (lsDat) {
					reg.setResource(pMapr.lsRItem()); // Point to Lo-Sense resources.
					reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, lsDat); // Write matrix changes.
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

			MatrixPinHelper pMapr;
            // Fill in supported state for each requested pin.
			for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); piter++) {
				MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);
				//Clear out any prior data incase sv was reused.
				memset(iarr, MATRIX_GDT_RELAY_ID_NONE, (MATRIX_GDT_RELAY_ID_MAX * sizeof(MATRIX_GDT_RELAY_ID)));
        
				pMapr.setRItem(piter->GetTesterBusResourceItem());
				// Fill in supported relays.
				iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
				iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
				iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
				iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
				iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;

				iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
				iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
				iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
				iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
				iarr[MATRIX_GDT_RELAY_ID_ALTB_HS-1] = MATRIX_GDT_RELAY_ID_ALTB_HS;

				iarr[MATRIX_GDT_RELAY_ID_A_LF   -1] = MATRIX_GDT_RELAY_ID_A_LF;
				iarr[MATRIX_GDT_RELAY_ID_B_LF   -1] = MATRIX_GDT_RELAY_ID_B_LF;
				iarr[MATRIX_GDT_RELAY_ID_C_LF   -1] = MATRIX_GDT_RELAY_ID_C_LF;
				iarr[MATRIX_GDT_RELAY_ID_D_LF   -1] = MATRIX_GDT_RELAY_ID_D_LF;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_LF-1] = MATRIX_GDT_RELAY_ID_ALTA_LF;
				iarr[MATRIX_GDT_RELAY_ID_ALTB_LF-1] = MATRIX_GDT_RELAY_ID_ALTB_LF;

				iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] = MATRIX_GDT_RELAY_ID_A_LS;
				iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] = MATRIX_GDT_RELAY_ID_B_LS;
				iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] = MATRIX_GDT_RELAY_ID_C_LS;
				iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] = MATRIX_GDT_RELAY_ID_D_LS;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] = MATRIX_GDT_RELAY_ID_ALTA_LS;
				iarr[MATRIX_GDT_RELAY_ID_ALTB_LS-1] = MATRIX_GDT_RELAY_ID_ALTB_LS;
			}
        }
    };
    /*************************************************************************/
    /* QFVI_MTX_PR_RELAYOPEN END                                    */
    /*************************************************************************/
} // end of local private namespace.
//******************************************************************
//******************************************************************

    /*************************************************************************/
    /* QFVI_MTX_PR_GET_PIN_GROUP BEGIN                                  */
    /*************************************************************************/
    class QFVI_MTX_PR_GET_PIN_GROUP : public UTL_PROPERTY_STRUCT_PINML{
    public:
        QFVI_MTX_PR_GET_PIN_GROUP ()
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
        		if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), UTL_HWTYPE_QFVI))
        		{
        			pRDcr = pTmpRDcr;
        		}
        	}
        	if(!pRDcr)
        		return;

        	int instance = m_iInstance;

			int instanceStart = (instance / MAX_RESOURCES_PER_CHANNEL_QFVI_PHX) * MAX_RESOURCES_PER_CHANNEL_QFVI_PHX;
			int instanceLoop = instanceStart + MAX_RESOURCES_PER_CHANNEL_QFVI_PHX * 2;
      
      int qfvi_LF_tag = (instanceStart / MAX_RESOURCES_PER_CHANNEL_QFVI_PHX) % 2;
      
			strct.Pins.Erase();
			strct.PinsNames.Resize( instanceLoop );
      
			int counter = 0;
      if (qfvi_LF_tag != 0) counter = MAX_RESOURCES_PER_CHANNEL_QFVI_PHX;
      
			for( int i = instanceStart; i < instanceLoop; ++i, ++counter )
			{
				UTL::StringS strName = pRDcr->GetResourceNameFromInstance( i );
				
				Core::Resource  myRsrc(strName);
				int resTbl(utl_PinSRec::Lookup(myRsrc.getFirstResourceItem()).GetResource());
				strct.Pins += UTL_GetPinMLFromResources(&resTbl,1);

				UTL::StringS pinName = utl_PinSRec::Lookup(myRsrc.getFirstResourceItem()).GetPinName();
				if(strName != m_resName)
					pinName = "";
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
    /* QFVI_MTX_PR_GET_PIN_GROUP END                                    */
    /*************************************************************************/

    /*************************************************************************/
    /* QFVI_MTX_PR_SET_CURRENT_PIN BEGIN                                  */
    /*************************************************************************/
    class QFVI_MTX_PR_SET_CURRENT_PIN : public UTL_PROPERTY_STRING_S1D{
    public:
    	QFVI_MTX_PR_SET_CURRENT_PIN ()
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
        	if (g_pQFVIPRGetPinGroup)
        	{
        		g_pQFVIPRGetPinGroup->SetInstance(iInstance);
        		g_pQFVIPRGetPinGroup->SetResName(resName);
        	}
        }
    };
    /*************************************************************************/
    /* QFVI_MTX_PR_SET_CURRENT_PIN END                                    */
    /*************************************************************************/


int QFVI_MTX_DRIVER::hwType = 0;

// QFVI_MTX_DRIVER class
// driver name is the unique driver directory name
QFVI_MTX_DRIVER::QFVI_MTX_DRIVER() :
    UTL_DRIVER("qfvi_mtx", "matrix", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    hwType = RegisterHardwareType("QFVI");
}

void QFVI_MTX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME);
#ifdef DEBUG_QFVI_MTX
    std::cout << "QFVI_MTX_DRIVER::SetBoardIDs " << BOARD_NAME << OkayToUnload << std::endl;
#endif
}

void QFVI_MTX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event) {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        // turn off (open) all matrix
        // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
        openMatrixHwRlys(Core::Resource("QFVI_MtxHw")); // get all the resources for the matrix
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        break;
    case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
        // turn off (open) all matrix
        openMatrixHwRlys(Core::Resource("QFVI_MtxHw")); // get all the resources for the matrix
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
    default:
        break;
    }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_qfvi_mtx_driver_instance()
{
    static UTL_DRIVER *mtxDriver = new QFVI_MTX_DRIVER(); // Compiler will make this thread safe 1-time execution.
    return mtxDriver;
}

void QFVI_MTX_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
   int maxResources = (MAX_PHYSICAL_SLOTS_PER_BUCKET * MAX_CHANNELS_PER_BOARD_QFVI_PHX *
                      (MAX_HIGH_RESOURCES_PER_CHANNEL_QFVI_PHX + MAX_LOW_RESOURCES_PER_CHANNEL_QFVI_PHX));

   UTL_DRIVER::Initialize( mode );

   Core::Resource qfvixRsrcs("PHX_QFVI");
   if (qfvixRsrcs.any())
   qfviIndexer = new QFVIxPinIndexer(qfvixRsrcs.getInstrTypeInfo());

	// Register properties here.
    RegisterProperty(new QFVI_MTX_PR_PATH_CONNECT());
    RegisterProperty(new QFVI_MTX_PR_LEAF_OPEN_CLOSE());
    RegisterProperty(new QFVI_MTX_PR_INITIALIZE());
    RegisterProperty(new QFVI_MTX_PR_SET_CURRENT_PIN());
    RegisterProperty(g_pQFVIPRGetPinGroup = new QFVI_MTX_PR_GET_PIN_GROUP());
    RegisterProperty(new QFVI_MTX_PR_RELAYCLOSE());
    RegisterProperty(new QFVI_MTX_PR_RELAYOPEN());
    RegisterProperty(QFVIMTXPRRelayState = new QFVI_MATRIX_PR_STATE(maxResources));

    // register the GDT instrument for the hardware type
    RegisterGDTInstrument(new QFVI_MTX_GDT_Instrument(hwType));

    // get pointer to the property manager
    QFVIMtxPropMan = GetPropertyManager();
}

void QFVI_MTX_GDT_Instrument::InitializeSpecific()
{
    // register the GDT panel for the hardware type
    RegisterPanel("qfvi_mtx", /* MATRIX_GDT_PANEL_MAIN */0, new UTL_GDT_PANEL("GDT_QFVI_MTX_Link", "qfvi_mtx.xml", "qfvi_mtx", GetHardwareType()));
}
