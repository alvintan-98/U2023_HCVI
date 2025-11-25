#include "DMD_SyncRefCache.h"
#include "dev/UTL_ModelSupport.h" // for UTLRuntimeSupport

//------------------------------------------------------------------------------
// class SyncSrcEvent
//------------------------------------------------------------------------------
void SyncSrcEvent::debugDump(const char *syncRef)
{
    fprintf(stdout, "    SyncRef: \"%s\" Pin: \"%s\", CmpPath: %d, EdgeType: %d, TriggerMode: %d\n",
            syncRef, (const char *) _pin.GetName(), (int) _cmpPath, (int) _edgeType, (int) _triggerMode);
}

//------------------------------------------------------------------------------
// class DMD_SyncRefCache
//------------------------------------------------------------------------------
DMD_SyncRefCache &DMD_SyncRefCache::Instance() { 
    static DMD_SyncRefCache* _syncRefCache = NULL;
    return *(_syncRefCache ? _syncRefCache : (_syncRefCache = new DMD_SyncRefCache()));
}

//------------------------------------------------------------------------------
DMD_SyncRefCache::DMD_SyncRefCache()
{
    // Presize vectors for typical usage with default values
    syncNameSrcEventMaps.resize(5, NULL);
    for(SyncNameSrcEventMaps::iterator itr = syncNameSrcEventMaps.begin(), etr = syncNameSrcEventMaps.end(); itr!=etr; ++itr)
        *itr = new SyncNameSrcEventMap;

    syncBurstLoaderIDs.resize(5, -1);
}

//------------------------------------------------------------------------------
bool DMD_SyncRefCache::HasExistingConnection(UTL_DigitalSyncRefStruct *pValue)
{
    bool hasExistingConnection(false);
    unsigned int sectionNum(GetActiveSection());
    SyncNameSrcEventMap::iterator itr = syncNameSrcEventMaps[sectionNum]->find(pValue->SyncRef);
    if (itr != syncNameSrcEventMaps[sectionNum]->end()) {
        if (pValue->Pin         == itr->second->getPin() &&
            pValue->CmpPath     == itr->second->getCmpPath() &&
            pValue->EdgeType    == itr->second->getEdgeType() &&
            pValue->TriggerMode == itr->second->getTriggerMode()) {
            hasExistingConnection = true;
        }
    }
    return hasExistingConnection;
}

//------------------------------------------------------------------------------
void DMD_SyncRefCache::SaveConnectionParameters(UTL_DigitalSyncRefStruct *pValue)
{
    unsigned int sectionNum(GetActiveSection());
    SyncNameSrcEventMap::iterator itr = syncNameSrcEventMaps[sectionNum]->find(pValue->SyncRef);
    if (itr != syncNameSrcEventMaps[sectionNum]->end() && itr->second != NULL) {
        delete itr->second; // delete any previous connection source info
    }
    syncNameSrcEventMaps[sectionNum]->operator[](pValue->SyncRef) = new SyncSrcEvent(pValue->Pin, pValue->CmpPath, pValue->EdgeType, pValue->TriggerMode);
}

//------------------------------------------------------------------------------
SyncSrcEvent* DMD_SyncRefCache::GetConnectionParameters(const UTL::StringS &SyncRef)
{
    unsigned int sectionNum(GetActiveSection());
    SyncNameSrcEventMap::iterator itr = syncNameSrcEventMaps[sectionNum]->find(SyncRef);
    if(itr != syncNameSrcEventMaps[sectionNum]->end())
        return itr->second;
    return NULL;
}

//------------------------------------------------------------------------------
void DMD_SyncRefCache::DeleteConnectionParameters(const UTL::StringS &SyncRef)
{
    unsigned int sectionNum(GetActiveSection());
    SyncNameSrcEventMap::iterator itr = syncNameSrcEventMaps[sectionNum]->find(SyncRef);
    if(itr != syncNameSrcEventMaps[sectionNum]->end()) {
        delete itr->second;
        syncNameSrcEventMaps[sectionNum]->erase(itr);
    }
}

//------------------------------------------------------------------------------
void DMD_SyncRefCache::DeleteAllConnectionParameters()
{
    unsigned int sectionNum(GetActiveSection());
    SyncNameSrcEventMap::iterator iter = syncNameSrcEventMaps[sectionNum]->begin();
    for ( ; iter != syncNameSrcEventMaps[sectionNum]->end(); iter++) {
        // remove connection parameters from the local connection map
        delete iter->second;
    }
    syncNameSrcEventMaps[sectionNum]->clear();
}

//------------------------------------------------------------------------------
bool DMD_SyncRefCache::HasPinBasedConnection()
{
    unsigned int sectionNum(GetActiveSection());
    SyncNameSrcEventMap::iterator itr = syncNameSrcEventMaps[sectionNum]->begin();
    for ( ; itr != syncNameSrcEventMaps[sectionNum]->end(); ++itr) {
        SyncSrcEvent *syncSrcEvent(itr->second);
        if(syncSrcEvent != NULL)
            return true;
    }
    return false;
}

//------------------------------------------------------------------------------
int DMD_SyncRefCache::GetSyncBurstLoaderID()
{
    unsigned int sectionNum(GetActiveSection());
    return syncBurstLoaderIDs[sectionNum];
}

//------------------------------------------------------------------------------
void DMD_SyncRefCache::SetSyncBurstLoaderID(int loaderId)
{
    unsigned int sectionNum(GetActiveSection());
    syncBurstLoaderIDs[sectionNum] = loaderId;
}

//------------------------------------------------------------------------------
bool DMD_SyncRefCache::HasPatBasedConnection()
{
    if(GetSyncBurstLoaderID() > -1)
        return true;
    return false;
}

//------------------------------------------------------------------------------
void DMD_SyncRefCache::Init()
{
    DeleteAllConnectionParameters();

    unsigned int sectionNum(GetActiveSection());
    syncBurstLoaderIDs[sectionNum] = -1;
}

//------------------------------------------------------------------------------
void DMD_SyncRefCache::DebugDump()
{
    unsigned int sectionNum(GetActiveSection());
    std::cout << "DMD_SyncRefCache::DebugDump()" << std::endl;
    std::cout << "  Active Section number = " << sectionNum << std::endl;
    if(syncNameSrcEventMaps[sectionNum]->size() > 0) {
        SyncNameSrcEventMap::iterator itr(syncNameSrcEventMaps[sectionNum]->begin()), etr(syncNameSrcEventMaps[sectionNum]->end());
        for ( ; itr!=etr; ++itr) {
            if (itr->second != NULL) {
                itr->second->debugDump(itr->first);
            }
        }
    }
    else {
        std::cout << "  syncNameSrcEventMaps <empty>" << std::endl;
    }

    int syncBurstLoaderID(syncBurstLoaderIDs[sectionNum]);
    std::cout << "  BurstLoaderID " << syncBurstLoaderID << std::endl;
}

//------------------------------------------------------------------------------
unsigned int DMD_SyncRefCache::GetActiveSection()
{
    int sectionNum(UTLRuntimeSupport::GetActiveSection());
    sectionNum = (sectionNum < 0) ? 0 : sectionNum;
    if(sectionNum >= syncNameSrcEventMaps.size()) {
        syncNameSrcEventMaps.resize(sectionNum+1, NULL);
    }
    if(!syncNameSrcEventMaps[sectionNum])
        syncNameSrcEventMaps[sectionNum] = new SyncNameSrcEventMap;
    if(sectionNum >= syncBurstLoaderIDs.size()) {
        syncBurstLoaderIDs.resize(sectionNum+1, -1);
    }
    return static_cast<unsigned int>(sectionNum);
}

