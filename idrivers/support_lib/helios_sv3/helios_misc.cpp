// *****************************************************************************
// helios_misc.cpp ::  This is the Helios interpreter physical driver.
// *****************************************************************************
#include "manageHwRuntime.h"

// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"

#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"

#include "dev/UTL_ModelSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC;
using namespace LTXC::PHX_HSI1X::SEG1::HELIOS;  // derived registers.
using Helios::SV3DResourceConverter;

namespace {
    UTL_PROPERTY_MANAGER* propMgr;

    //-------------------------------------------------------------------------------
    const char* PinTypeDirectionToName (const PINTYPE_DIRECTION direction) 
    {
        switch (direction) {
        case PINTYPE_INPUT:
            return "Input";
            break;
        case PINTYPE_OUTPUT:
            return "Output";
            break;
        case PINTYPE_BIDIRECT:
            return "Bidirect";
            break;
        default:
            return "";
        }
   
    }

    //-------------------------------------------------------------------------------
    // Helios PinType Coupling Class
    //-------------------------------------------------------------------------------

    //-------------------------------------------------------------------------------
    class HeliosPinTypeCoupling : public UTL_PROPERTY_INT_PM1D
    {
    public:
        HeliosPinTypeCoupling (int maxChannels) :
            UTL_PROPERTY_INT_PM1D (UTL_SERDES_PR_PT_COUPLING,
                                    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                    maxChannels, UTLSerdesPinType::DC_Coupling)
        {
            // Intentionally left blank
        }
    }; 
    static HeliosPinTypeCoupling *prPinTypeCoupling = NULL;

    //-------------------------------------------------------------------------------
    // Helios PinType Interpreter Class
    //-------------------------------------------------------------------------------

    //-------------------------------------------------------------------------------
    class HeliosPinTypeInterpreter : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        HeliosPinTypeInterpreter (HELIOS_DRIVER * heliosDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_PT_INTR,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE |
                                                                   UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                   UTL_PROPERTY_WITHOUT_READ |
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
            // Intentionally left blank
        }

        void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
    private:
        HELIOS_DRIVER *heliosDriver;
    }; 

    //-------------------------------------------------------------------------------
    void HeliosPinTypeInterpreter::Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
    {

        const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;
        UTLPinType PT (pt_struct.PinTypeObjID);

        if (PT.Valid () && (PT.GetBasicType () == UTL::PINTYPE_SERDES_PIN)) {
            static bool SerdesPinTypeInitDone = false;
            static int NumSerdesPinTypes = 0;
            static int CurrrentSerdesPinTypeCounter = 0;

            // Step 1 : Number of Property comes down for for clearing all defined serdes pin_types
            //          Count the number of serdes pintype properties so we can determine when to reset down below.
            if (pt_struct.DoReset) {
                if (SerdesPinTypeInitDone == false) {
                    SerdesPinTypeInitDone = true;
                    NumSerdesPinTypes = 0;
                    CurrrentSerdesPinTypeCounter = 0;
                }
                NumSerdesPinTypes++;
                return;
            } // if (pt_struct.DoReset)

            // Step 2:  Now check the direction for each set of pins for the pintype.
            //          Cache AC vs DC coupling for each set of pins for the pintype.
            if (SerdesPinTypeInitDone == true) {
                UTLSerdesPinType SPT = PT.GetSerdesPinType ();

                UTL::PinType pinType = SPT.GetPinTypeObject ();
                UTL::PintypeDirectionS direction = pinType.GetDirection ();

                utl_IPinML tx_pins (iPins);
                tx_pins.SetFilter (heliosDriver->GetTxHWType());
                for (utl_IPinMLIter pinIter = tx_pins.Begin(); !pinIter.End(); ++pinIter) {
                    if (direction != UTL::PINTYPE_INPUT) {
                        EV_String errorStr;
                        errorStr.sprintf ("The PinType associated with Pin \"%s\" Site %d for the %s instrument utilizes an incorrect direction setting of %s, expecting direction setting of %s.",
                                          EV_NS((const char *)((*pinIter).GetPinName())),(*pinIter).GetSite(),  EV_NS((const char *)(heliosDriver->GetDriverName())),PinTypeDirectionToName(direction), PinTypeDirectionToName(UTL::PINTYPE_INPUT));
                        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }
                utl_IPinML rx_pins (iPins);
                rx_pins.SetFilter (heliosDriver->GetRxHWType());
                for (utl_IPinMLIter pinIter= rx_pins.Begin(); !pinIter.End(); ++pinIter) {
                    if (direction != UTL::PINTYPE_OUTPUT) {
                        EV_String errorStr;
                        errorStr.sprintf ("The PinType associated with Pin \"%s\" Site %d for the %s instrument utilizes an incorrect direction setting of %s, expecting direction setting of %s.",
                                          EV_NS((const char *)((*pinIter).GetPinName())),(*pinIter).GetSite(),  EV_NS((const char *)(heliosDriver->GetDriverName())),PinTypeDirectionToName(direction), PinTypeDirectionToName(UTL::PINTYPE_OUTPUT));
                        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    }
                }

                IntM1D couplingType(iPins.GetNumPins(), SPT.GetCoupingType());
                prPinTypeCoupling->SetCache(iPins, couplingType);
                CurrrentSerdesPinTypeCounter++;
                // If we are on the last serdes pin_type property,then reset so we go back to step 1
                if (CurrrentSerdesPinTypeCounter >= NumSerdesPinTypes) {
                    SerdesPinTypeInitDone = false;
                } 

            } 
        } 
    } 

    //-------------------------------------------------------------------------------
    // Helios PinStatus Clases
    //-------------------------------------------------------------------------------

    //-------------------------------------------------------------------------------
    class HeliosReadPinStatus : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        HeliosReadPinStatus (const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_RD_PIN_STATUS,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE |
                                                                   UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                   UTL_PROPERTY_WITHOUT_WRITE |
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS))
        {
            // Intentionally left blank
        }

        void Read (const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value);
    }; 

    //-------------------------------------------------------------------------------
    void HeliosReadPinStatus::Read (const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value)
    {
        UTL_SERDES_PIN_STATUS_STRUCT &pin_status_struct = (UTL_SERDES_PIN_STATUS_STRUCT &)value;
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
        rMngr.getActiveSequenceName(iPins, pin_status_struct.SequenceExecuted);
    } 

    //-------------------------------------------------------------------------------
    // Helios Trigger Clases
    //-------------------------------------------------------------------------------

    //-------------------------------------------------------------------------------
    class HeliosTriggerStatus : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
    {
    public:
        HeliosTriggerStatus (const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (UTL_SERDES_PR_TRIGGER_STATUS,
                                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                                   1, CONNECT_OFF, idxr, {CONNECT_OFF, CONNECT_ON})
        {
            // Intentionally left blank
        }
    }; 

    //-------------------------------------------------------------------------------
    class HeliosTriggerDUTStatus : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
    {
    public:
        HeliosTriggerDUTStatus (const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (UTL_SERDES_PR_TRIGGER_DUT_STATUS,
                                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                                   1, CONNECT_OFF, idxr, {CONNECT_OFF, CONNECT_ON})
        {
            // Intentionally left blank
        }
    }; 

    //-------------------------------------------------------------------------------
    class HeliosTriggerSyncRefStatus : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
    {
    public:
        HeliosTriggerSyncRefStatus (const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (UTL_SERDES_PR_TRIGGER_SYNCREF_STATUS,
                                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                                   1, CONNECT_OFF, idxr, {CONNECT_OFF, CONNECT_ON})
        {
            // Intentionally left blank
        }
    }; 

    //-------------------------------------------------------------------------------
    class HeliosTriggerSyncRef : public UTL_PROPERTY_STRING_PM1D
    {
    public:
        HeliosTriggerSyncRef (const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_STRING_PM1D (UTL_SERDES_PR_TRIGGER_SYNCREF,
                                      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                                  UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                      1, "", idxr)
        {
            // Intentionally left blank
        }

    }; 

    //-------------------------------------------------------------------------------
    class HeliosTriggerConnect : public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        HeliosTriggerConnect (HELIOS_DRIVER * heliosDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr, HeliosTriggerSyncRefStatus *prTrigSyncRefStatus, HeliosTriggerSyncRef *prTrigSyncRef, 
                              HeliosTriggerStatus *prTrigStatus, HeliosTriggerDUTStatus *prTrigDUTStatus) :
            UTL_PROPERTY_STRUCT_PINML(UTL_SERDES_PR_TRIGGER_CONNECT,
                                      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                  UTL_PROPERTY_WITHOUT_CACHE |
                                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS )),
            
            prTrigSyncRefStatus(prTrigSyncRefStatus),
            prTrigSyncRef(prTrigSyncRef),
            prTrigStatus(prTrigStatus),
            prTrigDUTStatus(prTrigDUTStatus),
            heliosDriver(heliosDrv)
        {
            // Intentionally left blank      
        }

        bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
        bool Validate (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) const;
        void Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);

    private:
        HeliosTriggerSyncRefStatus *prTrigSyncRefStatus;
        HeliosTriggerSyncRef *prTrigSyncRef;
        HeliosTriggerStatus *prTrigStatus;
        HeliosTriggerDUTStatus *prTrigDUTStatus;
        HELIOS_DRIVER *heliosDriver;
    };  


    //-------------------------------------------------------------------------------
    bool  HeliosTriggerConnect::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
    {
	return true;  
    }

    //-------------------------------------------------------------------------------
    bool HeliosTriggerConnect::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
    {
        UTL_SERDES_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_SERDES_TRIGGER_CONNECT_STRUCT const &>(value));

	// validate no RX pins
        utl_IPinML rxPins(pins); // Make local copy so caller iPinML is not affected.
	rxPins.SetFilter(heliosDriver->GetRxHWType());
        const Core::Resource &pRsrc(rxPins.GetFilteredTesterBusResource());
	if (pRsrc.any()) { // Rx pins cannot be used to connect triggers
	    EV_String error_string;
	    error_string.sprintf("Only TX pins are allowed for ConnectTrigger for the %s instrument. ConnectTrigger Pin contains one or more RX pin resources.", 
				 EV_NS((const char *)(heliosDriver->GetDriverName())));
	    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, error_string, *propMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    return false;
	}
	
	// validate Task
        if (val.Task != UTL_SERDES_TRIGGER_CONNECT_TASK &&
            val.Task != UTL_SERDES_TRIGGER_DISCONNECT_TASK) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported trigger task for SERDES.ConnectTrigger", 
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        return true;
    }

    //-------------------------------------------------------------------------------
    void HeliosTriggerConnect::Write (const utl_IPinML &wpins, const UTL_GENERIC_STRUCT &value)
    {
        utl_IPinML txPins(wpins); // Make local copy so caller iPinML is not affected.

	txPins.SetFilter(heliosDriver->GetTxHWType());
        if (txPins.GetFilteredTesterBusResource().empty())
            return;

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        const UTL_SERDES_TRIGGER_CONNECT_STRUCT& st = (const UTL_SERDES_TRIGGER_CONNECT_STRUCT&) value;

        switch (st.Task) {
        case UTL_SERDES_TRIGGER_CONNECT_TASK: {
            // If here syncRef is always set
            // syncRef and SyncLine are guaranteed to be valid by caller
            StringS const &syncRef(st.SyncRef);
            utl_IPinMLIter pinItr;
            utl_IRIntM1DIter syncLineItr(st.SyncLine, pinItr);

            // loop per pin is ok here, hw still is written once per board thanks to cache updated per board
            for ( pinItr = txPins.Begin(); !pinItr.End(); ++pinItr ) {
                int const inst(heliosDriver->GetTxRxInstIndexer().GetPinInstance(*pinItr));  // Indexers are per board.
                int const syncLine(*syncLineItr);
                // detect if any value needs to be modified
                if ( !prTrigSyncRefStatus->IsRedundant(inst, CONNECT_ON) ||
                     !prTrigSyncRef->IsRedundant(inst, syncRef) ) {
                    Core::Register &reg(hwc.getRegister());
                    reg.setResource(pinItr->GetTesterBusResourceItem());

                    // if pin is already connected to DUT Trigger, disconnect it first
                    if ( !prTrigDUTStatus->IsRedundant(inst, CONNECT_OFF) ) {
                        // Update cache
                        prTrigDUTStatus->SetCache(inst, CONNECT_OFF);
                    }

                    int val = (TRIG_CSR_HWTRIG_EN_1_WE | TRIG_CSR_HWTRIG_EN_1 |  // Enable HWEvent for trigger.
                               TRIG_CSR_ARM_1_WE       |  TRIG_CSR_ARM_1      |  // 1=Set ARM_1 to monitor bakcplane trigger
                               TRIG_CSR_TRIG_SEL_1_WE  | TRIG_CSR_TRIG_SEL_1  |  // 1=Select Event from backplane (EV_SEL_1)
                               TRIG_CSR_EV_SEL_1_WE    | ((syncLine << TRIG_CSR_EV_SEL_1_OFFSET) & TRIG_CSR_EV_SEL_1)); // Map assigned event(0-7) to EV_SEL_1
		    
		    reg.write(TRIG_CSR, val);
                    //std::cout << hex << " " << " utl_iPinMLIter Trig Val = 0x" << val << std::dec << "  " << pinItr->GetPinName() << " Site:" << pinItr->GetSite() << std::endl;

                    // Need to update the sync and status cache AFTER a successful write to the hw (step gets updated in case trigger was changed)
                    prTrigSyncRefStatus->SetCache(inst, CONNECT_ON);
                    prTrigSyncRef->SetCache(inst, syncRef);

                    prTrigStatus->SetCache(inst, CONNECT_ON);
                }
            }

            // Update helios
            Core::SitelessHwResource backplaneRsrc;
            for(Core::SlotRsrcIter slotItr(txPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
                backplaneRsrc += slotItr.getRsrcId();
            }

            SV3DResourceConverter backplaneLanes(backplaneRsrc);
            Core::Resource dutRsrc;
            SV3DResourceConverter dutLanes(dutRsrc);
            Helios::RuntimeManager::Reference().setTriggerState(backplaneLanes, dutLanes, CONNECT_ON);

            break;
        }
        case UTL_SERDES_TRIGGER_DISCONNECT_TASK: {
            // loop per pin is ok here, hw still is written once per board thanks to cache updated per board
            for ( utl_IPinMLIter pinItr = txPins.Begin(); !pinItr.End(); ++pinItr ) {
                Core::Register &reg(hwc.getRegister());
                reg.setResource(pinItr->GetTesterBusResourceItem());
                int const inst(heliosDriver->GetTxRxInstIndexer().GetPinInstance(*pinItr));  // Indexers are per board.

                // SyncRef/FPGA Trigger - Skip if already in disconnected state
                if ( !prTrigSyncRefStatus->IsRedundant(inst, CONNECT_OFF) ||
                     !prTrigSyncRef->IsRedundant(inst, "") ) {
		    int val = (TRIG_CSR_HWTRIG_EN_1_WE | TRIG_CSR_ARM_1_WE | TRIG_CSR_TRIG_SEL_1_WE | TRIG_CSR_EV_SEL_1_WE);
		    reg.write(TRIG_CSR, val); // Disable HWEvent for SyncRef/FPGA trigger.
		    // std::cout << hex << " " << " utl_iPinMLIter Trig Val = 0x" << val << std::dec << "  " << pinItr->GetPinName() << " Site:" << pinItr->GetSite() << std::endl;

                    // Need to update the sync and status cache AFTER a successful write to the hw
                    prTrigSyncRefStatus->SetCache(inst, CONNECT_OFF);
                    prTrigSyncRef->SetCache(inst, "");
                }

                // DUTTrigger - Skip if already in disconnected state
                if ( !prTrigDUTStatus->IsRedundant(inst, CONNECT_OFF) ) {
                    int val = (TRIG_CSR_HWTRIG_EN_1_WE | TRIG_CSR_ARM_1_WE | TRIG_CSR_TRIG_SEL_1_WE | TRIG_CSR_EV_SEL_1_WE);
                    reg.write(TRIG_CSR, val); // Disable HWEvent for DUT trigger.

                    // Need to update cache
                    prTrigDUTStatus->SetCache(inst, CONNECT_OFF);
                }

                prTrigStatus->SetCache(inst, CONNECT_OFF);
            }

            // Update helios
            Core::SitelessHwResource backplaneRsrc;
            for(Core::SlotRsrcIter slotItr(txPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
                backplaneRsrc += slotItr.getRsrcId();
            }

            SV3DResourceConverter backplaneLanes(backplaneRsrc);
            Core::Resource dutRsrc;
            SV3DResourceConverter dutLanes(dutRsrc);
            Helios::RuntimeManager::Reference().setTriggerState(backplaneLanes, dutLanes, CONNECT_OFF);

            break;
        }
        default:
            break; // should never reach here thanks to Validate
        }
    }

    //--------------------------------------------------------
    class HeliosTriggerDUTConnect : public UTL_PROPERTY_ENUM_PM1D<SERDES_TRIGGER_EVENT>
    {
    public:

        HeliosTriggerDUTConnect(HELIOS_DRIVER * heliosDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr,
                                HeliosTriggerDUTStatus *prTrigDUTStatus, HeliosTriggerStatus *prTrigStatus,
                                HeliosTriggerSyncRefStatus *prTrigSyncRefStatus, HeliosTriggerSyncRef *prTrigSyncRef) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_TRIGGER_EVENT> (UTL_SERDES_PR_TRIGGER_DUT_CONNECT, 
                                                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | 
                                                                                UTL_PROPERTY_WITHOUT_CACHE |
                                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                     1, SERDES_TRIGGER_FALLING, idxr, {SERDES_TRIGGER_FALLING}),
            prTrigDUTStatus(prTrigDUTStatus),
            prTrigStatus(prTrigStatus),
            prTrigSyncRefStatus(prTrigSyncRefStatus),
            prTrigSyncRef(prTrigSyncRef),
            heliosDriver(heliosDrv)
        {
            // Intentionally left blank
        }

        bool Validate(const utl_IPinML& ipins, const SerdesTriggerEventM1D& values) const;
        void Write(const utl_IPinML& ipins, const SerdesTriggerEventM1D& values);
    private:
        HeliosTriggerDUTStatus *prTrigDUTStatus;
        HeliosTriggerStatus *prTrigStatus;
        HeliosTriggerSyncRefStatus *prTrigSyncRefStatus;
        HeliosTriggerSyncRef *prTrigSyncRef;
        HELIOS_DRIVER *heliosDriver;
    };

    //-------------------------------------------------------------------------------
    bool HeliosTriggerDUTConnect::Validate(const utl_IPinML &pins, const SerdesTriggerEventM1D& values) const
    {
	// validate no RX pins
        utl_IPinML rxPins(pins); // Make local copy so caller iPinML is not affected.
	rxPins.SetFilter(heliosDriver->GetRxHWType());
        const Core::Resource &rxRsrc(rxPins.GetFilteredTesterBusResource());
	if (rxRsrc.any()) { // Rx pins cannot be used to connect DUT triggers
	    EV_String errorStr;
	    errorStr.sprintf("Only TX pins are allowed for ConnectDUTTrigger for the %s instrument. ConnectDUTTrigger Pin contains one or more RX pin resources.", 
				 EV_NS((const char *)(heliosDriver->GetDriverName())));
	    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr, *propMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    return false;
	}

        if (values.Equal(SERDES_TRIGGER_FALLING).AnyEqual(false)) { 
	    EV_String errorStr;
	    errorStr.sprintf("Invalid Trigger Event. Only SERDES_TRIGGER_FALLING trigger event is allowed for ConnectDUTTrigger for the %s instrument.", 
				 EV_NS((const char *)(heliosDriver->GetDriverName())));
	    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    return false;
        }

        return true;
    }

    //-------------------------------------------------------------------------------
    void HeliosTriggerDUTConnect::Write (const utl_IPinML &wpins, const SerdesTriggerEventM1D& values)
    {
        utl_IPinML txPins(wpins); // Make local copy so caller iPinML is not affected.
	txPins.SetFilter(heliosDriver->GetTxHWType());
        if (txPins.GetFilteredTesterBusResource().empty())
            return;

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        // loop per pin is ok here, hw still is written once per board thanks to cache updated per board
        utl_IPinMLIter pinItr;
        for ( pinItr = txPins.Begin(); !pinItr.End(); ++pinItr ) {
            int const inst(heliosDriver->GetTxRxInstIndexer().GetPinInstance(*pinItr));  // Indexers are per board.
            // detect if any value needs to be modified
            if ( !prTrigDUTStatus->IsRedundant(inst, CONNECT_ON) ) {
                Core::Register &reg(hwc.getRegister());
                reg.setResource(pinItr->GetTesterBusResourceItem());

                // if pin is already connected to SyncRef, disconnect it first
                if ( !prTrigSyncRefStatus->IsRedundant(inst, CONNECT_OFF) ||
                     !prTrigSyncRef->IsRedundant(inst, "") ) {

                    // Update caches
                    prTrigSyncRefStatus->SetCache(inst, CONNECT_OFF);
                    prTrigSyncRef->SetCache(inst, "");
                }

                int val = (TRIG_CSR_HWTRIG_EN_1_WE | TRIG_CSR_HWTRIG_EN_1 |  // Enable HWEvent for trigger.
                           TRIG_CSR_ARM_1_WE       |                         // Reset ARM_1
                           TRIG_CSR_TRIG_SEL_1_WE) |                         // 0=DUT event
                           TRIG_CSR_EV_SEL_1_WE;                             // Reset EV_SEL_1

                reg.write(TRIG_CSR, val);

                // Update caches
                prTrigDUTStatus->SetCache(inst, CONNECT_ON);

                prTrigStatus->SetCache(inst, CONNECT_ON);

            }
        }

        // Update helios
        Core::SitelessHwResource dutRsrc;
        for(Core::SlotRsrcIter slotItr(txPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
            dutRsrc += slotItr.getRsrcId();
        }

        Core::Resource backplaneRsrc;
        SV3DResourceConverter backplaneLanes(backplaneRsrc);
        SV3DResourceConverter dutLanes(dutRsrc);
        Helios::RuntimeManager::Reference().setTriggerState(backplaneLanes, dutLanes, CONNECT_ON);
    }

    //-------------------------------------------------------------------------------
    class HeliosInitializeDefaults : public UTL_PROPERTY_INT_PINML
    {
    public:
        HeliosInitializeDefaults () :
            UTL_PROPERTY_INT_PINML (UTL_SERDES_PR_INITIALIZE,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY  |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_VALIDATE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS ))
        {
            // Intentionally left blank
        }

        void Write (const utl_IPinML &iPins, const int& value);
    }; 

    //-------------------------------------------------------------------------------
    void HeliosInitializeDefaults::Write (const utl_IPinML& iPins, const int& value)
    {
        // instrument mode 
        const StringM1D instrMode(iPins.GetNumPins(), "HSI2:EXT_PIN:DIFF");
        UTL_SERDES_INSTR_MODE_STRUCT serdesInstrModeStruct(instrMode);
        propMgr->WriteProperty(UTL_SERDES_PR_INSTR_MODE, iPins, serdesInstrModeStruct); 

	// Vswing
	const FloatM1D vswingVals(iPins.GetNumPins(), HELIOS_VSWING_DEFAULT);
	propMgr->WriteProperty(UTL_SERDES_PR_VSWING, iPins, vswingVals);

	// Vcom
	const FloatM1D vcomVals(iPins.GetNumPins(), HELIOS_VCOM_DEFAULT);
	propMgr->WriteProperty(UTL_SERDES_PR_VCOM, iPins, vcomVals);

	// Vod
	const FloatM1D vodVals(iPins.GetNumPins(), HELIOS_VOD_DEFAULT);
	propMgr->WriteProperty(UTL_SERDES_PR_VOD, iPins, vodVals);

	// emphasis
	const FloatM1D emphasisVals(iPins.GetNumPins(), HELIOS_EMPHASIS_DEFAULT);
	propMgr->WriteProperty(UTL_SERDES_PR_EMPHASIS, iPins, emphasisVals);

	// pretap
	const FloatM1D pretapVals(iPins.GetNumPins(), HELIOS_EMPHASIS_DEFAULT);
	const SerdesEmphasisControlM control(SERDES_EMPHASIS_PRE_TAP);
	UTL_SERDES_EMPHASIS_STRUCT emphasisPreTapStruct(control, pretapVals);
	propMgr->WriteProperty(UTL_SERDES_PR_EMPHASIS_WITH_CONTROL, iPins, emphasisPreTapStruct);

	// posttap
	const FloatM1D posttapVals(iPins.GetNumPins(), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
	const SerdesEmphasisControlM control1(SERDES_EMPHASIS_POST_TAP1);	
	UTL_SERDES_EMPHASIS_STRUCT emphasisPostTapStruct(control1, posttapVals);
	propMgr->WriteProperty(UTL_SERDES_PR_EMPHASIS_WITH_CONTROL, iPins, emphasisPostTapStruct);

	// posttap2
	const FloatM1D posttap2Vals(iPins.GetNumPins(), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
	const SerdesEmphasisControlM control2(SERDES_EMPHASIS_POST_TAP2);	
	UTL_SERDES_EMPHASIS_STRUCT emphasisPostTap2Struct(control2, posttap2Vals);
	propMgr->WriteProperty(UTL_SERDES_PR_EMPHASIS_WITH_CONTROL, iPins, emphasisPostTap2Struct);

	// equalization
	const FloatM1D equalizationVals(iPins.GetNumPins(), HELIOS_EQUALIZATION_DEFAULT);
	propMgr->WriteProperty(UTL_SERDES_PR_EQUALIZATION, iPins, equalizationVals);

	// equalization dc gain
	const FloatM1D equalizationDCGainVals(iPins.GetNumPins(), HELIOS_EQUALIZATION_DCGAIN_DEFAULT);
	propMgr->WriteProperty(UTL_SERDES_PR_EQUALIZATION_DCGAIN, iPins, equalizationDCGainVals);

	// jitter mode
	const SerdesJitterModeM1D jitModes (iPins.GetNumPins(), SERDES_JT_MODE_OFF);
	propMgr->WriteProperty(UTL_SERDES_PR_JITTERMODE, iPins, jitModes);

	// jitter amp
	const FloatM1D jitAmpVals(iPins.GetNumPins(), HELIOS_JITTER_AMP_DEFAULT);
	propMgr->WriteProperty(UTL_SERDES_PR_JITTER_AMPLITUDE, iPins, jitAmpVals);
	
	// jitter freq
	const FloatM1D jitFreqVals(iPins.GetNumPins(), HELIOS_JITTER_FREQ_DEFAULT);
	propMgr->WriteProperty(UTL_SERDES_PR_JITTER_FREQUENCY, iPins, jitFreqVals);

	// random jitter amp
	const FloatM1D randJitAmpVals(iPins.GetNumPins(), HELIOS_RAND_JITTER_DEFAULT);
	propMgr->WriteProperty(UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE, iPins, randJitAmpVals);

	// jitter waveform only SINE_WAVE is supported so no need to write

	// connect off
	const ConnectStateM1D ConnectState(iPins.GetNumPins(), CONNECT_OFF);
        UTL_SERDES_CONNECT_SETUP_STRUCT connectStruct (UTL_SERDES_CONNECT_DUT_TASK, ConnectState);
	propMgr->WriteProperty(UTL_SERDES_PR_CONNECT_SETUP, iPins, connectStruct);

	// drive mode to pattern
	const SerdesDrvModeM1D drvModes (iPins.GetNumPins(), SERDES_DRV_MODE_PAT);
	propMgr->WriteProperty(UTL_SERDES_PR_DRVMODE, iPins, drvModes);

	// common mode to off
	const SerdesCommonModeM1D comModes (iPins.GetNumPins(), SERDES_COM_MODE_OFF);
	propMgr->WriteProperty(UTL_SERDES_PR_COMMONMODE, iPins, comModes);

	// compare mode to pattern
	const SerdesCmpModeM1D compModes (iPins.GetNumPins(), SERDES_CMP_MODE_PATTERN);
	propMgr->WriteProperty(UTL_SERDES_PR_CMPMODE, iPins, compModes);

	// Init runtimeManger.
	Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
	rMngr.postLoadInitHardware();

	// load mode only OFF is supported so no need to write
    }


    // -------------------------------------------------------------
    class HeliosReadAlarmCodes : public UTL_PROPERTY_ENUM_PM1D<SERDES_ALARMS> {
    public:
        HeliosReadAlarmCodes () :
            UTL_PROPERTY_ENUM_PM1D<SERDES_ALARMS> (UTL_SERDES_PR_RD_ALARMS,
                                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                                               UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                                   1, SERDES_ALARM_NONE) { }
        
	void Read (const utl_IPinML& pins, SerdesAlarmsM1D& values);
	
    };

    // -------------------------------------------------------------
    void HeliosReadAlarmCodes::Read (const utl_IPinML& pins, SerdesAlarmsM1D& values)
    {
	// Currently No Alrams for HSI but some may come so set it up
	
	utl_IPinML iPins (pins); 
	utl_IPinMLIter pItr = iPins.Begin(); 
	utl_IRWEnumM1DIter viter(values, pItr); 
	for(; !pItr.End(); pItr++) {
	    // SERDES_ALARMS alarmCode(SERDES_ALARM_NONE); 
	    // *viter = alarmCode;
	    *viter = SERDES_ALARM_NONE;
	}
    }


    //-------------------------------------------------------------------------------
    class HeliosReadStatusCode : public UTL_PROPERTY_ENUM_PM1D<SERDES_STATUS_CODE>
    {
    public:
        HeliosReadStatusCode ( HELIOS_DRIVER * heliosDrv, HeliosReadAlarmCodes *prAlarmCodes ) :
	    UTL_PROPERTY_ENUM_PM1D<SERDES_STATUS_CODE> (
							UTL_SERDES_PR_RD_STATUS_CODE,
							(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
										    UTL_PROPERTY_WITHOUT_CACHE |
										    UTL_PROPERTY_WITHOUT_VALIDATE |
										    UTL_PROPERTY_WITHOUT_GLOBAL_SS |
										    UTL_PROPERTY_WITHOUT_LOCAL_SS ),
							1, SERDES_STATUS_NO_ERROR),
	    pAlarmCodes(prAlarmCodes),
	    heliosDriver(heliosDrv)
	{
	    // Intentionally left blank
	}

	void Read (const utl_IPinML& pins, SerdesStatusM1D& values);

    private:
	HeliosReadAlarmCodes *pAlarmCodes;
        HELIOS_DRIVER *heliosDriver;
    }; 

    //-------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------
    struct HeliosSegStat {
        HeliosSegStat(): 
            cdrStat(0), brtStat(0), stbStat(0), hwStat(0), patStat(0), errsValid(false), errCounts{0} {}
        unsigned int cdrStat; 
        unsigned int brtStat;
        unsigned int stbStat;
        unsigned int hwStat;
        unsigned int patStat;
        bool   errsValid;
        int errCounts[16];
    };

    //-------------------------------------------------------------------------------
    SERDES_STATUS_CODE decodeHwStatErr(unsigned int hwStat)
    {
	// bit1 system clock locked error
	// bit2 secondary clock locked error
	if ((hwStat & 0x2) || (hwStat & 0x4))
	    return SERDES_STATUS_PERIOD_LOCK;

	return SERDES_STATUS_NO_ERROR;
    }

    //-------------------------------------------------------------------------------
    void HeliosReadStatusCode::Read (const utl_IPinML& pins, SerdesStatusM1D& values)
    {
	// 1) Read the hw registers for status and store the data.
	// 2) Setup a precedence order for each register to go thru the data.
	// 3) The first register that has data for that pin is returned to the user.

	utl_IPinML iPins (pins); 

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

        SV3DResourceConverter rxLanes(heliosDriver->getHWAttrRX().getTesterBusResource());
        SV3DResourceConverter txLanes(heliosDriver->getHWAttrTX().getTesterBusResource());

	Helios::RuntimeManager &mgr(Helios::RuntimeManager::Reference());
        mgr.waitForCommitDataRate(); // call this method before any SV3D register read/write

	std::map<int, HeliosSegStat> segRslts; // Auto insert / initialize to zero.
        SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
	for(Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr) {
	    const Core::SitelessHwResource &segLanes(*segLaneItr);
            reg.setResource(segLanes); // Read each segment.
	    HeliosSegStat &sVals(segRslts[segLaneItr.getRegisterBus().getUid()]); 
	    sVals.hwStat  = reg.read(HELIOS::SV3D::DCV_HSTAT); // always read clock locked
	    if (segLanes.hasIntersect(rxLanes)) {
		sVals.cdrStat  = reg.read(HELIOS::SV3D::RX_CDR_STAT);
		sVals.brtStat  = sVals.stbStat  = reg.read(HELIOS::SV3D::STB_SYNC_RSLT); 
	    }
	    if (segLanes.hasIntersect(txLanes)) {
		sVals.patStat  = reg.read(HELIOS::SV3D::TX_PAT_STAT); // TX Pat Active
	    }
	}

	// Get the alarm codes
	SerdesAlarmsM1D alarmCodes(iPins.GetNumPins(), SERDES_ALARM_NONE);
	pAlarmCodes->Read(iPins,alarmCodes);

	// Iterate thru the pins and stuff values with the errorCode.
	// IntM1D rdVals(iPins.GetNumPins(), 0.0);
	utl_IPinMLIter pItr = iPins.Begin(); 
	utl_IRWEnumM1DIter viter(values, pItr); 
	for(; !pItr.End(); pItr++) {
	    unsigned int bMask(1 << (pItr->GetBoardChannel() - 1) % Helios::LANES_PER_SEGMENT); // 16chan per segment. BrdChan 1-16, need 0-15 for mask.
	    SERDES_STATUS_CODE statCode(SERDES_STATUS_NO_ERROR);
	    int pinIndex((*pItr).GetPinIndex());
	    const Core::ResourceItem &rsrcItem((*pItr).GetTesterBusResourceItem());
            const Core::ResourceItem &laneItem(SV3DResourceConverter(rsrcItem).getFirstResourceItem());
	    HeliosSegStat &sVals(segRslts[laneItem.getRegisterBus().getUid()]);

            if (pItr->GetHardwareType() == heliosDriver->GetRxHWType()) {
                if (mgr.getCompareOffResource().fullyContains(laneItem)) {
		statCode = SERDES_STATUS_IDLE;
            } // CompareOffPins
                else if (mgr.getSeqStartedRxLanes().fullyContains(laneItem)) {         
                if (sVals.hwStat != 0) statCode = decodeHwStatErr(sVals.hwStat);
                if (statCode == SERDES_STATUS_NO_ERROR) {
                    if (alarmCodes[(*pItr).GetSite()][pinIndex] != SERDES_ALARM_NONE) statCode = SERDES_STATUS_ALARM; // Currently HSI returns SERDES_ALARM_NONE only 
                        else {
                        bool hasFails;
                        if (!(sVals.cdrStat & bMask))
                            statCode = SERDES_STATUS_CLOCK_DATA_RECOVERY; // 0 indicates CDR issue.
                        else if ( (mgr.checkIfEyeMeasure(laneItem) || mgr.checkIfAnalogCapture(laneItem)) && !(sVals.stbStat & bMask) )
                            statCode = SERDES_STATUS_SYNC_KEY_TIMEOUT;
                        else if (!mgr.checkIfEyeMeasure(laneItem) && !mgr.checkIfAnalogCapture(laneItem) && !(sVals.brtStat & bMask))
                            statCode = SERDES_STATUS_SYNC_KEY_TIMEOUT;
                        else if (mgr.checkIfAnalogCapture(laneItem)) // Pin has Analog Capture setup.
                            statCode = SERDES_STATUS_IDLE;
                        else if (mgr.checkIfEyeMeasAndFail(laneItem, hasFails)) { // Pin is eyemeasure.
                            if (hasFails)
                                statCode = SERDES_STATUS_COMPARE_FAILURES; // Use eyemeasure fail indication.
                            else
                                statCode = SERDES_STATUS_IDLE;
                            } 
                            else {
                            if (!sVals.errsValid) {
                                reg.setResource(laneItem); // Read all Errors on segment.
                                Cosmos::ArrayOfInt rdArr(sVals.errCounts, sizeof(sVals.errCounts)/sizeof(int), false);
                                reg.dmaRead(HELIOS::SV3D::BRT_ERRCNT, rdArr);
                                sVals.errsValid = true;
                            }
                            if (sVals.errCounts[(pItr->GetBoardChannel()-1) % Helios::LANES_PER_SEGMENT] != 0)
                                statCode = SERDES_STATUS_COMPARE_FAILURES;
                            else
                                statCode = SERDES_STATUS_IDLE;  // default value for RX if no other status.
                        }
                        } // SERDES_ALARM_NONE
                    } // SERDES_STATUS_NO_ERROR
                } // getSeqStartedRxLanes()
                else {
                    statCode = SERDES_STATUS_IDLE;
                }
            } // Rx
            else { // Tx
                if (mgr.getSeqStartedTxLanes().fullyContains(laneItem) || mgr.getLoopbackLanes().fullyContains(laneItem)) {         
                    if (sVals.hwStat != 0) statCode = decodeHwStatErr(sVals.hwStat);
                    if (statCode == SERDES_STATUS_NO_ERROR) {
                        if (alarmCodes[(*pItr).GetSite()][pinIndex] != SERDES_ALARM_NONE) statCode = SERDES_STATUS_ALARM; // Currently HSI returns SERDES_ALARM_NONE only 
                        else {
                            statCode = SERDES_STATUS_HOME_KEEP_ALIVE; // default value for TX if no other status
                            if (mgr.getLoopbackLanes().fullyContains(laneItem) && (sVals.patStat & bMask)) statCode = SERDES_STATUS_RUNNING; // 1 is pat active
                            else {
                                // if pattern is running in fanout modes (X2Mode, X4Mode, X8Mode), read the status of primary channel (pattern is started on primary channels only)
                                // for fanout modes X2Mode, X4Mode the primary channel is in the same segment as the non-primary channels
                                // for X8Mode, the primary channel could be in different segment, therefore TX_PAT_STAT needs to be read for that segment (if it already doesn't exist)
                                Helios::FanOutMode fanOutMode = mgr.getFanOutMode(rsrcItem);
                                switch (fanOutMode) {
                                    case (Helios::X2Mode): 
                                    case (Helios::X4Mode): {
                                        Core::SitelessHwResource primaryLanes(mgr.getFanOutPrimaryRsrc(laneItem));
                                        if ( ! primaryLanes.empty()) {
                                            unsigned int bMaskPrimary(1 << (primaryLanes.getFirstResourceItem().getInstrRelativeId()) % Helios::LANES_PER_SEGMENT); // 16chan per segment. BrdChan 1-16, need 0-15 for mask.

                                            if (sVals.patStat & bMaskPrimary) statCode = SERDES_STATUS_RUNNING;
                                        }
                                        break; 
                                    }                       
                                    case (Helios::X8Mode): {
                                        Core::SitelessHwResource primaryLanes(mgr.getFanOutPrimaryRsrc(laneItem));

                                        if ( ! primaryLanes.empty()) {
                                            if (rsrcItem.getRegisterBus().getUid() != primaryLanes.getFirstResourceItem().getRegisterBus().getUid()) { // primary channel is in different segment
                                                std::map<int, HeliosSegStat>::iterator mapIter = segRslts.find(primaryLanes.getFirstResourceItem().getRegisterBus().getUid());
                                                if (mapIter == segRslts.end()) {// segment status Value for primaryLanes does not exist, read now.
                                                    for(Core::SegmentRsrcIter segItr(primaryLanes); !segItr.atEnd(); ++segItr) {
                                                        const Core::Resource &segLanes(*segItr);
                                                        reg.setResource(segLanes); // Read each segment.
                                                        HeliosSegStat &sValsTemp(segRslts[segItr.getRegisterBus().getUid()]); 
                                                        sValsTemp.patStat  = reg.read(HELIOS::SV3D::TX_PAT_STAT); // only TX Pat Active is read; RX status reg are not read;
                                                    }
                                                }
                                            }
                                            HeliosSegStat &sVals(segRslts[primaryLanes.getFirstResourceItem().getRegisterBus().getUid()]);
                                            unsigned int bMaskPrimary(1 << (primaryLanes.getFirstResourceItem().getInstrRelativeId()) % Helios::LANES_PER_SEGMENT); // 16chan per segment. BrdChan 1-16, need 0-15 for mask.

                                            if (sVals.patStat & bMaskPrimary) statCode = SERDES_STATUS_RUNNING;
                                        }
                                        break;
                                    }
                                    default:  {// (Helios::X1Mode)
                                        if (sVals.patStat & bMask)
                                            statCode = SERDES_STATUS_RUNNING; // 1 is pat active
                                        break;
                                    }
                                } // switch
                            } // !getLoopbackLanes()
                        } // !SERDES_ALARM_NONE
                    } // SERDES_STATUS_NO_ERROR
                } // getSeqStartedTxLanes() || getLoopbackLanes()
            else {
                    statCode = SERDES_STATUS_HOME_KEEP_ALIVE;                 
            }
            } // Tx
	    *viter = statCode;
	}
    }

    // -------------------------------------------------------------
    // -------------------------------------------------------------
    const double MIN_TIMEOUT(0.0);
    const double MAX_TIMEOUT(120.0);
    const double DEFAULT_TIMEOUT(1.0);
    class HeliosTimeout : public UTL_PROPERTY_FLOAT_S {
    public:
        HeliosTimeout () :
            UTL_PROPERTY_FLOAT_S (UTL_SERDES_PR_TIMEOUT,
                                  (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                              UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                              UTL_PROPERTY_WITHOUT_LOCAL_SS |
                                                              UTL_PROPERTY_WITH_CONCURRENT_CACHE),
                                  DEFAULT_TIMEOUT) { }
        void GetConstraints (double& min, double& max) const { min = MIN_TIMEOUT; max = MAX_TIMEOUT; }
        void GetConstraints (int hwtype, double& min, double& max) const { GetConstraints(min,max); }
    };
    static HeliosTimeout *_heliosTimeout(0);
}

//-------------------------------------------------------------------------------
double HELIOS_DRIVER::GetTimeout() 
{
    if (!_heliosTimeout) return DEFAULT_TIMEOUT;
    return _heliosTimeout->GetCache();
}

void HELIOS_DRIVER::InitializeMisc()
{
    propMgr = GetPropertyManager();

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage());
    int maxChannels = maxResourcesPerBucket * Helios::MAX_DUTCHANNELS_PER_BOARD;

    RegisterProperty(prPinTypeCoupling = new HeliosPinTypeCoupling(maxChannels));
    RegisterProperty(new HeliosPinTypeInterpreter(this, GetLaneIndexer()));
    RegisterProperty(new HeliosReadPinStatus(GetLaneIndexer()));
    RegisterProperty(new HeliosInitializeDefaults());
    HeliosReadAlarmCodes *prAlarmCodes(new HeliosReadAlarmCodes());
    RegisterProperty(prAlarmCodes);
    RegisterProperty(new HeliosReadStatusCode(this, prAlarmCodes));
    RegisterProperty(_heliosTimeout = new HeliosTimeout());
}


//-------------------------------------------------------------------------------
void HELIOS_DRIVER::InitializeTrigger()
{
    // common Trigger status.  Set to CONNECT_ON when ConnectTrigger()/ConnectDUTTrigger() are called.  Set to CONNECT_OFF when DisconnectTrigger() is called
    HeliosTriggerStatus *prTrigStatus(new HeliosTriggerStatus(GetTxRxInstIndexer()));
    RegisterProperty(prTrigStatus);

    HeliosTriggerDUTStatus *prTrigDUTStatus(new HeliosTriggerDUTStatus(GetTxRxInstIndexer()));
    RegisterProperty(prTrigDUTStatus);

    HeliosTriggerSyncRefStatus *prTrigSyncRefStatus(new HeliosTriggerSyncRefStatus(GetTxRxInstIndexer()));
    RegisterProperty(prTrigSyncRefStatus);

    HeliosTriggerSyncRef *prTrigSyncRef(new HeliosTriggerSyncRef(GetTxRxInstIndexer()));
    RegisterProperty(prTrigSyncRef);

    HeliosTriggerConnect *prTrigConnect(new HeliosTriggerConnect(this, GetTxRxInstIndexer(), prTrigSyncRefStatus,  prTrigSyncRef, prTrigStatus, prTrigDUTStatus));
    RegisterProperty(prTrigConnect);

    HeliosTriggerDUTConnect *prTrigDutConnect(new HeliosTriggerDUTConnect(this, GetTxRxInstIndexer(), prTrigDUTStatus, prTrigStatus, prTrigSyncRefStatus,  prTrigSyncRef));
    RegisterProperty(prTrigDutConnect);
}
