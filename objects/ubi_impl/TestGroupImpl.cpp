#include "TestGroupImpl.h"
#include "UBIBaseSymbolCommon.h"
#include "UNO_TestGroup.hxx"
#include "TestProg.hxx"

using namespace LTXC::UBI;
using namespace std;


namespace
{
//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBITestGroupImplFactory : public UBIBaseSymbolFactory
{
public:
    UBITestGroupImplFactory()
        : UBIBaseSymbolFactory("TestGroup", EV_TESTGROUP, UBITestGroup::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBITestGroupImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBITestGroupImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& /*existingName*/)
    {
        return nullptr;
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}

UNO_TestGroup* UBITestGroupImpl::GetTestGroup()
{
    UNO_TestGroup* ptr = static_cast<UNO_TestGroup*>(getPtr());
    if (!ptr)
        throw std::runtime_error("Invalid object");
    if (EV_CURTP->GetProtectedProgram())
        throw runtime_error(std::string("TestGroup object ") + ptr->GetFullName() + " is not allowed to access.");
    return ptr;
}

UBITestGroupImpl::UBITestGroupImpl(BaseSymbol* ptr)
    : UBIBaseSymbolImpl(ptr)
{
}

AllTestGroupData UBITestGroupImpl::GetData(LTXC::UBI::GetDataContext&& context)
{
    SharedMemory::lock shmLock;
    AllTestGroupData   rval = AllTestGroupData();

    GetTestGroup(); // to check accessbility

    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(rval);
    return rval;
}