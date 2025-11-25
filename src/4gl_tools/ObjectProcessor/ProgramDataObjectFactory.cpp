#include "program_data/BaseObject.h"
#include "ProgramDataObjectFactory.h"
#include "symtab.hxx"
#include <memory>
#include <stdexcept>

namespace stgcore { namespace ObjectProcessor {

void ProgramDataObjectFactory::RegisterFactoryFunction(ev_type type, FactoryFunction function)
{
    typeToFactoryFunctionMap[type] = function;
}

void ProgramDataObjectFactory::RegisterPostLoadFunction(ev_type type, PostLoadFunction function)
{
    typeToPostLoadFunctionMap[type] = function;
}

std::shared_ptr<ProgramData::BaseObject> ProgramDataObjectFactory::GetProgramDataObject(const BaseSymbol* object)
{
    if (!object)
        throw std::runtime_error("Null pointer passed in");

    // Some conditions under which we don't want to save objects.
    if (object->Is_Reserved() || object->GetUNL())
        return nullptr;

    ev_type type                         = object->GetType();
    auto    typeToFactoryFunctionMapIter = typeToFactoryFunctionMap.find(type);
    if (typeToFactoryFunctionMapIter == typeToFactoryFunctionMap.end())
        throw std::runtime_error("No callback function registered for type");

    return typeToFactoryFunctionMapIter->second(object);
}

void ProgramDataObjectFactory::PostLoad(ev_type type)
{
    auto typeToPostLoadFunctionMapIter = typeToPostLoadFunctionMap.find(type);
    if (typeToPostLoadFunctionMapIter != typeToPostLoadFunctionMap.end())
        typeToPostLoadFunctionMapIter->second();
}

ProgramDataObjectFactory& ProgramDataObjectFactory::instance()
{
    static ProgramDataObjectFactory* factory = new ProgramDataObjectFactory();
    return *factory;
}

}}
