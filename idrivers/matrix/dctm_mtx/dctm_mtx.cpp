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
// MATRIX driver for DCTM on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include "UnisonDriver.h"
#include "dctm_mtx.h"
#include "target_name.h"   // SPR 134936 -- this is in the $CUSTOMER_DIR/include
#include "utl_PinML.h"

#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_dctm/DCTM_MatrixDefines.h"
#include "XDB/Phoenix/derived/registers/DCTM.h"
#include "xseries_dctm/DCTMGlobals.h"
#include "dctm_pincheck.h"

// IDrivers
#include "Dctm/Dctm.h"
#include "InitTester.h"

//#include "config/infrastructures/PhxInfrastruc/globals/UTLPHXResource.h" // including globals/UTLPHXHelpers.h

//#define DEBUG_DCTM_MTX

// pointer to unison driver object
DCTM_DRIVER  *DCTMDRV = NULL;

// pointer to sti idriver object
Dctm* DCTMIDRV = NULL;

using namespace LTXC;

UTL_PROPERTY_MANAGER *DCTMMtxPropMan = NULL;

class DCTM_MTX_PR_GET_PIN_GROUP;

DCTM_MTX_PR_GET_PIN_GROUP *g_pDCTMPRGetPinGroup(NULL);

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

inline int CONVERT_INSTANCE_BY_INST(int &instance, const UTL::StringS &strResourceName)
{
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
        return instance; // no tester type found (when no user_config)

	LTXC::Core::ResourceManager &tbusRMgr(LTXC::Core::ResourceManager::Reference());
	UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());

	if (!testerType.compare("PHX"))
	{
		int hwRsrcNum(tbusRMgr.getResourceId((const char*)strResourceName).getMask().first());
		if (hwRsrcNum >= 0)
			instance = tbusRMgr.getResourceItem(hwRsrcNum).getInstrRelativeId();
	}

	return instance;
}

//******************************************************************
//* Local private namespace for our driver properties.
namespace {

    char const IU_NAME[] = "dctm_mtx";
    char const BOARD_NAME[] = "PHX_DCTM";

	typedef std::map <int, unsigned> DmaRsltMap;

    // Classes used to create the MATRIX GDT panels and enumerations.
    class DCTM_MTX_GDT_Instrument : public MATRIX_GDT_Instrument {
    public:
        DCTM_MTX_GDT_Instrument(int hwtype, INSTR_TYPE_t instr_type) :
            MATRIX_GDT_Instrument(hwtype)
            , _instr_type(instr_type){}
        ~DCTM_MTX_GDT_Instrument() {}

        void InitializeSpecific();

    private:
        INSTR_TYPE_t _instr_type;
    };

    //******************************************
    void openMatrixHwRlys(const Core::SitelessHwResource &mtxRsrcs){

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        Core::SitelessHwResource allSenseRsrcs(Core::Resource("DCTM_MtxHw_DcS")); // all sense resources.
        Core::SitelessHwResource nsRsrc;
        Core::SitelessHwResource tmpRsrc;
        for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
#ifdef DEBUG_DCTM_MTX
            const LTXC::Core::InstrumentInfo &iInfo(segItr.getInstrInfo());
            std::cout<<" Initializing HW DCTM MATRIX Slot: "<<segItr.getSlotId()<<" "<<iInfo<<std::endl;
#endif
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
			tmpRsrc  = nsRsrc;
            tmpRsrc &= allSenseRsrcs;
            if (tmpRsrc.any()) {
                reg.setResource(tmpRsrc); // Point to all sense relays 
                reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, 0xff00); // Open sense relays first.
                reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
            }
            reg.setResource(nsRsrc); // Point to all relays 
            reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, 0xff00); // Now open everything.

            // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        }
    }

    class MatrixPinHelper {
        const Core::ResourceItem *_iRItem;
        const Core::ResourceItem *_hfRItem;
        const Core::ResourceItem *_lfRItem;
        const Core::ResourceItem *_hsRItem;
        const Core::ResourceItem *_lsRItem;
        const Core::ResourceItem *_mhRItem;
        const Core::ResourceItem *_mlRItem;
        const Core::ResourceItem *_dzRItem;
        int _iRelId, _mRelId, _bsRsrc;

    public:
        MatrixPinHelper(): 
            _iRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _hfRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _lfRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _hsRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _lsRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _mhRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _mlRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _dzRItem(&Core::ResourceManager::Reference().getNullResourceItem()),
            _iRelId(-1), _mRelId(-1), _bsRsrc(0) { }
        ~MatrixPinHelper() { }

        void setRItem(const Core::ResourceItem &rItm) {
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            _iRItem = &rItm; 
            _iRelId = rItm.getInstrRelativeId();
            _bsRsrc = rItm.getInstrInfo().getBaseRsrc();
            _mRelId = Phoenix::DCTM_MatrixDefines::calcMatrixId(_iRelId);
            
            int bsMtxHwId(_mRelId +_bsRsrc);
            int hiMtxHwId( isDiffLo() ? bsMtxHwId - Phoenix::DCTM_MatrixDefines::HLRsrcOffs : bsMtxHwId);
            int loMtxHwId(!isDiffLo() ? bsMtxHwId + Phoenix::DCTM_MatrixDefines::HLRsrcOffs : bsMtxHwId);

            if (isAcMeas() || isDcMeas()) {
                _mhRItem = &rMgr.getResourceItem(hiMtxHwId);
                _mlRItem = &rMgr.getResourceItem(loMtxHwId);

                _hfRItem = &rMgr.getNullResourceItem();  
                _lfRItem = &rMgr.getNullResourceItem();
                _hsRItem = &rMgr.getNullResourceItem();
                _lsRItem = &rMgr.getNullResourceItem();
            }
            else if (isAcForce() || isDcForce()) {
                _hfRItem = &rMgr.getResourceItem(hiMtxHwId);
                _lfRItem = &rMgr.getResourceItem(loMtxHwId);
                _hsRItem = hasSense() ? &rMgr.getResourceItem(hiMtxHwId + Phoenix::DCTM_MatrixDefines::FSRsrcOffs) : &rMgr.getNullResourceItem();
                _lsRItem = hasSense() ? &rMgr.getResourceItem(loMtxHwId + Phoenix::DCTM_MatrixDefines::FSRsrcOffs) : &rMgr.getNullResourceItem();
           
                _mhRItem = &rMgr.getNullResourceItem();   
                _mlRItem = &rMgr.getNullResourceItem();
            }
            
            // Include DZ reference for GDT usage.
            int dzMtxHwId = _bsRsrc + Phoenix::DCTM_MatrixDefines::MatrixDzOffs + Phoenix::DCTM_MatrixDefines::calcChanId(_iRelId);
            _dzRItem = &rMgr.getResourceItem(dzMtxHwId);
        } 

        const Core::ResourceItem &insRItem() const { return *_iRItem; }
        const Core::ResourceItem &mtxRItem() const {       
            if (isAcMeas() || isDcMeas()) {
                return isDiffLo() ? *_mlRItem : *_mhRItem;
            }
            else {
                return isDiffLo() ? *_lfRItem : *_hfRItem;
            }
        }
        const Core::ResourceItem &snsRItem() const { return isDiffLo() ? *_lsRItem : *_hsRItem; }
        const Core::ResourceItem &hfRItem()  const { return *_hfRItem; }
        const Core::ResourceItem &lfRItem()  const { return *_lfRItem; }
        const Core::ResourceItem &hsRItem()  const { return *_hsRItem; }
        const Core::ResourceItem &lsRItem()  const { return *_lsRItem; }
        const Core::ResourceItem &mhRItem()  const { return *_mhRItem; }
        const Core::ResourceItem &mlRItem()  const { return *_mlRItem; }
        const Core::ResourceItem &dzRItem()  const { return *_dzRItem; }
        int   rlyData() const { return Phoenix::DCTM_MatrixDefines::calcRlyData(_iRelId); }
        int  mtxRelId() const { return _mRelId; }
        int instRelId() const { return _iRelId; }
        int  baseRsrc() const { return _bsRsrc; }

        bool hasSense() const { return Phoenix::DCTM_MatrixDefines::hasSense(_iRelId); }
        bool isDiffLo() const { return Phoenix::DCTM_MatrixDefines::isDiffLo(_iRelId); }
        bool isAcMeas() const { return Phoenix::DCTM_MatrixDefines::isAcMeas(_iRelId); }
        bool isDcMeas() const { return Phoenix::DCTM_MatrixDefines::isDcMeas(_iRelId); }
        bool isAcForce() const { return Phoenix::DCTM_MatrixDefines::isAcForce(_iRelId); }
        bool isDcForce() const { return Phoenix::DCTM_MatrixDefines::isDcForce(_iRelId); }

    private: // Disallow copies of any kind;
        MatrixPinHelper(const MatrixPinHelper&);
        MatrixPinHelper &operator=(const MatrixPinHelper&);
    };

    /*************************************************************************/
    /* DCTM_MTX_PR_PATH_CONNECT BEGIN                                     */
    /*************************************************************************/
    class DCTM_MTX_PR_PATH_CONNECT: public UTL_PROPERTY_STRUCT_PINML{
    public:
        DCTM_MTX_PR_PATH_CONNECT ()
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

#ifdef DEBUG_DCTM_MTX
            std::cout << "DCTM_MTX_PR_PATH_CONNECT " << (doOverlay ? "Overlay" : "") <<", mode="<<cmode<<std::endl;
#endif
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

            // Calculate SmartMatrix program table.
            MatrixPinHelper pinA, pinB;
            Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteless), PinSRec loop handles site selection.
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
                    int aRelId(Phoenix::DCTM_MatrixDefines::calcInstrRelId(pinA.mtxRelId(),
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

                if (pinA.hasSense()) { // Include sense rsrc when needed.
					if (progS) {
						tmpRsrc   = pinA.snsRItem();
						snsRsrcs |= tmpRsrc;         // Build up sense rsrcs separately.
					}
					else tmpRsrc  = rMgr.getNullResourceItem();
					if (progF) tmpRsrc |= pinA.mtxRItem();
                }
				else tmpRsrc = pinA.mtxRItem();

                int rlyData(pinA.rlyData());
                rlyData |= (pinB.rlyData()); // Or in PinB relay control.
                mtxRelayData.assign(tmpRsrc,rlyData);
                mtxRsrcs |= tmpRsrc; // MtxRsrc is both force / sense.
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
                        reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' sense relays.
                    }
                    reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
                }
                // Now open the force relays.
                for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
					nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                    for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                        reg.setResource(valItr.getResource()); // Point to force resources.
                        int openOtherRlys(~valItr.data() & 0xff00); // OpenData = invert of program control with data = 0.
                        reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' force relays.
                    }
                    reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
                }
            }
            // Close the requested path. Overlay or new path mode. Force relays first.
            for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                tmpRsrc = nsRsrc;
                tmpRsrc -= snsRsrcs; // Program force only.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to force resources.
                    reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, valItr.data()); // Close force relays.
                }
                if (snsRsrcs.hasIntersect(nsRsrc))
                    reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
                else {
                    // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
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
                    reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, valItr.data()); // Close sense relays.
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
				Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read (siteless), PinSRec iter handles selected sites.
				for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
					utl_PinSRec othrPin(othrPins.GetPinRec(piter->GetSite(), piter->GetPinIndex()));

					pinA.setRItem(piter->GetTesterBusResourceItem());
					pinB.setRItem(othrPin.GetTesterBusResourceItem());
					if (&pinA.mtxRItem() == &pinB.mtxRItem()) { // Only read if same node, otherwise result is always no-connect.
						if (pinA.hasSense() && (cmode == MATRIX_MODE_SENSE_ONLY))
							rdRsrcs |= pinA.snsRItem();
						else
							rdRsrcs |= pinA.mtxRItem(); // Default is force / single connection
					}
				}

				Core::SitelessHwResource nsRsrc;
				Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
				for(Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
					nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
					for(Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
						dmaBuff.setResource(*rIter);
						dmaBuff.postRead(PHX_DCTM::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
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
					if (pinA.hasSense() && (cmode == MATRIX_MODE_SENSE_ONLY))
						actItr = resultMap.find(pinA.snsRItem().getRsrcNum());

					if ((actItr != resultMap.end()) && ((((actItr->second & expData) ^ expData) & 0xff) == 0))
                        *viter = CONNECT_ON;
                    else 
                        *viter = CONNECT_OFF;
                }
            }
#ifdef DEBUG_DCTM_MTX
            std::cout << "DCTM_MTX_PR_PATH_GetCONNECT value=" << st.State <<", mode="<<cmode<< std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* DCTM_MTX_PR_PATH_CONNECT END                                       */
    /*************************************************************************/

    /*************************************************************************/
    /* DCTM_MTX_PR_LEAF_OPEN_CLOSE BEGIN                                  */
    /*************************************************************************/
    class DCTM_MTX_PR_LEAF_OPEN_CLOSE: public UTL_PROPERTY_STRUCT_PINML{
    public:
    public:
        DCTM_MTX_PR_LEAF_OPEN_CLOSE ()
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

#ifdef DEBUG_DCTM_MTX
            std::cout << "DCTM_MTX_PR_LEAF_OPEN_CLOSE "<< (openLeaf?"Open":"Close") <<"leaf, mode="<<cmode<< std::endl;
#endif
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

            MatrixPinHelper pinA;
            Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs to program (siteless), PinSRes loop handles site selection.
            Core::SitelessHwResource snsRsrcs; //  Sense relays
            Core::SitelessHwResource tmpRsrc;
			typedef Core::SitelessResourceMemory<int> MatrixRelayData;
			MatrixRelayData mtxRelayData; // Organize data by unique values.
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
                pinA.setRItem(piter->GetTesterBusResourceItem());

                if (pinA.hasSense()) { // Include sense rsrc when needed.
					if (progS) {
						tmpRsrc   = pinA.snsRItem();
						snsRsrcs |= tmpRsrc;         // Build sense rlys separately.
					}
					else tmpRsrc  = rMgr.getNullResourceItem();
					if (progF) tmpRsrc |= pinA.mtxRItem();
                }
                else tmpRsrc  = pinA.mtxRItem();

                int rlyData(pinA.rlyData());
                if (openLeaf) rlyData &= 0xff00; // Clear close bits to open
                mtxRelayData.assign(tmpRsrc,rlyData);
                mtxRsrcs |= tmpRsrc;
            }

            // Program HW.
			Core::SitelessHwResource nsRsrc;
            Core::Register &reg(hwc.getRegister()); 
            if (snsRsrcs.any())
                for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
					nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                    tmpRsrc = nsRsrc;
                    if (openLeaf) tmpRsrc &= snsRsrcs; // Point to sense side (open  sense first).
                    else          tmpRsrc -= snsRsrcs; // Point to force side (close force first).
                    for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
                        reg.setResource(valItr.getResource()); // Point to resources.
                        reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, valItr.data()); // Trigger change.
                    }
					if (tmpRsrc.any())
						reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
                }
            // Now point to all resources.
            for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to resources.
                    reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, valItr.data()); // Trigger change.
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
				Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read (siteless), PinSRec loop handles selected sites.
				for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
					pinA.setRItem(piter->GetTesterBusResourceItem());
					if (pinA.hasSense() && (cmode == MATRIX_MODE_SENSE_ONLY))
						rdRsrcs |= pinA.snsRItem();
					else
						rdRsrcs |= pinA.mtxRItem(); // Default is force / single connection
				}

				Core::SitelessHwResource nsRsrc;
				Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
				for(Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
					nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
					for(Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
						dmaBuff.setResource(*rIter);
						dmaBuff.postRead(PHX_DCTM::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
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
				if (pinA.hasSense() && (cmode == MATRIX_MODE_SENSE_ONLY))
					actItr = resultMap.find(pinA.snsRItem().getRsrcNum());

				if ((actItr != resultMap.end()) && ((((actItr->second & expData) ^ expData) & 0xff) == 0))
                    *viter = CONNECT_ON;
                else 
                    *viter = CONNECT_OFF;
            }
#ifdef DEBUG_DCTM_MTX
            std::cout << "DCTM_MTX_PR_LEAF_GetCONNECT value=" << value <<", mode="<<cmode<< std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* DCTM_MTX_PR_LEAF_OPEN_CLOSE END                                    */
    /*************************************************************************/

    /*************************************************************************/
    /* DCTM_MTX_PR_INITIALIZE BEGIN                                              */
    /*************************************************************************/
    class DCTM_MTX_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
    {
    public:

        DCTM_MTX_PR_INITIALIZE ()
            : UTL_PROPERTY_INT_PINML
              (MATRIX_PR_INITIALIZE, 
               UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE))
        {}

        void Write (const utl_IPinML& pins, const int& value) 
        {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
			Core::Resource sitedUserRsrcs(pins.GetFilteredTesterBusResource()); // User selection is sited.
            Core::HWContext::ResourcePusher rPusher(hwc, sitedUserRsrcs);

            MatrixPinHelper pinA;
            Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs to init.
            for(Core::RsrcItemIter rItr(sitedUserRsrcs); !rItr.atEnd(); ++rItr) {
                pinA.setRItem(rItr.getResourceItem());
                mtxRsrcs |= pinA.mtxRItem();
                if (pinA.hasSense()) // Include sense rsrc when needed.
                    mtxRsrcs |= pinA.snsRItem();
            }
            openMatrixHwRlys(mtxRsrcs); // Initialize the referenced resources.

#ifdef DEBUG_DCTM_MTX
            std::cout << "DCTM_MTX_PR_INITIALIZE Write value=" << value << std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* DCTM_MTX_PR_INITIALIZE END                                            */
    /*************************************************************************/

    /*************************************************************************/
    /* DCTM_MTX_PR_RELAYCLOSE                                  				 */
    /*************************************************************************/
    class DCTM_MTX_PR_RELAYCLOSE : public UTL_PROPERTY_STRUCT_PINML{
    public:
        DCTM_MTX_PR_RELAYCLOSE ()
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

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::Register &reg(hwc.getRegister());

			MatrixPinHelper pMapr;
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
				const MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);
				pMapr.setRItem(piter->GetTesterBusResourceItem());

				// Calculate SmartMatrix program table.
				int hfDat(0), lfDat(0), mhDat(0), mlDat(0), hsDat(0), lsDat(0), dzDat(0); // Close selected relays.
				if (iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] == MATRIX_GDT_RELAY_ID_A_HF)    hfDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] == MATRIX_GDT_RELAY_ID_B_HF)    hfDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] == MATRIX_GDT_RELAY_ID_C_HF)    hfDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] == MATRIX_GDT_RELAY_ID_D_HF)    hfDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] == MATRIX_GDT_RELAY_ID_ALTA_HF) hfDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] == MATRIX_GDT_RELAY_ID_ALTB_HF) hfDat |= 0x2020;
				if (pMapr.isAcMeas() && (hfDat & 0x1f)) hfDat |= 0x4040; // Or in MiscX for AC-Meas Node control.

				if (iarr[MATRIX_GDT_RELAY_ID_A_LF   -1] == MATRIX_GDT_RELAY_ID_A_LF)    lfDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_LF   -1] == MATRIX_GDT_RELAY_ID_B_LF)    lfDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_LF   -1] == MATRIX_GDT_RELAY_ID_C_LF)    lfDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_LF   -1] == MATRIX_GDT_RELAY_ID_D_LF)    lfDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_LF-1] == MATRIX_GDT_RELAY_ID_ALTA_LF) lfDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_LF-1] == MATRIX_GDT_RELAY_ID_ALTB_LF) lfDat |= 0x2020;
				if (pMapr.isAcMeas() && (lfDat & 0x1f)) lfDat |= 0x4040; // Or in MiscX for AC-Meas Node control.

				if (iarr[MATRIX_GDT_RELAY_ID_A_MH   -1] == MATRIX_GDT_RELAY_ID_A_MH)    mhDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_MH   -1] == MATRIX_GDT_RELAY_ID_B_MH)    mhDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_MH   -1] == MATRIX_GDT_RELAY_ID_C_MH)    mhDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_MH   -1] == MATRIX_GDT_RELAY_ID_D_MH)    mhDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_MH-1] == MATRIX_GDT_RELAY_ID_ALTA_MH) mhDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_MH-1] == MATRIX_GDT_RELAY_ID_ALTB_MH) mhDat |= 0x2020;
				if (pMapr.isAcMeas() && (mhDat & 0x1f)) mhDat |= 0x4040; // Or in MiscX for AC-Meas Node control.

				if (iarr[MATRIX_GDT_RELAY_ID_A_ML   -1] == MATRIX_GDT_RELAY_ID_A_ML)    mlDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_ML   -1] == MATRIX_GDT_RELAY_ID_B_ML)    mlDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_ML   -1] == MATRIX_GDT_RELAY_ID_C_ML)    mlDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_ML   -1] == MATRIX_GDT_RELAY_ID_D_ML)    mlDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_ML-1] == MATRIX_GDT_RELAY_ID_ALTA_ML) mlDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_ML-1] == MATRIX_GDT_RELAY_ID_ALTB_ML) mlDat |= 0x2020;
				if (pMapr.isAcMeas() && (mlDat & 0x1f)) mlDat |= 0x4040; // Or in MiscX for AC-Meas Node control.

				if (iarr[MATRIX_GDT_RELAY_ID_A_DZ   -1] == MATRIX_GDT_RELAY_ID_A_DZ)    dzDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_DZ   -1] == MATRIX_GDT_RELAY_ID_B_DZ)    dzDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_DZ   -1] == MATRIX_GDT_RELAY_ID_C_DZ)    dzDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_DZ   -1] == MATRIX_GDT_RELAY_ID_D_DZ)    dzDat |= 0x0808;

				if (pMapr.hasSense()) {
					if (strct.Mode == MATRIX_MODE_TRACKING) hsDat = hfDat, lsDat = lfDat; // Track sense lines if requested.
					if (iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] == MATRIX_GDT_RELAY_ID_A_HS)    hsDat |= 0x0101;
					if (iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] == MATRIX_GDT_RELAY_ID_B_HS)    hsDat |= 0x0202;
					if (iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] == MATRIX_GDT_RELAY_ID_C_HS)    hsDat |= 0x0404;
					if (iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] == MATRIX_GDT_RELAY_ID_D_HS)    hsDat |= 0x0808;
					if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] == MATRIX_GDT_RELAY_ID_ALTA_HS) hsDat |= 0x1010;

					if (iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] == MATRIX_GDT_RELAY_ID_A_LS)    lsDat |= 0x0101;
					if (iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] == MATRIX_GDT_RELAY_ID_B_LS)    lsDat |= 0x0202;
					if (iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] == MATRIX_GDT_RELAY_ID_C_LS)    lsDat |= 0x0404;
					if (iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] == MATRIX_GDT_RELAY_ID_D_LS)    lsDat |= 0x0808;
					if (iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] == MATRIX_GDT_RELAY_ID_ALTA_LS) lsDat |= 0x1010;
				}
				if (hfDat) {
					reg.setResource(pMapr.hfRItem()); // Point to hi-force resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
				}
				if (lfDat) {
					reg.setResource(pMapr.lfRItem()); // Point to lo-force resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, lfDat); // Write matrix changes.
				}
				if (mhDat) {
					reg.setResource(pMapr.mhRItem()); // Point to measure-high resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, mhDat); // Write matrix changes.
				}
				if (mlDat) {
					reg.setResource(pMapr.mlRItem()); // Point to measure-low resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, mlDat); // Write matrix changes.
				}
				if (hsDat) {
					reg.setResource(pMapr.hsRItem()); // Point to Hi-Sense resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, hsDat); // Write matrix changes.
				}
				if (lsDat) {
					reg.setResource(pMapr.lsRItem()); // Point to Lo-Sense resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, lsDat); // Write matrix changes.
				}
				if (dzDat) {
					reg.setResource(pMapr.dzRItem()); // Point to DZ resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, dzDat); // Write matrix changes.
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
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::Register &reg(hwc.getRegister());

            // Fill in connection state for each requested pin.
			MatrixPinHelper pMapr;
			for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); piter++) {
				MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);
                pMapr.setRItem(piter->GetTesterBusResourceItem());

				//Clear out any prior data incase sv was reused.
				memset(iarr, MATRIX_GDT_RELAY_ID_NONE, (MATRIX_GDT_RELAY_ID_MAX * sizeof(MATRIX_GDT_RELAY_ID)));

				int slot = piter->GetBoardSlot();
				int chan = mapToDctmBoardChannel(piter);
				DctmHardwareStatus *dctm_stat;
				dctm_stat = DCTMIDRV->GetBoard(slot)->GetHs();    // GetHS is method of shadow not driver

				if (pMapr.isDcMeas() || pMapr.isDcForce()) {
					long long relays = dctm_stat->channel[chan-1].dc_relays;
					if (relays & (1 << DCTM_DC_RELAY::DCTM_DC_RELAY_DSHF_BHF)) iarr[MATRIX_GDT_RELAY_ID_HF   -1] = MATRIX_GDT_RELAY_ID_HF;
					if (relays & (1 << DCTM_DC_RELAY::DCTM_DC_RELAY_DSLF_BLF)) iarr[MATRIX_GDT_RELAY_ID_LF   -1] = MATRIX_GDT_RELAY_ID_LF;
					if (relays & (1 << DCTM_DC_RELAY::DCTM_DC_RELAY_DSHS_BHS)) iarr[MATRIX_GDT_RELAY_ID_HS   -1] = MATRIX_GDT_RELAY_ID_HS;
					if (relays & (1 << DCTM_DC_RELAY::DCTM_DC_RELAY_DSLS_BLS)) iarr[MATRIX_GDT_RELAY_ID_LS   -1] = MATRIX_GDT_RELAY_ID_LS;
					if (relays & (1 << DCTM_DC_RELAY::DCTM_DC_RELAY_BMH_DMHD)) iarr[MATRIX_GDT_RELAY_ID_MH   -1] = MATRIX_GDT_RELAY_ID_MH;
					if (relays & (1 << DCTM_DC_RELAY::DCTM_DC_RELAY_BML_DMLD)) iarr[MATRIX_GDT_RELAY_ID_ML   -1] = MATRIX_GDT_RELAY_ID_ML;
					if (relays & (1 << DCTM_DC_RELAY::DCTM_DC_RELAY_DSDZ_BDZ)) iarr[MATRIX_GDT_RELAY_ID_DZ   -1] = MATRIX_GDT_RELAY_ID_DZ;
				}

				if (pMapr.isAcMeas() || pMapr.isAcForce()) {
					long long relays = dctm_stat->channel[chan-1].ac_relays;
					if (relays & (1 << DCTM_AC_RELAY::DCTM_AC_RELAY_FH_FHB)) iarr[MATRIX_GDT_RELAY_ID_HF   -1] = MATRIX_GDT_RELAY_ID_HF;
					if (relays & (1 << DCTM_AC_RELAY::DCTM_AC_RELAY_FL_FLB)) iarr[MATRIX_GDT_RELAY_ID_LF   -1] = MATRIX_GDT_RELAY_ID_LF;
					if (relays & (1 << DCTM_AC_RELAY::DCTM_AC_RELAY_MH_MHB)) iarr[MATRIX_GDT_RELAY_ID_MH   -1] = MATRIX_GDT_RELAY_ID_MH;
					if (relays & (1 << DCTM_AC_RELAY::DCTM_AC_RELAY_ML_MLB)) iarr[MATRIX_GDT_RELAY_ID_ML   -1] = MATRIX_GDT_RELAY_ID_ML;
					if (relays & (1 << DCTM_AC_RELAY::DCTM_AC_RELAY_DZ_DZB)) iarr[MATRIX_GDT_RELAY_ID_DZ   -1] = MATRIX_GDT_RELAY_ID_DZ;
				}
				
				// Calculate SmartMatrix program table.
				reg.setResource(pMapr.hfRItem());
				int hfDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read Hi-Force matrix node.
				if (hfDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
				if (hfDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
				if (hfDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
				if (hfDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
				if (hfDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
				if (pMapr.isAcMeas()) {
					if (hfDat & 0x20) iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;
					if (hfDat & 0x40) iarr[MATRIX_GDT_RELAY_ID_X_HF   -1] = MATRIX_GDT_RELAY_ID_X_HF;
				}

				reg.setResource(pMapr.lfRItem());
				int lfDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read Lo-Force matrix node.
				if (lfDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_LF   -1] = MATRIX_GDT_RELAY_ID_A_LF;
				if (lfDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_LF   -1] = MATRIX_GDT_RELAY_ID_B_LF;
				if (lfDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_LF   -1] = MATRIX_GDT_RELAY_ID_C_LF;
				if (lfDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_LF   -1] = MATRIX_GDT_RELAY_ID_D_LF;
				if (lfDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_LF-1] = MATRIX_GDT_RELAY_ID_ALTA_LF;
				if (pMapr.isAcMeas()) {
					if (lfDat & 0x20) iarr[MATRIX_GDT_RELAY_ID_ALTB_LF-1] = MATRIX_GDT_RELAY_ID_ALTB_LF;
					if (lfDat & 0x40) iarr[MATRIX_GDT_RELAY_ID_X_LF   -1] = MATRIX_GDT_RELAY_ID_X_LF;
				}

				reg.setResource(pMapr.mhRItem());
				int mhDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read Measure-High matrix node.
				if (mhDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_MH   -1] = MATRIX_GDT_RELAY_ID_A_MH;
				if (mhDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_MH   -1] = MATRIX_GDT_RELAY_ID_B_MH;
				if (mhDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_MH   -1] = MATRIX_GDT_RELAY_ID_C_MH;
				if (mhDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_MH   -1] = MATRIX_GDT_RELAY_ID_D_MH;
				if (mhDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_MH-1] = MATRIX_GDT_RELAY_ID_ALTA_MH;
				if (pMapr.isAcMeas()) {
					if (mhDat & 0x20) iarr[MATRIX_GDT_RELAY_ID_ALTB_MH-1] = MATRIX_GDT_RELAY_ID_ALTB_MH;
					if (mhDat & 0x40) iarr[MATRIX_GDT_RELAY_ID_X_MH   -1] = MATRIX_GDT_RELAY_ID_X_MH;
				}

				reg.setResource(pMapr.mlRItem());
				int mlDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read Measure-Low matrix node.
				if (mlDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_ML   -1] = MATRIX_GDT_RELAY_ID_A_ML;
				if (mlDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_ML   -1] = MATRIX_GDT_RELAY_ID_B_ML;
				if (mlDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_ML   -1] = MATRIX_GDT_RELAY_ID_C_ML;
				if (mlDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_ML   -1] = MATRIX_GDT_RELAY_ID_D_ML;
				if (mlDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_ML-1] = MATRIX_GDT_RELAY_ID_ALTA_ML;
				if (pMapr.isAcMeas()) {
					if (mlDat & 0x20) iarr[MATRIX_GDT_RELAY_ID_ALTB_ML-1] = MATRIX_GDT_RELAY_ID_ALTB_ML;
					if (mlDat & 0x40) iarr[MATRIX_GDT_RELAY_ID_X_ML   -1] = MATRIX_GDT_RELAY_ID_X_ML;
				}

				reg.setResource(pMapr.dzRItem());
				int dzDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read DZ matrix node.
				if (dzDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_DZ   -1] = MATRIX_GDT_RELAY_ID_A_DZ;
				if (dzDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_DZ   -1] = MATRIX_GDT_RELAY_ID_B_DZ;
				if (dzDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_DZ   -1] = MATRIX_GDT_RELAY_ID_C_DZ;
				if (dzDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_DZ   -1] = MATRIX_GDT_RELAY_ID_D_DZ;

				if (pMapr.hasSense()) {
					reg.setResource(pMapr.hsRItem());
					int hsDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read Hi-Sense matrix node.
					if (hsDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
					if (hsDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
					if (hsDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
					if (hsDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
					if (hsDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
				
					reg.setResource(pMapr.lsRItem());
					int lsDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read Lo-Sense matrix node.
					if (lsDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] = MATRIX_GDT_RELAY_ID_A_LS;
					if (lsDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] = MATRIX_GDT_RELAY_ID_B_LS;
					if (lsDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] = MATRIX_GDT_RELAY_ID_C_LS;
					if (lsDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] = MATRIX_GDT_RELAY_ID_D_LS;
					if (lsDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] = MATRIX_GDT_RELAY_ID_ALTA_LS;
				}
			}
        }
    };
    /*************************************************************************/
    /* DCTM_MTX_PR_RELAYCLOSE END                                    		 */
    /*************************************************************************/

    /*************************************************************************/
    /* DCTM_MTX_PR_RELAYOPEN                                  				 */
    /*************************************************************************/
    class DCTM_MTX_PR_RELAYOPEN : public UTL_PROPERTY_STRUCT_PINML{
    public:
    	DCTM_MTX_PR_RELAYOPEN ()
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

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::Register &reg(hwc.getRegister());

			MatrixPinHelper pMapr;
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
				const MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);
				pMapr.setRItem(piter->GetTesterBusResourceItem());

				// Calculate SmartMatrix program table.
				int hfDat(0), lfDat(0), mhDat(0), mlDat(0), hsDat(0), lsDat(0), dzDat(0); // Open selected relays.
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

				if (iarr[MATRIX_GDT_RELAY_ID_A_MH   -1] == MATRIX_GDT_RELAY_ID_A_MH)    mhDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_MH   -1] == MATRIX_GDT_RELAY_ID_B_MH)    mhDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_MH   -1] == MATRIX_GDT_RELAY_ID_C_MH)    mhDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_MH   -1] == MATRIX_GDT_RELAY_ID_D_MH)    mhDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_MH-1] == MATRIX_GDT_RELAY_ID_ALTA_MH) mhDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_MH-1] == MATRIX_GDT_RELAY_ID_ALTB_MH) mhDat |= 0x2020;

				if (iarr[MATRIX_GDT_RELAY_ID_A_ML   -1] == MATRIX_GDT_RELAY_ID_A_ML)    mlDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_ML   -1] == MATRIX_GDT_RELAY_ID_B_ML)    mlDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_ML   -1] == MATRIX_GDT_RELAY_ID_C_ML)    mlDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_ML   -1] == MATRIX_GDT_RELAY_ID_D_ML)    mlDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_ML-1] == MATRIX_GDT_RELAY_ID_ALTA_ML) mlDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_ML-1] == MATRIX_GDT_RELAY_ID_ALTB_ML) mlDat |= 0x2020;

				if (iarr[MATRIX_GDT_RELAY_ID_A_DZ   -1] == MATRIX_GDT_RELAY_ID_A_DZ)    dzDat |= 0x0100;
				if (iarr[MATRIX_GDT_RELAY_ID_B_DZ   -1] == MATRIX_GDT_RELAY_ID_B_DZ)    dzDat |= 0x0200;
				if (iarr[MATRIX_GDT_RELAY_ID_C_DZ   -1] == MATRIX_GDT_RELAY_ID_C_DZ)    dzDat |= 0x0400;
				if (iarr[MATRIX_GDT_RELAY_ID_D_DZ   -1] == MATRIX_GDT_RELAY_ID_D_DZ)    dzDat |= 0x0800;

				if (pMapr.hasSense()) { 
					if (strct.Mode == MATRIX_MODE_TRACKING) // Track sense lines if requested.
						hsDat = hfDat & 0xff00, lsDat = lfDat & 0xff00; 
					if (iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] == MATRIX_GDT_RELAY_ID_A_HS)    hsDat |= 0x0100;
					if (iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] == MATRIX_GDT_RELAY_ID_B_HS)    hsDat |= 0x0200;
					if (iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] == MATRIX_GDT_RELAY_ID_C_HS)    hsDat |= 0x0400;
					if (iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] == MATRIX_GDT_RELAY_ID_D_HS)    hsDat |= 0x0800;
					if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] == MATRIX_GDT_RELAY_ID_ALTA_HS) hsDat |= 0x1000;

					if (iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] == MATRIX_GDT_RELAY_ID_A_LS)    lsDat |= 0x0100;
					if (iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] == MATRIX_GDT_RELAY_ID_B_LS)    lsDat |= 0x0200;
					if (iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] == MATRIX_GDT_RELAY_ID_C_LS)    lsDat |= 0x0400;
					if (iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] == MATRIX_GDT_RELAY_ID_D_LS)    lsDat |= 0x0800;
					if (iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] == MATRIX_GDT_RELAY_ID_ALTA_LS) lsDat |= 0x1000;
				}
				if (hfDat) {
					reg.setResource(pMapr.hfRItem()); // Point to hi-force resources.
					if (pMapr.isAcMeas() && (hfDat & 0x1f)) { // If AcMeas need to determine if X needs open.
						int pDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read existing data.
						int xDat((pDat ^ hfDat) & pDat & 0x1f); // Path relays remaining closed.
						if (xDat == 0) hfDat |= 0x4040; // No path, open X also.
					}
					hfDat &= 0xff00; // Set to open selected relays.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
				}
				if (lfDat) {
					reg.setResource(pMapr.lfRItem()); // Point to lo-force resources.
					if (pMapr.isAcMeas() && (lfDat & 0x1f)) { // If AcMeas need to determine if X needs open.
						int pDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read existing data.
						int xDat((pDat ^ hfDat) & pDat & 0x1f); // Path relays remaining closed.
						if (xDat == 0) lfDat |= 0x4040; // No path, open X also.
					}
					lfDat &= 0xff00; // Set to open selected relays.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, lfDat); // Write matrix changes.
				}
				if (mhDat) {
					reg.setResource(pMapr.mhRItem()); // Point to measure-high resources.
					if (pMapr.isAcMeas() && (mhDat & 0x1f)) { // If AcMeas need to determine if X needs open.
						int pDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read existing data.
						int xDat((pDat ^ mhDat) & pDat & 0x1f); // Path relays remaining closed.
						if (xDat == 0) mhDat |= 0x4040; // No path, open X also.
					}
					mhDat &= 0xff00; // Set to open selected relays.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, mhDat); // Write matrix changes.
				}
				if (mlDat) {
					reg.setResource(pMapr.mlRItem()); // Point to measure-low resources.
					if (pMapr.isAcMeas() && (mlDat & 0x1f)) { // If AcMeas need to determine if X needs open.
						int pDat(reg.read(PHX_DCTM::SPIBUS::SMTX::RLY)); // Read existing data.
						int xDat((pDat ^ mlDat) & pDat & 0x1f); // Path relays remaining closed.
						if (xDat == 0) mlDat |= 0x4040; // No path, open X also.
					}
					mlDat &= 0xff00; // Set to open selected relays.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, mlDat); // Write matrix changes.
				}
				if (hsDat) {
					reg.setResource(pMapr.hsRItem()); // Point to Hi-Sense resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, hsDat); // Write matrix changes.
				}
				if (lsDat) {
					reg.setResource(pMapr.lsRItem()); // Point to Lo-Sense resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, lsDat); // Write matrix changes.
				}
				if (dzDat) {
					reg.setResource(pMapr.dzRItem()); // Point to DZ resources.
					reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, dzDat); // Write matrix changes.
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
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.

            // Fill in supported state for each requested pin.
			MatrixPinHelper pMapr;
			for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); piter++) {
				MATRIX_GDT_RELAY_ID *iarr(&strct.RelaysId[piter->GetSite()][piter->GetPinIndex()][0]);
                pMapr.setRItem(piter->GetTesterBusResourceItem());

				//Clear out any prior data incase sv was reused.
				memset(iarr, MATRIX_GDT_RELAY_ID_NONE, (MATRIX_GDT_RELAY_ID_MAX * sizeof(MATRIX_GDT_RELAY_ID)));

				// Support Hi-Force matrix node.
				iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
				iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
				iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
				iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
				if (pMapr.isAcMeas()) {
					iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;
					iarr[MATRIX_GDT_RELAY_ID_X_HF   -1] = MATRIX_GDT_RELAY_ID_X_HF;
				}

				// Support Lo-Force matrix node.
				iarr[MATRIX_GDT_RELAY_ID_A_LF   -1] = MATRIX_GDT_RELAY_ID_A_LF;
				iarr[MATRIX_GDT_RELAY_ID_B_LF   -1] = MATRIX_GDT_RELAY_ID_B_LF;
				iarr[MATRIX_GDT_RELAY_ID_C_LF   -1] = MATRIX_GDT_RELAY_ID_C_LF;
				iarr[MATRIX_GDT_RELAY_ID_D_LF   -1] = MATRIX_GDT_RELAY_ID_D_LF;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_LF-1] = MATRIX_GDT_RELAY_ID_ALTA_LF;
				if (pMapr.isAcMeas()) {
					iarr[MATRIX_GDT_RELAY_ID_ALTB_LF-1] = MATRIX_GDT_RELAY_ID_ALTB_LF;
					iarr[MATRIX_GDT_RELAY_ID_X_LF   -1] = MATRIX_GDT_RELAY_ID_X_LF;
				}

				// Support Measure-High matrix node.
				iarr[MATRIX_GDT_RELAY_ID_A_MH   -1] = MATRIX_GDT_RELAY_ID_A_MH;
				iarr[MATRIX_GDT_RELAY_ID_B_MH   -1] = MATRIX_GDT_RELAY_ID_B_MH;
				iarr[MATRIX_GDT_RELAY_ID_C_MH   -1] = MATRIX_GDT_RELAY_ID_C_MH;
				iarr[MATRIX_GDT_RELAY_ID_D_MH   -1] = MATRIX_GDT_RELAY_ID_D_MH;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_MH-1] = MATRIX_GDT_RELAY_ID_ALTA_MH;
				if (pMapr.isAcMeas()) {
					iarr[MATRIX_GDT_RELAY_ID_ALTB_MH-1] = MATRIX_GDT_RELAY_ID_ALTB_MH;
					iarr[MATRIX_GDT_RELAY_ID_X_MH   -1] = MATRIX_GDT_RELAY_ID_X_MH;
				}

				// Support Measure-Low matrix node.
				iarr[MATRIX_GDT_RELAY_ID_A_ML   -1] = MATRIX_GDT_RELAY_ID_A_ML;
				iarr[MATRIX_GDT_RELAY_ID_B_ML   -1] = MATRIX_GDT_RELAY_ID_B_ML;
				iarr[MATRIX_GDT_RELAY_ID_C_ML   -1] = MATRIX_GDT_RELAY_ID_C_ML;
				iarr[MATRIX_GDT_RELAY_ID_D_ML   -1] = MATRIX_GDT_RELAY_ID_D_ML;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_ML-1] = MATRIX_GDT_RELAY_ID_ALTA_ML;
				if (pMapr.isAcMeas()) {
					iarr[MATRIX_GDT_RELAY_ID_ALTB_ML-1] = MATRIX_GDT_RELAY_ID_ALTB_ML;
					iarr[MATRIX_GDT_RELAY_ID_X_ML   -1] = MATRIX_GDT_RELAY_ID_X_ML;
				}

				// Support Dz matrix node.
				iarr[MATRIX_GDT_RELAY_ID_A_DZ   -1] = MATRIX_GDT_RELAY_ID_A_DZ;
				iarr[MATRIX_GDT_RELAY_ID_B_DZ   -1] = MATRIX_GDT_RELAY_ID_B_DZ;
				iarr[MATRIX_GDT_RELAY_ID_C_DZ   -1] = MATRIX_GDT_RELAY_ID_C_DZ;
				iarr[MATRIX_GDT_RELAY_ID_D_DZ   -1] = MATRIX_GDT_RELAY_ID_D_DZ;

				if (pMapr.hasSense()) {
					iarr[MATRIX_GDT_RELAY_ID_A_HS   -1] = MATRIX_GDT_RELAY_ID_A_HS;
					iarr[MATRIX_GDT_RELAY_ID_B_HS   -1] = MATRIX_GDT_RELAY_ID_B_HS;
					iarr[MATRIX_GDT_RELAY_ID_C_HS   -1] = MATRIX_GDT_RELAY_ID_C_HS;
					iarr[MATRIX_GDT_RELAY_ID_D_HS   -1] = MATRIX_GDT_RELAY_ID_D_HS;
					iarr[MATRIX_GDT_RELAY_ID_ALTA_HS-1] = MATRIX_GDT_RELAY_ID_ALTA_HS;
				
					iarr[MATRIX_GDT_RELAY_ID_A_LS   -1] = MATRIX_GDT_RELAY_ID_A_LS;
					iarr[MATRIX_GDT_RELAY_ID_B_LS   -1] = MATRIX_GDT_RELAY_ID_B_LS;
					iarr[MATRIX_GDT_RELAY_ID_C_LS   -1] = MATRIX_GDT_RELAY_ID_C_LS;
					iarr[MATRIX_GDT_RELAY_ID_D_LS   -1] = MATRIX_GDT_RELAY_ID_D_LS;
					iarr[MATRIX_GDT_RELAY_ID_ALTA_LS-1] = MATRIX_GDT_RELAY_ID_ALTA_LS;
				}
			}
        }
    };
    /*************************************************************************/
    /* DCTM_MTX_PR_RELAYOPEN END                                    */
    /*************************************************************************/
} // end of local private namespace.
//******************************************************************
//******************************************************************

    /*************************************************************************/
    /* DCTM_MTX_PR_GET_PIN_GROUP BEGIN                                  */
    /*************************************************************************/
    class DCTM_MTX_PR_GET_PIN_GROUP : public UTL_PROPERTY_STRUCT_PINML{
    public:
        DCTM_MTX_PR_GET_PIN_GROUP ()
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
        	UTL_RESOURCE_DESCRIPTOR *pRDcrAC = NULL;
        	UTL_RESOURCE_DESCRIPTOR *pRDcrDC = NULL;
        	for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex)
        	{
        		UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
        		if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), LTXC::UTL_HWTYPE_DCTMAC_MTX))
        		{
        			pRDcrAC = pTmpRDcr;
        		}
        		if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), LTXC::UTL_HWTYPE_DCTMDC_MTX))
        		{
        			pRDcrDC = pTmpRDcr;
        		}
        	}
        	if(!pRDcrAC || !pRDcrDC)
        		return;

        	int instance = m_iInstance;
			int instanceCheck = instance;
			instanceCheck = CONVERT_INSTANCE_BY_INST(instanceCheck, m_resName);

			bool bAC = ((((instanceCheck / 16) % 2) == 0) || ((instanceCheck / 160) == 1));

			UTL_RESOURCE_DESCRIPTOR *pRDcr;
			pRDcr = (bAC ? pRDcrAC : pRDcrDC);

			int instanceStart;
			int instanceLoop;
			int instanceBase;
      		int sourceResCount;
			int measureResCount;

			if( bAC )
			{
				sourceResCount = 10;
				measureResCount = 12;
			}
			else
			{
				sourceResCount = 10;
				measureResCount = 10;
			}
      
			instanceBase = (instance / (sourceResCount + measureResCount)) * (sourceResCount + measureResCount);

			instanceStart = 0;
        	instanceLoop = sourceResCount + measureResCount;

			strct.Pins.Erase();
      		strct.PinsNames.Resize( instanceLoop);
        	int counter = 0;
			for( int i = instanceStart; i <= instanceLoop; i ++ )
			{
				int inst = i + instanceBase;
				UTL::StringS strName = pRDcr->GetResourceNameFromInstance( inst );
				int tmpInstance = i;
        		if (tmpInstance < 10) {
          			counter = (tmpInstance%2)*(sourceResCount/2)+(tmpInstance/2);
        		} else {
          			counter = (tmpInstance%2)*(measureResCount/2)+(tmpInstance/2)+5;
        		}

				Core::Resource  myRsrc(strName);
				int resTbl(utl_PinSRec::Lookup(myRsrc.getFirstResourceItem()).GetResource());
				strct.Pins += UTL_GetPinMLFromResources(&resTbl,1);
        		// Shows pin names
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
    /* DCTM_MTX_PR_GET_PIN_GROUP END                                    */
    /*************************************************************************/

    /*************************************************************************/
    /* DCTM_MTX_PR_SET_CURRENT_PIN BEGIN                                  */
    /*************************************************************************/
    class DCTM_MTX_PR_SET_CURRENT_PIN : public UTL_PROPERTY_STRING_S1D{
    public:
    	DCTM_MTX_PR_SET_CURRENT_PIN ()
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
        	if (g_pDCTMPRGetPinGroup)
        	{
        		g_pDCTMPRGetPinGroup->SetInstance(iInstance);
        		g_pDCTMPRGetPinGroup->SetResName(resName);
        	}
        }
    };
    /*************************************************************************/
    /* DCTM_MTX_PR_SET_CURRENT_PIN END                                    */
    /*************************************************************************/

int DCTM_MTX_DRIVER::hwTypeAC = 0;
int DCTM_MTX_DRIVER::hwTypeDC = 0;

// DCTM_MTX_DRIVER class
// driver name is the unique driver directory name
DCTM_MTX_DRIVER::DCTM_MTX_DRIVER() :
    UTL_DRIVER("dctm_mtx", "matrix", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    hwTypeAC = RegisterHardwareType("DCTMAC_MTX");
    hwTypeDC = RegisterHardwareType("DCTMDC_MTX");
}

void DCTM_MTX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME);
#ifdef DEBUG_DCTM_MTX
    std::cout << "DCTM_MTX_DRIVER::SetBoardIDs " << BOARD_NAME << OkayToUnload << std::endl;
#endif
}

void DCTM_MTX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event) {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        // turn off (open) all matrix
        // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
        openMatrixHwRlys(Core::Resource("DCTM_MtxHw")); // get all the resources for the matrix DCTM
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        break;
    case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
        // turn off (open) all matrix
        openMatrixHwRlys(Core::Resource("DCTM_MtxHw")); // get all the resources for the matrix DCTM
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
    default:
        break;
    }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_dctm_mtx_driver_instance()
{
    static UTL_DRIVER *dctmMtxDriver = new DCTM_MTX_DRIVER(); // Compiler will make this thread safe 1-time execution.
    return dctmMtxDriver;
}

void DCTM_MTX_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    UTL_DRIVER::Initialize( mode );

	// Register properties here.
    RegisterProperty(new DCTM_MTX_PR_PATH_CONNECT());
    RegisterProperty(new DCTM_MTX_PR_LEAF_OPEN_CLOSE());
    RegisterProperty(new DCTM_MTX_PR_INITIALIZE());
    RegisterProperty(new DCTM_MTX_PR_SET_CURRENT_PIN());
    RegisterProperty(g_pDCTMPRGetPinGroup = new DCTM_MTX_PR_GET_PIN_GROUP());
    RegisterProperty(new DCTM_MTX_PR_RELAYCLOSE());
    RegisterProperty(new DCTM_MTX_PR_RELAYOPEN());

    // register the GDT instrument for the hardware type
    RegisterGDTInstrument(new DCTM_MTX_GDT_Instrument(hwTypeAC, INSTR_TYPE_PHX_AC));
    RegisterGDTInstrument(new DCTM_MTX_GDT_Instrument(hwTypeDC, INSTR_TYPE_PHX_DC));

    // get pointer to the property manager
    DCTMMtxPropMan = GetPropertyManager();

    // get pointer to sti driver object
    DCTMIDRV = (Dctm*) GetIDriverPointer (TH_SLOT_DCTM);

    // get pointer to the driver manager
	UTL_DRIVER_MANAGER *drvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
	DCTMDRV = (DCTM_DRIVER *)(drvrMgr->GetDriver( "dctm" ));
}

void DCTM_MTX_GDT_Instrument::InitializeSpecific()
{
    // register the GDT panel for the hardware type
	if(_instr_type == INSTR_TYPE_PHX_AC)
	{
		RegisterPanel("dctm_mtx", /* MATRIX_GDT_PANEL_MAIN */0, new UTL_GDT_PANEL("GDT_DCTM_MTX_AC_Link", "dctm_mtx_ac.xml", "dctm_mtx_ac", GetHardwareType()));
		RegisterPanel("dctm_mtx", /* MATRIX_GDT_PANEL_MAIN */1, new UTL_GDT_PANEL("GDT_DCTM_MTX_DZ_Link", "dctm_mtx_dz.xml", "dctm_mtx_dz", GetHardwareType()));
	}
	else
	{
		RegisterPanel("dctm_mtx", /* MATRIX_GDT_PANEL_MAIN */0, new UTL_GDT_PANEL("GDT_DCTM_MTX_DC_Link", "dctm_mtx_dc.xml", "dctm_mtx_dc", GetHardwareType()));
		RegisterPanel("dctm_mtx", /* MATRIX_GDT_PANEL_MAIN */1, new UTL_GDT_PANEL("GDT_DCTM_MTX_DZ_Link", "dctm_mtx_dz.xml", "dctm_mtx_dz", GetHardwareType()));
	}
}
