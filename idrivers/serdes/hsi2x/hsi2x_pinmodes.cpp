// *****************************************************************************
// hsi2x_pinmodes.cpp ::  This is the Helios pin modes physical driver.
// *****************************************************************************
#include "dev/UTLDigitalSupport.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/helios_sv3/manageHwRuntime.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "hsi2x_driver.h"
#include <dev/UTL_LevelsSupport.h>
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/manager/ThreadInfo.h>
// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "hsi2x_properties.h"
#include "cosmlib/numeric/EngValue.h"   // for VoltageValue
#include "testerbus/resource/RsrcItemIter.h"

using namespace LTXC;
using namespace LTXC::Helios;
using Helios::SV3DResourceConverter;
namespace LTXC {
    namespace PHX_HSI2X { 
        typedef utl_IRWDataM1DIter<UTL::SV_STRING> utl_IRWStringM1DIter;
        typedef utl_IRDataM1DIter<UTL::SV_STRING> utl_IRStringM1DIter;
    
        enum XPinModes {
            XPIN_DIFF = 0,
            XPIN_CPHY,
            NUM_XPINMODE
        };        
        // ----------------------------------------------------------------------------------------
        // local methods
        // ----------------------------------------------------------------------------------------    
        const char* GetJitterModeName(SerdesJitterModeS mode)
        {
            switch(mode) {
                case SERDES_JT_MODE_OFF:     return "SERDES_JT_MODE_OFF";
                case SERDES_JT_MODE_PATTERN: return "SERDES_JT_MODE_PATTERN";
                case SERDES_JT_MODE_ON:      return "SERDES_JT_MODE_ON";
                default:                     return "SERDES_JT_MODE_UNKNOWN";
            }
        }
    
        std::set<int> JitterLanesUsage; // set<lane>
    
        // call this method after ValidateGroupJitterModes()/ValidateControl()
        bool CheckJitterLicense (const utl_IPinML& ipins, const SerdesJitterModeM1D& values)
        {
            std::set<int> JitterOnPinIndex; // set<PinIndex>
            std::set<int> JitterOffPinIndex; // set<PinIndex>
            std::set<int> tempJitterLanesUsage(JitterLanesUsage); // set<lane>
    
            // Step_1: Get On/Off value for PinIndex from ActiveSites
            utl_IPinML txPins(ipins);
            HELIOS_DRIVER * heliosDriver(HeliosDriverMrg::getInstance()->getHeliosDriver(ipins));
            if (heliosDriver != NULL) {
                txPins.SetFilter(heliosDriver->GetTxHWType());       
                utl_IPinMLIter pItr(txPins.Begin()); 
                utl_IREnumM1DIter viter(values, pItr); 
                for(; !pItr.End(); pItr++) {           
                    if ( ((SERDES_JITTER_MODE)*viter) == SERDES_JT_MODE_ON) {
                        JitterOnPinIndex.insert(pItr->GetPinIndex());
                    }
                    else {
                        JitterOffPinIndex.insert(pItr->GetPinIndex());
                    }
                }
            }
            // Step_2: Find number of lanes with SERDES_JT_MODE_ON for LoadedSites (using PinIndex from Step_1)
            int npins = ipins.GetNumPins();
            for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
                for (int ii = 0; ii < npins; ii++) {
                    utl_PinSRec Rec = ipins.GetFilteredPinRec(*siteIter, ii);
                    std::set<int>::iterator SetOnIter = JitterOnPinIndex.find(Rec.GetPinIndex());
                    if (SetOnIter != JitterOnPinIndex.end()) {
                        tempJitterLanesUsage.insert(Rec.GetInstance()/(Helios::NUM_DUTCHANNELS_PER_LANE));
                    }
                    std::set<int>::iterator SetOffIter = JitterOffPinIndex.find(Rec.GetPinIndex());
                    if (SetOffIter != JitterOffPinIndex.end()) {
                        tempJitterLanesUsage.erase(Rec.GetInstance()/(Helios::NUM_DUTCHANNELS_PER_LANE));
                    }
                }
            }
    
            // Step_3: Check License
            bool status = heliosDriver->CheckLicense("HS-TX-JITTER", tempJitterLanesUsage.size());
    
            // Step_4: Update JitterLanesUsage for future validation
            if (status) {
                JitterLanesUsage = tempJitterLanesUsage;
            }
    
            return status;
        }
    
        // ----------------------------------------------------------------------------------------
        // HSI2xDrvMode
        // ----------------------------------------------------------------------------------------    
       HSI2xDrvMode::HSI2xDrvMode(HELIOS_DRIVER * hsi2xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_DRV_MODE> (UTL_SERDES_PR_DRVMODE, 
                                                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | 
                                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                     1, SERDES_DRV_MODE_PAT, idxr, 
                {SERDES_DRV_MODE_PAT, SERDES_DRV_MODE_LOW, SERDES_DRV_MODE_HIGH, SERDES_DRV_MODE_LOOPBACK}),
            heliosDriver(hsi2xDrv)
        {
            // Intentionally left blank
        }
    
        void HSI2xDrvMode::Write(const utl_IPinML& ipins, const SerdesDrvModeM1D& values)
        {
            Core::Resource driveLoRsrc;   
            Core::Resource driveHiRsrc;   
            Core::Resource drivePatRsrc;   
            Core::Resource driveLoopRsrc;   
            
            // Iterate thru the pins and get resources for each drive mode
            utl_IPinML txPins(ipins);
            txPins.SetFilter(heliosDriver->GetTxHWType());
            const Core::Resource &txRsrc(txPins.GetFilteredTesterBusResource());
            if (txRsrc.empty())
                return;
    
            if (values.GetDataConfig() == SV_SCALAR_S) {
                switch ((SERDES_DRV_MODE)values.GetScalarValue()) {
                    case SERDES_DRV_MODE_PAT:
                        drivePatRsrc = txRsrc;
                        break;
                    case SERDES_DRV_MODE_LOW:
                        driveLoRsrc = txRsrc;
                        break;
                    case SERDES_DRV_MODE_HIGH:
                        driveHiRsrc = txRsrc;
                        break;
                    case SERDES_DRV_MODE_LOOPBACK:
                        driveLoopRsrc = txRsrc;
                        break;
                }
            }
            else {
                utl_IPinMLIter pItr(txPins.Begin()); 
                utl_IREnumM1DIter viter(values, pItr); 
                for(; !pItr.End(); pItr++) {
                    switch ((SERDES_DRV_MODE)*viter) {
                        case SERDES_DRV_MODE_PAT:
                            drivePatRsrc |= pItr->GetTesterBusResourceItem();
                            break;
                        case SERDES_DRV_MODE_LOW:
                            driveLoRsrc |= pItr->GetTesterBusResourceItem();                    
                            break;
                        case SERDES_DRV_MODE_HIGH:
                            driveHiRsrc |= pItr->GetTesterBusResourceItem();                    
                            break;
                        case SERDES_DRV_MODE_LOOPBACK:
                            driveLoopRsrc |= pItr->GetTesterBusResourceItem();
                            break;
                    }
                }
            }
            
            Helios::RuntimeManager::Reference().setDriveMode(
                SV3DResourceConverter(driveLoRsrc),
                SV3DResourceConverter(driveHiRsrc),
                SV3DResourceConverter(drivePatRsrc),
                SV3DResourceConverter(driveLoopRsrc));
    
            // HELP: This is a lane implementation. Should this be lane or channel implementation?
            SetCache(ipins, values);
        }
    

        // ----------------------------------------------------------------------------------------
        // HSI2xCmpMode
        // ----------------------------------------------------------------------------------------    
        HSI2xCmpMode::HSI2xCmpMode(HELIOS_DRIVER * hsi2xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_CMP_MODE> (UTL_SERDES_PR_CMPMODE, 
                                                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | 
                                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                     1, SERDES_CMP_MODE_PATTERN, idxr,
                                                     {SERDES_CMP_MODE_PATTERN, SERDES_CMP_MODE_OFF}),
            heliosDriver(hsi2xDrv)
        {
            // Intentionally left blank
        }
    
        void HSI2xCmpMode::Write(const utl_IPinML& ipins, const SerdesCmpModeM1D& values)
        {
            Core::Resource cmpOffRsrc;   
            Core::Resource cmpPatRsrc;   
            
            // Iterate thru the pins and get resources for each drive mode
            utl_IPinML rxPins(ipins);
            rxPins.SetFilter(heliosDriver->GetRxHWType());
            const Core::Resource &rxRsrc(rxPins.GetFilteredTesterBusResource());
            if (rxRsrc.empty())
                return;
    
            if (values.GetDataConfig() == SV_SCALAR_S) {
                switch ((SERDES_CMP_MODE)values.GetScalarValue()) {
                    case SERDES_CMP_MODE_PATTERN:
                        cmpPatRsrc = rxRsrc;
                        break;
                    case SERDES_CMP_MODE_OFF:
                        cmpOffRsrc = rxRsrc;
                        break;
                }
            }
            else {
                utl_IPinMLIter pItr(rxPins.Begin()); 
                utl_IREnumM1DIter viter(values, pItr); 
                for(; !pItr.End(); pItr++) {
                    switch ((SERDES_CMP_MODE)*viter) {
                        case SERDES_CMP_MODE_PATTERN:
                            cmpPatRsrc |= pItr->GetTesterBusResourceItem();
                            break;
                        case SERDES_CMP_MODE_OFF:
                            cmpOffRsrc |= pItr->GetTesterBusResourceItem();                    
                            break;
                    }
                }
            }
            
            Helios::RuntimeManager::Reference().setCompareMode(
                SV3DResourceConverter(cmpOffRsrc),
                SV3DResourceConverter(cmpPatRsrc));
    
            // HELP: This is a lane implementation. Should this be lane or channel implementation?
            SetCache(ipins, values);
        }

        // ----------------------------------------------------------------------------------------
        // HSI2xLoadMode
        // ----------------------------------------------------------------------------------------        
        HSI2xLoadMode::HSI2xLoadMode(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_LOAD_MODE> (UTL_SERDES_PR_LOADMODE, 
                                                      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | 
                                                                                 UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                 UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                      1, SERDES_LD_MODE_OFF, idxr, {SERDES_LD_MODE_OFF})
        {
            // Intentionally left blank
        }
        
    
        // ----------------------------------------------------------------------------------------
        // HSI2xCommonMode
        // ----------------------------------------------------------------------------------------        
        HSI2xCommonMode::HSI2xCommonMode(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_COMMON_MODE> (UTL_SERDES_PR_COMMONMODE,
                            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS),
                            1, SERDES_COM_MODE_OFF, idxr)
        {
            AddConstraint(SERDES_COM_MODE_OFF);
            AddConstraint(SERDES_COM_MODE_ON);
        }
    
        bool HSI2xCommonMode::Validate(const utl_IPinML& iPins, const SerdesCommonModeM1D& value) const
        {
            bool result = true;
            utl_IPinML txPins(iPins);
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            if (hsi2xDriver != NULL) {
                txPins.SetFilter(hsi2xDriver->GetTxHWType());
                if (txPins.GetFilteredTesterBusResource().any()) {        
                    utl_IPinMLIter pinItr;
                    utl_IREnumM1DIter commonModeIter(value, pinItr);
                    int numFails = 0;
                    stringstream pinError;
                    for (pinItr = txPins.Begin(); !pinItr.End() && numFails < 5; ++pinItr)
                    {
                        const utl_PinSRec &pRec = *pinItr;
                        int const inst(hsi2xDriver->GetLaneIndexer().GetPinInstance(pRec));   // vswing cache is using laneindexer
                        double const vswing(hsi2x_vswing->GetCache(inst));  
                        if (vswing < UTL_HELIOS_VSWING_MIN) {
                            pinError << "Unable to set the Vswing value of pin(s): " << pRec.GetResourceName()
                                     << ", site: " << pRec.GetSite()
                                     << " for the " << Helios::UTL_INSTR_NAME_HSI2x 
                                     << " instrument. The Vswing value of " << Cosmos::VoltageValue(vswing) 
                                     << " is less than the instrument's minimum range of 20mV."
                                     << std::endl;
                            numFails++;
                        } else {
                            if (*commonModeIter == SERDES_COM_MODE_ON) {
                                if (vswing > UTL_HELIOS_VSWING_HALF_MAX) {
                                    pinError << "Unable to set the Vswing value of pin(s): " << pRec.GetResourceName()
                                             << ", site: " << pRec.GetSite()
                                             << " for the " << Helios::UTL_INSTR_NAME_HSI2x 
                                             << " instrument. The Vswing value of " << Cosmos::VoltageValue(vswing) 
                                             << " exceeds the instrument's maximum range of 500mV when common mode is enabled."
                                             << std::endl;
                                    numFails++;
                                }
                            } else {
                                if (vswing > UTL_HELIOS_VSWING_MAX) {
                                    pinError << "Unable to set the Vswing value of pin(s): " << pRec.GetResourceName()
                                             << ", site: " << pRec.GetSite()
                                             << " for the " << Helios::UTL_INSTR_NAME_HSI2x 
                                             << " instrument. The Vswing value of " << Cosmos::VoltageValue(vswing) 
                                             << " exceeds the instrument's maximum range of 1V when common mode is disabled."
                                             << std::endl;
                                    numFails++;
                                }
                            }
                        }
                        utl_IPinMLIter pairpinItr;
                        utl_IREnumM1DIter pairCommondModeIter(value, pairpinItr);
                        const int searchPinInst((pRec.GetInstance())^1);
                        //cout << "for inst = " << pRec.GetInstance() << " search inst = ";

                        for (pairpinItr = pinItr; !pairpinItr.End() && numFails < 5; ++pairpinItr)
                        {
                            const utl_PinSRec &pairRec = *pairpinItr;                            
                            int const pairinst(pairRec.GetInstance());
                            //cout << pairinst << ", ";
                            if (searchPinInst == pairinst) 
                            {
                                if (*commonModeIter != *pairCommondModeIter)
                                {
                                    pinError << "  VcomMode = " << *commonModeIter << " for pin: " << pRec.GetPinName() << ", Site_" << pRec.GetSite() 
                                             << ", Resource \'" << pRec.GetResourceName() << " does not match with VcomMode = " <<  *pairCommondModeIter
                                             << " for its pin-pair: " << pairRec.GetPinName() 
                                             << ", Site_" << pairRec.GetSite() 
                                             << ", Resource \'" << pairRec.GetResourceName() << endl;
                                    numFails++;
                                }
                            }
                        }
                        //cout << endl;
                        if (numFails >= 5)
                            pinError << "..." << std::endl << std::endl;
                    }    
                    if (numFails) {
                        stringstream msg;
                        msg << "HSI2x Instrument: Invalid setup requested for SetCommonMode." << endl
                            << pinError.str().c_str();
                            
                        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                        msg.str().c_str(),
                                        *propMgr->GetCurrentPins(), NO_SITES,
                                        "Property", this->GetName(),
                                        propMgr->GetPropertyName(UTL_SERDES_PR_COMMONMODE), value,
                                        __FILE__, __LINE__);
                        result = false;
                    } 
                }
            }           
            return result;
        }
      
        void HSI2xCommonMode::Write(const utl_IPinML& iPins, const SerdesCommonModeM1D& value)
        {
            using namespace LTXC::PHX_HSI2x::SEG1::HS2;
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register& reg(hwc.getRegister());
        
            // program hw and update cache
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            if (hsi2xDriver != NULL) {
                utl_IPinML txPins(iPins);
                txPins.SetFilter(hsi2xDriver->GetTxHWType());
                if (txPins.GetFilteredTesterBusResource().any()) 
                {
                    static Core::Resource TxPRsrc("HSI2x_TXP");
                    static Core::Resource TxNRsrc("HSI2x_TXN");
                    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
                    UTL_PROPERTY_PINBASE_INDEXER const &indexer(hsi2xDriver->GetPNIndexer());
                                               
                    IntM1D wrValue(txPins.GetNumPins(), 0);                    
                    if (value.GetDataConfig() == SV_SCALAR_S)
                    {
                        SERDES_COMMON_MODE commonMode = value.GetScalarValue();
                        Core::Resource usrRsrc(txPins.GetFilteredTesterBusResource());
                        
                        for (Core::SegmentRsrcIter segIter(usrRsrc); !segIter.atEnd(); ++segIter)
                        {
                            Core::SitelessHwResource progPins;
                            for (Core::RsrcItemIter rItr(*segIter); !rItr.atEnd(); ++rItr) 
                            { 
                                const Core::ResourceItem &rItem(rItr.getResourceItem());
                                progPins += rItem;
                                if      (TxPRsrc.contains(rItem)) progPins += rMgr.getResourceItem(rItem.getRsrcNum() + 64);  // include N pin
                                else if (TxNRsrc.contains(rItem)) progPins += rMgr.getResourceItem(rItem.getRsrcNum() - 64);  // include P pin
                            }
                            reg.setResource(progPins);
                            reg.write(DUT_CONNECT, ((commonMode << DUT_CONNECT_VCOM_MODE_OFFSET) | DUT_CONNECT_VCOM_MODE_WE) );
                        }
                        if (commonMode == SERDES_COM_MODE_ON)
                            wrValue = 0x2;
                        SetCache(txPins, value); 
                    }  else {
                        utl_IPinMLIter pinItr;
                        utl_IREnumM1DIter commonModeIter(value, pinItr);
                        utl_IRWIntM1DIter wrValueItr(wrValue, pinItr);
                        for (pinItr = txPins.Begin(); !pinItr.End(); ++pinItr) 
                        {
                            const utl_PinSRec &pRec = *pinItr;
                            int const inst(indexer.GetPinInstance(pRec));   // vcommode is using laneindexer
                            Core::SitelessHwResource progPins;
                            const Core::ResourceItem &rItem(pinItr->GetTesterBusResourceItem());
                            progPins += rItem;
                            if      (TxPRsrc.contains(rItem)) progPins += rMgr.getResourceItem(rItem.getRsrcNum() + 64);  // include N pin
                            else if (TxNRsrc.contains(rItem)) progPins += rMgr.getResourceItem(rItem.getRsrcNum() - 64);  // include P pin
                        
                            reg.setResource(progPins);
                            reg.write(DUT_CONNECT, ((*commonModeIter << DUT_CONNECT_VCOM_MODE_OFFSET) | DUT_CONNECT_VCOM_MODE_WE) );                        
                            SetCache(inst, *commonModeIter);
                            if (*commonModeIter == SERDES_COM_MODE_ON)
                                *wrValueItr = 0x2;
     
                        }
                    }                
                    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write
                    Helios::HelperMethods::doHwWrite(txPins, wrValue, HELIOS::SV3D::TX_AMP_STATE);
                }
            }
        }
    
        // ----------------------------------------------------------------------------------------
        // HSI2xJitterControlOnly
        // ----------------------------------------------------------------------------------------    
        HSI2xJitterControlOnly::HSI2xJitterControlOnly(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<HSI_JITTER_CONTROL> (UTL_SERDES_PR_JITTER_CONTROL_ONLY, 
                                                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | 
                                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                        1, HSI_JIT_CTL_NONE, idxr,
        {HSI_JIT_CTL_NONE, HSI_JIT_CTL_DJ, HSI_JIT_CTL_RJ,HSI_JIT_CTL_DJRJ})
        {
            // Intentionally left blank
        }
    
        // ----------------------------------------------------------------------------------------
        // HSI2xJitterMode
        // ----------------------------------------------------------------------------------------    
        HSI2xJitterMode::HSI2xJitterMode(HELIOS_DRIVER * hsi2xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr, HSI2xJitterControlOnly *pCtrl) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_MODE> (UTL_SERDES_PR_JITTERMODE, 
                                                       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | 
                                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                        1, SERDES_JT_MODE_OFF, idxr,
                                                        {SERDES_JT_MODE_OFF, SERDES_JT_MODE_ON}),
            pJitterControl(pCtrl),
            heliosDriver(hsi2xDrv)

        {
            // Intentionally left blank
        }
    
    
        //--------------------------------------------------------
    
        bool HSI2xJitterMode::ValidateGroupJitterModes (const utl_IPinML& iPins, const SerdesJitterModeM1D& values) const
        {
            // Since Validate is defined the constraints need to be checked in this function.
        
            bool result (true);
        
            // if single value then return
            if (values.GetDataConfig() == SV_SCALAR_S)
                return result;
        
            utl_IPinML txPins(iPins);
            txPins.SetFilter(heliosDriver->GetTxHWType());
            if (txPins.GetFilteredTesterBusResource().empty())
                return result;
        
            utl_IPinMLIter pItr(txPins.Begin()); 
            utl_IREnumM1DIter viter(values, pItr); 
            TxGroups modeGroups;
            for(; !pItr.End(); pItr++) {
                bool res (modeGroups.Submit((*pItr), (double)(*viter)));
                if (res == false) {
                    result = false;
                    utl_PinSRec prevSRec;
                    double prevVal(0);
                    modeGroups.GetSRecVal((*pItr), prevSRec, prevVal);
                    StringS prevPin (prevSRec.GetPinName());
                    StringS curPin (pItr->GetPinName());
                    StringS prevRsc (prevSRec.GetResourceName());
                    StringS curRsc (pItr->GetResourceName());
            
                    EV_String errStr;
                    errStr.sprintf("Unable to set the Jitter Mode. The %s instrument utilizes shared resources ", EV_NS((const char *)(heliosDriver->GetDriverName())));
                    errStr.concatSprintf("for controlling jitter enable, jitter amplitude, jitter frequency, and jitter mode. The instrument supports eight ");
                    errStr.concatSprintf("unique jitter settings per four TX lanes. The following two pins are in conflict with one another for the Jitter Mode values:");
                    errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %s, while", static_cast<const char *>(prevPin), static_cast<const char *>(prevRsc), GetJitterModeName((SERDES_JITTER_MODE)prevVal));
                    errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %s.", static_cast<const char *>(curPin), static_cast<const char *>(curRsc), GetJitterModeName((SERDES_JITTER_MODE)(*viter)));
                    errStr.concatSprintf("\nOnly one value per group is allowed. See the on-line user documentation for additional details regarding the eight groups of four lanes.");
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errStr.getString (), *propMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
        
                if (result == false)
                    break;  // break from for loop.
            }
            return result; 
        }
        
        void HSI2xJitterMode::Write (const utl_IPinML& ipins, const SerdesJitterModeM1D& values)
        {
            // There isn't an individual control for turning deterministic jitter
            // or random jitter on/off.  Instead we will program the amplitude to 0
            // to make the driver act as iff the jitter is off.
            // Get the jitter amplitude settings from cache.
            // If Jitter Mode is OFF then write the Amplitude to 0.
            // If Jitter Mode is ON the write the Amplitude to the cache amp value.
            // After writing the values, set the cache back to what it was
            // as the mode driver should not set the cache for amplitude drivers.
        
            bool result (ValidateGroupJitterModes (ipins, values));
            if (result == false) {
                return;
            }
        
            result = CheckJitterLicense(ipins, values);
            if (result == false) {
                return;
            }
        
            Core::Resource jitterOffRsrc;   
            Core::Resource jitterOnRsrc;   
        
            HSIJitterControlM1D controlValues(ipins.GetNumPins(), HSI_JIT_CTL_NONE);
        
            FloatM1D cacheDetAmp(ipins.GetNumPins(), 0);
            FloatM1D cacheRanAmp(ipins.GetNumPins(), 0);
        
            ((UTL_PROPERTY_FLOAT_PM1D*)propMgr->GetPropertyInstance(UTL_SERDES_PR_JITTER_AMPLITUDE))->Get(ipins, cacheDetAmp);
            ((UTL_PROPERTY_FLOAT_PM1D*)propMgr->GetPropertyInstance(UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE))->Get(ipins, cacheRanAmp);
        
            FloatM1D DetAmp(ipins.GetNumPins(), 0);  // default value to set amp to 0
            FloatM1D RanAmp(ipins.GetNumPins(), 0);  // default value to set amp to 0
            
            // Iterate thru the pins and get resources for each drive mode
            utl_IPinML txPins(ipins);
            txPins.SetFilter(heliosDriver->GetTxHWType());
            const Core::Resource &txRsrc(txPins.GetFilteredTesterBusResource());
            if (txRsrc.empty())
                return;
        
            if (values.GetDataConfig() == SV_SCALAR_S) {
                switch ((SERDES_JITTER_MODE)values.GetScalarValue()) {
                    case SERDES_JT_MODE_OFF:
                        jitterOffRsrc = txRsrc;
                        controlValues = HSI_JIT_CTL_NONE;
                        break;
                    case SERDES_JT_MODE_ON:
                        jitterOnRsrc = txRsrc;  
                        controlValues = HSI_JIT_CTL_DJRJ;       
                        // copy the cache values into the new values to be written
                        DetAmp = cacheDetAmp;
                        RanAmp = cacheRanAmp;
                        break;
                    default:
                        jitterOffRsrc = txRsrc; //  can't get here due to constraints.
                        controlValues = HSI_JIT_CTL_NONE;                  
                        break;
                }
            }
            else {
                utl_IPinMLIter pItr(txPins.Begin()); 
                utl_IREnumM1DIter viter(values, pItr); 
                utl_IRWFloatM1DIter diter(DetAmp, pItr);
                utl_IRWFloatM1DIter riter(RanAmp, pItr);
                utl_IRFloatM1DIter cditer(cacheDetAmp, pItr);
                utl_IRFloatM1DIter criter(cacheRanAmp, pItr);     
                for(; !pItr.End(); pItr++) {
                    int pinIndex = (*pItr).GetPinIndex();
                    switch ((SERDES_JITTER_MODE)*viter) {
                        case SERDES_JT_MODE_OFF:
                            jitterOffRsrc |= pItr->GetTesterBusResourceItem();
                            controlValues[(*pItr).GetSite()][pinIndex] = HSI_JIT_CTL_NONE;
                            break;
                        case SERDES_JT_MODE_ON:
                            jitterOnRsrc |= pItr->GetTesterBusResourceItem();    
                            controlValues[(*pItr).GetSite()][pinIndex] = HSI_JIT_CTL_DJRJ;   
                            (*diter) = (*cditer);
                            (*riter) = (*criter);
                            break;
                        default:
                            jitterOffRsrc |= pItr->GetTesterBusResourceItem(); //  can't get here due to constraints.  
                            controlValues[(*pItr).GetSite()][pinIndex] = HSI_JIT_CTL_NONE;                 
                            break;
                    }
                }
            }
                
            // Set the Jitter Mode Cache
            SetCache(ipins, values);
        
            // Set the Jitter Control Cache
            pJitterControl->SetCache(ipins, controlValues);
        
            // Write the Jitter Amplitude settings
            // This will will potentially set the cache to 0 values 
            // which we don't want so write the cache again afterwards.
            propMgr->WriteProperty(UTL_SERDES_PR_JITTER_AMPLITUDE, ipins, DetAmp);
            propMgr->WriteProperty(UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE, ipins, RanAmp);
        
            // From this driver turn on/off both random and deterministic jitter.
            SV3DResourceConverter jitterOffLanes(jitterOffRsrc);
            SV3DResourceConverter jitterOnLanes(jitterOnRsrc);
            Helios::RuntimeManager::Reference().setJitterStartState(
                jitterOffLanes,
                jitterOnLanes,
                jitterOffLanes,
                jitterOnLanes);
        
            // Write the cache back to original user values
            ((UTL_PROPERTY_FLOAT_PM1D*)propMgr->GetPropertyInstance(UTL_SERDES_PR_JITTER_AMPLITUDE))->SetCache(ipins, cacheDetAmp);
            ((UTL_PROPERTY_FLOAT_PM1D*)propMgr->GetPropertyInstance(UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE))->SetCache(ipins, cacheRanAmp);
        }


        // ----------------------------------------------------------------------------------------
        // HSI2xJitterWithControl
        // ----------------------------------------------------------------------------------------    
        HSI2xJitterWithControl::HSI2xJitterWithControl(HELIOS_DRIVER * hsi2xDrv, HSI2xJitterMode *pMode, HSI2xJitterControlOnly *pCtrl) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_JITTER_WITH_CONTROL, 
                                      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | 
                                                                 UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                 UTL_PROPERTY_WITHOUT_GLOBAL_SS )),
                                       pJitterMode(pMode),
                                       pJitterControl(pCtrl),
                                       heliosDriver(hsi2xDrv)
        {
            // Intentionally left blank
        }
        
        bool HSI2xJitterWithControl::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
        {
            // To avoid parsing twice, Validate will be done in Write()
            return true;
        }
    
        bool HSI2xJitterWithControl::Validate (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) const
        {
            // To avoid parsing twice, Validate will be done in Write()
            return true;
        }
    
        bool ValidateControlString(const std::string& cstring, HSI_JITTER_CONTROL& control)
        {
            bool foundDJ(false), foundRJ(false), foundComma(false);
        
            if (cstring.empty() == true) {
                control = HSI_JIT_CTL_DJRJ;
                return true;  // empty string is valid
            }
        
            if (cstring.find_first_not_of("DRJ, ") != std::string::npos) {
                return false;  // found a character that didn't belong
            }
            
            int const len(cstring.size());
            for (int ii = 0; ii < len; ii++) {
                if (cstring[ii] == ' ')  { // ignore space
                    continue;
                }
                if (cstring[ii] == 'D') {
                    if (cstring[ii+1] =='J') {
                        foundDJ = true;
                        ii++;
                    }
                    else
                        return false;
                }
                else if (cstring[ii] == 'R') {
                    if (cstring[ii+1] =='J') {
                        foundRJ = true;
                        ii++;
                    }
                    else
                        return false;
                }
                else if (cstring[ii] == ',') {
                    foundComma = true;
                }
                else { // found something that should not be there
                    return false;
                }
            }
        
            if (foundDJ && foundRJ && foundComma) {
                control = HSI_JIT_CTL_DJRJ;
                return true;
            }
            else if (foundDJ && foundRJ) {
                return false;  // Need comma seperation for more than one defined.
            }
            else if (foundDJ) {
                control = HSI_JIT_CTL_DJ;
                return true;  
            }
            else if (foundRJ) {
                control = HSI_JIT_CTL_RJ;
                return true;  
            }
                     
            return false;
        }
    
    
        const char* GetControlStringFromEnum(const HSI_JITTER_CONTROL& control)
        {
            const char *result;
            
            switch (control) {
                case HSI_JIT_CTL_DJ:
                    result = "DJ";
                    break;
                case HSI_JIT_CTL_RJ:
                    result = "RJ";
                    break;
                case HSI_JIT_CTL_DJRJ:
                    result = "DJ,RJ";
                    break;
                case HSI_JIT_CTL_NONE:
                    result = "";
                    break;
                default:
                    result = "";
                    break;
            }
        
            return result;
        } 
    
        bool HSI2xJitterWithControl::ValidateGroupJitterModeAndControl (const utl_IPinML& iPins, const SerdesJitterModeM1D& mvalues, HSIJitterControlM1D& cvalues)
        {
            bool result (true);
        
            // if single value then no need to validate
            bool modeScalar (false);
            bool controlScalar (false);
            if (mvalues.GetDataConfig() == SV_SCALAR_S) 
                modeScalar = true;
            if (cvalues.GetDataConfig() == SV_SCALAR_S) 
                controlScalar = true;
        
            if ((modeScalar == true) && (controlScalar == true))
                return result;
        
            utl_IPinML txPins(iPins);
            txPins.SetFilter(heliosDriver->GetTxHWType());
            if (txPins.GetFilteredTesterBusResource().empty())
                return result;
        
            utl_IPinMLIter pItr(txPins.Begin()); 
            utl_IREnumM1DIter mviter(mvalues, pItr); 
            utl_IREnumM1DIter cviter(cvalues, pItr); 
            TxGroups modeGroups;
            TxGroups controlGroups;
            for(; !pItr.End(); pItr++) {
                // check that modes are in correct groups.
                if (modeScalar == false) {
                    bool mres (modeGroups.Submit((*pItr), (double)(*mviter)));
                    if (mres == false) {
                        result = false;
                        utl_PinSRec prevSRec;
                        double prevVal(0);
                        modeGroups.GetSRecVal((*pItr), prevSRec, prevVal);
                        StringS prevPin (prevSRec.GetPinName());
                        StringS curPin (pItr->GetPinName());
                        StringS prevRsc (prevSRec.GetResourceName());
                        StringS curRsc (pItr->GetResourceName());
            
                        EV_String errStr;
                        errStr.sprintf("Unable to set the Jitter Mode. The %s instrument utilizes shared resources ", EV_NS((const char *)(heliosDriver->GetDriverName())));
                        errStr.concatSprintf("for controlling jitter enable, jitter amplitude, jitter frequency, and jitter mode. The instrument supports eight ");
                        errStr.concatSprintf("unique jitter settings per four TX lanes. The following two pins are in conflict with one another for the Jitter Mode values:");
                        errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %s, while", static_cast<const char *>(prevPin), static_cast<const char *>(prevRsc), GetJitterModeName((SERDES_JITTER_MODE)prevVal));
                        errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %s.", static_cast<const char *>(curPin), static_cast<const char *>(curRsc), GetJitterModeName((SERDES_JITTER_MODE)(*mviter)));
                        errStr.concatSprintf("\nOnly one value per group is allowed. See the on-line user documentation for additional details regarding the eight groups of four lanes.");
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errStr.getString (), *propMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);  
                    }
                }
        
                // check that controls are in correct groups.
                if (controlScalar == false) {
                    bool cres (controlGroups.Submit((*pItr), (double)(*cviter)));
                    if (cres == false) {
                        result = false;
                        utl_PinSRec prevSRec;
                        double prevVal(0);
                        controlGroups.GetSRecVal((*pItr), prevSRec, prevVal);
                        StringS prevPin (prevSRec.GetPinName());
                        StringS curPin (pItr->GetPinName());
                        StringS prevRsc (prevSRec.GetResourceName());
                        StringS curRsc (pItr->GetResourceName());
            
                        EV_String errStr;
                        errStr.sprintf("Unable to set the Jitter Enable. The %s instrument utilizes shared resources ", EV_NS((const char *)(heliosDriver->GetDriverName())));
                        errStr.concatSprintf("for controlling jitter enable, jitter amplitude, jitter frequency, and jitter mode. The instrument supports eight ");
                        errStr.concatSprintf("unique jitter settings per four TX lanes. The following two pins are in conflict with one another for the Jitter Enable values:");
                        errStr.concatSprintf("\nPin %s, instrument resource %s is requesting \"%s\", while", static_cast<const char *>(prevPin), static_cast<const char *>(prevRsc), GetControlStringFromEnum((HSI_JITTER_CONTROL)prevVal));
                        errStr.concatSprintf("\nPin %s, instrument resource %s is requesting \"%s\".", static_cast<const char *>(curPin), static_cast<const char *>(curRsc), GetControlStringFromEnum((HSI_JITTER_CONTROL)(*cviter)));
                        errStr.concatSprintf("\nOnly one value per group is allowed. See the on-line user documentation for additional details regarding the eight groups of four lanes.");
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errStr.getString (), *propMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);  
                    }
                }
                if (result == false)
                break; // break from for loop
        
            }
            return result; 
        }
    
    
        bool HSI2xJitterWithControl::ValidateControl (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value, HSI2xJitterMode* pJitterMode, HSI2xJitterControlOnly *pJitterControl)
        {
            UTL_SERDES_JITTER_CONTROL_STRUCT const &val(static_cast<UTL_SERDES_JITTER_CONTROL_STRUCT const &>(value));
        
            // if Mode isn't valid return right away.
            bool modeStatus(pJitterMode->Validate(iPins, val.Mode));
            if (modeStatus == false) {
                return modeStatus;
            }
        
            bool result (true);
            utl_IPinMLIter pIter(iPins.Begin());
            SerdesJitterModeM1D mvalues(val.Mode);
                utl_IREnumM1DIter modeIter(mvalues, pIter); 
        
            HSIJitterControlM1D cvalues(iPins.GetNumPins(), HSI_JIT_CTL_NONE);
            utl_IRWEnumM1DIter ctrlIter(cvalues, pIter);
        
            bool first_val(true);
            bool same_val(true);
            HSI_JITTER_CONTROL first_ctl(HSI_JIT_CTL_NONE);
            for (; !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
                if ((*modeIter) == SERDES_JT_MODE_OFF) {
                    (*ctrlIter) = HSI_JIT_CTL_NONE;
                    if (first_val) {
                        first_ctl = HSI_JIT_CTL_NONE;
                        first_val = false;
                    }
                    else if (first_ctl != HSI_JIT_CTL_NONE) {
                        same_val = false;
                    }
                }
                else {
                    if ( (val.Control == UTL_VOID) || (val.Control[(*pIter).GetSite()][pinIndex] == UTL_VOID) ){
                        (*ctrlIter) = HSI_JIT_CTL_DJRJ;
                        if (first_val) {
                            first_ctl = HSI_JIT_CTL_DJRJ;
                            first_val = false;
                        }
                        else if (first_ctl != HSI_JIT_CTL_DJRJ) {
                            same_val = false;
                        }
                    }
                    else {
                        StringS cval = val.Control[(*pIter).GetSite()][pinIndex];
                        std::string ctrl (static_cast<const char *>(cval));
                        HSI_JITTER_CONTROL eControl (HSI_JIT_CTL_NONE);
                        result = ValidateControlString(ctrl, eControl);
                        (*ctrlIter) = eControl;
                        if (result == true) {
                            if (first_val) {
                                first_ctl = eControl;
                                first_val = false;
                            }
                            else if (first_ctl != eControl) {
                                same_val = false;
                            }
                        }
                        else {
                            EV_String errorStr;
                            errorStr.sprintf ("The Jitter Control associated with Pin \"%s\" Site %d for the %s instrument is \"%s\". Acceptable values are \"DJ\", \"RJ\", or \"DJ,RJ\"",
                                              EV_NS((const char *)((*pIter).GetPinName())),(*pIter).GetSite(),  EV_NS((const char *)(heliosDriver->GetDriverName())), 
                                              EV_NS(static_cast<const char *>(cval)));
                            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            result =  false;
                            break; // break from for loop.
                        }
                    } // !(UTL_VOID)
                } // !(modeIter == SERDES_JT_MODE_OFF)
            }
            if (result == true) {
                if (same_val) {
                    // Write cvalues so config is SCALAR
                    cvalues = first_ctl;
                }
        
                // Validate the mode and control are in the correct eight groups of four lanes.
                result = ValidateGroupJitterModeAndControl (iPins, val.Mode, cvalues);
        
                if (result == true) {
                    pJitterControl->SetCache(iPins, cvalues);
                    pJitterMode->SetCache(iPins, val.Mode);
                }
            }
        
            return result;
        }
    
        void HSI2xJitterWithControl::Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
        {
            // Step_1: Validate Control
            bool result = ValidateControl(iPins, value, pJitterMode, pJitterControl);
            if (!result)
                return;
    
            UTL_SERDES_JITTER_CONTROL_STRUCT const &val(static_cast<UTL_SERDES_JITTER_CONTROL_STRUCT const &>(value));
        
            utl_IPinML txPins(iPins);
            txPins.SetFilter(heliosDriver->GetTxHWType());
            if (txPins.GetFilteredTesterBusResource().empty())
                return;
    
            SerdesJitterModeM1D mvalues(val.Mode);
            HSIJitterControlM1D cvalues(iPins.GetNumPins(), HSI_JIT_CTL_NONE);
            pJitterControl->Get(iPins, cvalues);
    
            result = CheckJitterLicense(iPins, mvalues);
            if (!result)
                return;
    
            // There isn't an individual control for turning deterministic jitter
            // or random jitter on/off.  Instead we will program the amplitude to 0
            // to make the driver act as iff the jitter is off.
            // Get the jitter amplitude settings from cache.
            // If Jitter Mode is OFF then write the Amplitude to 0.
            // If Jitter Mode is ON the write the Amplitude to the cache amp value.
            // After writing the values, set the cache back to what it was
            // as the mode driver should not set the cache for amplitude drivers.
    
            Core::Resource jitterDetOffRsrc;   
            Core::Resource jitterDetOnRsrc;   
            Core::Resource jitterRanOffRsrc;   
            Core::Resource jitterRanOnRsrc;   
    
            FloatM1D cacheDetAmp(iPins.GetNumPins(), 0);
            FloatM1D cacheRanAmp(iPins.GetNumPins(), 0);
            ((UTL_PROPERTY_FLOAT_PM1D*)propMgr->GetPropertyInstance(UTL_SERDES_PR_JITTER_AMPLITUDE))->Get(iPins, cacheDetAmp);
            ((UTL_PROPERTY_FLOAT_PM1D*)propMgr->GetPropertyInstance(UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE))->Get(iPins, cacheRanAmp);
        
            FloatM1D DetAmp(iPins.GetNumPins(), 0);  // default value to set amp to 0
            FloatM1D RanAmp(iPins.GetNumPins(), 0);  // default value to set amp to 0
           
        // If both the Mode and Control are scalar then don't iterate the pins.
            if ((mvalues.GetDataConfig() == SV_SCALAR_S) && (cvalues.GetDataConfig() == SV_SCALAR_S)) {
                switch ((SERDES_JITTER_MODE)mvalues.GetScalarValue()) {
                    case SERDES_JT_MODE_OFF:
                    {           
                        jitterDetOffRsrc = txPins.GetFilteredTesterBusResource();
                        jitterRanOffRsrc = txPins.GetFilteredTesterBusResource();
                    }       
                    break;
                    case SERDES_JT_MODE_ON:
                    {
                        switch ((HSI_JITTER_CONTROL)cvalues.GetScalarValue()) {  
                            case HSI_JIT_CTL_DJ:
                            jitterDetOnRsrc = txPins.GetFilteredTesterBusResource();
                            DetAmp = cacheDetAmp;
                            break;
                            case HSI_JIT_CTL_RJ:
                            jitterRanOnRsrc = txPins.GetFilteredTesterBusResource();
                            RanAmp = cacheRanAmp;
                            break;
                            case HSI_JIT_CTL_DJRJ:
                            jitterDetOnRsrc = txPins.GetFilteredTesterBusResource();
                            jitterRanOnRsrc = txPins.GetFilteredTesterBusResource();
                            DetAmp = cacheDetAmp;
                            RanAmp = cacheRanAmp;
                            break;
                            default: 
                            break;
                        }       
                    }
                    break;
                    default:
                    {   
                        //  can't get here due to constraints but if we do then turn them off.
                        jitterDetOffRsrc = txPins.GetFilteredTesterBusResource();
                        jitterRanOffRsrc = txPins.GetFilteredTesterBusResource();
                    }   
                    break;
                }
            }
            else {     
                utl_IPinMLIter pItr(txPins.Begin()); 
                utl_IREnumM1DIter miter(mvalues, pItr); 
                utl_IREnumM1DIter citer(cvalues, pItr); 
                utl_IRWFloatM1DIter diter(DetAmp, pItr);
                utl_IRWFloatM1DIter riter(RanAmp, pItr);
                utl_IRFloatM1DIter cditer(cacheDetAmp, pItr);
                utl_IRFloatM1DIter criter(cacheRanAmp, pItr);     
                for(; !pItr.End(); pItr++) {
                    switch ((SERDES_JITTER_MODE)*miter) {
                        case SERDES_JT_MODE_OFF:
                        { 
                            jitterDetOffRsrc |= pItr->GetTesterBusResourceItem();
                            jitterRanOffRsrc |= pItr->GetTesterBusResourceItem();
                        }
                        break;
                        case SERDES_JT_MODE_ON:
                        {
                        switch ((HSI_JITTER_CONTROL)*citer) {  
                            case HSI_JIT_CTL_DJ:
                                jitterDetOnRsrc |= pItr->GetTesterBusResourceItem();
                                (*diter) = (*cditer);
                                break;
                            case HSI_JIT_CTL_RJ:
                                jitterRanOnRsrc |= pItr->GetTesterBusResourceItem();
                                (*riter) = (*criter);
                                break;
                            case HSI_JIT_CTL_DJRJ:
                                jitterDetOnRsrc |= pItr->GetTesterBusResourceItem();
                                jitterRanOnRsrc |= pItr->GetTesterBusResourceItem();
                                (*diter) = (*cditer);
                                (*riter) = (*criter);
                                break;
                            default: 
                                break;
                            }           
                        }
                        break;
                        default:
                        {
                            //  can't get here due to constraints but if we do then turn them off.
                            jitterDetOffRsrc |= pItr->GetTesterBusResourceItem();         
                            jitterRanOffRsrc |= pItr->GetTesterBusResourceItem();
                        }
                        break;
                    }
                }     
            }
        
            // Write the Jitter Amplitude settings
            // This will will potentially set the cache to 0 values 
            // which we don't want so write the cache again afterwards.
            propMgr->WriteProperty(UTL_SERDES_PR_JITTER_AMPLITUDE, iPins, DetAmp);
            propMgr->WriteProperty(UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE, iPins, RanAmp);
        
            // From this driver turn on/off both random and deterministic jitter.
            Helios::RuntimeManager::Reference().setJitterStartState(
                SV3DResourceConverter(jitterDetOffRsrc),
                SV3DResourceConverter(jitterDetOnRsrc),
                SV3DResourceConverter(jitterRanOffRsrc),
                SV3DResourceConverter(jitterRanOnRsrc));
    
            // Write the cache back to original user values
            ((UTL_PROPERTY_FLOAT_PM1D*)propMgr->GetPropertyInstance(UTL_SERDES_PR_JITTER_AMPLITUDE))->SetCache(iPins, cacheDetAmp);
            ((UTL_PROPERTY_FLOAT_PM1D*)propMgr->GetPropertyInstance(UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE))->SetCache(iPins, cacheRanAmp);
        }
    
        void HSI2xJitterWithControl::Read (const utl_IPinML& iPins, UTL_GENERIC_STRUCT& value)
        {
            UTL_SERDES_JITTER_CONTROL_STRUCT const &val(static_cast<UTL_SERDES_JITTER_CONTROL_STRUCT const &>(value));
            
            pJitterMode->Get(iPins, val.ModeReadBack);
            int npins = iPins.GetNumPins();
            HSIJitterControlM1D cvalues(npins, HSI_JIT_CTL_NONE);
            pJitterControl->Get(iPins, cvalues);
            
            utl_IPinMLIter pIter(iPins.Begin());
            utl_IRWEnumM1DIter ctrlIter(cvalues, pIter);
        
            for (; !pIter.End(); pIter++) {
                int pinIndex = (*pIter).GetPinIndex();
                const char * str = GetControlStringFromEnum((HSI_JITTER_CONTROL)(*ctrlIter));
                val.ControlReadBack[(*pIter).GetSite()][pinIndex] = str;
            }   
        }
        
        // ----------------------------------------------------------------------------------------
        // HSI2xInstrMode
        // ----------------------------------------------------------------------------------------    
        vector<string> HSI2xInstrMode::xpinModeVal;
        int HSI2xInstrMode::xpinModeFieldId = 1;
        HSI2xInstrMode::HSI2xInstrMode(int maxChannels, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
                UTL_PROPERTY_STRUCT_PINML(UTL_SERDES_PR_INSTR_MODE, 
                UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_LOCAL_SS | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
        {
            if (xpinModeVal.empty()) {
                HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
                xpinModeVal.clear();
                xpinModeVal.push_back((const char *)UTLInstrumentModes::BuildString(hsi2xDriver->GetTxHWType(), xpinModeFieldId, LTXC::PHX_HSI2X::XPIN_DIFF));
                xpinModeVal.push_back((const char *)UTLInstrumentModes::BuildString(hsi2xDriver->GetTxHWType(), xpinModeFieldId, LTXC::PHX_HSI2X::XPIN_CPHY));
            }
        }
 
        bool HSI2xInstrMode::parseAndValidate(const std::string &str, const Core::Resource &res)
        {
            if (res.any() == false)
                return true;
            int imode = -1, field;
            std::set<int> hw_types;
            UTLInstrumentModes::ParseString(str.c_str(), hw_types, field, imode);
            int hw_type = HSI2x_DRIVER::getInstance()->GetTxHWType();
            if (hw_types.find(hw_type) != hw_types.end()) {
                if (field == XPinModeFieldId) {                     
                    if ((imode >= 0) && (imode < 2))
                        return true;
                }  
                return false;
            }
            return true;
        }
         
   
        void HSI2xInstrMode::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
        {
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            UTL_SERDES_INSTR_MODE_STRUCT const &val(static_cast<UTL_SERDES_INSTR_MODE_STRUCT const &>(value));                
            
            // Iterate thru the pins and get resources for each drive mode
            utl_IPinML txPins(pins);
            txPins.SetFilter(hsi2xDriver->GetTxHWType());            
            utl_IPinMLIter pItr(txPins.Begin()); 
            utl_IRStringM1DIter viter(val.Value, pItr); 
            // build up unique usage
            user_info.clear();
            for (; !pItr.End(); pItr++)
                user_info[(const char *)(*viter)] += (*pItr).GetTesterBusResourceItem();

            // for each setting parse and write, process any errors
            std::map<std::string, Core::Resource>::iterator it1;
            int numFails(0);
            stringstream pinError;
            for (it1 = user_info.begin(); it1 != user_info.end() && numFails < 5; ++it1) {
                bool result = parseAndValidate(it1 -> first, it1 -> second);
                if (result == false) {
                    pinError << "Unsupported Instrument Mode = " << it1->first.c_str() 
                             << " is found for resource: \'" << it1->second.getName()
                             << "\', Site_" << it1->second.getSiteId()
                             << ". Value must be \'HSI2:EXT_PIN:DIFF\' or \'HSI2:EXT_PIN:C_PHY\'"
                             << std::endl;
                    numFails++;
                }
                if (numFails >= 5)
                    pinError << "..." << std::endl << std::endl;                            
            }    
            if (numFails) {
                stringstream msg;
                msg << "HSI2x Instrument: Invalid setup requested for SetInstrumentMode() API." << endl
                    << pinError.str().c_str();
                    
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                msg.str().c_str(),
                                *propMgr->GetCurrentPins(), NO_SITES,
                                "Property", this->GetName(),
                                propMgr->GetPropertyName(UTL_SERDES_PR_INSTR_MODE), val.Value,
                                __FILE__, __LINE__);
                return;
            } 
            Helios::RuntimeManager::Reference().setInstrumentMode(
                user_info[xpinModeVal[PHX_HSI2X::XPIN_DIFF].c_str()],
                user_info[xpinModeVal[PHX_HSI2X::XPIN_CPHY].c_str()]);
        }
        
        void HSI2xInstrMode::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT & value) {

            UTL_SERDES_INSTR_MODE_STRUCT* pValue((UTL_SERDES_INSTR_MODE_STRUCT*) &value);
            int imode = -1, field;
            std::set<int> hw_types;
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            UTLInstrumentModes::ParseString(pValue->Mode, hw_types, field, imode);
            if (hw_types.find(hsi2xDriver->GetTxHWType()) != hw_types.end()) {
                // Iterate thru the pins and get resources for each drive mode
                Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
                static Core::Resource TxPRsrc("HSI2x_TXP");
                static Core::Resource TxNRsrc("HSI2x_TXN");

                utl_IPinML txPins(pins);
                txPins.SetFilter(hsi2xDriver->GetTxHWType());
                if (field == XPinModeFieldId) {
                    const Core::SitelessHwResource& cPhyRsrcs = Helios::RuntimeManager::Reference().getCPhyModeResources();                              
                    utl_IPinMLIter pItr(txPins.Begin()); 
                    utl_IRWStringM1DIter valueIter(pValue->RValue, pItr); 
    
                    for (; !pItr.End(); pItr++) {
	                const Core::ResourceItem &rItem((*pItr).GetTesterBusResourceItem());
                        Core::SitelessHwResource rsrcItem;

                        if      (TxPRsrc.contains(rItem)) rsrcItem += rItem;
                        else if (TxNRsrc.contains(rItem)) rsrcItem += rMgr.getResourceItem(rItem.getRsrcNum() - 64);  // query its P pin
            
                        if (cPhyRsrcs.fullyContains(rsrcItem))
                            *valueIter = xpinModeVal[LTXC::PHX_HSI2X::XPIN_CPHY].c_str(); // c_phy mode 
                        else 
                            *valueIter = xpinModeVal[LTXC::PHX_HSI2X::XPIN_DIFF].c_str(); // default Differential Mode
                    }
                }
            }
        }
        
    } // PHX_HSI2X 
} // LTXC

