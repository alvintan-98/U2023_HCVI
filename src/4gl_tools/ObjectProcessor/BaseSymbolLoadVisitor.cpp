#include "BaseSymbolLoadVisitor.h"
#include "converters/convertEvType.h"
#include "include/object_load.hxx"
#include "program_data/BaseObject.h"
#include "NewFlow.hxx"

using namespace std;

namespace stgcore { namespace ObjectProcessor {

// class AsciiIOObjectRegistry
// {
// public:
//     static AsciiIOObjectRegistry& instance() {
//         static AsciiIOObjectRegistry* ptr = new AsciiIOObjectRegistry();
//         return *ptr;
//     }

void AsciiIOObjectRegistry::registerObject(const std::shared_ptr<ProgramData::BaseObject>& baseObject, BaseSymbol* baseSymbol)
{
    // If we already have this BaseSymbol in the registry, clear the other entry.
    // this should only happen on Overlay or in a unit test that loads the same file
    // multiple times.
    for (auto& mapEntry : baseObjectToBaseSymbolMap)
    {
        if (mapEntry.second == baseSymbol)
        {
            mapEntry.second = nullptr;
            break;
        }
    }
    baseObjectToBaseSymbolMap[baseObject] = baseSymbol;
}

void AsciiIOObjectRegistry::initialize()
{
    baseObjectToBaseSymbolMap.clear();
}

BaseSymbol* AsciiIOObjectRegistry::getAndOptionallyCreateBaseSymbol(const std::shared_ptr<ProgramData::BaseObject>& baseObject)
{
    BaseSymbol* obj = nullptr;
    auto        itr = baseObjectToBaseSymbolMap.find(baseObject);
    if (itr != baseObjectToBaseSymbolMap.end())
        obj = itr->second;
    else
    {
        ev_type type = EV_NOTHING;
        if (baseObject->unisonType)
            type = ProgramData::convertToEvType(*baseObject->unisonType);
        if (type != EV_NOTHING)
        {
            const char* name = baseObject->name ? baseObject->name->c_str() : nullptr;
            obj              = ObjectProcess::MakingObject(name, 1, type);

            // not sure why EVA_FlowNode::Load() creates FlowNode and MakingObject does not
            if (!obj && name && type == EV_SHARED_FLOWNODE)
            {
                auto flownode = new (BASE_SHMINFO) EVO_FlowNode(type, name);
                obj           = flownode->GetSharedFlowNode();
            }

            // SetSyntaxInfo resets the isLoaded flag, which is set upon construction of a BaseSymbol
            obj->SetSyntaxInfo(nullptr, 0, nullptr, 0, -1);
            registerObject(baseObject, obj);
        }
    }
    return obj;
}

bool AsciiIOObjectRegistry::haveObject(const std::shared_ptr<ProgramData::BaseObject>& baseObject) const
{
    return (baseObjectToBaseSymbolMap.find(baseObject) != baseObjectToBaseSymbolMap.end());
}

BaseSymbol* AsciiIOObjectRegistry::getBaseSymbol(const std::shared_ptr<ProgramData::BaseObject>& baseObject) const
{
    auto itr = baseObjectToBaseSymbolMap.find(baseObject);
    if (itr != baseObjectToBaseSymbolMap.end())
        return itr->second;
    return nullptr;
}

std::shared_ptr<ProgramData::BaseObject> AsciiIOObjectRegistry::getBaseObject(const BaseSymbol* baseSymbol) const
{
    for (auto mapEntry : baseObjectToBaseSymbolMap)
        if (mapEntry.second == baseSymbol)
            return mapEntry.first;
    return nullptr;
}

std::shared_ptr<ProgramData::BaseObject> AsciiIOObjectRegistry::getBaseObject(const std::string& name) const
{
    for (auto mapEntry : baseObjectToBaseSymbolMap)
        if (mapEntry.first->name && *mapEntry.first->name == name)
            return mapEntry.first;
    return nullptr;
}

}}
