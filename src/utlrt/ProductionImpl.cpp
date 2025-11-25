
#include "ProductionImpl.h"
#include "UxiNotify.h"
#include "symtab.hxx"
#include "Bin.hxx"
#include "rtm.hxx"
#include "mtplib/enVaccessLib_Client.hxx"
#include "TestProg.hxx"
#include "WaferDescriptor.hxx"
#include "expr.hxx"
//#include  <stdio>

using namespace std;
using namespace LTXC;
using namespace stgcore::uxi_impl;


/////////////////////////////////////////////////////////////////////////////
namespace {
const bool InstanceExecution(true);
const bool NonInstanceExecution(false);

// temporarily override the expression process type to UI
// so expressions get processed eagerly. This is to match the
// behavior of evxa.
class OverrideExpressionProcessType
{
public:
    OverrideExpressionProcessType() {
        savedProcessType = Expr::GetProcessType();
        Expr::SetProcessType(EXPR_PROC_UI);
    }
    ~OverrideExpressionProcessType() { 
        Expr::SetProcessType(savedProcessType);
    }
private:
        ExprProcessType savedProcessType;
};

EVX_LOTINFO_TYPE getEvxLotInfoType(LTXC::Uxi::LotInfoType LotInfoType)
{
    switch (LotInfoType)
    {
    case LTXC::Uxi::LotInfoType::Device: return EVX_LotDevice;
    case LTXC::Uxi::LotInfoType::NextSerial: return EVX_LotNextSerial;
    case LTXC::Uxi::LotInfoType::LotId: return EVX_LotLotID;
    case LTXC::Uxi::LotInfoType::SublotId: return EVX_LotSublotID;
    case LTXC::Uxi::LotInfoType::LotState: return EVX_LotLotState;
    case LTXC::Uxi::LotInfoType::LotStatus: return EVX_LotLotStatus;
    case LTXC::Uxi::LotInfoType::LotDescription: return EVX_LotLotDescription;
    case LTXC::Uxi::LotInfoType::ProductId: return EVX_LotProductID;
    case LTXC::Uxi::LotInfoType::FabricationId: return EVX_LotFabricationID;
    case LTXC::Uxi::LotInfoType::WaferId: return EVX_LotWaferID;
    case LTXC::Uxi::LotInfoType::ProberHandlerId: return EVX_LotProberHandlerID;
    case LTXC::Uxi::LotInfoType::User: return EVX_LotUser;
    case LTXC::Uxi::LotInfoType::StartTime: return EVX_LotStartTime;
    case LTXC::Uxi::LotInfoType::Operator: return EVX_LotOperator;
    case LTXC::Uxi::LotInfoType::Shift: return EVX_LotShift;
    case LTXC::Uxi::LotInfoType::Head: return EVX_LotHead;
    case LTXC::Uxi::LotInfoType::TestMode: return EVX_LotTestMode;
    case LTXC::Uxi::LotInfoType::ProtectionCode: return EVX_LotProtectionCode;
    case LTXC::Uxi::LotInfoType::CommandMode: return EVX_LotCommandMode;
    case LTXC::Uxi::LotInfoType::TcName: return EVX_LotTcName;
    case LTXC::Uxi::LotInfoType::TesterType: return EVX_LotTesterType;
    case LTXC::Uxi::LotInfoType::Filename: return EVX_LotFileName;
    case LTXC::Uxi::LotInfoType::FilenameRev: return EVX_LotFileNameRev;
    case LTXC::Uxi::LotInfoType::SystemName: return EVX_LotSystemName;
    case LTXC::Uxi::LotInfoType::TargetName: return EVX_LotTargetName;
    case LTXC::Uxi::LotInfoType::TestPhase: return EVX_LotTestPhase;
    case LTXC::Uxi::LotInfoType::TestTemp: return EVX_LotTestTemp;
    case LTXC::Uxi::LotInfoType::UserText: return EVX_LotUserText;
    case LTXC::Uxi::LotInfoType::AuxDataFile: return EVX_LotAuxDataFile;
    case LTXC::Uxi::LotInfoType::Package: return EVX_LotPackage;
    case LTXC::Uxi::LotInfoType::DateCode: return EVX_LotDateCode;
    case LTXC::Uxi::LotInfoType::TestFacility: return EVX_LotTestFacility;
    case LTXC::Uxi::LotInfoType::TestFloor: return EVX_LotTestFloor;
    case LTXC::Uxi::LotInfoType::OperFreq: return EVX_LotOperFreq;
    case LTXC::Uxi::LotInfoType::TestSpecName: return EVX_LotTestSpecName;
    case LTXC::Uxi::LotInfoType::TestSpecRev: return EVX_LotTestSpecRev;
    case LTXC::Uxi::LotInfoType::ActiveFlowName: return EVX_LotActiveFlowName;
    case LTXC::Uxi::LotInfoType::TestSetup: return EVX_LotTestSetup;
    case LTXC::Uxi::LotInfoType::DesignRev: return EVX_LotDesignRev;
    case LTXC::Uxi::LotInfoType::EngrLotId: return EVX_LotEngrLotId;
    case LTXC::Uxi::LotInfoType::RomCode: return EVX_LotRomCode;
    case LTXC::Uxi::LotInfoType::TesterSerialNum: return EVX_LotTesterSerNum;
    case LTXC::Uxi::LotInfoType::Supervisor: return EVX_LotSupervisor;
    case LTXC::Uxi::LotInfoType::DispCode: return EVX_LotDispCode;
    case LTXC::Uxi::LotInfoType::ExecDesc: return EVX_LotExecDesc;
    case LTXC::Uxi::LotInfoType::HandlerType: return EVX_LotHandlerType;
    case LTXC::Uxi::LotInfoType::CardType: return EVX_LotCardType;
    case LTXC::Uxi::LotInfoType::CardId: return EVX_LotCardId;
    case LTXC::Uxi::LotInfoType::LoadboardType: return EVX_LotLoadBrdType;
    case LTXC::Uxi::LotInfoType::LoadboardId: return EVX_LotLoadBrdId;
    case LTXC::Uxi::LotInfoType::DibType: return EVX_LotDIBType;
    case LTXC::Uxi::LotInfoType::ActiveLoadboardName: return EVX_LotActiveLoadBrdName;
    case LTXC::Uxi::LotInfoType::IfCableType: return EVX_LotIfCableType;
    case LTXC::Uxi::LotInfoType::IfCableId: return EVX_LotIfCableId;
    case LTXC::Uxi::LotInfoType::ContactorType: return EVX_LotContactorType;
    case LTXC::Uxi::LotInfoType::ContactorId: return EVX_LotContactorId;
    case LTXC::Uxi::LotInfoType::LaserType: return EVX_LotLaserType;
    case LTXC::Uxi::LotInfoType::LaserId: return EVX_LotLaserId;
    case LTXC::Uxi::LotInfoType::ExtEquipmentType: return EVX_LotExtEquipType;
    case LTXC::Uxi::LotInfoType::ExtEquipmentId: return EVX_LotExtEquipId;
    case LTXC::Uxi::LotInfoType::FabWaferId: return EVX_LotFabWaferId;
    case LTXC::Uxi::LotInfoType::FabWaferFrame: return EVX_LotFabWaferFrame;
    case LTXC::Uxi::LotInfoType::WaferMask: return EVX_LotWaferMask;
    case LTXC::Uxi::LotInfoType::WaferUserDesc: return EVX_LotWaferUserDesc;
    case LTXC::Uxi::LotInfoType::ActiveWafermapName: return EVX_LotActiveWaferMapName;
    default: break;
    }
    return (EVX_LOTINFO_TYPE)0;
}

EVX_WAFER_UNIT UxiWaferUnitEvx(LTXC::Uxi::LengthUnit waferUnit)
{
    EVX_WAFER_UNIT evxWaferUnit = EVX_InchUnits;
    switch (waferUnit)
    {
    case LTXC::Uxi::LengthUnit::Inches: evxWaferUnit = EVX_InchUnits; break;
    case LTXC::Uxi::LengthUnit::Centimeters: evxWaferUnit = EVX_CentimeterUnits; break;
    case LTXC::Uxi::LengthUnit::Millimeters: evxWaferUnit = EVX_MillimeterUnits; break;
    case LTXC::Uxi::LengthUnit::MilInches: evxWaferUnit = EVX_MilUnits; break;
    case LTXC::Uxi::LengthUnit::Unknown: evxWaferUnit = EVX_UnknownUnits; break;
    }
    return evxWaferUnit;
}

static EVX_SUBSTRATE_ORIGIN UxiSubstrateOrigin(LTXC::Uxi::SubstrateOrigin origin)
{
    switch(origin)
    {
        case LTXC::Uxi::SubstrateOrigin::LowerLeft: return EVX_LowerLeft;
        case LTXC::Uxi::SubstrateOrigin::UpperRight: return EVX_UpperRight;
        case LTXC::Uxi::SubstrateOrigin::LowerRight: return EVX_LowerRight;
        case LTXC::Uxi::SubstrateOrigin::UpperLeft: return EVX_UpperLeft;
        case LTXC::Uxi::SubstrateOrigin::Center: return EVX_Center;
    }
    return EVX_LowerLeft;
}

EVX_SUMMARY_QA_PROD UxiSummaryQAProdEvx(LTXC::Uxi::SummaryQAProd Type)
{
    EVX_SUMMARY_QA_PROD type = EVX_ILQA_SUMMARY;
    switch (Type)
    {
    case LTXC::Uxi::SummaryQAProd::InlineQA: type = EVX_ILQA_SUMMARY; break;
    case LTXC::Uxi::SummaryQAProd::ProductionQA: type = EVX_PROD_SUMMARY; break;
    case LTXC::Uxi::SummaryQAProd::CompleteQA: type = EVX_COMPLETE_SUMMARY; break;
    }
    return type;
}

EVX_QA_MODE UxiQAModeEvx(LTXC::Uxi::QAMode Mode)
{
    EVX_QA_MODE mode = EVX_QA_INLINE;
    switch (Mode)
    {
    case LTXC::Uxi::QAMode::Off: mode = EVX_QA_OFF; break;
    case LTXC::Uxi::QAMode::Inline: mode = EVX_QA_INLINE; break;
    case LTXC::Uxi::QAMode::Percent100: mode = EVX_QA_100PCT; break;
    }
    return mode;
}

LTXC::Uxi::QAMode EvxQAModeUxi(EVX_QA_MODE Mode)
{
    LTXC::Uxi::QAMode mode = LTXC::Uxi::QAMode::Inline;
    switch (Mode)
    {
    case EVX_QA_OFF: mode = LTXC::Uxi::QAMode::Off; break;
    case EVX_QA_INLINE: mode = LTXC::Uxi::QAMode::Inline; break;
    case EVX_QA_100PCT: mode = LTXC::Uxi::QAMode::Percent100; break;
    }
    return mode;
}

LTXC::Uxi::SubstrateDirection TranslateWaferDirection(ev_wfr_Direction evWfrDirection)
{
    switch (evWfrDirection)
    {
    case ev_wfr_Direction::Left: return (LTXC::Uxi::SubstrateDirection::Left);
    case ev_wfr_Direction::Right: return (LTXC::Uxi::SubstrateDirection::Right);
    case ev_wfr_Direction::Top: return (LTXC::Uxi::SubstrateDirection::Top);
    case ev_wfr_Direction::Bottom: return (LTXC::Uxi::SubstrateDirection::Bottom);
    default: return (LTXC::Uxi::SubstrateDirection::NoDirection);
    }
}
}

/////////////////////////////////////////////////////////////////////////////

ProductionImpl::ProductionImpl()
{
}

/////////////////////////////////////////////////////////////////////////////

int32_t ProductionImpl::GetNumBinObjects()
{
    STS sts;
    int bin_objects;
    EAL_get_max_bin_objects(bin_objects, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return bin_objects;
}

static EVX_SUMMARY_TYPE changeToEVXASummaryType(LTXC::Uxi::SummaryType summaryType)
{
    switch (summaryType)
    {
    case LTXC::Uxi::SummaryType::UpdateFinal: return EVX_UpdateFinal;
    case LTXC::Uxi::SummaryType::UpdateBreakout: return EVX_UpdateBreakout;
    case LTXC::Uxi::SummaryType::ClearPartial: return EVX_ClearPartial;
    case LTXC::Uxi::SummaryType::ClearFinal: return EVX_ClearFinal;
    }
    return EVX_UpdateFinal;
}


vector<LTXC::Uxi::BinInfo> ProductionImpl::GetBinInfo()
{
    SharedMemory::lock shmLock;
    vector<LTXC::Uxi::BinInfo> rval;

    std::vector<BaseSymbol*> objects;

    // If we have an active bin map object, get the bins from it
    EVO_BinMap* binMap = static_cast<EVO_BinMap*>(EV_CURTP->GetActiveBinMap());
    if (binMap)
    {
        int numBins = binMap->GetNumBins();
        for (int index = 0; index < numBins; ++index)
            objects.push_back(binMap->GetBin(index));
    }
    else // get the list of all bins
    {
        objects = EV_GetObjectPtrVector(EV_BIN, NULL, TRUE);
    }

	for(const BaseSymbol* object : objects)
	{
        const EVO_Bin* bin = static_cast<const EVO_Bin*>(object);
        if (!bin)
            continue;

        LTXC::Uxi::BinInfo binInfo;
        binInfo.name = EV_NS(bin->GetName());
        binInfo.count = bin->GetCount();
	    binInfo.hardBin = bin->GetHWBin(); 
	    binInfo.softBin = bin->GetSoftBinNumber();
        binInfo.type = (bin->GetBinType() == EVB_PASS) ? "PASS" : "FAIL";
        binInfo.isPass = (bin->GetBinType() == EVB_PASS);
        binInfo.color = bin->GetXColorMapIndex();
        rval.push_back(binInfo);
	}
    return rval;
}


string ProductionImpl::GetLotInformation(LTXC::Uxi::LotInfoType Type)
{
    STS              sts;
    EVX_LOTINFO_TYPE evxLotInfoT = getEvxLotInfoType(Type);
    string           lotInfo     = EAL_get_lot_information(evxLotInfoT, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return lotInfo;
}

void ProductionImpl::SetLotInformation(LTXC::Uxi::LotInfoType Type, string&& Information)
{
    OverrideExpressionProcessType oept; // eager process expression change
    STS              sts;
    EVX_LOTINFO_TYPE evxLotInfoT = getEvxLotInfoType(Type);
    EAL_set_lot_information(evxLotInfoT, Information.c_str(), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::SetLotSummaryType(LTXC::Uxi::LotSummaryType Type)
{
    STS                  sts;
    EVX_LOT_TYPE_SUMMARY lotTypeEvx = EVX_LOT_SUMMARY;
    switch (Type)
    {
    case LTXC::Uxi::LotSummaryType::SublotSummary: lotTypeEvx = EVX_SUBLOT_SUMMARY; break;
    case LTXC::Uxi::LotSummaryType::LotSummary: lotTypeEvx = EVX_LOT_SUMMARY; break;
    }
    EAL_setLotTypeSummary(lotTypeEvx, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

LTXC::Uxi::LotSummaryType ProductionImpl::GetLotSummaryType()
{
    STS                  sts;
    EVX_LOT_TYPE_SUMMARY lotTypeEvx = EAL_getLotTypeSummary(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    LTXC::Uxi::LotSummaryType lotTypeUxi = LTXC::Uxi::LotSummaryType::LotSummary;

    switch (lotTypeEvx)
    {
    case EVX_SUBLOT_SUMMARY: lotTypeUxi = LTXC::Uxi::LotSummaryType::SublotSummary; break;
    case EVX_LOT_SUMMARY: lotTypeUxi = LTXC::Uxi::LotSummaryType::LotSummary; break;
    }

    return lotTypeUxi;
}

void ProductionImpl::StartOfLot(string&& LotId)
{
    STS sts;
    EAL_StartOfLot(LotId.c_str(), NonInstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::EndOfLot(bool DoFinalSummary, bool Wait)
{
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForProductionNotifyEvent(ProductionNotifyEvent::LotEnded);

    STS sts;
    EAL_EndOfLot(DoFinalSummary, NonInstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    if (Wait)
        waitFuture.get();
}

void ProductionImpl::StartOfWafer(string&& WaferId)
{
    OverrideExpressionProcessType oept; // eager process expression change
    STS sts;
    EAL_StartOfWafer(WaferId.c_str(), NonInstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::EndOfWafer(bool Wait)
{
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForProductionNotifyEvent(ProductionNotifyEvent::WaferEnded);

    STS sts;
    EAL_EndOfWafer(NonInstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    if (Wait)
        waitFuture.get();
}

void ProductionImpl::EnableSummary(LTXC::Uxi::SummaryType Type, bool Enabled)
{
    STS              sts;
    EVX_SUMMARY_TYPE summary_type = changeToEVXASummaryType(Type);
    EAL_set_summary(summary_type, Enabled, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

bool ProductionImpl::IsSummaryEnabled(LTXC::Uxi::SummaryType Type)
{
    STS              sts;
    EVX_SUMMARY_TYPE summary_type = changeToEVXASummaryType(Type);
    bool             ret          = EAL_get_summary(summary_type, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return ret;
}

void ProductionImpl::OutputPartialSummary(bool Wait)
{
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForProductionNotifyEvent(ProductionNotifyEvent::SummaryEnded);

    STS sts;
    EAL_output_partial_summary(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
	
    if (Wait)
        waitFuture.get();
}

void ProductionImpl::OutputFinalSummary(bool Wait)
{
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForProductionNotifyEvent(ProductionNotifyEvent::SummaryEnded);

    STS sts;
    EAL_output_final_summary(NonInstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
	
    if (Wait)
        waitFuture.get();
}

void ProductionImpl::ClearPartialSummary(bool Wait)
{
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForProductionNotifyEvent(ProductionNotifyEvent::SummaryEnded);

    STS sts;
    EAL_clear_partial_summary(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
	
    if (Wait)
        waitFuture.get();
}

void ProductionImpl::ClearFinalSummary(bool Wait)
{
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForProductionNotifyEvent(ProductionNotifyEvent::SummaryEnded);

    STS sts;
    EAL_clear_final_summary(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
	
    if (Wait)
        waitFuture.get();
}

        // struct WaferCoordinate
        // {
        //     bool enabled;
        //     int32_t x;
        //     int32_t y;
        // };

        // enum class SubstrateDirection
        // {
        //     NoDirection, 
        //     Left, 
        //     Right, 
        //     Top, 
        //     Bottom
        // };

        // struct SubstrateInfo
        // {
        //     std::string substrateType;
        //     float waferSize;
        //     std::string units;
        //     int32_t numXDie;
        //     int32_t numYDie;
        //     std::string originLocation;
        //     LTXC::Uxi::SubstrateDirection orientationX;
        //     LTXC::Uxi::SubstrateDirection orientationY;
        //     int32_t referenceDeviceX;
        //     int32_t referenceDeviceY;
        //     std::string frameId;
        //     std::string maskId;
       // };

        // struct SubstratePointResult
        // {
        //     int32_t site;
        //     int32_t xCoordinate;
        //     int32_t yCoordinate;
        //     bool isPass;
        //     int32_t hardBin;
        //     int32_t softBin;
        //     int32_t serial;
   // };

        // struct WaferDescriptor
        // {
        //     LTXC::Uxi::SubstrateInfo substrateInfo;
        //     std::vector<LTXC::Uxi::SubstratePointResult> pointResults;
        // };
LTXC::Uxi::SubstratePointResult convert(EVW_WaferPoint& point)
{
    LTXC::Uxi::SubstratePointResult rval;

    rval.site = point.GetSite();
    rval.xCoordinate = point.GetXCoord();
    rval.yCoordinate = point.GetYCoord();
    rval.isPass = (point.GetState() == ev_wfr_TestState::EV_WaferPass);
    rval.hardBin = point.GetHWBin();
    rval.softBin = point.GetSWBin();
    rval.serial = point.GetSerialN();

    return rval;
}

LTXC::Uxi::WaferDescriptor ProductionImpl::GetWaferDescriptor()
{
    SharedMemory::lock shmLock;

    EVO_WaferDescriptor *ptr = static_cast<EVO_WaferDescriptor*>(EV_CURTP->GetActiveWaferMap());
    LTXC::Uxi::WaferDescriptor rval;
    if (ptr == nullptr)
        return rval;

    // Get substrate info
    rval.substrateInfo.substrateType = ptr->GetSubstrateType();
    Expr* DiamterExpr = ptr->GetDiamterExpr();
    if (DiamterExpr) 
    {
        std::string diameterString(DiamterExpr->FormatRange(EV_CURTP->GetActiveSites()));
        // str example: "152.40mMeter"
        auto pos = diameterString.find_last_of("0123456789");
        if (pos != string::npos)
        {
            rval.substrateInfo.units = diameterString.substr(pos + 1); // mMeter
            rval.substrateInfo.waferSize = std::stof(diameterString.substr(0, pos + 2));   // 152.40
        }
    }
    Expr* NumXDieExpr       = ptr->GetNumXDieExpr();
    if (NumXDieExpr)
        rval.substrateInfo.numXDie = NumXDieExpr->GetIntValue();
    Expr* NumYDieExpr = ptr->GetNumYDieExpr();
    if (NumYDieExpr)
        rval.substrateInfo.numYDie        = NumYDieExpr->GetIntValue();
    rval.substrateInfo.originLocation = ptr->GetOriginLocation();
    rval.substrateInfo.orientationX   = TranslateWaferDirection(ptr->IncreasingXDirection());
    rval.substrateInfo.orientationY   = TranslateWaferDirection(ptr->IncreasingYDirection());
    rval.substrateInfo.referenceDeviceX = ptr->XCoord1stDie();
    rval.substrateInfo.referenceDeviceY = ptr->YCoord1stDie();
    
    rval.substrateInfo.frameId = GetLotInformation(LTXC::Uxi::LotInfoType::FabricationId);
    rval.substrateInfo.maskId = GetLotInformation(LTXC::Uxi::LotInfoType::WaferMask);

    int NumPoints       = ptr->GetNumPoints();
    EVW_WaferPoint* points = ptr->GetPoints();

    for (int i = 0; i < NumPoints; ++i)
        rval.pointResults.push_back(convert(points[i]));

    return rval;
}

void ProductionImpl::SetWaferCoordinates(vector<LTXC::Uxi::WaferCoordinate>&& Coordinates)
{
    size_t size = Coordinates.size();
    int    sites[size];
    int    xcoords[size];
    int    ycoords[size];
    for (size_t idx = 0; idx < size; ++idx)
    {
        LTXC::Uxi::WaferCoordinate coord = Coordinates[idx];
        sites[idx]                       = coord.enabled;
        xcoords[idx]                     = coord.x;
        ycoords[idx]                     = coord.y;
    }

    STS sts;
    EAL_SetWaferCoords(Coordinates.size(), sites, xcoords, ycoords, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

std::vector<LTXC::Uxi::WaferCoordinate> ProductionImpl::GetWaferCoordinates()
{
    auto selectedSites = EV_CURTP->GetSelectedSites();
    ev_SiteIterator Iter(selectedSites);
    ev_SiteNumber numSites = selectedSites.GetMaxSite() + 1;

    STS sts;
    int siteArray[numSites];
    int xCoords[numSites];
    int yCoords[numSites];
    EAL_GetWaferCoords(numSites, siteArray, xCoords, yCoords, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    // resize rval to the numSites size and use the index operator to assign the values
    std::vector<LTXC::Uxi::WaferCoordinate> rval {};
    rval.resize(numSites);
    for (int ii = 0; ii < numSites; ++ii)
    {
        LTXC::Uxi::WaferCoordinate coord(siteArray[ii], xCoords[ii], yCoords[ii]);
        rval[ii] = coord;
    }
    return rval;
}

void ProductionImpl::SetWaferInformation(LTXC::Uxi::LengthUnit Unit, double WaferSize, double DieHeight, double DieWidth, double Orientation, uint32_t NumberOfDies)
{
    STS sts;
    EAL_setWaferInformation(UxiWaferUnitEvx(Unit), WaferSize, DieHeight, DieWidth, Orientation, NumberOfDies, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::SetSubstrateInformation(std::string &&SubstrateType , LTXC::Uxi::LengthUnit Unit , double WaferSize , double DieHeight , double DieWidth , uint32_t NumberOfXDies , uint32_t NumberOfYDies , double Orientation , uint32_t NumberOfDies , LTXC::Uxi::SubstrateOrigin Origin )
{
    STS sts;
    EAL_setSubstrateInformation(SubstrateType, UxiWaferUnitEvx(Unit), WaferSize, DieHeight, DieWidth, NumberOfXDies, NumberOfYDies, Orientation, NumberOfDies, UxiSubstrateOrigin(Origin), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::SetWaferCenterDie(int32_t X, int32_t Y)
{
    STS sts;
    EAL_setWaferCenterDie(X, Y, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::SetWaferCoordDirection(bool Left, bool Up)
{
    STS sts;
    EAL_setWaferCoordDirection(Left, Up, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::SetWaferFirstDie(int32_t X, int32_t Y)
{
    STS sts;
    EAL_setWaferFirstDie(X, Y, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::SetWaferReferenceDie(int32_t X, int32_t Y)
{
    STS sts;
    EAL_setWaferReferenceDie(X, Y, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::SetSummaryType(LTXC::Uxi::SummaryQAProd Type)
{
    STS sts;
    EAL_set_summary_type(UxiSummaryQAProdEvx(Type), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::SetQAMode(LTXC::Uxi::QAMode Mode)
{
    STS sts;
    EAL_setQAMode(UxiQAModeEvx(Mode), sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

LTXC::Uxi::QAMode ProductionImpl::GetQAMode()
{
    STS         sts;
    EVX_QA_MODE Mode = EAL_getQAMode(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return EvxQAModeUxi(Mode);
}

void ProductionImpl::SetQARetestCount(uint32_t RetestCount)
{
    STS sts;
    EAL_setQARetestCount(RetestCount, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

uint32_t ProductionImpl::GetQARetestCount()
{
    STS      sts;
    uint32_t retestCount = EAL_getQARetestCount(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return retestCount;
}

void ProductionImpl::EnableSampling(bool Enable)
{
    STS sts;
    EAL_setSamplingEnable(Enable, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

bool ProductionImpl::IsSamplingEnabled()
{
    STS  sts;
    bool enable = EAL_getSamplingEnable(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return enable;
}

void ProductionImpl::EnableTestSampling(int32_t TestNumber, bool Enable)
{
    STS sts;
    int32_t startAfter = GetSamplingStartAfter(TestNumber);
    int32_t interv = GetSamplingInterval(TestNumber);
    EAL_setSamplingEnable(TestNumber, Enable, startAfter, interv, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

bool ProductionImpl::IsTestSamplingEnabled(int32_t TestNumber)
{
    STS  sts;
    bool enable = EAL_getSamplingEnable(TestNumber, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return enable;
}

int32_t ProductionImpl::GetSamplingStartAfter(int32_t TestNumber)
{
    STS     sts;
    int32_t startAfter = EAL_getSamplingStartAfter(TestNumber, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return startAfter;
}

void ProductionImpl::SetSamplingStartAfter(int32_t TestNumber, int32_t StartAfter)
{
    STS     sts;
    bool    enable   = IsTestSamplingEnabled(TestNumber);
    int32_t interval = GetSamplingInterval(TestNumber);
    EAL_setSamplingEnable(TestNumber, enable, StartAfter, interval, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

int32_t ProductionImpl::GetSamplingInterval(int32_t TestNumber)
{
    STS     sts;
    int32_t interval = EAL_getSamplingInterval(TestNumber, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return interval;
}

void ProductionImpl::SetSamplingInterval(int32_t TestNumber, int32_t Interval)
{
    STS     sts;
    bool    enable     = IsTestSamplingEnabled(TestNumber);
    int32_t startAfter = GetSamplingStartAfter(TestNumber);
    EAL_setSamplingEnable(TestNumber, enable, startAfter, Interval, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}


void ProductionImpl::EnableSkipping(bool Enable)
{
    STS sts;
    EAL_setSkippingEnable(Enable, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

bool ProductionImpl::IsSkippingEnabled()
{
    STS  sts;
    bool enable = EAL_getSkippingEnable(sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return enable;
}

void ProductionImpl::EnableTestSkipping(int32_t TestNumber, bool Enable)
{
    STS sts;
    EAL_setSkipping(TestNumber, Enable, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

bool ProductionImpl::IsTestSkippingEnabled(int32_t TestNumber)
{
    STS  sts;
    bool enable = EAL_getSkipping(TestNumber, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return enable;
}

vector<int32_t> ProductionImpl::GetTestNumbers()
{
    vector<int32_t> testNumbers;
    STS             sts;
    EAL_getTestNumbers(testNumbers, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return testNumbers;
}

void ProductionImpl::SetLotRetest(bool lotRetest )
{
    SharedMemory::lock shmLock; 
    EV_CURTP->SetLotRetest(lotRetest);
}

bool ProductionImpl::GetLotRetest()
{
    SharedMemory::lock shmLock; 
    return EV_CURTP->GetLotRetest();
}

void ProductionImpl::SetLotRetestBins(std::vector<int32_t> &&bins )
{
    SharedMemory::lock shmLock; 
    EV_CURTP->SetLotRetestBins(move(bins)); 
}

void ProductionImpl::SetLotRetestBinNames(std::vector<std::string> &&bins )
{
    SharedMemory::lock shmLock;
    EV_CURTP->SetLotRetestBins(move(bins));
}

std::vector<int32_t> ProductionImpl::GetLotRetestBinNumbers()
{
    SharedMemory::lock shmLock; 
    std::vector<int32_t> rval;
    const IntArray &arr = EV_CURTP->GetLotRetestBinNumbers();
    int num_bins = arr.GetSize();
    for (int ii = 0; ii < num_bins; ii++)
        rval.push_back(arr[ii]);
    return rval;
}

std::vector<std::string> ProductionImpl::GetLotRetestBinNames()
{
    std::vector<std::string> rval;
    SharedMemory::lock shmLock; 
    const Chrptr1dArray &arr = EV_CURTP->GetLotRetestBinNames();
    int num_bins = arr.GetSize();
    for (int ii = 0; ii < num_bins; ii++) {
        std::string str = arr[ii].dref();
        rval.push_back(str);
    }
    return rval;
}


void ProductionImpl::StartOfLotInstance(string&& LotId)
{
    STS sts;
    EAL_StartOfLot(LotId.c_str(), InstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::EndOfLotInstance(bool DoFinalSummary, bool Wait)
{
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForProductionNotifyEvent(ProductionNotifyEvent::LotEnded);

    STS sts;
    EAL_EndOfLot(DoFinalSummary, InstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    if (Wait)
        waitFuture.get();
}

void ProductionImpl::StartOfWaferInstance(string&& WaferId)
{
    OverrideExpressionProcessType oept; // eager process expression change
    STS sts;
    EAL_StartOfWafer(WaferId.c_str(), InstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

void ProductionImpl::EndOfWaferInstance(bool Wait)
{
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForProductionNotifyEvent(ProductionNotifyEvent::WaferEnded);

    STS sts;
    EAL_EndOfWafer(InstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));

    if (Wait)
        waitFuture.get();
}

void ProductionImpl::OutputFinalSummaryInstance(bool Wait)
{
    std::future<void> waitFuture;
    if (Wait)
        waitFuture = WaitForProductionNotifyEvent(ProductionNotifyEvent::SummaryEnded);

    STS sts;
    EAL_output_final_summary(InstanceExecution, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
	
    if (Wait)
        waitFuture.get();
}
