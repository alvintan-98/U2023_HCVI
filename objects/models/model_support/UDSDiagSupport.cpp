/////////////////////////////////////////////////////////////////////////////////////////////
// DiagSupportLib - library to support porting legacy diags into the unison diag
// environment.
// 
// LTXC::DCVAPI::DiagSupportAPI is the part of the library exposed to 3rd party developers.
// The internal class DiagSupportLib is derived from LTXC::DCVAPI::DiagSupportAPI
// so the internal developers have access to all APIs through DiagSupportLib
// 
// This class exists to give legacy diagnostics access to the diag
// task list in shared memory WITHOUT having to link in a bunch of unison structures
// that might cause issues with compilation, linking, namespace collisions, etc.
// 
#include "UDSDiagSupport.h"
#include "UDSTask.h"
#include "UTL_UDSTaskDescription.h"


#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"

#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include <algorithm>
#include <set>
#include <boost/lexical_cast.hpp>

#include "RunTimeData.hxx"  //For DiagBreakpoint

using namespace UDS;
using namespace UTL;

////////////////////////////////////////////////////////////////////////
// ====== Implementation of LTXC::DCVAPI::DiagSupportAPI class ========

namespace LTXC
{

namespace DCVAPI
{

bool DiagSupportAPI::IsUDSProgram()
{
  return (!tr_sp) ? false : tr_sp->IsUDSProgram();
}

bool DiagSupportAPI::GetTargetLocation(std::vector<int> &iSlot)
{
    iSlot.clear();

    //Get pins to test and stuff the slot vectors
    utl_IPinML pinList = UDSTask::GetTaskConfiguredPins();
    for (utl_IPinMLIter pinListIter = pinList.Begin(); !pinListIter.End(); pinListIter++)
    {
       int curSlot =  (*pinListIter).GetBoardSlot();
       //Is this slot in our list?  If not, add it
       if (iSlot.end() == std::find(iSlot.begin(), iSlot.end(), curSlot))
       {
           iSlot.push_back(curSlot);
       }
    }
    return true;
}

// Return the target pin list for the current diagnostic task
UTL::PinML const & DiagSupportAPI::GetPinML()
{
	//Get pins to test and stuff the slot vectors
	utl_IPinML pinList = UDSTask::GetTaskConfiguredPins();
	int pgid = pinList.GetPgid();
	static PinML const pins = UTL_GetPinMLFromPgid(pgid);

	return pins;
}

// Former static DiagSupportLib::currentSlot supporting 
// GetSlotNumber() SetSlotNumber() methods was moved from the class
// to global scope for not to expose it to 3rd party.
static int gs_currentSlot = -1;


int DiagSupportAPI::GetSlotNumber()
{
    return gs_currentSlot;
}


void DiagSupportAPI::SetSlotNumber( int slot )
{
    gs_currentSlot = slot;
}


std::vector<int> DiagSupportAPI::GetSlotVector ()
{
    std::vector<int> slot;
    DiagSupportAPI::GetTargetLocation(slot);
    return slot;
}


bool DiagSupportAPI::DiagUserReset (void)
{
    bool rval = false;
    if (tr_sp && (tr_sp->reset_flag != EVs_RUN_MODE))
        rval = true;

    return rval;
}

const char *DiagSupportAPI::GetExternalName()
{
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    static StringS externalName("");
    if (currentTask)
        externalName = currentTask->GetExternalName ();
    return ((const char *)externalName);
}

const char *DiagSupportAPI::GetInternalName()
{
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    static StringS internalName("");
    if (currentTask)
        internalName = currentTask->GetInternalName ();
    return ((const char *)internalName);
}

const char *DiagSupportAPI::GetDescription()
{
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    static StringS description("");
    if (currentTask)
        description = currentTask->GetDescription ();
    return ((const char *)description);
}

bool DiagSupportAPI::GetTaskParameter( // will return true if found
                                       const char * Name,        // parameter Name
                                       int &Value,            // returned value
                                       int Default)       // (Default) value
{
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    IntS ValueS(Default);
    if (currentTask)
        rval = currentTask->GetTaskParameter (StringS(Name), ValueS, IntS(Default));
    Value = ValueS;
    return rval;
}

bool DiagSupportAPI::GetTaskParameter( // will return true if found
                                       const char * Name,        // parameter Name
                                       unsigned int &Value,       // returned value
                                       unsigned int Default)   // (Default) value
{   
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    UnsignedS ValueS(Default);
    if (currentTask)
        rval = currentTask->GetTaskParameter (StringS(Name), ValueS, UnsignedS(Default));
    Value = ValueS;
    return rval;
}

bool DiagSupportAPI::GetTaskParameter( // will return true if found
                                       const char * Name,        // parameter Name
                                       double &Value,          // returned value
                                       double Default)     // (Default) value
{
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    FloatS ValueS(Default);
    if (currentTask)
        rval = currentTask->GetTaskParameter (StringS(Name), ValueS, FloatS(Default));
    Value = ValueS;
    return rval;
}

// Because the returned value strings is a const char *, the caller must copy
// the value to a local buffer after calling GetCharParameter.
bool DiagSupportAPI::GetTaskParameter( // will return true if found
                                       const char * Name,        // parameter Name
                                       const char * &Value,         // returned value
                                       const char * Default)    // (Default) value
{
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    static StringS ValueS("");
    ValueS = Default;
    if (currentTask)
        rval = currentTask->GetTaskParameter (StringS(Name), ValueS, StringS(Default));
    Value = ValueS;
    return rval;
}

bool DiagSupportAPI::GetTaskParameter( // will return true if found
                                       const char * Name,      // parameter name
                                       bool &Value,           // returned value
                                       const bool Default)      // default value
{
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    BoolS ValueS(Default);
    if (currentTask)
        rval = currentTask->GetTaskParameter (StringS(Name), ValueS, BoolS(Default));
    Value = ValueS;
    return rval;
}

bool DiagSupportAPI::AddCharParameter(    // will return true if successful
                                          const char * Name,        // name of parameter
                                          const char * Desc,        // description of parameter
                                          int Default)    // what a clear in GUI will use
{
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    if (currentTask)
        return currentTask->AddCharParameter (StringS(Name), StringS(Desc), IntS(Default));
    return false;
}

bool DiagSupportAPI::AddCharParameter(    // will return true if successful
                                          const char * Name,        // name of parameter
                                          const char * Desc,        // description of parameter
                                          unsigned int Default)    // what a clear in GUI will use
{
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    if (currentTask)
        return currentTask->AddCharParameter (StringS(Name), StringS(Desc), UnsignedS(Default));
    return false;
}

bool DiagSupportAPI::AddCharParameter(    // will return true if successful
                                          const char * Name,        // name of parameter
                                          const char * Desc,        // description of parameter
                                          double Default)    // what a clear in GUI will use
{
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    if (currentTask)
        return currentTask->AddCharParameter (StringS(Name), StringS(Desc), FloatS(Default));
    return false;
}

bool DiagSupportAPI::AddCharParameter(    // will return true if successful
                                          const char * Name,        // name of parameter
                                          const char * Desc,        // description of parameter
                                          const char * Default)    // what a clear in GUI will use
{
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    if (currentTask)
        return currentTask->AddCharParameter (StringS(Name), StringS(Desc), StringS(Default));
    return false;
}

bool DiagSupportAPI::AddCharParameter(    // will return true if successful
                                          const char * Name,        // name of parameter
                                          const char * Desc,        // description of parameter
                                          bool Default)    // what a clear in GUI will use
{
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    if (currentTask)
        return currentTask->AddCharParameter (StringS(Name), StringS(Desc), BoolS(Default));
    return false;
}

bool DiagSupportAPI::GetCharParameter(   // will return true if found
                                         const char * Name,        // parameter name
                                         int &Value)                // returned value
{
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    IntS ValueS;
    if (currentTask)
        rval = currentTask->GetCharParameter (StringS(Name), ValueS);

    Value = ValueS;

    return rval;
}

bool DiagSupportAPI::GetCharParameter(   // will return true if found
                                         const char * Name,        // parameter name
                                         unsigned int &Value)           // returned value
{
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    UnsignedS ValueS;
    if (currentTask)
        rval = currentTask->GetCharParameter (StringS(Name), ValueS);

    Value = ValueS;

    return rval;
}

bool DiagSupportAPI::GetCharParameter(   // will return true if found
                                         const char * Name,        // parameter name
                                         double &Value)              // returned value
{
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    FloatS ValueS;
    if (currentTask)
        rval = currentTask->GetCharParameter (StringS(Name), ValueS);

    Value = ValueS;

    return rval;
}

bool DiagSupportAPI::GetCharParameter(   // will return true if found
                                         const char * Name,        // parameter name
                                         bool &Value)              // returned value
{
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    BoolS ValueS;
    if (currentTask)
        rval = currentTask->GetCharParameter (StringS(Name), ValueS);

    Value = ValueS;

    return rval;
}

// Because the returned value strings is a const char *, the caller must copy
// the value to a local buffer after calling GetCharParameter.
bool DiagSupportAPI::GetCharParameter(   // will return true if found
                                         const char * Name,        // parameter name
                                         const char * &Value)      // returned value
{
    bool rval = false;
    static StringS ValueS("");
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    if (currentTask)
         rval = currentTask->GetCharParameter (StringS(Name), ValueS);
    Value = ValueS;
    return rval;
}

bool DiagSupportAPI::GetCharParamType(   // will return true if found
                             const char * Name,       // parameter name
                             int &type)               // returned type
{
    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    SV_TYPE uType(SV_INT);
    if (currentTask)
        rval = currentTask->GetCharParamType (StringS(Name), uType);
    type = static_cast<int>(uType);
    return rval;
}
                             

const char *DiagSupportAPI::GetAttributes()
{
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    static StringS attributes("");
    if (currentTask)
        attributes = currentTask->GetAttributes();
    return ((const char *)attributes);
}



bool DiagSupportAPI::GetFactoryMode()          // OpVar FactoryMode is on/off
{
    return UDSTask::GetFactoryMode();
}










} // end of namespace DCVAPI

} // end of namespace LTXC



////////////////////////////////////////////////////////////////
// ====== Implementation of ::DiagSupportLib class ============

UDS::DiagRoles DiagSupportLib::GetUserRole()     // user role being used
{
    UDS::DiagRoles role = (UDS::DiagRoles)UDSTask::GetUserRole();
    return role;
}

UDS::DlogLevel DiagSupportLib::GetDlogLevel()    // Datalog collection
{
    UDS::DlogLevel level = (UDS::DlogLevel)UDSTask::GetDlogLevel();
    return level;
}

bool DiagSupportLib::GetBinaryDlog()        // Dlog to STDF
{
    return UDSTask::GetBinaryDlog();
}

bool DiagSupportLib::GetHaltOnFail()        // halt execution on fail
{
    return UDSTask::GetHaltOnFail();
}

bool DiagSupportLib::GetBreakOnFail()       // break on fail enable
{
    return UDSTask::GetBreakOnFail();
}

bool DiagSupportLib::GetBreakOnTask()
{
    return UDSTask::GetBreakOnTask();
}

std::string DiagSupportLib::GetBreakOnTestID()     // break on TestID mumber string
{
    std::string testID = (const char *)(UDSTask::GetBreakOnTestID());
    return testID;
}

bool DiagSupportLib::GetBreakEnable()         // breakEnable on/off
{
    return UDSTask::GetBreakEnable();
}

double DiagSupportLib::GetBreakOnPercentLimits() // break when measurement value is > the percentage value
{
    return UDSTask::GetBreakOnPercentLimits();
}

unsigned DiagSupportLib::GetLoopCount()     // running loop count
{
    return UDSTask::GetLoopCount();
}

void DiagSupportLib::LaunchDiagBreakTool(const char *bpText, const evR_DiagLoopDef *loopDefs, const int& loopSize)
{
    // Make sure to launch the correct breaktool for diag
    if (!loopDefs || (loopSize <= 0))
        EV_CURTP->SetDiagBreakpoint();

    ev_RunTime.DiagBreakpoint (bpText, loopDefs, loopSize);
}

//EV_Pgid DiagSupportLib::GetTaskTestPins()
int DiagSupportLib::GetTaskTestPins()
{
   //NOTE: The pin group is being returned as an int so we don't
   //have any enVision/UTL types defined in the class interface.
   //The conversion back to the desired pin type is made by the

  const utl_IPinML tempPin = UDSTask::GetTaskFilteredPins();
  return (int)tempPin.GetPgid() ;
}

namespace LTXC
{
namespace DCVAPI
{

bool DiagSupportAPI::GetTaskLimits(             // will return true if found
        const char *Name,      // Limit Name
        int &Expected,         // Expected value
        int &LoLimit,          // Low limit value
        int &HiLimit,          // High limit value
        const int &ExDef,      // Expect default value
        const int &LoDef,      // Low default value
        const int &HiDef)      // High default value
{
    IntS ExpectedU(ExDef),    LoLimitU(LoDef), HiLimitU(HiDef);
    IntS ExpectedDefU(ExDef), LoDefU(LoDef),   HiDefU(HiDef);

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();

    if (currentTask) {
        rval = currentTask->GetTaskLimits(Name,
            ExpectedU,    LoLimitU, HiLimitU,
            ExpectedDefU, LoDefU,   HiDefU);
    }

    Expected = ExpectedU;
    LoLimit = LoLimitU;
    HiLimit = HiLimitU;

    return rval;
}

bool DiagSupportAPI::GetTaskLimits(             // will return true if found
        const char *Name,           // Limit Name
        unsigned &Expected,         // Expected value
        unsigned &LoLimit,          // Low limit value
        unsigned &HiLimit,          // High limit value
        const unsigned &ExDef,      // Expect default value
        const unsigned &LoDef,      // Low default value
        const unsigned &HiDef)      // High default value
{
    UnsignedS ExpectedU(ExDef),    LoLimitU(LoDef), HiLimitU(HiDef);
    UnsignedS ExpectedDefU(ExDef), LoDefU(LoDef),   HiDefU(HiDef);

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();

    if (currentTask) {
        rval = currentTask->GetTaskLimits(Name,
            ExpectedU,    LoLimitU, HiLimitU,
            ExpectedDefU, LoDefU,   HiDefU);
    }

    Expected = ExpectedU;
    LoLimit = LoLimitU;
    HiLimit = HiLimitU;

    return rval;
}

bool DiagSupportAPI::GetTaskLimits(             // will return true if found
        const char *Name,         // Limit Name
        double &Expected,         // Expected value
        double &LoLimit,          // Low limit value
        double &HiLimit,          // High limit value
        const double &ExDef,      // Expect default value
        const double &LoDef,      // Low default value
        const double &HiDef)      // High default value
{
    FloatS ExpectedU(ExDef),    LoLimitU(LoDef), HiLimitU(HiDef);
    FloatS ExpectedDefU(ExDef), LoDefU(LoDef),   HiDefU(HiDef);

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();

    if (currentTask) {
        rval = currentTask->GetTaskLimits(Name,
            ExpectedU,    LoLimitU, HiLimitU,
            ExpectedDefU, LoDefU,   HiDefU);
    }

    Expected = ExpectedU;
    LoLimit = LoLimitU;
    HiLimit = HiLimitU;

    return rval;
}

bool DiagSupportAPI::GetTaskLimits(             // will return true if found
        const char *Name,              // Limit Name
        std::string &Expected,         // Expected value
        std::string &LoLimit,          // Low limit value
        std::string &HiLimit,          // High limit value
        const std::string &ExDef,      // Expect default value
        const std::string &LoDef,      // Low default value
        const std::string &HiDef)      // High default value
{
    StringS ExpectedU(ExDef.c_str()),    LoLimitU(LoDef.c_str()), HiLimitU(HiDef.c_str());
    StringS ExpectedDefU(ExDef.c_str()), LoDefU(LoDef.c_str()),   HiDefU(HiDef.c_str());

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();

    if (currentTask) {
        rval = currentTask->GetTaskLimits(Name,
            ExpectedU,    LoLimitU, HiLimitU,
            ExpectedDefU, LoDefU,   HiDefU);
    }

    Expected = (const char*)ExpectedU;
    LoLimit = (const char*)LoLimitU;
    HiLimit = (const char*)HiLimitU;

    return rval;
}


bool DiagSupportAPI::GetTaskLimits(             // will return true if found
        const char *Name,      // Limit Name
        int &Condition,        // Condition value
        int &Expected,         // Expected value
        int &LoLimit,          // Low limit value
        int &HiLimit,          // High limit value
        const int &CondDef,    // Condition Default value
        const int &ExDef,      // Expect default value
        const int &LoDef,      // Low default value
        const int &HiDef)      // High default value
{
    IntS ConditionU(CondDef),    ExpectedU(ExDef),    LoLimitU(LoDef), HiLimitU(HiDef);
    IntS ConditionDefU(CondDef), ExpectedDefU(ExDef), LoDefU(LoDef),   HiDefU(HiDef);

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();

    if (currentTask) {
        rval = currentTask->GetTaskLimits(Name,
            ConditionU,    ExpectedU,    LoLimitU, HiLimitU,
            ConditionDefU, ExpectedDefU, LoDefU,   HiDefU);
    }

    Condition = ConditionU;
    Expected = ExpectedU;
    LoLimit = LoLimitU;
    HiLimit = HiLimitU;

    return rval;
}

bool DiagSupportAPI::GetTaskLimits(             // will return true if found
        const char *Name,        // Limit Name
        unsigned &Condition,        // Condition value
        unsigned &Expected,         // Expected value
        unsigned &LoLimit,          // Low limit value
        unsigned &HiLimit,          // High limit value
        const unsigned &CondDef,    // Condition Default value
        const unsigned &ExDef,      // Expect default value
        const unsigned &LoDef,      // Low default value
        const unsigned &HiDef)      // High default value
{
    UnsignedS ConditionU(CondDef),    ExpectedU(ExDef),    LoLimitU(LoDef), HiLimitU(HiDef);
    UnsignedS ConditionDefU(CondDef), ExpectedDefU(ExDef), LoDefU(LoDef),   HiDefU(HiDef);

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();

    if (currentTask) {
        rval = currentTask->GetTaskLimits(Name,
            ConditionU,    ExpectedU,    LoLimitU, HiLimitU,
            ConditionDefU, ExpectedDefU, LoDefU,   HiDefU);
    }

    Condition = ConditionU;
    Expected = ExpectedU;
    LoLimit = LoLimitU;
    HiLimit = HiLimitU;

    return rval;
}

bool DiagSupportAPI::GetTaskLimits(             // will return true if found
        const char *Name,         // Limit Name
        double &Condition,        // condition value
        double &Expected,         // Expected value
        double &LoLimit,          // Low limit value
        double &HiLimit,          // High limit value
        const double &CondDef,    // condition default value
        const double &ExDef,      // Expect default value
        const double &LoDef,      // Low default value
        const double &HiDef)      // High default value
{
    FloatS ConditionU(CondDef),    ExpectedU(ExDef),    LoLimitU(LoDef), HiLimitU(HiDef);
    FloatS ConditionDefU(CondDef), ExpectedDefU(ExDef), LoDefU(LoDef),   HiDefU(HiDef);

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();

    if (currentTask) {
        rval = currentTask->GetTaskLimits(Name,
            ConditionU,    ExpectedU,    LoLimitU, HiLimitU,
            ConditionDefU, ExpectedDefU, LoDefU,   HiDefU);
    }

    Condition = ConditionU;
    Expected = ExpectedU;
    LoLimit = LoLimitU;
    HiLimit = HiLimitU;

    return rval;
}

bool DiagSupportAPI::GetTaskLimits(             // will return true if found
        const char *Name,              // Limit Name
        std::string &Condition,        // condition value
        std::string &Expected,         // Expected value
        std::string &LoLimit,          // Low limit value
        std::string &HiLimit,          // High limit value
        const std::string &CondDef,    // condition default value
        const std::string &ExDef,      // Expect default value
        const std::string &LoDef,      // Low default value
        const std::string &HiDef)      // High default value
{
    StringS ConditionU(CondDef.c_str()),    ExpectedU(ExDef.c_str()),    LoLimitU(LoDef.c_str()), HiLimitU(HiDef.c_str());
    StringS ConditionDefU(CondDef.c_str()), ExpectedDefU(ExDef.c_str()), LoDefU(LoDef.c_str()),   HiDefU(HiDef.c_str());

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();

    if (currentTask) {
        rval = currentTask->GetTaskLimits(Name,
            ConditionU,    ExpectedU,    LoLimitU, HiLimitU,
            ConditionDefU, ExpectedDefU, LoDefU,   HiDefU);
    }

    Condition = (const char*)ConditionU;
    Expected = (const char*)ExpectedU;
    LoLimit = (const char*)LoLimitU;
    HiLimit = (const char*)HiLimitU;

    return rval;
}

bool DiagSupportAPI::GetPWLTaskLimits(
    const std::string &BaseLimitName,  // Limit BaseName for BaseLimitName_N number of conditions. Limit names are BaseLimitName_LIM<1..N>
    const double XVal,              // Get Limit at XVal
    double &Expected,               // Expected value
    double &LoLimit,                // Low limit returned value
    double &HiLimit,                // High limit returned value
    const double ExDef,             // Expect default value
    const double LoDef,             // Low default value
    const double HiDef)             // High default value
{
#if 0
    FloatS ExpectedS(ExDef),    LoLimitS(LoDef), HiLimitS(HiDef);
    FloatS ExpectedDefS(ExDef), LoDefS(LoDef),   HiDefS(HiDef);
    StringS BaseLimNameS(BaseLimitName.c_str());
    FloatS XValS(XVal);

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();
    const DCVBase *dcvTask = dynamic_cast<const DCVBase *>(currentTask);

    if (currentTask) {
        rval = dcvTask->GetPWLTaskLimits(BaseLimNameS, XValS,
            ExpectedS,    LoLimitS, HiLimitS,
            ExpectedDefS, LoDefS,   HiDefS);
    }

    Expected = static_cast<double>(ExpectedS);
    LoLimit = static_cast<double>(LoLimitS);
    HiLimit = static_cast<double>(HiLimitS);

    return rval;
#endif

    bool rtnStatus = true;
    bool getStatus = false;
    std::string LimitSuffix = "_LIM";
    std::string NSuffix = "_N";
    int N = 0;
    std::string NumberOfPointsName = BaseLimitName+NSuffix;

    Expected = ExDef;
    LoLimit = LoDef;
    HiLimit = HiDef;

    std::string InternalTaskName = GetInternalName();

    // get N from the Global Task List
    rtnStatus &= getStatus = GetTaskParameter( NumberOfPointsName.c_str(), N, N);
    if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Parameter: " << NumberOfPointsName << " not in Global Task List." << endl;
    if( N>=2 )
    {
        FloatS2D PointsArrays( int(N), int(4) );
        double X=0.0, Y=0.0, L=0.0, H=0.0;
        for( int ipoint=0; ipoint<N;ipoint++)
        {
            int limNum = ipoint+1;

            // get limits Y, L, H from Global Task List
            X=0.0, Y=0.0, L=0.0, H=0.0;
            std::string limitName(BaseLimitName+LimitSuffix+boost::lexical_cast<std::string>(limNum));
            rtnStatus &= getStatus = GetTaskLimits(limitName.c_str(), X, Y, L, H, X, Y, L, H);
            if( getStatus==false) cout << "Internal Error:  Task: " << InternalTaskName << " Limit: " << limitName << " not in Global Task List." << endl;

            PointsArrays[ipoint][0] = X;
            PointsArrays[ipoint][1] = Y;
            PointsArrays[ipoint][2] = L;
            PointsArrays[ipoint][3] = H;
            //cout << "X,Y,L,H = " << X << ", " << Y << ", " << L << ", " << H <<  endl;
        } // for

        int ipoint1=0;
        int ipoint2=0;
        int i=0;
        for( i=0; i<N; i++)
        {
            if( XVal < PointsArrays[i][0] )// X value
                break;
        }
        if( i==0 )
        {
            ipoint1=0; ipoint2=1;
        }
        else if( i>=N )
        {
            ipoint1=N-2; ipoint2=N-1;
        }
        else
        {
            ipoint1=i-1; ipoint2=i;
        }
        //cout << "point 1, 2 = " << ipoint1 << ", " << ipoint2 << endl;

        // calculate Y, H, and L based on lines between point1 and point2
        double deltaX = PointsArrays[ipoint2][0]-PointsArrays[ipoint1][0]; // X2-X1
        double deltaY = PointsArrays[ipoint2][1]-PointsArrays[ipoint1][1]; // Y2-Y1
        double deltaL = PointsArrays[ipoint2][2]-PointsArrays[ipoint1][2]; // L2-L1
        double deltaH = PointsArrays[ipoint2][3]-PointsArrays[ipoint1][3]; // H2-H1
        double mH = deltaH/deltaX;
        double mL = deltaL/deltaX;
        double mY = deltaY/deltaX;
        double bH = PointsArrays[ipoint1][3] - mH * PointsArrays[ipoint1][0]; // H1-mH*X1
        double bL = PointsArrays[ipoint1][2] - mL * PointsArrays[ipoint1][0]; // L1-mL*X1
        double bY = PointsArrays[ipoint1][1] - mY * PointsArrays[ipoint1][0]; // Y1-mY*X1

        HiLimit = mH * XVal + bH;
        LoLimit = mL * XVal + bL;
        Expected = mY * XVal + bY;

    } // if( N>=2 )

    return( rtnStatus );
}

bool DiagSupportAPI::GetTaskLimitType(const char *Name, int &type)
{
    SV_TYPE typeU = SV_TYPE(0);

    bool rval = false;
    const UDSTask *currentTask = UDSTask::GetCurrentTask();

    if (currentTask) {
        rval = ((UDSTask *)currentTask)->GetTaskLimitType(Name, typeU);
        type = (int)typeU;
    }

    return rval;
}

LTXC::Core::Instrument *DiagSupportAPI::getMainStreet(int module)
{
  Core::Resource handlerRsrc("LoadBoardHandler");
  if (handlerRsrc.empty()) {
    std::cout << "No LoadBoardHandler found" << std::endl;
    return NULL;
  }

  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  Core::Instrument *lbrd = NULL;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  for (Core::SlotRsrcIter sltItr(handlerRsrc); !sltItr.atEnd(); ++sltItr) {
    CommonSys::LoadBoard *lb(dynamic_cast<CommonSys::LoadBoard*> (&sltItr.getInstrument()));
    if (!lb)
      continue; // Can't happen; even a "NotPresent" loadboard is a LoadBoard
    CommonSys::LoadBoard::HwInterface &lbrdIf(lb->getHwInterface());
    int mod;
    translator.systemSlot2physicalCageSlot(lbrdIf.getProvider().getSlotId(), mod);
    if (mod != module)
      continue;

    // Redetect, in case the loadboard(s) were changed recently
    Core::Instrument *inst(&lbrdIf.getHandler());
    CommonSys::LoadBoardHandler *handler(dynamic_cast<CommonSys::LoadBoardHandler*>(inst));
    Core::HWContext::ResourcePusher HandlerPusher(hwc, handlerRsrc);
    handler->initialize(hwc);

    Core::HWContext::ResourcePusher LoadboardPusher(hwc, *sltItr);
    if (lbrdIf.isLbrdPresent(hwc))
      lbrd = lb;
    break;
  }
  if (!lbrd) {
    std::cout << "No loadboard detected for module " << module << std::endl;
    return NULL;
  }

  if (lbrd->getName().find("MAINSTREET") != std::string::npos)  //look for occurrence of substring "MAINSTREET"
    return lbrd;

  std::cout << "Found the wrong loadboard on module " << module << std::endl
            << " Detected: " <<  lbrd->getId() << std::endl
            << " Expected: " << "MAINSTREET" << std::endl;
  return NULL;
}

int DiagSupportAPI::fingerDashNum = 0;

// Check to see if a single unique fingerboard is installed on the Mainstreet
// board.
bool DiagSupportAPI::rightFingerBoard(LTXC::Core::Instrument *mainStreetInstr, int slot, std::string const &fbName)
{
    // If on simulator, return true
    if (Core::TesterBusIf::isSimMode())
        return true;

    int userRole = DiagSupportLib::GetUserRole();
    // Skip fingerboard check if env variable is set and user role is not "PmUser"
    if ((getenv("SKIP_FINGERBOARD_CHECK") != 0) && (userRole != UDS::PM_USER))
    {
        std::cout << "Fingerboard check skipped due to environment variable SKIP_FINGERBOARD_CHECK\n";
        return true;
    }

    CommonSys::LoadBoard *mainStreet(dynamic_cast<CommonSys::LoadBoard*>(mainStreetInstr));
    if (!mainStreet) return false;

  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int module;
  std::ostringstream stm;
  stm << "FingerSlot" << translator.systemSlot2physicalCageSlot(slot, module);
  Core::Instrument::InstrModList modList(mainStreet->getModules());
  for (Core::Instrument::InstrModList::iterator mtr(modList.begin()), mEnd(modList.end()); mtr != mEnd; ++mtr) {
    Core::InstrumentModule *mod(*mtr);
    if (mod->getName() == stm.str()) {
      std::string const &found(mod->getId().getFullName());
      if (fbName == found) {
        //if we find a matching finger board then return true
        //SPR 141940 - read and store finger card dash level.
        fingerDashNum = atoi(mod->getId().variationId().c_str());
#if defined(DEBUG_PRINT)
        std::cout << "dashNum = " << fingerDashNum << std::endl;
#endif
        return true;
      }

      std::cout << "Slot " << slot << " has the incorrect finger board type\n"
                << "    Expected " << fbName << " , found " << found << std::endl;
      return false;
    }
  }
  std::cout << "No Finger Board found for slot " << slot << std::endl;
  return false;
}

// Same general idea as the above rightFingerBoard function, but
// check to see if ANY of the listed fingerboards are installed on the
// Mainstreet board.
bool DiagSupportAPI::rightFingerBoard(LTXC::Core::Instrument *mainStreetInstr,
	int slot, vector<std::string> const &fbNameList)
{
	// If on simulator, return true
	if (Core::TesterBusIf::isSimMode())
		return true;

	int userRole = DiagSupportLib::GetUserRole();
	// Skip fingerboard check if env variable is set and user role is not "PmUser"
	if ((getenv("SKIP_FINGERBOARD_CHECK") != 0) && (userRole != UDS::PM_USER))
	{
		std::cout << "Fingerboard check skipped due to environment variable SKIP_FINGERBOARD_CHECK\n";
		return true;
	}

	CommonSys::LoadBoard *mainStreet(dynamic_cast<CommonSys::LoadBoard*>(mainStreetInstr));
	if (!mainStreet) return false;

	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	int module;
	ostringstream stm;
	stm << "FingerSlot" << translator.systemSlot2physicalCageSlot(slot, module);
	Core::Instrument::InstrModList modList(mainStreet->getModules());
	for (Core::Instrument::InstrModList::iterator mtr(modList.begin()), mEnd(modList.end()); mtr != mEnd; ++mtr) {
		Core::InstrumentModule *mod(*mtr);
		if (mod->getName() == stm.str()) {
			std::string const &found(mod->getId().getFullName());
			vector<std::string>::const_iterator sItr = fbNameList.begin();
			for ( ; sItr != fbNameList.end(); ++sItr) {
				std::string fbName = *sItr;
				if (fbName == found) {
					//if we find a matching finger board then return true
					//SPR 141940 - read and store finger card dash level.
					fingerDashNum = atoi(mod->getId().variationId().c_str());
#if defined(DEBUG_PRINT)
					cout << "dashNum = " << fingerDashNum << endl;
#endif
					return true;
				}
			}  // for sItr

			cout << "Slot " << slot << " has the incorrect finger board type\n"
			     << "    Expected one of ";
			for (sItr = fbNameList.begin(); sItr != fbNameList.end(); ++sItr) {
				cout << *sItr << ", ";
			}
			cout <<	"but found " << found << endl;
			return false;
		}
	}
	cout << "No Finger Board found for slot " << slot << endl;
	return false;
}

const utl_HWAttr DiagSupportAPI::GetTaskAssociatedHWAttr()
{
	utl_HWAttr rval(0);
	const UDSTask *currentTask = UDSTask::GetCurrentTask();
	if (currentTask) {
		rval = currentTask->GetTaskAssociatedHWAttr();
	}
	return rval;
}

// Return a pgid (pin list handle) that matches the Associated Hardware Type
// in the XML Task Description.
const int DiagSupportAPI::GetAssociatedPgid()
{
	int assocPgid = EV_CURTP->GetUDSGlobalOptions()->GetAssociatedHwPinCfg();
	return assocPgid;
}

//#define DCV_DLY_DEBUG 
void DiagSupportAPI::microSecDly(int slotNum, int waitMicroSec)
{
#ifdef DCV_DLY_DEBUG 
    printf("DiagSupportAPI::microSecDly slotNum = %d, delay = %fuS\n", slotNum, waitMicroSec);
#endif
	LTXC::Core::TesterBus::InstrumentTable &iTbl(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable());
	LTXC::Core::Instrument *inst(iTbl.getInstrument(slotNum));
	LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext()); 
	if (inst)
	{
	    const Core::Resource rsrc(inst->getInstrInfo().getRsrcId());
	    LTXC::Core::HWContext::ResourcePusher push(hwc, rsrc);

	    //queue delays for all segments
	    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr)
	    {
#ifdef DCV_DLY_DEBUG 
		printf("DiagSupportAPI::microSecDly Segment = %s\n", segItr->currRegisterBus()->getName(false).c_str());
#endif
		hwc.getRegister().setRegisterBus(*(segItr->currRegisterBus()));
		Core::Register &reg(hwc.getRegister());  //Used for register access
		hwc.usDelay() |= reg.getTag((int)waitMicroSec).get(); 
	    }

	    hwc.usDelay().wait(); 
	}
}

void DiagSupportAPI::microSecDly(const utl_IPinML &iPins, int waitMicroSec)
{
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		const Core::ResourceItem &rItem((*sItr).getFirstResourceItem());
		// need to get the regBus for the current slot & segment
		Core::RegisterBus &regBus(rItem.getRegisterBus());
		reg.setRegisterBus( regBus );
		hwc.usDelay() |= reg.getTag(waitMicroSec).get();
	}
	hwc.usDelay().wait();  // wait for queued delays on all segments
}

void DiagSupportAPI::milliSecDly(int slotNum, double waitMilliSec)
{
	microSecDly(slotNum, (int)(waitMilliSec * 1.0e3));
}

void DiagSupportAPI::milliSecDly(const utl_IPinML &iPins, double waitMilliSec)
{
	microSecDly(iPins, (int)(waitMilliSec * 1.0e3));
}

void DiagSupportAPI::secDly(int slotNum, double waitSec)
{
	microSecDly(slotNum, (int)(waitSec * 1.0e6));
}

void DiagSupportAPI::secDly(const utl_IPinML &iPins, double waitSec)
{
	microSecDly(iPins, (int)(waitSec * 1.0e6));
}

};  // namespace DCVAPI
};  // namespace LTXC

bool DiagSupportLib::GetBoolOpVar( const char *Name)
{
	BoolS rtnBool = false;
struct EVO_Option *opVar;
	// Find OpVar, get Expression, check that it is Boolean and return value
	OpVar BoolOpVar = OpVar::Find( Name );
	if( BoolOpVar.Valid() )
	{
		Expression BoolExpr = BoolOpVar.GetContent();
		VarTypeS BoolVarTye = BoolExpr.GetType();
		if( BoolVarTye == SV_BOOL )
		{
			rtnBool = (BoolExpr.GetBoolValue())[SITE_1];
		}
		else
		{
			rtnBool = false;
		}
	}
	return( rtnBool );
}

const utl_IPinML DiagSupportLib::GetInventoryPins()
{
	const UDSTask *currentTask = UDSTask::GetCurrentTask();
	return ((UDSTask *) currentTask)->GetInventoryPins();
}

const utl_IPinML DiagSupportLib::GetTaskInventoryPins()
{
	const UDSTask *currentTask = UDSTask::GetCurrentTask();
	return ((UDSTask *) currentTask)->GetTaskInventoryPins();
}

const utl_IPinML DiagSupportLib::GetConfiguredPins()
{
	const UDSTask *currentTask = UDSTask::GetCurrentTask();
	return ((UDSTask *) currentTask)->GetConfiguredPins();
}

const utl_IPinML DiagSupportLib::GetTaskConfiguredPins()
{
	const UDSTask *currentTask = UDSTask::GetCurrentTask();
	return ((UDSTask *) currentTask)->GetTaskConfiguredPins();
}


