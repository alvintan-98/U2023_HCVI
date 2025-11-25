#include "BinImpl.h"
#include "Bin.hxx"
#include <memory>
#include <map>

using namespace LTXC::UBI;
using namespace std;

namespace
{
//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBIBinImplFactory : public UBIBaseSymbolFactory
{
public:
    UBIBinImplFactory()
        : UBIBaseSymbolFactory("Bin", EV_BIN, UBIBin::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBIBinImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBIBinImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& /*existingName*/)
    {
        // TODO: support copy constructor
        BaseSymbol* newBaseSymbol = new (BASE_SHARED_SHMINFO) EVO_Bin(name.c_str());
        return (CreateImplClass(newBaseSymbol));
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}

UBIBinImpl::UBIBinImpl(BaseSymbol* symbol)
    : UBIBaseSymbolImpl(symbol)
{
    if (!symbol || symbol->GetType() != EV_BIN)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << symbol->GetName() << "-" << symbol->GetType() << " is not EV_BIN" << endl;
        throw runtime_error(errMsg.str());
    }
}

UBIBinImpl::~UBIBinImpl()
{
}

EVO_Bin* UBIBinImpl::GetBin()
{
    return static_cast<EVO_Bin*>(getPtr());
}

LTXC::UBI::AllBinData UBIBinImpl::GetData(LTXC::UBI::GetDataContext&& context)
{
    SharedMemory::lock shmLock;

    EVO_Bin* ptr = GetBin();

    AllBinData ret = AllBinData();

    ret.HwBin         = ptr->GetHWBin();
    ret.SwBin         = ptr->GetSoftBinNumber();
    ret.Count         = ptr->GetCount();
    ret.MaxCount      = ptr->GetMaxCount();
    ret.BinType       = (ptr->GetBinType() == EVB_PASS);
    ret.OverFlow      = ptr->GetOverFlow();
    ret.ColorMapIndex = ptr->GetXColorMapIndex();
    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(ret);

    return (ret);
}

void UBIBinImpl::SetComment(std::string&& Comment)
{
}

void UBIBinImpl::SetHwBin(int32_t BinNum)
{
}

void UBIBinImpl::SetSwBin(int32_t BinNum)
{
}

void UBIBinImpl::SetMaxCount(int32_t Count)
{
}

void UBIBinImpl::SetBinType(bool IsPass)
{
}

void UBIBinImpl::SetOverFlow(bool IsByPass)
{
}

void UBIBinImpl::SetColorMapIndex(int32_t Index)
{
}
