// ***************************************************************************** 
// UTL_SyncManager.cpp
// ***************************************************************************** 

// Unison includes
#include "UnisonDriver.h"
#include "dev/UTLSyncManager.h"

// ***************************************************************************************
//     UTL_SyncManager class
// ***************************************************************************************

UTL_SyncManager* UTL_SyncManager::_instance = 0;    // static singleton pointer


UTL_SyncManager::~UTL_SyncManager()
{
}


void UTL_SyncManager::debugDump(FILE* fp, int indent)
{
    char indentStr[32] = {0};
    for (int i = 0; i < indent; i++)
        indentStr[i] = ' ';

    fprintf(fp, "%sSyncManager Data:\n", indentStr);
    fprintf(fp, "%s    CurrentSyncRefId: %d\n", indentStr, _currentSyncRefId);
    fprintf(fp, "%s    SyncRouteData:\n", indentStr);
    _syncTableRouteData.debugDump(fp, indent+8);
    fprintf(fp, "%s    SyncConnectData:\n", indentStr);
    _syncTableConnectData.debugDump(fp, indent+8);
}






// ***************************************************************************************
//     SyncManager support classes
// ***************************************************************************************

void UTL_SyncRoute::debugDump(FILE* fp, int indent)
{
    char indentStr[32] = {0};
    for (int i = 0; i < indent; i++)
        strcat(indentStr, " ");

    fprintf(fp, "%sSync Line: %d, Chassis: %d, Slot: %d, Sequencer: %d\n",indentStr, _syncLine, _chassis, _slot, _seqNum);
}

// ------------------------------------------------------------------------------------------------------

void UTL_SyncConnects::debugDump(FILE* fp, int indent)
{
    char indentStr[32] = {0};
    for (int i = 0; i < indent; i++)
        strcat(indentStr, " ");

    fprintf(fp, "%sHasPatSrc: %d, HasPatDest: %d\n", indentStr, _hasPatSrc, _hasPatDest);
    fprintf(fp, "%sSrcPin: \"%s\"\n", indentStr, (const char *) _srcPin.GetName());
    fprintf(fp, "%sDestPins:", indentStr);
    int nPins = _destPins.GetNumPins();
    if (nPins == 0) {
        fprintf(fp, " none");
    }
    else {
        for (int i = 0; i < nPins; i++) {
            fprintf(fp, " \"%s\"", (const char *) _destPins[i].GetName());
        }
    }
    fprintf(fp, "\n");
}

// ------------------------------------------------------------------------------------------------------

bool UTL_SyncNameRouteData::add(int idx, UTL_SyncRoute *data)
{
    if (idx >= 0) {
        unsigned size = _array.size();
        if (idx >= size)
            _array.resize(idx+1);
        _array[idx] = data;
        return true;
    }
    return false;
}



void UTL_SyncNameRouteData::debugDump(FILE* fp, int indent)
{
    char indentStr[32] = {0};
    for (int i = 0; i < indent; i++)
        indentStr[i] = ' ';

    unsigned size = _array.size();
    for (int i = 0; i < size; i++) {
        if (_array[i] != NULL) {
            fprintf(fp, "%sSync Row %d:\n", indentStr, i);
            _array[i]->debugDump(fp, indent+4);
        }
    }
}

// ------------------------------------------------------------------------------------------------------

bool UTL_SyncSiteRouteData::add(SITE site, UTL_SyncNameRouteData *data)
{
    int idx = (int) site - 1;
    if (idx >= 0) {
        unsigned size = _array.size();
        if (idx >= size)
            _array.resize(idx+1);
        _array[idx] = data;
        return true;
    }
    return false;
}



void UTL_SyncSiteRouteData::debugDump(FILE* fp, int indent)
{
    char indentStr[32] = {0};
    for (int i = 0; i < indent; i++)
        indentStr[i] = ' ';

    unsigned size = _array.size();
    for (int i = 0; i < size; i++) {
        if (_array[i] != NULL) {
            fprintf(fp, "%sSite %d:\n", indentStr, i+1);
            _array[i]->debugDump(fp, indent+4);
        }
    }
}

// ------------------------------------------------------------------------------------------------------

bool UTL_SyncThreadRouteData::add(int idx, UTL_SyncSiteRouteData *data)
{
    idx++;              // offset by one to allow -1 for pin-based syncs without thread data
    if (idx >= 0) {
        unsigned size = _array.size();
        if (idx >= size)
            _array.resize(idx+1);
        _array[idx] = data;
        return true;
    }
    return false;
}



void UTL_SyncThreadRouteData::debugDump(FILE* fp, int indent)
{
    char indentStr[32] = {0};
    for (int i = 0; i < indent; i++)
        indentStr[i] = ' ';

    unsigned size = _array.size();
    for (int i = 0; i < size; i++) {
        if (_array[i] != NULL) {
            fprintf(fp, "%sThread %d:\n", indentStr, i-1);      // offset by one to allow -1 for pin-based syncs
            _array[i]->debugDump(fp, indent+4);
        }
    }
}

// ------------------------------------------------------------------------------------------------------

bool UTL_SyncTableRouteData::add(int idx, UTL_SyncThreadRouteData *data)
{
    if (idx >= 0) {
        unsigned size = _array.size();
        if (idx >= size)
            _array.resize(idx+1);
        _array[idx] = data;
        return true;
    }
    return false;
}



void UTL_SyncTableRouteData::debugDump(FILE* fp, int indent)
{
    char indentStr[32] = {0};
    for (int i = 0; i < indent; i++)
        indentStr[i] = ' ';

    unsigned size = _array.size();
    for (int i = 0; i < size; i++) {
        if (_array[i] != NULL) {
            fprintf(fp, "%sSyncRef Id %d:\n", indentStr, i);
            _array[i]->debugDump(fp, indent+4);
        }
    }
}

// ------------------------------------------------------------------------------------------------------

bool UTL_SyncNameConnectData::add(int idx, UTL_SyncConnects *data)
{
    if (idx >= 0) {
        unsigned size = _array.size();
        if (idx >= size)
            _array.resize(idx+1);
        _array[idx] = data;
        return true;
    }
    return false;
}

void UTL_SyncNameConnectData::debugDump(FILE* fp, int indent)
{
    char indentStr[32] = {0};
    for (int i = 0; i < indent; i++)
        indentStr[i] = ' ';

    unsigned size = _array.size();
    for (int i = 0; i < size; i++) {
        if (_array[i] != NULL) {
            fprintf(fp, "%sSync Row %d:\n", indentStr, i);
            _array[i]->debugDump(fp, indent+4);
        }
    }
}

// ------------------------------------------------------------------------------------------------------

bool UTL_SyncTableConnectData::add(int idx, UTL_SyncNameConnectData *data)
{
    if (idx >= 0) {
        unsigned size = _array.size();
        if (idx >= size)
            _array.resize(idx+1);
        _array[idx] = data;
        return true;
    }
    return false;
}



void UTL_SyncTableConnectData::debugDump(FILE* fp, int indent)
{
    char indentStr[32] = {0};
    for (int i = 0; i < indent; i++)
        indentStr[i] = ' ';

    unsigned size = _array.size();
    for (int i = 0; i < size; i++) {
        if (_array[i] != NULL) {
            fprintf(fp, "%sSyncRef Id %d:\n", indentStr, i);
            _array[i]->debugDump(fp, indent+4);
        }
    }
}
