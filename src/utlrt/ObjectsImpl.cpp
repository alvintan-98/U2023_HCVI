#include "ObjectsImpl.h"
#include "enVaccessLib.hxx"

using namespace std;
using namespace LTXC;

ObjectsImpl::ObjectsImpl()
{
}

ObjectsImpl::~ObjectsImpl()
{
}

string ObjectsImpl::GetActive(LTXC::Uxi::ObjectType Type)
{
    SharedMemory::lock shmLock;

    BaseSymbol *active = 0;
    switch (Type) {
        case Uxi::ObjectType::ActiveAdapter:
            active = EV_CURTP->GetActiveLoadboard();
            break;
      
        case Uxi::ObjectType::ActiveBinmap:
            active = EV_CURTP->GetActiveBinMap();
            break;

        case Uxi::ObjectType::ActiveFlow:
            active = EV_CURTP->GetActiveNewFlow();
            break;

        case Uxi::ObjectType::ActiveWafer:
            active = EV_CURTP->GetActiveWaferMap();
            break;

        case Uxi::ObjectType::ActiveLimitTable:
            active = EV_CURTP->GetActiveLimitTable();
            break;

        default:
            throw runtime_error(__FUNCTION__ + string(" invalid object type"));
    }

    const char *name = (active ? active->GetName() : 0);
    return (name ?: "");
}


void ObjectsImpl::SetActive(LTXC::Uxi::ObjectType Type, string &&ObjectName)
{
    SharedMemory::lock shmLock;

    switch (Type) {
        case Uxi::ObjectType::ActiveAdapter:
            EV_CURTP->SetActiveLoadboard(TR_FindSymbol(ObjectName.c_str(), EV_LOADBOARD));
            break;
      
        case Uxi::ObjectType::ActiveBinmap:
            EV_CURTP->SetActiveBinMap(TR_FindSymbol(ObjectName.c_str(), EV_BIN_MAP));
            break;

        case Uxi::ObjectType::ActiveFlow:
            EV_CURTP->SetActiveNewFlow(TR_FindSymbol(ObjectName.c_str(), EV_NEW_FLOW));
            break;

        case Uxi::ObjectType::ActiveWafer:
            EV_CURTP->SetActiveWaferMap(TR_FindSymbol(ObjectName.c_str(), EV_WAFER_DESCRIPTOR));
            break;

        case Uxi::ObjectType::ActiveLimitTable:
            EV_CURTP->SetActiveLimitTable(TR_FindSymbol(ObjectName.c_str(), EV_LIMIT_TABLE));
            break;

        default:
            throw runtime_error(__FUNCTION__ + string(" invalid object type"));
    }
}

vector<string> ObjectsImpl::GetNames(LTXC::Uxi::ObjectType Type)
{
    SharedMemory::lock shmLock;

    ev_type evtype;
    switch (Type) {
        case Uxi::ObjectType::ActiveAdapter   : evtype = EV_LOADBOARD;        break;
        case Uxi::ObjectType::ActiveBinmap    : evtype = EV_BIN_MAP;          break;
        case Uxi::ObjectType::ActiveFlow      : evtype = EV_NEW_FLOW;         break;
        case Uxi::ObjectType::ActiveWafer     : evtype = EV_WAFER_DESCRIPTOR; break;
        case Uxi::ObjectType::ActiveLimitTable: evtype = EV_LIMIT_TABLE;      break;
        default: throw runtime_error(__FUNCTION__ + string(" invalid object type"));
    }

    BaseSymbol *objects[MAX_EV_OBJECTS];
    int numObjects = EV_GetObjectPtrList(objects, MAX_EV_OBJECTS, evtype);

    vector<string> names;
    names.reserve(numObjects);
    for (int idx = 0; idx < numObjects; ++idx)
        names.push_back(objects[idx]->GetName() ?: "");

    return names;
}
