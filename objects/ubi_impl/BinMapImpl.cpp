#include "BinMapImpl.h"
#include "Bin.hxx"

using namespace LTXC::UBI;
using namespace std;


namespace
{
//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBIBinMapImplFactory : public UBIBaseSymbolFactory
{
public:
    UBIBinMapImplFactory()
        : UBIBaseSymbolFactory("BinMap", EV_BIN_MAP, UBIBinMap::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBIBinMapImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBIBinMapImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& /*existingName*/)
    {
        // TODO: support copy constructor
        BaseSymbol* newBaseSymbol = new (BASE_SHARED_SHMINFO) EVO_BinMap(name.c_str());
        return (CreateImplClass(newBaseSymbol));
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}

UBIBinMapImpl::UBIBinMapImpl(BaseSymbol* symbol)
    : UBIBaseSymbolImpl(symbol)
{
    if (!symbol || symbol->GetType() != EV_BIN_MAP)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << symbol->GetName() << "-" << symbol->GetType() << " is not EV_BIN_MAP" << endl;
        throw runtime_error(errMsg.str());
    }
}

UBIBinMapImpl::~UBIBinMapImpl()
{
}

EVO_BinMap* UBIBinMapImpl::GetBinMap()
{
    return static_cast<EVO_BinMap*>(getPtr());
}

std::vector<UBIReference> GetBinEntries(EVO_BinMap* ptr, GetDataContext const& context)
{
    std::vector<UBIReference> ret;
    int                       length = ptr->GetNumBins();
    ret.resize(length);

    for (int idx = 0; idx < length; ++idx)
    {
        EVO_Bin* bin = ptr->GetBin(idx);
        ret[idx]     = UBIBaseSymbolLookupImpl::instance().getBaseSymbolReference(bin);
    }

    return (ret);
}

LTXC::UBI::BinMapData UBIBinMapImpl::GetData(LTXC::UBI::GetDataContext&& context)
{
    SharedMemory::lock shmLock;

    EVO_BinMap* ptr = GetBinMap();
    BinMapData  ret = BinMapData();
    ret.bins        = GetBinEntries(ptr, context);

    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(ret);

    return (ret);
}