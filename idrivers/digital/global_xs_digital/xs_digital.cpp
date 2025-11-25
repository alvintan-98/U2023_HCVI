/////////////////////////////////////////////////////////////////////////////////
// xs_digital.cpp
// This is the global physical driver for the X series digital. It handles all 
// global digital properties.
/////////////////////////////////////////////////////////////////////////////////
#include "SystemInit.h" // to parse FAC inventory data
#include "InitTester.h" // to parse FAC inventory data
#include "FX1/Tmbdfx.h" // to parse FAC inventory data


#include "XS_WFCompiler.h"
#include "xs_digital.h"
#include "XS_Utilities.h"
#include <GlobalAllocator.hxx>
#include <FX1_tester_specific.hxx>
#include <dev/UTLDigitalSupport.h>
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"   // for TesterBusIf
#include "tpa_stage3.h"
#include "HWT_Support.hxx"
#include "include/PinAttr.hxx"
#include "include/UTL_CommonPWT.h"

#ifndef XS_BURST_LOADER_H
#include <XS_BurstLoader.h>
#endif

#ifndef UTL_SYSTEM__SUPPORT_H
#endif

#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#ifndef XS_SYSTEM_SUPPORT_H
#include <XS_SystemSupport.h>
#endif



#define XS_MAX_MARKER_VALUE     5.11998046875e-6

static XS_DIGITAL_DRIVER *XSDigitalDriver = NULL;
static UTL_PROPERTY_MANAGER *pMan = NULL;
static unsigned int UTL_NULL_ID = UTLBaseWrapper::InvalidID;

static	bool	fx1IsAvailable = false;
static	bool	fx2IsAvailable = false;
static	bool	fxhsIsAvailable = false;
static	bool	fxhvIsAvailable = false;

int XS_DIGITAL_DRIVER::HWTypeFX1  = 0;
int XS_DIGITAL_DRIVER::HWTypeFXHV = 0;
int XS_DIGITAL_DRIVER::HWTypeFX2  = 0;
int XS_DIGITAL_DRIVER::HWTypeFXHS = 0;
int XS_DIGITAL_DRIVER::HWTypeTMBDFX = 0;

namespace {
  char const UTL_XS_HWTYPE_TMBDFX[] = "TMBDFX";
  char const IU_NAME_TMBDFX[] = "fx1_tmbd";
}

// XS_DIGITAL_DRIVER class
XS_DIGITAL_DRIVER::XS_DIGITAL_DRIVER()  
    : UTL_DRIVER(XS_NAME, XS_GENERIC_NAME, XS_VERSION, UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
{   
    // Register all supported hardware types:
    HWTypeFX1  = RegisterHardwareType("FX1");
    HWTypeFXHV = RegisterHardwareType("FXHV");
    HWTypeFX2  = RegisterHardwareType("FX2");
    HWTypeFXHS = RegisterHardwareType("FXHS");

    //SPR 164676 Add TMBDFX pseudo pin
    if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
	HWTypeTMBDFX = RegisterHardwareType(UTL_XS_HWTYPE_TMBDFX);
	UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_DESCRIPTOR(UTL_XS_HWTYPE_TMBDFX, 1, 1, 1, EVc_AnalogPin, UTL::PINTYPE_RESOURCE_PIN);
	rsrc->SetPrefix( "TMBDFX" );

	UTL_RESOURCE_BOARD_INFO	boardInfo;
	boardInfo.HardwareType 	= HWTypeTMBDFX;
	boardInfo.BoardName	= IU_NAME_TMBDFX;
	boardInfo.PartNumber	= "974-1010";   //TMBD1
	boardInfo.Revision	= "";
	boardInfo.MinVariation	= 0;
	boardInfo.MaxVariation	= 255;
	rsrc->AddHardwareType( HWTypeTMBDFX, boardInfo );

	RegisterResource(rsrc);
    }
}

XS_DIGITAL_DRIVER::~XS_DIGITAL_DRIVER()  
{
}

// ***************************************************************************** 
utl_HWAttr &XS_DIGITAL_DRIVER::GetHwAttrFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        DigitalFilter.Add(HWTypeFX1);
        DigitalFilter.Add(HWTypeFXHV);
        DigitalFilter.Add(HWTypeFX2);
        DigitalFilter.Add(HWTypeFXHS);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

// ***************************************************************************** 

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

// Defined in $ms/rtts/oint/car_dispatch.cxx
extern int32 execute_car_function (int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range);

// ***************************************************************************** 

class XS_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    XS_MCL_EXEC ();
    virtual ~XS_MCL_EXEC ();
    void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

XS_MCL_EXEC::
XS_MCL_EXEC () : 
    UTL_PROPERTY_STRUCT_PINML (UTL::DIGITAL_PR_MCL_TIMING,
			       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | 
							   UTL_PROPERTY_WITHOUT_READ | 
							   UTL_PROPERTY_WITHOUT_GLOBAL_SS | 
							   UTL_PROPERTY_WITHOUT_CACHE ))
{
}

XS_MCL_EXEC::
~XS_MCL_EXEC ()
{
}



static unsigned int XS_CurrentFlags = 0;
static unsigned int XS_CurrentSegments = UTL_NULL_ID;

struct XS_AttrFilterSet {
    evTestChAttr ChAttr;
    evTestChAttrFilterMode Mode;
};

struct XS_AttrFilterGroup {
    int Num;
    XS_AttrFilterSet Attr1;
    XS_AttrFilterSet Attr2;
};

static struct XS_AttrFilterGroup XS_PinFilters[] = {
    { 0, { evTestChAttr::InvalidTestChAttr, evAttrFilterInvalid } },										// 0
    { 1, { evTestChAttr(evAttr_PECFX, evAttr_PECHV), evAttrFilterMatchesAny } },								// XS_TSF_PatGen1
    { 2, { evTestChAttr(evAttr_PECHS, evAttr_PECHD), evAttrFilterMatchesAny }, { evTestChAttr(evAttr_MD32CH), evAttrFilterMatchesNone } },	// XS_TSF_PatGen2_4CM
    { 1, { evTestChAttr(evAttr_MD32CH), evAttrFilterMatchesAny } },										// XS_TSF_PatGen2_8CM
    { 1, { evTestChAttr(evAttr_MD32CH), evAttrFilterMatchesNone } }										// XS_TSF_PatGen1_2_4CM
};

void ModifyPinFilter(unsigned int flags)
{
    int reset_mode = XS_CurrentFlags;
    if ((reset_mode > 0) && (reset_mode < sizeof(XS_PinFilters)/sizeof(XS_PinFilters[0]))) {
	if (XS_PinFilters[reset_mode].Num == 1) 
	    evTestChAttrFilter::ForceResetTestChAttrFilter(XS_PinFilters[reset_mode].Attr1.ChAttr, XS_PinFilters[reset_mode].Attr1.Mode);
	else if (XS_PinFilters[reset_mode].Num == 2)
	    evTestChAttrFilter::ForceResetTestChAttrFilter(XS_PinFilters[reset_mode].Attr1.ChAttr, XS_PinFilters[reset_mode].Attr1.Mode, 
							XS_PinFilters[reset_mode].Attr2.ChAttr, XS_PinFilters[reset_mode].Attr2.Mode);
    }
    XS_CurrentFlags = flags;
    int set_mode = flags;
    if ((set_mode > 0) && (set_mode < sizeof(XS_PinFilters)/sizeof(XS_PinFilters[0]))) {
	if (XS_PinFilters[set_mode].Num == 1) 
	    evTestChAttrFilter::ForceSetTestChAttrFilter(XS_PinFilters[set_mode].Attr1.ChAttr, XS_PinFilters[set_mode].Attr1.Mode);
	else if (XS_PinFilters[set_mode].Num == 2)
	    evTestChAttrFilter::ForceSetTestChAttrFilter(XS_PinFilters[set_mode].Attr1.ChAttr, XS_PinFilters[set_mode].Attr1.Mode, 
							XS_PinFilters[set_mode].Attr2.ChAttr, XS_PinFilters[set_mode].Attr2.Mode);
    }
}

inline void ProcessPinFilter(unsigned int flags)
{
    if (flags != XS_CurrentFlags)
	ModifyPinFilter(flags);
}

static void XS_ParamCheck (reg_names reg, const utl_IPinML &pins, double fval, const UTL_GENERIC_STRUCT &value, int emr_flags)
{
    
    float max_limit = reg_limits[reg].max_limit;
    bool param_check = true;
    if (emr_flags & EVr_TIMESET_RANGE_NON_EMR_BIT) {
	// rdbu contains the emr marker limit (of ~20ms); hence the local check here for non-emr values
	if (fval > XS_MAX_MARKER_VALUE) {
	    param_check = false;
	}
	max_limit = XS_MAX_MARKER_VALUE;
    }
	    
    ev_param_union_t temp_value;
    memset (&temp_value, 0, sizeof (ev_param_union_t));
    temp_value.fv = (float) fval;

    if (reg_limits[reg].sp_limits (temp_value, (reg_names *) (&reg), pins.GetPgid ()) != EVe_NO_ERROR) {
	param_check = false;
    }

    if (param_check == false) {

	char err_buff[65536];
	sprintf (err_buff, "A hardware constraint violation error was detected within PatternSetup %s. Register name \"%s\" minimum constraint value is %ss, maximum constraint value is %ss\n", 
		 (const char *)RunTime.GetActivePatternSetup().GetName(),
		 reg_limits[reg].name,
		 feng (reg_limits[reg].min_limit),
		 feng (max_limit));

	PinML pinml = UTL_VOID;
	int num_pins = pins.GetNumPins();
	if (num_pins > 0) {
	    int pgid = pins.GetPgid ();
	    pinml = UTL_GetPinMLFromPgid (pgid);
	}

	UTLMCLCallbackDataStruct &mcl_struct = (UTLMCLCallbackDataStruct &) value;
	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, err_buff, pinml, NO_SITES, mcl_struct.Value, __FILE__, __LINE__);
    }
}

static void XS_CheckNonScalar (reg_names reg, const UTL_GENERIC_STRUCT &value)
{
    // This routine validates that the following registers are not called with per-site values
    if ((reg == TSPERIOD) || (reg == TSPERIOD_SVM)) {
	char err_buff[65536];
	sprintf (err_buff, "Attempting to write different period values across sites for PatternSetup %s. Different period values per site is not supported.\n",
		 (const char *)RunTime.GetActivePatternSetup().GetName());
	UTLMCLCallbackDataStruct &mcl_struct = (UTLMCLCallbackDataStruct &) value;
	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, err_buff, NO_SITES, mcl_struct.Value, __FILE__, __LINE__);
    }
}


void XS_MCL_EXEC::
Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mcl_struct = (UTLMCLCallbackDataStruct &) value;
    if (mcl_struct.Id == SWABORTPAT) {					// called at start of MCL
  	XS_SystemSupport::StartOfFlowNode(); 
        if (XS_CurrentSegments != UTL_NULL_ID) {
            XS::ResAllocatorManager::instance() -> EnableSegmentId(XS_CurrentSegments, false);
            XS_CurrentSegments = UTL_NULL_ID;
        }
    }
    unsigned int segment_id = mcl_struct.Flags & ~BIT_31;		// remove end bit
    if (segment_id != XS_CurrentSegments) {
        XS::ResAllocatorManager *RAM = XS::ResAllocatorManager::instance();
        if (XS_CurrentSegments != UTL_NULL_ID) {
            RAM -> EnableSegmentId(XS_CurrentSegments, false);
            XS_CurrentSegments = UTL_NULL_ID;
        }
        if (RAM -> EnableSegmentId(segment_id, true))
            XS_CurrentSegments = segment_id;
    }
    int emr_flags = mcl_struct.Modifier & EVr_TIMESET_RANGE_EMR_MASK;
    int range;
    if (mcl_struct.Id == PSTT)
        range = mcl_struct.Modifier & (~XS::TSF_MASK & ~EVr_TIMESET_RANGE_EMR_MASK);
    else
        range = mcl_struct.Modifier & (~XS::TSF_MASK & ~BIT_31 & ~EVr_TIMESET_RANGE_EMR_MASK);
    ProcessPinFilter((mcl_struct.Modifier & XS::TSF_MASK) >> 20);
    if (mcl_struct.Value.GetDataConfig () == SV_SCALAR_S) {
	double fval =  mcl_struct.Value.GetScalarValue ();
	XS_ParamCheck ((reg_names)mcl_struct.Id, pins, fval, value, emr_flags);
	int pgid = pins.GetPgid ();
	XS_VerifyPinGroup (pgid);
	execute_car_function (mcl_struct.Id, pgid, fval, fval, range);
    }
    else {
	XS_CheckNonScalar ((reg_names)mcl_struct.Id, value);
	Sites saved_sites = ActiveSites;
	for (SiteIter iter = ActiveSites.Begin (); !iter.End (); ++iter) {
	    RunTime.SetActiveSites (*iter);
	    double fval =  mcl_struct.Value[*iter];
	    XS_ParamCheck ((reg_names)mcl_struct.Id, pins, fval, value, emr_flags);
	    int pgid = pins.GetPgid ();
	    XS_VerifyPinGroup (pgid);
	    execute_car_function (mcl_struct.Id, pgid, fval, fval, range);
	}
	RunTime.SetActiveSites (saved_sites);
    }
    if (mcl_struct.Flags & BIT_31) {			// BIT 31 indicates reset
	ProcessPinFilter(0);
        if (XS_CurrentSegments != UTL_NULL_ID) {
            XS::ResAllocatorManager::instance() -> EnableSegmentId(XS_CurrentSegments, false);
            XS_CurrentSegments = UTL_NULL_ID;
        }
    }
}

// ***************************************************************************** 

// Pattern Task property; 

class XS_PATTERN_TASK : public UTL_PROPERTY_STRUCT
{
public:
    XS_PATTERN_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_PATTERN_TASK, GetUsageFlags(false, true, false, true, false, true, false)) {}
    void Write(const UTL_GENERIC_STRUCT& value);
};

void XS_PATTERN_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PATTERN_TASK_STRUCT& st = (UTL_PATTERN_TASK_STRUCT &) value;
    st.Result = false;

    XS_Pattern* pat = XS_PatternManager::Instance()->GetPattern(st.Id);
    if ( pat == NULL && 
         (st.Task == UTL_LoadPattern ||
          st.Task == UTL_RemapPattern ||
          st.Task == UTL_DebugDumpPattern ||
          st.Task == UTL_SetupPatternTranslation ||
          st.Task == UTL_TranslatePattern ||
          st.Task == UTL_VerifyPattern)) { 
        st.Result = false;
        return;
    }

    switch (st.Task) {
    case UTL_LoadPattern: 
	st.Result = pat->Load(UTL::LOADED_SITES, true);
        break;

    case UTL_RemapPattern:
	pat->RemapPattern();
        st.Result = true;
	break;

    case UTL_DebugDumpPattern:
        pat->DebugDump(stdout, st.Data);
        st.Result = true;
	break;

    case UTL_SetupPatternTranslation:
        st.Result = pat->SetupPatternTranslation();
        break;

    case UTL_TranslatePattern:
        st.Result = pat->Translate();
        break;

    case UTL_VerifyPattern:
        pat->VerifyPattern(0);
        st.Result = true;
        break;

    case UTL_DestructPattern:
        XS_PatternManager::Instance()->DeletePattern(st.Id);
        st.Result = true;
        break;

    case UTL_DestructPatternLV:
        XS_PatternLVManager::Instance()->DeletePatternLV(st.Id);
        st.Result = true;
        break;

    case UTL_CheckVecLicense:
	{
	    st.Result = true;
	}
	break;

    default:
        st.Result = false;
        break;
    }
}

// ***************************************************************************** 
// Pattern SyncRef Mapping Task property;

class XS_SYNCREF_MAPPING_TASK : public UTL_PROPERTY_STRUCT
{
public:
    XS_SYNCREF_MAPPING_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_MAP_SYNCREFS_TASK,
                        GetUsageFlags(false, true, false, true, false, true, false)
                        )
    {
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void XS_SYNCREF_MAPPING_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_SYNCREF_MAP_TASK_STRUCT& st = (UTL_PAT_SYNCREF_MAP_TASK_STRUCT &) value;

    XS_Pattern* pat = XS_PatternManager::Instance()->GetPattern(st.PatId);
    if (pat != NULL) pat->NotifySyncRefMapping(st.SyncRefId, st.Triggers);
}



// ***************************************************************************** 
// WaveformCompiler Property Task

class XS_WFCOMPILER_TASK : public UTL_PROPERTY_STRUCT
{
public:
    XS_WFCOMPILER_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_WFCOMPILER_TASK, GetUsageFlags(false, true, false, true, false, true, false))
    {
    }       
    void Write(const UTL_GENERIC_STRUCT& value);
};

void XS_WFCOMPILER_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
	UTLWaveformCompileEventStruct &wfcomp_struct = (UTLWaveformCompileEventStruct &)value;
	UTLWFCompilerSupport WFComp(wfcomp_struct.PatSetupId);
	if (WFComp.Valid()) {			// this should be replaced with calls into XS_WFCompiler
		XS::WFCompilerManager *wfc_man = XS::WFCompilerManager::instance();
		if (wfc_man != NULL)
			wfc_man -> ProcessEvent(wfcomp_struct.PatSetupId, UTL_WFC_EXEC_EVENTS(wfcomp_struct.Event), wfcomp_struct.Data1, wfcomp_struct.Data2);
    }
}

// ***************************************************************************** 

class XS_SS_TASK : public UTL_PROPERTY_STRUCT
{
private:
    std::map<int,int> globalToLocalStoredStateIdMap; // mapping from the global stored state id (from the generic layer) to
                                                     // the locally allocated stored state id.
public:                                              // the locally allocated stored state id.
    XS_SS_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_SS_TASK,
                        GetUsageFlags(false, true, false, true, false, true, false)
                        )
    {
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};

class ev_StoredState;		// forward declaration
extern ev_StoredState *Current_SS_Open;

void XS_SS_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_SS_TASK_STRUCT& st = (UTL_SS_TASK_STRUCT&)value;

    int ss_type = 0;
    std::map<int,int>::const_iterator globalToLocalStoredStateIdMapIter = globalToLocalStoredStateIdMap.find(st.GetStoredStateId());
    int localStoredStateId = (globalToLocalStoredStateIdMapIter != globalToLocalStoredStateIdMap.end()) ? globalToLocalStoredStateIdMapIter->second : -1;
    bool result = false;
    
    switch (st.GetTask())
    {
    case UTL_SS_CREATE:     // create a stored state object (type parameter not used for Diamond)
        ss_type = (st.GetStoredStateType() == UTL_NON_SEQUENTIAL) ? EV_SS_TY_NON_SEQ : EV_SS_TY_SEQ;
        if (localStoredStateId == -1)
        {
            localStoredStateId = ev_ss_create(TPA_0, ss_type);
            globalToLocalStoredStateIdMap[st.GetStoredStateId()] = localStoredStateId;
            result = true;
        }
		else {
			result = false;
		}
        break;
    case UTL_SS_DELETE:    // destroy a stored state object
        if (localStoredStateId != -1)
        {
            ev_ss_delete(localStoredStateId);
            globalToLocalStoredStateIdMap.erase(st.GetStoredStateId());
            result = true;
        }
		else {
			result = false;
		}
        break;
    case UTL_SS_OPEN:      // open the stored state for recording
        if (localStoredStateId != -1)
        {
            result = ev_ss_open(TPA_0, localStoredStateId);
        }
        else
			result = false;
        break;
    case UTL_SS_CLOSE:     // close the stored state recording
        if (Current_SS_Open != NULL)
        {
            result = true;
            ev_ss_close();
        }
		else result = false;
        break;
    case UTL_SS_EXECUTE:   // restore (replay) the stored state record
        if (localStoredStateId != -1)
        {
            ev_ss_execute(localStoredStateId);
            result = true;
        }
        else
			result = false;
        break;
    default:
        break;
    }
    
    st.SetResult(result);
}

// ***************************************************************************** 

class XS_BURST_LOAD_EVENT : public UTL_PROPERTY_STRUCT
{
public:
    XS_BURST_LOAD_EVENT ();
    virtual ~XS_BURST_LOAD_EVENT ();
    void Write (const UTL_GENERIC_STRUCT &value);
}; // class XS_BURST_LOAD_EVENT

// ---------------------------------------------------------------------------

XS_BURST_LOAD_EVENT::XS_BURST_LOAD_EVENT () :
    UTL_PROPERTY_STRUCT (UTL::DIGITAL_PR_BL_TASK,
                         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
    // Intentionally kept blank
} // XS_BURST_LOAD_EVENT::XS_BURST_LOAD_EVENT ()

// ---------------------------------------------------------------------------

XS_BURST_LOAD_EVENT::~XS_BURST_LOAD_EVENT ()
{
    // Intentionally kept blank
} // XS_BURST_LOAD_EVENT::~XS_BURST_LOAD_EVENT ()

// ---------------------------------------------------------------------------

void
XS_BURST_LOAD_EVENT::Write (const UTL_GENERIC_STRUCT &value)
{
    UTLBurstLoadEventStruct &bl_struct = (UTLBurstLoadEventStruct &)value;
    if ((bl_struct.Event == UTL_BL_DEBUG_DUMP) && (bl_struct.Data == -1) && (bl_struct.Burst == 0)) {
        GlobalAllocator::DebugDump (stdout, 0);
        bl_struct.Result = false;
        return;
    }
    XS_BurstLoader *xsLdrPtr = XS_BurstLoaderManager::Instance () -> GetBurstLoader (bl_struct.Burst);
    if (xsLdrPtr != NULL) {
        bl_struct.Result = xsLdrPtr -> ExecuteEvent (bl_struct.Event, bl_struct.Data);
    } // if (xsLdrPtr != NULL)
} // XS_BURST_LOAD_EVENT::Write ()

class XS_INVALID_FLOAT : public UTL_PROPERTY_FLOAT_S
{
    public:
    XS_INVALID_FLOAT() : UTL_PROPERTY_FLOAT_S(
                               DIGITAL_PR_INVALID_FLOAT,
                               GetUsageFlags(false, false, false , false, true, false, false),
                               0x1.fffffep127) // default value (UTL_FAIL_VALUE)
    {}
};

class XS_INVALID_INT : public UTL_PROPERTY_INT_S
{
    public:
    XS_INVALID_INT() : UTL_PROPERTY_INT_S(
                               DIGITAL_PR_INVALID_INT,
                               GetUsageFlags(false, false, false , false, true, false, false),
                               2147483630) //default value
    {}
};

// ***************************************************************************** 

class XS_DIGITAL_MASTER_CLOCK : public UTL_PROPERTY_FLOAT_S
{
public:
    XS_DIGITAL_MASTER_CLOCK () : UTL_PROPERTY_FLOAT_S( DIGITAL_PR_MASTER_CLOCK,
	(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS), 
	1.0)
    {}
    virtual ~XS_DIGITAL_MASTER_CLOCK ()
    {}
    void Write (const FloatS &val);
};

int32 evR_base_period_driver(int32 param, int32 instance, tr_float_t, float64 value, int32 timeset);
void XS_DIGITAL_MASTER_CLOCK::Write(const FloatS &ratio)
{
// We need to insure that the focus calibration ID is set before calling the base_period_driver
// because that driver calls UpdateRTD on ev_conf which needs to see the correct calibration ID
// to properly setup the RTD values. It is also below in the OINT driver because this routine
// only gets called when the base period changes.
    XS_SystemSupport::StartOfFlowNode();
    long double value = UTLTestProgSupport::GetActivePeriodRatio() * 625e-12;
    ProgramBasePeriodHR(value);
}


// ***************************************************************************** 
class XS_DIGITAL_PINTYPE_INTERPRETER : public UTL_PROPERTY_STRUCT_PINML
{
public:
    XS_DIGITAL_PINTYPE_INTERPRETER ();
    virtual ~XS_DIGITAL_PINTYPE_INTERPRETER ();
    void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
}; // class XS_DIGITAL_PINTYPE_INTERPRETER

// ---------------------------------------------------------------------------

XS_DIGITAL_PINTYPE_INTERPRETER::XS_DIGITAL_PINTYPE_INTERPRETER () :
    UTL_PROPERTY_STRUCT_PINML (UTL::DIGITAL_PR_PT_INTR,
                               (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
    // Intentionally kept blank
} // XS_DIGITAL_PINTYPE_INTERPRETER::XS_DIGITAL_PINTYPE_INTERPRETER ()

// ---------------------------------------------------------------------------

XS_DIGITAL_PINTYPE_INTERPRETER::
~XS_DIGITAL_PINTYPE_INTERPRETER ()
{
    // Intentionally kept blank
} // XS_DIGITAL_PINTYPE_INTERPRETER::~XS_DIGITAL_PINTYPE_INTERPRETER ()

// ---------------------------------------------------------------------------

void
XS_DIGITAL_PINTYPE_INTERPRETER::Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;
    UTLPinType PT = pt_struct.PinTypeObjID;
    if (PT.Valid () && (PT.GetBasicType () == UTL::PINTYPE_DIGITAL_PIN)) {
        static vector<int> DigitalPinTypePins;
        static int NumDigitalPinTypes = 0;
        static int CurrrentDigitalPinTypeCounter = 0;
        static bool DigitalPinTypeInitDone = false;

        // Step 1 : Number of Property comes down for for clearing all defined digital pin_types
        //          Count the number of digital properties, since we want to call ev_load_pin_types () only once at the end
        if (pt_struct.DoReset) {
            if (DigitalPinTypeInitDone == false) {
                NumDigitalPinTypes = 0;
                CurrrentDigitalPinTypeCounter = 0;
                DigitalPinTypeInitDone = true;
                DigitalPinTypePins.clear ();    
            } // if (DigitalPinTypeInitDone == false)
            NumDigitalPinTypes++;
            return;
        } // if (pt_struct.DoReset)
        
        // Step 2 : Build the DigitalPinTypePins for all digital pin_type properties and
        //          call ev_load_pin_types () with composite list on last digital pin_type.
        if (DigitalPinTypeInitDone == true) {
            for (utl_IPinMLIter pinOnlyIterator = pins.Begin (NO_SITES); !pinOnlyIterator.End (); ++pinOnlyIterator) {
                int pgid = (*pinOnlyIterator).GetPgid ();
                DigitalPinTypePins.push_back (pgid);
            } // for (utl_IPinMLIter pinOnlyIterator = pins.Begin(NO_SITES); ...)
            CurrrentDigitalPinTypeCounter++;
            // If we are on the last digital pin_type property, call ev_load_pin_types ()
            if (CurrrentDigitalPinTypeCounter >= NumDigitalPinTypes) {
                vector<int> flags (DigitalPinTypePins.size (), PT_NORM);
                ev_load_pin_types (&(DigitalPinTypePins[0]), DigitalPinTypePins.size (), &(flags[0]), flags.size ());
                // Clear the DigitalPinTypePins, as no longer needed
                DigitalPinTypeInitDone = false;
                DigitalPinTypePins.clear ();    
            } // if (CurrrentDigitalPinTypeCounter >= NumDigitalPinTypes)
        } // if (DigitalPinTypeInitDone == true)
    } // if (PT.Valid () && ...)
} // XS_DIGITAL_PINTYPE_INTERPRETER::Write ()

// ***************************************************************************** 

class XS_SEGMENT_CONTEXT_EVENT : public UTL_PROPERTY_STRUCT
{
public:
    XS_SEGMENT_CONTEXT_EVENT ();
    virtual ~XS_SEGMENT_CONTEXT_EVENT ();
    void Write (const UTL_GENERIC_STRUCT &value);
}; // class XS_SEGMENT_CONTEXT_EVENT

// ---------------------------------------------------------------------------

XS_SEGMENT_CONTEXT_EVENT::XS_SEGMENT_CONTEXT_EVENT () :
    UTL_PROPERTY_STRUCT (UTL::DIGITAL_PR_SEGMENT_CONTEXT,
                         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
    // Intentionally kept blank
} // XS_SEGMENT_CONTEXT_EVENT::XS_SEGMENT_CONTEXT_EVENT ()

// ---------------------------------------------------------------------------

XS_SEGMENT_CONTEXT_EVENT::~XS_SEGMENT_CONTEXT_EVENT ()
{
    // Intentionally kept blank
} // XS_SEGMENT_CONTEXT_EVENT::~XS_SEGMENT_CONTEXT_EVENT ()

// ---------------------------------------------------------------------------

void
XS_SEGMENT_CONTEXT_EVENT::Write (const UTL_GENERIC_STRUCT &value)
{
    UTLSegmentContextEventStruct &segment_context_struct = (UTLSegmentContextEventStruct &)value;
    XS_SystemSupport::SegmentContextEvent (segment_context_struct.Event, segment_context_struct.Param);
} // XS_SEGMENT_CONTEXT_EVENT::Write ()

// ***************************************************************************** 


class XS_HWTOOL_EVENT: public UTL_PROPERTY_STRING_S
{
public:
    XS_HWTOOL_EVENT() :
        UTL_PROPERTY_STRING_S(UTL::DIGITAL_PR_HWTOOL_EVENT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS), "")
    { }
    void Write(const StringS &name);
};

void XS_HWTOOL_EVENT::Write(const StringS &name)
{
    BaseSymbol *symb = TR_FindSymbol((const char *)name, EV_HARDWARE);
    if (symb != NULL)
        ((EVO_Hardware *)symb) -> ExecCommands();
}

// ***************************************************************************** 

class XS_PROGRAM_SECTION_EVENT: public UTL_PROPERTY_STRUCT
{
public:
    XS_PROGRAM_SECTION_EVENT() :
        UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_PROGRAM_SECTION, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    { }
    void Write(const UTL_GENERIC_STRUCT &value);
};

void
XS_PROGRAM_SECTION_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    extern void XsDigitalProgSecHandler (const UTL_GENERIC_STRUCT &);
    XsDigitalProgSecHandler (value);
}

// ***************************************************************************** 

class XS_RESOURCE_DIGITAL_DESCRIPTOR : public UTL_RESOURCE_DIGITAL_DESCRIPTOR {
    public:
        XS_RESOURCE_DIGITAL_DESCRIPTOR( const char* resource_type_name, int num_channels_per_board, int num_resources_per_channel,
                                            int instance_offset, evC_PinResourceType legacy_resource_type = EVc_LogicPin ) : 
            UTL_RESOURCE_DIGITAL_DESCRIPTOR(resource_type_name, num_channels_per_board, num_resources_per_channel, instance_offset, legacy_resource_type), HasBeenInitialized(false), ReverseLU() { }
        virtual ~XS_RESOURCE_DIGITAL_DESCRIPTOR() {}
        virtual int GetInstance( int resource ) const;
        virtual int GetSlaveResource( int master_resource,
                                      int slave_resource_type ) const;
      virtual evC_PinResourceType GetLegacyResourceType( int resource ) const;
      virtual evC_PinResourceType GetLegacyResourceTypeFromInstance( int instance ) const;
      virtual int GetHardwareTypeFromInstance( int instance ) const;
      virtual const char *GetResourceName( int resource ) const;
    private:
      void InitializeMyInstances() const;
      bool HasBeenInitialized;
      std::vector<int> ReverseLU;
};

int XS_RESOURCE_DIGITAL_DESCRIPTOR::GetInstance(int resource) const
{
    static const int FX_BaseInstanceBySlot[][2] = { 
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { 96, 608 }, { 64, 576 }, { 32, 544 }, { 0, 512 }, { -1, -1 }, { 16, 528 }, { 48, 560 }, { 80, 592 }, { 112, 624 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { 224, 736 }, { 192, 704 }, { 160, 672 }, { 128, 640 }, { -1, -1 }, { 144, 656 }, { 176, 688 }, { 208, 720 }, { 240, 752 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { 352, 864 }, { 320, 832 }, { 288, 800 }, { 256, 768 }, { -1, -1 }, { 272, 784 }, { 304, 816 }, { 336, 848 }, { 368, 880 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { 480, 992 }, { 448, 960 }, { 416, 928 }, { 384, 896 }, { -1, -1 }, { 400, 912 }, { 432, 944 }, { 464, 976 }, { 496, 1008 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }
    };
    int first_res = GetFirstResource();
    if ((resource >= first_res) && ((resource - first_res) < my_ResourceNum)) {
    int slot, channel;
    ((XS_RESOURCE_DIGITAL_DESCRIPTOR *)this) -> GetSlotAndChannel(resource, slot, channel);
    if ((slot >= 0) && (slot < (sizeof(FX_BaseInstanceBySlot)/sizeof(FX_BaseInstanceBySlot[0]))) && (FX_BaseInstanceBySlot[slot][0] >= 0)) {
            int tpin = FX_BaseInstanceBySlot[slot][(channel >> 4) & 1] + (channel & 0xF);
        if (tpin >= ReverseLU.size())
            ((XS_RESOURCE_DIGITAL_DESCRIPTOR *)this) -> ReverseLU.resize(tpin+1, -1);
        ((XS_RESOURCE_DIGITAL_DESCRIPTOR *)this) -> ReverseLU[tpin] = resource;
        return tpin;
    }
    }
    return -1;
}

int XS_RESOURCE_DIGITAL_DESCRIPTOR::GetSlaveResource( int master_resource, int slave_resource_type ) const
{
   if(!HasBeenInitialized)
      InitializeMyInstances();
    int instance = GetInstance(master_resource);
    if ((instance >= 0) && (instance < 1024))
        return master_resource;
    return UTL_NULL_RESOURCE;
}

evC_PinResourceType XS_RESOURCE_DIGITAL_DESCRIPTOR::GetLegacyResourceType( int the_resource ) const
{
   if(!HasBeenInitialized)
      InitializeMyInstances();
   int instance = the_resource - GetFirstResource();
   if(( instance != UTL_INVALID_RESOURCE_INSTANCE ) &&
      ( 0 <= instance ) && ( instance < my_ResourceNum ))
      return GetInitialLegacyResourceType();
   return EVc_NoPinResource;
}

evC_PinResourceType XS_RESOURCE_DIGITAL_DESCRIPTOR::GetLegacyResourceTypeFromInstance( int the_instance ) const
{
    if(!HasBeenInitialized)
        InitializeMyInstances();
    if ((the_instance >= 0) && (the_instance < ReverseLU.size())) {
        int inst = ReverseLU[the_instance] - GetFirstResource();
        if ((inst >= 0) && (inst < my_ResourceNum))
            return UTL_RESOURCE_DESCRIPTOR::GetLegacyResourceTypeFromInstance(inst);
    }
    return EVc_NoPinResource;
}

int XS_RESOURCE_DIGITAL_DESCRIPTOR::GetHardwareTypeFromInstance( int the_instance ) const
{
    if(!HasBeenInitialized)
        InitializeMyInstances();
    if ((the_instance >= 0) && (the_instance < ReverseLU.size())) {
        int inst = ReverseLU[the_instance] - GetFirstResource();
        if ((inst >= 0) && (inst < my_ResourceNum))
            return UTL_RESOURCE_DESCRIPTOR::GetHardwareTypeFromInstance(inst);
    }
    return UTL_INVALID_HARDWARE_TYPE;
}

const   char *XS_RESOURCE_DIGITAL_DESCRIPTOR::GetResourceName( int the_resource ) const
{
	return GetResourceNameFromInstance( the_resource - GetFirstResource() );
}
 
void XS_RESOURCE_DIGITAL_DESCRIPTOR::InitializeMyInstances() const
{
    int first_resource = GetFirstResource();
    for (int inst = 0; inst < my_ResourceNum; inst++) {
        int slot = -1, chan = -1;
        ((XS_RESOURCE_DIGITAL_DESCRIPTOR *)this) -> GetSlotAndChannel(inst + first_resource, slot, chan);
        if ((inst >= 0) && (chan >= 0))
            (void) GetInstance(inst + first_resource);
    }
    ((XS_RESOURCE_DIGITAL_DESCRIPTOR *)this) -> HasBeenInitialized = true;
}

// ***************************************************************************** 

class XS_RESOURCE_FXHS_DESCRIPTOR : public UTL_RESOURCE_DIGITAL_DESCRIPTOR {
    public:
        XS_RESOURCE_FXHS_DESCRIPTOR( const char* resource_type_name, int num_channels_per_board, int num_resources_per_channel,
                                            int instance_offset, evC_PinResourceType legacy_resource_type = EVc_LogicPin ) : 
                UTL_RESOURCE_DIGITAL_DESCRIPTOR(resource_type_name, num_channels_per_board, num_resources_per_channel, instance_offset, legacy_resource_type), HasBeenInitialized(false), ReverseLU() { }
        virtual ~XS_RESOURCE_FXHS_DESCRIPTOR() {}
        virtual int GetInstance( int resource ) const;
        virtual int GetSlaveResource( int master_resource,
                                      int slave_resource_type ) const;
      virtual evC_PinResourceType GetLegacyResourceType( int resource ) const;
      virtual evC_PinResourceType GetLegacyResourceTypeFromInstance( int instance ) const;
      virtual int GetHardwareTypeFromInstance( int instance ) const;
      virtual const char *GetResourceName( int resource ) const;
    private:
      void InitializeMyInstances() const;
      bool HasBeenInitialized;
      std::vector<int> ReverseLU;
};

int XS_RESOURCE_FXHS_DESCRIPTOR::GetInstance(int resource) const
{
    static const int FX_BaseInstanceBySlot[][2] = { 
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { 96, -1 }, { 64, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 80, -1 }, { 112, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { 224, -1 }, { 192, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 208, -1 }, { 240, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { 352, -1 }, { 320, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 336, -1 }, { 368, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
        { 480, -1 }, { 448, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { 464, -1 }, { 496, -1 },
        { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }
    };
    int first_res = GetFirstResource();
    if ((resource >= first_res) && ((resource - first_res) < my_ResourceNum)) {
    int slot, channel;
    ((XS_RESOURCE_FXHS_DESCRIPTOR *)this) -> GetSlotAndChannel(resource, slot, channel);
    if ((slot >= 0) && (slot < (sizeof(FX_BaseInstanceBySlot)/sizeof(FX_BaseInstanceBySlot[0]))) && (FX_BaseInstanceBySlot[slot][0] >= 0)) {
            int tpin = FX_BaseInstanceBySlot[slot][(channel >> 4) & 1] + (channel & 0xF);
        if (tpin >= ReverseLU.size())
            ((XS_RESOURCE_FXHS_DESCRIPTOR *)this) -> ReverseLU.resize(tpin+1, -1);
        ((XS_RESOURCE_FXHS_DESCRIPTOR *)this) -> ReverseLU[tpin] = resource;
        return tpin;
    }
    }
    return -1;
}

int XS_RESOURCE_FXHS_DESCRIPTOR::GetSlaveResource( int master_resource, int slave_resource_type ) const
{
   if(!HasBeenInitialized)
      InitializeMyInstances();
    int instance = GetInstance(master_resource);
    if ((instance >= 0) && (instance < 512))
        return master_resource;
    return UTL_NULL_RESOURCE;
}

evC_PinResourceType XS_RESOURCE_FXHS_DESCRIPTOR::GetLegacyResourceType( int the_resource ) const
{
   if(!HasBeenInitialized)
      InitializeMyInstances();
   int instance = the_resource - GetFirstResource();
   if(( instance != UTL_INVALID_RESOURCE_INSTANCE ) &&
      ( 0 <= instance ) && ( instance < my_ResourceNum ))
      return GetInitialLegacyResourceType();
   return EVc_NoPinResource;
}

evC_PinResourceType XS_RESOURCE_FXHS_DESCRIPTOR::GetLegacyResourceTypeFromInstance( int the_instance ) const
{
    if(!HasBeenInitialized)
        InitializeMyInstances();
    if ((the_instance >= 0) && (the_instance < ReverseLU.size())) {
        int inst = ReverseLU[the_instance] - GetFirstResource();
        if ((inst >= 0) && (inst < my_ResourceNum))
            return UTL_RESOURCE_DESCRIPTOR::GetLegacyResourceTypeFromInstance(inst);
    }
    return EVc_NoPinResource;
}

int XS_RESOURCE_FXHS_DESCRIPTOR::GetHardwareTypeFromInstance( int the_instance ) const
{
    if(!HasBeenInitialized)
        InitializeMyInstances();
    if ((the_instance >= 0) && (the_instance < ReverseLU.size())) {
        int inst = ReverseLU[the_instance] - GetFirstResource();
        if ((inst >= 0) && (inst < my_ResourceNum))
            return UTL_RESOURCE_DESCRIPTOR::GetHardwareTypeFromInstance(inst);
    }
    return UTL_INVALID_HARDWARE_TYPE;
}

const   char *XS_RESOURCE_FXHS_DESCRIPTOR::GetResourceName( int the_resource ) const
{
	return GetResourceNameFromInstance( the_resource - GetFirstResource() );
}
 
void XS_RESOURCE_FXHS_DESCRIPTOR::InitializeMyInstances() const
{
    int first_resource = GetFirstResource();
    for (int inst = 0; inst < my_ResourceNum; inst++) {
        int slot = -1, chan = -1;
        ((XS_RESOURCE_FXHS_DESCRIPTOR *)this) -> GetSlotAndChannel(inst + first_resource, slot, chan);
        if ((inst >= 0) && (chan >= 0))
            (void) GetInstance(inst + first_resource);
    }
    ((XS_RESOURCE_FXHS_DESCRIPTOR *)this) -> HasBeenInitialized = true;
}
// ***************************************************************************** 

void XS_DIGITAL_DRIVER::Initialize (UTL_DRIVER_MODE driver_mode)
{
    // Register digital type name as installed.
    UTLPatternSupport::RegisterDigitalTypeName("FX", true);

    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || testerType.compare("Xseries"))
        return;  // no tester type found (when no user_config) or not X series tester
    
    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
    {
		std::vector<std::string> fxPrefixes;		//	there is one prefix
		//std::vector<std::string> fxSuffixes;		//	there are no suffixes
		fxPrefixes.push_back( "DP" );
		std::vector<std::string> fxhsPrefixes;        //  there is one prefix
		fxhsPrefixes.push_back( "HS" );

		UTL_RESOURCE_BOARD_INFO	boardInfo;

		if ( fx1IsAvailable )
		{
			UTL_RESOURCE_DESCRIPTOR *dig_resource1 = new XS_RESOURCE_DIGITAL_DESCRIPTOR("FX1", 16, 1, 0, EVc_LogicPin);
			boardInfo.HardwareType 	= HWTypeFX1;
			boardInfo.BoardName 	= "FX1";
			boardInfo.PartNumber 	= "974-1008";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			dig_resource1->AddHardwareType( HWTypeFX1, boardInfo );
			dig_resource1->SetPrefixes( fxPrefixes );
                        dig_resource1->SetMaxSite(64);		// currently ev_SiteManager supports only 64 sites
			//dig_resource1->SetSuffixes( fxSuffixes );
			RegisterResource(dig_resource1);
		}

		if ( fx2IsAvailable )
		{
			UTL_RESOURCE_DESCRIPTOR *dig_resource2 = new XS_RESOURCE_DIGITAL_DESCRIPTOR("FX2", 32, 1, 0, EVc_LogicPin);
			boardInfo.HardwareType 	= HWTypeFX2;
			boardInfo.BoardName 	= "FX2";
			boardInfo.PartNumber 	= "974-1061";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			dig_resource2->AddHardwareType( HWTypeFX2, boardInfo );
			dig_resource2->SetPrefixes( fxPrefixes );
                        dig_resource2->SetMaxSite(64);		// currently ev_SiteManager supports only 64 sites
			//dig_resource2->SetSuffixes( fxSuffixes );
			RegisterResource(dig_resource2);
		}

		if ( fxhsIsAvailable )
		{
			UTL_RESOURCE_DESCRIPTOR *dig_resource3 = new XS_RESOURCE_FXHS_DESCRIPTOR("FXHS", 16, 1, 0, EVc_HighSpeedPin);
			boardInfo.HardwareType 	= HWTypeFXHS;
			boardInfo.BoardName 	= "FXHS";
			boardInfo.PartNumber 	= "974-1060";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			dig_resource3->AddHardwareType( HWTypeFXHS, boardInfo );
			dig_resource3->SetPrefixes( fxhsPrefixes );
                        dig_resource3->SetMaxSite(64);		// currently ev_SiteManager supports only 64 sites
			//dig_resource3->SetSuffixes( fxSuffixes );
			RegisterResource(dig_resource3);
		}

		if ( fxhvIsAvailable )
		{
			UTL_RESOURCE_DESCRIPTOR *dig_resource4 = new XS_RESOURCE_DIGITAL_DESCRIPTOR("FXHV", 16, 1, 0, EVc_LogicPin);
			boardInfo.HardwareType 	= HWTypeFXHV;
			boardInfo.BoardName 	= "FXHV";
			boardInfo.PartNumber 	= "974-1062";
			boardInfo.Revision   	= "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			dig_resource4->AddHardwareType( HWTypeFXHV, boardInfo );
			dig_resource4->SetPrefixes( fxPrefixes );
                        dig_resource4->SetMaxSite(64);		// currently ev_SiteManager supports only 64 sites
			//dig_resource4->SetSuffixes( fxSuffixes );
			RegisterResource(dig_resource4);
		}
    }
    
				// The following identifies the relationship between the driver and the variable master clock
    UTLTestProgSupport::SetPeriodResolution(
	HWTypeFX2, 		// just need to make sure it doesn't collide with another instrument
	1024, 			// 32 clocks between master clock (20ns) and base period (625ps) and 32 period adder bits
	1024, 			// no extended period addr resolution
	256, 			// 5nS is the fastest period, that is 256 of the step LSBs
	250e-12,		// Go with EPA of 250ps
        HWTypeFX1, HWTypeFXHV, HWTypeFXHS);
    UTLTestProgSupport::SetPeriodUsage(HWTypeFX2, UTL_MC_AllUsage);
    // Register properties here.
    RegisterProperty (new XS_MCL_EXEC ());
    RegisterProperty (new XS_SS_TASK ());
    RegisterProperty (new XS_PATTERN_TASK ());
    RegisterProperty (new XS_WFCOMPILER_TASK ());
    RegisterProperty (new XS_DIGITAL_MASTER_CLOCK ());
    RegisterProperty (new XS_SYNCREF_MAPPING_TASK ());
    RegisterProperty (new XS_BURST_LOAD_EVENT ());
    RegisterProperty (new XS_DIGITAL_PINTYPE_INTERPRETER ());
    RegisterProperty (new XS_SEGMENT_CONTEXT_EVENT ());
    RegisterProperty (new XS_HWTOOL_EVENT ());
    RegisterProperty (new XS_INVALID_FLOAT ());
    RegisterProperty (new XS_INVALID_INT ());
    RegisterProperty (new XS_PROGRAM_SECTION_EVENT ());

    InitializeBurst();
    InitializeCapture();
    InitializeDspSend();
    InitializeDspCapt();
    InitializeFailLog();
    InitializeFlags();
    InitializeMisc();
    InitializeMto();
    InitializeSync();
    InitializeFixtureCal();

	//
 	//	register the GDT panel for the hardware type - Not for global physical drivers
	//
	//	RegisterGDTPanel( HWTypeFX1, DIGITAL_GDT_PANEL_MAIN, "GDT_FX1_XS_DIG_Link", "XS_DIG.xml", "XS_DIGITAL" );
}

void XS_DIGITAL_DRIVER::PreInitialize()
{
    // Register the digital type name, initially register it as uninstalled.
    UTLPatternSupport::RegisterDigitalTypeName("FX", false);
}


void XS_DIGITAL_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{

    bool isOkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, isOkayToUnload, BoardIDs, "TH_PECFX");
    fx1IsAvailable = !isOkayToUnload;
    if (fx1IsAvailable)
            AddInstalledHWType(HWTypeFX1);
    OkayToUnload = isOkayToUnload;

    isOkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, isOkayToUnload, BoardIDs, "TH_PECFX2");
    fx2IsAvailable = !isOkayToUnload;
    if (fx2IsAvailable)
            AddInstalledHWType(HWTypeFX2);
    OkayToUnload &= isOkayToUnload;

    isOkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, isOkayToUnload, BoardIDs, "TH_PECHV");
    fxhvIsAvailable = !isOkayToUnload;
    if (fxhvIsAvailable)
            AddInstalledHWType(HWTypeFXHV);
    OkayToUnload &= isOkayToUnload;

    isOkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, isOkayToUnload, BoardIDs, "TH_PECHS");
    fxhsIsAvailable = !isOkayToUnload;
    if (fxhsIsAvailable)
            AddInstalledHWType(HWTypeFXHS);
    OkayToUnload &= isOkayToUnload;
}


UTL_DRIVER::UTL_BOARD_ENTRY_LIST &XS_DIGITAL_DRIVER::GetBoardIDs(bool &OkayToUnload) const
{

	const int firstTmbdSlot = 17;

	// this should add FACFX information into the inventory
	if (IsSystemStarted() && GetBoardType(firstTmbdSlot)==TH_SLOT_TMBDFX)
	{
		UTL_BOARD_ENTRY board_info;
		if (!using_sim)
		{
			StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
			StiFlashHeader eeProm;
			if (tmbdfx)
				if (tmbdfx->IsFacPresent(firstTmbdSlot))
					if (tmbdfx->ReadRiderEEPromHeader(firstTmbdSlot, eeProm,  TMBD_RIDER_FAC)== STISTATUS_OK)
						{
							board_info.crate=68;
							board_info.slot=firstTmbdSlot;						
						        board_info.pfx   = atoi(eeProm.GetPartNumber());
						        board_info.id    = atoi(&(eeProm.GetPartNumber()[4]));
						        board_info.var   = atoi(eeProm.GetBoardVersion());
						        board_info.rev   = eeProm.GetBoardRevision()[0]*256+
				                                              eeProm.GetBoardRevision()[1];

							board_info.bank = 0;
							board_info.spare = 0;
							board_info.snum = atoi(eeProm.GetSerialNumber());		
							board_info.hss_offset = 0;
							strncpy(board_info.brd_name, "TH_FACFX", MAX_BRD_NAME_LEN);						
							BoardIDs.push_back(board_info);
						}
		}
		else
		{
			board_info.crate=68;
			board_info.slot=firstTmbdSlot;
	       		board_info.pfx   = 974;
        		board_info.id    = 1009;
		        board_info.var   = 0;
		        board_info.rev   = 0x4141;
			board_info.bank = 0;
			board_info.spare = 0;
			board_info.snum = 0;		
			board_info.hss_offset = 0;
			strncpy(board_info.brd_name, "TH_FACFX", MAX_BRD_NAME_LEN);			
			BoardIDs.push_back(board_info);
		}
		
	}
  return BoardIDs;
}

void XSInitializeWFCaptureHardware();
static void evG_ForceCalReload()
{
  tpa_dpr_struct *l_tpa_dpr = tr_tpa[0].tpa_dpr;
  if (l_tpa_dpr != NULL) {
    tr_tpa[0].tpa_dpr -> shmem_struct_area.change_keys[EVg_STD_CAL1_UTD] = FALSE;
    tester_ready ();
  }
}

extern int EVm_InitOnUnload();
extern void ev_ReadyCalLoad(); // Function to load calibration files to TPA server

void XS_DIGITAL_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: {
            // cout << "Process event UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD" << endl;
                std::vector<int> hwtypes(4, -1);
                hwtypes[0] = XS_DIGITAL_DRIVER::GetFX1HWType();;
                hwtypes[1] = XS_DIGITAL_DRIVER::GetFX2HWType();
                hwtypes[2] = XS_DIGITAL_DRIVER::GetFXHSHWType();
                hwtypes[3] = XS_DIGITAL_DRIVER::GetFXHVHWType();
	        XS::WFCompilerManager::instance () -> GenTranslationTables(hwtypes);             // load the WaveformValidate object
                XS::ResAllocatorManager::ResetSegments();
                XSInitializeWFCaptureHardware();
                tr_system_reset(CPM_MEM);
            }
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            // cout << "Process event UTL_DRIVER_EVENT_PROGRAM_POST_LOAD" << endl;
            XS::ResAllocatorManager::ResetSegments();
            evG_ForceCalReload();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            // cout << "Process event UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD" << endl;
            XS::ResAllocatorManager::ResetSegments();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            // cout << "Process event UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD" << endl;
            EVm_InitOnUnload();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            // cout << "Process event UTL_DRIVER_EVENT_PROGRAM_START" << endl;
            XS::ResAllocatorManager::ResetSegments();
            extern void EVm_ClearAllDigRF3GEnable();
            EVm_ClearAllDigRF3GEnable();
            XS_PatternLVManager::Instance()->ClearLoadedScanConfiguration();
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST:
            // cout << "Process event UTL_DRIVER_EVENT_END_OF_TEST" << endl;
            XS::ResAllocatorManager::ResetSegments();
            break;
        case UTL_DRIVER_EVENT_POWER_CYCLED:
            tr_system_reset(INIT_HW);
            ev_ReadyCalLoad(); // load cal factors since tr_system_reset changed them
            tr_system_reset(RESET_NORM);
            break;
        default:
            // cout << "Process event : Unknown" << endl;
            break;
    } // switch (driver_event)
} // XS_DIGITAL_DRIVER::ProcessEvent ()

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER* get_global_xs_digital_driver_instance()
{
    if (!XSDigitalDriver) 
    {
        XSDigitalDriver = new XS_DIGITAL_DRIVER();
        pMan = XSDigitalDriver->GetPropertyManager();
    }
    return XSDigitalDriver;
}

