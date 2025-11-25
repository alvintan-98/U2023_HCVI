/*
 * @file rfmux_overlay_callback.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          06/21/2023           Added TranslateCalFactorNumber() method.
 *@author Joao Mendes               06/20/2023           Updated getOverlayCalfactorDelta to also include userDSA value
 *@author Venkat Kandasamy          05/17/2023           Created
 *
 */

#include "rfmux_config.h"           // first include to assure can build standalone
#include "rfmux_overlay_callback.h" // first include to assure can build standalone
#include "rfmux_driver.h"           // First include to assure can compile standlalone
#include "rfmux_cache_manager.h"
#include "rfmux_hardware.h" // First include to assure can compile standalone.
#include "rfmux_global_init.h"

using namespace RFMUX;

// Return the nominal cal factors to the Base instrument.
// Base instrument use this information to compute the Path.
const double RFMUXInsertionLossLookup::getInsertionLoss(const int portUtlResourceNum, const double msrFrequency)
{
    RFMUX_CACHE_MANAGER &cacheMan(RFMUX_CACHE_MANAGER::get());
    const auto nomCalFactor = cacheMan.NominalCalFactor->GetCache();
    bool nominalCal((nomCalFactor & RF_NOMINAL_CAL_FACTOR_ALL_MSR) || (nomCalFactor & PORTEXP_NOMINAL_MSR_RF_PATH_GAIN));
    int rfmuxPortNum = GetOverlayMapping().GetOverlayPortNumber(portUtlResourceNum);
    double nominalGain(0.0);
   
    if (!nominalCal && rfmuxPortNum != -1)
        nominalGain = RFMUX_MEASURE_SUPPORT::get().GetNominalCalFactors(rfmuxPortNum, msrFrequency);

    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::getInsertionLoss: RFMuxPortNum = " << rfmuxPortNum << ", NominalGain = " << nominalGain << std::endl;

    return nominalGain;
}

const double RFMUXInsertionLossLookup::getOverlayLossNominal(const int resourceNum, const double frequency, int mode, bool refModeOnly)
{   
    double loss_nominal(0.0);
    int rfmuxPortNum = 0; 
  
    if(refModeOnly)
    {
        loss_nominal = RFMUX_SOURCE_SUPPORT::Get().GetNominalCalFactors(rfmuxPortNum, frequency, mode == 2 ? true : false, refModeOnly);
    }
    else
    {
        rfmuxPortNum = GetOverlayMapping().GetOverlayPortNumber(resourceNum);
       
        if (rfmuxPortNum != -1 || refModeOnly)
            loss_nominal = RFMUX_SOURCE_SUPPORT::Get().GetNominalCalFactors(rfmuxPortNum, frequency, mode == 2 ? true : false, refModeOnly);
    }
    
    if (RFMUX_DRIVER::IsDebugPrintActive())
        RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::getInsertionLossNominal: RFMUXPORT = " << rfmuxPortNum << ", loss_nominal = " << loss_nominal << ", frequency = " << frequency << ", Mode = " << mode << std::endl;

    return loss_nominal;
}

// Read overaly instrument cal factors from the overlay instrument calibration file.
// Base instrument must pass all the required keys inorder to get the right cal factors.
// this function look the overlay cal factor and base instrument cal factor and compute the delta and pass back to the caller.
double RFMUXInsertionLossLookup::getOverlayCalFactorDelta(const int factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency)
{
    double rfMuxGain(0.0);
    double redDragonGain(0.0);
    int rfmuxPortNum = GetOverlayMapping().GetOverlayPortNumber(key1); // Key1 is the base instrument resource number
    int portMod = rfmuxPortNum % RFMUX_PORT_MODULES;
    int redDragonPortNum = -1;

    if (RFMUX_DRIVER::IsDebugPrintActive())
    {
        RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::getOverlayCalFactorDelta: "
                                    << " factor = " << factor
                                    << " RFMuxPortNum = " << rfmuxPortNum
                                    << " RFPATH = " << key2
                                    << " RFDiscri = " << key3
                                    << " IFDiplex = " << key4
                                    << " IFFilter = " << key5
                                    << " MSBFilter = " << key6
                                    << " DIGFilter = " << key7
                                    << " DIGConv = " << key8
                                    << " Frequency = " << frequency
                                    << std::endl;
    }


    RFMUX_CACHE_MANAGER &cacheMan(RFMUX_CACHE_MANAGER::get());
    const auto nomCalFactor = cacheMan.NominalCalFactor->GetCache();
    bool nominalCal((nomCalFactor & RF_NOMINAL_CAL_FACTOR_ALL_MSR) || (nomCalFactor & PORTEXP_NOMINAL_MSR_RF_PATH_GAIN));
    int overlayCalFactorNum(GetOverlayMapping().TranslateCalFactorNumber(factor));
    if (!nominalCal && 
        rfmuxPortNum != -1 &&
        overlayCalFactorNum != -1)
    {
        redDragonPortNum = RFMUX_REFPORT_START + (portMod == 0 ? RFMUX_PORT_MODULES : portMod);
        double *cf_rfmux = RFMUX_HARDWARE::get().GetCalObj()->Get((RFMUX_CAL_FACTOR)RFMUX_SCALAR_MEASURE_PATH_DELTA_GAIN, rfmuxPortNum, key2, key3, key4, key5, key6, key7, key8, frequency);
        //double *cf_rd = RFMUX_HARDWARE::get().GetBaseCalObj()->Get((RFFactorTypeS)factor, redDragonPortNum, key2, key3, key4, key5, key6, key7, key8, frequency);

        if (!cf_rfmux)
        {
            char key[100];
            sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", rfmuxPortNum, key2, key3, key4, key5, key6, key7, key8);  
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid portexp scalar measure RF path absolute gain calfactor", UTL_VOID, NO_SITES, "Port:RcvRFPath:Discriminator:PortIFDiplexer:PortIFFilter:MSBIFFilter:DIGIFFilter:DIGConverter", StringS(key), __FILE__, __LINE__);
            return 0;        
        }
        
//        if (!cf_rd)
//        {
//            char key[100];
//            sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", redDragonPortNum, key2, key3, key4, key5, key6, key7, key8);  
//            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid reddragon scalar measure RF path absolute gain calfactor", UTL_VOID, NO_SITES, "Port:RcvRFPath:Discriminator:PortIFDiplexer:PortIFFilter:MSBIFFilter:DIGIFFilter:DIGConverter", StringS(key), __FILE__, __LINE__);
//            return 0;        
//        }        
        
        rfMuxGain = cf_rfmux[0];
//        redDragonGain = cf_rd[0];
    }
    if (RFMUX_DRIVER::IsDebugPrintActive())
    {
        RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::getOverlayCalFactorDelta: RFMuxPortNum = " << rfmuxPortNum << ", RFMuxGain = " << rfMuxGain << std::endl;
        RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::getOverlayCalFactorDelta: RedDragonPortNum = " << redDragonPortNum << ", RedDragonGain = " << redDragonGain << std::endl;
    }
    // compute the delta from the RedDragon reference channel
    double result = (rfMuxGain - redDragonGain);
    
    //also apply User DSA calfactor if measure (SetAttenUser()) so base system gets entire mux path loss
    double userDSA = cacheMan.AttenUserDSA->GetUserAtten(rfmuxPortNum);
    if (userDSA > 0 && overlayCalFactorNum == RFMUX_SCALAR_MEASURE_PATH_GAIN)
    {
        double dsaCF = RFMUX_MEASURE_SUPPORT::get().GetMeasureDSACalfactor(rfmuxPortNum, frequency, userDSA * 2);
        result += dsaCF;
    }

    return result;
}


// Read overaly instrument cal factors from the overlay instrument calibration file.
// Base instrument must pass all the required keys inorder to get the right cal factors.
// this function look the overlay cal factor and base instrument cal factor and compute the delta and pass back to the caller.
std::unique_ptr<double[]> RFMUXInsertionLossLookup::getOverlayCalFactor(const int factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency)
{
    int rfmuxPortNum = GetOverlayMapping().GetOverlayPortNumber(key1); // Key1 is the base instrument resource number
    int rfmuxPort2orKey2 = key2;
 
    if (RFMUX_DRIVER::IsDebugPrintActive())
    {
        RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::getOverlayCalFactor: "
                                    << " factor = " << factor
                                    << " RFMuxPortNum = " << rfmuxPortNum
                                    << " key2 = " << key2
                                    << " key3 = " << key3
                                    << " key4 = " << key4
                                    << " key5 = " << key5
                                    << " key6 = " << key6
                                    << " key7 = " << key7
                                    << " key8 = " << key8
                                    << " Frequency = " << frequency
                                    << std::endl;
    }
    
    int overlayCalFactorNum(GetOverlayMapping().TranslateCalFactorNumber(factor));
    int interpolate = true;

    if (rfmuxPortNum != -1 &&
        overlayCalFactorNum != -1)
    {
        if(overlayCalFactorNum == RFMUX_CAL_FACTOR::RFMUX_VECTOR_TWO_PORT_ERROR_TERM ||
           overlayCalFactorNum == RFMUX_CAL_FACTOR::RFMUX_SWEPT_TWO_PORT_ERROR_TERM)
        {
            rfmuxPort2orKey2 = GetOverlayMapping().GetOverlayPortNumber(key2); // Key2 is the port2
        }
        
        //vector and swept do not interpolate calfactors
        if (overlayCalFactorNum == RFMUX_CAL_FACTOR::RFMUX_VECTOR_ONE_PORT_ERROR_TERM ||
            overlayCalFactorNum == RFMUX_CAL_FACTOR::RFMUX_VECTOR_TWO_PORT_ERROR_TERM ||
            overlayCalFactorNum == RFMUX_CAL_FACTOR::RFMUX_SWEPT_ONE_PORT_ERROR_TERM  ||
            overlayCalFactorNum == RFMUX_CAL_FACTOR::RFMUX_SWEPT_TWO_PORT_ERROR_TERM)
                interpolate = false;

        //this is for source cal factors
        if (overlayCalFactorNum == RFMUX_CAL_FACTOR::RFMUX_SCALAR_SOURCE_PATH_GAIN)
        {
            double *source_gain = new double[1];
            source_gain[0] = RFMUX_SOURCE_SUPPORT::Get().GetSourceCalFactors(rfmuxPortNum, key2 == 2 ? true : false , key3, key7/*genopt*/, key6 /*adjOn?*/, frequency);
            
            std::unique_ptr<double[]> resultFactor(source_gain);
            return resultFactor;
        } 
        // DSA Calfactors
        else if (overlayCalFactorNum == RFMUX_CAL_FACTOR::RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN)
        {
            // get PORTEXP split ref port for that module #, module section (if mux mode, just return same port)
            // this Ref Port gets populated by GetSourceCalfactors() call above when determining PortExp Split Ref Port
            rfmuxPortNum = RFMUX_SOURCE_SUPPORT::Get().GetSourceSplitRefPort(rfmuxPortNum);
        }

        double *cf_rfmux = RFMUX_HARDWARE::get().GetCalObj()->Get((RFMUX_CAL_FACTOR)overlayCalFactorNum, rfmuxPortNum, rfmuxPort2orKey2, key3, key4, key5, key6, key7, key8, frequency, interpolate);
        if (cf_rfmux)
        {
            std::unique_ptr<double[]> resultFactor(cf_rfmux);
            return resultFactor;
        }
    }
    return nullptr;     
}

void RFMUXInsertionLossLookup::OverlayResourceMapping::CacheActiveResources(const utl_IPinML& pins, bool skipClear)
{   
    if(!skipClear)
        activeResources.clear();
        
    utl_IPinMLIter i_pin;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        const utl_PinSRec &psrec(*i_pin);
        const int portChan(psrec.GetBoardChannel());
        const int portResource = psrec.GetResource();
        
        //if base pin, no change in level
        if (portChan < RFMUX_FIRST_PORT)
        {
            continue;
        }
  
        activeResources[portResource] = portChan;
    }
}

void RFMUXInsertionLossLookup::OverlayResourceMapping::CacheActiveResources(std::map<int, int>& activeRes)
{
    for (std::map<int, int>::iterator it = activeRes.begin(); it != activeRes.end(); it++)
        activeResources[it->first] = it->second;
}


void RFMUXInsertionLossLookup::OverlayResourceMapping::ClearActiveResources()
{
    activeResources.clear();
}

// Get overlay instrument port number from the base instrument resource number
int RFMUXInsertionLossLookup::OverlayResourceMapping::GetOverlayPortNumber(int baseResNum)
{
    const RFMuxResourceMap &rMap(RFMuxResourceMap::get());
    for(auto res : activeResources)
    {
        if (rMap.getMappedRsrcId(res.first) == baseResNum)
        {       
            if (RFMUX_DRIVER::IsDebugPrintActive())
            {
                RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::OverlayResourceMapping::GetOverlayPortNumber(int baseResNum) "
                                            << " Got a matching PortEXP resource : " << res.first << "  for the base resource : " << baseResNum << std::endl;
            }               
            return res.second;
        }
    }

    if (RFMUX_DRIVER::IsDebugPrintActive())
    {
        RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::OverlayResourceMapping::GetOverlayPortNumber(int baseResNum) "
                                 << "Cannot find PortEXP resource for the base resource number: " << baseResNum << std::endl;
    }
    return -1;
}

//Translate the base instrument Cal factor number to the overlay instrument Cal factor number.
//currently this method only handle the RED_DRAGON base instrument, 
//Need to update this method with more cases when more base instruments added to support the PortEXP(like RD12, RD18 with PortEXP)
int RFMUXInsertionLossLookup::OverlayResourceMapping::TranslateCalFactorNumber(int baseCalFactorNum)
{
    int overlayCalFactorNum = -1;
    std::string baseHardwareName = RFMuxResourceMap::get().GetBaseHWName();
    if(baseHardwareName.compare("RED_DRAGON") == 0)
    {
        switch(baseCalFactorNum)
        {
            case 0:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_SCALAR_SOURCE_PATH_GAIN;
                break;
            case 1:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN;
                break;
            case 2:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_SCALAR_SOURCE_DELTA_RF_DSA_GAIN;
                break;               
            case 4:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_SCALAR_MEASURE_PATH_GAIN;
                break;
            case 5:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_SCALAR_MEASURE_DUT_DSA;
                break;
            case 8:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_NOISE_MEASURE;
                break;    
            case 9:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_NOISE_SOURCE_AND_MEASURE;
                break;
            case 10:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_NOISE_SOURCE;
                break;                      
            case 11:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_VECTOR_ONE_PORT_ERROR_TERM;
                break;          
             case 12:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_VECTOR_TWO_PORT_ERROR_TERM;
                break;
            case 13:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_SWEPT_ONE_PORT_ERROR_TERM;
                break;          
             case 14:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_SWEPT_TWO_PORT_ERROR_TERM; 
                break;                       
            case 15:
                overlayCalFactorNum = RFMUX_CAL_FACTOR::RFMUX_AWG_MODULATION;
                break;          
            default:
                overlayCalFactorNum = -1;
                break;        
        }
    }
    
    if (overlayCalFactorNum == -1)
    {
        RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::OverlayResourceMapping::TranslateCalFactorNumber(int baseCalFactorNum) "
                                    << "Cannot find matching PortEXP Cal factor number for the base cal factor number: " << baseCalFactorNum << std::endl;
    }
     
    return overlayCalFactorNum;
}


double RFMUXInsertionLossLookup::getOverlaySourceCalFactorDelta(const int instance , const double userLevel, const double frequency, const bool linearity, const bool isNominalMode,  const bool isSplitMode, unsigned int sourcePath, unsigned genOpt)
{
    double overlay_loss = 0.0;
    
    RFMUX_CACHE_MANAGER &cacheMan(RFMUX_CACHE_MANAGER::get());
    const auto nomCalFactor = cacheMan.NominalCalFactor->GetCache();
    bool nominalCal(nomCalFactor & PORTEXP_NOMINAL_SRC_RF_PATH_GAIN);
    if(nominalCal)
        return overlay_loss;    
    
    int rfmuxPortNum = GetOverlayMapping().GetOverlayPortNumber(instance);
    
    if(isSplitMode)
        rfmuxPortNum = RFMUX_SOURCE_SUPPORT::Get().GetSourceSplitRefPort(rfmuxPortNum);
   
    if(rfmuxPortNum != -1)
        overlay_loss = RFMUX_SOURCE_SUPPORT::Get().GetSourceCalFactorDelta(rfmuxPortNum, frequency, userLevel, linearity, isNominalMode, isSplitMode, 0/*DSA*/, sourcePath, genOpt);

        
    if (RFMUX_DRIVER::IsDebugPrintActive())
    {
        RFMUX_DRIVER::GetDebugLog() << "RFMUXInsertionLossLookup::getOverlaySourceCalFactor rfmuxPortNum, overlay_loss =  "
                                    << instance << ", "<< rfmuxPortNum << " , " << overlay_loss << std::endl;
    }
    
    return overlay_loss;
}

void RFMUXInsertionLossLookup::ClearOverlayCaches()
{
    GetOverlayMapping().ClearActiveResources();
}

const int RFMUXInsertionLossLookup::getOverlayPortNumberFromPinResource (int pinResource)
{
    return GetOverlayMapping().GetOverlayPortNumber(pinResource);
}

