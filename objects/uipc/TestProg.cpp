#include <sstream>
#include <string>
#include "TestProg.h"
#include "UTL_OA_TestProgram.h"
#include "TestProg.hxx"

#define MAKE_NS(s) (((s) != NULL) ? (s) : "")

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<TEST_PROG_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<TestProgServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<TEST_PROG_OBJECT>::CreateObject(std::string const & name)
        {
            return NULL;
        }

        TestProgServantImpl::TestProgServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
        EVO_TestProgData * TestProgServantImpl::GetEvoTestProgData()
        {
            EVO_TestProgData * testProg = static_cast<EVO_TestProgData*>(getBaseSymbol());

            if (!testProg)
                throw std::runtime_error("Invalid object");

            return testProg;
        }

        void TestProgServantImpl::GetOptoolData(std::string &operat, std::string &lotId, std::string &sublotId, std::string &device, std::string &activeFlowName, std::string &activeWaferMapName, std::string &activeBinMapName, std::string &activeLoadBrdName)
        {
            ShmSemaphore sem;

            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * testprog = GetEvoTestProgData();

            SetProcessTypeAsUI ui;

           operat   = MAKE_NS(testprog->GetOperator()); 
           lotId    = MAKE_NS(testprog->GetLotId());
           sublotId = MAKE_NS(testprog->GetSublotId());
           device   = MAKE_NS(testprog->GetDevice());
           activeFlowName       = MAKE_NS(testprog->GetActiveFlowNameExpr()->GetValue(NATURAL_FORMAT));
           activeWaferMapName   = MAKE_NS(testprog->GetActiveWaferMapName()->GetValue(NATURAL_FORMAT));

           // ???
           // activeBinMapName     = CHECK_NS(testprog->GetActiveBinMapName()->GetValue(NATURAL_FORMAT));

           activeLoadBrdName    = MAKE_NS(testprog->GetActiveLoadBrdName()->GetValue(NATURAL_FORMAT));
        }
    }
}

