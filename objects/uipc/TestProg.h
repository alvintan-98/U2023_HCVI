#pragma once
#include "Object.h"
#include "client_lib/TestProgInterface.h"
#include "client_lib/Common.h"

namespace UTL { class TestProgram; }
class EVO_TestProgData;

namespace LTXC
{
    namespace ObjectAccess
    {
        class TestProgServantImpl : virtual public LTXC::ObjectAccess::UipcTestProgServant, virtual public ObjectServantImpl
        {
        public:
            TestProgServantImpl(BaseSymbol * ptr);
            virtual ~TestProgServantImpl() {}

            virtual void GetOptoolData(std::string &operat, std::string &lotId, std::string &sublotId, std::string &device, std::string &activeFlowName, std::string &activeWaferMapName, std::string &activeBinMapName, std::string &activeLoadBrdName);

            EVO_TestProgData * GetEvoTestProgData();
        };
    }
}

