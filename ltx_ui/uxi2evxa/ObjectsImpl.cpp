#include "ObjectsImpl.h"
#include "evxa/ProgramControl.hxx"
#include "evxa/MutexSupport.hxx"
#include "common.h"

extern ProgramControl* programControl;


using namespace std;
using namespace LTXC;


ObjectsImpl::ObjectsImpl()
{
}

ObjectsImpl::~ObjectsImpl()
{
}

static EVX_ACTIVEOBJECT_TYPE getEvxObject(LTXC::Uxi::ObjectType Type)
{
    switch (Type)
    {
    case LTXC::Uxi::ObjectType::ActiveAdapter: return EVX_ActiveAdapter;
    case LTXC::Uxi::ObjectType::ActiveBinmap: return EVX_ActiveBinmap;
    case LTXC::Uxi::ObjectType::ActiveFlow: return EVX_ActiveFlow;
    case LTXC::Uxi::ObjectType::ActiveTrigger: return EVX_ActiveTrigger;
    case LTXC::Uxi::ObjectType::ActiveWafer: return EVX_ActiveWafer;
    case LTXC::Uxi::ObjectType::ActivePatternMap: return EVX_ActivePatternMap;
#if UNISON_RELEASE >= 420
    case LTXC::Uxi::ObjectType::ActiveLimitTable: return EVX_ActiveLimitTable;
#endif
    default: return EVX_ActiveAdapter;
    }
}


string ObjectsImpl::GetActive(LTXC::Uxi::ObjectType Type)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_ACTIVEOBJECT_TYPE type = getEvxObject(Type);
    const char*           name = programControl->getActiveObject(type);
    throwIfStatusNotOk(programControl);

    return name;
}


void ObjectsImpl::SetActive(LTXC::Uxi::ObjectType Type, string&& ObjectName)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_ACTIVEOBJECT_TYPE type = getEvxObject(Type);
    programControl->setActiveObject(type, ObjectName.c_str());
    throwIfStatusNotOk(programControl);
}

vector<string> ObjectsImpl::GetNames(LTXC::Uxi::ObjectType Type)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_ACTIVEOBJECT_TYPE type       = getEvxObject(Type);
    int                   numObjects = programControl->getNumActiveObjects(type);
    throwIfStatusNotOk(programControl);

    vector<string> objectNames;
    for (int i = 0; i < numObjects; ++i)
    {
        objectNames.push_back(programControl->returnActiveObjects(type, i));
        throwIfStatusNotOk(programControl);
    }

    return objectNames;
}
