// *****************************************************************************
// helios_jitter.cpp ::  This is the Helios jitter physical driver.
// *****************************************************************************
#include "manageHwRuntime.h"

// For registers.
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

using namespace LTXC;
using Helios::SV3DResourceConverter;

namespace {

    UTL_PROPERTY_MANAGER* propMgr;


    //--------------------------------------------------------
    class HeliosJitterAmp : public UTL_PROPERTY_FLOAT_PM1D {
        void GetConstraints (double& min, double& max) const {
            min = HELIOS_JITTER_AMP_MIN;
            max = HELIOS_JITTER_AMP_MAX; // 100%
        }
    public:
        HeliosJitterAmp(HELIOS_DRIVER * heliosDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D ( UTL_SERDES_PR_JITTER_AMPLITUDE,
                                      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                      1, 0.0, idxr),
            heliosDriver(heliosDrv)
        {
        }

	// bool Validate (const utl_IPinML &iPins, const FloatM1D& values) const;
	// bool Validate(int hwType, int pinIndex, const FloatM1D& values) const;
        void Write (const utl_IPinML& pins, const FloatM1D& amp);

    private:
	bool ValidateGroupJitterAmplitudes (const utl_IPinML& iPins, const FloatM1D& values) const;
        HELIOS_DRIVER *heliosDriver;
     };


    //--------------------------------------------------------
    bool HeliosJitterAmp::ValidateGroupJitterAmplitudes (const utl_IPinML& iPins, const FloatM1D& values) const
    {
	bool result (true);

	// if single value then no need to validate
	if (values.GetDataConfig() == SV_SCALAR_S)
	    return result;

	utl_IPinML txPins(iPins);
        txPins.SetFilter(heliosDriver->GetTxHWType());
        if (txPins.GetFilteredTesterBusResource().empty())
	    return result;

	utl_IPinMLIter pItr(txPins.Begin()); 
	utl_IRFloatM1DIter viter(values, pItr); 
	TxGroups aGroups;
	for(; !pItr.End(); pItr++) {
	    bool res (aGroups.Submit((*pItr), (double)(*viter)));
	    if (res == false) {
		result = false;
		utl_PinSRec prevSRec;
		double prevVal(0);
		aGroups.GetSRecVal((*pItr), prevSRec, prevVal);
		StringS prevPin (prevSRec.GetPinName());
		StringS curPin (pItr->GetPinName());
		StringS prevRsc (prevSRec.GetResourceName());
		StringS curRsc (pItr->GetResourceName());

		EV_String errStr;
		errStr.sprintf("Unable to set the Deterministic Jitter Amplitude. The %s instrument utilizes shared resources ", EV_NS((const char *)(heliosDriver->GetDriverName())));
		errStr.concatSprintf("for controlling jitter enable, jitter amplitude, jitter frequency, and jitter mode. The instrument supports eight ");
		errStr.concatSprintf("unique jitter settings per four TX lanes. The following two pins are in conflict with one another for the Deterministic Jitter Amplitude values:");
		errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %f, while", static_cast<const char *>(prevPin), static_cast<const char *>(prevRsc), prevVal);
		errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %f.", static_cast<const char *>(curPin), static_cast<const char *>(curRsc), (*viter));
		errStr.concatSprintf("\nOnly one value per group is allowed. See the on-line user documentation for additional details regarding the eight groups of four lanes.");
		UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errStr.getString (), *propMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    }
	    if (result == false)
		break;  // break from for loop.
	}
	return result;	
    }

    //--------------------------------------------------------
    void HeliosJitterAmp::Write (const utl_IPinML& pins, const FloatM1D& amp) {

	// Check for correct grouping and if not correct return.
	// Did it here instead of in Validate so Validate can correctly check constraints.
	bool result (ValidateGroupJitterAmplitudes (pins, amp));
        if (result == false)
	    return;

        utl_IPinML txPins(pins);
        txPins.SetFilter(heliosDriver->GetTxHWType());
        if (txPins.GetFilteredTesterBusResource().empty())
            return;

        Helios::RuntimeManager &mgr(Helios::RuntimeManager::Reference());
        mgr.waitForCommitDataRate(); // call this method before any SV3D register read/write

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        if (amp.GetDataConfig() == SV_SCALAR_S) {
            double ampVal (amp.GetScalarValue());
            SV3DResourceConverter txLanes(txPins.GetFilteredTesterBusResource());
            for(Helios::TxGroupLaneIter txLaneItr(txLanes); !txLaneItr.atEnd(); ++txLaneItr) {
                const Core::ResourceItem &rItm(txLaneItr.getFirstResourceItem());
                unsigned int hwVal(Helios::AmplitudeConverter(mgr.getDataRate(rItm)).getHwVal(ampVal));

                reg.setResource(*txLaneItr); // TxGroup selected rsrc
                reg.write(HELIOS::SV3D::TX_JT_AMP, hwVal);
                hwc.usDelay() |= mgr.getSV3BusyTag(reg, 0).get();
            }
        }
        else {
            Core::Resource pGrps, myLane, tmpLane;
            utl_IPinMLIter pinIter;
            utl_IRFloatM1DIter ampIter(amp, pinIter);
            for (pinIter = txPins.Begin(); !pinIter.End(); ++pinIter) {
	        const Core::ResourceItem &laneItm(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem());
                if (!pGrps.contains(laneItm)) {
                    unsigned int hwVal(Helios::AmplitudeConverter(mgr.getDataRate(laneItm)).getHwVal(*ampIter));
                    myLane = laneItm;
                    Helios::TxGroupLaneIter txLaneItr(myLane);
                    txLaneItr.getGroupRsrc(tmpLane);
                    pGrps |= tmpLane; // Build up group so only written once.

                    reg.setResource(*txLaneItr); // TxGroup selected rsrc
                    reg.write(HELIOS::SV3D::TX_JT_AMP, hwVal);
                    hwc.usDelay() |= mgr.getSV3BusyTag(reg, 0).get();
                }
            }
        }
        SetCache(pins, amp);

        // Now send the command to start jitter again.
        mgr.setDeterministicJitterStart(SV3DResourceConverter(txPins.GetFilteredTesterBusResource()));
    }

    //--------------------------------------------------------
    class HeliosJitterFreq : public UTL_PROPERTY_FLOAT_PM1D {

        void GetConstraints (double& min, double& max) const {
            min = HELIOS_JITTER_FREQ_MIN;
            max = HELIOS_JITTER_FREQ_MAX;
        }
    public:
        HeliosJitterFreq(HELIOS_DRIVER * heliosDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D ( UTL_SERDES_PR_JITTER_FREQUENCY,
                                      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                      1, 0.0, idxr),
            heliosDriver(heliosDrv)
        {
        }

        void Write (const utl_IPinML& pins, const FloatM1D& freq);

    private:
	bool ValidateGroupJitterFreqs (const utl_IPinML& iPins, const FloatM1D& values) const;
        HELIOS_DRIVER *heliosDriver;
    };
 
    //--------------------------------------------------------
    bool HeliosJitterFreq::ValidateGroupJitterFreqs (const utl_IPinML& iPins, const FloatM1D& values) const
    {
	bool result (true);

	// if single value then no need to validate
	if (values.GetDataConfig() == SV_SCALAR_S) 
	    return result;

	utl_IPinML txPins(iPins);
        txPins.SetFilter(heliosDriver->GetTxHWType());
        if (txPins.GetFilteredTesterBusResource().empty())
            return result;

	utl_IPinMLIter pItr(txPins.Begin()); 
	utl_IRFloatM1DIter viter(values, pItr); 
	TxGroups fGroups;
	for(; !pItr.End(); pItr++) {
	    bool res (fGroups.Submit((*pItr), (double)(*viter)));
	    if (res == false) {
		result = false;
		utl_PinSRec prevSRec;
		double prevVal(0);
		fGroups.GetSRecVal((*pItr), prevSRec, prevVal);
		StringS prevPin (prevSRec.GetPinName());
		StringS curPin (pItr->GetPinName());
		StringS prevRsc (prevSRec.GetResourceName());
		StringS curRsc (pItr->GetResourceName());

		EV_String errStr;
		errStr.sprintf("Unable to set the Jitter Frequency. The %s instrument utilizes shared resources ", EV_NS((const char *)(heliosDriver->GetDriverName())));
		errStr.concatSprintf("for controlling jitter enable, jitter amplitude, jitter frequency, and jitter mode. The instrument supports eight ");
		errStr.concatSprintf("unique jitter settings per four TX lanes. The following two pins are in conflict with one another for the Jitter Frequency values:");
		errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %f, while", static_cast<const char *>(prevPin), static_cast<const char *>(prevRsc), prevVal);
		errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %f.", static_cast<const char *>(curPin), static_cast<const char *>(curRsc), (*viter));
		errStr.concatSprintf("\nOnly one value per group is allowed. See the on-line user documentation for additional details regarding the eight groups of four lanes.");
		UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errStr.getString (), *propMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    }
	    if (result == false)
		break;  // break from for loop.
	}
	return result;	
    }

   //--------------------------------------------------------
    void HeliosJitterFreq::Write (const utl_IPinML& pins, const FloatM1D& freq) {

	// Check for correct grouping and if not correct return.
	// Did it here instead of in Validate so Validate can correctly check constraints.
	bool result (ValidateGroupJitterFreqs (pins, freq));
        if (result == false)
	    return;

        utl_IPinML txPins(pins);
        txPins.SetFilter(heliosDriver->GetTxHWType());
        if (txPins.GetFilteredTesterBusResource().empty())
            return;

        Helios::RuntimeManager &mgr(Helios::RuntimeManager::Reference());
        mgr.waitForCommitDataRate(); // call this method before any SV3D register read/write
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        if (freq.GetDataConfig() == SV_SCALAR_S) {
            double freqVal(freq.GetScalarValue());
            unsigned int hwVal(Helios::FreqConverter().getHwVal(freqVal));
            SV3DResourceConverter txLanes(txPins.GetFilteredTesterBusResource());
            for(Helios::TxGroupLaneIter txLaneItr(txLanes); !txLaneItr.atEnd(); ++txLaneItr) {
                reg.setResource(*txLaneItr); // TxGroup selected rsrc
                reg.write(HELIOS::SV3D::TX_JT_FREQ, hwVal);
                hwc.usDelay() |= mgr.getSV3BusyTag(reg, 0).get();
            }
        }
        else {
            Core::Resource pGrps, myLane, tmpLane;
            utl_IPinMLIter pinIter;
            utl_IRFloatM1DIter freqIter(freq, pinIter);
            for (pinIter = txPins.Begin(); !pinIter.End(); ++pinIter) {
                const Core::ResourceItem &laneItm(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem());
                if (!pGrps.contains(laneItm)) {
                    unsigned int hwVal(Helios::FreqConverter().getHwVal(*freqIter));
                    myLane = laneItm;
                    Helios::TxGroupLaneIter txLaneItr(myLane);
                    txLaneItr.getGroupRsrc(tmpLane);
                    pGrps |= tmpLane; // Build up group so only written once.

                    reg.setResource(*txLaneItr); // TxGroup selected rsrc
                    reg.write(HELIOS::SV3D::TX_JT_FREQ, hwVal);
                    hwc.usDelay() |= mgr.getSV3BusyTag(reg, 0).get();
                }
            }
        }

        SetCache(pins, freq);

        // Now send the command to start jitter again.
        mgr.setDeterministicJitterStart(SV3DResourceConverter(txPins.GetFilteredTesterBusResource()));
}

    //--------------------------------------------------------
    class HeliosJitterWaveform : public UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_WF_TYPE> {

    public:
        HeliosJitterWaveform(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_JITTER_WF_TYPE> ( UTL_SERDES_PR_JITTER_WAVEFORM,
                                      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY |
                                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                                            1,SERDES_JT_SINE_WAVE, idxr, {SERDES_JT_SINE_WAVE})
        {
            // Intentionally left blank
        }
    };

    //--------------------------------------------------------
    class HeliosRandomJitter : public UTL_PROPERTY_FLOAT_PM1D {

        void GetConstraints (double& min, double& max) const {
            min = HELIOS_RAND_JITTER_MIN;
            max = HELIOS_RAND_JITTER_MAX; // HELP: TBD Spec
        }
    public:
        HeliosRandomJitter(HELIOS_DRIVER * heliosDrv, const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_FLOAT_PM1D ( UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE,
                                      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS),
                                      //UTL_PROPERTY_THREAD_SAFE),
                                      1, 0.0, idxr),
             heliosDriver(heliosDrv)
        {
        }

        void Write (const utl_IPinML& pins, const FloatM1D& timeVal); 

    private:
	bool ValidateGroupJitterAmplitudes (const utl_IPinML& iPins, const FloatM1D& values) const;
        HELIOS_DRIVER *heliosDriver;
    };


    //--------------------------------------------------------
    bool HeliosRandomJitter::ValidateGroupJitterAmplitudes (const utl_IPinML& iPins, const FloatM1D& values) const
    {
	bool result (true);

	// if single value then no need to validate
	if (values.GetDataConfig() == SV_SCALAR_S)
	    return result;

	utl_IPinML txPins(iPins);
        txPins.SetFilter(heliosDriver->GetTxHWType());
        if (txPins.GetFilteredTesterBusResource().empty())
	    return result;

	utl_IPinMLIter pItr(txPins.Begin()); 
	utl_IRFloatM1DIter viter(values, pItr); 
	TxGroups aGroups;
	for(; !pItr.End(); pItr++) {
	    bool res (aGroups.Submit((*pItr), (double)(*viter)));
	    if (res == false) {
		result = false;
		utl_PinSRec prevSRec;
		double prevVal(0);
		aGroups.GetSRecVal((*pItr), prevSRec, prevVal);
		StringS prevPin (prevSRec.GetPinName());
		StringS curPin (pItr->GetPinName());
		StringS prevRsc (prevSRec.GetResourceName());
		StringS curRsc (pItr->GetResourceName());

		EV_String errStr;
		errStr.sprintf("Unable to set the Random Jitter Amplitude. The %s instrument utilizes shared resources ", EV_NS((const char *)(heliosDriver->GetDriverName())));
		errStr.concatSprintf("for controlling jitter enable, jitter amplitude, jitter frequency, and jitter mode. The instrument supports eight ");
		errStr.concatSprintf("unique jitter settings per four TX lanes. The following two pins are in conflict with one another for the Random Jitter Amplitude values:");
		errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %f, while", static_cast<const char *>(prevPin), static_cast<const char *>(prevRsc), prevVal);
		errStr.concatSprintf("\nPin %s, instrument resource %s is requesting %f.", static_cast<const char *>(curPin), static_cast<const char *>(curRsc), (*viter));
		errStr.concatSprintf("\nOnly one value per group is allowed. See the on-line user documentation for additional details regarding the eight groups of four lanes.");
		UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errStr.getString (), *propMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    }
	    if (result == false)
		break;  // break from for loop.
	}
	return result;	
    }

    //--------------------------------------------------------
    void HeliosRandomJitter::Write (const utl_IPinML& pins, const FloatM1D& timeVal) {

	// Check for correct grouping and if not correct return.
	// Did it here instead of in Validate so Validate can correctly check constraints.
	bool result (ValidateGroupJitterAmplitudes (pins, timeVal));
        if (result == false)
	    return;

        utl_IPinML txPins(pins);
        txPins.SetFilter(heliosDriver->GetTxHWType());
        if (txPins.GetFilteredTesterBusResource().empty())
            return;

        Helios::RuntimeManager &mgr(Helios::RuntimeManager::Reference());
        mgr.waitForCommitDataRate(); // call this method before any SV3D register read/write

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        if (timeVal.GetDataConfig() == SV_SCALAR_S) {
            double ampVal(timeVal.GetScalarValue());
            SV3DResourceConverter txLanes(txPins.GetFilteredTesterBusResource());
            for(Helios::TxGroupLaneIter txLaneItr(txLanes); !txLaneItr.atEnd(); ++txLaneItr) {
                const Core::ResourceItem &rItm(txLaneItr.getFirstResourceItem());
                unsigned int hwVal(Helios::RandomConverter(mgr.getDataRate(rItm)).getHwVal(ampVal));

                reg.setResource(*txLaneItr); // TxGroup selected rsrc
                reg.write(HELIOS::SV3D::TX_JT_RAND, hwVal);
                hwc.usDelay() |= mgr.getSV3BusyTag(reg, 0).get();
            }
        }
        else {
            Core::Resource pGrps, myLane, tmpLane;
            utl_IPinMLIter pinIter;
            utl_IRFloatM1DIter ampIter(timeVal, pinIter);
            for (pinIter = txPins.Begin(); !pinIter.End(); ++pinIter) {
                const Core::ResourceItem &laneItm(SV3DResourceConverter(pinIter->GetTesterBusResourceItem()).getFirstResourceItem());
                if (!pGrps.contains(laneItm)) {
                    unsigned int hwVal(Helios::RandomConverter(mgr.getDataRate(laneItm)).getHwVal(*ampIter));
                    myLane = laneItm;
                    Helios::TxGroupLaneIter txLaneItr(myLane);
                    txLaneItr.getGroupRsrc(tmpLane);
                    pGrps |= tmpLane; // Build up group so only written once.

                    reg.setResource(*txLaneItr); // TxGroup selected rsrc
                    reg.write(HELIOS::SV3D::TX_JT_RAND, hwVal);
                    hwc.usDelay() |= mgr.getSV3BusyTag(reg, 0).get();
                }
            }
        }
        SetCache(pins, timeVal);

        // Now send the command to start jitter again.
        mgr.setRandomJitterStart(SV3DResourceConverter(txPins.GetFilteredTesterBusResource()));
    }
}

//-------------------------------------------------------------------------------
void HELIOS_DRIVER::InitializeJitter()
{
    propMgr = GetPropertyManager();

    RegisterProperty(new HeliosJitterAmp (this, GetLaneIndexer()));
    RegisterProperty(new HeliosJitterFreq(this, GetLaneIndexer()));
    RegisterProperty(new HeliosJitterWaveform(GetLaneIndexer()));
    RegisterProperty(new HeliosRandomJitter(this, GetLaneIndexer()));
}
