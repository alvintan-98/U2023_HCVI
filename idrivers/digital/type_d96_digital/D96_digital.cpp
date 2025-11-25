///////////////////////////////////////////////////////
// Global Digital physical driver on DPIN96 Type Instruments.
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "D96_digital.h"
#include "DMD_DSPCapt.h"
#include "DMD_PatternExec.h"
#include "DMD_BurstLoader.h"
#include "DMD_Pattern.h"
#include "DMD_StoredState.h"
#include "DMD_SyncRefCache.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"

#include "XDB/Phoenix/derived/registers/DPIN96.h"

extern "C" UTL_DRIVER *get_type_d96_digital_driver_instance(); // defined in D96_digital.cpp
int DIGITAL_D96_DRIVER::hwTypeDD1096_32 = 0;
int DIGITAL_D96_DRIVER::hwTypeDD1096_64 = 0;
CSCInstrumentType *DIGITAL_D96_DRIVER::m_instrument = 0;
int DIGITAL_D96_DRIVER::Num32MBoards = 0;
int DIGITAL_D96_DRIVER::Num64MBoards = 0;
DIGITAL_D96_DRIVER *DIGITAL_D96_DRIVER::driver = NULL;

double D96DefaultTDRValue = 3.0e-9;

// DIGITAL_D96_DRIVER
// driver name is the unique driver directory name
DIGITAL_D96_DRIVER::DIGITAL_D96_DRIVER() :
  UTL_DRIVER("type_d96_digital", "digital", BUILD_ID, UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
{
  hwTypeDD1096_32 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_32, UTL_DMD_DIGITAL_TYPE_DD1096);
  hwTypeDD1096_64 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_64, UTL_DMD_DIGITAL_TYPE_DD1096);
  if (driver == NULL)
      driver = this;
}

DIGITAL_D96_DRIVER::~DIGITAL_D96_DRIVER() 
{
}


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

namespace {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;

  csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_DPin96);
}

CSCInstrumentType *DIGITAL_D96_DRIVER::GetInstrumentPtr()
{
    if ( !m_instrument ) {
        m_instrument = UTL_DMDGetInstrumentType(DMD_TYPE);
    }
    return m_instrument;
}

utl_HWAttr &DIGITAL_D96_DRIVER::GetHwAttrFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        DigitalFilter.Add(hwTypeDD1096_32);
        DigitalFilter.Add(hwTypeDD1096_64);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

// *****************************************************************************
// *****************************************************************************
// *****************************************************************************
// Properties classes
// *****************************************************************************
// *****************************************************************************

class D96_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
    public:
        D96_MCL_EXEC ():UTL_PROPERTY_STRUCT_PINML(
                        UTL::DIGITAL_PR_DT_MCL_EXEC,
                        GetUsageFlags(false, true, false, false, false, false, false)
                        ) { }

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void D96_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
  UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;
  if (mclStruct.Value == UTL_VOID)
    return;

  // Skip this code when running in simulation and doing timing:
  if (mclStruct.Id >= DIG_TIMING_START && mclStruct.Id <= DIG_TIMING_END &&
  	  UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
    return;

  if (DIGITAL_D96_DRIVER::GetInstrumentPtr() == NULL)
      return;

  try {
    DMD_Param_mcl_exec::Instance()->execute(DIGITAL_D96_DRIVER::GetInstrumentPtr(),
                                            (UTL::PARAMS_ENUM)mclStruct.Id,
                                            pins,
                                            mclStruct.Value,
                                            mclStruct.Modifier,
                                            DIGITAL_D96_DRIVER::Get_DD1096_32_HWType());
  }
  UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}
// *****************************************************************************

class D96_BASE_CAL_FIXTURE : public UTL_PROPERTY_STRUCT_PINML
{
public:
    D96_BASE_CAL_FIXTURE(DIGITAL_PR propertyType, int maxChannels, int maxDigSlots) : UTL_PROPERTY_STRUCT_PINML(propertyType, GetUsageFlags(true, true, false, true, false, true, false)), maxChannels(maxChannels), maxDigitalSlots(maxDigSlots)
    { /* Intentionally left blank */ }
    virtual ~D96_BASE_CAL_FIXTURE() { /* Intentionally left blank */ }

    virtual void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) = 0;
    virtual void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value) = 0;
    void LoadToHW(const utl_IPinML &pins, UTL::FloatM1D& Values, UTL::BoolM1D& PinStats);
    void ExecuteTDR(const utl_IPinML &pins, UTL::FloatM1D& Values, UTL::BoolM1D& PinStats);
    
    static void VerifyFixtureCal();
    static void LoadFixtureCal(PerInstrumentTypeFixtureCalMap &factors);
    static bool FixtureCalRan;
    static bool MeasFixtureLengths;
    
protected:
    int const maxChannels;
    int const maxDigitalSlots;
    
    int GetMaxDigitalSlots () { return maxDigitalSlots; }
};

class D96_CAL_FIXTURE : public D96_BASE_CAL_FIXTURE
{
public:
  D96_CAL_FIXTURE(int maxChannels, int maxDigSlots) : D96_BASE_CAL_FIXTURE(DIGITAL_PR_CAL_FIXTURE, maxChannels, maxDigSlots)
  { /* Intentionally left blank */ }
  ~D96_CAL_FIXTURE() { /* Intentionally left blank */ }

  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
};

class D96_PHASED_CAL_FIXTURE : public D96_BASE_CAL_FIXTURE
{
public:
  D96_PHASED_CAL_FIXTURE(int maxChannels, int maxDigSlots) : D96_BASE_CAL_FIXTURE(DIGITAL_PR_PHASED_FIXTURE_CAL, maxChannels, maxDigSlots)
  { /* Intentionally left blank */ }
  ~D96_PHASED_CAL_FIXTURE() { /* Intentionally left blank */ }

  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value) {}
    
};

static D96_CAL_FIXTURE *FixtureCalPropertyPtr = NULL;
static D96_PHASED_CAL_FIXTURE *PhasedFixtureCalPropertyPtr = NULL;

bool D96_BASE_CAL_FIXTURE::FixtureCalRan = false;
bool D96_BASE_CAL_FIXTURE::MeasFixtureLengths = false;

void D96_BASE_CAL_FIXTURE::LoadFixtureCal(PerInstrumentTypeFixtureCalMap &factors)
{
  CSCInstrumentType *MI = DIGITAL_D96_DRIVER::GetInstrumentPtr();
  if ((MI != NULL) && (UTL_DRIVER_MANAGER::isSimulator() == false)) {
    try {
      MI -> loadFixtureCal(factors, MeasFixtureLengths);
    } UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    FixtureCalRan = true;
  }
}

void D96_BASE_CAL_FIXTURE::VerifyFixtureCal()
{
  if (FixtureCalRan == false) {
    double zero_val = 0.0;
    PerInstrumentFixtureCalMap SlotMap;
    int ii = 0;
    for (ii = 0; ii < MAX_CHANNELS_PER_BOARD_DD1096_32; ii++)
      SlotMap[ii] = &zero_val;
    int maxDigitalSlots = (FixtureCalPropertyPtr != NULL) ? FixtureCalPropertyPtr -> GetMaxDigitalSlots () : 9;
    PerInstrumentTypeFixtureCalMap Factors;
    for (ii = 0; ii < maxDigitalSlots; ii++)
      Factors[ii] = &SlotMap;
    LoadFixtureCal(Factors);
  }
}


void D96_BASE_CAL_FIXTURE::LoadToHW(const utl_IPinML &pins,
				 UTL::FloatM1D& Values,
				 UTL::BoolM1D& PinStats)

{
  double *CalVals = new double[maxChannels];
  memset(CalVals, char(0), sizeof(double) * maxChannels);
  std::vector<PerInstrumentFixtureCalMap> SlotMaps(maxDigitalSlots);
  PerInstrumentTypeFixtureCalMap Factors;
  for (int ii = 0; ii < maxDigitalSlots; ii++)
    Factors[ii] = &(SlotMaps[ii]);
  utl_IPinMLIter p1;
  utl_IRFloatM1DIter FD(Values, p1);
  for (p1 = pins.Begin(); !p1.End(); ++p1) {            // transfer length offsets
    int inst   = (*p1).GetInstance();
    int slot   = (*p1).GetBoardSlot();
    int chan   = (*p1).GetBoardChannel();
    if (inst >= 0 && inst < maxChannels &&
        slot >= 0 && slot < maxDigitalSlots &&
        chan >= 0 && chan < MAX_CHANNELS_PER_BOARD_DD1096_32) {
        CalVals[inst] = *FD;
        SlotMaps[slot][chan] = &(CalVals[inst]);
    }
  }
  LoadFixtureCal(Factors);
  for (p1 = pins.Begin(); !p1.End(); ++p1) {            // mark failing pin status
    int inst = (*p1).GetInstance();
    if ((CalVals[inst] < -1e-6) || (CalVals[inst] > 1e-6)) {
      PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] = false;
      Values[(*p1).GetSite()][(*p1).GetPinIndex()] = UTL_VOID_VALUE;
    }
  }
  delete []CalVals;
}

void D96_BASE_CAL_FIXTURE::ExecuteTDR(const utl_IPinML &pins,
				 UTL::FloatM1D& Values,
				 UTL::BoolM1D& PinStats)
{
    
  CSCInstrumentType *MI = DIGITAL_D96_DRIVER::GetInstrumentPtr();
  if ((MI != NULL) && (UTL_DRIVER_MANAGER::isSimulator() == false)) {
    double *CalVals = new double[maxChannels];
    memset(CalVals, char(0), sizeof(double) * maxChannels);
    std::vector<PerInstrumentFixtureCalMap> SlotMaps(maxDigitalSlots);
    PerInstrumentTypeFixtureCalMap Factors;
    utl_IPinMLIter p1;
    for (p1 = pins.Begin(); !p1.End(); ++p1) {          // configure data structure
      int inst   = (*p1).GetInstance();
      int slot   = (*p1).GetBoardSlot();
      int chan   = (*p1).GetBoardChannel();
      if (inst >= 0 && inst < maxChannels &&
          slot >= 0 && slot < maxDigitalSlots &&
          chan >= 0 && chan < MAX_CHANNELS_PER_BOARD_DD1096_32) {
        if (PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] == true) {
          if (Factors.find(slot) == Factors.end())
            Factors[slot] = &(SlotMaps[slot]);
          CalVals[inst] = 0.0;
          SlotMaps[slot][chan] = &(CalVals[inst]);
        }
      }
    }
    try {
      CSCInstrumentType *instr_ptr = DIGITAL_D96_DRIVER::GetInstrumentPtr();
      UTL_DMDHelpers *dmdHelper = UTL_DMDHelpers::Instance();
      // enable pins
      if ((dmdHelper != NULL) && (instr_ptr != NULL)) {
        csc::SignalID signalId = UTL_DMDGetSignalID(pins, DIGITAL_D96_DRIVER::Get_DD1096_32_HWType());
        instr_ptr->setPinFailMode(signalId, 0x0);
        instr_ptr->setForcePattern(signalId);
      }

      MI->measurePathLengths(Factors, 2.0, 0.0); // vih and vil as per $DMD/sample/FixtureCal/FixtureCal.cpp
      MeasFixtureLengths = true;  //set flag
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    utl_IRWFloatM1DIter FD(Values, p1);
    for (p1 = pins.Begin(); !p1.End(); ++p1) {          // transfer length offsets
      int inst = (*p1).GetInstance();
      if (inst >= 0 && inst < maxChannels)
        *FD = CalVals[inst];
    }
    delete []CalVals;
  }
  else {
      // set default TDR values for simulate mode 
      utl_IPinMLIter p1;
      utl_IRWFloatM1DIter FD(Values, p1);
      for (p1 = pins.Begin(); !p1.End(); ++p1) {       
	  if (PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] == true) {
	      *FD = D96DefaultTDRValue;
	  }
      }
  }
}

void D96_CAL_FIXTURE::Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &value)
{
  UTL_CalibrateFixtureStruct &CS = (UTL_CalibrateFixtureStruct &)value;
  ExecuteTDR(pins, CS.Values, CS.PinStats);
}

void D96_CAL_FIXTURE::Write(const utl_IPinML &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_CalibrateFixtureStruct &CS = (UTL_CalibrateFixtureStruct &)value;
  LoadToHW(pins, CS.Values, CS.PinStats);
}


void D96_PHASED_CAL_FIXTURE::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const& value)
{
    UTL_PhasedFixtureCalStruct &CS = (UTL_PhasedFixtureCalStruct &)value;
    switch (CS.Task) {
    case FIXTURE_CAL_REQUIREMENTS: {
	std::vector requiredTaskList = {FixtureCalRemoveDUT, FixtureCalExecuteTDR, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	CS.RequiredPhases[std::string(UTL_DMD_DIGITAL_TYPE_DD1096)] = requiredTaskList;
    }
	break;
    case FIXTURE_CAL_TDR:
	ExecuteTDR(pins, CS.Values, CS.PinStats);
	break;
    case FIXTURE_CAL_LOAD_HW:
	LoadToHW(pins, CS.Values, CS.PinStats);
	break;
    default:
	break;
    }
}



// *****************************************************************************

class D96_CAL_TIMING : public UTL_PROPERTY_STRUCT_PINML
{
public:
    D96_CAL_TIMING(): UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_CAL_TIMING, GetUsageFlags(false, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~D96_CAL_TIMING() { /* Intentionally left blank */ }
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void D96_CAL_TIMING::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    UTL_CalibrateTimingStruct &CalStruct = (UTL_CalibrateTimingStruct &)value;
    UTLCalibration CalObj(CalStruct.CalObjID);
    CalObj.SetToStandardCal();
    std::cout << "ADVISORY: Focused Timing Calibration is not supported on the DPIN96." << std::endl;
    // Diamond does not support focused timing calibration
}

// *****************************************************************************

class D96_CALFILE_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
public:
    D96_CALFILE_STATUS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CALFILE_STATUS, GetUsageFlags(/*RD=*/true, /*WR=*/false, /*VL=*/false, /*DC=*/true, /*CO=*/false, /*WCC=*/true, /*RND=*/false))
    { /* Intentionally left blank */ }
    virtual ~D96_CALFILE_STATUS() { /* Intentionally left blank */ }
    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
};

void D96_CALFILE_STATUS::Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &value)
{
    UTL_CalFileStatusStruct &CS = (UTL_CalFileStatusStruct &)value;

    struct stat stbuf;
    if (stat(CS.FileName, &stbuf) == -1) { // file not found
        CS.Result = false;
        return;
    }

    //Check related file time stamps here
    if (CS.FixtureCal) {
        //Check files related to fixture cal
    }
    else {
        //Check files related to timing cal
    }

    CS.Result = true;
}

// *****************************************************************************
// StoredState Task property; multiple tasks can be performed using this property.  The task performed
// is controlled by the property struct 'Task' enumerated value.

class D96_SS_TASK : public UTL_PROPERTY_STRUCT
{
private:
    std::map<int,int> globalToLocalStoredStateIdMap; // mapping from the global stored state id (from the generic layer) to

public:
    D96_SS_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_SS_TASK,
                        GetUsageFlags(false, true, false, true, false, true, false)
                        )
    { /*intentionally left blank*/ }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void D96_SS_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_SS_TASK_STRUCT_DT & st = (UTL_SS_TASK_STRUCT_DT &) value;
    DMD_StoredStateMgr* ssMgr = DMD_StoredStateMgr::getInstance();
    const bool useHardwareStoredStates = true;
    bool dt_result = false;

    std::map<int,int>::const_iterator globalToLocalStoredStateIdMapIter = globalToLocalStoredStateIdMap.find(st.GetStoredStateId());
    int localStoredStateId = (globalToLocalStoredStateIdMapIter != globalToLocalStoredStateIdMap.end()) ? globalToLocalStoredStateIdMapIter->second : -1;

    switch (st.GetTask()) {
        case UTL_SS_CREATE:     // create a stored state object (type parameter not used for Diamond)
            if (localStoredStateId == -1) {
                localStoredStateId = ssMgr->createStoredState(useHardwareStoredStates);
                // Save the localStoredStateId as map to st.GetStoredStateId()
                globalToLocalStoredStateIdMap[st.GetStoredStateId()] = localStoredStateId;
                dt_result = (localStoredStateId > 0) ? true : false;
            }
            break;
        case UTL_SS_DELETE:    // destroy a stored state object
            if (localStoredStateId != -1) {
                dt_result = ssMgr->deleteStoredState(localStoredStateId);
                globalToLocalStoredStateIdMap.erase(st.GetStoredStateId());
            }
            break;
        case UTL_SS_OPEN:      // open the stored state for recording
            if (localStoredStateId != -1)
                dt_result = ssMgr->openStoredState(localStoredStateId);
            break;
        case UTL_SS_CLOSE:     // close the stored state recording
            dt_result = ssMgr->closeCurrentStoredState();
            break;
        case UTL_SS_EXECUTE:   // restore (replay) the stored state record
            if (localStoredStateId != -1)
                dt_result = ssMgr->executeStoredState(localStoredStateId);
            break;
        default:
            break;
    }
    UTL_BOOL_RESULTS_STRUCT& dt_res = st.GetResultStruct(driverInstance);
    dt_res.SetResult(dt_result);
}

// *****************************************************************************
class D96_MASTER_CLOCK : public UTL_PROPERTY_FLOAT_S
{
public:
    D96_MASTER_CLOCK () : UTL_PROPERTY_FLOAT_S( DIGITAL_PR_DT_MASTER_CLOCK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        1.0)
    {}
    virtual ~D96_MASTER_CLOCK ()
    {}
    void Write (const FloatS &ratio);
};

void D96_MASTER_CLOCK::Write(const FloatS &ratio)
{
    long double long_ratio = UTLTestProgSupport::GetActivePeriodRatio();
    CSCInstrumentType *instr_ptr = DIGITAL_D96_DRIVER::GetInstrumentPtr();
    if (instr_ptr != NULL) {
        // notify dmd instruments
        instr_ptr->setActivePeriodRatio(long_ratio);
    }
}

// *****************************************************************************

class D96_MOON_ALIGN : public UTL_PROPERTY_STRUCT
{
public:
    D96_MOON_ALIGN () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_MOON_ALIGN_EVENT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                   UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS |
                                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
private:
   int DoPhase1(int moon_period);
   int DoPhase2();
};

int D96_MOON_ALIGN::
DoPhase1(int moon_period)
{
    int ret = -1;
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid()) {
        using namespace LTXC::PHX_DPIN96::SEG1::CPID;
        const unsigned int MP1_TO_DPIN96_PRE_MOON_LATENCY = 17;
        const unsigned int MP1_TO_DPIN96_POST_MOON_LATENCY = 0;
        utl_IPinML ipins = UTL_GetInternalPinML(setup.GetPins());
        ipins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());

        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        for (LTXC::Core::SlotRsrcIter sItr(ipins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
            int slot = (*sItr).getSlotId();
            LTXC::Core::Instrument *instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);

            if (instr) {
                LTXC::Core::RegisterBus &regBus(instr -> getRegisterBusByIndex(1));
                reg.setRegisterBus(regBus);
                reg.write(MOON_CTL, MOON_CTL_CVAL_WE | (((moon_period / 10) - 1) << MOON_CTL_CVAL_OFFSET) | MOON_CTL_MSYNC_EN_WE | MOON_CTL_MSYNC_EN);
                // Clear the pre-moon and post-moon delay registers.
                // Update the trigger connection for Pattern start, etc.
                // Enable the moon counter
                hwc.usDelay() |= reg.getTag(1).get();
                ret = 0;
            }
        }
        if (ret == 0)
            hwc.usDelay().wait();
    }
    else {
      UTL_ReportError( UTL_ERR_GENERIC_CRITICAL,
            "Invalid digital setup in D96_MOON_ALIGN DoPhase1 -- skipping moon alignment.",
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return ret;
}

int D96_MOON_ALIGN::
DoPhase2()
{
    int ret = -1;
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid()) {
        using namespace LTXC::PHX_DPIN96::SEG1::CPID;
        utl_IPinML ipins = UTL_GetInternalPinML(setup.GetPins());
        ipins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());

        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        for (LTXC::Core::SlotRsrcIter sItr(ipins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
            int slot = (*sItr).getSlotId();
            LTXC::Core::Instrument *instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
            if (instr) {
                LTXC::Core::RegisterBus &regBus(instr -> getRegisterBusByIndex(1));
                reg.setRegisterBus(regBus);
                reg.write(MOON_CTL, MOON_CTL_MSYNC_EN_WE);
                hwc.usDelay() |= reg.getTag(1).get();
                ret = 0;
            }
        }
        if (ret == 0)
            hwc.usDelay().wait();
    }
    else {
      UTL_ReportError( UTL_ERR_GENERIC_CRITICAL,
            "Invalid digital setup in D96_MOON_ALIGN DoPhase2 -- skipping moon alignment.",
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return ret;
}

void D96_MOON_ALIGN::
Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DTMoonAlignStruct &DTinfo = (UTL_DTMoonAlignStruct &)value;
    std::map<UTL_DRIVER*, int> &dtmap = DTinfo.GetResultStructMap();
    int &res = dtmap[DIGITAL_D96_DRIVER::GetDriver()];
    switch(DTinfo.Phase) {
        case UTL_MOON_COLLECT_PER:
            res = 0;		// tells caller to use default
            break;
        case UTL_MOON_PRE_MSYNC:
            res = DoPhase1(DTinfo.MoonPeriod);
            break;
        case UTL_MOON_POST_MSYNC:
            res = DoPhase2();
            break;
        default:
            break;
    }
}

// *****************************************************************************


class D96_BLOAD_EVENT: public UTL_PROPERTY_STRUCT
{
public:
        D96_BLOAD_EVENT();
        virtual ~D96_BLOAD_EVENT();
        void Write(const UTL_GENERIC_STRUCT &value);
};

D96_BLOAD_EVENT::D96_BLOAD_EVENT() : UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_DT_BL_TASK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
}

D96_BLOAD_EVENT::~D96_BLOAD_EVENT()
{
}

void
D96_BLOAD_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    UTL_DT_BURST_LOADER_EVENT_STRUCT &dt_struct = (UTL_DT_BURST_LOADER_EVENT_STRUCT &)value;
    UTL_DT_BURST_LOADER_RESULT_STRUCT& dt_result = dt_struct.GetResultStruct(GetDriver());
    if (dt_struct.GetEvent() == UTL_BL_QUERY_CONTIG) {
        dt_result.Result = true;  // default to contiguous check. then change it if no D96 pins are used.  
        unsigned int burstId = dt_struct.GetBurst();
        UTLBurstLoaderSupport ldr(burstId);
        const UTL::PinML pins = ldr.GetPins();
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
        utl_IPinMLIter iPinIter = iPins.Begin(NO_SITES);
        if (iPinIter.End()) {  // No D96 pins in this burst
            dt_result.Result = false;
            return;
        }
        // always want burst to be contiguous when this burst contains D96 pins
        return;
    }
    else if ((dt_struct.GetEvent() == UTL_BL_DEBUG_DUMP) && (dt_struct.GetData() == -1) && (dt_struct.GetBurst() == 0)) {
        DMD_PatternAllocator::Instance()->DebugDump(stdout, 0);
        dt_result.Result = false;
        return;
    }
    DMD_BurstLoader Ldr(dt_struct.GetBurst());
    Ldr.ExecuteEvent(dt_struct.GetEvent(), dt_struct.GetData());
}

// *****************************************************************************
// Pattern Task property;

class D96_PATTERN_TASK : public UTL_PROPERTY_STRUCT
{
public:
    D96_PATTERN_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PATTERN_TASK, GetUsageFlags(false, true, false, true, false, true, false)) {}
    void Write(const UTL_GENERIC_STRUCT& value);
};

void D96_PATTERN_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PATTERN_TASK_STRUCT& st = (UTL_PATTERN_TASK_STRUCT &) value;
    st.Result = false;

    DMD_Pattern* pat = DMD_PatternManager::Instance()->GetPattern(st.Id);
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
        st.Result = pat->Load(true,  DIGITAL_D96_DRIVER::Get_DD1096_32_HWType());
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
        st.Result = pat->VerifyPattern(DIGITAL_D96_DRIVER::Get_DD1096_32_HWType());
        break;

    case UTL_DestructPattern:
        DMD_PatternManager::Instance()->DeletePattern(st.Id);
        st.Result = true;
        break;

    case UTL_DestructPatternLV:
        DMD_PatternLVManager::Instance()->DeletePatternLV(st.Id);
        st.Result = true;
        break;

    case UTL_CheckVecLicense:
	{
	    st.Result = false;
	    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
	    if (PA)
		st.Result = PA->CheckLicenseUsage();
	}
	break;


    case UTL_DebugDumpTimesetLookup:
        {
            int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
            NS_DMD_DSPCAPT::DMD_DSPCaptMgr *dspCaptMgr = NS_DMD_DSPCAPT::DMD_DSPCaptMgr::getInstance(namespaceID);
            if (dspCaptMgr) dspCaptMgr->debugDump(stdout, st.Data);
        }
        st.Result = true;
        break;
    default:
        st.Result = false;
        break;
    }
}

// *****************************************************************************
// WaveformCompiler Property Task

class D96_WFCOMPILER_TASK : public UTL_PROPERTY_STRUCT
{
public:
    D96_WFCOMPILER_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_WFCOMPILER_TASK, GetUsageFlags(false, true, false, true, false, true, false))
    {
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void D96_WFCOMPILER_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTLWaveformCompileEventStruct &wfcomp_struct = (UTLWaveformCompileEventStruct &)value;
    UTLWFCompilerSupport WFComp(wfcomp_struct.PatSetupId);
    if (WFComp.Valid()) {                       // this should be replaced with calls into D96_WFCompiler
//        if ((wfcomp_struct.Event == UTL_WFC_RESOLVE_EVENT) && (wfcomp_struct.Data1 == 1))
//            LTXC::GlobalPhxDigital::instance() -> ReportSetupPins(wfcomp_struct.PatSetupId);
        // Calling WF compiler manager to process the event
        DMD_WFCManager::Instance()->ProcessEvent((UTL_WFC_EXEC_EVENTS)wfcomp_struct.Event, WFComp, (int)wfcomp_struct.Data1);
    }
}


// *****************************************************************************
// AliasMap availability check

class D96_ALIASMAP_CHK : public UTL_PROPERTY_STRUCT
{
public:
    D96_ALIASMAP_CHK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_AM_AVAIL_CHK, GetUsageFlags(false, true, false, true, false, true, false))
    {
        // Intentionally left blank
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void D96_ALIASMAP_CHK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_ALIAS_MAP_STRUCT &am_struct = (UTL_ALIAS_MAP_STRUCT &)value;
    // NOTE: This is temp. logic for validation purpose. It needs coded be correctly.
    int AliasMapId = am_struct.AliasMapId;
    int AliasGrpIdx = am_struct.AliasGroupIndex;
    std::string& AvailString = am_struct.AvailabilityString;
    UTLAliasMapSupport AMSupport(AliasMapId);
    bool ValidAliasGrp = true;
    int num_aliases = AMSupport.GetNumAliases(AliasGrpIdx);
    for (int aliasIdx = 0; aliasIdx < num_aliases; ++aliasIdx) {
        UTLAliasMapSupport::UTLAliasInfo aliasInfo = AMSupport.GetAliasInfo(AliasGrpIdx, aliasIdx);
        if ((aliasInfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_UNDEFINED) ||
            (aliasInfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_APG) ||
            (aliasInfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND) ||
            (aliasInfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND_I) ||
            (aliasInfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS)) {
            ValidAliasGrp = false; break; // found unsupported AliasSource
        }
        // Validate Direction and AliasData only for NonRefAlias
        if (aliasInfo.RefAlias == '\0') {
            // Check for valid Direction setting
            if (aliasInfo.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_UNDEFINED) {
                ValidAliasGrp = false; break; // found unsupported AliasSource
            }
        }
    }
    if (ValidAliasGrp == true) {
        if (AvailString.length() > 0) {
            AvailString += ",";
        }
        AvailString += UTL_DMD_DIGITAL_TYPE_DD1096;
    }
}


// *****************************************************************************
// Pattern SyncRef Mapping Task property;

class D96_SYNCREF_MAP_TASK : public UTL_PROPERTY_STRUCT
{
public:
    D96_SYNCREF_MAP_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_SR_MAPPING_TASK,
                        GetUsageFlags(false, true, false, true, false, true, false)
                        )
    {
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void D96_SYNCREF_MAP_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_SYNCREF_MAP_TASK_STRUCT& st = (UTL_PAT_SYNCREF_MAP_TASK_STRUCT &) value;

    DMD_Pattern* pat = DMD_PatternManager::Instance()->GetPattern(st.PatId);
    if (pat != NULL) pat->NotifySyncRefMapping(st.SyncRefId, st.Triggers);
}




// *****************************************************************************

void DIGITAL_D96_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{

    // register the digital type name, it is now installled.
    UTLPatternSupport::RegisterDigitalTypeName(UTL_DMD_DIGITAL_TYPE_DD1096, true);

    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || (testerType.compare("PHX") && testerType.compare("DMD")))
        return; // no tester type found (when no user_config) or not PHX tester

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    RegisterProperty (new D96_MCL_EXEC ());
    RegisterProperty (FixtureCalPropertyPtr = new D96_CAL_FIXTURE(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_DD1096_32 * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester(), UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester() * UTL_RESOURCE_MANAGER::instance()->GetSlotsPerCage()));
    RegisterProperty (PhasedFixtureCalPropertyPtr = new D96_PHASED_CAL_FIXTURE(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_DD1096_32 * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester(), UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester() * UTL_RESOURCE_MANAGER::instance()->GetSlotsPerCage()));
    RegisterProperty (new D96_CAL_TIMING ());
    RegisterProperty (new D96_CALFILE_STATUS ());
    RegisterProperty (new D96_BLOAD_EVENT ());
    RegisterProperty (new D96_PATTERN_TASK ());
    RegisterProperty (new D96_WFCOMPILER_TASK ());
    RegisterProperty (new D96_MASTER_CLOCK ());
    RegisterProperty (new D96_MOON_ALIGN ());
    RegisterProperty (new D96_SS_TASK ());
    RegisterProperty (new D96_SYNCREF_MAP_TASK ());
    RegisterProperty (new D96_ALIASMAP_CHK ());

    InitializeBurst();
    InitializeMisc();
    InitializeFlags();
    InitializeFailLog();
    InitializeDSPSend();
    InitializeDSPCapt();
    InitializeSync();
    InitializeCapture();
    InitializeUtilities();
    InitializeDiags();
}


// ***************************************************************************** 

void DIGITAL_D96_DRIVER::PreInitialize()
{
    // register the digital type name, initially it is registered as uninstalled.
    UTLPatternSupport::RegisterDigitalTypeName(UTL_DMD_DIGITAL_TYPE_DD1096, false);
}

// ***************************************************************************** 

void DIGITAL_D96_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("PHX") && testerType.compare("DMD")) )
    return; // no tester type found (when no user_config) or not PHX tester

  std::string const boardName32old(testerType + "_DD1096");
  std::string const boardName32(testerType + "_" + UTL_DMD_HWTYPE_DD1096_32);
  std::string const boardName64(testerType + "_" + UTL_DMD_HWTYPE_DD1096_64);

  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32old.c_str()); // backward compatibility
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32.c_str());
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName64.c_str());

  Num32MBoards = Num64MBoards = 0;
  for (UTL_DRIVER::UTL_BOARD_ENTRY_LIST::const_iterator bItr(BoardIDs.begin()), bEnd(BoardIDs.end()); bItr != bEnd; ++bItr) {
    UTL_DRIVER::UTL_BOARD_ENTRY const &board(*bItr);
    DMD_Simulator::UTL_DMD_SIM_TYPES phxBoardSubType;
    if (!boardName32.compare(board.brd_name) || !boardName32old.compare(board.brd_name)) {
      ++Num32MBoards;
      phxBoardSubType = DMD_Simulator::UTL_DMD_SIM_DPIN96_32;
    }
    else if (!boardName64.compare(board.brd_name)) {
      ++Num64MBoards;
      phxBoardSubType = DMD_Simulator::UTL_DMD_SIM_DPIN96_64;
    }
    else
      continue; // skip board info collection for non Dpin96 boards

    // Create board info instance
    DMD_Simulator::BoardInfo boardInfo(board.crate, board.slot, DMD_Simulator::UTL_DMD_SIM_DPIN96, phxBoardSubType);
    // Add board info for future simulation
    DMD_Simulator::addBoardInfo(boardInfo);
  }
}

void EnableDisableDigitalAlignmentFix()
{
    // On PHX system, setup the event delay alignment based on user option
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if ((testerType.empty() || (testerType.compare("PHX"))))
        return; // no tester type found (when no user_config) or not a PHX tester
    // Get the configuration setting for Section: user_controls, Key: revert_digital_alignment_fix from options configuration setup
    const StringS SectionName("user_controls");
    const StringS ConfigVar("revert_digital_alignment_fix");
    bool revert_digital_alignment_fix(false), bValue(false);
    if (UTL::TestProg.GetConfigVariableValue(SectionName, ConfigVar, bValue)) {
        revert_digital_alignment_fix = bValue;
    }
    LTXC::Core::Resource dpinRsrcs(LTXC::Core::Resource("DD1096"));
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());
    for (LTXC::Core::SlotRsrcIter sItr(dpinRsrcs); !sItr.atEnd(); ++sItr) {
        int slot = (*sItr).getSlotId();
        LTXC::Core::Instrument *instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if (instr) {
            LTXC::Core::RegisterBus &dmdBus(instr -> getRegisterBusByName("DmdBus"));
            reg.setRegisterBus(dmdBus);
            using namespace LTXC::PHX_DPIN96::DMD::DPIN96_VMC_32MEG;
            reg.write(PAT_TRG_DLY_0, (revert_digital_alignment_fix ? 0x40 : 0x60)); // VMC0 - enable / disable Pin Trigger Delay alignment with Pattern Trigger (from H/W Engr.), Default: dly=7, eneva=false
            reg.write(PAT_TRG_DLY_1, (revert_digital_alignment_fix ? 0x40 : 0x60)); // VMC1 - Pin Trigger Delay alignment with Pattern Trigger (from H/W Engr.), Default: dly=7, eneva=false

            LTXC::Core::RegisterBus &seg1Bus(instr -> getRegisterBusByName("Seg1"));
            reg.setRegisterBus(seg1Bus);
            using namespace LTXC::PHX_DPIN96::SEG1::CPID;
            reg.write(EVTRG_DLY, (EVTRG_DLY_ENEVA_WE | ((revert_digital_alignment_fix ? 0 : 1) << EVTRG_DLY_ENEVA_OFFSET)));  // enable/disable
        }
    }
}

void DIGITAL_D96_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  // need process event here? or in specialized idrivers dpin96_digital? or both
  if (event == UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD) {
    // this event is transmitted before instrument is created
    // Calling WF compiler manager to create translation table
    DMD_WFCManager::Instance()->Config(false /*Num16MBoards>0*/, 0 /*hwTypeDD1096_16*/, Num32MBoards > 0, hwTypeDD1096_32, Num64MBoards > 0, hwTypeDD1096_64);
    DMD_PatternAllocator::Instance()->Config(Num32MBoards, Num64MBoards, 0);
    return;
  }
  // Note that we are not using m_instrument here, because after the
  // UTL_DRIVER_EVENT_PROGRAM_PINMAP event the instrument pointers will change
  // and that will cause a crash if we save and use a pointer to invalid space.
  CSCInstrumentType * instrument = UTL_DMDGetInstrumentType(DMD_TYPE);

  if (!instrument)
    return; // resources not used (not created): nothing to do

  // dpin96_digital calls diamond service calls for each event.
  switch(event) {
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    // check for valid DPIN96 FPGA versions on boards used in loaded program
    try {
        CSCInstrumentManager::getIMInstance()->validateDPIN96FPGAVersions();
        EnableDisableDigitalAlignmentFix();
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    D96_CAL_FIXTURE::VerifyFixtureCal();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    DMD_WFCManager::Instance()->eot();
    CSCInstrumentManager::getIMInstance()->stopSequencer();
    DMD_SyncRefCache::Instance().Init();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    DMD_ScanSetup::clearScanSetups();
    m_instrument = NULL;
    break;
  default:
    break;
  }
}


// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_type_d96_digital_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new DIGITAL_D96_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}
