// ***************************************************************************** 
// D96_digital_flags.cpp
// This is the physical driver for the flags syntax of the DPIN96 digital type. 
// ***************************************************************************** 

#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "D96_digital.h"
#include "UTLDigitalSupport.h"
#include "UTLBurstSupport.h"
#include "CInstrumentManager.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

extern "C" UTL_DRIVER *get_type_d96_digital_driver_instance(); // defined in D96_digital.cpp

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        if ((RD != false) || (WR != false))
        {
            std::cout << "error!! with RD = " << RD << ", WR = " << WR << ", CO = " << CO << std::endl;
        }
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// ***************************************************************************** 
// Properties classes
// ***************************************************************************** 

class D96_FL_GEXEC : public UTL_PROPERTY_STRUCT
{
public:
    D96_FL_GEXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_FL_GEXEC, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Counter, SimulatedValue)
void D96_FL_GEXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_RD_COUNTER_STRUCT* pValue((UTL_RD_COUNTER_STRUCT*)&value);
    UnsignedM& dtValueM = pValue->ValueM;

    try {
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        switch(pValue->Counter)
        {
            case DIGITAL_CYCLE_COUNTER:
            {
                unsigned count = instrMgr->getTotalCycleCount();
                dtValueM = count;
            }
				break;
			case DIGITAL_INHIBIT_CYCLE_COUNTER:
			{
				unsigned count = instrMgr->getInhibitCycleCount();
				dtValueM = count;
			}
                break;
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadCounter(counter): Invalid counter type.",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                break;
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 

class D96_FL_FVAL : public UTL_PROPERTY_STRUCT
{
public:
    D96_FL_FVAL () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_FL_FVAL, 
                        GetUsageFlags(true, true, false, true, false, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
};
// ReadFlag(Flag)
void D96_FL_FVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_FLAG_STRUCT& st = (UTL_FLAG_STRUCT&) value;
    UTL_DT_RD_FLAG_STRUCT& dt_res = st.GetResultStruct(DIGITAL_D96_DRIVER::GetDriver());
    DigitalFlagS Flag = st.GetFlag();
    BoolM& dtValue = dt_res.Value; // Update the dtValue in rest of the code

    int flagNum;
    switch (Flag) {
        case DIGITAL_FLAG_CPU:  flagNum = 4; break;
        case DIGITAL_FLAG_F1:   flagNum = 5; break;
        case DIGITAL_FLAG_F2:   flagNum = 6; break;
        case DIGITAL_FLAG_F3:   flagNum = 7; break;
        case DIGITAL_FLAG_FAIL: flagNum = -1; break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadFlag(Flag): Invalid flag type.");
            return;
    }

    dtValue = false;

    try {
		UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
		const UTL::PinML burstPins = ActBurstSupport.GetPins();

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        csc::SignalID signalID = 0;

        if (flagNum < 0) {

            // get DMD signalID for pins
            utl_IPinML iPins = UTL_GetInternalPinML(burstPins);
			iPins.SetFilter (DIGITAL_D96_DRIVER::GetHwAttrFilter());
			utl_IPinMLIter iPinsIter = iPins.Begin(NO_SITES);
			if (iPinsIter.End())  {
				return; // dtValue == false;
			}
            int hwType = DIGITAL_D96_DRIVER::Get_DD1096_32_HWType();
            signalID = UTL_DMDGetSignalID(iPins, hwType);
        }

        UTL_DMDSites sites(DIGITAL_D96_DRIVER::GetInstrumentPtr());
        for (SITE curSite = sites.begin(); !sites.atEnd(); curSite = sites.next()) {
            int dmdSite = UTL_DMDSites::getDMDSite(curSite);
            if (flagNum >= 0) {
                try {
                if (instrMgr->getSequencerFlagBySite(dmdSite, flagNum))
                    dtValue[curSite] = true;
            }
                catch (CSCErrorException &e) {
                    // Per SPR150025 - Get here if trying to get flag value for 16M board
                    // Don't generate error messages and fill return with UTL_VOID
                    dtValue[curSite] = UTL_VOID;
                }
            }
            else {
                // if match timeout occurred or pin fails occurred, return true
                if (instrMgr->getMatchTimeOutStatusBySite(dmdSite) || instrMgr->getFailStatusBySite(signalID, dmdSite))
                    dtValue[curSite] = true;
            }
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// SetFlag(Flag, Value)
void D96_FL_FVAL::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_FLAG_STRUCT& st = (UTL_FLAG_STRUCT &) value;
    UTL_DT_RD_FLAG_STRUCT& dt_res = st.GetResultStruct(DIGITAL_D96_DRIVER::GetDriver());
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    UTLDigitalSliceIter slice_iter(ActBurstSupport);
    for (slice_iter.Begin(DIGITAL_D96_DRIVER::GetHwAttrFilter()); !slice_iter.End(); ++slice_iter) {
        // If we update D96 for MTD, this is where the handling will go
        DigitalFlagS Flag = st.GetFlag();
        BoolM dtData = st.GetData();
    
        int flagNum = -1;
        switch (Flag) {
            case DIGITAL_FLAG_CPU:  flagNum = 4; break;
            case DIGITAL_FLAG_F1:   flagNum = 5; break;
            case DIGITAL_FLAG_F2:   flagNum = 6; break;
            case DIGITAL_FLAG_F3:   flagNum = 7; break;
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "WriteFlag(Flag): Invalid flag type.");
                break;
        }

        try {
            CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
            instrMgr->setSequencerFlag(flagNum, dtData[*(ActiveSites.Begin())]);

            // Add the instrument tag to the context
            // get pins of my instrument type
            LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
            LTXC::Core::Register &reg(hwc.getRegister());
            const PinML pins = ActBurstSupport.GetPins(*slice_iter);
            if (pins.GetNumPins() < 1)
                continue;
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter( DIGITAL_D96_DRIVER::GetHwAttrFilter() );
            const LTXC::Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
            for ( LTXC::Core::SegmentRsrcIter segItr( groupRsrc ); !segItr.atEnd(); ++segItr ) {
                reg.setRegisterBus(segItr.getRegisterBus());
                hwc.usDelay() |= reg.getTag(0).get(); // Tag our write to the context.
            }
        }
        catch (CSCErrorException &e) {
            e.setWhere(__FILE__,__LINE__);
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        catch (CSCException &e) {
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        catch (std::exception &e) {
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }
}
// ***************************************************************************** 

class D96_FL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    D96_FL_EXEC () : UTL_PROPERTY_STRUCT_PINML(
                        DIGITAL_PR_DT_FL_EXEC, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value);
};

// ReadFlag (Pins, Flag)
void D96_FL_EXEC::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    std::vector<csc::UINT32> failCounts;
    DigitalFlagS Flag = pValue->Flag;

    switch (Flag) {
        case DIGITAL_FLAG_FAIL:
            break;
        default:
            const char* typeName(UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName (UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32)));
            std::ostringstream msg;
            msg << typeName << ": ReadFlag(Pins, Flag): Invalid flag type. The supported flag = DIGITAL_FLAG_FAIL";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
            return;
    }

    try {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);
            int pin = 0;
            for (utl_IPinMLIter piter = iPins.Begin(*siteItr); !piter.End(); piter++, pin++) {
                csc::SignalID sigID = UTL_DMDGetSignalID(*piter);
                instrMgr->getPinFailCntBySite(sigID, dmdSite, failCounts);
                pValue->ValueBoolM1D[*siteItr][pin] = (failCounts[0] != 0); // failCounts will contain value for one pin, one site
            }
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// *****************************************************************************

class D96_FL_WVAL : public UTL_PROPERTY_STRUCT
{
public:
    D96_FL_WVAL () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_FL_WVAL, 
                        GetUsageFlags(true, false, false, true, false, false, false))
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

// WaitForFlag(Flag, Value)
void D96_FL_WVAL::Read(UTL_GENERIC_STRUCT & value)
{
    // Step 1: Type cast the input struct to actual type
    UTL_WAIT_FLAG_STRUCT& dt_st = (UTL_WAIT_FLAG_STRUCT&) value;
    DigitalFlagS Flag = dt_st.GetFlag();
    const LTXC::Cosmos::CpuTickTime &startTime = dt_st.GetStartTime();
    UTL_DT_WAIT_FLAG_STRUCT& dt_res = dt_st.GetResultStruct(get_type_d96_digital_driver_instance());
    BoolM& dtValue = dt_res.Result; 
    const BoolM& dtData = dt_st.GetFlagData();

    BoolM siteWaiting_temp;
    FloatS Timeout;
    pMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);

    int flagNum;
    switch (Flag) {
        case DIGITAL_FLAG_CPU:  flagNum = 4; break;
        case DIGITAL_FLAG_F1:   flagNum = 5; break;
        case DIGITAL_FLAG_F2:   flagNum = 6; break;
        case DIGITAL_FLAG_F3:   flagNum = 7; break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "WaitForFlag(Flag, Value): Invalid flag type.");
            return;
    }

    dtValue = true;
    try {
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        while (true) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);
                if (dtValue[*siteItr]) {
                    if (instrMgr->getSequencerFlagBySite(dmdSite, flagNum) == dtData[*siteItr])
                        dtValue[*siteItr] = false;
                }
            }
            if(UTL_PROPERTY_MANAGER::GetSimulation () == true) {
                dtValue = false;
                return;
            }
            if (dtValue == false)
                return;

            double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
            if (elapsedTime >= Timeout)
                // timeout occurred - exit leaving return value 'true' for all sites still waiting
                return;

            UTL_DRIVER::CheckForReset();
            usleep(1); // 1 us
        }
    }
    catch (CSCErrorException &e) {
        // error - get here if trying to get flags from 16M board
        // Per SPR150025 - fill result with false and generate warning error
        e.setWhere(__FILE__,__LINE__);
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (std::exception &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

// *****************************************************************************

class D96_FL_PCNTR : public UTL_PROPERTY_STRUCT_PINML
{
public:
    D96_FL_PCNTR () : UTL_PROPERTY_STRUCT_PINML(
                        DIGITAL_PR_DT_FL_PCNTR, 
                        GetUsageFlags(true, false, false, true, false, false, false) )
    {
    }

    void Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value);
};

// ReadCounter (Pins, Counter, SimulatedValue) 
void D96_FL_PCNTR::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalCounterS Counter = pValue->Counter;

    int hwType;
    try {
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        switch(Counter)
        {
            case DIGITAL_CYCLE_COUNTER:
            {
                unsigned count = instrMgr->getTotalCycleCount();
                utl_IPinMLIter piter;
                utl_IRWUnsignedM1DIter diter(pValue->ValueM1D, piter);
                for (piter = iPins.Begin(); !piter.End(); piter++) 
                    (*diter) = count;
            }
                break;
            case DIGITAL_FAIL_COUNTER:
            {
                std::vector<csc::UINT32> failCounts;
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);
                    for (utl_IPinMLIter piter = iPins.Begin(*siteItr); !piter.End(); piter++) {
                        csc::SignalID sigID = UTL_DMDGetSignalID(*piter);
                        instrMgr->getPinFailCntBySite(sigID, dmdSite, failCounts);
                        pValue->ValueM1D[*siteItr][(*piter).GetPinIndex()] = failCounts[0];
                    }
                }
            }
                break;
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadCounter(pins, counter): Invalid counter type",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__ );
                break;
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 

void DIGITAL_D96_DRIVER::InitializeFlags()
{
    pMan = GetPropertyManager();

    RegisterProperty (new D96_FL_GEXEC ());
    RegisterProperty (new D96_FL_FVAL ());
    RegisterProperty (new D96_FL_EXEC ());
    RegisterProperty (new D96_FL_WVAL ());
    RegisterProperty (new D96_FL_PCNTR ());
}
