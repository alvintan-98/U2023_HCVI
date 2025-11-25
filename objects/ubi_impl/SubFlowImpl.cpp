#include "SubFlowImpl.h"
#include "NewFlow.hxx"
#include "TestProg.hxx"
#include "BaseSymbolLookupImpl.h"

using namespace LTXC::UBI;
using namespace std;

namespace
{
//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBISubFlowImplFactory : public UBIBaseSymbolFactory
{
public:
    UBISubFlowImplFactory()
        : UBIBaseSymbolFactory("SubFlow", EV_SUBFLOW, UBISubFlow::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBISubFlowImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBISubFlowImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& /*existingName*/)
    {
        // TODO: support copy constructor
        BaseSymbol* newBaseSymbol = new (BASE_SHARED_SHMINFO) EVO_SubFlow(name.c_str());
        return (CreateImplClass(newBaseSymbol));
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}

UBISubFlowImpl::UBISubFlowImpl(BaseSymbol* symbol)
    : UBIBaseSymbolImpl(symbol)
{
    if (!symbol || symbol->GetType() != EV_SUBFLOW)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << symbol->GetName() << "-" << symbol->GetType() << " is not EV_SUBFLOW" << endl;
        throw runtime_error(errMsg.str());
    }
}

UBISubFlowImpl::~UBISubFlowImpl()
{
}

// Utility function
EVO_SubFlow* UBISubFlowImpl::GetSubFlow()
{
    auto ptr = static_cast<EVO_SubFlow*>(getPtr());
    if (EV_CURTP->GetProtectedProgram())
        throw runtime_error(std::string("SubFlow object ") + ptr->GetFullName() + " is not allowed to access.");
    return ptr;
}

std::vector<UBIReference> GetNodes(EVO_SubFlow* obj)
{
    std::vector<UBIReference> ret;

    int count = obj->GetNumberOfNodes();
    ret.reserve(count);

    for (decltype(count) it = 0; it < count; ++it)
    {
        EVO_FlowNode* node = obj->GetFlowNode(it);
        ret.push_back(UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(node));
    }

    return (ret);
}

UBIReference GetStartNode(EVO_SubFlow* obj)
{
    auto start = obj->GetStartState();
    auto num   = obj->GetNumberOfNodes();
    if (start >= num)
        return (UBIReference());

    EVO_FlowNode* node = obj->GetFlowNode(start);
    return UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(node);
}

LTXC::UBI::AllSubFlowData UBISubFlowImpl::GetData(LTXC::UBI::GetDataContext&& context)
{
    SharedMemory::lock shmLock;

    EVO_SubFlow* ptr = GetSubFlow();

    AllSubFlowData ret = AllSubFlowData();

    ret.Nodes     = GetNodes(ptr);
    ret.StartNode = GetStartNode(ptr);

    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(ret);
    return ret;
}
