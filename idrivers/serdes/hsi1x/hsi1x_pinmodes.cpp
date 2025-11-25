// *****************************************************************************
// helios_pinmodes.cpp ::  This is the Helios pin modes physical driver.
// *****************************************************************************
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/helios_sv3/manageHwRuntime.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "hsi1x_properties.h"

// For registers.

#include "dev/UTLDigitalSupport.h"

using namespace LTXC;
using namespace LTXC::Helios;
using Helios::SV3DResourceConverter;

namespace LTXC {
    namespace PHX_HSI1X { 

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
        HELIOS_DRIVER *drv(HeliosDriverMrg::getInstance()->getHeliosDriver(ipins));
	if (drv != NULL) {
	    txPins.SetFilter(drv->GetTxHWType());       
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
        bool status = drv->CheckLicense("HS-TX-JITTER", tempJitterLanesUsage.size());

        // Step_4: Update JitterLanesUsage for future validation
        if (status) {
            JitterLanesUsage = tempJitterLanesUsage;
        }

        return status;
    }

        // ----------------------------------------------------------------------------------------
        // HSI1xDrvMode
        // ----------------------------------------------------------------------------------------    
       HSI1xDrvMode::HSI1xDrvMode(HELIOS_DRIVER * hsi1xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_DRV_MODE> (UTL_SERDES_PR_DRVMODE, 
                                                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | 
                                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                     1, SERDES_DRV_MODE_PAT, idxr, 
                {SERDES_DRV_MODE_PAT, SERDES_DRV_MODE_LOW, SERDES_DRV_MODE_HIGH, SERDES_DRV_MODE_LOOPBACK}),
            heliosDriver(hsi1xDrv)
        {
            // Intentionally left blank
        }

        void HSI1xDrvMode::Write(const utl_IPinML& ipins, const SerdesDrvModeM1D& values)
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
        // HSI1xCmpMode
        // ----------------------------------------------------------------------------------------    
        HSI1xCmpMode::HSI1xCmpMode(HELIOS_DRIVER * hsi1xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_CMP_MODE> (UTL_SERDES_PR_CMPMODE, 
                                                     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | 
                                                                                UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                     1, SERDES_CMP_MODE_PATTERN, idxr,
                                                     {SERDES_CMP_MODE_PATTERN, SERDES_CMP_MODE_OFF}),
            heliosDriver(hsi1xDrv)
        {
            // Intentionally left blank
        }

        void HSI1xCmpMode::Write(const utl_IPinML& ipins, const SerdesCmpModeM1D& values)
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
        // HSI1xLoadMode
        // ----------------------------------------------------------------------------------------        
        HSI1xLoadMode::HSI1xLoadMode(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_LOAD_MODE> (UTL_SERDES_PR_LOADMODE, 
                                                      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | 
                                                                                 UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                 UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                      1, SERDES_LD_MODE_OFF, idxr, {SERDES_LD_MODE_OFF})
        {
            // Intentionally left blank
        }


        // ----------------------------------------------------------------------------------------
        // HSI1xCommonMode
        // ----------------------------------------------------------------------------------------        
        HSI1xCommonMode::HSI1xCommonMode(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_COMMON_MODE> (UTL_SERDES_PR_COMMONMODE, 
                                                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | 
                                                                                    UTL_PROPERTY_WITHOUT_LOCAL_SS | 
                                                                                    UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                                                        1, SERDES_COM_MODE_OFF, idxr)
        {
            AddConstraint(SERDES_COM_MODE_OFF);
        }
            
        void HSI1xCommonMode::Write(const utl_IPinML& iPins, const SerdesCommonModeM1D& value) 
        {
            // Intentionally left blank
        }       
        
        // ----------------------------------------------------------------------------------------
        // HSI1xJitterControlOnly
        // ----------------------------------------------------------------------------------------    
        HSI1xJitterControlOnly::HSI1xJitterControlOnly(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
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
        // HSI1xJitterMode
        // ----------------------------------------------------------------------------------------    
        HSI1xJitterMode::HSI1xJitterMode(HELIOS_DRIVER * hsi1xDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr, HSI1xJitterControlOnly *pCtrl) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_MODE> (UTL_SERDES_PR_JITTERMODE, 
							(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | 
										   UTL_PROPERTY_WITHOUT_LOCAL_SS | 
										   UTL_PROPERTY_WITHOUT_GLOBAL_SS ),
                                                        1, SERDES_JT_MODE_OFF, idxr,
		                                        {SERDES_JT_MODE_OFF, SERDES_JT_MODE_ON}),
	    pJitterControl(pCtrl),
            heliosDriver(hsi1xDrv)

        {
            // Intentionally left blank
        }

        bool HSI1xJitterMode::ValidateGroupJitterModes (const utl_IPinML& iPins, const SerdesJitterModeM1D& values) const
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

        void HSI1xJitterMode::Write (const utl_IPinML& ipins, const SerdesJitterModeM1D& values)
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

    //--------------------------------------------------------
        HSI1xJitterWithControl::HSI1xJitterWithControl(HELIOS_DRIVER * hsi1xDrv, HSI1xJitterMode *pMode, HSI1xJitterControlOnly *pCtrl) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_JITTER_WITH_CONTROL, 
				       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | 
								  UTL_PROPERTY_WITHOUT_LOCAL_SS | 
								  UTL_PROPERTY_WITHOUT_GLOBAL_SS )),
	    pJitterMode(pMode),
	    pJitterControl(pCtrl),
                                       heliosDriver(hsi1xDrv)
        {
            // Intentionally left blank
        }

        bool HSI1xJitterWithControl::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
        {
            // To avoid parsing twice, Validate will be done in Write()
            return true;
        }

        bool HSI1xJitterWithControl::Validate (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value) const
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

        bool HSI1xJitterWithControl::ValidateGroupJitterModeAndControl (const utl_IPinML& iPins, const SerdesJitterModeM1D& mvalues, HSIJitterControlM1D& cvalues)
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


        bool HSI1xJitterWithControl::ValidateControl (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value, HSI1xJitterMode* pJitterMode, HSI1xJitterControlOnly *pJitterControl)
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

        void HSI1xJitterWithControl::Write (const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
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

        void HSI1xJitterWithControl::Read (const utl_IPinML& iPins, UTL_GENERIC_STRUCT& value)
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
    } // PHX_HSI1X 
} // LTXC
