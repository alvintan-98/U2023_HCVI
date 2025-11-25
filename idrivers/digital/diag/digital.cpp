

///////////////////////////////////////////////////////
//
// DIGITAL APPS DRIVER
//
//
///////////////////////////////////////////////////////

#include <dev/UTLDigitalSupport.h>
#include <tester_config.h>        // defined TOTAL_WAVEFORM_SETS
#include <time.h>       
#include <corelib/caldata/CalFile.h>
#include <dev/UTL_ModelSupport.h>
#include <UTL_ModelInterface.h>
#include "digital.h"    // class def for DIGITAL_DRIVER 
#include "target_name.h"
#include <UTLWaitTimeCollector.h>
#include <iomanip>

#include <algorithm>

using namespace std;

// instantiating static data members from UTLDigitalSupport.h classes
UnsignedM UTL_DigitalSDataStruct::OffsetDefaultValue = 0;
UnsignedM UTL_DigitalSDataStruct::WordCountDefaultValue = 0;
UnsignedM UTL_DigitalSDataStruct::RatioDefaultValue = 1;
UnsignedM UTL_DigitalCReadStruct::OffsetDefaultValue = 0;
UnsignedS UTL_DigitalCReadStruct::WordCountDefaultValue = 0;

const char *DIGITAL_VERSION = BUILD_ID;

UTL_PROPERTY_MANAGER *PMan = NULL;
UTL_PROPERTY_MANAGER *digitalPropertyManager = NULL;
static UTL_DELAY_MANAGER*  DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
// class to store section-specific values across API call boundaries

class SyncRefInfoCache
{
public:
    static SyncRefInfoCache &Instance();

    void Save(UTL_DigitalSyncRefStruct &value);
    DigitalSyncRefInfoStruct Get(const StringS &SyncRef);
    void Delete(const StringS &SyncRef);
    void DeleteAll();
    void Debug(const char* method);

private:
    // Singleton class
    SyncRefInfoCache();
    // destructor intentionally not implemented

    // wrap UTLRuntimeSupport and manage containers
    unsigned int GetActiveSection();

    typedef std::map<StringS, DigitalSyncRefInfoStruct> SyncRefInfoMap;
    typedef std::vector<SyncRefInfoMap *> SyncRefInfoMaps; // indexed by SecNum
    SyncRefInfoMaps syncRefInfoMaps;
};


SyncRefInfoCache &SyncRefInfoCache::Instance()
{
    static SyncRefInfoCache *concurrentCache = new SyncRefInfoCache();

    return *concurrentCache;
}


SyncRefInfoCache::SyncRefInfoCache()
{
    // Presize vector for typical usage
    syncRefInfoMaps.resize(5, NULL);
    for(SyncRefInfoMaps::iterator itr = syncRefInfoMaps.begin(), etr = syncRefInfoMaps.end(); itr!=etr; ++itr)
        *itr = new SyncRefInfoMap;
    Debug("SyncRefInfoCache::SyncRefInfoCache exit");
}

void SyncRefInfoCache::Save(UTL_DigitalSyncRefStruct &value)
{
    SyncRefInfoMap *pMap = syncRefInfoMaps[GetActiveSection()];
    if(pMap) {
        DigitalSyncRefInfoStruct &info(pMap->operator[](value.SyncRef));
        if(value.Task == SBTask_ConPinRefTrg) {
            info.TriggerPin       = value.Pin;
            info.TriggerCmpPath   = value.CmpPath;
            info.TriggerEdgeType  = value.EdgeType;
            info.TriggerMode      = value.TriggerMode;
        }
        else if(value.Task == SBTask_ConPinRefClk) {
            info.ClockPin         = value.Pin;
            info.ClockCmpPath     = value.CmpPath;
            info.ClockEdgeType    = value.EdgeType;
        }
    }
    Debug("SyncRefInfoCache::Save exit");
}

DigitalSyncRefInfoStruct SyncRefInfoCache::Get(const StringS &SyncRef)
{
    Debug("SyncRefInfoCache::Get entry");
    unsigned int secNum(GetActiveSection());
    DigitalSyncRefInfoStruct info; // default constructor initializes
    SyncRefInfoMap::iterator itr = syncRefInfoMaps[secNum]->find(SyncRef);
    if(itr != syncRefInfoMaps[secNum]->end())
        info = itr->second;
    return info;
}

void SyncRefInfoCache::Delete(const StringS &SyncRef)
{
    Debug("SyncRefInfoCache::Delete entry");
    unsigned int secNum(GetActiveSection());
    SyncRefInfoMap::iterator itr = syncRefInfoMaps[secNum]->find(SyncRef);
    if(itr != syncRefInfoMaps[secNum]->end())
        syncRefInfoMaps[secNum]->erase(itr);
    Debug("SyncRefInfoCache::Delete exit");
}

void SyncRefInfoCache::DeleteAll()
{
    Debug("SyncRefInfoCache::DeleteAll entry");
    SyncRefInfoMap *syncRefInfoMap(syncRefInfoMaps[GetActiveSection()]);
    if(syncRefInfoMap)
        syncRefInfoMap->clear();
    Debug("SyncRefInfoCache::DeleteAll exit");
}

unsigned int SyncRefInfoCache::GetActiveSection()
{
    int secNum(UTLRuntimeSupport::GetActiveSection());
    secNum = (secNum < 0) ? 0 : secNum;
    if(secNum >= (int)syncRefInfoMaps.size())
        syncRefInfoMaps.resize(secNum+1, NULL);
    if(!syncRefInfoMaps[secNum])
        syncRefInfoMaps[secNum] = new SyncRefInfoMap;
    return static_cast<unsigned int>(secNum);
}

void SyncRefInfoCache::Debug(const char * method)
{
    static bool debug(getenv("SYNCREF_INFO_DEBUG") != NULL);
    if(!debug) return;
    std::cout << "method " << method << std::endl;
    int i=0;
    for(SyncRefInfoMaps::iterator itr = syncRefInfoMaps.begin(), etr = syncRefInfoMaps.end(); itr!=etr; ++itr) {
        std::cout << "i = " << i++ << ", *itr = " << *itr << std::endl;
        if(*itr) {
            for(SyncRefInfoMap::iterator iitr = (**itr).begin(), eetr = (**itr).end(); iitr!= eetr; ++iitr) {
                std::cout << "  SyncRef = " << iitr->first << std::endl;
                std::cout << "    TriggerPin      = " << iitr->second.TriggerPin      << std::endl;
                std::cout << "    TriggerCmpPath  = " << iitr->second.TriggerCmpPath  << std::endl;
                std::cout << "    TriggerEdgeType = " << iitr->second.TriggerEdgeType << std::endl;
                std::cout << "    TriggerMode     = " << iitr->second.TriggerMode     << std::endl;
                std::cout << "    ClockPin        = " << iitr->second.ClockPin        << std::endl;
                std::cout << "    ClockCmpPath    = " << iitr->second.ClockCmpPath    << std::endl;
                std::cout << "    ClockEdgeType   = " << iitr->second.ClockEdgeType   << std::endl;
            }
        }
    }
}

//
/////////////////////////////////////////////////////////////////
//
// Define the instance of Driver API class
//
// It is through this instance that the user accesses all
// driver methods.
//
// For example user writes :  DIGITAL.GetVal(...)
//

namespace UTL {
  UTL_DIGITAL DIGITAL; // useless since all methods are static be still define for completeness
}

//
/////////////////////////////////////////////////////////////////
//



class DIGITAL_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
public:

    DIGITAL_GDT_Instrument( const char *name, int hw_type )
        : UTL_GDT_INSTRUMENT( name, hw_type )
    { }

    ~DIGITAL_GDT_Instrument()
    { }

    int  OnLoad( void )
    {
        return 0;
    }
    int  OnUnload( void )
    {
        return 0;
    }

    int  Initialize      (void);        
    void GetProperties   (const PinML& pins);
    void CheckProperties (const PinM&  pin);
    void ApplyProperties (const PinM&  pin);
    void DoOperation     (const PinML& pins, int operation);
};


// constructor creates single object 
DIGITAL_DRIVER::DIGITAL_DRIVER() 
    : UTL_DRIVER( DIGITAL_NAME, DIGITAL_VERSION, UTL_DRIVER_TYPE_GENERIC_APPS )
{
}

// this constructor intended for use by the derived diag driver class.
DIGITAL_DRIVER::DIGITAL_DRIVER(UTL_DRIVER_TYPE driver_type)
    : UTL_DRIVER( DIGITAL_NAME, DIGITAL_VERSION, driver_type )
{
}


void DIGITAL_DRIVER::ReceiveMessage(const UTL_DRIVER_MESSAGE& message)
{
    if (message.GetID() == UTL_DRIVER_MESSAGE_DIGITAL_SYNCREF_STATUS_ID)
    {
        const UTL_DRIVER_MESSAGE_DIGITAL_SYNCREF_STATUS& sr_msg = dynamic_cast<const UTL_DRIVER_MESSAGE_DIGITAL_SYNCREF_STATUS&>(message);
        
        StringS syncref = sr_msg.syncref;
        PinM pin(sr_msg.TriggerPin);

        DigitalSyncRefInfoStruct sync_info = DIGITAL.GetSyncRefPinInfo(syncref);
        
        if (!sync_info.TriggerPin.Valid() && (pin != sync_info.TriggerPin)) 
        {
            // The Sync Reference is not connected to digital pins.
            sr_msg.TriggerMode = -1;

        } 
        else 
        {
            sr_msg.TriggerMode = sync_info.TriggerMode;
        }
        
//+         
//+         sr_msg.TriggerPin = sync_info.TriggerPin;
//+         sr_msg.TriggerMode = sync_info.TriggerMode;

    }
}


void DIGITAL_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
    PMan = GetPropertyManager();
    digitalPropertyManager = PMan;

    // Register property names
    // Consider the following rules for calls to missing properties:
    // - UTL_PROPERTY_TYPE_EXTERNAL - causes faults to be generated for non-global drivers;
    // - UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL - causes faults to be generated for global drivers;
    // - UTL_PROPERTY_TYPE_INTERNAL - no faults will be generated.

    // Levels
    RegisterPropertyName( DIGITAL_PR_EXEC_LEVELS,       "EXEC_LEVELS",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_PM1D );
    RegisterPropertyName( DIGITAL_PR_VIL,       "VIL",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VIL);
    RegisterPropertyName( DIGITAL_PR_VIH,       "VIH",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VIH);
    RegisterPropertyName( DIGITAL_PR_VOL,       "VOL",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VOL);
    RegisterPropertyName( DIGITAL_PR_VOH,       "VOH",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VOH);
    RegisterPropertyName( DIGITAL_PR_VOL_HYSTERESIS, "VOL_HYSTERESIS", "V", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName( DIGITAL_PR_VOH_HYSTERESIS, "VOH_HYSTERESIS", "V", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName( DIGITAL_PR_IOL,       "IOL",          "A", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_IOL);
    RegisterPropertyName( DIGITAL_PR_IOLR,      "IOLR",         "A", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_IOL);
    RegisterPropertyName( DIGITAL_PR_IOH,       "IOH",          "A", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_IOH);
    RegisterPropertyName( DIGITAL_PR_IOHR,      "IOHR",         "A", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_IOH);
    RegisterPropertyName( DIGITAL_PR_VREF,      "VREF",         "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_VREF);
    RegisterPropertyName( DIGITAL_PR_RLV,       "RLV",          "OHM", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D );
    RegisterPropertyName( DIGITAL_PR_CLV,       "CLV",          "F", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D );
    RegisterPropertyName( DIGITAL_PR_VCL,       "VCL",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_CLAMP_LO);
    RegisterPropertyName( DIGITAL_PR_VCH,       "VCH",          "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D, PINTYPE_CLAMP_HI);
    RegisterPropertyName( DIGITAL_PR_LVL_INTR, "LVL_INTR",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_MCL_EXEC, "MCL_EXEC",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_MCL_LEVELS, "MCL_LEVELS",  "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_PT_INTR,  "PT_INTR",  "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_DRVMODE,   "DRV_MODE",     "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_CMPMODE,   "CMP_MODE",     "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_LOADMODE,  "LOAD_MODE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    // Note: Usage of DIGITAL_PR_DIFFMODE property has been removed from DIGITAL generic API, but left for internal use by the WFCompiler.
    RegisterPropertyName( DIGITAL_PR_DIFFMODE,  "DIFF_MODE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_DRVSTATE,  "DRV_STATE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_CMPSTATE,  "CMP_STATE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_TESTSTATE,  "TEST_STATE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_TESTPIN,  "TEST_PIN", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_DCL_PATH,  "DCL_PATH", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_ABUS_PATH,  "ABUS_PATH", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_ALL_PATH,  "ALL_PATH", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_LIN_DCL_PATH,  "LIN_DCL_PATH", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    RegisterPropertyName( DIGITAL_PR_CAN_DCL_PATH,  "CAN_DCL_PATH", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D );
    // Levels Digital Type specific properties
    RegisterPropertyName( DIGITAL_PR_DT_MCL_EXEC, "DT_MCL_EXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_CONNECT_SETUP, "CONNECT_SETUP", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // pattern burst properties
    RegisterPropertyName( DIGITAL_PR_BURST_TASK, "BURST_EXEC", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_PB_PAT_START, "PAT_START", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_INT_S );
    RegisterPropertyName( DIGITAL_PR_PB_PAT_RES,        "PAT_RES",      "",   UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_M );
    RegisterPropertyName( DIGITAL_PR_PB_PAT_TASK,       "PAT_TASK",     "",   UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_INT_S );
    RegisterPropertyName( DIGITAL_PR_PB_PAT_STAT,       "PAT_STAT",     "",   UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_M );
    RegisterPropertyName( DIGITAL_PR_PB_PAT_PIN_FAILS,  "PAT_PIN_FAILS",        "",   UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_PB_JSRI,   "JSRI",         "",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRING_M ); // To be removed in U1709

    // pattern burst Digital Type specific properties
    RegisterPropertyName( DIGITAL_PR_DT_PB_WAIT_DONE, "DT_PB_WAIT_DONE", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_PB_CACHE_FC, "DT_PB_CACHE_FC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_S );
    RegisterPropertyName( DIGITAL_PR_DT_PB_SET_JSRI, "DT_PB_SET_JSRI", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_M );
    RegisterPropertyName( DIGITAL_PR_DT_PB_ABORT, "DT_PB_ABORT", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_S );
    RegisterPropertyName( DIGITAL_PR_DT_PB_SET_EXEC_LAST, "DT_PB_SET_EXEC_LAST", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_S );
    RegisterPropertyName( DIGITAL_PR_DT_PB_STARTED, "DT_PB_STARTED", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_S );
    RegisterPropertyName( DIGITAL_PR_DT_PB_KAP_RES, "DT_KAP_RES", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_PB_PAT_RES, "DT_PAT_RES", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_PB_PAT_STAT, "DT_PAT_STAT", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_PB_PAT_PIN_FAILS, "DT_PAT_PIN_FAILS", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_CAL_EVENT, "CAL_EVENT", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );

    RegisterPropertyName( DIGITAL_PR_MCL_TIMING,   "MCL_TIMING",  "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // Misc:ModifyLoopCounter properties
    // Misc:ModifyRepeatCounter properties
    RegisterPropertyName( DIGITAL_PR_MC_DATA, "MC_DATA", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);

    // Misc:Digital Type specific properties
    RegisterPropertyName( DIGITAL_PR_DT_MC_DATA, "DT_MC_DATA", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);

    // Flag
    RegisterPropertyName( DIGITAL_PR_FL_FVAL, "FL_FVAL", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_FL_EXEC, "FL_EXEC", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_FL_WVAL, "FL_WVAL", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_FL_GEXEC, "FL_GEXEC", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName( DIGITAL_PR_FL_PCNTR, "FL_PCNTR", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName( DIGITAL_PR_TIMEOUT,  "TIMEOUT", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_S);
    RegisterPropertyName( DIGITAL_PR_INVALID_FLOAT,  "INVALID_FLOAT", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_S);
    RegisterPropertyName( DIGITAL_PR_INVALID_INT,  "INVALID_INT", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_INT_S);
    
    // Flag Digital Type specific properties
    RegisterPropertyName( DIGITAL_PR_DT_FL_FVAL, "DT_FL_FVAL", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_FL_EXEC, "DT_FL_EXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );
    RegisterPropertyName( DIGITAL_PR_DT_FL_WVAL, "DT_FL_WVAL", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_FL_GEXEC, "DT_FL_GEXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName( DIGITAL_PR_DT_FL_PCNTR, "DT_FL_PCNTR", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // Misc:ModifyVectors properties
    RegisterPropertyName( DIGITAL_PR_CF_EXEC, "CF_EXEC", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);   // GD only

    // Misc:Digital Type specific ModifyVectors properties
    RegisterPropertyName( DIGITAL_PR_DT_CF_EXEC, "DT_CF_EXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);

        // DSP : DSP Send properties
    RegisterPropertyName( DIGITAL_PR_DS_PSEND, "DS_PSEND", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);   // GD only
    RegisterPropertyName( DIGITAL_PR_DS_SSEND, "DS_SSEND", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);   // GD only
    RegisterPropertyName( DIGITAL_PR_DS_SDATA, "DS_SDATA", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);   // GD only
    RegisterPropertyName( DIGITAL_PR_DS_START, "DS_START", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);   // GD only
    RegisterPropertyName( DIGITAL_PR_RS_WORD_SIZE, "RS_WORD_SIZE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName( DIGITAL_PR_DS_WORD_SIZE, "DS_WORD_SIZE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    // DSP : DSP Send Digital Type specific properties
    RegisterPropertyName( DIGITAL_PR_DT_DS_PSEND, "DT_DS_PSEND", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DT_DS_SSEND, "DT_DS_SSEND", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DT_DS_SDATA, "DT_DS_SDATA", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DT_DS_START, "DT_DS_START", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
        // DSP : DSP Capture properties
    RegisterPropertyName( DIGITAL_PR_DC_PCAPT, "DC_PCAPT", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);   // GD only
    RegisterPropertyName( DIGITAL_PR_DC_SCAPT, "DC_SCAPT", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);   // GD only
    RegisterPropertyName( DIGITAL_PR_DC_START, "DC_START", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);   // GD only
    RegisterPropertyName( DIGITAL_PR_DC_RCAPT, "DC_RCAPT", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DC_WORDC, "DC_WORDC", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DC_WAIT, "DC_WAIT", "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DC_WORD_SIZE, "DC_WORD_SIZE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    // DSP : DSP Capture Digital Type specific properties
    RegisterPropertyName( DIGITAL_PR_DT_DC_PCAPT, "DT_DC_PCAPT", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DT_DC_SCAPT, "DT_DC_SCAPT", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DT_DC_START, "DT_DC_START", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DT_DC_RCAPT, "DT_DC_RCAPT", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DT_DC_WORDC, "DT_DC_WORDC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only
    RegisterPropertyName( DIGITAL_PR_DT_DC_WAIT, "DT_DC_WAIT", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC); // GD only

    // Sync:Sync Refs / Bus properties
    RegisterPropertyName( DIGITAL_PR_SB_EXEC,   "SB_EXEC",      "",   UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    // Sync:Sync Refs / Bus Digital Type specific properties
    RegisterPropertyName( DIGITAL_PR_DT_SB_EXEC, "DT_SB_EXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );

    // Calibration properties
    RegisterPropertyName( DIGITAL_PR_CAL_FIXTURE, "CAL_FIXTURE",        "",   UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );
    RegisterPropertyName( DIGITAL_PR_CAL_TIMING, "CAL_TIMING",  "", UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_CALFILE_STATUS, "CALFILE_STATUS",  "",   UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );
    RegisterPropertyName( DIGITAL_PR_PHASED_FIXTURE_CAL, "PHASED_FIXTURE_CAL",        "",   UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML );

    // Model Interface properties
    RegisterPropertyName( DIGITAL_PR_BL_TASK, "BL_TASK", "",        UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_PATTERN_TASK, "PATTERN_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_WFCOMPILER_TASK, "WFCOMPILER_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_SS_TASK,  "SS_TASK", "",       UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_MAP_SYNCREFS_TASK, "SYNCREF_MAPPING_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_SEGMENT_CONTEXT, "DIGITAL_SEGMENT_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_PROGRAM_SECTION,       "DIGITAL_PROGRAM_SECTION_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_MASTER_CLOCK, "DIGITAL_MASTER_CLOCK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_S );
    RegisterPropertyName( DIGITAL_PR_AM_AVAIL_CHK, "AM_AVAIL_CHK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_POST_MCL_EXEC, "POST_MCL_ExEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_S );
    RegisterPropertyName( DIGITAL_PR_DT_SPEED_LIC_CHK, "DIGITAL_PR_DT_SPEED_LIC_CHK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_S );

    RegisterPropertyName (DIGITAL_PR_ABUS_CONNECT_QUERY, "ABUS Connect Query",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (DIGITAL_PR_ABUS_CONNECT_SETUP, "ABUS Connect Setup",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    
    RegisterPropertyName( DIGITAL_PR_MUX_PIN_GROUP, "MUX_PIN_GROUP", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    // Model Interface Digital Type specific properties
    RegisterPropertyName( DIGITAL_PR_DT_BURST_TASK, "DT_BURST_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_BL_TASK, "DT_BL_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_PATTERN_TASK, "DT_PATTERN_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_SS_TASK, "DT_SS_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_SR_MAPPING_TASK, "DT_SYNCREF_MAPPING_TASK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );
    RegisterPropertyName( DIGITAL_PR_DT_MASTER_CLOCK, "DT_DIGITAL_MASTER_CLOCK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_FLOAT_S );
    RegisterPropertyName( DIGITAL_PR_DT_MOON_ALIGN_EVENT, "DIGITAL_MOON_ALIGN", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );

    // capture tool support
    RegisterPropertyName( DIGITAL_PR_WFCP_TRI_LEVEL_EXEC, "WFCP_TRI_LEVEL_EXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_WFCP_SCOPE_EXEC, "WFCP_SCOPE_EXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_WFCP_SAVE, "WFCP_SAVE",  "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_WFCP_RESTORE, "WFCP_RESTORE",  "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC);
    RegisterPropertyName( DIGITAL_PR_WFCP_PROGRESS_CALC, "WFCP_PROGRESS_CALC",  "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    // capture tool Digital Type support
    RegisterPropertyName( DIGITAL_PR_DT_WFCP_TRI_LEVEL_EXEC, "DT_WFCP_TRI_LEVEL_EXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_DT_WFCP_SCOPE_EXEC, "DT_WFCP_SCOPE_EXEC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_DT_WFCP_SAVE, "DT_WFCP_SAVE", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName( DIGITAL_PR_DT_WFCP_RESTORE, "DT_WFCP_RESTORE", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
    RegisterPropertyName( DIGITAL_PR_DT_WFCP_PROGRESS_CALC, "DT_WFCP_PROGRESS_CALC", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);

    // HardwareTool support
    RegisterPropertyName( DIGITAL_PR_HWTOOL_EVENT, "HARDWARE_TOOL",     "",   UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRING_S );
    // program section support.
    RegisterPropertyName( DIGITAL_PR_DT_PROGRAM_SECTION, "DT_PROGRAM_SECTION", "",  UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC );

    RegisterPropertyName( DIGITAL_PR_INITIALIZE, "DIGIAL_INITIALIZE", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    RegisterPropertyName( DIGITAL_PR_CLEAR_INSTRUMENT_PTR, "DIGITAL Clear Instrument Pointer",  "",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);

    RegisterPropertyName( DIGITAL_PR_LOAD_CAL, "DIGITAL Load Cal",      "",    UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);

    // DCV Dispatcher
    RegisterPropertyName(DIGITAL_PR_DCV_DISPATCH, "3rd party diag dispatch for DIGITAL", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);      

    // New properties for GX instrument
    RegisterPropertyName(DIGITAL_PR_INSTR_MODE,         "INSTR_MODE", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    // GX instrument properties, which are used for requesting data from GDT
    RegisterPropertyName(DIGITAL_PR_LJC_MODE,      "LJC_MODE",       "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName(DIGITAL_PR_MSP_FRAME_LGTH,"MSP_FRAME_LGTH", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);

    // New property to support freelance Event connection between a pin Comparator and an allocated HW Event Id (backplane wire).
    //  Initially used on the UCST instrument for the global HV-Gate control pin.
    RegisterPropertyName(DIGITAL_PR_PIN_EVENT_TRIGGER_TASK,"Pin Event Trigger Setup", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // GDT support
    RegisterPropertyName(DIGITAL_PR_MEAS_CMP_STATE, "Measured Comparator State", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // Digital Device Setup property
    RegisterPropertyName (DIGITAL_PR_DEVICE_SETUP, "Digital Device Setup",  "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

        //      register the new fangle GDT panel 
        //
    //  RegisterGDTInstrument( new DIGITAL_GDT_Instrument( "DIGITAL" ) );
}


//-------------------------------------------------------------------------------------------------
// DIGITAL_GDT_Instrument Class
//-------------------------------------------------------------------------------------------------

// Create the GDT properties.
// The enumerated lists are supposed to be loaded by the GDT infrastructure
// from the XML files when such a file is selected.
//
int DIGITAL_GDT_Instrument::Initialize ()
{
    // Create and register properties by specifying an ID, name, type, 
    // units, editable flag and optional tool tip and property check flags.
    //
#if 0
    RegisterProperty (VI_GDT_PR_VFORCE,       new UTL_GDT_PROPERTY ("Vforce",       GDT_PROPERTY_TYPE_FLOAT,   "V", true ) );
    RegisterProperty (VI_GDT_PR_CONNECT_PATH, new UTL_GDT_PROPERTY ("Connect Path", GDT_PROPERTY_TYPE_ENUM,   NULL, true ) );

    // Create and register an operation. Again, the ID is passed to the constructor.
    //
    RegisterOperation (VI_GDT_OP_MEASURE, new UTL_GDT_OPERATION ( "Measure" ) );

    // Create and register graphic tags.
    //
    RegisterGraphicTag (VI_GDT_TAG_TEXT1, new UTL_GDT_GRAPHIC_TAG ( "TEXT1", true, COLOR_BLACK ) ); // name, visible, color

    // Register a panel (formerly known as link) by passing an ID, link 
    // name, and optional default leaf XML file name and tab name.
    //
    //
    //  NOTE: No longer done here - now done in the physical driver's Initialize method
    //
    //  RegisterPanel (DIGITAL_GDT_PANEL_MAIN, new UTL_GDT_PANEL ( "Main VI Panel", "DefaultVIMainPanel.xml", "VI" ) );
#endif

    return 0;
}

// Pass the instrument state to the GDT properties.
// The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first 
// active site, but we do not want to impose such a limitation.
// There is a service that can create such a PinML out of an 
// array of tester resources. The pin and data iterators used by the
// driver infrastructure know how to handle such PinMLs.
// All pin-based instrument Get APIs return M1D types and the GDT 
// property Set APIs should accept PinML and M1D types or single-site
// types along with a pin index and a site. The latter can be used also
// for non-pin-based instruments.
// Note that such a call will be made for each hardware type of the pins of
// interest. This is because each hardware type may imply a different set of 
// properties to get. The GDT infrastructure must provide a way for this code
// to find out if a given property is applicable to the hardware type and its
// XML respectively and only then the corresponding instrument APIs should be
// called.
//
void DIGITAL_GDT_Instrument::GetProperties (const PinML& pins)
{
    // Read the data from the driver and pass it to GDT only for the 
    // properties that are valid for the current XML/HW type:
    //
#if 0
    if (PropertyExists(VI_GDT_PR_VFORCE))
    {
        SetPropertyValue (VI_GDT_PR_VFORCE, pins, VI.GetForceV(pins));
    }

    if (PropertyExists (VI_GDT_PR_CONNECT_PATH))
    {
        SetPropertyValue (VI_GDT_PR_CONNECT_PATH, pins, VI.GetConnectPath(pins));
    }

    // A pin site/loop will be necessary if a GUI property will need to be modified 
    // specifically based on M1D date read from the instrument. This can be 
    // graying/ungraying out, recalculation, coloring, etc.
    //
    // This requires the availability of pin/site-based APIs the
    // the GDT instrument and property classes should provide.
    //
    VISomeModeM1D  mode = VI.GetSomeMode(pins);
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        for (int p = 0; p < pins.GetNumberOfPins(); p++)
        {                               
            // Handling the editable control based on another property:
            if (PropertyExists (VI_GDT_PR_SOME_PROPERTY))
            {
                if (mode[*siter][p] == VI_SOME_MODE)
                    SetPropertyEditable (VI_GDT_PR_SOME_PROPERTY, p, *siter, true);
                else
                    SetPropertyEditable (VI_GDT_PR_SOME_PROPERTY, p, *siter, false);
            }

            // If the value of one property depends on another:
            if (PropertyExists (VI_GDT_PR_SOME_PROPERTY))
            {
                if (mode[*siter][p] == VI_SOME_MODE)
                    SetPropertyValue (VI_GDT_PR_SOME_PROPERTY, p, *siter, SomeValue1);
                else
                    SetPropertyValue (VI_GDT_PR_SOME_PROPERTY, p, *siter, SomeValue2);
            }

            // Handling of graphic tags:
            if (GraphicTagExists (VI_GDT_TAG_SOME_TAG))
            {
                if (mode[*siter][p] == VI_SOME_MODE)
                {
                    SetGraphicTagVisible (VI_GDT_TAG_SOME_TAG, p, *siter, true);
                    SetGraphicTagColor (VI_GDT_TAG_SOME_TAG, p, *siter, SOME_COLOR);
                }
                else
                    SetGraphicTagVisible (VI_GDT_TAG_SOME_TAG, p, *siter, false);
            }
        } // end of pin/site loop
#endif
}

// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which 
// are not applied yet and modify them in the GDT. This method does not
// interact with the hardware.
//
void DIGITAL_GDT_Instrument::CheckProperties (const PinM& pin)
{
    // Check if specific properties have new values for the given pin,
    // then modify the data or the state of the related properties 
    // accordigly.
    // If a property does not exist for the given pin 
    // PropertyHasNewValue should return false.
#if 0
    if (PropertyHasNewValue (VI_GDT_PR_SOME_PROPERTY, pin))
        if (GetPropertyValueIntS (VI_GDT_PR_SOME_PROPERTY, pin) == SomeValue)
            SetPropertyValue (VI_GDT_PR_SOME_OTHER_PROPERTY, pin, Value1); 
        else
            SetPropertyValue (VI_GDT_PR_SOME_OTHER_PROPERTY, pin, Value2); 

    if (PropertyHasNewValue (VI_GDT_PR_SOME_PROPERTY, pin))
        if (GetPropertyValueIntS (VI_GDT_PR_SOME_PROPERTY, pin) == SomeValue)
            SetPropertyEditable (VI_GDT_PR_SOME_OTHER_PROPERTY, pin, false); 
        else
            SetPropertyEditable (VI_GDT_PR_SOME_OTHER_PROPERTY, pin, true); 
#endif
}

// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be 
// used for syntax generation, hence the use of the macro.
//
void DIGITAL_GDT_Instrument::ApplyProperties (const PinM& pin)
{
    // For each instrument statement, check if all corresponding 
    // properties exist and if any of them have new values, call the 
    // statement.
#if 0
    if ( PropertyExists (VI_GDT_PR_VFORCE)
         && PropertyExists (VI_GDT_PR_VFORCE_RANGE)
         && (PropertyHasNewValue (VI_GDT_PR_VFORCE, pin) || PropertyHasNewValue (VI_GDT_PR_VFORCE_RANGE, pin)) )
        UTL_GDT_SYNTAX (VI.ForceV, pin, 
                        GetPropertyValueFloatS (VI_GDT_PR_VFORCE, pin), GetPropertyValueFloatS (VI_GDT_PR_VFORCE_RANGE, pin));
        
    // Do the same for enums, getting the value as integer.
    if ( PropertyExists (VI_GDT_PR_CONNECT_PATH)
         && PropertyExists (VI_GDT_PR_CONNECT_MODE)
         && (PropertyHasNewValue (VI_GDT_PR_CONNECT_PATH, pin) || PropertyHasNewValue (VI_GDT_PR_CONNECT_MODE, pin)) )
        UTL_GDT_SYNTAX (VI.Connect, pin, 
                        GetPropertyValueIntS (VI_GDT_PR_CONNECT_PATH, pin), GetPropertyValueIntS (VI_GDT_PR_CONNECT_MODE, pin));
#endif
}

// The purpose of this method is to perform an operation on the given pins.
// Its naturally called for one hardware type at a time since the operation
// buttons are only available in the diagrams and those are hardware type 
// specific.
//
void DIGITAL_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
#if 0
    switch (operation)
    {
        case VI_GDT_OP_INITIALIZE:
            VI.Initialize (pins);
            break;
        case VI_GDT_OP_MEASURE:
            VI.StartMeasure (pins, 
                             GetPropertyValueIntM1D      (VI_GDT_PR_MEASURE_TYPE,    pins),
                             GetPropertyValueFloatM1D    (VI_GDT_PR_MEASURE_RANGE,   pins),
                             GetPropertyValueIntM1D      (VI_GDT_PR_MEASURE_MODE,    pins),
                             GetPropertyValueUnsignedM1D (VI_GDT_PR_MEASURE_SAMPLES, pins),
                             GetPropertyValueFloatM1D    (VI_GDT_PR_MEASURE_DELAY,   pins),
                             GetPropertyValueIntM1D      (VI_GDT_PR_TRIGGER_MODE,    pins));
            break;
    }
#endif
}


//-------------------------------------------------------------------------------------------------
// Variable services
//-------------------------------------------------------------------------------------------------

DigitalBurstModes::
DigitalBurstModes() : IgnoreCount(UTL_VOID), CollectMode(UTL_VOID), CollectSize(UTL_VOID)
{
}

DigitalBurstModes::
DigitalBurstModes(const IntS &ignore_count) : IgnoreCount(ignore_count), CollectMode(UTL_VOID), CollectSize(UTL_VOID)
{
}

DigitalBurstModes::
DigitalBurstModes(const DigitalCollectModeS &collect_mode, const IntS &collect_size) : 
    IgnoreCount(UTL_VOID), 
    CollectMode(collect_mode), 
    CollectSize(collect_size)
{
}

DigitalBurstModes::
DigitalBurstModes(const IntS &ignore_count, const DigitalCollectModeS &collect_mode, const IntS &collect_size) : 
    IgnoreCount(ignore_count), 
    CollectMode(collect_mode), 
    CollectSize(collect_size)
{
}

//-------------------------------------------------------------------------------------------------
// Start of DIGITAL API
//-------------------------------------------------------------------------------------------------

// ***************************************************************************** 
// 1. DIGITAL CONNECTION
void UTL_DIGITAL::Connect (const PinML& Pins, const DigitalConnectPathS& Path)
{
    IDRIVER_TRACE();
    ConnectStateM1D ConnectState(Pins.GetNumPins(), CONNECT_ON);
    if (Path == DIGITAL_DCL_TO_DUT)
        PMan->WriteProperty(DIGITAL_PR_DCL_PATH, Pins, ConnectState);
    else if ((Path == DIGITAL_LIN_DCL_TO_DUT) || (Path == DIGITAL_CAN_DCL_TO_DUT)) {
        PMan->WriteProperty(DIGITAL_PR_CONNECT_SETUP, Pins, UTL_DIGITAL_CONNECT_STRUCT(UTL_DIGITAL_CONNECT_TASK, Path, false));
    }
    else
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid path passed to DIGITAL.Connect." );
}

void UTL_DIGITAL::Disconnect (const PinML& Pins, const DigitalConnectPathS& Path)
{
    Disconnect(Pins, Path, false);
}

void UTL_DIGITAL::Disconnect (const PinML& Pins, const DigitalConnectPathS& Path, bool instrToMatrix)
{
    IDRIVER_TRACE();
    ConnectStateM1D ConnectState(Pins.GetNumPins(), CONNECT_OFF);
    if (Path == DIGITAL_DCL_TO_DUT)
        PMan->WriteProperty(DIGITAL_PR_DCL_PATH, Pins, ConnectState);
    else if (Path == DIGITAL_ALL_PATHS) {
        PMan->WriteProperty(DIGITAL_PR_ALL_PATH, Pins, ConnectState);    
        PMan->WriteProperty(DIGITAL_PR_CONNECT_SETUP, Pins, UTL_DIGITAL_CONNECT_STRUCT(UTL_DIGITAL_DISCONNECT_TASK, Path, instrToMatrix));        
    }
    else if ((Path == DIGITAL_LIN_DCL_TO_DUT) || (Path == DIGITAL_CAN_DCL_TO_DUT)) {
        PMan->WriteProperty(DIGITAL_PR_CONNECT_SETUP, Pins, UTL_DIGITAL_CONNECT_STRUCT(UTL_DIGITAL_DISCONNECT_TASK, Path, instrToMatrix));
    }
    else
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid path passed to DIGITAL.Disconnect." );
}

ConnectStateM1D UTL_DIGITAL::GetConnectState (const PinML& Pins, const DigitalConnectPathS& Path)
{
    IDRIVER_TRACE();
    ConnectStateM1D ConnectState(Pins.GetNumPins());
    if (Path == DIGITAL_DCL_TO_DUT)
        PMan->GetProperty(DIGITAL_PR_DCL_PATH, Pins, ConnectState);
    else if (Path == DIGITAL_ABUS_TO_DUT)
        PMan->GetProperty(DIGITAL_PR_ABUS_PATH, Pins, ConnectState);
    else if (Path == DIGITAL_LIN_DCL_TO_DUT)
        PMan->GetProperty(DIGITAL_PR_LIN_DCL_PATH, Pins, ConnectState);
    else if (Path == DIGITAL_CAN_DCL_TO_DUT)
        PMan->GetProperty(DIGITAL_PR_CAN_DCL_PATH, Pins, ConnectState);
    else
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid path passed to DIGITAL.GetConnectState." );
    return ConnectState;
}

ConnectStateM UTL_DIGITAL::GetConnectState (const PinM& Pin, const DigitalConnectPathS& Path)
{
    return GetConnectState((const PinML) Pin, Path)[0];
}
 
// ***************************************************************************** 
// 2. DIGITAL LEVELS

void UTL_DIGITAL::SetVih (const PinML& Pins, const FloatM& Vih)
{
    FloatM1D a_Vih (Pins.GetNumPins(), Vih);
    SetVih (Pins, a_Vih);
}

void UTL_DIGITAL::SetVih (const PinML& Pins, const FloatM1D& Vih)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_VIH, Pins, Vih);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VIH));
}

FloatM1D UTL_DIGITAL::GetVih (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Vih(Pins.GetNumPins());
    PMan->GetProperty(DIGITAL_PR_VIH, Pins, Vih);
    return Vih;
}

void UTL_DIGITAL::SetVil (const PinML& Pins, const FloatM& Vil)
{
    FloatM1D a_Vil (Pins.GetNumPins(), Vil);
    SetVil (Pins, a_Vil);
}

void UTL_DIGITAL::SetVil (const PinML& Pins, const FloatM1D& Vil)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_VIL, Pins, Vil);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VIL));
}

void UTL_DIGITAL::SetVihVil (const PinML& Pins, const FloatM& Vih, const FloatM& Vil)
{
    FloatM1D a_Vih (Pins.GetNumPins(), Vih);
    FloatM1D a_Vil (Pins.GetNumPins(), Vil);
    SetVihVil (Pins, a_Vih, a_Vil);
}

void UTL_DIGITAL::SetVihVil (const PinML& Pins, const FloatM1D& Vih, const FloatM1D& Vil)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_VIH, Pins, Vih);
    PMan->WriteProperty(DIGITAL_PR_VIL, Pins, Vil);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VIHVIL));
}

FloatM UTL_DIGITAL::GetVih (const PinM& Pin)
{
    return GetVih ((const PinML) Pin)[0];
}

FloatM UTL_DIGITAL::GetVil (const PinM& Pin)
{
    return GetVil ((const PinML) Pin)[0];
}

FloatM1D UTL_DIGITAL::GetVil (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Vil(Pins.GetNumPins());
    PMan->GetProperty(DIGITAL_PR_VIL, Pins, Vil);
    return Vil;
}

void UTL_DIGITAL::SetVoh (const PinML& Pins, const FloatM& Voh)
{
    SetVoh (Pins, Voh, 0.0);
}

void UTL_DIGITAL::SetVoh (const PinML& Pins, const FloatM1D& Voh)
{
    FloatM1D a_VohHyst (Pins.GetNumPins(), 0.0);
    SetVoh (Pins, Voh, a_VohHyst);
}

void UTL_DIGITAL::SetVoh (const PinML& Pins, const FloatM& Voh, const FloatM& VohHyst)
{
    FloatM1D a_Voh (Pins.GetNumPins(), Voh);
    FloatM1D a_VohHyst (Pins.GetNumPins(), VohHyst);
    SetVoh (Pins, a_Voh, a_VohHyst);
}

void UTL_DIGITAL::SetVoh (const PinML& Pins, const FloatM1D& Voh, const FloatM1D& VohHyst)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_VOH, Pins, Voh);
    PMan->WriteProperty(DIGITAL_PR_VOH_HYSTERESIS, Pins, VohHyst);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VOH));
}

void UTL_DIGITAL::SetVol (const PinML& Pins, const FloatM& Vol)
{
    SetVol (Pins, Vol, 0.0);
}

void UTL_DIGITAL::SetVol (const PinML& Pins, const FloatM1D& Vol)
{
    FloatM1D a_VolHyst (Pins.GetNumPins(), 0.0);
    SetVol (Pins, Vol, a_VolHyst);
}

void UTL_DIGITAL::SetVol (const PinML& Pins, const FloatM& Vol, const FloatM& VolHyst)
{
    FloatM1D a_Vol (Pins.GetNumPins(), Vol);
    FloatM1D a_VolHyst (Pins.GetNumPins(), VolHyst);
    SetVol (Pins, a_Vol, a_VolHyst);
}

void UTL_DIGITAL::SetVol (const PinML& Pins, const FloatM1D& Vol, const FloatM1D& VolHyst)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_VOL, Pins, Vol);
    PMan->WriteProperty(DIGITAL_PR_VOL_HYSTERESIS, Pins, VolHyst);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VOL));
}

void UTL_DIGITAL::SetVohVol (const PinML& Pins, const FloatM& Voh, const FloatM& Vol)
{
    FloatM1D a_Voh (Pins.GetNumPins(), Voh);
    FloatM1D a_Vol (Pins.GetNumPins(), Vol);
    SetVohVol (Pins, a_Voh, a_Vol);
}

void UTL_DIGITAL::SetVohVol (const PinML& Pins, const FloatM1D& Voh, const FloatM1D& Vol)
{
    IDRIVER_TRACE();
    /* FIX (physical driver to save cache) */ PMan->WriteProperty(DIGITAL_PR_VOH, Pins, Voh);
    FloatM1D a_VohHyst (Pins.GetNumPins(), 0.0);
    PMan->WriteProperty(DIGITAL_PR_VOH_HYSTERESIS, Pins, a_VohHyst);
    /* FIX (physical driver to save cache) */ PMan->WriteProperty(DIGITAL_PR_VOL, Pins, Vol);
    FloatM1D a_VolHyst (Pins.GetNumPins(), 0.0);
    PMan->WriteProperty(DIGITAL_PR_VOL_HYSTERESIS, Pins, a_VolHyst);
    /* FIX (physical driver to save cache) */ PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VOHVOL));
}

FloatM UTL_DIGITAL::GetVoh (const PinM& Pin)
{
    return GetVoh ((const PinML) Pin)[0];
}

FloatM1D UTL_DIGITAL::GetVoh (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Voh(Pins.GetNumPins());
    PMan->GetProperty(DIGITAL_PR_VOH, Pins, Voh);
    return Voh;
}

FloatM UTL_DIGITAL::GetVol (const PinM& Pin)
{
    return GetVol ((const PinML) Pin)[0];
}

FloatM1D UTL_DIGITAL::GetVol (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Vol(Pins.GetNumPins());
    PMan->GetProperty(DIGITAL_PR_VOL, Pins, Vol);
    return Vol;
}

FloatM UTL_DIGITAL::GetVohHysteresis (const PinM& Pin)
{
    return GetVohHysteresis ((const PinML) Pin)[0];
}

FloatM1D UTL_DIGITAL::GetVohHysteresis (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D VohHyst(Pins.GetNumPins());
    PMan->GetProperty(DIGITAL_PR_VOH_HYSTERESIS, Pins, VohHyst);
    return VohHyst;
}

FloatM UTL_DIGITAL::GetVolHysteresis (const PinM& Pin)
{
    return GetVolHysteresis ((const PinML) Pin)[0];
}

FloatM1D UTL_DIGITAL::GetVolHysteresis (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D VolHyst(Pins.GetNumPins());
    PMan->GetProperty(DIGITAL_PR_VOL_HYSTERESIS, Pins, VolHyst);
    return VolHyst;
}

void UTL_DIGITAL::SetIoh (const PinML& Pins, const FloatM& Ioh)
{
    FloatM1D a_Ioh (Pins.GetNumPins(), Ioh);
    SetIoh (Pins, a_Ioh);
}

void UTL_DIGITAL::SetIoh (const PinML& Pins, const FloatM1D& Ioh)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_IOH, Pins, Ioh);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_IOH));
}

void UTL_DIGITAL::SetIoh (const PinML& Pins, const FloatM& Ioh, const FloatM& Irange)
{
    FloatM1D a_Ioh (Pins.GetNumPins(), Ioh);
    FloatM1D a_Irange (Pins.GetNumPins(), Irange);
    SetIoh (Pins, a_Ioh, a_Irange);
}

void UTL_DIGITAL::SetIoh (const PinML& Pins, const FloatM1D& Ioh, const FloatM1D& Irange)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_IOH, Pins, Ioh);
    PMan->WriteProperty(DIGITAL_PR_IOHR, Pins, Irange);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_IOH));
}

void UTL_DIGITAL::SetIol (const PinML& Pins, const FloatM& Iol)
{
    FloatM1D a_Iol (Pins.GetNumPins(), Iol);
    SetIol (Pins, a_Iol);
}

void UTL_DIGITAL::SetIol (const PinML& Pins, const FloatM1D& Iol)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_IOL, Pins, Iol);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_IOL));
}

void UTL_DIGITAL::SetIol (const PinML& Pins, const FloatM& Iol, const FloatM& Irange )
{
    FloatM1D a_Iol (Pins.GetNumPins(), Iol);
    FloatM1D a_Irange (Pins.GetNumPins(), Irange);
    SetIol (Pins, a_Iol, a_Irange);
}

void UTL_DIGITAL::SetIol (const PinML& Pins, const FloatM1D& Iol, const FloatM1D& Irange )
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_IOL, Pins, Iol);
    PMan->WriteProperty(DIGITAL_PR_IOLR, Pins, Irange);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_IOL));
}

void UTL_DIGITAL::SetVref (const PinML& Pins, const FloatM& Vref)
{
    FloatM1D a_Vref (Pins.GetNumPins(), Vref);
    SetVref (Pins, a_Vref);
}

void UTL_DIGITAL::SetVref (const PinML& Pins, const FloatM1D& Vref)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_VREF, Pins, Vref);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VREF));
}

void UTL_DIGITAL::SetRlv (const PinML& Pins, const FloatM& Rlv)
{
    FloatM1D a_Rlv (Pins.GetNumPins(), Rlv);
    SetRlv (Pins, a_Rlv);
}

void UTL_DIGITAL::SetRlv (const PinML& Pins, const FloatM1D& Rlv)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_RLV, Pins, Rlv);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_RLV));
}

void UTL_DIGITAL::SetClv (const PinML& Pins, const FloatM& Clv)
{
    FloatM1D a_Clv (Pins.GetNumPins(), Clv);
    SetClv (Pins, a_Clv);
}

void UTL_DIGITAL::SetClv (const PinML& Pins, const FloatM1D& Clv)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_CLV, Pins, Clv);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_CLV));
}

void UTL_DIGITAL::SetIohIol (const PinML& Pins, const FloatM& Ioh, const FloatM& Iol, const FloatM& Vref)
{
    FloatM1D a_Ioh (Pins.GetNumPins(), Ioh);
    FloatM1D a_Iol (Pins.GetNumPins(), Iol);
    FloatM1D a_Vref (Pins.GetNumPins(), Vref);
    SetIohIol (Pins, a_Ioh, a_Iol, a_Vref);
}

void UTL_DIGITAL::SetIohIol (const PinML& Pins, const FloatM1D& Ioh, const FloatM1D& Iol, const FloatM1D& Vref)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_IOH, Pins, Ioh);
    PMan->WriteProperty(DIGITAL_PR_IOL, Pins, Iol);
    PMan->WriteProperty(DIGITAL_PR_VREF, Pins, Vref);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_IOHIOL));
    // help - needs update for 135174
}

FloatM UTL_DIGITAL::GetIoh (const PinM& Pin)
{
    return GetIoh ((const PinML) Pin)[0];
}

FloatM1D UTL_DIGITAL::GetIoh (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Ioh(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_IOH, Pins, Ioh);  
    return Ioh;
}

FloatM UTL_DIGITAL::GetIohRange (const PinM& Pin)
{
    return GetIohRange ((const PinML) Pin)[0];
}

FloatM1D UTL_DIGITAL::GetIohRange (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Iohr(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_IOHR, Pins, Iohr);  
    return Iohr;
}

FloatM UTL_DIGITAL::GetIol (const PinM& Pin)
{
    return GetIol ((const PinML) Pin)[0];
}

FloatM1D UTL_DIGITAL::GetIol (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Iol(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_IOL, Pins, Iol);  
    return Iol;

}

FloatM UTL_DIGITAL::GetIolRange(const PinM& Pin)
{
    return GetIolRange ((const PinML) Pin)[0];
}

FloatM1D  UTL_DIGITAL::GetIolRange(const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Iolr(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_IOLR, Pins, Iolr);  
    return Iolr;
}

FloatM UTL_DIGITAL::GetVref(const PinM& Pin)
{
    return GetVref ((const PinML) Pin)[0];
}

FloatM1D  UTL_DIGITAL::GetVref(const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D vref(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_VREF, Pins, vref);  
    return vref;
}

FloatM UTL_DIGITAL::GetRlv(const PinM& Pin)
{
    return GetRlv ((const PinML) Pin)[0];
}

FloatM1D  UTL_DIGITAL::GetRlv(const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D rlv(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_RLV, Pins, rlv);
    return rlv;
}

FloatM UTL_DIGITAL::GetClv(const PinM& Pin)
{
    return GetClv ((const PinML) Pin)[0];
}

FloatM1D  UTL_DIGITAL::GetClv(const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D clv(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_CLV, Pins, clv);
    return clv;
}

void UTL_DIGITAL::SetVch (const PinML& Pins, const FloatM& Vch)
{
    FloatM1D a_Vch (Pins.GetNumPins(), Vch);
    SetVch (Pins, a_Vch);
}

void UTL_DIGITAL::SetVch (const PinML& Pins, const FloatM1D& Vch)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_VCH, Pins, Vch);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VCH));
}

void UTL_DIGITAL::SetVcl (const PinML& Pins, const FloatM& Vcl)
{
    FloatM1D a_Vcl (Pins.GetNumPins(), Vcl);
    SetVcl (Pins, a_Vcl);
}

void UTL_DIGITAL::SetVcl (const PinML& Pins, const FloatM1D& Vcl)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_VCL, Pins, Vcl);
    PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VCL));
}

void UTL_DIGITAL::SetVchVcl (const PinML& Pins, const FloatM& Vch, const FloatM& Vcl)
{
    FloatM1D a_Vch (Pins.GetNumPins(), Vch);
    FloatM1D a_Vcl (Pins.GetNumPins(), Vcl);
    SetVchVcl (Pins, a_Vch, a_Vcl);
}

void UTL_DIGITAL::SetVchVcl (const PinML& Pins, const FloatM1D& Vch, const FloatM1D& Vcl)
{
    IDRIVER_TRACE();
    /* FIX (physical driver to save cache) */ PMan->WriteProperty(DIGITAL_PR_VCH, Pins, Vch);
    /* FIX (physical driver to save cache) */ PMan->WriteProperty(DIGITAL_PR_VCL, Pins, Vcl);
    /* FIX (physical driver to save cache) */ PMan->WriteProperty(DIGITAL_PR_EXEC_LEVELS, Pins, IntM1D(Pins.GetNumPins(), DIGITAL_TASK_VCHVCL));
}

FloatM UTL_DIGITAL::GetVch (const PinM& Pin)
{
    return GetVch ((const PinML) Pin)[0];
}


FloatM1D UTL_DIGITAL::GetVch (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Vch(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_VCH, Pins, Vch);
    return Vch;
}

FloatM UTL_DIGITAL::GetVcl (const PinM& Pin)
{
    return GetVcl ((const PinML) Pin)[0];
}


FloatM1D UTL_DIGITAL::GetVcl (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D Vcl(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_VCL, Pins, Vcl);
    return Vcl;
}

//--------------

void UTL_DIGITAL::SetInstrumentMode (const PinML& Pins, const StringM& Mode)
{
    StringM1D Modes (Pins.GetNumPins(), Mode);
    SetInstrumentMode (Pins, Modes);
}

void UTL_DIGITAL::SetInstrumentMode (const PinML& Pins, const StringM1D& Modes)
{
    IDRIVER_TRACE();
    UTL_DigitalPwrModeStruct digitalPwrModeStruct(Modes);
    PMan->WriteProperty(DIGITAL_PR_INSTR_MODE, Pins, digitalPwrModeStruct);
}

StringM UTL_DIGITAL::GetInstrumentMode (const PinM& Pin, const StringS& Mode)
{
    return GetInstrumentMode ((const PinML) Pin, Mode)[0];
}

StringM1D UTL_DIGITAL::GetInstrumentMode (const PinML& Pins, const StringS& Mode)
{
    IDRIVER_TRACE();
    StringM1D RValue(Pins.GetNumPins());
    UTL_DigitalPwrModeStruct digitalPwrModeStruct(Mode, RValue);
    PMan->GetProperty(DIGITAL_PR_INSTR_MODE, Pins, digitalPwrModeStruct);
    return RValue;
}
//------------

// 3. DIGITAL PIN MODES
void UTL_DIGITAL::SetDriveMode (const PinML& Pins, const DigitalDrvModeM& Mode)
{
    DigitalDrvModeM1D a_Mode (Pins.GetNumPins(), Mode);
    SetDriveMode (Pins, a_Mode);
}

void UTL_DIGITAL::SetDriveMode (const PinML& Pins, const DigitalDrvModeM1D& Mode)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_DRVMODE, Pins, Mode);
}

DigitalDrvModeM UTL_DIGITAL::GetDriveMode (const PinM& Pin)
{
    return GetDriveMode ((const PinML) Pin)[0];
}

DigitalDrvModeM1D UTL_DIGITAL::GetDriveMode (const PinML& Pins)
{
    IDRIVER_TRACE();
    DigitalDrvModeM1D DriveMode(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_DRVMODE, Pins, DriveMode); 
    return DriveMode;
}

void UTL_DIGITAL::SetCompareMode (const PinML& Pins, const DigitalCmpModeM& Mode)
{
    DigitalCmpModeM1D a_Mode (Pins.GetNumPins(), Mode);
    SetCompareMode (Pins, a_Mode);
}

void UTL_DIGITAL::SetCompareMode (const PinML& Pins, const DigitalCmpModeM1D& Mode)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_CMPMODE, Pins, Mode);
    
}

DigitalCmpModeM UTL_DIGITAL::GetCompareMode (const PinM& Pin)
{
    return GetCompareMode ((const PinML) Pin)[0];
}

DigitalCmpModeM1D UTL_DIGITAL::GetCompareMode (const PinML& Pins)
{
    IDRIVER_TRACE();
    DigitalCmpModeM1D CompareMode(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_CMPMODE, Pins, CompareMode); 
    return CompareMode;
}

void UTL_DIGITAL::SetLoadMode (const PinML& Pins, const DigitalLoadModeM& Mode)
{
    DigitalLoadModeM1D a_Mode (Pins.GetNumPins(), Mode);
    SetLoadMode (Pins, a_Mode);
}

void UTL_DIGITAL::SetLoadMode (const PinML& Pins, const DigitalLoadModeM1D& Mode)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_LOADMODE, Pins, Mode);
}

DigitalLoadModeM UTL_DIGITAL::GetLoadMode (const PinM& Pin)
{
    return GetLoadMode ((const PinML) Pin)[0];
}

DigitalLoadModeM1D UTL_DIGITAL::GetLoadMode (const PinML& Pins)
{
    IDRIVER_TRACE();
    DigitalLoadModeM1D LoadMode(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_LOADMODE, Pins, LoadMode); 
    return LoadMode;
}

// 4. DIGITAL PIN STATES
void UTL_DIGITAL::SetDriveState (const PinML& Pins, const DigitalDrvStateM& State)
{
    DigitalDrvStateM1D a_State (Pins.GetNumPins(), State);
    SetDriveState (Pins, a_State);
}

void UTL_DIGITAL::SetDriveState (const PinML& Pins, const DigitalDrvStateM1D& State)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_DRVSTATE, Pins, State);
}

DigitalDrvStateM UTL_DIGITAL::GetDriveState (const PinM& Pin)
{
    return GetDriveState ((const PinML) Pin)[0];
}

DigitalDrvStateM1D UTL_DIGITAL::GetDriveState (const PinML& Pins)
{
    IDRIVER_TRACE();
    DigitalDrvStateM1D DriveState(Pins.GetNumPins()); 
    PMan->GetProperty(DIGITAL_PR_DRVSTATE, Pins, DriveState); 
    return DriveState;
}

void UTL_DIGITAL::ReadCompareState (const PinM& Pin, DigitalCmpStateM &State, const DigitalCmpStateM& SimulatedValue)
{
    PinML Pins = Pin;
    DigitalCmpStateM1D SimM1D (1, SimulatedValue);
    DigitalCmpStateM1D StatesM1D(1, State);
    ReadCompareState (Pins, StatesM1D, SimM1D);
    State = StatesM1D[0];
}


void UTL_DIGITAL::ReadCompareState (const PinML& Pins, DigitalCmpStateM1D &State, const DigitalCmpStateM& SimulatedValue)
{
    DigitalCmpStateM1D SimM1D (Pins.GetNumPins(), SimulatedValue);
    ReadCompareState (Pins, State, SimM1D);
}

void UTL_DIGITAL::ReadCompareState (const PinML& Pins, DigitalCmpStateM1D &State, const DigitalCmpStateM1D& SimulatedValue)
{
    IDRIVER_TRACE();
    if ( !State.GetSize())
        State.Resize(Pins.GetNumPins());
    // wait for system delays
    DelayManager->WaitForSystem();
    PMan->ReadProperty (DIGITAL_PR_CMPSTATE, Pins, State, SimulatedValue);
}

TMResultM UTL_DIGITAL::TestCompareState (const PinM& Pin, const DigitalCmpStateM& State, const TMResultM& SimResult)
{
    PinML Pins = Pin;
    DigitalCmpStateM1D StateM1D (Pins.GetNumPins(), State);
    return TestCompareState (Pins, StateM1D, SimResult);
}

TMResultM UTL_DIGITAL::TestCompareState (const PinML& Pins, const DigitalCmpStateM& State, const TMResultM& SimResult)
{
    DigitalCmpStateM1D a_State (Pins.GetNumPins(), State);
    return TestCompareState (Pins, a_State, SimResult);
}

TMResultM UTL_DIGITAL::TestCompareState (const PinML& Pins, const DigitalCmpStateM1D& State, const TMResultM& SimResult)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_TESTSTATE, Pins, State);
    // wait for system delays
    DelayManager->WaitForSystem();    
    TMResultM1D ResultM1D(Pins.GetNumPins(), TM_PASS);
    PMan->GetProperty(DIGITAL_PR_TESTPIN, Pins, ResultM1D);
    TMResultM ResultM(TM_PASS);
    int count_sites = 0; 
    int content_value = -2;

    for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
    {
        count_sites = (*iter);
                 
        if (ResultM1D[*iter].AnyEqual(TM_FAIL))
        {
            ResultM[*iter] = TM_FAIL;
            content_value = ResultM[*iter];

        }
    }
    if((UTL_DRIVER_MANAGER::isSimulator() == true)
        && !PMan->IsVirtualTestDriverActive()) { //  in simulate mode
        return SimResult;
    }
    return ResultM;
}

TMResultM UTL_DIGITAL::TestCompareStateSequential(const PinML& Pins, const DigitalDrvStateM1D& SetState, const DigitalCmpStateM1D& TestState, const FloatM1D& Delay, const TMResultM& SimResult)
{
    IDRIVER_TRACE();
    TMResultM resultM = TM_PASS;
    SITE firstSite = ActiveSites.Begin().GetValue();    
    
    for (int i = 0; i < Pins.GetNumPins(); i++) {
        PinM pinM = Pins[i];
        DigitalDrvStateM oldDriveStateM = GetDriveState(pinM);

        DigitalDrvStateM driveStateM = SetState[i];
        SetDriveState(PinML(pinM), driveStateM);

        FloatM DelayM = Delay[i];
        sleep(DelayM[firstSite]);

        DigitalCmpStateM testStateM = TestState[i];
        resultM  = TestCompareState(pinM, testStateM);
        SetDriveState(pinM, oldDriveStateM);

        if (resultM == TM_FAIL)
            break;
    }

    if ((UTL_DRIVER_MANAGER::isSimulator() == true) 
        && !PMan->IsVirtualTestDriverActive()) { //  in simulate mode
        return SimResult;
    }
    return resultM;
}

//
// Modify the value of a WaveformSet period
void UTL_DIGITAL::AdjustPeriod(const StringS& periodExprName, const FloatM &value) { 
    IDRIVER_TRACE(); 
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid())
        setup.AdjustPeriod (periodExprName, value);
}

void UTL_DIGITAL::AdjustFrequency(const StringS& periodExprName, const FloatM &value) { 
    IDRIVER_TRACE(); 
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid())
        setup.AdjustFrequency(periodExprName, value);
}

//
// Get the value of a WaveformSet period. If the value has
// been modified, it will return the modified value, otherwise
// it will return the original programmed value.
FloatM UTL_DIGITAL::GetPeriod(const StringS& periodExprName) { 
    IDRIVER_TRACE(); 
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    return setup.Valid() ? setup.GetPeriod(periodExprName) : FloatM();
}

FloatM UTL_DIGITAL::GetFrequency(const StringS& periodExprName) { 
    IDRIVER_TRACE();
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    return setup.Valid() ? setup.GetFrequency(periodExprName) : FloatM();
}

//
// Modify the timing value of an edge within a WaveformSet
void UTL_DIGITAL::AdjustTiming(const PinML& pins, const StringS& markerExprName, const FloatM& value) { 
    IDRIVER_TRACE();
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid())
        setup.AdjustTiming(pins, markerExprName, value);
}

//
// Modify the timing value of an edge within a WaveformSet
void UTL_DIGITAL::AdjustTiming(const PinML& pins, const StringS& markerExprName, const FloatM1D& value) { 
    IDRIVER_TRACE();
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid())
        setup.AdjustTiming(pins, markerExprName, value);
}

//
// Get the timing value of an edge within a WaveformSet
FloatM1D UTL_DIGITAL::GetTiming(const PinML &pins, const StringS &markerExprName) { 
    IDRIVER_TRACE();
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    return setup.Valid() ? setup.GetTiming(pins, markerExprName) : FloatM1D();
}



void UTL_DIGITAL::StartPattern (const StringS& Name, const BoolS& EnableDlog)
{
    IDRIVER_TRACE();
    unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::StartPattern()", UTL_BURST_START, (bool)EnableDlog);
    if (burstId != UTLBaseWrapper::InvalidID) {
        PMan->WriteProperty(DIGITAL_PR_PB_PAT_START, IntS(burstId));
    }
}

void UTL_DIGITAL::StartPattern (const StringS& Name, const DigitalBurstModes& Modes, const BoolS& EnableDlog)
{
    IDRIVER_TRACE();
    unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::StartPattern()", UTL_BURST_START, (bool)EnableDlog, Modes);
    if (burstId != UTLBaseWrapper::InvalidID) {
        PMan->WriteProperty(DIGITAL_PR_PB_PAT_START, IntS(burstId));
    }
}

void UTL_DIGITAL::ExecutePattern (const StringS& Name)
{
    IDRIVER_TRACE();
    unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::ExecutePattern()", UTL_BURST_EXEC, false);
    if (burstId != UTLBaseWrapper::InvalidID) {
        PMan->WriteProperty(DIGITAL_PR_PB_PAT_START, IntS(burstId));
    }
}

TMResultM UTL_DIGITAL::TestPattern (const StringS& Name, const BoolS &EnableDlog, const TMResultM& SimulatedValue)
{
    IDRIVER_TRACE();
    unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::TestPattern()", UTL_BURST_TEST, (bool)EnableDlog);
    TMResultM Result(TM_FAIL);
    if (burstId != UTLBaseWrapper::InvalidID) {
        PMan->WriteProperty(DIGITAL_PR_PB_PAT_START, IntS(burstId));
        PMan->ReadProperty(DIGITAL_PR_PB_PAT_RES, Result, SimulatedValue);
    }
    return Result;
}

TMResultM UTL_DIGITAL::TestPattern (const StringS& Name, const DigitalBurstModes& Modes, const BoolS& EnableDlog, const TMResultM& SimulatedValue)
{
    IDRIVER_TRACE();
    unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::TestPattern()", UTL_BURST_TEST, (bool)EnableDlog, Modes);
    TMResultM Result(TM_FAIL);
    if (burstId != UTLBaseWrapper::InvalidID) {
        PMan->WriteProperty(DIGITAL_PR_PB_PAT_START, IntS(burstId));
        PMan->ReadProperty(DIGITAL_PR_PB_PAT_RES, Result, SimulatedValue);
    }
    return Result;
}

void UTL_DIGITAL::WaitForPattern ()
{
    IDRIVER_TRACE();
    UTL_MEASURE_WAIT_TIME();
    PMan->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_WAIT));
}

TMResultM UTL_DIGITAL::WaitForPatternResult (const TMResultM& SimulatedValue)
{
    IDRIVER_TRACE();
    UTL_MEASURE_WAIT_TIME();
    PMan->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_WAIT_RES));
    TMResultM ResultM(TM_PASS);
    PMan->ReadProperty(DIGITAL_PR_PB_PAT_RES, ResultM, SimulatedValue);
    return ResultM;
}

void UTL_DIGITAL::AbortPattern ()
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_ABORT));
}

void UTL_DIGITAL::ReadPatternStatus (DigitalPatternStatusM &status)
{
    IDRIVER_TRACE();
    status = DIGITAL_PATTERN_IDLE;
    PMan->ReadProperty(DIGITAL_PR_PB_PAT_STAT, status, (DigitalPatternStatusM)UTL_VOID);
}

void UTL_DIGITAL::ReadPatternStatus (DigitalPatternStatusM &status, const DigitalPatternStatusM& SimulatedValue)
{
    IDRIVER_TRACE();
    status = DIGITAL_PATTERN_IDLE;
    PMan->ReadProperty(DIGITAL_PR_PB_PAT_STAT, status, SimulatedValue);
}

IntM UTL_DIGITAL::GetNumPatternInfoRecs ()
{
    IDRIVER_TRACE();
    UTLDigitalDlogSliceCache &Cache = *(UTLDigitalDlogCache::instance() -> GetResultCache());
    Cache.CalculateTotals();
    return Cache.RecTotals;
}

DigitalPatternInfoStruct UTL_DIGITAL::GetPatternInfo ()
{
    IDRIVER_TRACE();
    DigitalPatternInfoStruct Info;
    UTLDigitalDlogSliceCache &Cache = *(UTLDigitalDlogCache::instance() -> GetResultCache());
    Cache.CalculateTotals();
    Cache.StuffPatternInfo(Info);
    return Info;
}

DigitalPatternPinStruct UTL_DIGITAL::GetPatternPinInfo ()
{
    IDRIVER_TRACE();
    DigitalPatternPinStruct PInfo;
    UTLDigitalDlogSliceCache &Cache = *(UTLDigitalDlogCache::instance() -> GetResultCache());
    Cache.CalculateTotals();
    Cache.StuffPatternPinInfo(PInfo);
    return PInfo;
}

BoolS UTL_DIGITAL::GetScanInfoAvailable ()
{
    IDRIVER_TRACE();
    return UTLDigitalScanFailCache::instance() -> ScanFailsAvailable();
}

IntM UTL_DIGITAL::GetNumScanFails ()
{
    IDRIVER_TRACE();
    IntM ret(0);
    UTLDigitalScanFailCache::instance() -> StuffNumFails(ret);
    return ret;
}

DigitalScanInfoStruct UTL_DIGITAL::GetScanInfo ()
{
    IDRIVER_TRACE();
    DigitalScanInfoStruct info;
    UTLDigitalScanFailCache::instance() -> StuffScanFails(info);
    return info;
}

void UTL_DIGITAL::SetJSRIAddress (const StringM& Label)
{
    IDRIVER_TRACE();
    IntM labelIdM(-1);

    int tipatid = UTLPatternSupport::ValidatePattern (Label, "DIGITAL.SetJSRIAddress()", labelIdM);
    if ( tipatid < 0 ) 
        // invalid label.
        return;

    UTLBurstExecSupport::SetJSRIAddressAndLabelId(Label, labelIdM);

    // The physical driver will update the JSRI registers if the burst is running
    PMan->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_SET_JSRI));
}

StringM UTL_DIGITAL::GetJSRIAddress ()
{
    IDRIVER_TRACE();
    return UTLBurstExecSupport::GetJSRIAddress();
}

void UTL_DIGITAL::SetActiveKeepAlivePattern (const Pattern& Pattrn )
{
    IDRIVER_TRACE();
    UTLBurstExecSupport::SetActiveKAP(Pattrn);
}

void UTL_DIGITAL::ClearActiveKeepAlivePattern ()
{
    IDRIVER_TRACE();
    UTLBurstExecSupport::SetActiveKAP(UTL::Pattern());
}

Pattern UTL_DIGITAL::GetActiveKeepAlivePattern ()
{
    IDRIVER_TRACE();
    return UTLBurstExecSupport::GetActiveKAP();
}

// 8. DIGITAL FLAGS AND COUNTERS
void UTL_DIGITAL::SetFlag (const DigitalFlagS& Flag, const BoolM& Value)
{
    IDRIVER_TRACE();
    switch (Flag) {
        case DIGITAL_FLAG_CPU:
            if (Value != false) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SetFlag(Flag, Value): Illegal to set DIGITAL_FLAG_CPU to true.");
                return;
            }
            break;
        case DIGITAL_FLAG_F1:
        case DIGITAL_FLAG_F2:
        case DIGITAL_FLAG_F3:
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SetFlag(Flag, Value): Invalid flag type.");
            return;
    }
    UTL_DigitalFlagStruct digitalFlagStruct(Flag, Value);
    //PMan->WriteProperty(DIGITAL_PR_FL_FLAG, Flag);
    PMan->WriteProperty(DIGITAL_PR_FL_FVAL, digitalFlagStruct);
}

void UTL_DIGITAL::ReadFlag (const DigitalFlagS& Flag, BoolM &Value, const BoolM& SimulatedValue)
{
    IDRIVER_TRACE();
    switch (Flag) {
        case DIGITAL_FLAG_CPU:
        case DIGITAL_FLAG_FAIL:
        case DIGITAL_FLAG_F1:
        case DIGITAL_FLAG_F2:
        case DIGITAL_FLAG_F3:
            break;
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "ReadFlag(Flag, Value): Invalid flag type.");
            return;
    }
    if((UTL_DRIVER_MANAGER::isSimulator() == true) && !(SimulatedValue == UTL_VOID) 
        && !PMan->IsVirtualTestDriverActive()) { //  in simulate mode
        Value = SimulatedValue;
        return;
    }
    UTL_DigitalFlagStruct digitalFlagStruct(Flag, Value);
    PMan->GetProperty(DIGITAL_PR_FL_FVAL, digitalFlagStruct);
}

void UTL_DIGITAL::ReadFlag (const PinM& Pin, const DigitalFlagS& Flag, BoolM &Value, const BoolM& SimulatedValue)
{
    BoolM1D ValueM1D(1, Value);
    ReadFlag ((const PinML) Pin, Flag, ValueM1D, SimulatedValue);
    Value = ValueM1D[0];
}


void UTL_DIGITAL::ReadFlag (const PinML& Pins, const DigitalFlagS& Flag, BoolM1D &Value, const BoolM& SimulatedValue)
{
    IDRIVER_TRACE();
    BoolM1D SimulatedValueM1D(Pins.GetNumPins(), SimulatedValue);
    if ( !Value.GetSize())
        Value.Resize(Pins.GetNumPins());
    if((UTL_DRIVER_MANAGER::isSimulator() == true) && !(SimulatedValue == UTL_VOID)
        && !PMan->IsVirtualTestDriverActive()) {
        Value =  SimulatedValueM1D; 
        return;
    }
    UTL_DigitalFlagStruct digitalFlagStruct(Pins, Flag, Value);
    PMan->GetProperty(DIGITAL_PR_FL_EXEC, digitalFlagStruct);
}

BoolM UTL_DIGITAL::WaitForFlag (const DigitalFlagS& Flag, const BoolM& Value)
{
    IDRIVER_TRACE();
    UTL_MEASURE_WAIT_TIME();
    BoolM RValue;
    UTL_DigitalFlagStruct digitalFlagStruct(Flag, Value, RValue);
    PMan->GetProperty(DIGITAL_PR_FL_WVAL, digitalFlagStruct);
    return RValue;
}

void UTL_DIGITAL::ReadCounter (const DigitalCounterS& Counter, UnsignedM &Value, const UnsignedM& SimulatedValue)
{
    IDRIVER_TRACE();

    if((UTL_DRIVER_MANAGER::isSimulator() == true) && !(SimulatedValue == UTL_VOID)
        && !PMan->IsVirtualTestDriverActive()) { //  in simulate mode
        Value = SimulatedValue;
        return;
    }

    UTL_DigitalFlagStruct digitalFlagStruct(Counter, Value);
    PMan->GetProperty(DIGITAL_PR_FL_GEXEC, digitalFlagStruct);
    Value = digitalFlagStruct.ValueM;
}

void UTL_DIGITAL::ReadCounter (const PinM& Pin, const DigitalCounterS& Counter, UnsignedM &Value, const UnsignedM& SimulatedValue)
{
    UnsignedM1D ValueM1D(1, Value);
    ReadCounter ((const PinML) Pin, Counter, ValueM1D, SimulatedValue);
    Value = ValueM1D[0];
}

void UTL_DIGITAL::ReadCounter (const PinML& Pins , const DigitalCounterS& Counter, UnsignedM1D &Value, const UnsignedM& SimulatedValue)
{
    IDRIVER_TRACE();
    
    UnsignedM1D SimulatedValueM1D(Pins.GetNumPins(), SimulatedValue);
    if ( !Value.GetSize()) 
        Value.Resize(Pins.GetNumPins());
    if((UTL_DRIVER_MANAGER::isSimulator() == true) && !(SimulatedValue == UTL_VOID)
        && !PMan->IsVirtualTestDriverActive()) {
        Value = SimulatedValueM1D;     // UnsignedM& or UnsignedM1D& SimulatedValue ???
        return;
    }
   
    UTL_DigitalFlagStruct digitalFlagStruct(Pins, Counter, Value);
    //PMan->WriteProperty(DIGITAL_PR_FL_CNTR, Counter);
    PMan->GetProperty(DIGITAL_PR_FL_PCNTR, digitalFlagStruct);
}

bool utl_ValidateCaptureParams(const PinML& Pins, const DigitalPackModeS& PackMode, const char *method)
{
    bool stat = true;
    if (Pins.GetNumPins() < 1) {
        char buff[1024];
        sprintf(buff, "Call to %s with invalid or empty Pins parameter.", method);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
        stat = false;
    }
    if ((PackMode != DIGITAL_PACK_BY_PINS) && (PackMode != DIGITAL_PACK_BY_CYCLE)) {
        char buff[1024];
        sprintf(buff, "Call to %s with invalid or unsupported PackMode parameter.", method);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
        stat = false;
    }
    return stat;
}

DigitalPackedFailsStruct UTL_DIGITAL::CaptureFailCycles (const PinML& Pins , const StringS& Name, const UnsignedS& MaxExecs , const DigitalPackModeS& PackMode,const UnsignedS& StartCycle, const UnsignedS& MaxFailCycles)
{
    IDRIVER_TRACE();

    DigitalPackedFailsStructArray Data;
    if (UTL_CTestValidatePins(Pins, "CaptureFailCycles()")) {
        unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::CaptureFailCycles()", UTL_BURST_CAP_FAIL, false);
        if ((burstId != UTLBaseWrapper::InvalidID) && (utl_ValidateCaptureParams(Pins, PackMode, "DIGITAL::CaptureFailCycles()"))) {
            int task = UTLDigitalFailsCache::FailCycles;
            UTL_CaptureFailsStruct value0(task, Pins, burstId, Data, MaxExecs, MaxFailCycles, StartCycle, PackMode);
            PMan->ReadProperty(DIGITAL_PR_CF_EXEC, value0);
        }
    }

    DigitalPackedFailsStruct PackedFails;
    int nslice = Data.DomainNames.GetSize();
    if (nslice > 0) {
        if (nslice > 1)                                 // error condition for this driver
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "CaptureFailCycles Pins parameter spans more than a single Domain or Data Ratio. Use CaptureDomainFailCycles driver.");
                                                        // transfer MTD structure to single Slice structure
        PackedFails.Data = Data.Data[0];
        PackedFails.DataWordSize = Data.DataWordSize[0];
        PackedFails.CycleCount = Data.CycleCount[0];
        PackedFails.FailCycles = Data.FailCycles[0];
    }
    return PackedFails;    
} // UTL_DIGITAL::CaptureFailCycles ()

DigitalPackedFailsStructArray UTL_DIGITAL::CaptureDomainFailCycles (const PinML& Pins , const StringS& Name, const UnsignedS& MaxExecs , const DigitalPackModeS& PackMode,const UnsignedS& StartCycle, const UnsignedS& MaxFailCycles)
{
    IDRIVER_TRACE();

    DigitalPackedFailsStructArray Data;
    if (UTL_CTestValidatePins(Pins, "CaptureFailCycles()")) {
        unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::CaptureDomainFailCycles()", UTL_BURST_CAP_FAIL, false);
        if ((burstId != UTLBaseWrapper::InvalidID) && (utl_ValidateCaptureParams(Pins, PackMode, "DIGITAL::CaptureDomainFailCycles()"))) {
            int task = UTLDigitalFailsCache::FailCycles;
            UTL_CaptureFailsStruct value0(task, Pins, burstId, Data, MaxExecs, MaxFailCycles, StartCycle, PackMode);
            PMan->ReadProperty(DIGITAL_PR_CF_EXEC, value0);
        }
    }

    return Data;
} // UTL_DIGITAL::CaptureDomainFailCycles ()

DigitalPackedFailsStruct UTL_DIGITAL::CaptureAllCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxCycles)
{
    IDRIVER_TRACE();

    DigitalPackedFailsStructArray Data;
    if (UTL_CTestValidatePins(Pins, "CaptureAllCycles()")) {
        unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::CaptureAllCycles()", UTL_BURST_CAP_ALL, false);
        if ((burstId != UTLBaseWrapper::InvalidID) && (utl_ValidateCaptureParams(Pins, PackMode, "DIGITAL::CaptureAllCycles()"))) {
            int task = UTLDigitalFailsCache::AllCycles;
            UTL_CaptureFailsStruct value0(task, Pins, burstId, Data, MaxExecs, MaxCycles, StartCycle, PackMode);
            PMan->ReadProperty(DIGITAL_PR_CF_EXEC, value0);
        }
    }

    DigitalPackedFailsStruct PackedFails;
    int nslice = Data.DomainNames.GetSize();
    if (nslice > 0) {
        if (nslice > 1)                                 // error condition for this driver
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "CaptureAllCycles Pins parameter spans more than a single Domain or Data Ratio. Use CaptureAllDomainCycles driver.");
                                                        // transfer MTD structure to single Slice structure
        PackedFails.Data = Data.Data[0];
        PackedFails.DataWordSize = Data.DataWordSize[0];
        PackedFails.CycleCount = Data.CycleCount[0];
    }
    return PackedFails;
} // UTL_DIGITAL::CaptureAllCycles ()

DigitalPackedFailsStructArray UTL_DIGITAL::CaptureAllDomainCycles (const PinML& Pins, const StringS& Name, const UnsignedS& MaxExecs, const DigitalPackModeS& PackMode, const UnsignedS& StartCycle, const UnsignedS& MaxCycles)
{
    IDRIVER_TRACE();

    DigitalPackedFailsStructArray Data;
    if (UTL_CTestValidatePins(Pins, "CaptureAllCycles()")) {
        unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::CaptureAllDomainCycles()", UTL_BURST_CAP_ALL, false);
        if ((burstId != UTLBaseWrapper::InvalidID) && (utl_ValidateCaptureParams(Pins, PackMode, "DIGITAL::CaptureAllDomainCycles()"))) {
            int task = UTLDigitalFailsCache::AllCycles;
            UTL_CaptureFailsStruct value0(task, Pins, burstId, Data, MaxExecs, MaxCycles, StartCycle, PackMode);
            PMan->ReadProperty(DIGITAL_PR_CF_EXEC, value0);
        }
    }

    return Data;
} // UTL_DIGITAL::CaptureAllDomainCycles ()

// 10. DIGITAL PARAMETER SEARCH


void UTL_DIGITAL::SetupSearch (const PinML& Pins, const Parameter& Param, const FloatS& Minimum, const FloatS& Maximum)
{
    IDRIVER_TRACE();
    if (UTL_CTestValidatePins(Pins, "SetupSearch()")) {
        DoSetupSearch(Pins, Param, Minimum, Maximum, UTL_VOID);
    }
}
void UTL_DIGITAL::SetupSearch (const PinML& Pins, const Parameter& Param, const FloatS& Minimum, const FloatS& Maximum, const StringS& Name)
{
    IDRIVER_TRACE();
    if (UTL_CTestValidatePins(Pins, "SetupSearch()")) {
        DoSetupSearch(Pins, Param, Minimum, Maximum, Name);
    }
}

UnsignedM1D UTL_DIGITAL::ExecuteSearchStep (const StringS& Name, const FloatM1D& Value)
{
    IDRIVER_TRACE();
    UnsignedM1D Result(1, 0);
    DoExecuteSearchStep(Result, Name, Value);
    return Result;
}

void UTL_DIGITAL::RestoreSearchParam ()
{
    IDRIVER_TRACE();
    DoRestoreSearchParam();
}

DigitalSearchStatusM UTL_DIGITAL::ExecuteSearch (const PinML& Pins, const Axis& AxisObject, const StringS& Name, const DigitalSearchAlgorithmS& Algorithm)
{
    IDRIVER_TRACE();
    return DoExecuteSearch(Pins, AxisObject, Name, Algorithm);
}

void UTL_DIGITAL::ReadSearchResult (FloatM1D &Result, const FloatM1D& SimulatedValue)
{
    IDRIVER_TRACE();
    if ((UTL_DRIVER_MANAGER::isSimulator() == true) && (SimulatedValue.Valid())
        && !PMan->IsVirtualTestDriverActive())
      Result = SimulatedValue;
    else
      DoReadSearchResult(Result, SimulatedValue);
}

void UTL_DIGITAL::ReadSearchAllPass (FloatM &Result,const FloatM& SimulatedValue)
{
    IDRIVER_TRACE();
    if ((UTL_DRIVER_MANAGER::isSimulator() == true) && (SimulatedValue.Valid())
        && !PMan->IsVirtualTestDriverActive())
      Result = SimulatedValue;
    else
      DoReadSearchAllPass(Result, SimulatedValue);
}

void UTL_DIGITAL::ReadSearchLastPass (FloatM &Result, const FloatM& SimulatedValue)
{
    IDRIVER_TRACE();
    if ((UTL_DRIVER_MANAGER::isSimulator() == true) && (SimulatedValue.Valid())
        && !PMan->IsVirtualTestDriverActive())
      Result = SimulatedValue;
    else
      DoReadSearchLastPass(Result, SimulatedValue);
}

// 11. DIGITAL MEMORY TEST
void UTL_DIGITAL::ProcessMemoryBISTData (const DigitalBISTDataStruct& Data, BitMap& Map, const CollectModeS& CollectMode, const StringS& FrameDescriptor, const UnsignedS& MemoryNumber, DigitalMemoryResultM& Result)
{
    IDRIVER_TRACE();
    UTL_ProcessMemoryBISTData(Data, Map, CollectMode, FrameDescriptor, MemoryNumber, Result);
}

// 12. DIGITAL DSP SEND
void UTL_DIGITAL::DefineParallelSend (const PinML& Pins , const StringS& Name, const UnsignedS& WordCount)
{
    DefineParallelSend(Pins, Name, UTL_VOID /*SendRef*/, UTL_VOID /*GroupName*/, WordCount);
}

void UTL_DIGITAL::DefineParallelSend (const PinML& Pins , const StringS& Name, const StringS& SendRef, const UnsignedS& WordCount)
{
    DefineParallelSend(Pins, Name, SendRef, UTL_VOID /*GroupName*/, WordCount);
}

void UTL_DIGITAL::DefineParallelSend (const PinML& Pins , const StringS& Name, const StringS& SendRef, const StringS& GroupName, const UnsignedS& WordCount)
{
    IDRIVER_TRACE();

    unsigned int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if (namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to define parallel send");
    }

    if (!Pins.ValidGroup()) {
        std::stringstream msg;
        msg << "Attempt made to perform \"DefineParallelSend\" with invalid pin(s): " << Pins;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
        return;
    }
    if (UTL_CTestValidatePins(Pins, "DefineParallelSend()")) {
        UTLPatternNamespaceSupport ns(namespaceID);
        int domainIdx = 0;
        int dataRatio = 1;
        int sliceIdx  = 0;
        if (ns.GetNumDigitalSlices() > 1) {
            UTLDigitalSliceIter slice_iter(ns);
            for (slice_iter.Begin(); !slice_iter.End(); ++slice_iter) {
                const PinML slice_pins = ns.GetPins(*slice_iter);
                if (Pins.HasIntersection(slice_pins)) {
                    if (Pins <= slice_pins) {
                        domainIdx = (*slice_iter).GetDomainIndex();
                        dataRatio = (*slice_iter).GetDataRatio();
                        sliceIdx  = (*slice_iter).GetSliceIndex();
                        break;
                    }
                    else {
                        std::stringstream msg;
                        msg << "DefineParallelSend(" << Pins << ", " << Name << "): All pins must be inclusive to a single Domain and Data Ratio. ";
                        msg << "Domain " << ns.GetDomainName(*slice_iter) << ", Data Ratio " << (*slice_iter).GetDataRatio() << ", Pins " << slice_pins << ".";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return;
                    }
                }
            }
        }
        UTL_DIGITAL_SEND_WAVEFORM_MANAGER *digitalSendManager = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance();
        UTL_DIGITAL_SEND_WAVEFORM* waveform = digitalSendManager->FindDigitalSendWaveform(Name, false);
        if (waveform) {
            // if the same exact waveform already exists, don't recreate it
            if (waveform->GetPins() == Pins
               && waveform->GetDigitalPatRef() == SendRef
               && waveform->GetDigitalSendGroupName() == GroupName
               && waveform->GetWordCount() == WordCount) {
                waveform->SetIsLoaded(false);
                return;
            }
            // delete this waveform from physical driver, below
            UTL_DigitalPSendStruct value0(UTL_DigitalPSendStruct::PSend_Clear, Name);
            PMan->WriteProperty(DIGITAL_PR_DS_PSEND, value0);
            // delete this waveform from generic driver, here
            digitalSendManager -> RemoveDigitalSend (waveform);
            waveform = NULL;
        }

        const StringS& refName = (SendRef!=UTL_VOID)?SendRef:Name;
        UTL::PinML refPins;
        UTLPatternSupport::UpdatePinReferenceInfo(refName);
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(refName, refPins);
        if (reftype != UTL_PAT_REF_RegSend && reftype != UTL_PAT_REF_DSPSend) {
            std::stringstream msg;
            msg << "Attempt made to perform \"DefineParallelSend\" with an invalid send reference name \"" << refName 
                << "\". Send reference name cannot be found in current pattern Namespace. Current PatternSetup is \""
                << UTLDigitalSetupSupport(UTLTestProgSupport::GetActiveDigitalID()).GetName()
                << "\", Namespace is \"" << ns.GetName() << "\".";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }

        if (!(Pins <= refPins)) {
            // error, pins in pattern DSP reference need to be a superset of the pins in this digital waveform
            std::stringstream msg;
            msg << "Attempt made to perform \"DefineParallelSend\" with invalid pins, \"" << Pins
                << "\".  In pattern reference \"" << refName << "\", pins, \"" << refPins 
                << "\", doesn't completely contain pins, \"" << Pins << "\", in send \"" 
                << Name << "\" definition.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }

        //  When using data ratio other than 1, the word-count needs to be a multiple of the data-ratio value
        if ((WordCount / dataRatio * dataRatio) != WordCount) {

            std::stringstream msg;
            msg << "Attempt made to perform \"DefineParallelSend\" with WordCount  " << WordCount
                << ", which is not multiple of the data-ratio value: " << dataRatio ;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }

        UTL_DIGITAL_SEND_GROUP * group = NULL;
        if (GroupName != UTL_VOID) {
            group = digitalSendManager->FindDigitalSendGroup(GroupName,false);
            if (group  && (group->GetDigitalSendListSize() > 0)) {
                if (group->OverlapWithExistingPins(Name, Pins)) {
                    return;
                }

                // Parallel and Serial sends can be in the same group
                const UTL_DIGITAL_SEND_WAVEFORM* loaded_send = group->GetFirstLoadedSend();
                if (loaded_send != NULL) {
                    std::stringstream msg;
                    msg << "All sends in a group have to be defined before any of them is loaded. Attempt made to define parallel send \"" 
                        << Name << "\" after send \"" << loaded_send->GetName() << "\" in the same group has already been loaded.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
                if ((reftype == UTL_PAT_REF_RegSend) != group->GetRegSendType()) {
                    std::stringstream msg;
                    msg << "All sends in a group have to be of same type, either DSP send or Register Send. Send "<< Name << " is a "
                        << ((reftype == UTL_PAT_REF_RegSend)? "Register":"DSP") << " Send. While the rest of group are of type "
                        << ((reftype == UTL_PAT_REF_RegSend)? "DSP.":"Register.");
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
                if (domainIdx != group->GetDomainIdx()) {
                    std::stringstream msg;
                    msg << "All sends in a group have to be in the same domain. Send \""<< Name << "\" is from domain \""
                        << ns.GetDomainName(domainIdx) << "\", while the rest of group are from domain \"" << ns.GetDomainName(group->GetDomainIdx()) << "\".";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
            }
        }
        // create this waveform in generic driver, here
        waveform = new UTL_DIGITAL_SEND_WAVEFORM(domainIdx,
                                                 sliceIdx,
                                                 dataRatio,
                                                 Name,
                                                 Pins, 
                                                 UTL_WAVEFORM_TYPE_DIGITAL_SEND, 
                                                 DIGITAL_SEND_PARALLEL, 
                                                 reftype == UTL_PAT_REF_RegSend,
                                                 SendRef,
                                                 GroupName,
                                                 WordCount,
                                                 Pins.GetNumPins(), // wordSize. Doesn't apply to parallel send
                                                 WORD_MSB_FIRST);
        digitalSendManager->AddDigitalSend(waveform);

        //physical drivers validate this waveform
        bool valid_PR_DS_PSEND = false;
        if (SendRef == UTL_VOID) {
            UTL_DigitalPSendStruct value0(UTL_DigitalPSendStruct::PSend_NoRef, Pins, Name, Name,  GroupName, WordCount);
            valid_PR_DS_PSEND = PMan->ValidateProperty(DIGITAL_PR_DS_PSEND, value0);
        }
        else {
            UTL_DigitalPSendStruct value0(UTL_DigitalPSendStruct::PSend_WRef, Pins, Name, SendRef,  GroupName, WordCount);
            valid_PR_DS_PSEND = PMan->ValidateProperty(DIGITAL_PR_DS_PSEND, value0);
        }
        // if validate property fails, we'll remove the newly added waveform. 
        if (!valid_PR_DS_PSEND) {
            digitalSendManager -> RemoveDigitalSend (waveform);
            return;
        }

        // create a new waveform, if necessary, at physical driver, below; physical drivers validate will be called again
        if (SendRef == UTL_VOID) {
            UTL_DigitalPSendStruct value0(UTL_DigitalPSendStruct::PSend_NoRef, Pins, Name, Name,  GroupName, WordCount);
            PMan->WriteProperty(DIGITAL_PR_DS_PSEND, value0);
        }
        else {
            UTL_DigitalPSendStruct value0(UTL_DigitalPSendStruct::PSend_WRef, Pins, Name, SendRef,  GroupName, WordCount);
            PMan->WriteProperty(DIGITAL_PR_DS_PSEND, value0);
        }
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"DefineParallelSend\" on pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
    }
}

void UTL_DIGITAL::DefineSerialSend (const PinML& Pins, const StringS& Name, const UnsignedS& WordCount, const UnsignedS& WordSize , const WordOrientationS& WordOrientation)
{
    DefineSerialSend (Pins, Name, UTL_VOID /*SendRef*/, UTL_VOID /*GroupName*/, WordCount, WordSize, WordOrientation);
}

void UTL_DIGITAL::DefineSerialSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const UnsignedS& MaxWords, const UnsignedS& WordSize,const WordOrientationS& WordOrientation)
{
    DefineSerialSend (Pins, Name, SendRef, UTL_VOID /*GroupName*/, MaxWords, WordSize, WordOrientation);
}

void UTL_DIGITAL::DefineSerialSend (const PinML& Pins, const StringS& Name, const StringS& SendRef, const StringS& GroupName, const UnsignedS& MaxWords, const UnsignedS& WordSize,const WordOrientationS& WordOrientation)
{
    IDRIVER_TRACE();

    unsigned int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if (namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to define serial send");
    }

    if (!Pins.ValidGroup()) {
        std::stringstream msg;
        msg << "Attempt made to perform \"DefineSerialSend\" with invalid pin(s): " << Pins;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
        return;
    }
    if (UTL_CTestValidatePins(Pins, "DefineSerialSend()")) {
        unsigned nPins = Pins.GetNumPins();
        if (nPins > 1) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"DefineSerialSend\" with more than 1 pin per site.", NO_SITES, Name, __FILE__, __LINE__);
            return;
        }
        UTLPatternNamespaceSupport ns(namespaceID);
        int domainIdx = 0;
        int dataRatio = 1;
        int sliceIdx  = 0;
        if (ns.GetNumDigitalSlices() > 1) {
            UTLDigitalSliceIter slice_iter(ns);
            for (slice_iter.Begin(); !slice_iter.End(); ++slice_iter) {
                const PinML slice_pins = ns.GetPins(*slice_iter);
                if (Pins.HasIntersection(slice_pins)) {
                    domainIdx = (*slice_iter).GetDomainIndex();
                    dataRatio = (*slice_iter).GetDataRatio();
                    sliceIdx  = (*slice_iter).GetSliceIndex();
                    break;
                }
            }
        }
        UTL_DIGITAL_SEND_WAVEFORM_MANAGER *digitalSendManager = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance();
        UTL_DIGITAL_SEND_WAVEFORM* waveform = digitalSendManager->FindDigitalSendWaveform(Name, false);
        if (waveform) {
            // if the same exact waveform already exists, don't recreate it
            if (waveform->GetPins() == Pins
               && waveform->GetDigitalPatRef() == SendRef
               && waveform->GetDigitalSendGroupName() == GroupName
               && waveform->GetWordCount() == MaxWords
               && waveform->GetWordSize() == WordSize
               && waveform->GetOrientation() == WordOrientation) {
                waveform->SetIsLoaded(false);
                return;
            }
            // delete this waveform from physical driver, below
            UTL_DigitalPSendStruct value0(UTL_DigitalPSendStruct::PSend_Clear, Name);
            PMan->WriteProperty(DIGITAL_PR_DS_PSEND, value0);
            // delete this waveform from generic driver, here
            digitalSendManager -> RemoveDigitalSend (waveform);
            waveform = NULL;
        }

        const StringS& refName = (SendRef!=UTL_VOID)?SendRef:Name;
        UTL::PinML refPins;
        UTLPatternSupport::UpdatePinReferenceInfo(refName);
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(refName, refPins);
        if (reftype != UTL_PAT_REF_RegSend && reftype != UTL_PAT_REF_DSPSend) {
            std::stringstream msg;
            msg << "Attempt made to perform \"DefineSerialSend\" with an invalid send reference name \"" << refName 
                << "\". Send reference name cannot be found in current pattern Namespace. Current PatternSetup is \""
                << UTLDigitalSetupSupport(UTLTestProgSupport::GetActiveDigitalID()).GetName()
                << "\", Namespace is \"" << UTLPatternNamespaceSupport(namespaceID).GetName() << "\".";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }

        if (!(Pins <= refPins)) {
            // error, pins in pattern DSP reference need to be a superset of the pins in this digital waveform
            std::stringstream msg;
            msg << "Attempt made to perform \"DefineSerialSend\" with invalid pins, \"" << Pins
                << "\".  In pattern reference \"" << refName << "\", pins, \"" << refPins 
                << "\", doesn't completely contain pins, \"" << Pins << "\", in send \"" 
                << Name << "\" definition.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }

        //  Word-size times word-count must be a multiple of the data-ratio value
        if ((MaxWords * WordSize / dataRatio * dataRatio) != MaxWords * WordSize) {

            std::stringstream msg;
            msg << "Attempt made to perform \"DefineSerialSend\" with MaxWords * WordSize = " << MaxWords * WordSize
                << ", which is not multiple of the data-ratio value: " << dataRatio ;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }


        UTL_DIGITAL_SEND_GROUP * group = NULL;
        if (GroupName != UTL_VOID) {
            group = digitalSendManager->FindDigitalSendGroup(GroupName, false);
            if (group && (group->GetDigitalSendListSize() > 0)) {
                if (group->OverlapWithExistingPins(Name, Pins)) {
                    return;
                }

                // Parallel and Serial sends can be in the same group;
                // allowing serial sends in a group to have different word count, wordsize and word orientation. 

                const UTL_DIGITAL_SEND_WAVEFORM* loaded_send = group->GetFirstLoadedSend();
                if (loaded_send != NULL) {
                    std::stringstream msg;
                    msg << "All sends in a group have to be defined before any of them is loaded. Attempt made to define serial send \"" 
                        << Name << "\" after send \"" << loaded_send->GetName() << "\" in the same group has already been loaded.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
                if ((reftype == UTL_PAT_REF_RegSend) != group->GetRegSendType()) {
                    std::stringstream msg;
                    msg << "All sends in a group have to be of same type, either DSP send or Register Send. Send "<< Name << " is a "
                        << ((reftype == UTL_PAT_REF_RegSend)? "Register":"DSP") << " Send. While the rest of group are of type "
                        << ((reftype == UTL_PAT_REF_RegSend)? "DSP.":"Register.");
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
                if (domainIdx != group->GetDomainIdx()) {
                    std::stringstream msg;
                    msg << "All sends in a group have to be in the same domain. Send \""<< Name << "\" is from domain \""
                        << ns.GetDomainName(domainIdx) << "\", while the rest of group are from domain \"" << ns.GetDomainName(group->GetDomainIdx()) << "\".";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
            }
        }

        UnsignedS max_word_size, min_word_size;
        if (reftype == UTL_PAT_REF_DSPSend) {
            GetConstraints (Pins, DIGITAL_CONSTR_DSP_SEND_WORD_SIZE, max_word_size, min_word_size);
            if (WordSize < min_word_size || WordSize > max_word_size) {
                std::stringstream msg;
                msg << "Attempt made to perform \"DefineSerialSend\" with a WordSize, " << WordSize << ", that is out of range of [" 
                    << min_word_size << ", " << max_word_size << "] for DSP send.";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
                return;
            }
        }
        else {
            GetConstraints (Pins, DIGITAL_CONSTR_REG_SEND_WORD_SIZE, max_word_size, min_word_size);
            if (WordSize < min_word_size || WordSize > max_word_size) {
                std::stringstream msg;
                msg << "Attempt made to perform \"DefineSerialSend\" with a WordSize, " << WordSize << ", that is out of range of [" 
                    << min_word_size << ", " << max_word_size << "] for register send.";
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
                return;
            }
        }
        // create a new waveform at generic level, here
        waveform = new UTL_DIGITAL_SEND_WAVEFORM(domainIdx,
                                                 sliceIdx,
                                                 dataRatio,
                                                 Name,
                                                 Pins, 
                                                 UTL_WAVEFORM_TYPE_DIGITAL_SEND, 
                                                 DIGITAL_SEND_SERIAL, 
                                                 reftype == UTL_PAT_REF_RegSend,
                                                 SendRef,
                                                 GroupName,
                                                 MaxWords,
                                                 WordSize,
                                                 WordOrientation);
        digitalSendManager->AddDigitalSend(waveform);

        //physical drivers validate this waveform
        bool valid_PR_DS_SSEND = false;
        if (SendRef == UTL_VOID) {
            UTL_DigitalSSendStruct value0(UTL_DigitalSSendStruct::SSend_NoRef, Pins, Name, Name, GroupName, MaxWords, WordSize, WordOrientation);
            valid_PR_DS_SSEND = PMan->ValidateProperty(DIGITAL_PR_DS_SSEND, value0);
        }
        else {
            UTL_DigitalSSendStruct value0(UTL_DigitalSSendStruct::SSend_WRef, Pins, Name, SendRef, GroupName, MaxWords, WordSize, WordOrientation);
            valid_PR_DS_SSEND = PMan->ValidateProperty(DIGITAL_PR_DS_SSEND, value0);
        }

        // if validate property fails, we'll remove the newly added waveform. 
        if (!valid_PR_DS_SSEND) {
            digitalSendManager -> RemoveDigitalSend (waveform);
            return;
        }

        // create a new waveform, if necessary, at physical driver, below; physical drivers' validate will be called again
        if (SendRef == UTL_VOID) {
            UTL_DigitalSSendStruct value0(UTL_DigitalSSendStruct::SSend_NoRef, Pins, Name, Name, GroupName, MaxWords, WordSize, WordOrientation);
            PMan->WriteProperty(DIGITAL_PR_DS_SSEND, value0);
        }
        else {
            UTL_DigitalSSendStruct value0(UTL_DigitalSSendStruct::SSend_WRef, Pins, Name, SendRef, GroupName, MaxWords, WordSize, WordOrientation);
            PMan->WriteProperty(DIGITAL_PR_DS_SSEND, value0);
        }
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"DefineSerialSend\" on pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
    }
}

StringS1D UTL_DIGITAL::GetSendNames ()
{
    IDRIVER_TRACE();
    StringS1D Names(1, "");
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->GetWaveformNames(Names);
    return Names;
}

DigitalSendInfoStruct UTL_DIGITAL::GetSendInfo (const StringS& Name)
{
    IDRIVER_TRACE();

    DigitalSendInfoStruct sendInfo;
    sendInfo.WordCount = 0;

    UTL_DIGITAL_SEND_WAVEFORM* waveform =  UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(Name);
    if (waveform) {
        sendInfo.WordCount       = waveform->GetWordCount();
        sendInfo.WordSize        = waveform->GetWordSize();
        sendInfo.Type            = waveform->GetDigitalSendType();
        sendInfo.WordOrientation = waveform->GetOrientation();
        sendInfo.SendRef         = waveform->GetDigitalPatRef();
        sendInfo.Pins            = waveform->GetPins();
        sendInfo.GroupName       = waveform->GetDigitalSendGroupName();
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"GetSendInfo\" with an invalid send name.", NO_SITES, Name, __FILE__, __LINE__);
    }
    return sendInfo;
}

void UTL_DIGITAL::ClearSend (const StringS& Name)
{
    IDRIVER_TRACE();

    UTL_DIGITAL_SEND_WAVEFORM_MANAGER *digitalSendManager = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance();
    // making sure that this waveform is not used by aother concurrent test section
    UTL_DIGITAL_SEND_WAVEFORM* waveform = digitalSendManager->FindDigitalSendWaveform(Name);
    if (!waveform) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ClearSend\" with an invalid send name.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if (UTL_CTestValidatePins(waveform->GetPins(), "ClearSend()")) { 

        UTL_DigitalPSendStruct value0(UTL_DigitalPSendStruct::PSend_Clear, Name);
        PMan->WriteProperty(DIGITAL_PR_DS_PSEND, value0);

        // delete this waveform from generic driver, here
        digitalSendManager -> RemoveDigitalSend (waveform);
        return;
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ClearSend\" on a send that contains pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
    }
}

void UTL_DIGITAL::ClearAllSends ()
{
    IDRIVER_TRACE();

    // making sure that we are not deleting waveforms used by other concurrent test section(s)
    UTL_CONST_WAVEFORM_MAP_ITERATOR iter;
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER *digitalSendManager = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance();
    UTL_WAVEFORM* waveform = digitalSendManager->GetFirstWaveform(iter);
    while (waveform) {
        if (!UTL_CTestValidatePins(waveform->GetPins(), "ClearAllSends()")) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ClearAllSends\" on a send that contains pins that have already been used by another concurrent test section.", NO_SITES, (StringS)waveform->GetName(), __FILE__, __LINE__);
            return;
        }
        waveform = digitalSendManager->GetNextWaveform(iter);
    }

    UTL_DigitalPSendStruct value0(UTL_DigitalPSendStruct::PSend_ClearAll);
    PMan->WriteProperty(DIGITAL_PR_DS_PSEND, value0);

    // delete all waveforms from generic driver, here
    digitalSendManager -> RemoveAllDigitalSends ();
}

void UTL_DIGITAL::LoadSend (const StringS& Name, const UnsignedM1D& DataM)
{
    IDRIVER_TRACE();

    UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(Name);
    if (!waveform) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"LoadSend\" with an invalid send name.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if (!UTL_CTestValidatePins(waveform->GetPins(), "LoadSend()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"LoadSend\" on a send that contains pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    UTL_DigitalSDataStruct value0(UTL_DigitalSDataStruct::SData_NoOffSet, Name, DataM);
    PMan->WriteProperty(DIGITAL_PR_DS_SDATA, value0);

    // waveform->SetIsLoaded(true); done at physical driver, below, if load was successful
}

void UTL_DIGITAL::LoadSend (const StringS& Name, const UnsignedM1D& DataM, const UnsignedM& Offset, const UnsignedM& WordCount)
{
    IDRIVER_TRACE();

    UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(Name);
    if(!waveform) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"LoadSend\" with an invalid send name.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if (!UTL_CTestValidatePins(waveform->GetPins(), "LoadSend()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"LoadSend\" on a send that contains pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    UTL_DigitalSDataStruct value0(UTL_DigitalSDataStruct::SData_WOffSet, Name, DataM, Offset, WordCount);
    PMan->WriteProperty(DIGITAL_PR_DS_SDATA, value0);

    // waveform->SetIsLoaded(true); done at physical driver, below, if load was successful
}

void UTL_DIGITAL::LoadSend (const StringS& Name, const UnsignedM1D& DataM, const UnsignedM& Offset, const UnsignedM& WordCount, const UnsignedM& Ratio)
{
    IDRIVER_TRACE();

    UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(Name);
    if(!waveform) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"LoadSend\" with an invalid send name.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if (!UTL_CTestValidatePins(waveform->GetPins(), "LoadSend()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"LoadSend\" on a send that contains pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    UTL_DigitalSDataStruct value0(UTL_DigitalSDataStruct::SData_Ratio, Name, DataM, Offset, WordCount, Ratio);
    PMan->WriteProperty(DIGITAL_PR_DS_SDATA, value0);

    // waveform->SetIsLoaded(true); done at physical driver, below, if load was successful
}

void UTL_DIGITAL::StartSend (const StringS& Name)
{
    StringS1D Names(1, Name);
    StartSend(Names);
}

void UTL_DIGITAL::StartSend (const StringS1D& Names)
{
    IDRIVER_TRACE();

    unsigned int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if (namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to start send");
    }

    UTLPatternNamespaceSupport ns(namespaceID);

    UTL_DIGITAL_SEND_WAVEFORM_MANAGER *digitalSendManager = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance();

    StringS firstSendName;
    bool firstSendIsRegSend;
    int firstSendDomainIdx;

    for (int i = 0; i < Names.GetSize(); i++) {
        UTL_DIGITAL_SEND_WAVEFORM* waveform = digitalSendManager->FindDigitalSendWaveform(Names[i]);
        if (!waveform) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"StartSend\" with an invalid send name.", NO_SITES, Names[i], __FILE__, __LINE__);
            return;
        }

        if (i==0) {
            firstSendName = waveform->GetName();
            firstSendIsRegSend = waveform->GetRegSendType();
            firstSendDomainIdx = waveform->GetDomainIdx();
        }
        else {
            if (firstSendIsRegSend) {
                // error, shouldn't have second one
                std::stringstream msg;
                msg << "Attempt made to perform \"StartSend\" with more than one send and the first one is a register send. "
                    << "Only one register send can be started at a time.  DSP send(s) and register send have to be started seperately.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
            else if (waveform->GetRegSendType()) {
                // this send can not be reg send, all sends have to be of the same type
                std::stringstream msg;
                msg << "Attempt made to perform \"StartSend\" with a mixture of DSP and register sends. DSP send(s) and register send have to be started seperately.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
            if (waveform->GetDomainIdx() != firstSendDomainIdx) {
                // this send has to have the same domain ID as the first send
                std::stringstream msg;
                msg << "Attempt made to perform \"StartSend\" on send \"" << Names[i] << "\" whose domain, \"" << ns.GetDomainName(waveform->GetDomainIdx())
                    << "\", is not the same as the domain, \"" << ns.GetDomainName(firstSendDomainIdx) << "\", of send \"" << firstSendName << "\" that has already been started.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
        }

        if (!UTL_CTestValidatePins(waveform->GetPins(), "StartSend()")) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"StartSend\" on a send that contains pins that have already been used by another concurrent test section.", NO_SITES, Names[i], __FILE__, __LINE__);
            return;
        }

        UTL_DIGITAL_SEND_GROUP *group = waveform->GetDigitalSendGroup();
        if (group) {
            if (!group->GetIsLoaded()) {
                std::stringstream msg;
                msg << "Please ensure that all the sends in the group, " << group->GetName() << ", have been loaded before calling \"StartSend\" on any of them.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Names[i], __FILE__, __LINE__);
                return;
            }
        }
        else {
            if(!waveform->GetIsLoaded()) {
                UTL_ReportError(UTL_ERR_INVALID_SETUP, "Attempt made to perform \"StartSend\" on a send that hasn't been loaded.", NO_SITES, Names[i], __FILE__, __LINE__);
                return;
            }
        }
    }

    if (firstSendIsRegSend) {
        digitalSendManager->SetStartedRegSend(Names[0]);
    }
    else {
        digitalSendManager->SetStartedDSPSends(Names);
    }

    UTL_DigitalSStartStruct value0(UTL_DigitalSStartStruct::SStart_NoSwitchMode, Names);
    PMan->WriteProperty(DIGITAL_PR_DS_START, value0);

    if (firstSendIsRegSend) {
        // if the burst is already running, moving 'Started Send' to 'Active Send' right away
        bool activateRegSend = value0.Result;
        if (activateRegSend) {
            unsigned int burstId = UTLBurstExecSupport::GetActiveBurstId();
            if (burstId != UTLBaseWrapper::InvalidID) {
                UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(burstId, UTL_PAT_REF_RegSend);
            }
        }
    }
}

void UTL_DIGITAL::StartSend (const StringS& Name, const UnsignedM1D& Offset, const UnsignedM1D& WordCount, const DigitalSendSwitchModeS& SwitchMode)
{
    StringS1D Names(1, Name);
    StartSend(Names, Offset, WordCount, SwitchMode);
}

void UTL_DIGITAL::StartSend (const StringS1D& Names, const UnsignedM1D& Offset, const UnsignedM1D& WordCount, const DigitalSendSwitchModeS& SwitchMode)
{
    IDRIVER_TRACE();

    unsigned int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if (namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to start send");
    }

    UTLPatternNamespaceSupport ns(namespaceID);

    UTL_DIGITAL_SEND_WAVEFORM_MANAGER *digitalSendManager = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance();

    StringS firstSendName;
    bool firstSendIsRegSend;
    int firstSendDomainIdx;

    for(int i = 0; i < Names.GetSize(); i++) {
        UTL_DIGITAL_SEND_WAVEFORM* waveform = digitalSendManager->FindDigitalSendWaveform(Names[i]);
        if (!waveform) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"StartSend\" with an invalid send name.", NO_SITES, Names[i], __FILE__, __LINE__);
            return;
        }
        if (i==0) {
            firstSendName      = waveform->GetName();
            firstSendIsRegSend = waveform->GetRegSendType();
            firstSendDomainIdx = waveform->GetDomainIdx();
        }
        else {
            if (firstSendIsRegSend) {
                // error, shouldn't have second one
                std::stringstream msg;
                msg << "Attempt made to perform \"StartSend\" with more than one send and the first one is a register send. "
                    << "Only one register send can be started at a time.  DSP send(s) and register send have to be started seperately.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
            else if (waveform->GetRegSendType()) {
                // this send can not be reg send, all sends have to be of the same type
                std::stringstream msg;
                msg << "Attempt made to perform \"StartSend\" with a mixture of DSP and register sends. DSP send(s) and register send have to be started seperately.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
            if (waveform->GetDomainIdx() != firstSendDomainIdx) {
                // this send has to have the same domain ID as the first send
                std::stringstream msg;
                msg << "Attempt made to perform \"StartSend\" on send \"" << Names[i] << "\" whose domain, \"" << ns.GetDomainName(waveform->GetDomainIdx())
                    << "\", is not the same as the domain, \"" << ns.GetDomainName(firstSendDomainIdx) << "\", of send \"" << firstSendName << "\" that has already been started.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
        }

        if (!UTL_CTestValidatePins(waveform->GetPins(), "StartSend()")) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"StartSend\" on a send that contains pins that have already been used by another concurrent test section.", NO_SITES, Names[i], __FILE__, __LINE__);
            return;
        }

        UTL_DIGITAL_SEND_GROUP *group = waveform->GetDigitalSendGroup();
        if (group) {
            if (!group->GetIsLoaded()) {
                std::stringstream msg;
                msg << "Please ensure that all the sends in the group, " << group->GetName() << ", have been loaded before calling \"StartSend\" on any of them.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Names[i], __FILE__, __LINE__);
                return;
            }
        }
        else {
            if (!waveform->GetIsLoaded()) {
                UTL_ReportError(UTL_ERR_INVALID_SETUP, "Attempt made to perform \"StartSend\" on a send that hasn't been loaded.", NO_SITES, Names[i], __FILE__, __LINE__);
                return;
            }
        }
    }

    if (firstSendIsRegSend) {
        digitalSendManager->SetStartedRegSend(Names[0]);
    }
    else {
        digitalSendManager->SetStartedDSPSends(Names);
    }

    UTL_DigitalSStartStruct value0(UTL_DigitalSStartStruct::SStart_WSwitchMode, Names, Offset, WordCount, SwitchMode);
    PMan->WriteProperty(DIGITAL_PR_DS_START, value0);

    if (firstSendIsRegSend) {
        // if the burst is already running, moving 'Started Send' to 'Active Send' right away
        bool activateRegSend = value0.Result;
        if (activateRegSend) {
            unsigned int burstId = UTLBurstExecSupport::GetActiveBurstId();
            if (burstId != UTLBaseWrapper::InvalidID) {
                UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(burstId, UTL_PAT_REF_RegSend);
            }
        }
    }
}

// 13. DIGITAL DSP CAPTURED
void UTL_DIGITAL::DefineParallelCapture (const PinML& Pins , const StringS& Name, const UnsignedS& MaxWords)
{
    DefineParallelCapture(Pins, Name, UTL_VOID /*CaptureRef*/, MaxWords);
}

void UTL_DIGITAL::DefineParallelCapture (const PinML& Pins, const StringS& Name, const StringS& CaptureRef, const UnsignedS& MaxWords)
{
    IDRIVER_TRACE();

    unsigned int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if (namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to define parallel capture");
    }

    if (Pins.GetBasicTypes().AnyEqual(PINTYPE_NULL_PIN)) {
        std::stringstream msg;
        msg << "Attempt made to perform \"DefineParallelCapture\" with null pin(s): " << Pins;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if (!Pins.ValidGroup()) {
        std::stringstream msg;
        msg << "Attempt made to perform \"DefineParallelCapture\" with invalid pin(s): " << Pins;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
        return;
    }
    if (UTL_CTestValidatePins(Pins, "DefineParallelCapture()")) {
        UTLPatternNamespaceSupport ns(namespaceID);
        int domainIdx = 0;
        int dataRatio = 1;
        int sliceIdx  = 0;
        if (ns.GetNumDigitalSlices() > 1) {
            UTLDigitalSliceIter slice_iter(ns);
            for (slice_iter.Begin(); !slice_iter.End(); ++slice_iter) {
                const PinML slice_pins = ns.GetPins(*slice_iter);
                if (Pins.HasIntersection(slice_pins)) {
                    if (Pins <= slice_pins) {
                        domainIdx = (*slice_iter).GetDomainIndex();
                        dataRatio = (*slice_iter).GetDataRatio();
                        sliceIdx  = (*slice_iter).GetSliceIndex();
                        break;
                    }
                    else {
                        std::stringstream msg;
                        msg << "DefineParallelCapture(" << Pins << ", " << Name << "): All pins must be inclusive to a single Domain and Data Ratio. ";
                        msg << "Domain " << ns.GetDomainName(*slice_iter) << ", Data Ratio " << (*slice_iter).GetDataRatio() << ", Pins " << slice_pins << ".";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return;
                    }
                }
            }
        }
        UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();
        UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = digitalCaptureManager->FindDigitalCaptureWaveform(Name, false);
        if (waveform) {
            // delete this waveform from physical driver, below
            UTL_DigitalPCaptStruct value0(UTL_DigitalPCaptStruct::PCapture_Clear, Name);
            PMan->WriteProperty(DIGITAL_PR_DC_PCAPT, value0);
            // delete this waveform from generic driver, here
            digitalCaptureManager -> RemoveDigitalCapture (waveform);
            waveform = NULL;
        }

        //  When using data ratio other than 1, the word-count needs to be a multiple of the data-ratio value
        if ((MaxWords / dataRatio * dataRatio) != MaxWords) {

            std::stringstream msg;
            msg << "Attempt made to perform \"DefineParallelCapture\" with WordCount  " << MaxWords
                << ", which is not multiple of the data-ratio value: " << dataRatio;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }

        const StringS& refName = (CaptureRef!=UTL_VOID)?CaptureRef:Name;
        UTL::PinML refPins;
        UTLPatternSupport::UpdatePinReferenceInfo(refName);
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(refName, refPins);
        if (reftype != UTL_PAT_REF_Capture) {
            std::stringstream msg;
            msg << "Attempt made to perform \"DefineParallelCapture\" with an invalid capture reference name \"" << refName 
                << "\". Capture reference name cannot be found in current pattern Namespace. Current PatternSetup is \""
                << UTLDigitalSetupSupport(UTLTestProgSupport::GetActiveDigitalID()).GetName()
                << "\", Namespace is \"" << ns.GetName() << "\".";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }

        if (!(Pins<=refPins)) {
            // error, pins in pattern DSP reference need to be a superset of the pins in this digital waveform
            std::stringstream msg;
            msg << "Attempt made to perform \"DefineParallelCapture\" with invalid pins, \"" << Pins
                << "\".  In pattern reference \"" << refName << "\", pins, \"" << refPins 
                << "\", doesn't completely contain pins, \"" << Pins << "\", in capture \"" 
                << Name << "\" definition.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }
        // create this waveform in generic driver, here
        digitalCaptureManager->Add(new UTL_DIGITAL_CAPTURE_WAVEFORM(domainIdx,
                                                                    sliceIdx,
                                                                    dataRatio,
                                                                    Name,
                                                                    Pins, 
                                                                    UTL_WAVEFORM_TYPE_DIGITAL_CAPTURE, 
                                                                    DIGITAL_CAPTURE_PARALLEL, 
                                                                    CaptureRef,
                                                                    MaxWords,
                                                                    Pins.GetNumPins(), // wordSize. Doesn't apply to parallel capture
                                                                    WORD_MSB_FIRST));

        //physical drivers validate this waveform
        bool valid_PR_DC_PCAPT = false;
        if (CaptureRef == UTL_VOID) {
            UTL_DigitalPCaptStruct value0(UTL_DigitalPCaptStruct::PCapture_NoRef, Pins, Name, Name, MaxWords);
            valid_PR_DC_PCAPT = PMan->ValidateProperty(DIGITAL_PR_DC_PCAPT, value0);
        }
        else {
            UTL_DigitalPCaptStruct value0(UTL_DigitalPCaptStruct::PCapture_WRef, Pins, Name, CaptureRef,  MaxWords);
            valid_PR_DC_PCAPT = PMan->ValidateProperty(DIGITAL_PR_DC_PCAPT, value0);
        }
        // if validate property fails, we'll remove the newly added waveform. 
        if (!valid_PR_DC_PCAPT) {
            digitalCaptureManager -> RemoveDigitalCapture (waveform);
            return;
        }

        // create a new waveform, if necessary, at physical driver, below; physical drivers' validate will be called again
        if (CaptureRef == UTL_VOID) {
            UTL_DigitalPCaptStruct value0(UTL_DigitalPCaptStruct::PCapture_NoRef, Pins, Name, Name, MaxWords);
            PMan->WriteProperty(DIGITAL_PR_DC_PCAPT, value0);
        }
        else {
            UTL_DigitalPCaptStruct value0(UTL_DigitalPCaptStruct::PCapture_WRef, Pins, Name, CaptureRef,  MaxWords);
            PMan->WriteProperty(DIGITAL_PR_DC_PCAPT, value0);
        }
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"DefineParallelCapture\" on pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
    }
}

void UTL_DIGITAL::DefineSerialCapture (const PinML& Pins, const StringS& Name, const UnsignedS& MaxWords, const UnsignedS& WordSize, const WordOrientationS& WordOrientation)
{
    DefineSerialCapture (Pins, Name, UTL_VOID /*CaptureRef*/, MaxWords, WordSize, WordOrientation);
}

void UTL_DIGITAL::DefineSerialCapture (const PinML& Pins, const StringS& Name, const StringS& CaptureRef, const UnsignedS& MaxWords, const UnsignedS& WordSize, const WordOrientationS& WordOrientation)
{
    IDRIVER_TRACE();

    unsigned int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if (namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to define serial capture");
    }

    if (!Pins.ValidGroup()) {
        std::stringstream msg;
        msg << "Attempt made to perform \"DefineSerialCapture\" with invalid pin(s): " << Pins;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
        return;
    }
    if (UTL_CTestValidatePins(Pins, "DefineSerialCapture()")) {
        unsigned nPins = Pins.GetNumPins();
        if (nPins > 1) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"DefineSerialCapture\" with more than 1 pin per site.", NO_SITES, Name, __FILE__, __LINE__);
            return;
        }
        UTLPatternNamespaceSupport ns(namespaceID);
        int domainIdx = 0;
        int dataRatio = 1;
        int sliceIdx  = 0;
        if (ns.GetNumDigitalSlices() > 1) {
            UTLDigitalSliceIter slice_iter(ns);
            for (slice_iter.Begin(); !slice_iter.End(); ++slice_iter) {
                const PinML slice_pins = ns.GetPins(*slice_iter);
                if (Pins.HasIntersection(slice_pins)) {
                    domainIdx = (*slice_iter).GetDomainIndex();
                    dataRatio = (*slice_iter).GetDataRatio();
                    sliceIdx  = (*slice_iter).GetSliceIndex();
                    break;
                }
            }
        }
        UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();
        UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = digitalCaptureManager->FindDigitalCaptureWaveform(Name, false);
        if (waveform) {
            // delete this waveform from physical driver, below
            UTL_DigitalPCaptStruct value0(UTL_DigitalPCaptStruct::PCapture_Clear, Name);
            PMan->WriteProperty(DIGITAL_PR_DC_PCAPT, value0);
            // delete this waveform from generic driver, here
            digitalCaptureManager -> RemoveDigitalCapture (waveform);
            waveform = NULL;
        }

        UnsignedS max_word_size, min_word_size;
        GetConstraints (Pins, DIGITAL_CONSTR_CAPTURE_WORD_SIZE, max_word_size, min_word_size);
        if (WordSize < min_word_size || WordSize > max_word_size)
        {
            std::stringstream msg;
            msg << "Attempt made to perform \"DefineSerialCapture\" with a WordSize, " << WordSize << ", that is out of range of [" << min_word_size << ", " << max_word_size << "]";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }

        //  Word-size times word-count must be a multiple of the data-ratio value
        if ((MaxWords * WordSize / dataRatio * dataRatio) != MaxWords * WordSize) {

            std::stringstream msg;
            msg << "Attempt made to perform \"DefineSerialCapture\" with MaxWords * WordSize = " << MaxWords * WordSize
                << ", which is not multiple of the data-ratio value: " << dataRatio;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }


        const StringS& refName = (CaptureRef!=UTL_VOID)?CaptureRef:Name;
        UTL::PinML refPins;
        UTLPatternSupport::UpdatePinReferenceInfo(refName);
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(refName, refPins);
        if (reftype != UTL_PAT_REF_Capture) {
            std::stringstream msg;
            msg << "Attempt made to perform \"DefineSerialCapture\" with an invalid capture reference name \"" << refName 
                << "\". Capture reference name cannot be found in current pattern Namespace. Current PatternSetup is \""
                << UTLDigitalSetupSupport(UTLTestProgSupport::GetActiveDigitalID()).GetName()
                << "\", Namespace is \"" << UTLPatternNamespaceSupport(namespaceID).GetName() << "\".";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }

        if (!(Pins <= refPins)) {
            // error, pins in pattern DSP reference need to be a superset of the pins in this digital waveform
            std::stringstream msg;
            msg << "Attempt made to perform \"DefineSerialCapture\" with invalid pins, \"" << Pins
                << "\".  In pattern reference \"" << refName << "\", pins, \"" << refPins 
                << "\", doesn't completely contain pins, \"" << Pins << "\", in capture \"" 
                << Name << "\" definition.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, Name, __FILE__, __LINE__);
            return;
        }
        // create a new waveform at generic level, here
        digitalCaptureManager->Add(new UTL_DIGITAL_CAPTURE_WAVEFORM(domainIdx,
                                                                    sliceIdx,
                                                                    dataRatio,
                                                                    Name,
                                                                    Pins, 
                                                                    UTL_WAVEFORM_TYPE_DIGITAL_CAPTURE, 
                                                                    DIGITAL_CAPTURE_SERIAL, 
                                                                    CaptureRef,
                                                                    MaxWords,
                                                                    WordSize,
                                                                    WordOrientation));

        //physical drivers validate this waveform
        bool valid_PR_DC_SCAPT = false;
        if (CaptureRef == UTL_VOID) {
            UTL_DigitalSCaptStruct value0(UTL_DigitalSCaptStruct::SCapture_NoRef, Pins, Name, Name, MaxWords, WordSize, WordOrientation);
            valid_PR_DC_SCAPT = PMan->ValidateProperty(DIGITAL_PR_DC_SCAPT, value0);
        }
        else {
            UTL_DigitalSCaptStruct value0(UTL_DigitalSCaptStruct::SCapture_WRef, Pins, Name, CaptureRef, MaxWords, WordSize, WordOrientation);
            valid_PR_DC_SCAPT = PMan->ValidateProperty(DIGITAL_PR_DC_SCAPT, value0);
        }
        // if validate property fails, we'll remove the newly added waveform. 
        if (!valid_PR_DC_SCAPT) {
            digitalCaptureManager -> RemoveDigitalCapture (waveform);
            return;
        }

        // create a new waveform, if necessary, at physical driver, below; physical drivers' validate will be called again
        if (CaptureRef == UTL_VOID) {
            UTL_DigitalSCaptStruct value0(UTL_DigitalSCaptStruct::SCapture_NoRef, Pins, Name, Name, MaxWords, WordSize, WordOrientation);
            PMan->WriteProperty(DIGITAL_PR_DC_SCAPT, value0);
        }
        else {
            UTL_DigitalSCaptStruct value0(UTL_DigitalSCaptStruct::SCapture_WRef, Pins, Name, CaptureRef, MaxWords, WordSize, WordOrientation);
            PMan->WriteProperty(DIGITAL_PR_DC_SCAPT, value0);
        }
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"DefineSerialCapture\" on pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
    }
}

StringS1D UTL_DIGITAL::GetCaptureNames ()
{
    IDRIVER_TRACE();
    StringS1D Names(1, "");
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()->GetWaveformNames(Names);
    return Names;
}

DigitalCaptureInfoStruct UTL_DIGITAL::GetCaptureInfo (const StringS& Name)
{
    IDRIVER_TRACE();
    DigitalCaptureInfoStruct captureInfo;
    captureInfo.MaxWords = 0;

    UTL_DIGITAL_CAPTURE_WAVEFORM* waveform =  UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()->FindDigitalCaptureWaveform(Name);
    if (waveform) {
        captureInfo.MaxWords        = waveform->GetWordCount();
        captureInfo.WordSize        = waveform->GetWordSize();
        captureInfo.Type            = waveform->GetDigitalCaptureType();
        captureInfo.WordOrientation = waveform->GetOrientation();
        captureInfo.Pins            = waveform->GetPins();
        captureInfo.CaptureRef      = waveform->GetDigitalPatRef();
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"GetCaptureInfo\" with an invalid capture name.", NO_SITES, Name, __FILE__, __LINE__);
    }
    return captureInfo;
}

void UTL_DIGITAL::ClearCapture (const StringS& Name)
{
    IDRIVER_TRACE();

    // making sure that this waveform is not used by aother concurrent test section
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();
    UTL_DIGITAL_CAPTURE_WAVEFORM* waveform =  digitalCaptureManager->FindDigitalCaptureWaveform(Name);
    if (!waveform) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ClearCapture\" with an invalid capture name.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if (UTL_CTestValidatePins(waveform->GetPins(), "ClearCapture()")) { 

        UTL_DigitalPCaptStruct value0(UTL_DigitalPCaptStruct::PCapture_Clear, Name);
        PMan->WriteProperty(DIGITAL_PR_DC_PCAPT, value0);

        // delete this waveform from generic driver, here
        digitalCaptureManager -> RemoveDigitalCapture (waveform);
        return;
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ClearCapture\" on a capture that contains pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
    }
}

void UTL_DIGITAL::ClearAllCaptures ()
{
    IDRIVER_TRACE();

    // making sure that we are not deleting waveforms used by other concurrent test section(s)
    UTL_CONST_WAVEFORM_MAP_ITERATOR iter;
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();
    UTL_WAVEFORM* waveform = digitalCaptureManager->GetFirstWaveform(iter);
    while (waveform) {
        if (!UTL_CTestValidatePins(waveform->GetPins(), "ClearAllCaptures()")) { 
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ClearAllCaptures\" on a capture that contains pins that have already been used by another concurrent test section.", NO_SITES, (StringS)waveform->GetName(), __FILE__, __LINE__);
            return;
        }
        waveform = digitalCaptureManager->GetNextWaveform(iter);
    }

    UTL_DigitalPCaptStruct value0(UTL_DigitalPCaptStruct::PCapture_ClearAll);
    PMan->WriteProperty(DIGITAL_PR_DC_PCAPT, value0);

    // delete all waveforms from generic driver, here
    digitalCaptureManager -> RemoveAllDigitalCaptures ();
}

void UTL_DIGITAL::StartCapture (const StringS& Name)
{
    StringS1D Names(1, Name);
    StartCapture(Names, UTL_VOID /*Offset*/, UTL_VOID /*MaxWords*/);
}

void UTL_DIGITAL::StartCapture (const StringS1D& Names)
{
    StartCapture(Names, UTL_VOID /*Offset*/, UTL_VOID /*MaxWords*/);
}

void UTL_DIGITAL::StartCapture (const StringS& Name, const UnsignedM1D& Offset, const UnsignedS1D& MaxWords)
{
    StringS1D Names(1, Name);
    StartCapture(Names, Offset, MaxWords);
}

void UTL_DIGITAL::StartCapture (const StringS1D& Names, const UnsignedM1D& Offset, const UnsignedS1D& MaxWords)
{
    IDRIVER_TRACE();

    unsigned int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if (namespaceID == UTLBaseWrapper::InvalidID) {
        UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to start capture");
    }

    UTLPatternNamespaceSupport ns(namespaceID);

    if (Names.GetSize() <= 0)  {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"StartCapture\" with empty list.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    StringS firstCaptureName;
    int firstCaptureDomainIdx;

    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();
    for (int i = 0; i < Names.GetSize(); i++) {

        // make sure capture with this name does exist
        UTL_DIGITAL_CAPTURE_WAVEFORM* waveform =  digitalCaptureManager->FindDigitalCaptureWaveform(Names[i]);
        if (!waveform) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"StartCapture\" with an invalid capture name.", NO_SITES, Names[i], __FILE__, __LINE__);
            return;
        }
        if (!UTL_CTestValidatePins(waveform->GetPins(), "StartCapture()")) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"StartCapture\" on a capture that contains pins that have already been used by another concurrent test section.", NO_SITES, Names[i], __FILE__, __LINE__);
            return;
        }

        // we allow pin overlap between captures

        // make sure captures are compatiable with each other

        if (i == 0) {
            // get the reference type, wordCount, wordSize and orientation
            firstCaptureName = waveform->GetName();
            firstCaptureDomainIdx = waveform->GetDomainIdx();
        }
        if (waveform->GetDomainIdx() != firstCaptureDomainIdx) {
            std::stringstream msg;
            msg << "Attempt made to perform \"StartCapture\" on a capture \"" << Names[i] << "\" whose domain, \"" << ns.GetDomainName(waveform->GetDomainIdx())
                << "\", is not the same as the domain, \"" << ns.GetDomainName(firstCaptureDomainIdx) << "\", of capture \"" << firstCaptureName << "\" that has already been started.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
    }

    // remember that these captures have been started 
    digitalCaptureManager->SetStartedDigitalCaptures(Names);
    // send start capture property to physical driver
    UTL_DigitalCStartStruct::CStartTaskType taskType =  UTL_DigitalCStartStruct::CStart_NoOffset;

    if ((Offset != UTL_VOID) || (MaxWords != UTL_VOID)) taskType = UTL_DigitalCStartStruct::CStart_WOffset;

    UTL_DigitalCStartStruct value0(taskType, Names, Offset, MaxWords);
    PMan->WriteProperty(DIGITAL_PR_DC_START, value0);

    // if the burst is already running, moving 'Started Captures' to 'Active Captures' right away
    bool activateCaptures = value0.Result;
    if (activateCaptures)
    {
        unsigned int burstId = UTLBurstExecSupport::GetActiveBurstId();
        if (burstId != UTLBaseWrapper::InvalidID)
        {
            UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(burstId, UTL_PAT_REF_Capture);
        }
    }

}

BoolM UTL_DIGITAL::WaitForCapture (const StringS& Name)
{
    IDRIVER_TRACE();
    UTL_MEASURE_WAIT_TIME();
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();
    UTL_DIGITAL_CAPTURE_WAVEFORM* waveform =  digitalCaptureManager->FindDigitalCaptureWaveform(Name);
    if (!waveform) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"WaitForCapture\" with an invalid capture name.", NO_SITES, Name, __FILE__, __LINE__);
        return false;
    }

    if (!UTL_CTestValidatePins(waveform->GetPins(), "WaitForCapture()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"WaitForCapture\" on a capture that contains pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
        return false;
    }

    if (!digitalCaptureManager->DigitalCaptureActive(waveform) && UTL_DRIVER_MANAGER::isSimulator() == false) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"WaitForCapture\" on a capture that is not referenced in the last executed pattern(s).", NO_SITES, Name, __FILE__, __LINE__);
        return false;
    }

    if (!UTL_DRIVER_MANAGER::isSimulator() || PMan->IsVirtualTestDriverActive()) {
        BoolM timeoutStatus(bool(false));
        UTL_DigitalCWaitStruct value0(Name, timeoutStatus);
        PMan->GetProperty(DIGITAL_PR_DC_WAIT, value0);
        return timeoutStatus;
    }

    return false;
}

void UTL_DIGITAL::ReadCapture (const StringS& Name, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue)
{
    ReadCapture(Name, UTL_VOID /*Offset*/, UTL_VOID /*WordCount*/, Data, SimulatedValue);
}

void UTL_DIGITAL::ReadCapture (const StringS& Name, const UnsignedM& Offset, const UnsignedS& WordCount, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue)
{
    IDRIVER_TRACE();
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();
    UTL_DIGITAL_CAPTURE_WAVEFORM* waveform =  digitalCaptureManager->FindDigitalCaptureWaveform(Name);
    if (!waveform) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ReadCapture\" with an invalid capture name.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if (!UTL_CTestValidatePins(waveform->GetPins(), "ReadCapture()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ReadCapture\" on a capture that contains pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if (!digitalCaptureManager->DigitalCaptureActive(waveform) && UTL_DRIVER_MANAGER::isSimulator() == false) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ReadCapture\" on a capture that is not referenced in the last executed pattern(s).", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if ((UTL_DRIVER_MANAGER::isSimulator() == true) && !(SimulatedValue == UTL_VOID)
        && !PMan->IsVirtualTestDriverActive()) {
        Data = SimulatedValue;     
        return;
    }

#if 0  // Will resize data array up to actual number of captured words
    UnsignedM Count(0);
    UTL_DigitalCWordCountStruct value0(Name, Count);
    PMan->GetProperty(DIGITAL_PR_DC_WORDC, value0);

    unsigned int maxWordCount = 0;

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();
        unsigned int siteWordCount =  (unsigned int) Count[site];

        if (Offset != UTL_VOID)
            siteWordCount = std::min(siteWordCount, siteWordCount - (unsigned int) Offset[site]);

        maxWordCount = std::max(maxWordCount, siteWordCount);
    }

    if (WordCount != UTL_VOID)
        maxWordCount = std::min(maxWordCount, (unsigned int ) WordCount);

    maxWordCount = min(maxWordCount, waveform->GetWordCount());
#else  // Will resize data array up to number of words defined in the capture
    unsigned int maxWordCount = waveform->GetWordCount();
#endif

    if (waveform->GetDigitalCaptureType() == DIGITAL_CAPTURE_PARALLEL)
    {
        maxWordCount *= (waveform->GetPins().GetNumPins() + 31) / 32;  //32 pins per word
    }
    else
    {
        maxWordCount *= (waveform->GetWordSize() + 31) / 32;           //32 bits per word
    }
    
    if (Data.GetSize() < maxWordCount)
    {
        Data.Resize(maxWordCount);
    }

    // go the physical driver to read the capture data
    if ((Offset == UTL_VOID) && (WordCount == UTL_VOID)) {
        UTL_DigitalCReadStruct value0(UTL_DigitalCReadStruct::CRead_NoOffSet, Name, Offset, WordCount, Data);
        PMan->GetProperty(DIGITAL_PR_DC_RCAPT, value0);
    }
    else {
        UTL_DigitalCReadStruct value0(UTL_DigitalCReadStruct::CRead_WOffSet, Name, Offset, WordCount, Data);
        PMan->GetProperty(DIGITAL_PR_DC_RCAPT, value0);
    }
}

void UTL_DIGITAL::ReadCaptureWordCount (const StringS& Name, UnsignedM &Count, const UnsignedM& SimulatedValue)
{
    IDRIVER_TRACE();
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();
    UTL_DIGITAL_CAPTURE_WAVEFORM* waveform =  digitalCaptureManager->FindDigitalCaptureWaveform(Name);
    if (!waveform) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ReadCaptureWordCount\" with an invalid capture name.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if (!UTL_CTestValidatePins(waveform->GetPins(), "ReadCaptureWordCount()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ReadCaptureWordCount\" on a capture that contains pins that have already been used by another concurrent test section.", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if(!digitalCaptureManager->DigitalCaptureActive(waveform) && UTL_DRIVER_MANAGER::isSimulator() == false ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"ReadCaptureWordCount\" on a capture that is not referenced in the last executed pattern(s).", NO_SITES, Name, __FILE__, __LINE__);
        return;
    }

    if ((UTL_DRIVER_MANAGER::isSimulator() == true) && !(SimulatedValue == UTL_VOID)
        && !PMan->IsVirtualTestDriverActive()) {
        Count = SimulatedValue;     
        return;
    }

    Count = unsigned(0);
    UTL_DigitalCWordCountStruct value0(Name, Count);
    PMan->GetProperty(DIGITAL_PR_DC_WORDC, value0);
}

// 14. DIGITAL SYNCHRONIZATION OF INSTRUMENTS
void UTL_DIGITAL::ConnectSyncRefs (const  StringS& Name)
{
    IDRIVER_TRACE();
    unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::ConnectSyncRefs()", -1, false);
    UTLBurstExecSupport exec_obj(burstId);
    UTLBurstLoaderSupport loader(exec_obj.GetLoader());
    if(loader.Valid()) {
        int loaderId(loader.GetID());
        int connectedLoaderId(UTLRuntimeSupport::GetConnectedSyncRefLoaderId());
        if((connectedLoaderId != -1) && (loaderId != connectedLoaderId)) {
            UTLBurstLoaderSupport connectedLoader(connectedLoaderId);
            char buff[1024];
            sprintf(buff, "DIGITAL.ConnectSyncRefs() - Failed to connect sync reference for burst \"%s\". Detected active sync reference connection from the previous burst \"%s\". Use DIGITAL.DisconnectSyncRefs() to disconnect sync references before making new connections.",
                            (const char *)Name, (const char *)connectedLoader.GetFullName());
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            return;
        }
        bool isConnected(UTL_SyncReference_ConnectPattern(loaderId));
        if(!isConnected)
            return;
        UTLRuntimeSupport::SetConnectedSyncRefLoaderId(loaderId);
        UTL_DigitalSyncRefStruct value0(SBTask_ConSyncRefs, loaderId);
        PMan->WriteProperty(DIGITAL_PR_SB_EXEC, value0);
    }
}

StringS1D UTL_DIGITAL::GetSyncRefs (const StringS& Name)
{
    IDRIVER_TRACE();
    unsigned int burstId = UTLBurstExecSupport::CalculateBurst(Name, "DIGITAL::GetSyncRefs()", -1, false);
    UTLBurstExecSupport exec_obj(burstId);
    UTLBurstLoaderSupport loader(exec_obj.GetLoader());
    if(loader.Valid()) {
        std::vector<pair<int,int> > syncRefIds(loader.GetSyncReferences());
        StringS1D syncRefStrs;
        syncRefStrs.Resize(syncRefIds.size(), SV_CONTENT_LOSE);
        int index(0);
        for(std::vector<pair<int,int> >::iterator itr(syncRefIds.begin()), etr(syncRefIds.end()); itr != etr; ++itr) {
            const char* syncRefStr(UTLPatternSupport::GetSyncRefName(itr->second));
            syncRefStrs[index++] = syncRefStr;
        }
        return syncRefStrs;
    }
    return StringS1D();
}

void UTL_DIGITAL::ConnectSyncRefTrigger (const StringS& SyncRef, const PinM& Pin, const DigitalCmpPathS& CmpPath, const EdgeTypeS& EdgeType, const DigitalTriggerModeS& TriggerMode)
{
    IDRIVER_TRACE();
    // task 5
    UTLSyncReferenceSupport::SyncType syncType = UTLSyncReferenceSupport::GetSyncType(SyncRef);
    if (syncType != UTLSyncReferenceSupport::PinSyncType) {
        std::stringstream msg;
        msg << "Attempt made to perform \"ConnectSyncRefTrigger\" with invalid SyncType. Only pin-controlled Sync References are allowed.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, SyncRef, __FILE__, __LINE__);
        return;
    }
    if (UTL_CTestValidatePins(Pin, "ConnectSyncRefTrigger()")) {
        if (!UTLSyncReferenceSupport::IsValidSyncName(SyncRef, UTLSyncReferenceSupport::PinSyncType)) {
            std::stringstream msg;
            msg << "Invalid SyncRef \"" << SyncRef << "\" passed to ConnectSyncRefTrigger()" << std::endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
            return;
        }
        UTL_DigitalSyncRefStruct value0(SBTask_ConPinRefTrg, SyncRef, Pin, CmpPath, EdgeType, TriggerMode);
        PMan->WriteProperty(DIGITAL_PR_SB_EXEC, value0);
        if (value0.GetStatus() != SB_STATE_STATUS_ERROR_STATE)
            SyncRefInfoCache::Instance().Save(value0);
    }
}

void UTL_DIGITAL::ConnectSyncRefClock (const StringS& SyncRef, const PinM& Pin, const DigitalCmpPathS& CmpPath, const EdgeTypeS& EdgeType)
{
    IDRIVER_TRACE();
    // task 6
    UTLSyncReferenceSupport::SyncType syncType = UTLSyncReferenceSupport::GetSyncType(SyncRef);
    if (syncType != UTLSyncReferenceSupport::PinSyncType) {
        std::stringstream msg;
        msg << "Attempt made to perform \"ConnectSyncRefClock\" with invalid SyncType. Only pin-controlled Sync References are allowed.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, SyncRef, __FILE__, __LINE__);
        return;
    }
    if (UTL_CTestValidatePins(Pin, "ConnectSyncRefClock()")) {
        if (!UTLSyncReferenceSupport::IsValidSyncName(SyncRef, UTLSyncReferenceSupport::PinSyncType)) {
            std::stringstream msg;
            msg << "Invalid SyncRef \"" << SyncRef << "\" passed to ConnectSyncRefClock()" << std::endl;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
            return;
        }
        UTL_DigitalSyncRefStruct value0(SBTask_ConPinRefClk, SyncRef, Pin, CmpPath, EdgeType, DigitalTriggerModeS(int(-1)));
        PMan->WriteProperty(DIGITAL_PR_SB_EXEC, value0);
        if (value0.GetStatus() != SB_STATE_STATUS_ERROR_STATE)
            SyncRefInfoCache::Instance().Save(value0);
    }
}

void UTL_DIGITAL::DisconnectSyncRefs ()
{
    IDRIVER_TRACE();
    // task 7
    UTLRuntimeSupport::SetConnectedSyncRefLoaderId(-1);
    SyncRefInfoCache::Instance().DeleteAll();
    UTL_DigitalSyncRefStruct value0(SBTask_DisconnectAll);
    PMan->WriteProperty(DIGITAL_PR_SB_EXEC, value0);
    UTL_SyncReference_DisconnectPattern();
}

void UTL_DIGITAL::DisconnectSyncRef (const StringS& SyncRef)
{
    IDRIVER_TRACE();
    // task 8
    if (!UTLSyncReferenceSupport::IsValidSyncName(SyncRef, UTLSyncReferenceSupport::PinSyncType)) {
        std::stringstream msg;
        msg << "Invalid SyncRef \"" << SyncRef << "\" passed to DisconnectSyncRef()" << std::endl;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
        return;
    }
    SyncRefInfoCache::Instance().Delete(SyncRef);
    UTL_DigitalSyncRefStruct value0(SBTask_DiscSyncRef, SyncRef);
    PMan->WriteProperty(DIGITAL_PR_SB_EXEC, value0);
}

DigitalSyncRefInfoStruct UTL_DIGITAL::GetSyncRefPinInfo (const StringS& SyncRef)
{
    IDRIVER_TRACE();
    DigitalSyncRefInfoStruct info = SyncRefInfoCache::Instance().Get(SyncRef);
    return info;
}

void UTL_DIGITAL::ClearSyncRefTriggerLatch (const StringS& SyncRef)
{
    IDRIVER_TRACE();
    // task 13
    if (!UTLSyncReferenceSupport::IsValidSyncName(SyncRef, UTLSyncReferenceSupport::PinSyncType)) {
        std::stringstream msg;
        msg << "Invalid SyncRef \"" << SyncRef << "\" passed to ClearSyncRefTriggerLatch()" << std::endl;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
        return;
    }
    UTL_DigitalSyncRefStruct value0(SBTask_ClearLatch, SyncRef);
    PMan->WriteProperty(DIGITAL_PR_SB_EXEC, value0);
}

void UTL_DIGITAL::ConnectFlag (const DigitalFlagS& Flag, const StringS& SyncRef)
{
    IDRIVER_TRACE();
    if (!UTLSyncReferenceSupport::IsValidSyncName(SyncRef, UTLSyncReferenceSupport::AnyValidSyncType)) {
        std::stringstream msg;
        msg << "Invalid SyncRef \"" << SyncRef << "\" passed to ConnectFlag()" << std::endl;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
        return;
    }
    UTL_DigitalSyncRefStruct value0(SBTask_ConSyncFlag, Flag, SyncRef);   // Task 9
    PMan->WriteProperty(DIGITAL_PR_SB_EXEC, value0);
}

void UTL_DIGITAL::DisconnectFlag (const DigitalFlagS& Flag)
{
    IDRIVER_TRACE();
    UTL_DigitalSyncRefStruct value0(SBTask_DiscSyncFlag, Flag);   // Task 10
    PMan->WriteProperty(DIGITAL_PR_SB_EXEC, value0);
}

StringS UTL_DIGITAL::GetFlagSyncRef (const DigitalFlagS& Flag)
{
    IDRIVER_TRACE();
    StringS SyncRefName("");
    UTL_DigitalSyncRefStruct value0(SBTask_GetFlagSyncRef, Flag, SyncRefName);
    PMan->GetProperty(DIGITAL_PR_SB_EXEC, value0);
    return SyncRefName;
}

// 15. DIGITAL MISCELLANEOUS
void UTL_DIGITAL::SetTimeout (const FloatS& Timeout)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_TIMEOUT, Timeout);
}

FloatS UTL_DIGITAL::GetTimeout ()
{
    IDRIVER_TRACE();
    FloatS Timeout((double)0.0);
    PMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);
    return Timeout;
}

void UTL_DIGITAL::SetInvalidFloatValue (const FloatS& Value)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_INVALID_FLOAT, Value);
}

FloatS UTL_DIGITAL::GetInvalidFloatValue ()
{
    IDRIVER_TRACE();
    FloatS value((double)0.0);
    PMan->GetProperty(DIGITAL_PR_INVALID_FLOAT, value);
    return value;
}

void UTL_DIGITAL::SetInvalidIntegerValue (const IntS& Value)
{
    IDRIVER_TRACE();
    PMan->WriteProperty(DIGITAL_PR_INVALID_INT, Value);
}

IntS UTL_DIGITAL::GetInvalidIntegerValue ()
{
    IDRIVER_TRACE();
    IntS value(0);
    PMan->GetProperty(DIGITAL_PR_INVALID_INT, value);
    return value;
}

void UTL_DIGITAL::ModifyLoopCounter (const StringS& Name, const UnsignedM& Value)
{
    IDRIVER_TRACE();
    int labelId = -1;
    int tipatid = UTLPatternSupport::ValidatePattern (Name,  "DIGITAL.ModifyLoopCounter()", labelId);
    if (tipatid >= 0) {
       if (UTLDigitalSetupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId()).GetNumDomains() > 1) {
          std::stringstream msg;
          msg << "ModifyLoopCounter(" << Name << ") called on Multiple Time Domain configuration. This is not supported.";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
          return;
       }
       IntS task(1);       // task 1
        UTL_ModCounterStruct value0(task, tipatid, labelId, Value);
       PMan->WriteProperty(DIGITAL_PR_MC_DATA, value0);
    } // if ( valid ) -- error reported by validate if not valid
}


void UTL_DIGITAL::ModifyRepeatCounter (const StringS& Name, const UnsignedM& Value)
{
    IDRIVER_TRACE();
    int labelId = -1;
    int tipatid = UTLPatternSupport::ValidatePattern (Name,  "DIGITAL.ModifyRepeatCounter()", labelId);
    if (tipatid >= 0) {
       if (UTLDigitalSetupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId()).GetNumDomains() > 1) {
          std::stringstream msg;
          msg << "ModifyRepeatCounter(" << Name << ") called on Multiple Time Domain configuration. This is not supported.";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
          return;
       }
       IntS task(2);       // task 1
        UTL_ModCounterStruct value0(task, tipatid, labelId, Value);
       PMan->WriteProperty(DIGITAL_PR_MC_DATA, value0);
    } // if ( valid ) -- error reported by validate if not valid
}

void UTL_DIGITAL::Initialize (const PinML& Pins)
{
    IDRIVER_TRACE();
    UTL_DigitalDefaultsStruct value(Pins.GetNumPins());
    PMan->WriteProperty(DIGITAL_PR_INVALID_FLOAT, value.invalidFloat);
    PMan->WriteProperty(DIGITAL_PR_INVALID_INT, value.invalidInt);
    PMan->WriteProperty(DIGITAL_PR_INITIALIZE, Pins, value);
}

//-------------------------------------------------------------------------------------------------
// used to convert the user level constraints to the proper driver level names
//-------------------------------------------------------------------------------------------------
static DIGITAL_PR ConvertConstrProp(DIGITAL_CONSTR property)
{
    switch(property) {
        case DIGITAL_CONSTR_VIH:  return DIGITAL_PR_VIH;
        case DIGITAL_CONSTR_VIL:  return DIGITAL_PR_VIL;
        case DIGITAL_CONSTR_VOH:  return DIGITAL_PR_VOH;
        case DIGITAL_CONSTR_VOL:  return DIGITAL_PR_VOL;
        case DIGITAL_CONSTR_IOH:  return DIGITAL_PR_IOH;
        case DIGITAL_CONSTR_IOHR: return DIGITAL_PR_IOHR;
        case DIGITAL_CONSTR_IOL:  return DIGITAL_PR_IOL;
        case DIGITAL_CONSTR_IOLR: return DIGITAL_PR_IOLR;
        case DIGITAL_CONSTR_VREF: return DIGITAL_PR_VREF;
        case DIGITAL_CONSTR_RLV:  return DIGITAL_PR_RLV;
        case DIGITAL_CONSTR_VCH:  return DIGITAL_PR_VCH;
        case DIGITAL_CONSTR_VCL:  return DIGITAL_PR_VCL;
        case DIGITAL_CONSTR_REG_SEND_WORD_SIZE: return DIGITAL_PR_RS_WORD_SIZE;
        case DIGITAL_CONSTR_DSP_SEND_WORD_SIZE: return DIGITAL_PR_DS_WORD_SIZE;
        case DIGITAL_CONSTR_CAPTURE_WORD_SIZE:  return DIGITAL_PR_DC_WORD_SIZE;
        case DIGITAL_CONSTR_CLV:  return DIGITAL_PR_CLV;
        case DIGITAL_CONSTR_VOH_HYSTERESIS: return DIGITAL_PR_VOH_HYSTERESIS;
        case DIGITAL_CONSTR_VOL_HYSTERESIS: return DIGITAL_PR_VOL_HYSTERESIS;
        default: break;
    }
    //if we get here then there is an error.
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Invalid digital constraint ID passed.");
    return DIGITAL_PR_INVALID;
}

void UTL_DIGITAL::GetConstraints (const PinM& Pin, const DIGITAL_CONSTR& Property, FloatS& MaxConstraint, FloatS& MinConstraint)
{
    FloatS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints ((const PinML) Pin, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = UTL::UTL_MATH::Min(MaxConstraintS1D);
    MinConstraint = UTL::UTL_MATH::Max(MinConstraintS1D);
}

void UTL_DIGITAL::GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, FloatS& MaxConstraint, FloatS& MinConstraint)
{
    FloatS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints (Pins, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = UTL::UTL_MATH::Min(MaxConstraintS1D);
    MinConstraint = UTL::UTL_MATH::Max(MinConstraintS1D);
}


void UTL_DIGITAL::GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, FloatS1D& MaxConstraint, FloatS1D& MinConstraint)
{
    IDRIVER_TRACE();
    if (!Pins.ValidGroup()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"GetConstraints\" with invalid pin(s).", NO_SITES, Pins, __FILE__, __LINE__);
        return;
    }

    DIGITAL_PR property_id = ConvertConstrProp(Property);
    if (property_id != DIGITAL_PR_INVALID)
        PMan->GetPropertyConstraints (property_id, Pins, MinConstraint, MaxConstraint);
}

void UTL_DIGITAL::GetConstraints (const PinM& Pin, const DIGITAL_CONSTR& Property, IntS& MaxConstraint, IntS& MinConstraint)
{
    IntS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints ((const PinML) Pin, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = UTL::UTL_MATH::Min(MaxConstraintS1D);
    MinConstraint = UTL::UTL_MATH::Max(MinConstraintS1D);
}

void UTL_DIGITAL::GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, IntS& MaxConstraint, IntS& MinConstraint)
{
    IntS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints (Pins, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = UTL::UTL_MATH::Min(MaxConstraintS1D);
    MinConstraint = UTL::UTL_MATH::Max(MinConstraintS1D);
}


void UTL_DIGITAL::GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, IntS1D& MaxConstraint, IntS1D& MinConstraint)
{
    IDRIVER_TRACE();
}

void UTL_DIGITAL::GetConstraints (const PinM& Pin, const DIGITAL_CONSTR& Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint)
{
    UnsignedS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints ((const PinML) Pin, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = UTL::UTL_MATH::Min(MaxConstraintS1D);
    MinConstraint = UTL::UTL_MATH::Max(MinConstraintS1D);
}

void UTL_DIGITAL::GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint)
{
    UnsignedS1D MaxConstraintS1D, MinConstraintS1D;
    GetConstraints (Pins, Property, MaxConstraintS1D, MinConstraintS1D);
    MaxConstraint = UTL::UTL_MATH::Min(MaxConstraintS1D);
    MinConstraint = UTL::UTL_MATH::Max(MinConstraintS1D);
}

void UTL_DIGITAL::GetConstraints (const PinML& Pins, const DIGITAL_CONSTR& Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint)
{
    IDRIVER_TRACE();
    if (!Pins.ValidGroup()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt made to perform \"GetConstraints\" with invalid pin(s).", NO_SITES, Pins, __FILE__, __LINE__);
        return;
    }

    DIGITAL_PR property_id = ConvertConstrProp(Property);
    if (property_id != DIGITAL_PR_INVALID)
        PMan->GetPropertyConstraints (property_id, Pins, MinConstraint, MaxConstraint);
}

using namespace LTXC;
using Core::CalData;
namespace {
    // Create a new element, and use recursive XML tree traversal to place it at
    // the bottom of the sub-tree specified by the token-list of names.
    class CreateElement {
    public:
        CreateElement(Core::CalData::Element &node, char const *const nodeName, CalData::Element::ElemType nodeType) :
            nodeType(nodeType), nodeName(nodeName), element(0) {
            Cosmos::Token token(nodeName);
            growNode(node, token);
        }
        virtual ~CreateElement() {}

    private:
        Core::CalData::Element::ElemType nodeType;
        char const *const nodeName;
        Core::CalData::ElementPtr element;

        Core::CalData::Element &growNode(Core::CalData::Element &node, Cosmos::Token &token) {
            bool isSelf(node.keyToken() == token);
            std::string currentToken(token.str(true));
            if (!token.more()) { // leaf node: create with a specified element type.
                if (!isSelf)
                    element = &node.create(currentToken.c_str(), nodeType);
                else if (node.elemType() == nodeType)
                    element = &node; // Compatible re-use.
                else {
                    std::ostringstream detail;
                    detail << "Node="<<nodeName
                           << ", type="<<node.typeName(node.elemType())
                           << ", requested="<<node.typeName(nodeType);
                    COSMOS_THROW(Cosmos::RuntimeError, "CreateElement incompatible element type for re-use.", detail.str());
                }
                return *element.get();
            }
            else {
                // Create a branch in the XML tree, and descend to the next level of the tree.
                token.next();
                return growNode(isSelf?node:node.create(currentToken.c_str()), token);
            }
        }
    };

    bool utlCheckCalDebug() {
        static int debug_flag = -1;
        if (debug_flag < 0) 
            debug_flag = (getenv("CAL_DEBUG") != NULL) ? true : false;
        return bool(debug_flag);
    }

    bool utl_BackupCalFile(const StringS &file_path) {
        struct stat stbuf;
        StringS temp = file_path;
        temp += ".bak.1";
        int len = temp.Length();
        for (int rev = 5; rev > 0; rev--) {
            temp[len - 1] =  char('0' + rev);
            if (stat(temp, &stbuf) != -1) {
                if (rev == 5)
                    remove((const char *)temp);
                else {
                    StringS temp2 = temp;
                    temp2[len - 1] = char('0' + (rev + 1));
                    rename((const char *)temp, (const char *)temp2);
                }
            }
        }
        if (stat(file_path, &stbuf) != -1) {
            StringS temp2 = file_path;
            temp2 += ".bak.1";
            rename((const char *)file_path, (const char *)temp2);
            return true;
        }
        return false;
    }

    int UTL_FIXTURE_CAL_DEBUG = 0;
}

TMResultM UTL_DIGITAL::CalibrateFixture (const PinML& Pins, const StringS& FileName, const BoolS& LoadFromFile)
{
    IDRIVER_TRACE();
    TMResultM Stat(TM_PASS);
    if ((LoadFromFile == true) && ((FileName.Valid() == false) || (FileName.Length() < 1))) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DIGITAL.CalibrateFixture - Empty FileName parameter specified when LoadFromFile was set to true.");
        Stat = TM_FAIL;
        return Stat;
    }

    double min = 100.0, max = -100.0;
    StringS FilePath = UTLCalibration::GetCalFilePath();
    FilePath += FileName;
    FilePath += ".xml";
    bool FixtureFileOK = true;

    //If 'LoadFromFile' is selected check that the file exists
    if (LoadFromFile == true) {
        //Check fixture cal file
        PinML temp = Pins;
        UTL_CalFileStatusStruct FileStatus(FilePath, true, false);
        PMan->ReadProperty(DIGITAL_PR_CALFILE_STATUS, temp, FileStatus);
        if (!FileStatus.Result)
            FixtureFileOK = false;
    }

    //If user did not input a valid pin group, loop through the active
    //Adapterboard object and stuff 'temp' with the pins.
    PinML temp = Pins;
    if (Pins.ValidGroup() == false) {
        Adapterboard AD = TestProg.GetActiveAdapterboard();
        if (AD.Valid()) {
            vector<PinType> DigPinTypes;
            PinML ADpins = AD.GetPinList();
            int npins = ADpins.GetNumPins();
            int ii = 0;

            //Loop through all adapter board pins and get pin type for each
            for (ii = 0; ii < npins; ii++) {
                PinType pt = ADpins[ii].GetPinType();
                if (pt.Valid() && (pt.GetBasicType() == PINTYPE_DIGITAL_PIN)) {
                    bool found = false;
                    for (int zz = 0; zz < DigPinTypes.size(); zz++) {
                        if (DigPinTypes[zz] == pt) {
                            //Found this pin already - don't need to add it again
                            found = true;
                            break;
                        }
                    }
                    if (found == false)
                        DigPinTypes.push_back(pt);
                }
            }

            //Add all pins found to 'temp'
            for (ii = 0; ii < DigPinTypes.size(); ii++)
                temp += DigPinTypes[ii].GetPins();
        }
    }

    if (temp.ValidGroup() && (temp.GetNumPins() > 0)) {
        if ((Stat == TM_PASS) && (PMan -> GetProgramRunning()) && ((UTL_DRIVER_MANAGER::isSimulator() == false) || utlCheckCalDebug())) {
            UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
            FloatM1D Offs(temp.GetNumPins(), -100.0);
            Adapterboard AD = TestProg.GetActiveAdapterboard();
            if (AD.Valid()) {  // go get any defined offsets from the active Adapterboard
                FloatML ADoffs = AD.GetCalibrationRTD(temp);
                if (ADoffs.Valid() && (ADoffs.GetSize() == temp.GetNumPins()))
                    Offs = CONV.ListToArray(ADoffs);
            }

            string Buff;

            if ((LoadFromFile == true) && (FixtureFileOK == true)) {
                // go get the values out of the file and distribute them into the array

                cout << "Start of DIGITAL.CalibrateFixture ... Loading from file" << endl;
                CalData SavedLengths;
                SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));
                SavedLengths.load();                            // load in factors
                const CalData::Element &root(SavedLengths.root());
                const CalData::Element &lengths(root["DIBLengths"]);
                const utl_IPinML PI = UTL_GetInternalPinML(temp);
                utl_IPinMLIter p1;
                utl_IRWFloatM1DIter FD(Offs, p1);
                for (p1 = PI.Begin(); !p1.End(); ++p1) {
                    if (*FD < -1.0) {                           // not defined yet
                        const char *res_name = RM -> GetResourceName((*p1).GetResource());
                        if (res_name != NULL) {
                            if (lengths.find(res_name) != NULL) {
                                *FD = lengths[res_name].getD();
                                if (*FD < min) min = *FD;
                                if (*FD > max) max = *FD;

                                if (UTL_FIXTURE_CAL_DEBUG)
                                    printf("Found user-defined LB length of %e for pin %d of site %d\n", *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                            }
                            else {
                                cout << "DIGITAL.CalibrateFixture: No factor length found for " << std::setw(16) << left << res_name << " in " << FilePath << endl;
                                Stat[(*p1).GetSite()] = TM_FAIL;
                            }
                        }
                    }
                    else {
                        if (*FD < min) min = *FD;
                        if (*FD > max) max = *FD;

                        if (UTL_FIXTURE_CAL_DEBUG)
                            printf("Found stored LB length of %e for pin %d of site %d\n", *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                    }
                }
            }
            else {                                      // call the driver to do the TDR measurment
                bool notify = false;

                cout << "Start of DIGITAL.CalibrateFixture ... ";
                if ((LoadFromFile == true) && (FixtureFileOK == false))
                    cout << "Re-executing calibration due to missing/invalid cal file";
                else
                    cout << "Executing calibration";
                cout << endl;

                UTL_CalibrateFixtureStruct MeasFixture(temp, -100.0);
                UTL_CalibrateFixtureStruct MeasFixtureSimVal(temp, 3.0e-9);
                if (UTL_DRIVER_MANAGER::isSimulator() == true)
                    MeasFixture=MeasFixtureSimVal;

                MeasFixture.PinStats = false;

                utl_IPinML PI = UTL_GetInternalPinML(temp);
                PI.DisableInvalidPins();  //SPR 140641 - disable NULL_PINs

                utl_IPinMLIter p1;
                utl_IRWFloatM1DIter FD(Offs, p1);

                //Loop through all pins/sites and see if any pins need to be measured
                for (p1 = PI.Begin(); !p1.End(); ++p1) {  // transfer new measurements
                    if (*FD < -1.0) {
                        MeasFixture.PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] = true;
                        notify = true; // at least one pin requires measurement
                        if (UTL_FIXTURE_CAL_DEBUG)
                            printf("Found invalid user-defined LB length of %e for pin %d of site %d\n",
                                   *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                    }
                    else {
                        //We found a user defined LB length
                        MeasFixture.Values[(*p1).GetSite()][(*p1).GetPinIndex()] = *FD;
                        if (UTL_FIXTURE_CAL_DEBUG)
                            printf("Found user-defined LB length of %e for pin %d of site %d\n", *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                    }
                }

                //If any pin requires measurement, notify user to remove DUT from socket
                if ((notify) && (!getenv("ev_TcalNoPrompt"))) {
                    bool DutRemoved = UTLCalibration::NotifyToRemoveDUT(); // returns true if user selects Yes or Yes-to-all.
                    if (DutRemoved==false){
                        cout << " Skipping DIGITAL.CalibrateFixture at user request " << endl;
                        return TM_FAIL;
                    }
                }

                if (notify) { //Execute fixture cal if at least one pin requires measurements
                  // send the event message to save the states of the AT1x switches and open all
                  UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_PRE_FIXTURE_CAL);

                  // perform fixture cal
                    PMan->ReadProperty(DIGITAL_PR_CAL_FIXTURE, temp, MeasFixture);

                  // send the event message to restore the states of the AT1x switches
                  UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_POST_FIXTURE_CAL);
                }

                //Save fixture lengths to file
                if (FileName.Valid() && (FileName.Length() > 0)) {
                    CalData SavedLengths;
                    utl_BackupCalFile(FilePath);
                    SavedLengths.setContainer(new Core::CalFile((const char *)FilePath));
                    CalData::Element &root(SavedLengths.writeAccess("FixtureCalibration"));
                    CalData::Element &lengths = root.create("DIBLengths", CalData::Element::Branch);
                    utl_IRFloatM1DIter CD(MeasFixture.Values, p1);
                    for (p1 = PI.Begin(); !p1.End(); ++p1) {  // transfer new measurements
                        //if FD value is default, update it
                        if (*FD < -1.0)
                            (*FD) = (*CD);

                        //if CD value is valid, write it to the file
                        if (utlCheckCalDebug() ||  (*CD >= -1.0)) {
                            const char *res_name = RM -> GetResourceName((*p1).GetResource());
                            if (res_name != NULL) {
                                CreateElement(lengths, res_name, CalData::Element::DValue);
                                lengths[res_name].setDefault(*CD);

                                if (UTL_FIXTURE_CAL_DEBUG) {
                                    printf("Writing LB length of %e for %s to file \n", *CD, res_name);
                                }
                            }
                        }
                    }
                    SavedLengths.save();
                }
                else {
                    const utl_IPinML PI = UTL_GetInternalPinML(temp);
                    utl_IPinMLIter p1;
                    utl_IRWFloatM1DIter FD(Offs, p1);
                    utl_IRFloatM1DIter CD(MeasFixture.Values, p1);
                    for (p1 = PI.Begin(); !p1.End(); ++p1) {
                        if (*FD < -1.0)
                            (*FD) = (*CD);
                    }
                }
            }  //Measure lengths

            UTL_CalibrateFixtureStruct LdFixture;
            LdFixture.Values = Offs;
            LdFixture.PinStats.Resize(Offs.GetSize(), true);

            // Send the offsets to the physical drivers
            PMan -> WriteProperty(DIGITAL_PR_CAL_FIXTURE, temp, LdFixture);

            // process errors
            utl_IPinML PI = UTL_GetInternalPinML(temp);
            PI.DisableInvalidPins();  //SPR 140641 - disable NULL_PINs

            utl_IPinMLIter p1;
            utl_IRWFloatM1DIter FD(Offs, p1);
            for (p1 = PI.Begin(); !p1.End(); ++p1) {
                if (LdFixture.PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] == false) {
                    Stat[(*p1).GetSite()] = TM_FAIL;
                    StringS res_name = RM -> GetResourceName((*p1).GetResource());
                    FloatS ErrVal(*FD);
                    ErrVal.SetUnits("S");
                    ErrVal.SetUnitRange(1e-9);
                    cout << "   *** Error loading pin " << temp[(*p1).GetPinIndex()] << ", site " << (*p1).GetSite() << ", channel " << res_name << " with offset of " << ErrVal << "." << endl;
                }
                else {
                    if (*FD < min) min = *FD;
                    if (*FD > max) max = *FD;

                    if (UTL_FIXTURE_CAL_DEBUG)
                        printf("LdFixture found LB length of %e for pin %d of site %d\n",
                               *FD, ((*p1).GetPinIndex()), ((*p1).GetSite()));
                }
            }
            FloatS minS(min);
            minS.SetUnits("S");
            minS.SetUnitRange(2e-9);
            FloatS maxS(max);
            maxS.SetUnits("S");
            maxS.SetUnitRange(2e-9);
            cout << "Completed DIGITAL.CalibrateFixture - Min loaded length = " << minS << " - Max loaded length = " << maxS << "." << endl;
        }
    }
    else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DIGITAL.CalibrateFixture - No valid digital pins found in Adapterboard.");
        Stat = TM_FAIL;
    }
    return Stat;
}

TMResultM UTL_DIGITAL::CalibrateTiming (const PinML& Pins, const StringS& CalObject, const BoolS& LoadFromFile, const StringS& FileName)
{
    IDRIVER_TRACE();
    TMResultM Res(TM_PASS);
    if ((Pins.Valid() == false) || (Pins.GetNumPins() < 1)) {
        Res = TM_FAIL;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DIGITAL.CalibrateTiming - No valid digital pins passed in to calibrate.");
    }

    UTLCalibration CalObj = UTLCalibration::GetCalibration(CalObject);
    if (CalObj.Valid() == false) {
        Res = TM_FAIL;
        char buff[1024];
        sprintf(buff, "DIGITAL.CalibrateTiming - Invalid Calibration object <%s> passed in.", (const char *)CalObject);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
    }

    if ((Res != TM_FAIL) && (PMan -> GetProgramRunning()) && ((UTL_DRIVER_MANAGER::isSimulator() == false) || utlCheckCalDebug())) {
        cout << "Start of DIGITAL.CalibrateTiming ... ";
        StringS FilePath = UTLCalibration::GetCalFilePath();
        if (FileName != UTL_VOID)
            FilePath += FileName;
        else
            FilePath += CalObject;  //default to cal object name
        bool FocusFileOK = false;
        PinML temp = Pins;
        if (LoadFromFile == true) {
            //Check fixture cal file
            UTL_CalFileStatusStruct FileStatus(FilePath, false, false);
            PMan->ReadProperty(DIGITAL_PR_CALFILE_STATUS, temp, FileStatus);
            if(!FileStatus.Result) {
                cout << "Re-executing calibration due to missing/invalid cal file";
            }
            else {
                cout << "Loading from file";
                FocusFileOK = true;
            }
        }
        else
            cout << "Executing calibration ";
        cout << endl;

        UTL_CalibrateTimingStruct CalStruct(Pins, CalObj.GetID(), FocusFileOK, FileName);
        PMan -> WriteProperty(DIGITAL_PR_CAL_TIMING, Pins, CalStruct);
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)        // transfer status, this is an array to support mixed physical drivers
            if (CalStruct.Res[*s1].AnyEqual(TM_FAIL))
                Res[*s1] = TM_FAIL;
        cout << "Completed DIGITAL.CalibrateTiming " << endl;
    }

    return Res;
}


