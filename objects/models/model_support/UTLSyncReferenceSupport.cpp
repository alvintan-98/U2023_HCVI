// ***************************************************************************** 
// UTLSyncReferenceSupport.cpp
//
// Model support library class for accessing an EVO_SyncReference object from the Unison drivers.
// ***************************************************************************** 

#include <dev/UTLSyncReferenceSupport.h>
#include <RunTimeData.hxx>
using namespace UTL;

UTLSyncReferenceSupport::UTLSyncReferenceSupport() : UTLBaseWrapper(UTLBaseWrapper::SYNC)
{
}

UTLSyncReferenceSupport:: UTLSyncReferenceSupport(const unsigned int code) : UTLBaseWrapper(UTLBaseWrapper::SYNC, code)
{
}

UTLSyncReferenceSupport:: UTLSyncReferenceSupport(const UTLSyncReferenceSupport &ot) : UTLBaseWrapper(ot)
{
}


UTLSyncReferenceSupport::~UTLSyncReferenceSupport()
{
}

UTLSyncReferenceSupport &UTLSyncReferenceSupport:: operator = (const UTLSyncReferenceSupport &ot)
{
    SetID(ot.GetID());
    return *this;
}

int UTLSyncReferenceSupport::GetCurrentSyncReferenceId()
{
    EVO_SyncReference *syncRef = ev_RunTime.GetSyncRef();
    if (syncRef != NULL)
        return syncRef->GetSyncReferenceID();
    return -1;
}

StringS UTLSyncReferenceSupport::GetSyncTableName() const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    if (syncRef != NULL) {
        const char *name = syncRef->GetName();
        if (name != NULL) {
            return StringS(name);
        }
    }
    return StringS();
}

int UTLSyncReferenceSupport::GetNumSyncRefRows() const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    if (syncRef != NULL) {
        return syncRef->NumSyncRefRows();
    }
    return -1;
}

StringS UTLSyncReferenceSupport::GetSyncRefName(int rowIdx) const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    if (syncRef != NULL) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow(rowIdx);
        if (row != NULL) {
            const char *name = row->GetName();
            if (name != NULL) {
                return StringS(name);
            }
        }
    }
    return StringS();
}

UTLSyncReferenceSupport::SyncType UTLSyncReferenceSupport::GetSyncType(int rowIdx) const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    if (syncRef != NULL) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow(rowIdx);
        if (row != NULL) {
            switch (row->GetType()) {
                case EVSR_NoConnect:    return NoConnectType;
                case EVSR_Pin:          return PinSyncType;
                case EVSR_Pattern:      return PatSyncType;
                default:                return NoConnectType;
            }
        }
    }
    return NoConnectType;
}

PinML UTLSyncReferenceSupport::GetSourcePins(int rowIdx) const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    if (syncRef != NULL) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow(rowIdx);
        if (row != NULL) {
            return UTL_GetPinMLFromPgid(row->GetSourcePgid());
        }
    }
    return (UTL_VOID);
}

PinML UTLSyncReferenceSupport::GetDestinationPins(int rowIdx) const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    if (syncRef != NULL) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow(rowIdx);
        if (row != NULL) {
            return UTL_GetPinMLFromPgid(row->GetDestinationPgid());
        }
    }
    return (UTL_VOID);
}

bool UTLSyncReferenceSupport::GetGlobalFlag(int rowIdx) const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    if (syncRef != NULL) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow(rowIdx);
        if (row != NULL) {
            return row->GetGlobalFlag();
        }
    }
    return false;
}

StringS UTLSyncReferenceSupport::GetGroupName(int rowIdx) const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    if (syncRef != NULL) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow(rowIdx);
        if (row != NULL) {
            const char *name = row->GetGroupId();
            if (name != NULL) {
                return StringS(name);
            }
        }
    }
    return StringS();
}

int UTLSyncReferenceSupport::GetGroupId(int rowIdx) const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    if (syncRef != NULL) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow(rowIdx);
        if (row != NULL) {
            return row->GetGroupIdValue();
        }
    }
    return -1;
}

// ------------------------------------------------------------------------------------------------------
// The following static functions retrieve data by sync name, relative to the current sync table context
// ------------------------------------------------------------------------------------------------------

bool UTLSyncReferenceSupport::IsValidSyncName(const StringS& syncName, UTLSyncReferenceSupport::SyncType syncType)
{
    EVO_SyncReference *syncRef = ev_RunTime.GetSyncRef();
    if (syncRef != NULL && syncName != UTL_VOID && syncName.Length() != 0) {
        ev_SyncRefTypes type;
        switch (syncType) {
            case NoConnectType:         type = EVSR_NoConnect;          break;
            case PinSyncType:           type = EVSR_Pin;                break;
            case PatSyncType:           type = EVSR_Pattern;            break;
            case AnySyncType:           type = EVSR_AllTypes;           break;
            case AnyValidSyncType:      type = EVSR_AllValidTypes;      break;
            default:  return false;
        }
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow((const char *) syncName, type);
        return (row != NULL);
    }
    return false;
}

UTLSyncReferenceSupport::SyncType UTLSyncReferenceSupport::GetSyncType(const StringS& syncName)
{
    EVO_SyncReference *syncRef = ev_RunTime.GetSyncRef();
    if (syncRef != NULL && syncName != UTL_VOID && syncName.Length() != 0) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow((const char *) syncName);
        if (row != NULL) {
            switch (row->GetType()) {
                case EVSR_NoConnect:    return NoConnectType;
                case EVSR_Pin:          return PinSyncType;
                case EVSR_Pattern:      return PatSyncType;
                default:                break;
            }
        }
    }
    return InvalidSyncType;
}

PinML UTLSyncReferenceSupport::GetSourcePins(const StringS& syncName)
{
    EVO_SyncReference *syncRef = ev_RunTime.GetSyncRef();
    if (syncRef != NULL && syncName != UTL_VOID && syncName.Length() != 0) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow((const char *) syncName);
        if (row != NULL) {
            return UTL_GetPinMLFromPgid(row->GetSourcePgid());
        }
    }
    return (UTL_VOID);
}

PinML UTLSyncReferenceSupport::GetDestinationPins(const StringS& syncName)
{
    EVO_SyncReference *syncRef = ev_RunTime.GetSyncRef();
    if (syncRef != NULL && syncName != UTL_VOID && syncName.Length() != 0) {
        const EV_SyncRefRow *row = syncRef->GetSyncRefRow((const char *) syncName);
        if (row != NULL) {
            return UTL_GetPinMLFromPgid(row->GetDestinationPgid());
        }
    }
    return (UTL_VOID);
}

// -----------------------------------------------------------------------------------------

/// @par
/// Lookup the row for the given global syncref. Returns -1 if not found
int UTLSyncReferenceSupport::
GetSyncRefRowIndex (int globalSyncRefId) const
{
    EVO_SyncReference *syncRef = (EVO_SyncReference *) EV_CURTP->GetObject(GetID());
    return (syncRef ? syncRef->GetSyncRefRowIndex (globalSyncRefId) : -1);
}
