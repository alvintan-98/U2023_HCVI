#pragma once
#include "Object.h"
#include "client_lib/TestGroupInterface.h"
#include "client_lib/Common.h"

namespace UTL { class TestGroup; }
class EVO_Test;

namespace LTXC
{
    namespace ObjectAccess
    {
        class TestGroupServantImpl : virtual public LTXC::ObjectAccess::TestGroupServant, virtual public ObjectServantImpl
        {
        public:
            TestGroupServantImpl(BaseSymbol * ptr);
            virtual ~TestGroupServantImpl() {}

            virtual AllTestGroupData GetData(GetDataContext const &);

            virtual std::vector<std::string> GetBlockNames();
            virtual void RegisterResult(const std::string &name, bool enabled);
            virtual void DeleteResult(const std::string &name);
            
            UTL::TestGroup & get();

        };
    }
}
