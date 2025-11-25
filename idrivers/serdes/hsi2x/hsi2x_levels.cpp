/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

// *****************************************************************************
// hsi2x_levels.cpp ::  This is the Helios level physical driver.
// *****************************************************************************
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/helios_sv3/manageHwRuntime.h"
#include "support_lib/helios_sv3/helperMethods.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/manager/ThreadInfo.h>
#include "cosmlib/numeric/EngValue.h"   // for VoltageValue

#include "UTL_ModelInterface.h"
#include "hsi2x_properties.h"
// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "UTLDriverSupport.h"
#include <cmath>

using namespace LTXC;
using namespace LTXC::Helios;
using Helios::SV3DResourceConverter;

namespace LTXC {
    namespace PHX_HSI2X {
        unsigned int encodeDAC(double dac_value, double dac_lsb) {
            return (round(dac_value / dac_lsb));
        }
        
        // *****************************************************************************************
        // Setup VilVih level properties
        // *****************************************************************************************
        HSI2x_VIHVIL_SETUP::HSI2x_VIHVIL_SETUP() : UTL_PROPERTY_STRUCT_PINML(UTL_SERDES_PR_LEVELS_SETUP,
                                                                             UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                                        UTL_PROPERTY_WITHOUT_VALIDATE  |
                                                                                                        UTL_PROPERTY_WITHOUT_READ      |
                                                                                                        UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                                                        UTL_PROPERTY_WITHOUT_LOCAL_SS) ) 
        {
                /* Intentionally left blank */
        }
        // *****************************************************************************************
        // Base class for level properties that are ignored by Helios
        // *****************************************************************************************
        
        HSI2x_LEVEL::HSI2x_LEVEL(UTL_SERDES_PR propertyId, const UTL_PROPERTY_PINBASE_INDEXER &idxr, UTL_PROPERTY_DESCRIPTION propertyDesc,  
                                 double minVal, double maxVal, double initVal) :
            UTL_PROPERTY_FLOAT_PM1D(propertyId, 
                                    UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_VALIDATE   |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS  |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                    1 /* instance_num */, initVal, idxr),
            minLimit(minVal), maxLimit(maxVal)
        {
                /* Intentionally left blank */
        }
        
        void HSI2x_LEVEL::GetConstraints(double &min, double &max) const
        {
            max = maxLimit;
            min = minLimit;
        }
        
        // ----------------------------------------------------------------------------------------
        // HSI2x_VIH
        // ----------------------------------------------------------------------------------------    
        HSI2x_VIH::HSI2x_VIH (const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            HSI2x_LEVEL(UTL_SERDES_PR_VIH, idxr)
        {
            // Intentionally left blank
        }
        
        // ----------------------------------------------------------------------------------------
        // HSI2x_VIL
        // ----------------------------------------------------------------------------------------    
        HSI2x_VIL::HSI2x_VIL(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            HSI2x_LEVEL(UTL_SERDES_PR_VIL, idxr)
        {
            // Intentionally left blank
        }
     
        // ----------------------------------------------------------------------------------------
        // HSI2x_VOB
        // ----------------------------------------------------------------------------------------    
        HSI2x_VOB::HSI2x_VOB (const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            HSI2x_LEVEL(UTL_SERDES_PR_VOB, idxr)
        {
            // Intentionally left blank
        }
        
        // ----------------------------------------------------------------------------------------
        // HSI2x_VCOM
        // ----------------------------------------------------------------------------------------    
        HSI2x_VCOM::HSI2x_VCOM (const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D(UTL_SERDES_PR_VCOM, 
                                    UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_READ |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                    1, HELIOS_VCOM_DEFAULT, idxr)
        {
            // Intentionally left blank
        }
    
    
        void HSI2x_VCOM::GetConstraints (double& min, double& max) const
        {
            min = HELIOS_VCOM_MIN;
            max = HELIOS_VCOM_MAX;
        }
         
        bool HSI2x_VCOM::Validate(const utl_IPinML& iPins, const FloatM1D&  value) const
        {
            bool result = true;
            utl_IPinML txPins(iPins);
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            if (hsi2xDriver != NULL) {
                txPins.SetFilter(hsi2xDriver->GetTxHWType());
                if (txPins.GetFilteredTesterBusResource().any()) {        
                    utl_IPinMLIter pinItr;
                    utl_IRFloatM1DIter valueIter(value, pinItr);
                    int numFails = 0;
                    stringstream pinError;
                    for (pinItr = txPins.Begin(); !pinItr.End() && numFails < 5; ++pinItr)
                    {
                        const utl_PinSRec &pRec = *pinItr;
                        const int inst(pRec.GetInstance());  
                        // validate constraints
                        if ((*valueIter < HELIOS_VCOM_MIN) || (*valueIter > HELIOS_VCOM_MAX))
                        {
                                pinError << "  vcom = " << Cosmos::VoltageValue(*valueIter) << " for pin: " << pRec.GetPinName() << ", Site_" << pRec.GetSite() 
                                         << ", Resource \'" << pRec.GetResourceName() << " is out of range (" << HELIOS_VCOM_MIN << ", " << HELIOS_VCOM_MAX << ")." << endl;                  
                                numFails++;
                        }                        
                        const int searchPinInst(inst^1);
                        utl_IPinMLIter pairpinItr;
                        utl_IRFloatM1DIter pairValueIter(value, pairpinItr);
                        //cout << "for inst = " << inst << " search inst = ";
                        for (pairpinItr = pinItr; !pairpinItr.End() && numFails < 5; ++pairpinItr)
                        {
                            const utl_PinSRec &pairRec = *pairpinItr;                      
                            int const pairinst(pairRec.GetInstance());
                            //cout << pairinst << ", ";
                            if (searchPinInst == pairinst) 
                            {
                                if (*valueIter != *pairValueIter)
                                {
                                    pinError << "  Vcom = " << *valueIter << " for pin: " << pRec.GetPinName() << ", Site_" << pRec.GetSite() 
                                             << ", Resource \'" << pRec.GetResourceName() << " does not match with VcomMode = " <<  *pairValueIter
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
                        msg << "HSI2x Instrument: Invalid setup requested for SetVcom." << endl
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
    
        void HSI2x_VCOM::Write (const utl_IPinML& iPins, const FloatM1D& value) {
            using namespace LTXC::PHX_HSI2x::SEG1::HS2;
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register& reg(hwc.getRegister());
    
            // Note that: this register is available only on TXP, 
            // so if the user pass in TXN-> find matching TXP resource to program
            // and update the cache for both TXP and TXN
            // program hw and update cache
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            if (hsi2xDriver != NULL) {
                utl_IPinML txPins(iPins);
                txPins.SetFilter(hsi2xDriver->GetTxHWType());
                if (txPins.GetFilteredTesterBusResource().any()) {   
                    static Core::Resource TxPRsrc("HSI2x_TXP");
                    static Core::Resource TxNRsrc("HSI2x_TXN");
                    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
                    UTL_PROPERTY_PINBASE_INDEXER const &indexer(hsi2xDriver->GetPNIndexer());                     
                    if (value.GetDataConfig() == SV_SCALAR_S)
                    {
                        double vcomVal = value.GetScalarValue();
                        Core::Resource usrRsrc(txPins.GetFilteredTesterBusResource());
                        for (Core::SegmentRsrcIter segIter(usrRsrc); !segIter.atEnd(); ++segIter)
                        {
                            Core::SitelessHwResource progPins;
                            for (Core::RsrcItemIter rItr(*segIter); !rItr.atEnd(); ++rItr) 
                            { 
                                const Core::ResourceItem &rItem(rItr.getResourceItem());
                                if      (TxPRsrc.contains(rItem)) progPins += rItem;
                                else if (TxNRsrc.contains(rItem)) progPins += rMgr.getResourceItem(rItem.getRsrcNum() - 64);  // query its P pin
                            }
                            reg.setResource(progPins);
                            reg.write(CM_DAC_REF, (encodeDAC(vcomVal, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL));
                        }
                        SetCache(txPins, value);
                    } else {
                        utl_IPinMLIter pinItr;
                        utl_IRFloatM1DIter vcomIter(value, pinItr);
                        for (pinItr = txPins.Begin(); !pinItr.End(); ++pinItr)
                        {
                            const utl_PinSRec &pRec = *pinItr;
                            int const inst(indexer.GetPinInstance(pRec));   // Vcom cache is using TXPNIndexer
                            Core::SitelessHwResource progPins;
                            const Core::ResourceItem &rItem(pinItr->GetTesterBusResourceItem());
                            if      (TxPRsrc.contains(rItem)) progPins = rItem;
                            else if (TxNRsrc.contains(rItem)) progPins = rMgr.getResourceItem(rItem.getRsrcNum() - 64);  // query its P pin
                            reg.setResource(progPins);
                            reg.write(CM_DAC_REF, (encodeDAC(*vcomIter, CM_DAC_REF_VAL_LSB) & CM_DAC_REF_VAL));
                            SetCache(inst, *vcomIter);
                        }
                    } 
                }
            }
        } 
        
        // ----------------------------------------------------------------------------------------
        // HSI2x_VREF
        // ----------------------------------------------------------------------------------------    
        HSI2x_VREF::HSI2x_VREF (const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            HSI2x_LEVEL(UTL_SERDES_PR_VREF, idxr)
        {
            // Intentionally left blank
        }
     
        // ----------------------------------------------------------------------------------------
        // HSI2x_VSWING
        // ----------------------------------------------------------------------------------------    
        HSI2x_VSWING::HSI2x_VSWING(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_VSWING,
                                     UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_READ | 
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                     1, HELIOS_VSWING_DEFAULT, idxr)
        {
            // Intentionally left blank
        }
        
        void HSI2x_VSWING::GetConstraints (double& min, double& max) const {
            min = HELIOS_VSWING_MIN;
            max = HELIOS_VSWING_MAX;
        }
    
        bool HSI2x_VSWING::Validate(const utl_IPinML& iPins, const FloatM1D& value) const
        {
            bool result = true;

            utl_IPinML txPins(iPins);
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            if (hsi2xDriver != NULL) {
                UTL_PROPERTY_PINBASE_INDEXER const &indexer(hsi2xDriver->GetPNIndexer());  // for vcomMode
                txPins.SetFilter(hsi2xDriver->GetTxHWType());
                if (txPins.GetFilteredTesterBusResource().any()) {
        
                    utl_IPinMLIter pinItr;
                    utl_IRFloatM1DIter vswingIter(value, pinItr);
                    int numFails = 0;
                    stringstream pinError;
                    for (pinItr = txPins.Begin(); (!pinItr.End() && numFails < 5); ++pinItr)
                    {
                        const utl_PinSRec &pRec = *pinItr;
                        int const inst(indexer.GetPinInstance(pRec)); // VcomMode is P/N pin indexer
                        // validate constraints
                        double const vswing(*vswingIter);  
                        if (vswing < UTL_HELIOS_VSWING_MIN) {
                            pinError << "Unable to set the Vswing value of pin(s): " << pRec.GetResourceName()
                                     << ", site: " << pRec.GetSite()
                                     << " for the " << Helios::UTL_INSTR_NAME_HSI2x 
                                     << " instrument. The Vswing value of " << Cosmos::VoltageValue(vswing) 
                                     << " is less than the instrument's minimum range of 20mV."
                                     << std::endl;
                            numFails++;
                        } else {
                            if (hsi2x_VcomMode->GetCache(inst) == SERDES_COM_MODE_ON) {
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
                        if (numFails >= 5)
                            pinError << "..." << std::endl << std::endl;                            
                    }    
                    if (numFails) {
                        stringstream msg;
                        msg << "HSI2x Instrument: Invalid requested VSwing value for current Vcom Mode." << endl
                            << pinError.str().c_str();
                        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                        msg.str().c_str(),
                                        *propMgr->GetCurrentPins(), NO_SITES,
                                        "Property", this->GetName(),
                                        propMgr->GetPropertyName(UTL_SERDES_PR_VSWING), value,
                                        __FILE__, __LINE__);
                        result = false;
                    }
                }
            }          
            
            return result;
        }
        
        void HSI2x_VSWING::Write (const utl_IPinML& pins, const FloatM1D& value) {
        
            utl_IPinML txPins(pins);
            
            HSI2x_DRIVER * hsi2xDriver(HSI2x_DRIVER::getInstance());
            if (hsi2xDriver != NULL) {
                txPins.SetFilter(hsi2xDriver->GetTxHWType());
                if (txPins.GetFilteredTesterBusResource().any()) {
                    // Get ConnectPath of the requested pins from cache, if not connect, dont update the hw
                    SerdesConnectPathM1D connectPath(txPins.GetNumPins()); 
                    hsi2x_ConnectPath->Get(txPins, connectPath);

                    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

                    if (connectPath.AllNotEqual(SERDES_DISCONNECTED))
                        Helios::HelperMethods::doHwWrite(txPins, value, HELIOS::SV3D::TX_VSWING, Helios::LevelConverter());
                    else {
                        utl_IPinMLIter pinIter; // Individual values, push into a RsrcMem object.
                        utl_IRFloatM1DIter valIter(value, pinIter);
                        utl_IRWEnumM1DIter connectPathItr(connectPath, pinIter);

                        Helios::UIntLaneMem laneMem;
                        for(pinIter=txPins.Begin(); !pinIter.End(); ++pinIter) {
                            if ((*connectPathItr == SERDES_DCL_DC_TO_DUT) || (*connectPathItr == SERDES_DCL_AC_TO_DUT))
                                laneMem.assign(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem(), Helios::LevelConverter().getHwVal(*valIter));
                            else
                                laneMem.assign(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem(), Helios::LevelConverter().getHwVal(HELIOS_VSWING_DEFAULT));                          
                        }                   
                        SV3DResourceConverter lanes(txPins.GetFilteredTesterBusResource());
                        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                        Core::HWContext::ResourcePusher pushit(hwc, lanes);
                        Helios::HelperMethods::writeUIntRMem(hwc, laneMem, HELIOS::SV3D::TX_VSWING);
                    } 
                    // Done writing HW, update the Cache.
                    SetCache(txPins, value);
                }
            }
        }
                
        //--------------------------------------------------------
        // ----------------------------------------------------------------------------------------
        // HSI2x_EMPHASIS
        // ----------------------------------------------------------------------------------------    
        HSI2x_EMPHASIS::HSI2x_EMPHASIS(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_EMPHASIS,
                                     UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                      1 /* instance_num */, HELIOS_EMPHASIS_DEFAULT, idxr)
        {
            // Intentionally left blank
        }
        
        void HSI2x_EMPHASIS::GetConstraints (double& min, double& max) const {
            min = HELIOS_EMPHASIS_MIN;
            max = HELIOS_EMPHASIS_MAX;
        }

        void HSI2x_EMPHASIS::Write (const utl_IPinML& pins, const FloatM1D& value) {  
            SerdesEmphasisControlM control(SERDES_EMPHASIS_PRE_TAP);
            UTL_SERDES_EMPHASIS_STRUCT emphasisStruct(control, value);
            hsi2x_emphasis_with_control->Write(pins, emphasisStruct);
        }
    
        //--------------------------------------------------------
        // ----------------------------------------------------------------------------------------
        // HSI2x_EMPHASIS_POST_TAP1
        // ----------------------------------------------------------------------------------------    

        HSI2x_EMPHASIS_POST_TAP1::HSI2x_EMPHASIS_POST_TAP1(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_EMPHASIS_POST_TAP1,
                                     UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                      1 /* instance_num */, HELIOS_EMPHASIS_POST_TAP1_DEFAULT, idxr)
        {
            // Intentionally left blank
        }
        
        void HSI2x_EMPHASIS_POST_TAP1::GetConstraints (double& min, double& max) const {
            min = HELIOS_EMPHASIS_POST_TAP1_MIN;
            max = HELIOS_EMPHASIS_POST_TAP1_MAX;
        }
        
        //--------------------------------------------------------
        // ----------------------------------------------------------------------------------------
        // HSI2x_EMPHASIS_POST_TAP2
        // ----------------------------------------------------------------------------------------    
        
        HSI2x_EMPHASIS_POST_TAP2::HSI2x_EMPHASIS_POST_TAP2(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_EMPHASIS_POST_TAP2,
                                     UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                      1 /* instance_num */, HELIOS_EMPHASIS_POST_TAP2_DEFAULT, idxr)
        {
            // Intentionally left blank
        }
        
        void HSI2x_EMPHASIS_POST_TAP2::GetConstraints (double& min, double& max) const {
            min = HELIOS_EMPHASIS_POST_TAP2_MIN;
            max = HELIOS_EMPHASIS_POST_TAP2_MAX;
        }
    
        //--------------------------------------------------------
        // ----------------------------------------------------------------------------------------
        // HSI2x_EMPHASIS_WITH_CONTROL
        // ----------------------------------------------------------------------------------------    
        HSI2x_EMPHASIS_WITH_CONTROL::HSI2x_EMPHASIS_WITH_CONTROL() :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_EMPHASIS_WITH_CONTROL,
                                       UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS) )
        {
            // Intentionally left blank
        }

        void HSI2x_EMPHASIS_WITH_CONTROL::GetConstraints (double& min, double& max) const {
            min = HELIOS_EMPHASIS_POST_TAP1_MIN;
            max = HELIOS_EMPHASIS_POST_TAP1_MAX;
        }
    
        void HSI2x_EMPHASIS_WITH_CONTROL::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) {
            UTL_SERDES_EMPHASIS_STRUCT const &st = static_cast<UTL_SERDES_EMPHASIS_STRUCT const &> (value);
    
            if (st.Control.GetDataConfig() == SV_SCALAR_S) {
                switch  (st.Control.GetScalarValue()) {
                    case SERDES_EMPHASIS_PRE_TAP:
                        hsi2x_emphasis->Get(pins, st.EmphasisReadback);
                        break;
                    case SERDES_EMPHASIS_POST_TAP1:
                        hsi2x_emphasis_post_tap1->Get(pins, st.EmphasisReadback);
                        break;
                    case SERDES_EMPHASIS_POST_TAP2:
                        hsi2x_emphasis_post_tap2->Get(pins, st.EmphasisReadback);
                        break;
                    default:
                        break;
                }               
            }
            else {
                FloatM1D preTapValues(pins.GetNumPins());
                FloatM1D postTap1Values(pins.GetNumPins());
                FloatM1D postTap2Values(pins.GetNumPins());
    
                hsi2x_emphasis->Get(pins, preTapValues);
                hsi2x_emphasis_post_tap1->Get(pins, postTap1Values);
                hsi2x_emphasis_post_tap2->Get(pins, postTap2Values);
    
                utl_IPinMLIter pinIter;
                utl_IRFloatM1DIter preTapIter(preTapValues, pinIter);
                utl_IRFloatM1DIter postTap1Iter(postTap1Values, pinIter);
                utl_IRFloatM1DIter postTap2Iter(postTap2Values, pinIter);
                utl_IRWFloatM1DIter valIter(st.EmphasisReadback, pinIter);
    
                for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
                    switch  (st.Control[pinIter->GetSite()]) {
                        case SERDES_EMPHASIS_PRE_TAP:
                            (*valIter) = (*preTapIter);
                            break;
                        case SERDES_EMPHASIS_POST_TAP1:
                            (*valIter) = (*postTap1Iter);
                            break;
                        case SERDES_EMPHASIS_POST_TAP2:
                            (*valIter) = (*postTap2Iter);
                            break;
                        default:
                            break;
                    }               
                }
            } //  !SV_SCALAR_S
        };
    
        bool HSI2x_EMPHASIS_WITH_CONTROL::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
        {
            return true;
        }
    
        bool HSI2x_EMPHASIS_WITH_CONTROL::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
            bool preTapStatus(true), postTap1Status(true), postTap2Status(true);
            UTL_SERDES_EMPHASIS_STRUCT const &st = static_cast<UTL_SERDES_EMPHASIS_STRUCT const &> (value);   
    
            utl_IPinML txPins(pins);
            HELIOS_DRIVER *drv = HeliosDriverMrg::getInstance()->getHeliosDriver(pins);
            if (drv != NULL) {
                txPins.SetFilter(drv->GetTxHWType());
                if (txPins.GetFilteredTesterBusResource().any()) {
    
            if (st.Control.GetDataConfig() == SV_SCALAR_S) {
                switch  (st.Control.GetScalarValue()) {
                    case SERDES_EMPHASIS_PRE_TAP:
                        preTapStatus = hsi2x_emphasis->Validate(txPins, st.Emphasis);
                        break;
                    case SERDES_EMPHASIS_POST_TAP1:
                        postTap1Status = hsi2x_emphasis_post_tap1->Validate(txPins, st.Emphasis);
                        break;
                    case SERDES_EMPHASIS_POST_TAP2:
                        postTap2Status = hsi2x_emphasis_post_tap2->Validate(txPins, st.Emphasis);
                        break;
                    default:
                        break;
                }               
            }
            else {
                FloatM1D preTapValues(txPins.GetNumPins(), HELIOS_EMPHASIS_DEFAULT);
                FloatM1D postTap1Values(txPins.GetNumPins(), HELIOS_EMPHASIS_POST_TAP1_DEFAULT);
                FloatM1D postTap2Values(txPins.GetNumPins(), HELIOS_EMPHASIS_POST_TAP2_DEFAULT);
    
                utl_IPinMLIter pinIter;
                utl_IRWFloatM1DIter preTapIter(preTapValues, pinIter);
                utl_IRWFloatM1DIter postTap1Iter(postTap1Values, pinIter);
                utl_IRWFloatM1DIter postTap2Iter(postTap2Values, pinIter);
                utl_IRFloatM1DIter valIter(st.Emphasis, pinIter);
           
                for (pinIter = txPins.Begin(); !pinIter.End(); pinIter++) {
                    switch  (st.Control[pinIter->GetSite()]) {
                        case SERDES_EMPHASIS_PRE_TAP:
                            (*preTapIter) = (*valIter);
                            break;
                        case SERDES_EMPHASIS_POST_TAP1:
                            (*postTap1Iter) = (*valIter);
                            break;
                        case SERDES_EMPHASIS_POST_TAP2:
                            (*postTap2Iter) = (*valIter);
                            break;
                        default:
                            break;
                    }               
                }
                preTapStatus = hsi2x_emphasis->Validate(txPins, preTapValues);
                postTap1Status = hsi2x_emphasis_post_tap1->Validate(txPins, postTap1Values);
                postTap2Status = hsi2x_emphasis_post_tap2->Validate(txPins, postTap2Values);
            }
                }
            }
            return (preTapStatus && postTap1Status && postTap2Status);
        }
    
        void HSI2x_EMPHASIS_WITH_CONTROL::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {
       
            UTL_SERDES_EMPHASIS_STRUCT const &st = static_cast<UTL_SERDES_EMPHASIS_STRUCT const &> (value);   
    
            utl_IPinML txPins(pins);
            HELIOS_DRIVER *drv = HeliosDriverMrg::getInstance()->getHeliosDriver(pins);
            if (drv != NULL) {
                txPins.SetFilter(drv->GetTxHWType());
                if (txPins.GetFilteredTesterBusResource().any()) {
    
                    // Get Converters
                    EmphasisPreTapConverter cvtPreTap = EmphasisPreTapConverter();
                    EmphasisPostTap1Converter cvtPostTap1= EmphasisPostTap1Converter();
                    EmphasisPostTap2Converter cvtPostTap2= EmphasisPostTap2Converter();
            
                    // Get existing value from Cache
                    FloatM1D preTapValues(txPins.GetNumPins());
                    hsi2x_emphasis->Get(txPins, preTapValues);
            
                    FloatM1D postTap1Values(txPins.GetNumPins());
                    hsi2x_emphasis_post_tap1->Get(txPins, postTap1Values);
            
                    FloatM1D postTap2Values(txPins.GetNumPins());
                    hsi2x_emphasis_post_tap2->Get(txPins, postTap2Values);
            
                    utl_IPinMLIter pinIter;
                    utl_IRFloatM1DIter valIter(st.Emphasis, pinIter);
                    utl_IRWFloatM1DIter preTapIter(preTapValues, pinIter);
                    utl_IRWFloatM1DIter postTap1Iter(postTap1Values, pinIter);
                    utl_IRWFloatM1DIter postTap2Iter(postTap2Values, pinIter);
            
                    // HW value
                    IntM1D hwValues(txPins.GetNumPins());
                    utl_IRWIntM1DIter hwValIter(hwValues, pinIter);
            
                    for (pinIter = txPins.Begin(); !pinIter.End(); pinIter++) {
                        // build value for Cache
                        switch  (st.Control[pinIter->GetSite()]) {
                            case SERDES_EMPHASIS_PRE_TAP:
                                (*preTapIter) = (*valIter);
                                break;
                            case SERDES_EMPHASIS_POST_TAP1:
                                (*postTap1Iter) = (*valIter);
                                break;
                            case SERDES_EMPHASIS_POST_TAP2:
                                (*postTap2Iter) = (*valIter);
                                break;
                            default:
                                break;
                        }
                        // build value for HW write
                        int preTapWeight = cvtPreTap.getHwVal(*preTapIter);
                        int postTap1Weight = cvtPostTap1.getHwVal(*postTap1Iter);
                        int postTap2Weight = cvtPostTap2.getHwVal(*postTap2Iter);
                        (*hwValIter) = ( ((preTapWeight & 0xFF) << 24) | ((postTap1Weight & 0xFF) << 16) | ((postTap2Weight & 0xFF) << 8) );
                    }
            
                    // write to HW
                    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write
                    Helios::HelperMethods::doHwWrite(txPins, hwValues, HELIOS::SV3D::TX_PREEMPH);
            
                    // Done writing HW, update the Cache.
                    hsi2x_emphasis->SetCache(txPins, preTapValues);
                    hsi2x_emphasis_post_tap1->SetCache(txPins, postTap1Values);
                    hsi2x_emphasis_post_tap2->SetCache(txPins, postTap2Values);
                }
            }
        }
   
        //--------------------------------------------------------
        // ----------------------------------------------------------------------------------------
        // HSI2x_EQUALIZATION
        // ----------------------------------------------------------------------------------------        
        HSI2x_EQUALIZATION::HSI2x_EQUALIZATION(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_EQUALIZATION,
                                     UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                      1 /* instance_num */, HELIOS_EQUALIZATION_DEFAULT, idxr)
        {
            // Intentionally left blank
        }
        
        void HSI2x_EQUALIZATION::GetConstraints (double& min, double& max) const {
            min = HELIOS_EQUALIZATION_MIN;
            max = HELIOS_EQUALIZATION_MAX;
        }
        
        void HSI2x_EQUALIZATION::Write (const utl_IPinML& pins, const FloatM1D& value) {
            utl_IPinML rxPins(pins);
            HELIOS_DRIVER *drv = HeliosDriverMrg::getInstance()->getHeliosDriver(pins);
            if (drv != NULL) {
                rxPins.SetFilter(drv->GetRxHWType());
                if (rxPins.GetFilteredTesterBusResource().any()) {
                    RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();
                    EqualizationConverter cvt;
            
                    if (value.GetDataConfig() == UTL::SV_SCALAR_S) {
                        int hwVal(cvt.getHwVal(value.GetScalarValue()));
                                rt_manager.setEqualizationCache (SV3DResourceConverter(rxPins.GetFilteredTesterBusResource()), hwVal);
                    }
                    else {
                        utl_IPinMLIter pinIter;
                        utl_IRFloatM1DIter valIter(value, pinIter);
                        for(pinIter=rxPins.Begin(); !pinIter.End(); ++pinIter)
                            rt_manager.setEqualizationCache(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem(), cvt.getHwVal(*valIter));
                    }
            
                    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                    Core::HWContext::ResourcePusher pushit(hwc, rxPins.GetFilteredTesterBusResource());
                    rt_manager.waitForCommitDataRate(); // call this method before any SV3D register read/write
                    Helios::HelperMethods::writeUIntRMem(hwc, rt_manager.getEqualizationCache(), HELIOS::SV3D::RX_EQ_CTRL);
            
                    // Done writing HW, update the Property Cache.
                    SetCache(rxPins, value);
                }
            }
        }
    
        //--------------------------------------------------------
        // ----------------------------------------------------------------------------------------
        // HSI2x_EQUALIZATION_DCGAIN
        // ----------------------------------------------------------------------------------------    
        HSI2x_EQUALIZATION_DCGAIN::HSI2x_EQUALIZATION_DCGAIN(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_EQUALIZATION_DCGAIN,
                                     UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                      1 /* instance_num */, HELIOS_EQUALIZATION_DCGAIN_DEFAULT, idxr)
        {
            // Intentionally left blank
        }
    
        void HSI2x_EQUALIZATION_DCGAIN::GetConstraints (double& min, double& max) const {
            min = HELIOS_EQUALIZATION_DCGAIN_MIN;
            max = HELIOS_EQUALIZATION_DCGAIN_MAX;
        }
    
        void HSI2x_EQUALIZATION_DCGAIN::Write (const utl_IPinML& pins, const FloatM1D& value) {
            utl_IPinML rxPins(pins);
            HELIOS_DRIVER *drv = HeliosDriverMrg::getInstance()->getHeliosDriver(pins);
            if (drv != NULL) {
                rxPins.SetFilter(drv->GetRxHWType());
                if (rxPins.GetFilteredTesterBusResource().any()) {
    
                    RuntimeManager &rt_manager = Helios::RuntimeManager::Reference();
                    EqualizationDCGainConverter cvt;
        
                    if (value.GetDataConfig() == UTL::SV_SCALAR_S) {
                        int hwVal(cvt.getHwVal(value.GetScalarValue()));
                        rt_manager.setDCGainCache (SV3DResourceConverter(rxPins.GetFilteredTesterBusResource()), hwVal);
                    }
                    else {
                        utl_IPinMLIter pinIter;
                        utl_IRFloatM1DIter valIter(value, pinIter);
                        for(pinIter=rxPins.Begin(); !pinIter.End(); ++pinIter)
                            rt_manager.setDCGainCache(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem(), cvt.getHwVal(*valIter));
                    }
        
                    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                    Core::HWContext::ResourcePusher pushit(hwc, rxPins.GetFilteredTesterBusResource());
                    rt_manager.waitForCommitDataRate(); // call this method before any SV3D register read/write
                    Helios::HelperMethods::writeUIntRMem(hwc, rt_manager.getDCGainCache(), HELIOS::SV3D::RX_EQ_DCGAIN);
        
                    // Done writing HW, update the Property Cache.
                    SetCache(rxPins, value);
                }
            }
        }
    
        // ----------------------------------------------------------------------------------------
        // HSI2x_EQUALIZATION_SETUP
        // ----------------------------------------------------------------------------------------    
        HSI2x_EQUALIZATION_SETUP::HSI2x_EQUALIZATION_SETUP() :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_EQUALIZATION_SETUP,
                                       UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_CACHE | 
                                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS) )
        {
            // Intentionally left blank
        }
    
        void HSI2x_EQUALIZATION_SETUP::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) {
            UTL_SERDES_EQUALIZATION_STRUCT const &st = static_cast<UTL_SERDES_EQUALIZATION_STRUCT const &> (value);
    
            st.EqualizationReadBack.Resize(pins.GetNumPins(), SV_CONTENT_LOSE);
            st.DCGainReadBack.Resize(pins.GetNumPins(), SV_CONTENT_LOSE);
    
            hsi2x_equalization->Get(pins, st.EqualizationReadBack);
            hsi2x_equalization_dcgain->Get(pins, st.DCGainReadBack);
        }
    
        bool HSI2x_EQUALIZATION_SETUP::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
        {
            return true;
        }
    
        bool HSI2x_EQUALIZATION_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
        {
            bool stat = true;
            UTL_SERDES_EQUALIZATION_STRUCT const &st = static_cast<UTL_SERDES_EQUALIZATION_STRUCT const &> (value);   
    
            utl_IPinML rxPins(pins);
            HELIOS_DRIVER *drv = HeliosDriverMrg::getInstance()->getHeliosDriver(pins);
            if (drv != NULL) {
                rxPins.SetFilter(drv->GetRxHWType());
                if (rxPins.GetFilteredTesterBusResource().any()) {
    
                    bool equalizationStatus = hsi2x_equalization->Validate(rxPins, st.Equalization);
                    bool equalizationDCGainStatus = hsi2x_equalization_dcgain->Validate(rxPins, st.DCGain);
                    stat = (equalizationStatus && equalizationDCGainStatus);
                }
            }
            return stat;
        }
    
        void HSI2x_EQUALIZATION_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {
            UTL_SERDES_EQUALIZATION_STRUCT const &st = static_cast<UTL_SERDES_EQUALIZATION_STRUCT const &> (value);   
    
            hsi2x_equalization->Write(pins, st.Equalization);
            hsi2x_equalization_dcgain->Write(pins, st.DCGain);
        }
    
        //--------------------------------------------------------
        // ----------------------------------------------------------------------------------------
        // HSI2x_VOD
        // ----------------------------------------------------------------------------------------        
        HSI2x_VOD::HSI2x_VOD(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D (UTL_SERDES_PR_VOD,
                                     UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                      1 /* instance_num */, HELIOS_VOD_DEFAULT, idxr)
        {
            // Intentionally left blank
        }
    
        void HSI2x_VOD::GetConstraints (double& min, double& max) const {
            min = HELIOS_VOD_MIN; // +/- 550mv range.
            max = HELIOS_VOD_MAX;
        }
    
    
        void HSI2x_VOD::Write (const utl_IPinML& pins, const FloatM1D& value) {
            utl_IPinML rxPins(pins);
            HELIOS_DRIVER *drv = HeliosDriverMrg::getInstance()->getHeliosDriver(pins);
            if (drv != NULL) {
                rxPins.SetFilter(drv->GetRxHWType());
                if (rxPins.GetFilteredTesterBusResource().any()) {
                    Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write
                    Helios::HelperMethods::doHwWrite(rxPins, value, HELIOS::SV3D::RX_CMP_THRESV, Helios::LevelConverter());
                    // Done writing HW, update the Cache.
                    SetCache(rxPins, value);
                }
            }
        }
    
        //--------------------------------------------------------
        // ----------------------------------------------------------------------------------------
        // HSI2x_LVL_INTR
        // ----------------------------------------------------------------------------------------    
        HSI2x_LVL_INTR::HSI2x_LVL_INTR() : UTL_PROPERTY_STRUCT_PINML(UTL::UTL_SERDES_PR_LVL_INTR, 
                                                                     UTL_PROPERTY_DESCRIPTION (UTL_PROPERTY_WITHOUT_CACHE | 
                                                                                               UTL_PROPERTY_WITHOUT_VALIDATE | 
                                                                                               UTL_PROPERTY_WITHOUT_READ | 
                                                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS) )
        {
            // Intentionally left blank
        }

        HSI2x_LVL_INTR::~HSI2x_LVL_INTR()
        {
            // Intentionally left blank
        }
        
        void HSI2x_LVL_INTR::Write(const utl_IPinML &pins,  const UTL_GENERIC_STRUCT &value)
        {
            UTLLevelsStruct &levelsStruct = (UTLLevelsStruct&) value;
            if (levelsStruct.Type != UTL::SERDES_COLUMN)  {
                UTL_ReportError(UTL_ERR_INTERNAL, "SERDES Column interpreter is invoked for non Serdes Column");
            }
            unsigned int id = levelsStruct.LevelsObjID;
            int col = levelsStruct.ColumnIndex;
            UTLLevels utlLevels(id);
            UTLSerdesColumn colObj = utlLevels.GetSerdesColumn(col);
            AddSerdesHWCell(pins, colObj);
        }
    
        void HSI2x_LVL_INTR::AddSerdesHWCell(const utl_IPinML &pins, UTLSerdesColumn &colObj)
        {            
            UTL::Expression pinExpr = colObj.GetPins();
            HELIOS_DRIVER *dvr(HeliosDriverMrg::getInstance()->getHeliosDriver(pins));
            int hwType = dvr->GetTxHWType() + UTL_MCL_BYPASS_CCTEST_VALIDATION_BIT /* + UTL_MCL_THREAD_SAFE_BIT */;
            intptr_t driver_id = dvr->GetDriverID();
    
            UTL::Expression valueExpr;
            // Tx
            valueExpr = colObj.GetEmphasis();
            if (valueExpr != UTL_VOID) {
                colObj.AddHardwareCell(hwType, UTL_SERDES_PR_EMPHASIS, driver_id, UTL::SERDES_EMPHASIS, pinExpr, valueExpr, 0);
            }
    
            valueExpr = colObj.GetVswing();
            if (valueExpr != UTL_VOID) {
                colObj.AddHardwareCell(hwType, UTL_SERDES_PR_VSWING, driver_id, UTL::SERDES_VSWING, pinExpr, valueExpr, 0);
            }
            
            valueExpr = colObj.GetVcom();
            if (valueExpr != UTL_VOID) {
                colObj.AddHardwareCell(hwType, UTL_SERDES_PR_VCOM, driver_id, UTL::SERDES_VCOM, pinExpr, valueExpr, 0);
            }
                
            // Rx
            valueExpr = colObj.GetEqualization();
            if (valueExpr != UTL_VOID) {
                colObj.AddHardwareCell(hwType, UTL_SERDES_PR_EQUALIZATION, driver_id, UTL::SERDES_EQUALIZATION, pinExpr, valueExpr, 0);
            }
    
            valueExpr = colObj.GetVod();
            if (valueExpr != UTL_VOID) {
                colObj.AddHardwareCell(hwType, UTL_SERDES_PR_VOD, driver_id, UTL::SERDES_VOD, pinExpr, valueExpr, 0);
            }
        }
    } // PHX_HSI2X
} // LTXC Namespace
