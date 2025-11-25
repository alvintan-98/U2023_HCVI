#include "WaferDescriptorImpl.h"
#include "BaseSymbolLookupImpl.h"
#include "WaferDescriptor.hxx"
#include "TestProg.hxx"
#include "UBIBaseSymbolCommon.h"

using namespace LTXC::UBI;
using namespace std;


namespace
{
//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBIWaferDescriptorImplFactory : public UBIBaseSymbolFactory
{
public:
    UBIWaferDescriptorImplFactory()
        : UBIBaseSymbolFactory("WaferDescriptor", EV_WAFER_DESCRIPTOR, UBIWaferDescriptor::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBIWaferDescriptorImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBIWaferDescriptorImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& /*existingName*/)
    {
        // TODO: support copy constructor
        BaseSymbol* newBaseSymbol = new (BASE_SHARED_SHMINFO) EVO_WaferDescriptor(name.c_str());
        return (CreateImplClass(newBaseSymbol));
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}

UBIWaferDescriptorImpl::UBIWaferDescriptorImpl(BaseSymbol* symbol)
    : UBIBaseSymbolImpl(symbol)
{
    if (!symbol || symbol->GetType() != EV_WAFER_DESCRIPTOR)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << symbol->GetName() << "-" << symbol->GetType() << " is not EV_WAFER_DESCRIPTOR" << endl;
        throw runtime_error(errMsg.str());
    }
}

UBIWaferDescriptorImpl::~UBIWaferDescriptorImpl()
{
}

EVO_WaferDescriptor* UBIWaferDescriptorImpl::GetWaferDescriptor()
{
    return static_cast<EVO_WaferDescriptor*>(getPtr());
}

WaferDirection TranslateWaferDirection(ev_wfr_Direction evWfrDirection)
{
    switch (evWfrDirection)
    {
    case ev_wfr_Direction::Left: return (WaferDirection::LEFT);
    case ev_wfr_Direction::Right: return (WaferDirection::RIGHT);
    case ev_wfr_Direction::Top: return (WaferDirection::TOP);
    case ev_wfr_Direction::Bottom: return (WaferDirection::BOTTOM);
    default: return (WaferDirection::UNDEFINED_DIRECTION);
    }
}
AllWaferDescriptorData UBIWaferDescriptorImpl::GetData(LTXC::UBI::GetDataContext&& context)
{
    SharedMemory::lock shmLock;

    EVO_WaferDescriptor* ptr = GetWaferDescriptor();

    AllWaferDescriptorData ret = AllWaferDescriptorData();

    ret.SubstrateType  = ptr->GetSubstrateType();
    auto tmpExpr       = ptr->GetNumXDieExpr();
    ret.NumXDie        = GetExpressionValues(tmpExpr, context);
    tmpExpr            = ptr->GetNumYDieExpr();
    ret.NumYDie        = GetExpressionValues(tmpExpr, context);
    ret.OriginLocation = ptr->GetOriginLocation();
    tmpExpr            = ptr->GetDiamterExpr();
    ret.Diameter       = GetExpressionValues(tmpExpr, context);
    tmpExpr            = ptr->GetDieXExpr();
    ret.DieXLength     = GetExpressionValues(tmpExpr, context);
    tmpExpr            = ptr->GetDieYExpr();
    ret.DieYLength     = GetExpressionValues(tmpExpr, context);
    ret.Orientation    = TranslateWaferDirection(ptr->Orientation());
    //ret.Indicator = ptr->  No getter....
    ret.NumberOfDie     = ptr->NumberOfDie();
    ret.XCoord1stDie    = ptr->XCoord1stDie();
    ret.YCoord1stDie    = ptr->YCoord1stDie();
    ret.XPosition1stDie = ptr->XPosition1stDie();
    ret.YPosition1stDie = ptr->YPosition1stDie();
    ret.IncXDirection   = TranslateWaferDirection(ptr->IncreasingXDirection());
    ret.IncYDirection   = TranslateWaferDirection(ptr->IncreasingYDirection());
    switch (ptr->GetDisplayMode())
    {
    case ev_wfr_DisplayMode::EVW_HWBin: ret.DisplayMode = WaferDisplayMode::DISPLAY_HW_BIN; break;
    case ev_wfr_DisplayMode::EVW_SWBin: ret.DisplayMode = WaferDisplayMode::DISPLAY_SW_BIN; break;
    case ev_wfr_DisplayMode::EVW_SerialNum: ret.DisplayMode = WaferDisplayMode::DISPLAY_SERIAL_NUM; break;
    case ev_wfr_DisplayMode::EVW_SiteNum: ret.DisplayMode = WaferDisplayMode::DISPLAY_SITE_NUM; break;
    default: ret.DisplayMode = WaferDisplayMode::DISPLAY_SW_BIN; break;
    }
    //ret.SiteSensitive = false;  // never set in source code except set to FALSE in constructor
    ret.IsWafer         = ptr->IsWaferSubstrate();
    ret.SaveDestination = ptr->SaveDestination();
    tmpExpr             = ptr->GetAutoSaveEnableExpr();
    ret.AutoSaveEnable  = GetExpressionValues(tmpExpr, context);
    ret.NumPoints       = ptr->GetNumPoints();
    ret.NumTested       = ptr->GetNumTested();

    EVW_WaferPoint* points = ptr->GetPoints();
    ret.Points.resize(ret.NumPoints);
    for (int i = 0; i < ret.NumPoints; ++i)
    {
        ret.Points[i].XCoord     = points[i].GetXCoord();
        ret.Points[i].YCoord     = points[i].GetYCoord();
        ret.Points[i].SwBin      = points[i].GetSWBin();
        ret.Points[i].HwBin      = points[i].GetHWBin();
        ret.Points[i].SwBinName  = points[i].GetSWBinName() ? : "";
        ret.Points[i].SerialN    = points[i].GetSerialN();
        ret.Points[i].Site       = points[i].GetSite();
        ret.Points[i].RetestFlag = points[i].GetRetestFlag();
        switch (points[i].GetState())
        {
        case ev_wfr_TestState::EV_WaferNotest: ret.Points[i].State = WaferTestState::WAFER_NOTEST; break;
        case ev_wfr_TestState::EV_WaferPass: ret.Points[i].State = WaferTestState::WAFER_PASS; break;
        case ev_wfr_TestState::EV_WaferFail: ret.Points[i].State = WaferTestState::WAFER_FAIL; break;
        default: ret.Points[i].State = WaferTestState::WAFER_NOTEST; break;
        }
    }
    ev_multi_int32 runPoints = ptr->GetRunPoints();
    // 0 is not a valid site, so we skip over it
    int numSites = EV_CURTP->GetLoadedSites().GetMaxSite() + 1;
    ret.RunPointIndex.resize(numSites);
    for (int site = 1; site < numSites; ++site)
    {
        ret.RunPointIndex[site] = runPoints.GetValue(site);
    }

    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(ret);

    return (ret);
}

void UBIWaferDescriptorImpl::SetPoint(int32_t swBin, bool isPass, int32_t hwBin, uint32_t serialNum,
                                      int32_t siteNum, std::string&& binName)
{
    SharedMemory::lock shmLock;
    GetWaferDescriptor()->SetPoint(swBin, isPass, hwBin, serialNum, siteNum, binName.c_str());
}
