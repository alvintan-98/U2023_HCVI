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
// MATRIX driver for QTMP on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include <UnisonDriver.h>
#include "qtmp_mtx.h"
#include "target_name.h"   // SPR 134936 -- this is in the $CUSTOMER_DIR/include
#include "utl_PinML.h"

#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_qtmp/QTMP_MatrixDefines.h"
#include "XDB/Phoenix/derived/registers/QTMP.h"
#include "xseries_qtmp/QTMPGlobals.h"

//#include "config/infrastructures/PhxInfrastruc/globals/UTLPHXResource.h" // including globals/UTLPHXHelpers.h

//#define DEBUG_QTMP_MTX

using namespace LTXC;

UTL_PROPERTY_MANAGER *QTMPMtxPropMan = NULL;

class QTMP_MTX_PR_GET_PIN_GROUP;

QTMP_MTX_PR_GET_PIN_GROUP *g_pQTMPPRGetPinGroup(NULL);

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

//******************************************************************
//* Local private namespace for our driver properties.
namespace {
    char const IU_NAME[] = "qtmp_mtx";
    char const BOARD_NAME[] = "PHX_QTMP";

    // Classes used to create the MATRIX GDT panels and enumerations.
    class QTMP_MTX_GDT_Instrument : public MATRIX_GDT_Instrument {
    public:
        QTMP_MTX_GDT_Instrument(int hwtype) :
            MATRIX_GDT_Instrument(hwtype) {}
        ~QTMP_MTX_GDT_Instrument() {}
        
        void InitializeSpecific();
    };


    //******************************************
    void openMatrixHwRlys(const Core::SitelessHwResource &mtxRsrcs){

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

		Core::SitelessHwResource nsRsrc;
        for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
#ifdef DEBUG_QTMP_MTX
            const LTXC::Core::InstrumentInfo &iInfo(segItr.getInstrInfo());
            std::cout<<" Initializing HW QTMP MATRIX Slot: "<<segItr.getSlotId()<<" "<<iInfo<<std::endl;
#endif
			nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            reg.setResource(nsRsrc); // Point to all relays 
            reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, 0xff00); // Open everything.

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
			mRelId = Phoenix::QTMP_MatrixDefines::calcMatrixId(iRelId);
			mRItem = &rMgr.getResourceItem(mRelId + bsRsrc);
        }
        
        const Core::ResourceItem &insRItem() const { return *iRItem; }
        const Core::ResourceItem &mtxRItem() const { return *mRItem; }
        int   rlyData() const { return Phoenix::QTMP_MatrixDefines::calcRlyData(iRelId); }
        int  mtxRelId() const { return mRelId; }
        int  baseRsrc() const { return bsRsrc; }

    private: // Disallow copies of any kind;
        MatrixPinHelper(const MatrixPinHelper&);
        MatrixPinHelper &operator=(const MatrixPinHelper&);
    };

    /*************************************************************************/
    /* QTMP_MTX_PR_PATH_CONNECT BEGIN                                     */
    /*************************************************************************/
    class QTMP_MTX_PR_PATH_CONNECT : public UTL_PROPERTY_STRUCT_PINML {
    public:
        QTMP_MTX_PR_PATH_CONNECT ()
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
            enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];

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

#ifdef DEBUG_QTMP_MTX
            std::cout << "QTMP_MTX_PR_PATH_CONNECT " << (doOverlay ? "Overlay" : "") <<", mode="<<cmode<< std::endl;
#endif
            Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

            // Calculate SmartMatrix program table.
            MatrixPinHelper pinA, pinB;
            Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteless), PinSRec iter handles selected site(s)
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
                    int aRelId(Phoenix::QTMP_MatrixDefines::calcInstrRelId(pinA.mtxRelId(),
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

                int rlyData(pinA.rlyData());
                rlyData |= (pinB.rlyData()); // Or in PinB relay control.
                mtxRelayData.assign(pinA.mtxRItem(),rlyData);
                mtxRsrcs |= pinA.mtxRItem();
            }

            // Program path. 
			Core::SitelessHwResource nsRsrc;
            Core::Register &reg(hwc.getRegister()); 
            if (!doOverlay) { // If clean path (non overlay) = open other relays.
                for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
					nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                    for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                        reg.setResource(valItr.getResource()); // Point to resources.
                        int openOtherRlys(~valItr.data() & 0xff00); // OpenData = invert of program control with data = 0.
                        reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' relays.
                    }
                    reg.write(PHX_QTMP::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
                }
            }
            // Close the requested path. Overlay or new path mode.
            for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to resources.
                    reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, valItr.data()); // Close relays.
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
            Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read.
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
                utl_PinSRec othrPin(othrPins.GetPinRec(piter->GetSite(), piter->GetPinIndex()));

                pinA.setRItem(piter->GetTesterBusResourceItem());
                pinB.setRItem(othrPin.GetTesterBusResourceItem());
                if (&pinA.mtxRItem() == &pinB.mtxRItem()) 
                    rdRsrcs |= pinA.mtxRItem();  // Only read is same node, otherwise result is always no-connect.
            }

            std::map <int, unsigned> resultMap;
			Core::SitelessHwResource nsRsrc;
            Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
            for(Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
				nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
                for(Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
                    dmaBuff.setResource(*rIter);
                    dmaBuff.postRead(PHX_QTMP::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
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
                    unsigned int actData(resultMap[pinA.mtxRItem().getRsrcNum()]);
                    if ((((actData & expData) ^ expData) & 0xff) == 0)
                        *viter = CONNECT_ON;
                    else 
                        *viter = CONNECT_OFF;
                }
            }
#ifdef DEBUG_QTMP_MTX
            std::cout << "QTMP_MTX_PR_PATH_GetCONNECT value=" << st.State <<", mode="<<cmode<< std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* QTMP_MTX_PR_PATH_CONNECT END                                       */
    /*************************************************************************/

    /*************************************************************************/
    /* QTMP_MTX_PR_LEAF_OPEN_CLOSE BEGIN                                  */
    /*************************************************************************/
    class QTMP_MTX_PR_LEAF_OPEN_CLOSE: public UTL_PROPERTY_STRUCT_PINML{
    public:
        QTMP_MTX_PR_LEAF_OPEN_CLOSE ()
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
            enum MATRIX_CONNECT_MODE cmode = st.Mode[*(ActiveSites.Begin())][0];

#ifdef DEBUG_QTMP_MTX
            std::cout << "QTMP_MTX_PR_LEAF_OPEN_CLOSE "<< (openLeaf?"Open":"Close") <<"leaf."<< std::endl;
#endif
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
            Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

            MatrixPinHelper pinA;
			Core::SitelessHwResource mtxRsrcs; // Accumulation of all matrix rsrcs (siteLess), PinSRec iter handles selected sites.
			typedef Core::SitelessResourceMemory<int> MatrixRelayData;
			MatrixRelayData mtxRelayData; // Organize data by unique values.
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
                pinA.setRItem(piter->GetTesterBusResourceItem());
                int rlyData(pinA.rlyData());
                if (openLeaf) rlyData &= 0xff00; // Clear close bits to open
                mtxRelayData.assign(pinA.mtxRItem(),rlyData);
                mtxRsrcs |= pinA.mtxRItem();
            }

            // Program HW.
			Core::SitelessHwResource nsRsrc;
            Core::Register &reg(hwc.getRegister()); 
            for(Core::SegmentRsrcIter segItr(mtxRsrcs); !segItr.atEnd(); ++segItr) {
				nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                for(MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
                    reg.setResource(valItr.getResource()); // Point to resources.
                    reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, valItr.data()); // Trigger change.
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
            Core::SitelessHwResource rdRsrcs; // Accumulation of all matrix rsrcs to read (siteless), PinSRec iter handles selected sites.
            for(utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter) {
                pinA.setRItem(piter->GetTesterBusResourceItem());
                rdRsrcs |= pinA.mtxRItem();
            }

            std::map <int, unsigned> resultMap;
			Core::SitelessHwResource nsRsrc;
            Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), pins.GetNumSRecs());
            for(Core::SegmentRsrcIter segIter(rdRsrcs); !segIter.atEnd(); ++segIter) {
				nsRsrc = *segIter; // Convert to a siteless resource to talk to HW.
                for(Core::RsrcItemIter rIter(nsRsrc); !rIter.atEnd(); ++rIter) {
                    dmaBuff.setResource(*rIter);
                    dmaBuff.postRead(PHX_QTMP::SPIBUS::SMTX::RLY, resultMap[rIter.getIterId()]);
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
                unsigned int actData(resultMap[pinA.mtxRItem().getRsrcNum()]);
                if ((((actData & expData) ^ expData) & 0xff) == 0)
                    *viter = CONNECT_ON;
                else 
                    *viter = CONNECT_OFF;
            }
#ifdef DEBUG_QTMP_MTX
            std::cout << "QTMP_MTX_PR_LEAF_GetCONNECT value=" << value <<", mode="<<cmode<< std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* QTMP_MTX_PR_LEAF_OPEN_CLOSE END                                    */
    /*************************************************************************/

    /*************************************************************************/
    /* QTMP_MTX_PR_INITIALIZE BEGIN                                              */
    /*************************************************************************/
    class QTMP_MTX_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
    {
    public:

        QTMP_MTX_PR_INITIALIZE ()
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
            }
            openMatrixHwRlys(mtxRsrcs); // Initialize the referenced resources.

#ifdef DEBUG_QTMP_MTX
            std::cout << "QTMP_MTX_PR_INITIALIZE Write value=" << value << std::endl;
#endif
        }
    };
    /*************************************************************************/
    /* QTMP_MTX_PR_INITIALIZE END                                                */
    /*************************************************************************/

    /*************************************************************************/
    /* QTMP_MTX_PR_RELAYCLOSE                                  				 */
    /*************************************************************************/
    class QTMP_MTX_PR_RELAYCLOSE : public UTL_PROPERTY_STRUCT_PINML{
    public:
        QTMP_MTX_PR_RELAYCLOSE ()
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
				int hfDat(0); // Close selected relays.
				if (iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] == MATRIX_GDT_RELAY_ID_A_HF)    hfDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] == MATRIX_GDT_RELAY_ID_B_HF)    hfDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] == MATRIX_GDT_RELAY_ID_C_HF)    hfDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] == MATRIX_GDT_RELAY_ID_D_HF)    hfDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] == MATRIX_GDT_RELAY_ID_ALTA_HF) hfDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] == MATRIX_GDT_RELAY_ID_ALTB_HF) hfDat |= 0x2020;

				if (hfDat != 0) {
					if (hfDat & 0x30) hfDat |= 0x4040; // AltA / AltB closed requires X to close also.
					pMapr.setRItem(piter->GetTesterBusResourceItem());
					reg.setResource(pMapr.mtxRItem()); // Point to force resources.
					reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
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
				int hfDat(reg.read(PHX_QTMP::SPIBUS::SMTX::RLY)); // Read matrix node.
				if (hfDat & 0x01) iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
				if (hfDat & 0x02) iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
				if (hfDat & 0x04) iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
				if (hfDat & 0x08) iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
				if (hfDat & 0x10) iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
				if (hfDat & 0x20) iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;
				if (hfDat & 0x40) iarr[MATRIX_GDT_RELAY_ID_X_HF   -1] = MATRIX_GDT_RELAY_ID_X_HF;
        	}
        }
    };
    /*************************************************************************/
    /* QTMP_MTX_PR_RELAYCLOSE END                                    		 */
    /*************************************************************************/

    /*************************************************************************/
    /* QTMP_MTX_PR_RELAYOPEN                                  				 */
    /*************************************************************************/
    class QTMP_MTX_PR_RELAYOPEN : public UTL_PROPERTY_STRUCT_PINML{
    public:
    	QTMP_MTX_PR_RELAYOPEN ()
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
				int hfDat(0); // Close selected relays.
				if (iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] == MATRIX_GDT_RELAY_ID_A_HF)    hfDat |= 0x0101;
				if (iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] == MATRIX_GDT_RELAY_ID_B_HF)    hfDat |= 0x0202;
				if (iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] == MATRIX_GDT_RELAY_ID_C_HF)    hfDat |= 0x0404;
				if (iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] == MATRIX_GDT_RELAY_ID_D_HF)    hfDat |= 0x0808;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] == MATRIX_GDT_RELAY_ID_ALTA_HF) hfDat |= 0x1010;
				if (iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] == MATRIX_GDT_RELAY_ID_ALTB_HF) hfDat |= 0x2020;

				if (hfDat != 0) {
					pMapr.setRItem(piter->GetTesterBusResourceItem());
					reg.setResource(pMapr.mtxRItem()); // Point to force resources.
					if (hfDat & 0x30) { // If clearing Alt path need to determine if X needs open.
						int pDat(reg.read(PHX_QTMP::SPIBUS::SMTX::RLY)); // Read existing data.
						int xDat((pDat ^ hfDat) & pDat & 0x30); // Alt relays remaining closed.
						if (xDat == 0) hfDat |= 0x4040; // No alt path needed, open X also.
					}
					hfDat &= 0xff00; // Set to open selected relays.
					reg.write(PHX_QTMP::SPIBUS::SMTX::RLY, hfDat); // Write matrix changes.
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
				// Supported matrix relays for all QTmp Channels (A,B,Trig).
				iarr[MATRIX_GDT_RELAY_ID_A_HF   -1] = MATRIX_GDT_RELAY_ID_A_HF;
				iarr[MATRIX_GDT_RELAY_ID_B_HF   -1] = MATRIX_GDT_RELAY_ID_B_HF;
				iarr[MATRIX_GDT_RELAY_ID_C_HF   -1] = MATRIX_GDT_RELAY_ID_C_HF;
				iarr[MATRIX_GDT_RELAY_ID_D_HF   -1] = MATRIX_GDT_RELAY_ID_D_HF;
				iarr[MATRIX_GDT_RELAY_ID_ALTA_HF-1] = MATRIX_GDT_RELAY_ID_ALTA_HF;
				iarr[MATRIX_GDT_RELAY_ID_ALTB_HF-1] = MATRIX_GDT_RELAY_ID_ALTB_HF;
				iarr[MATRIX_GDT_RELAY_ID_X_HF-1]    = MATRIX_GDT_RELAY_ID_X_HF;
			}
        }
    };
    /*************************************************************************/
    /* QTMP_MTX_PR_RELAYOPEN END                                    */
    /*************************************************************************/
} // end of local private namespace.
//******************************************************************
//******************************************************************

    /*************************************************************************/
    /* QTMP_MTX_PR_GET_PIN_GROUP BEGIN                                  */
    /*************************************************************************/
    class QTMP_MTX_PR_GET_PIN_GROUP : public UTL_PROPERTY_STRUCT_PINML{
    public:
        QTMP_MTX_PR_GET_PIN_GROUP ()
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
        		if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), UTL_HWTYPE_QTMP))
        		{
        			pRDcr = pTmpRDcr;
        		}
        		else if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), UTL_HWTYPE_QTMU))
        		{
        			pRDcr = pTmpRDcr;
        		}
        	}
        	if(!pRDcr)
        		return;

        	int instance = m_iInstance;

			int iResCount = Phoenix::QTMP_MatrixDefines::PortSize * Phoenix::QTMP_MatrixDefines::ModeSize;
			int instanceStart = instance / iResCount;
			int instanceStep = instance % Phoenix::QTMP_MatrixDefines::ModeSize;
			instanceStart = instanceStep + instanceStart * iResCount;
			int instanceLoop = instanceStart + iResCount - Phoenix::QTMP_MatrixDefines::ModeSize;

			strct.Pins.Erase();
			strct.PinsNames.Resize( instanceLoop );
        	int counter = 0;
			for( int i = instanceStart; i <= instanceLoop; i += Phoenix::QTMP_MatrixDefines::ModeSize, ++counter )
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
    /* QTMP_MTX_PR_GET_PIN_GROUP END                                    */
    /*************************************************************************/

    /*************************************************************************/
    /* QTMP_MTX_PR_SET_CURRENT_PIN BEGIN                                  */
    /*************************************************************************/
    class QTMP_MTX_PR_SET_CURRENT_PIN : public UTL_PROPERTY_STRING_S1D{
    public:
    	QTMP_MTX_PR_SET_CURRENT_PIN ()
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
        	if (g_pQTMPPRGetPinGroup)
        	{
        		g_pQTMPPRGetPinGroup->SetInstance(iInstance);
        		g_pQTMPPRGetPinGroup->SetResName(resName);
        	}
        }
    };
    /*************************************************************************/
    /* QTMP_MTX_PR_SET_CURRENT_PIN END                                    */
    /*************************************************************************/

int QTMP_MTX_DRIVER::hwType = 0;

// QTMP_MTX_DRIVER class
// driver name is the unique driver directory name
QTMP_MTX_DRIVER::QTMP_MTX_DRIVER() :
    UTL_DRIVER("qtmp_mtx", "matrix", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    hwType = RegisterHardwareType("QTMP");
    //hwType = RegisterHardwareType("QTMU");
}

void QTMP_MTX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME);
#ifdef DEBUG_QTMP_MTX
    std::cout << "QTMP_MTX_DRIVER::SetBoardIDs " << BOARD_NAME << OkayToUnload << std::endl;
#endif
}

void QTMP_MTX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event) {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
        // turn off (open) all matrix
        // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
        openMatrixHwRlys(Core::Resource("QTMP_MtxHw")); // get all the resources for the matrix QTMP
        break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        break;
    case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
        // turn off (open) all matrix
        openMatrixHwRlys(Core::Resource("QTMP_MtxHw")); // get all the resources for the matrix QTMP
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
    default:
        break;
    }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_qtmp_mtx_driver_instance()
{
    static UTL_DRIVER *mtxDriver = new QTMP_MTX_DRIVER(); // Compiler will make this thread safe 1-time execution.
    return mtxDriver;
}

void QTMP_MTX_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    UTL_DRIVER::Initialize( mode );

	// Register properties here.
    RegisterProperty(new QTMP_MTX_PR_PATH_CONNECT());
    RegisterProperty(new QTMP_MTX_PR_LEAF_OPEN_CLOSE());
    RegisterProperty(new QTMP_MTX_PR_INITIALIZE());
    RegisterProperty(new QTMP_MTX_PR_SET_CURRENT_PIN());
    RegisterProperty(g_pQTMPPRGetPinGroup = new QTMP_MTX_PR_GET_PIN_GROUP());
    RegisterProperty(new QTMP_MTX_PR_RELAYCLOSE());
    RegisterProperty(new QTMP_MTX_PR_RELAYOPEN());

    // register the GDT instrument for the hardware type
    RegisterGDTInstrument(new QTMP_MTX_GDT_Instrument(hwType));

    // get pointer to the property manager
    QTMPMtxPropMan = GetPropertyManager();
}

void QTMP_MTX_GDT_Instrument::InitializeSpecific()
{
    // register the GDT panel for the hardware type
    RegisterPanel("qtmp_mtx", /*MATRIX_GDT_PANEL_MAIN*/0, new UTL_GDT_PANEL("GDT_QTMP_MTX_Link", "qtmp_mtx.xml", "qtmp_mtx", GetHardwareType()));
}
