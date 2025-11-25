#include "FlowNodeImpl.h"
#include "NewFlow.hxx"
#include "TestProg.hxx"
#include "BaseSymbolLookupImpl.h"
#include "UBIBaseSymbolCommon.h"

using namespace LTXC::UBI;
using namespace std;

namespace
{

//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBIFlowNodeImplFactory : public UBIBaseSymbolFactory
{
public:
    UBIFlowNodeImplFactory()
        : UBIBaseSymbolFactory("FlowNode", EV_FLOWNODE, UBIFlowNode::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBIFlowNodeImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBIFlowNodeImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& /*existingName*/)
    {
        // TODO: support copy constructor
        BaseSymbol* newBaseSymbol = new (BASE_SHARED_SHMINFO) EVO_FlowNode(name.c_str());
        return (CreateImplClass(newBaseSymbol));
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}

UBIFlowNodeImpl::UBIFlowNodeImpl(BaseSymbol* symbol)
    : UBIBaseSymbolImpl(symbol)
{
    if (!symbol || symbol->GetType() != EV_FLOWNODE)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << symbol->GetName() << "-" << symbol->GetType() << " is not EV_FLOWNODE" << endl;
        throw runtime_error(errMsg.str());
    }
}

UBIFlowNodeImpl::~UBIFlowNodeImpl()
{
}

EVO_FlowNode* UBIFlowNodeImpl::GetFlowNode()
{
    auto ptr = static_cast<EVO_FlowNode*>(getPtr());
    if (EV_CURTP->GetProtectedProgram())
        throw runtime_error(std::string("FlowNode object ") + ptr->GetFullName() + " is not allowed to access.");
    return ptr;
}

std::vector<FlowNodePort> GetPorts(EVO_FlowNode* flow)
{
    std::vector<FlowNodePort> ret;

    auto numConnections = flow->NumOfChildren();
    ret.reserve(numConnections);

    std::vector<std::vector<int>> portSites;
    portSites.resize(numConnections);
    for (UTL::SiteIter sit = UTL::LoadedSites.Begin(); !sit.End(); ++sit)
    {
        UTL::SITE     utlSite = *sit;
        ev_SiteNumber evSite  = static_cast<ev_SiteNumber>(utlSite);
        int           val     = flow->GetPortSelect(evSite);
        // Skip invalid ports
        if (val < 0 || val >= portSites.size())
            continue;

        portSites[val].push_back((int)utlSite);
    }

    for (int it = 0; it < numConnections; ++it)
    {
        UBIReference nodeRef = UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(flow->GetChild(it));
        ret.push_back(FlowNodePort {nodeRef, portSites[it]});
    }
    return (ret);
}

std::vector<FlowNodeSpecCategory> GetSpecsImpl(EVO_FlowNode* flow, GetDataContext const& context)
{
    std::vector<FlowNodeSpecCategory> ret;

    auto sharedFlowNode = flow->GetSharedFlowNode();
    if (!sharedFlowNode)
        return (ret);

    ev_SpecPairArray& specs = sharedFlowNode->GetSpecCatArray();
    auto              count = specs.GetNumPairs();
    ret.reserve(count);

    for (int it = 0; it < count; ++it)
    {
        EVO_Spec* spec = specs.GetSpec(it);
        if (!spec)
            continue;
        UBIReference specRef = UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(spec);

        Expr* catExpr = specs.GetCatNumExpr(it);

        ret.push_back(FlowNodeSpecCategory {
            specRef, GetExpressionValues(catExpr, context)});
    }
    return (ret);
}

ExpressionValue GetMajorId(EVO_FlowNode* flow, GetDataContext const& context)
{
    ExpressionValue ret = ExpressionValue();

    auto majorIdExpr = flow->GetTestIDExpr();
    ret              = GetExpressionValues(majorIdExpr, context);
    if (majorIdExpr && majorIdExpr->GetFundementalType() == EXPR_REAL && !majorIdExpr->IsStatusFlagSet(MULTI_VALUED))
    {
        double            majorIdVal = majorIdExpr->GetValue();
        std::stringstream strm;
        strm.precision(0);
        strm << std::fixed << majorIdVal;
        ret.Range = strm.str();
    }
    return (ret);
}

LTXC::UBI::AllFlowNodeData UBIFlowNodeImpl::GetData(LTXC::UBI::GetDataContext&& context)
{
    SharedMemory::lock shmLock;

    AllFlowNodeData rval;

    EVO_FlowNode* ptr = GetFlowNode();

    BaseSymbol* exe = ptr->GetExecuteObj();
    // Hack, UTEST and CTEST are anonymous objects, we can't deal with those.
    // We need the test group. So, look for a testgroup named the same as the
    // displayname of this flow node
    if (exe && exe->GetType() == EV_UTEST)
        exe = TR_FindSymbol(ptr->GetDisplayName(), EV_TESTGROUP);
    if (exe && exe->GetType() == EV_CTEST)
        exe = TR_FindSymbol(ptr->GetDisplayName(), EV_CTESTGROUP);
    if (exe)
        rval.ExecuteObject = UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(exe);

    rval.CalibrationObject = UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(ptr->GetCalObj());
    rval.Ports             = GetPorts(ptr);
    rval.Specs             = GetSpecsImpl(ptr, context);
    rval.Enabled           = GetExpressionValues(&(ptr->GetEnableExpr()), context);

    rval.MajorId = GetMajorId(ptr, context);

    rval.LastExecTime   = GetExpressionValues(ptr->GetLastExecTimeExpr(), context);
    rval.CumulativeTime = GetExpressionValues(ptr->GetCumulativeTimeExpr(), context);
    rval.IsSyncPoint    = ptr->IsSyncPoint();

    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(rval);
    return rval;
}

void UBIFlowNodeImpl::SetMajorId(std::string&& val)
{
}

void UBIFlowNodeImpl::SetSyncPoint(bool val)
{
}

void UBIFlowNodeImpl::SetEnabled(std::string&& val)
{
    SharedMemory::lock shmLock;
    EVO_FlowNode*      ptr = GetFlowNode();

    ptr->SetEnableExpr(val.c_str());
}

void UBIFlowNodeImpl::ClearCalibrationObject()
{
}

void UBIFlowNodeImpl::SetPort(uint32_t port, const UBIFlowNode& node)
{
}

void UBIFlowNodeImpl::ClearPort(uint32_t port)
{
}
