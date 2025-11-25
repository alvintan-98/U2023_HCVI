// *****************************************************************************
// pd_digital_sync.cpp
// This is the physical driver for the SyncRef API for PD3x instrument.
// *****************************************************************************

#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>
#include <stdio.h>
#include <string>

#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/manager/ThreadInfo.h>
#include <testerbus/resource/SitelessHwResource.h>

#include <config/phx_pd3x/PD3xGlobals.h>
#include <XDB/Phoenix/derived/registers/PHX_PD3x.h>
#include "pd_digital.h"
#include "dev/UTL_ModelSupport.h" // for UTLRuntimeSupport

////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: " <<__FUNCTION__ <<" "
#define cnote  cout<<__FILE__ << ":" << __LINE__ << ": note: "
#define cwarn  cout<<__FILE__ << ":" << __LINE__ << ": warning: "
#define cerr   cout<<__FILE__ << ":" << __LINE__ << ": error: "

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_PD3x;
using namespace SEG1;
using namespace PD3;
using namespace Cosmos;
using namespace std;

namespace
{

UTL_PROPERTY_MANAGER *pMan = NULL;

const unsigned int  maxTriggerNum = 7;

enum
{
    DEBUG_DUMP     = 0x00000001,
    PRINTBACK_ARGS = 0x00000002,
    TRACE_BUS      = 0x00000004,
};

uint32_t debugOptions = 0;

////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for PD3x instrument that supports pattern triggering
utl_HWAttr &GetUtl_HWAttr()
{
    return PD_DIGITAL_DRIVER::GetPDHWAttrFilter();
}

////////////////////////////////////////////////////////////////////////////////
struct BusTracer
{

    bool mIsOwner;
    BusTracer()
    {
        mIsOwner = false;
        if (debugOptions & TRACE_BUS)
        {
            if (!Core::TesterBus::TesterItf::isLoggingOn())
            {
                Core::TesterBus::TesterItf::enableLog();
                mIsOwner = true;
            }
        }
    }
    ~BusTracer()
    {
        if (mIsOwner)
        {
            Core::TesterBus::TesterItf::disableLog();
        }

    }
};

#define USES_BUS_TRACER  BusTracer busTracer

////////////////////////////////////////////////////////////////////////////////
string cmpPathToString(DigitalCmpPathS cmpPath)
{
    switch (cmpPath)
    {
        case DIGITAL_CMP_VOL:
            return "DIGITAL_CMP_VOL";

        case DIGITAL_CMP_VOH:
            return "DIGITAL_CMP_VOH";
    }
    return "?!";
}

////////////////////////////////////////////////////////////////////////////////
string triggerModeToString(DigitalTriggerModeS triggerMode)
{
    switch (triggerMode)
    {
        case DIGITAL_TRIGGER_EDGE: 
            return "DIGITAL_TRIGGER_EDGE";

        case DIGITAL_TRIGGER_PULSE:
            return "DIGITAL_TRIGGER_PULSE";

        case DIGITAL_TRIGGER_LATCH:
            return "DIGITAL_TRIGGER_LATCH";
    }
    return "?!";
}

////////////////////////////////////////////////////////////////////////////////
string edgeTypeToString(EdgeTypeS edgeType)
{
    switch (edgeType)
    {
        case EDGE_RISING:
            return "EDGE_RISING";

        case EDGE_FALLING:
            return "EDGE_FALLING";
    }
    return "?!";
}

////////////////////////////////////////////////////////////////////////////////
void dumpDigitalSyncRefStruct(UTL_DigitalSyncRefStruct* args)
{
    switch (args->Task)
    {
        case SBTask_NOUSED: // task not used
            cout << "SBTask_NOUSED        " << endl;
            break; 

        case SBTask_ConSyncRefs: // task 1 ConnectSyncRefs(Burst) and task 2, ConnectSyncRefs(Pat)
            cout << "SBTask_ConSyncRefs   " << "{ BurstID = " << args->BurstLoaderID << " }" << endl; 
             break;

        case SBTask_ConPinRefTrg: // task 5 ConnectSyncRefTrigger(SyncRef Pin CmpPath EdgeType TriggerMode)
            cout << "SBTask_ConPinRefTrg  {"
                 << " Pin = " << args->Pin
                 << ", SyncRef = " << args->SyncRef
                 << ", CmpPath = " << cmpPathToString(args->CmpPath)
                 << ", EdgeType = " << edgeTypeToString(args->EdgeType)
                 << ", TriggerMode = " << triggerModeToString(args->TriggerMode)
                 << "}"
                 << endl;
            break;

        case SBTask_ConPinRefClk: // task 6 ConnectSyncRefClock(SyncRef Pin CmpPath EdgeType)
            cout << "SBTask_ConPinRefClk  " << endl;
            break; 

        case SBTask_DisconnectAll: // task 7 DisconnectSyncRefs()
            cout << "SBTask_DisconnectAll " << endl;
            break;

        case SBTask_DiscSyncRef: // task 8 DisconnectSyncRef(SyncRef)                                                 
            cout << "SBTask_DiscSyncRef   " << "{ SyncRef = " << args->SyncRef << " }" << endl;
            break;

        case SBTask_ConSyncFlag: // task 9 ConnectFlag(SyncRef Flag)
            cout << "SBTask_ConSyncFlag   " << endl;
            break; 

        case SBTask_DiscSyncFlag: // task 10 DisconnectFlag(SyncRef Flag)
            cout << "SBTask_DiscSyncFlag  " << endl;
            break; 

        case SBTask_ClearLatch: // task 13 ClearSyncRefTriggerLatch(syncRef)
            cout << "SBTask_ClearLatch    " << endl;
            break; 

        case SBTask_GetFlagSyncRef: // task 14 GetFlagSyncRef(flag)
            cout << "SBTask_GetFlagSyncRef" << endl;
            break; 

        case SBTask_Error: // Unsupported
            cout << "SBTask_Error         " << endl;
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
//RegisterBus from segmentId
static RegisterBus* getRegisterBus(int segmentId)
{
    RegisterBus* registerBus = NULL;
    ResourceManager::SegmentGroups::const_iterator it = ResourceManager::Reference().getSegmentGroups().find(segmentId);

    if (it != ResourceManager::Reference().getSegmentGroups().end())
        registerBus = it->second.first;

    return registerBus;
}

////////////////////////////////////////////////////////////////////////////////
static bool hasPD3xPin(const PinM& pin)
{
    utl_IPinML iPins = UTL_GetInternalPinML(pin);
    iPins.SetFilter(GetUtl_HWAttr());
    utl_IPinMLIter iPinIter = iPins.Begin();

    if (!iPinIter.End())
        return true;

    return false;
}

////////////////////////////////////////////////////////////////////////////////
static bool GetSyncRefPatternTriggerAndSyncLine(std::vector<UTL_PatternTrigger> &triggers, std::vector<int> &lines)
{
    utl_HWAttr hwTypes(GetUtl_HWAttr());

    std::vector<std::string> dummy;
    if (!UTL_GetSyncRefPatternTriggerAndSyncLine(hwTypes, triggers, lines, dummy))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ": UTL_GetSyncRefPatternTriggerAndSyncLine failed");
        return false;
    }

    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Enable or disable pattern generation of the sequencer trigger flags
static bool SetTriggerEnable(unsigned int segmentId, unsigned int line, bool state)
{
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    reg.setRegisterBus(*getRegisterBus(segmentId));

    if (line > maxTriggerNum) {
        std::stringstream detail;
        detail << "Invalid Trigger number : " << line << " is greater than maximum triggers avaiable " << maxTriggerNum << ".";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str());
        return false;
    }

     if (state == true)
        reg.write(TRIG_FLG_EN, reg.read(TRIG_FLG_EN) | (1 << line));
     else
        reg.write(TRIG_FLG_EN, reg.read(TRIG_FLG_EN) & (~(1 << line)));

    return true;
}

// *****************************************************************************
//      PinConnection
// *****************************************************************************
struct PinConnection
{
    PinConnection()
    {
        mInUse = false;
        mSite = SITE_1;
        mCmpPath = DIGITAL_CMP_VOL;
        mEdgeType = EDGE_RISING;
        mTriggerMode = DIGITAL_TRIGGER_EDGE;
        mSyncLine = 0;
        mTriggerChannel = -1;
    }

    bool mInUse;
    StringS mSyncRef;
    PinM mPin;
    SITE mSite;
    int mSyncLine;
    int mTriggerChannel;
    DigitalCmpPathS mCmpPath;
    EdgeTypeS mEdgeType;
    DigitalTriggerModeS mTriggerMode;
};

// *****************************************************************************
//      PinConnections
// *****************************************************************************
struct PinConnections: public map<uint32_t, PinConnection>
{
    void dump()
    {
        int no = 1;
        if (size())
        {
            printf("Trigger Pin Connections\n");
            printf("%4s%10s%12s%12s%12s%12s%12s%24s%24s%24s\n", "No", "Segment", "SyncRef", "Pin", "Site", "TrigChan", "SyncLine", "CmpPath", "EdgeType", "TriggerMode");
            printf("%4s%10s%12s%12s%12s%12s%12s%24s%24s%24s\n", "--", "-------", "-------", "---", "----", "--------", "--------", "-------", "--------", "-----------");

            for (iterator it = begin(); it != end(); it++)
            {
                PinConnection& connection = it->second;
                if (connection.mInUse)
                {
                    printf("%4d%10d%12s%12s%12d%12d%12d%24s%24s%24s\n", no, it->first,
                           (const char*) connection.mSyncRef,
                           (const char*) connection.mPin.GetName(),
                           connection.mSite,
                           connection.mTriggerChannel,
                           connection.mSyncLine,
                           cmpPathToString(connection.mCmpPath).c_str(),
                           edgeTypeToString(connection.mEdgeType).c_str(),
                           triggerModeToString(connection.mTriggerMode).c_str());
                }
                else
                {
                    printf("%4d%10s%12s%12s%12s%12s%12s%24s%24s%24s\n", no, "-", "-", "-", "-", "-", "-", "-", "-", "-");
                }
                no++;
            }
            printf("\n");
        }
    }
};

// *****************************************************************************
//      SyncRefs
// *****************************************************************************
struct SyncRefs: public map<string, PinM>
{
    void dump()
    {
        if (size())
        {
            printf("Sync Reference Table\n");
            printf("%4s%12s%12s\n", "No", "SyncRef", "Pin");
            printf("%4s%12s%12s\n", "--", "-------", "---");
            int no = 1;
            for (iterator it = begin(); it != end(); it++)
                printf("%4d%12s%12s\n", no++, it->first.c_str(), (const char*) it->second.GetName());

            printf("\n");
        }
    }
};

// *****************************************************************************
//      PinTriggerDriver
// *****************************************************************************
class PinTriggerDriver
{
public:

    int connect(StringS syncRef, PinM pin, DigitalCmpPathS cmpPath, EdgeTypeS edgeType, DigitalTriggerModeS triggerMode);
    int disconnect(StringS syncRef);
    int disconnectAll();
    static PinTriggerDriver* getInstance();

    void dump()
    {
        mSyncRefs.dump();
        mConnections.dump();
    }
private:
    SyncRefs mSyncRefs;
    PinConnections mConnections;
    PinTriggerDriver()
    {
        // Intentionally left blank
    }
};

////////////////////////////////////////////////////////////////////////////////
PinTriggerDriver* PinTriggerDriver::getInstance()
{
    static PinTriggerDriver* mInstance = new PinTriggerDriver;
    return mInstance;
}

////////////////////////////////////////////////////////////////////////////////
int PinTriggerDriver::connect(StringS syncRef, PinM pin, DigitalCmpPathS cmpPath, EdgeTypeS edgeType, DigitalTriggerModeS triggerMode)
{
    if (debugOptions & DEBUG_DUMP)
    {
        printf("Before Connecting Pin Trigger: %s, %s, %s, %s, %s\n", (const char*) syncRef, (const char*) pin.GetName(), cmpPathToString(cmpPath).c_str(), edgeTypeToString(edgeType).c_str(), triggerModeToString(triggerMode).c_str());
        dump();
    }

    int result = -1;

    IntM1D syncLines(1);
    UTL_GetSyncRefSourceLine(syncRef, pin, syncLines);

    utl_IPinML iPin = UTL_GetInternalPinML(pin);

    utl_IPinMLIter pinItr;
    utl_IRIntM1DIter syncItr(syncLines, pinItr);

    iPin.SetFilter(GetUtl_HWAttr());

    for (pinItr = iPin.Begin(); !pinItr.End(); ++pinItr)
    {

        const utl_PinSRec& pinSrec = *pinItr;
        int segmentId = pinSrec.GetTesterBusResourceItem().getRegisterBus().getUid();
        int triggerChannel = pinSrec.GetBoardChannel() % 80;

        PinConnection& connection = mConnections[segmentId];
        if (connection.mInUse == true && connection.mTriggerChannel != triggerChannel)
        {
            std::stringstream txt;
            txt << "PD digital allows only single active pin-based connection per hardware segment (group of 80 resources). "
                << "Call to pin-based ConnectSyncRefs() detected for SyncRef: " << syncRef << ", Pin: " << pin.GetName() << " for tester resource: " << pin.GetChannelName(pinSrec.GetSite()) << " (Site: " << pinSrec.GetSite()
                << ") while the previous pin connection of SyncRef: " << connection.mSyncRef << ", Pin: " << connection.mPin.GetName() << ", tester resource: " << connection.mPin.GetChannelName(connection.mSite) << " (Site: " << connection.mSite
                << ") was still active. Connection will be made for new SyncRef, which will overwrite the old SyncRef. This could result in spurious trigger event for destination resources connected using old SyncRef."
                << " Note: Use DisconnectSyncRef() or DisconnectSyncRefs() API to disconnect previous pin-based SyncRef connections.";

            UTL_ReportWarning(txt.str().c_str());
        }

        int syncLine = *syncItr;

        if (connection.mInUse != true || connection.mPin != pin || connection.mSyncLine != syncLine || connection.mCmpPath != cmpPath || connection.mEdgeType != edgeType || connection.mTriggerMode != triggerMode)
        {
            unsigned int regValue = 0;

            if (cmpPath == DIGITAL_CMP_VOH) regValue |= TG_COMP_TRIG_CMP;
            if (edgeType == EDGE_RISING) regValue |= TG_COMP_TRIG_POL;

            regValue |= TG_COMP_TRIG_EN_WE | TG_COMP_TRIG_EN | TG_COMP_TRIG_CMP_WE;
            regValue |= triggerChannel;
            regValue |= syncLine << TG_COMP_TRIG_EV_OFFSET;

            Register &reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            reg.setRegisterBus(pinSrec.GetTesterBusResourceItem().getRegisterBus());
            reg.write(TG_COMP_TRIG, TG_COMP_TRIG_EN_WE);

            // Note: Switching the TG_MODE_STB STB field to TMU cause the extra events.
            //       This can be avoided by writing to this register after the write to disable the TRIG_EN
            //       and before the new selection and enable is written. (Refer to SPR158033)

            SitelessHwResource sitelessHwResource;
            sitelessHwResource |= ResourceManager::Reference().getResourceId(pinSrec.GetTesterBusResourceItem().getRegisterBus().getBaseRsrc() + triggerChannel);
            reg.setResource(sitelessHwResource);

            reg.write(TG_COMP_TRIG, regValue);

            connection.mInUse = true;
            connection.mPin = pin;
            connection.mTriggerChannel = triggerChannel;
            connection.mSyncLine = syncLine;
            connection.mCmpPath = cmpPath;
            connection.mEdgeType = edgeType;
            connection.mTriggerMode = triggerMode;
            connection.mSyncRef = syncRef;
            connection.mSite = pinSrec.GetSite();

            mSyncRefs[(string) syncRef] = pin;
        }
    }

    if (debugOptions & DEBUG_DUMP)
    {
        printf("After Connecting Pin Trigger: %s, %s, %s, %s, %s\n", (const char*) syncRef, (const char*) pin.GetName(), cmpPathToString(cmpPath).c_str(), edgeTypeToString(edgeType).c_str(), triggerModeToString(triggerMode).c_str());
        dump();
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
int PinTriggerDriver::disconnect(StringS syncRef)
{
    if (debugOptions & DEBUG_DUMP)
    {
        printf("Before Disconnecting Pin Trigger: Sync Ref =   %s\n", (const char*) syncRef);
        dump();
    }

    int result = -1;

    SyncRefs::iterator it = mSyncRefs.find((string) syncRef);

    if (it != mSyncRefs.end())
    {
        PinM& pin = it->second;

        IntM1D syncLines(1);
        UTL_GetSyncRefSourceLine(syncRef, pin, syncLines);

        utl_IPinML iPin = UTL_GetInternalPinML(pin);

        utl_IPinMLIter pinItr;
        utl_IRIntM1DIter syncItr(syncLines, pinItr);

        iPin.SetFilter(GetUtl_HWAttr());

        for (pinItr = iPin.Begin(); !pinItr.End(); ++pinItr)
        {
            const utl_PinSRec& pinSrec = *pinItr;
            int segmentId = pinSrec.GetTesterBusResourceItem().getRegisterBus().getUid();

            int triggerChannel = pinSrec.GetBoardChannel() % 64;
            int syncLine = *syncItr;

            PinConnection& connection = mConnections[segmentId];

            if (connection.mInUse == true && connection.mPin == pin)
            {
                unsigned int regValue = 0;

                Register &reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
                reg.setRegisterBus(pinSrec.GetTesterBusResourceItem().getRegisterBus());
                regValue |= TG_COMP_TRIG_EN_WE;
                reg.write(TG_COMP_TRIG, regValue);

                connection.mInUse = false;
                result = 0;
            }
        }
        mSyncRefs.erase(it);
    }

    if (debugOptions & DEBUG_DUMP)
    {
        printf("After Disconnecting Pin Trigger: SyncRef = %s\n", (const char*) syncRef);
        dump();
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
int PinTriggerDriver::disconnectAll()
{
    int result = 0;
    if (debugOptions & DEBUG_DUMP)
    {
        printf("Before Disconnecting All Pin Triggers\n");
        dump();
    }

    while (mSyncRefs.size()) {
        StringS syncRef = mSyncRefs.begin()->first.c_str();
        disconnect(syncRef);
    }
    mSyncRefs.clear();

    if (debugOptions & DEBUG_DUMP)
    {
        printf("After Disconnecting All Pin Triggers\n");
        dump();
    }
    return result;
}

// *****************************************************************************
//      PatternTriggerDriver
//          Singleton class
// *****************************************************************************
class PatternTriggerDriver
{
public:
    static PatternTriggerDriver* getInstance();

    void dump();

    int connect(IntS burstLoaderID);
    int disconnect();

private:
    PatternTriggerDriver();
    unsigned int GetActiveSection();

    std::vector<int> mSyncBurstLoaderIDs;
};

////////////////////////////////////////////////////////////////////////////////
PatternTriggerDriver* PatternTriggerDriver::getInstance()
{
    static PatternTriggerDriver* _concurrentCache = NULL;
    return (_concurrentCache ? _concurrentCache : (_concurrentCache = new PatternTriggerDriver()));
}

////////////////////////////////////////////////////////////////////////////////
int PatternTriggerDriver::connect(IntS burstLoaderID)
{

    int loaderId(burstLoaderID);

    if (debugOptions & DEBUG_DUMP)
    {
        printf("Before Connecting Pattern Triggers\n");
        dump();
    }

    // Check for an existing connection on this Burst.
    // If one is found then ignore this request entirely.
    int syncBurstLoaderID = mSyncBurstLoaderIDs[GetActiveSection()];
    if (loaderId == syncBurstLoaderID)
        return 0;

    // Get the current sync ref pattern triggers and lines.
    std::vector<UTL_PatternTrigger> triggers;
    std::vector<int> lines;

    if (!GetSyncRefPatternTriggerAndSyncLine(triggers, lines)) return -1;

    if (debugOptions & DEBUG_DUMP)
    {
        int numLines = lines.size();

        printf("Connecting ...\n");
        printf("%4s%10s%10s%10s%10s\n", "No", "Slot Id", "Segment Id", "Instance", "Line");
        printf("%4s%10s%10s%10s%10s\n", "--", "-------", "----------", "--------", "----");

        for (int i = 0; i < numLines; ++i)
            printf("%4d%10d%10d%10d%10d\n", numLines + 1, triggers[i].slotId, triggers[i].segmentId, triggers[i].instance, lines[i]);

        printf("\n");
    }

    // vector sizes are guaranteed to be the same
    bool pass = true;

    for (int i = 0; i < lines.size(); ++i)
    {
        int line(lines[i]);
        UTL_PatternTrigger trigger(triggers[i]);
        int segmentId(trigger.segmentId);

        if (!SetTriggerEnable(segmentId, line, true)) pass = false;
    }

    if (pass)
        mSyncBurstLoaderIDs[GetActiveSection()] = loaderId;

    if (debugOptions & DEBUG_DUMP)
    {
        printf("After Connecting Pattern Triggers\n");
        dump();
    }

    return 0;
}

////////////////////////////////////////////////////////////////////////////////
int PatternTriggerDriver::disconnect()
{
    if (debugOptions & DEBUG_DUMP)
    {
        printf("Before Disconnecting Pattern Triggers\n");
        dump();
    }

    int syncBurstLoaderID = mSyncBurstLoaderIDs[GetActiveSection()];

    if (syncBurstLoaderID != -1)
    {
        // Get the current PD sync ref pattern triggers and lines.
        std::vector<UTL_PatternTrigger> triggers;
        std::vector<int> lines;

        if (!GetSyncRefPatternTriggerAndSyncLine(triggers, lines)) 
            return -1;

        if (debugOptions & DEBUG_DUMP)
        {
            int numLines = lines.size();

            printf("Disconnecting ...\n");
            printf("%4s%10s%10s%10s%10s\n", "No", "Slot Id", "Segment Id", "Instance", "Line");
            printf("%4s%10s%10s%10s%10s\n", "--", "-------", "----------", "--------", "----");

            for (int i = 0; i < numLines; ++i)
                printf("%4d%10d%10d%10d%10d\n", numLines + 1, triggers[i].slotId, triggers[i].segmentId, triggers[i].instance, lines[i]);

            printf("\n");
        }
        // triggers and lines vector sizes are guaranteed to be the same
        bool pass(true);

        for (int i = 0; i < lines.size(); ++i)
        {
            UTL_PatternTrigger trigger(triggers[i]);
            int line(lines[i]);
            int segmentId(trigger.segmentId);
            if (!SetTriggerEnable(segmentId, line, false))
                pass = false;
        }
        if (pass)
            mSyncBurstLoaderIDs[GetActiveSection()] = -1;
    }

    if (debugOptions & DEBUG_DUMP)
    {
        printf("After Disconnecting Pattern Triggers\n");
        dump();
    }

    return 0;
}

////////////////////////////////////////////////////////////////////////////////
PatternTriggerDriver::PatternTriggerDriver()
{
#if MAKE_PD_DIGITAL // why 16?
#endif // MAKE_PD_DIGITAL
    mSyncBurstLoaderIDs.resize(16, -1);
}

////////////////////////////////////////////////////////////////////////////////
void PatternTriggerDriver::dump()
{
    if (debugOptions & DEBUG_DUMP)
    {
        unsigned int sectionNum = GetActiveSection();
        printf("Pattern Trigger Connections: Active Section number = %d;  BurstLoaderID = %d\n", sectionNum, mSyncBurstLoaderIDs[sectionNum]);
    }
}

////////////////////////////////////////////////////////////////////////////////
unsigned int PatternTriggerDriver::GetActiveSection()
{
    int sectionNum(UTLRuntimeSupport::GetActiveSection());
    sectionNum = (sectionNum < 0) ? 0 : sectionNum;

    if (sectionNum >= mSyncBurstLoaderIDs.size())
    {
        mSyncBurstLoaderIDs.resize(sectionNum + 1, -1);
    }

    return static_cast<unsigned int>(sectionNum);
}

} // namespace

// *****************************************************************************
// Properties classes
// *****************************************************************************

class PD_SB_EXEC: public UTL_PROPERTY_STRUCT
{
public:
    PD_SB_EXEC() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_SB_EXEC, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                                               UTL_PROPERTY_WITHOUT_READ))
    {
        char* str = getenv("PD_SB_EXEC_DEBUG");

        if (str)
        {
            debugOptions = strtol(str, &str, 16);
            if (debugOptions == 0)
                debugOptions = DEBUG_DUMP;
        }
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

////////////////////////////////////////////////////////////////////////////////
bool PD_SB_EXEC::Validate(const UTL_GENERIC_STRUCT & value) const //
{
    IDRIVER_TRACE();
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*) &value);
    bool status = true;
    IntM1D syncLines(1);

    if (debugOptions & PRINTBACK_ARGS)
    {
        cinfo;
        dumpDigitalSyncRefStruct(pValue);
    }

    switch (pValue->Task)
    {
        case SBTask_ConPinRefTrg: // ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TrigMode)
        {
            if (hasPD3xPin(pValue->Pin))
            {
                if (!UTL_GetSyncRefSourceLine(pValue->SyncRef, pValue->Pin, syncLines))
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Invalid SyncRef or Pin passed to ConnectSyncRefTrigger().");
                    status = false;
                }

                if (pValue->TriggerMode != DIGITAL_TRIGGER_PULSE)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Only a TriggerMode of DIGITAL_TRIGGER_PULSE is allowed on ConnectSyncRefTrigger().");
                    status = false;
                }
            }
            break;
        }

        case SBTask_ConSyncRefs:
        case SBTask_DiscSyncRef:
        case SBTask_DisconnectAll:
        break;
    }

    if (!status)
        pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);

    return status;
}

////////////////////////////////////////////////////////////////////////////////
void PD_SB_EXEC::Write(const UTL_GENERIC_STRUCT & value)
{
    USES_BUS_TRACER;

    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*) &value);

    if (debugOptions & PRINTBACK_ARGS)
    {
        cinfo;
        dumpDigitalSyncRefStruct(pValue);
    }

    switch (pValue->Task)
    {
        case SBTask_ConPinRefTrg: // ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TrigMode)
            if(hasPD3xPin(pValue->Pin)){
                PinTriggerDriver::getInstance()->connect(pValue->SyncRef, pValue->Pin, pValue->CmpPath, pValue->EdgeType, pValue->TriggerMode);
            }
        break;

        case SBTask_ConSyncRefs: // ConnectSyncRefs(Burst) and ConnectSyncRefs(Pattern)
            PatternTriggerDriver::getInstance()->connect(pValue->BurstLoaderID);
        break;

        case SBTask_DiscSyncRef: //  DisconnectSyncRef(SyncRef)
            PinTriggerDriver::getInstance()->disconnect(pValue->SyncRef);
        break;

        case SBTask_DisconnectAll: // DisconnectSyncRefs()
        {
            int result = PatternTriggerDriver::getInstance()->disconnect();
            if (result != 0)
            {
                pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);
            }
            PinTriggerDriver::getInstance()->disconnectAll();
            break;
        }
    }
}

// *****************************************************************************
// PD_DIGITAL_DRIVER
// *****************************************************************************
void PD_DIGITAL_DRIVER::InitializeSync()
{
    pMan = GetPropertyManager();
    RegisterProperty(new PD_SB_EXEC());
}

