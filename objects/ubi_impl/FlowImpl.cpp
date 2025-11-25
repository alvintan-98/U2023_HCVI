#include "FlowImpl.h"
#include "NewFlow.hxx"
#include "UBIBaseSymbolMain.h"
#include "BaseSymbolLookupImpl.h"

using namespace LTXC::UBI;
using namespace std;

evo_flow_entry_point fepMap(LTXC::UBI::flow_entry_point entryPoint)
{
    switch (entryPoint)
    {
    case flow_entry_point::ON_START: return EVOF_ON_START;
    case flow_entry_point::ON_RESTART: return EVOF_ON_RESTART;
    case flow_entry_point::ON_LOAD: return EVOF_ON_LOAD;
    case flow_entry_point::ON_UNLOAD: return EVOF_ON_UNLOAD;
    case flow_entry_point::ON_RESET: return EVOF_ON_RESET;
    case flow_entry_point::ON_RUNTIME_ERROR: return EVOF_ON_RUNTIME_ERROR;
    case flow_entry_point::ON_HALT: return EVOF_ON_HALT;
    case flow_entry_point::ON_FAULT: return EVOF_ON_FAULT;
    case flow_entry_point::ON_POWERDOWN: return EVOF_ON_POWERDOWN;
    case flow_entry_point::ON_BEGIN_LOT: return EVOF_ON_BEGIN_LOT;
    case flow_entry_point::ON_END_LOT: return EVOF_ON_END_LOT;
    case flow_entry_point::ON_DEBUG: return EVOF_ON_DEBUG;
    case flow_entry_point::ON_GPIB_SRQ: return EVOF_ON_GPIB_SRQ;
    case flow_entry_point::ON_INIT_FLOW: return EVOF_ON_INIT_FLOW;
    case flow_entry_point::ON_AFTER_BIN: return EVOF_ON_AFTER_BIN;
    case flow_entry_point::START_OF_WAFER: return EVOF_START_OF_WAFER;
    case flow_entry_point::END_OF_WAFER: return EVOF_END_OF_WAFER;
    case flow_entry_point::BIN_OVERFLOW: return EVOF_BIN_OVERFLOW;
    case flow_entry_point::SUSPEND: return EVOF_SUSPEND;
    case flow_entry_point::RESUME: return EVOF_RESUME;
    case flow_entry_point::USR_CAL: return EVOF_USR_CAL;
    case flow_entry_point::ON_END_OF_SITE: return EVOF_ON_END_OF_SITE;
    case flow_entry_point::USR_DEF_0: return EVOF_USR_DEF_0;
    case flow_entry_point::USR_DEF_1: return EVOF_USR_DEF_1;
    case flow_entry_point::USR_DEF_2: return EVOF_USR_DEF_2;
    case flow_entry_point::USR_DEF_3: return EVOF_USR_DEF_3;
    case flow_entry_point::USR_DEF_4: return EVOF_USR_DEF_4;
    case flow_entry_point::USR_DEF_5: return EVOF_USR_DEF_5;
    case flow_entry_point::USR_DEF_6: return EVOF_USR_DEF_6;
    case flow_entry_point::USR_DEF_7: return EVOF_USR_DEF_7;
    case flow_entry_point::USR_DEF_8: return EVOF_USR_DEF_8;
    case flow_entry_point::USR_DEF_9: return EVOF_USR_DEF_9;
    case flow_entry_point::LAST_EVENT: return EVOF_LAST_EVENT;
    default: throw runtime_error("illegal entry point");
    }
}


namespace
{
//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBIFlowImplFactory : public UBIBaseSymbolFactory
{
public:
    UBIFlowImplFactory()
        : UBIBaseSymbolFactory("Flow", EV_NEW_FLOW, UBIFlow::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBIFlowImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBIFlowImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& /*existingName*/)
    {
        // TODO: support copy constructor
        BaseSymbol* newBaseSymbol = new (BASE_SHARED_SHMINFO) EVO_Flow(name.c_str());
        return (CreateImplClass(newBaseSymbol));
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}

UBIFlowImpl::UBIFlowImpl(BaseSymbol* symbol)
    : UBIBaseSymbolImpl(symbol)
{
    if (!symbol || symbol->GetType() != EV_NEW_FLOW)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << symbol->GetName() << "-" << symbol->GetType() << " is not EV_NEW_FLOW" << endl;
        throw runtime_error(errMsg.str());
    }
}

UBIFlowImpl::~UBIFlowImpl()
{
}

// Utility function
EVO_Flow* UBIFlowImpl::GetFlow()
{
    return static_cast<EVO_Flow*>(getPtr());
}

std::vector<UBIReference> GetFlowEntries(EVO_Flow* ptr, GetDataContext const& context)
{
    std::vector<UBIReference> ret;

    ret.resize((int)flow_entry_point::LAST_EVENT);

    for (int idx = 0; idx < (int)flow_entry_point::LAST_EVENT; ++idx)
    {
        EVO_SubFlow* subflow = ptr->GetEntryPoint(static_cast<evo_flow_entry_point>(idx));
        ret[idx]             = UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(subflow);
    }
    return (ret);
}

AllFlowData UBIFlowImpl::GetData(GetDataContext&& context)
{
    SharedMemory::lock shmLock;

    EVO_Flow*   ptr   = GetFlow();
    AllFlowData ret   = AllFlowData();
    ret.EntrySubFlows = GetFlowEntries(ptr, context);

    const BaseSymbol* progConfig = reinterpret_cast<const BaseSymbol*>(ptr->GetProgramConfig());
    const char*       name       = progConfig ? progConfig->GetName() : NULL;
    if (name && *name)
        ret.ProgramConfig = UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(progConfig);

    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(ret);

    return (ret);
}

// Put entry point by name
void UBIFlowImpl::PutStringEntryPoint(LTXC::UBI::flow_entry_point entryPoint, std::string&& subflow)
{
    SharedMemory::lock shmLock;

    EVO_Flow* flow = GetFlow();
    try
    {
        // Our subflow name could be one of a few things, so lets check through them.
        EVO_SubFlow*       subFlowPtr       = nullptr;
        EVO_SharedSubFlow* sharedSubFlowPtr = nullptr;

        // Check for an exact mactch on an EVO_SubFlow object
        subFlowPtr = static_cast<EVO_SubFlow*>(TR_FindSymbol(subflow.c_str(), EV_SUBFLOW));

        // Check for a match on the name of a EVO_SharedSubFlow object, this would be the displayName of the subFlow instance
        if (subFlowPtr == nullptr)
        {
            sharedSubFlowPtr = static_cast<EVO_SharedSubFlow*>(TR_FindSymbol(subflow.c_str(), EV_SHARED_SUBFLOW));
            if (sharedSubFlowPtr)
                subFlowPtr = sharedSubFlowPtr->GetFirstSubFlow();
        }
        if (subFlowPtr)
            flow->PutEntryPoint(subFlowPtr, fepMap(entryPoint));
        else
            throw std::runtime_error(std::string("PutEntryPoint: subflow ") + subflow + " not found.");
    }
    catch (std::exception& e)
    {
        throw std::runtime_error(std::string(__FUNCTION__) + e.what());
    }
}

void UBIFlowImpl::PutObjectEntryPoint(LTXC::UBI::flow_entry_point entryPoint, const LTXC::Uipc::Object& subflow)
{
    SharedMemory::lock shmLock;

    EVO_Flow* flow = GetFlow();
    try
    {
        if (subflow)
        {
            uint32_t                 objectId    = subflow.uipcGetObjectId();
            std::shared_ptr<Servant> subFlowImpl = UBILocalServer::instance().getServant(objectId);
            EVO_SubFlow*             subFlowPtr  = subFlowImpl ? static_cast<EVO_SubFlow*>(dynamic_cast<UBIBaseSymbolImpl&>(*subFlowImpl).getPtr()) : nullptr;
            if (subFlowPtr)
                flow->PutEntryPoint(subFlowPtr, fepMap(entryPoint));
            else
                throw std::runtime_error("PutEntryPoint: subflow not found.");
        }
        else // invalid object means to clear the entry point
            flow->PutEntryPoint(nullptr, fepMap(entryPoint));
    }
    catch (std::exception& e)
    {
        throw std::runtime_error(std::string(__FUNCTION__) + e.what());
    }
}

void UBIFlowImpl::SetProgramConfig(std::string&& funcCall)
{
}
