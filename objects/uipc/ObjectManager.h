#pragma once
#include "client_lib/ObjectManagerInterface.h"

class BaseSymbol;
namespace UTL { class Object; }

namespace LTXC
{
    namespace ObjectAccess
    {
        class ObjectManagerServantImpl : public ObjectManagerServant
        {
        public:
            virtual ~ObjectManagerServantImpl() {}
            
            ObjectData CreateImpl(const std::string &name, ObjectType type, bool temporary, bool allowDuplicates = false);
            virtual ObjectData Create(const std::string &name, ObjectType type)
            {
                return CreateImpl(name, type, false, false);
            }
            virtual ObjectData CreateTemporary(const std::string &name, ObjectType type)
            {
                return CreateImpl(name, type, true, false);
            }
            virtual ObjectData CreateDuplicate(const std::string &name, ObjectType type)
            {
                return CreateImpl(name, type, false, true);
            }

            virtual ObjectData Find(const std::string &name);
            virtual ObjectData Find(const std::string &name, ObjectType type);

            virtual std::vector<ObjectData> GetObjectsOfType(ObjectType type);
            virtual std::vector<ObjectData> GetObjectsOfTypes(const std::vector<ObjectType> & type);

            //Temp function for starting legacy tools
            void LaunchTool(const std::string &objName);

            static ObjectData serve(UTL::Object &);
            static ObjectData serve(BaseSymbol *);

            static ObjectManagerServantImpl * instance();

            std::string GetValidObjectCloneName();
        };
        
    }
}
