#pragma once
#include "ObjectManagerSupport.h"
#include "client_lib/ObjectInterface.h"

namespace UTL { class Object; }

namespace LTXC
{
    namespace ObjectAccess
    {
        class ObjectServantImpl : virtual public LTXC::ObjectAccess::ObjectServant, public ObjectPointer
        {
        public:
            ObjectServantImpl(BaseSymbol * ptr);
            virtual ~ObjectServantImpl() {}
            virtual void Delete();
            virtual ObjectType GetType();
            virtual std::string GetName();
            virtual void Rename(std::string const &);

            virtual ObjectData Clone(std::string const &);

            // Internal helper
            virtual void expandChildren(ObjectData &) {}
        };
    }
}
