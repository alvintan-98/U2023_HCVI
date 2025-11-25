#pragma once
#include <map>
#include <vector>
#include "dev/UTLDigitalSupport.h"

namespace UTL {
  class StringS;
}

//------------------------------------------------------------------------------
class SyncSrcEvent
{
public:
    SyncSrcEvent(const UTL::PinM& pin, UTL::DigitalCmpPathS cmpPath, UTL::EdgeTypeS edgeType, UTL::DigitalTriggerModeS triggerMode) :
        _pin(pin), _cmpPath(cmpPath), _edgeType(edgeType), _triggerMode(triggerMode) {}
    ~SyncSrcEvent() {}

    const UTL::PinM& getPin() const { return _pin; }
    UTL::DigitalCmpPathS getCmpPath() const { return _cmpPath; }
    UTL::EdgeTypeS getEdgeType() const { return _edgeType; }
    UTL::DigitalTriggerModeS getTriggerMode() const { return _triggerMode; }

    void debugDump(const char *syncRef);

private:
    UTL::PinM                _pin;
    UTL::DigitalCmpPathS     _cmpPath;
    UTL::EdgeTypeS           _edgeType;
    UTL::DigitalTriggerModeS _triggerMode;
};

//------------------------------------------------------------------------------
class DMD_SyncRefCache
{
public:
    static DMD_SyncRefCache &Instance();

    // Called at EOT
    void Init();

    // pin based connections
    bool HasExistingConnection(UTL_DigitalSyncRefStruct *pValue);
    void SaveConnectionParameters(UTL_DigitalSyncRefStruct *pValue);
    SyncSrcEvent* GetConnectionParameters(const UTL::StringS &SyncRef);
    void DeleteConnectionParameters(const UTL::StringS &SyncRef);
    void DeleteAllConnectionParameters();
    bool HasPinBasedConnection();

    // pattern based connections
    int GetSyncBurstLoaderID();
    void SetSyncBurstLoaderID(int loaderID);
    bool HasPatBasedConnection();

    void DebugDump();

private:
    // Singleton class
    DMD_SyncRefCache();
    // destructor intentionally not implemented

    // wrap UTLRuntimeSupport and manage containers
    unsigned int GetActiveSection();

    // pin based connections
    typedef std::map<UTL::StringS, SyncSrcEvent *> SyncNameSrcEventMap;
    typedef std::vector<SyncNameSrcEventMap*> SyncNameSrcEventMaps;
    SyncNameSrcEventMaps syncNameSrcEventMaps;

    // pattern based connections
    typedef std::vector<int> SyncBurstLoaderIDs;
    SyncBurstLoaderIDs syncBurstLoaderIDs;
};

