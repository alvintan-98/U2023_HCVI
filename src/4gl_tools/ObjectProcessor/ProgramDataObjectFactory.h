#pragma once

#include "mtplib/ev_type.h"
#include "program_data/BaseObject.h"
#include <functional>
#include <memory>

class BaseSymbol;

namespace stgcore {
namespace ObjectProcessor {
    typedef std::function<std::shared_ptr<ProgramData::BaseObject>(const BaseSymbol*)> FactoryFunction;
    typedef std::function<void()>                                                      PostLoadFunction;

    class ProgramDataObjectFactory
    {
    public:
        void                                     RegisterFactoryFunction(ev_type type, FactoryFunction function);
        void                                     RegisterPostLoadFunction(ev_type type, PostLoadFunction function);
        std::shared_ptr<ProgramData::BaseObject> GetProgramDataObject(const BaseSymbol* object);
        void                                     PostLoad(ev_type type);

        static ProgramDataObjectFactory& instance();

    private:
        ProgramDataObjectFactory() {}
        ~ProgramDataObjectFactory() {}

        std::map<ev_type, FactoryFunction>  typeToFactoryFunctionMap;
        std::map<ev_type, PostLoadFunction> typeToPostLoadFunctionMap;
    };

    class RegisterFactoryFunction
    {
    public:
        RegisterFactoryFunction(ev_type type, FactoryFunction function)
        {
            ProgramDataObjectFactory::instance().RegisterFactoryFunction(type, function);
        }
    };
    class RegisterPostLoadFunction
    {
    public:
        RegisterPostLoadFunction(ev_type type, PostLoadFunction function)
        {
            ProgramDataObjectFactory::instance().RegisterPostLoadFunction(type, function);
        }
    };
}
}
