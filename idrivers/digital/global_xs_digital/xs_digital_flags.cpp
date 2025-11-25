// ***************************************************************************** 
// xs_digital_flags.cpp
// This is the Global driver for the flags syntax of the xs digital. 
// ***************************************************************************** 
#define TPA 1
#include <reg_arrays.h>
#undef TPA
#include <FX1_tester_specific.hxx>
#include "xs_digital.h"
#include <dev/UTLDigitalSupport.h>
#include <tester_config.h>
#include "XS_ResourceAllocator.h"
#include "XS_Utilities.h"
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ***************************************************************************** 
// general service
static BoolM ReadFlag(DigitalFlagS Flag)
{
    int sof; 
    BoolM value(-1);
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    if (ActBurstSupport.HasHardwareMultisite()) {
        int nsites;
        const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        for (int ii = 0; ii < nsites; ii++) {
            XS::SiteSegContext scxt(sites[ii]);
            evRead(IGTSMD, sof);
            switch(Flag) {
                case DIGITAL_FLAG_F1:
                    sof &= 0x1;                                 
                break;
                case DIGITAL_FLAG_F2:
                    sof &= 0x4;                                 
                break;
                case DIGITAL_FLAG_F3:
                    sof &= 0x10;                                 
                break;
                case DIGITAL_FLAG_CPU:
                    sof &= 0x100;                                 
                break;
                default:
                break;
            }
            value[sites[ii]] = (sof ? true : false);                               
        }
    }
    else {
        evRead(IGTSMD, sof);
        switch(Flag) {
            case DIGITAL_FLAG_F1:
                sof &= 0x1;                                 
            break;
            case DIGITAL_FLAG_F2:
                sof &= 0x4;                                 
            break;
            case DIGITAL_FLAG_F3:
                sof &= 0x10;                                 
            break;
            case DIGITAL_FLAG_CPU:
                sof &= 0x100;                                 
            break;
            default:
            break;
        }
        value = (sof ? true : false);                               
    }
    return value;
}

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool NI, bool RND)
{
    int ret = (UTL_PROPERTY_WITHOUT_GLOBAL_SS);
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

static bool ValidateFlag(const DigitalFlagS &value, bool includeFAIL, const char* functionName)
{
    switch ( value )  {
        case  DIGITAL_FLAG_F1:
        case DIGITAL_FLAG_F2:
        case DIGITAL_FLAG_F3:
        case DIGITAL_FLAG_CPU:
                return true;
        case DIGITAL_FLAG_FAIL:
                if (includeFAIL) return true;
        default:
               std::ostringstream msg;
               msg << functionName << ": Invalid flag. The supported flags are: DIGITAL_FLAG_F1/2/3, DIGITAL_FLAG_CPU";
               if (includeFAIL) 
                   msg << ", DIGITAL_FLAG_FAIL";
               UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(),
                                NO_SITES,
                                value,
                                __FILE__,
                                __LINE__);
                return false;
    }
}

// ***************************************************************************** 
// Properties classes

// *****************************************************************************

class XS_FL_FVAL : public UTL_PROPERTY_STRUCT
{
public:
    XS_FL_FVAL () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_FVAL, 
                        GetUsageFlags(true, true, false, true, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
};

// ReadFlag(DIGITAL_FLAG_F1)
void XS_FL_FVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalFlagS Flag = pValue->Flag;

    if ( !ValidateFlag(Flag, true, "ReadFlag(flag, value)") )
        return;

    if ( Flag == DIGITAL_FLAG_FAIL ) {

        pValue->ValueBoolM = false;

        UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
        PinML Pins(ActBurstSupport.GetPins());
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter piter;
        SiteIter siter;
        std::vector<unsigned int> reg_vals(PINS_PER_TPA/PINS_PER_CPM, -1);
        for (siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            for (piter = iPins.Begin(*siter); !piter.End(); ++piter) {
                int instance = (*piter).GetInstance();
                int bd = instance / PINS_PER_CPM;
                int chan = instance & (PINS_PER_CPM - 1);
                if (reg_vals[bd] == -1)
                    reg_vals[bd] = evReg.Read(FAFPIN, instance);
                if(reg_vals[bd] & (1 << chan)) {
                    pValue->ValueBoolM[*siter] = true;
                    break;
                }
            }
        }
        return;
    }

    pValue->ValueBoolM = ReadFlag(Flag);
}

static void xs_set_flag(const DigitalFlagS &flag, bool value, SITE site = NO_SITES)
{
    switch(flag) {
        case DIGITAL_FLAG_F1:
            evWrite(IGTSMD, value ? 0x3 : 0x2);
            break;
        case DIGITAL_FLAG_F2:
            evWrite(IGTSMD, value ? 0xC : 0x8);
            break;
        case DIGITAL_FLAG_F3:
                evWrite(IGTSMD, value ? 0x30 : 0x20);
            break;
        case DIGITAL_FLAG_CPU:
        {
            if(value == true) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SetFlag(Flag, Value): Illegal to set DIGITAL_FLAG_CPU to true.", site, UTL_VOID, __FILE__, __LINE__);
                return;
            }
            evWrite(IGTSMD, 0x200);
        }
        break;
        default:
        break;
    }
}

// SetFlag(DIGITAL_FLAG_F1, false)
void XS_FL_FVAL::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalFlagS Flag = pValue->Flag;

    if (!ValidateFlag(Flag, false, "SetFlag(flag, value)"))
        return;

    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    if (ActBurstSupport.HasHardwareMultisite()) {
        if (pValue -> DataBoolM.GetDataConfig() == SV_SCALAR_S) {
            XS::SiteSegContext scxt(UTL::ACTIVE_SITES);
            xs_set_flag(Flag, pValue -> DataBoolM.GetScalarValue());
        }
        else {			// per site flag values
            int nsites;
            const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
            for (int ii = 0; ii < nsites; ii++) {
                XS::SiteSegContext scxt(sites[ii]);
                xs_set_flag(Flag, pValue -> DataBoolM[sites[ii]], sites[ii]);
            }
        }
    }
    else {
        if (pValue->DataBoolM != true && pValue->DataBoolM != false) { // catches mixed values across sites
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SetFlag(Flag, Value): Illegal to have different values per site.");
            return;
        }
        SiteIter si1 = ActiveSites.Begin(); // only have to do 1 site as registers are global
        xs_set_flag(Flag, pValue -> DataBoolM[*si1]);
    }
}

// ***************************************************************************** 

class XS_FL_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    XS_FL_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_EXEC, 
                        GetUsageFlags(true, false, false, true, false, false))
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
    
};

// ReadFlag (const PinML& Pins, const DigitalFlagS& Flag)
// only support per pin fail flag.
void XS_FL_EXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalFlagS Flag = pValue->Flag;

    pValue->ValueBoolM1D = false;;
    
    if ( Flag != DIGITAL_FLAG_FAIL ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadFlag(pins, flag): Invalid flag. The supported flag: DIGITAL_FLAG_FAIL",
                                NO_SITES,
                                Flag,
                                __FILE__,
                                __LINE__ );   
        return;
    }

    utl_IPinML iPins = UTL_GetInternalPinML(pValue->Pins);
    utl_IPinMLIter piter;
    utl_IRWBoolM1DIter viter (pValue->ValueBoolM1D, piter);

    std::vector<unsigned int> reg_vals(PINS_PER_TPA/PINS_PER_CPM, -1);
    for (piter = iPins.Begin() ; !piter.End() ; piter++) {
        int instance = (*piter).GetInstance();
        int bd = instance / PINS_PER_CPM;
        int chan = instance & (PINS_PER_CPM - 1);
        if (reg_vals[bd] == -1)
            reg_vals[bd] = evReg.Read(FAFPIN, instance);
        *viter = ( reg_vals[bd] & (1 << chan) ) ? true: false ;
    }
}

// *****************************************************************************

class XS_FL_WVAL : public UTL_PROPERTY_STRUCT
{
public:
    XS_FL_WVAL () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_WVAL, 
                        GetUsageFlags(true, false, false, true, false, false))
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
 
};

// WaitForFlag(DIGITAL_FLAG_F1, true)
void XS_FL_WVAL::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalFlagS Flag = pValue->Flag;
    pValue->ValueBoolM = false;

    if (!ValidateFlag(Flag, false, "WaitForFlag(flag, value)"))
        return;

    BoolM Fvalue(-1);

    FloatS Timeout;
    pMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);

    double start = ev_GetTime();
    double diff = 0.0;
    do
    {
        Fvalue = ReadFlag(Flag);   //  165us    
	if ( Fvalue == pValue->DataBoolM ) break;  // DAtaBoolM contains Fstate
	UTL_DRIVER::CheckForReset();
        diff = ev_GetTime() - start;
    }while(diff < Timeout);

    if(diff < Timeout)
        pValue->ValueBoolM = false;
    else 
        pValue->ValueBoolM = true;
}

// *****************************************************************************

class XS_FL_PCNTR : public UTL_PROPERTY_STRUCT
{
public:
    XS_FL_PCNTR () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_PCNTR, 
                        GetUsageFlags(true, false, false, true, false, false) )
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
 
};

// DIGITAL.ReadCounter (Pins, Counter, SimulatedValue) 
// support per pin fail counter.
extern void xs_ReadFailCounters(const utl_IPinML &pins, UnsignedM1D &value);   // defined in /vobs/idrivers/support_lib/xs_digital/burst_support/XS_ExecSupport.cpp
void XS_FL_PCNTR::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalCounterS Counter = pValue->Counter;

    switch(Counter)
    {
        case DIGITAL_FAIL_COUNTER:
        {
            utl_IPinML iPins = UTL_GetInternalPinML(pValue->Pins);
            xs_ReadFailCounters(iPins, pValue->ValueM1D);
        }
        break;
        default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadCounter(pins, counter): Invalid counter. The supported counter: DIGITAL_FAIL_COUNTER",
                                NO_SITES,
                                Counter,
                                __FILE__,
                                __LINE__ );

        break;
    }

}

// ***************************************************************************** 
// Properties classes
 

// ***************************************************************************** 

class XS_FL_GEXEC : public UTL_PROPERTY_STRUCT
{
public:
    XS_FL_GEXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_FL_GEXEC, 
                        GetUsageFlags(true, false, false, true, false, false))
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
 
};

static unsigned int xs_GetCounterVal(const DigitalCounterS &Counter, const XS_ExecutionMode &execmd)
{
    int val = 0, val1;
    switch(Counter) {
        case DIGITAL_COUNTER_CA:
            evRead(IGCNT1, val);
            break;
        case DIGITAL_COUNTER_CB:
            evRead(IGCNT2, val);
            break;
        case DIGITAL_COUNTER_CC:
            evRead(IGCNT3, val);
            break;
        case DIGITAL_COUNTER_CD:
            evRead(IGCNT4, val);
            break;        
        case DIGITAL_CYCLE_COUNTER:
            evRead(TSTCB, val);
	    if (execmd == XS_Execute_evX2 || execmd == XS_ExecuteDVM)
	      val *= 2;
            break;
        case DIGITAL_INHIBIT_CYCLE_COUNTER:
            evRead(TSTCA, val1);
            evRead(TSTCB, val);
            val = val1 - val; // inhibit counter = total - total(without inhibit)
	    if (execmd == XS_Execute_evX2 || execmd == XS_ExecuteDVM)
	      val *= 2;

            break;
        default:
            char msg[128];
            sprintf(msg, "Invalid counter. The supported counters: DIGITAL_COUNTER_CA/CB/CC/CD, DIGITAL_CYCLE_COUNTER, DIGITAL_INHIBIT_CYCLE_COUNTER");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg, NO_SITES, Counter, __FILE__, __LINE__);
            break;
    }
    return val;
}

// ReadCounter (Counter, SimulatedValue)
void XS_FL_GEXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DigitalFlagStruct* pValue((UTL_DigitalFlagStruct*) &value);
    DigitalCounterS Counter = pValue->Counter;
    
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    UTLDigitalSlice ref_slice = ActBurstSupport.GetReferenceSlice();
    XS_ExecutionMode execmd = (ref_slice.GetDataRatio() == 2) ? XS_Execute_evX2 : XS_ExecuteNormal;

    if (ActBurstSupport.HasHardwareMultisite()) {
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
            XS::SliceSegContext scxt(ref_slice, *si1);
            unsigned int val = xs_GetCounterVal(Counter, execmd);
            pValue -> ValueM[(*si1)] = val;
        }
    }
    else {
        XS::SliceSegContext scxt(ref_slice);
        unsigned int val = xs_GetCounterVal(Counter, execmd);
        for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) 
            pValue -> ValueM[(*si1)] = val;
    }
}

// *****************************************************************************

void XS_DIGITAL_DRIVER::InitializeFlags()
{
    pMan = GetPropertyManager();

    RegisterProperty (new XS_FL_FVAL ());
    RegisterProperty (new XS_FL_EXEC ());
    RegisterProperty (new XS_FL_WVAL ());
    RegisterProperty (new XS_FL_PCNTR ());
    RegisterProperty (new XS_FL_GEXEC ());
}
