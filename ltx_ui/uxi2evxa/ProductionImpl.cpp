#include "ProductionImpl.h"
#include "BridgeStateNotification.h"
#include "common.h"
#include "evxa/EVX_Types.hxx"
#include "evxa/MutexSupport.hxx"
#include "ubi/BinInterface.h"
#include "ubi/BinMapInterface.h"
#include "ubi/WaferDescriptorInterface.h"
#include "uxi/idl/UxiIf.h"

extern TestheadConnection*      testheadConnection;
extern ProgramControl*          programControl;
extern BridgeStateNotification* stateNotification;


using namespace std;
using namespace LTXC;

ProductionImpl::ProductionImpl()
{
}


ProductionImpl::~ProductionImpl()
{
}


/////////////////////////////////////////////////////////////////////////////

EVX_LOTINFO_TYPE getEvxLotInfoType(Uxi::LotInfoType lotInfoType)
{
    EVX_LOTINFO_TYPE result {};

    switch (lotInfoType)
    {
    case Uxi::LotInfoType::Device:
        result = EVX_LotDevice;
        break;
    case Uxi::LotInfoType::NextSerial:
        result = EVX_LotNextSerial;
        break;
    case Uxi::LotInfoType::LotId:
        result = EVX_LotLotID;
        break;
    case Uxi::LotInfoType::SublotId:
        result = EVX_LotSublotID;
        break;
    case Uxi::LotInfoType::LotState:
        result = EVX_LotLotState;
        break;
    case Uxi::LotInfoType::LotStatus:
        result = EVX_LotLotStatus;
        break;
    case Uxi::LotInfoType::LotDescription:
        result = EVX_LotLotDescription;
        break;
    case Uxi::LotInfoType::ProductId:
        result = EVX_LotProductID;
        break;
    case Uxi::LotInfoType::FabricationId:
        result = EVX_LotFabricationID;
        break;
    case Uxi::LotInfoType::WaferId:
        result = EVX_LotWaferID;
        break;
    case Uxi::LotInfoType::ProberHandlerId:
        result = EVX_LotProberHandlerID;
        break;
    case Uxi::LotInfoType::User:
        result = EVX_LotUser;
        break;
    case Uxi::LotInfoType::StartTime:
        result = EVX_LotStartTime;
        break;
    case Uxi::LotInfoType::Operator:
        result = EVX_LotOperator;
        break;
    case Uxi::LotInfoType::Shift:
        result = EVX_LotShift;
        break;
    case Uxi::LotInfoType::Head:
        result = EVX_LotHead;
        break;
    case Uxi::LotInfoType::TestMode:
        result = EVX_LotTestMode;
        break;
    case Uxi::LotInfoType::ProtectionCode:
        result = EVX_LotProtectionCode;
        break;
    case Uxi::LotInfoType::CommandMode:
        result = EVX_LotCommandMode;
        break;
    case Uxi::LotInfoType::TcName:
        result = EVX_LotTcName;
        break;
    case Uxi::LotInfoType::TesterType:
        result = EVX_LotTesterType;
        break;
    case Uxi::LotInfoType::Filename:
        result = EVX_LotFileName;
        break;
    case Uxi::LotInfoType::FilenameRev:
        result = EVX_LotFileNameRev;
        break;
    case Uxi::LotInfoType::SystemName:
        result = EVX_LotSystemName;
        break;
    case Uxi::LotInfoType::TargetName:
        result = EVX_LotTargetName;
        break;
    case Uxi::LotInfoType::TestPhase:
        result = EVX_LotTestPhase;
        break;
    case Uxi::LotInfoType::TestTemp:
        result = EVX_LotTestTemp;
        break;
    case Uxi::LotInfoType::UserText:
        result = EVX_LotUserText;
        break;
    case Uxi::LotInfoType::AuxDataFile:
        result = EVX_LotAuxDataFile;
        break;
    case Uxi::LotInfoType::Package:
        result = EVX_LotPackage;
        break;
    case Uxi::LotInfoType::DateCode:
        result = EVX_LotDateCode;
        break;
    case Uxi::LotInfoType::TestFacility:
        result = EVX_LotTestFacility;
        break;
    case Uxi::LotInfoType::TestFloor:
        result = EVX_LotTestFloor;
        break;
    case Uxi::LotInfoType::OperFreq:
        result = EVX_LotOperFreq;
        break;
    case Uxi::LotInfoType::TestSpecName:
        result = EVX_LotTestSpecName;
        break;
    case Uxi::LotInfoType::TestSpecRev:
        result = EVX_LotTestSpecRev;
        break;
    case Uxi::LotInfoType::ActiveFlowName:
        result = EVX_LotActiveFlowName;
        break;
    case Uxi::LotInfoType::TestSetup:
        result = EVX_LotTestSetup;
        break;
    case Uxi::LotInfoType::DesignRev:
        result = EVX_LotDesignRev;
        break;
    case Uxi::LotInfoType::EngrLotId:
        result = EVX_LotEngrLotId;
        break;
    case Uxi::LotInfoType::RomCode:
        result = EVX_LotRomCode;
        break;
    case Uxi::LotInfoType::TesterSerialNum:
        result = EVX_LotTesterSerNum;
        break;
    case Uxi::LotInfoType::Supervisor:
        result = EVX_LotSupervisor;
        break;
    case Uxi::LotInfoType::DispCode:
        result = EVX_LotDispCode;
        break;
    case Uxi::LotInfoType::ExecDesc:
        result = EVX_LotExecDesc;
        break;
    case Uxi::LotInfoType::HandlerType:
        result = EVX_LotHandlerType;
        break;
    case Uxi::LotInfoType::CardType:
        result = EVX_LotCardType;
        break;
    case Uxi::LotInfoType::CardId:
        result = EVX_LotCardId;
        break;
    case Uxi::LotInfoType::LoadboardType:
        result = EVX_LotLoadBrdType;
        break;
    case Uxi::LotInfoType::LoadboardId:
        result = EVX_LotLoadBrdId;
        break;
    case Uxi::LotInfoType::DibType:
        result = EVX_LotDIBType;
        break;
    case Uxi::LotInfoType::ActiveLoadboardName:
        result = EVX_LotActiveLoadBrdName;
        break;
    case Uxi::LotInfoType::IfCableType:
        result = EVX_LotIfCableType;
        break;
    case Uxi::LotInfoType::IfCableId:
        result = EVX_LotIfCableId;
        break;
    case Uxi::LotInfoType::ContactorType:
        result = EVX_LotContactorType;
        break;
    case Uxi::LotInfoType::ContactorId:
        result = EVX_LotContactorId;
        break;
    case Uxi::LotInfoType::LaserType:
        result = EVX_LotLaserType;
        break;
    case Uxi::LotInfoType::LaserId:
        result = EVX_LotLaserId;
        break;
    case Uxi::LotInfoType::ExtEquipmentType:
        result = EVX_LotExtEquipType;
        break;
    case Uxi::LotInfoType::ExtEquipmentId:
        result = EVX_LotExtEquipId;
        break;
    case Uxi::LotInfoType::FabWaferId:
        result = EVX_LotFabWaferId;
        break;
    case Uxi::LotInfoType::FabWaferFrame:
        result = EVX_LotFabWaferFrame;
        break;
    case Uxi::LotInfoType::WaferMask:
        result = EVX_LotWaferMask;
        break;
    case Uxi::LotInfoType::WaferUserDesc:
        result = EVX_LotWaferUserDesc;
        break;
    case Uxi::LotInfoType::ActiveWafermapName:
        result = EVX_LotActiveWaferMapName;
        break;
    }

    return result;
}

/////////////////////////////////////////////////////////////////////////////

vector<Uxi::BinInfo> ProductionImpl::GetBinInfo()
{
    vector<Uxi::BinInfo> binInfo;

    if (ubiManager().ubiServerUp())
    {
        try
        {
            // Get active binmap object name
            string activeBinMap;
            {
                EvxaMutex mutexLock(evxaMutex);
                programControl->clearStatus();
                activeBinMap = programControl->getActiveObject(EVX_ActiveBinmap) ?: "";
            }
            if (!activeBinMap.empty())
            {
                LTXC::UBI::UBIBinMap binMapObj = ubiManager().baseSymbolLookup().GetBaseSymbol(activeBinMap, LTXC::UBI::UBIBinMap::uipcClassId);
                if (binMapObj)
                {
                    LTXC::UBI::BinMapData binMapData = binMapObj.GetData(LTXC::UBI::GetDataContext());
                    for (auto binObj : binMapData.bins)
                    {
                        LTXC::UBI::AllBinData binData = LTXC::UBI::UBIBin(binObj.Object).GetData(LTXC::UBI::GetDataContext());
                        binInfo.push_back(Uxi::BinInfo(binData.DisplayName, binData.Count, binData.HwBin, binData.SwBin, (binData.BinType ? "PASS" : "FAIL"), binData.BinType, binData.ColorMapIndex));
                    }

                    return binInfo;
                }
            }
            else // no active BinMap object found, return the list of all bins instead
            {
                std::vector<LTXC::UBI::UBIReference> bins = ubiManager().baseSymbolLookup().GetBaseSymbolList(LTXC::UBI::UBIBin::uipcClassId);
                for (LTXC::UBI::UBIReference binRef : bins)
                {
                    LTXC::UBI::AllBinData binData = LTXC::UBI::UBIBin(binRef.Object).GetData(LTXC::UBI::GetDataContext());
                    binInfo.push_back(Uxi::BinInfo(binData.DisplayName, binData.Count, binData.HwBin, binData.SwBin, (binData.BinType ? "PASS" : "FAIL"), binData.BinType, binData.ColorMapIndex));
                }
                return binInfo;
            }
        }
        catch (std::exception&)
        {
        }
    }
    // UBI didn't work. Try EVXA. This will give slightly different results.
    // The color will be green (index 0) for pass, and red (index 2) for fail
    {
        EvxaMutex mutexLock(evxaMutex);
        programControl->clearStatus();

        ProgramControlBinInfoStruct* binInfoEvxa;
        programControl->GetBinInfo(binInfoEvxa);
        throwIfStatusNotOk(programControl);

        int array_size = binInfoEvxa->d_no_bin_objs;

        binInfo.resize (array_size);

        for (int i = 0; i < array_size; i++)
        {
            binInfo[i].name    = binInfoEvxa->d_bin_name[i];
            binInfo[i].count   = binInfoEvxa->d_bin_count[i];
            binInfo[i].hardBin = binInfoEvxa->d_hwbin[i];
            binInfo[i].softBin = binInfoEvxa->d_swbin[i];
            binInfo[i].type    = binInfoEvxa->d_bin_type[i];
            binInfo[i].isPass  = (binInfo[i].type == "PASS");
            binInfo[i].color   = binInfo[i].isPass ? 0 : 2;
        }
    }
    return binInfo;
}


string ProductionImpl::GetLotInformation(Uxi::LotInfoType Type)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_LOTINFO_TYPE evxLotInfo = getEvxLotInfoType(Type);
    string           lotInfo    = programControl->getLotInformation(evxLotInfo);
    throwIfStatusNotOk(programControl);

    return lotInfo;
}

void ProductionImpl::SetLotInformation(Uxi::LotInfoType Type, string&& Information)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_LOTINFO_TYPE evxLotInfoT = getEvxLotInfoType(Type);
    programControl->setLotInformation(evxLotInfoT, Information.c_str());
    throwIfStatusNotOk(programControl);
}


void ProductionImpl::SetLotSummaryType(Uxi::LotSummaryType Type)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_LOT_TYPE_SUMMARY lotTypeEvx = EVX_LOT_SUMMARY;
    switch (Type)
    {
    case Uxi::LotSummaryType::SublotSummary: lotTypeEvx = EVX_SUBLOT_SUMMARY; break;
    case Uxi::LotSummaryType::LotSummary: lotTypeEvx = EVX_LOT_SUMMARY; break;
    }

    programControl->setLotTypeSummary(lotTypeEvx);
    throwIfStatusNotOk(programControl);
}


Uxi::LotSummaryType ProductionImpl::GetLotSummaryType()
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_LOT_TYPE_SUMMARY lotTypeEvx = programControl->getLotTypeSummary();
    throwIfStatusNotOk(programControl);

    Uxi::LotSummaryType lotTypeUxi = Uxi::LotSummaryType::LotSummary;

    switch (lotTypeEvx)
    {
    case EVX_SUBLOT_SUMMARY: lotTypeUxi = Uxi::LotSummaryType::SublotSummary; break;
    case EVX_LOT_SUMMARY: lotTypeUxi = Uxi::LotSummaryType::LotSummary; break;
    }

    return lotTypeUxi;
}

static EVX_SUMMARY_TYPE changeToEVXASummaryType(Uxi::SummaryType summaryType)
{
    switch (summaryType)
    {
    case Uxi::SummaryType::UpdateFinal: return EVX_UpdateFinal;
    case Uxi::SummaryType::UpdateBreakout: return EVX_UpdateBreakout;
    case Uxi::SummaryType::ClearPartial: return EVX_ClearPartial;
    case Uxi::SummaryType::ClearFinal: return EVX_ClearFinal;
    }
    return EVX_UpdateFinal;
}

void ProductionImpl::EnableSummary(Uxi::SummaryType Type, bool Enabled)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_SUMMARY_TYPE summary_type = changeToEVXASummaryType(Type);
    programControl->setSummary(summary_type, (Enabled ? ON_OFF_TYPE::ON : ON_OFF_TYPE::OFF));
    throwIfStatusNotOk(programControl);
}

bool ProductionImpl::IsSummaryEnabled(Uxi::SummaryType Type)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_SUMMARY_TYPE summaryType = changeToEVXASummaryType(Type);
    ON_OFF_TYPE      enabled     = programControl->getSummary(summaryType);
    throwIfStatusNotOk(programControl);

    return enabled;
}

void ProductionImpl::OutputFinalSummary(bool Wait)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    stateNotification->clearSummaryCompleted();
    programControl->outputFinalSummary(EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isSummaryCompleted);
}

void ProductionImpl::OutputPartialSummary(bool Wait)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    stateNotification->clearSummaryCompleted();
    programControl->outputPartialSummary(EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isSummaryCompleted);
}

void ProductionImpl::StartOfLot(string&& LotId)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setStartOfLot(LotId.c_str());
    throwIfStatusNotOk(programControl);
}

void ProductionImpl::EndOfLot(bool DoFinalSummary, bool Wait)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

#if UNISON_RELEASE < 520
    string msg("the following API with Wait paramater is not supported in current release: ");
    msg += __PRETTY_FUNCTION__;
    throw runtime_error(msg.c_str());
#else
    stateNotification->clearLotEnded();

    programControl->setEndOfLot(EVXA::NO_WAIT, DoFinalSummary);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isLotEnded);
#endif
}

void ProductionImpl::StartOfWafer(string&& WaferId)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setStartOfWafer(WaferId.c_str());
    throwIfStatusNotOk(programControl);
}

void ProductionImpl::EndOfWafer(bool Wait)
{
#if UNISON_RELEASE < 520
    string msg("the following API with paramater Wait is not supported in current release: ");
    msg += __PRETTY_FUNCTION__;
    throw runtime_error(msg.c_str());
#else
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    stateNotification->clearWaferEnded();
    programControl->setEndOfWafer(EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isWaferEnded);
#endif
}

void ProductionImpl::ClearFinalSummary(bool Wait)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    stateNotification->clearSummaryCompleted();
    programControl->clearFinalSummary(EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isSummaryCompleted);
}

void ProductionImpl::ClearPartialSummary(bool Wait)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    stateNotification->clearSummaryCompleted();
    programControl->clearPartialSummary(EVXA::NO_WAIT);
    throwIfStatusNotOk(programControl);

    if (Wait)
        stateNotification->waitFor(&BridgeStateNotification::isSummaryCompleted);
}

inline LTXC::Uxi::SubstrateDirection convert(LTXC::UBI::WaferDirection direction)
{
    return static_cast<LTXC::Uxi::SubstrateDirection>(direction);
}

inline string getExprValueAndUnits(const string& str, string& units)
{
    // str example: "152.40mMeter"
    auto pos = str.find_last_of("0123456789");
    if (pos != string::npos)
    {
        if (units.empty() && pos < str.size() - 1)
            units = str.substr(pos + 1); // mMeter
        return str.substr(0, pos + 2);   // 152.40
    }
    return "";
}

LTXC::Uxi::WaferDescriptor ProductionImpl::GetWaferDescriptor()
{
    LTXC::Uxi::WaferDescriptor rval;
    try
    {
        if (ubiManager().ubiServerUp())
        {
            try
            {
                string activeWafer = programControl->getActiveObject(EVX_ActiveWafer) ?: "";
                if (!activeWafer.empty())
                {
                    LTXC::UBI::UBIWaferDescriptor waferObj = ubiManager().baseSymbolLookup().GetBaseSymbol(activeWafer, LTXC::UBI::UBIWaferDescriptor::uipcClassId);
                    if (waferObj)
                    {
                        LTXC::UBI::AllWaferDescriptorData waferData = waferObj.GetData(LTXC::UBI::GetDataContext());

                        LTXC::Uxi::SubstrateInfo& subInfo = rval.substrateInfo;
                        subInfo.substrateType           = waferData.SubstrateType;
                        subInfo.originLocation          = waferData.OriginLocation;
                        subInfo.orientationX            = convert(waferData.IncXDirection);
                        subInfo.orientationY            = convert(waferData.IncYDirection);
                        subInfo.referenceDeviceX        = waferData.XCoord1stDie;
                        subInfo.referenceDeviceY        = waferData.YCoord1stDie;

                        // expressions
                        if (waferData.Diameter.Valid && !waferData.Diameter.Range.empty())
                        {
                            string val = getExprValueAndUnits(waferData.Diameter.Range, subInfo.units);
                            if (!val.empty())
                                subInfo.waferSize = atof(val.c_str());
                        }
                        if (waferData.NumXDie.Valid && !waferData.NumXDie.Range.empty())
                            subInfo.numXDie = atoi(waferData.NumXDie.Range.c_str());

                        if (waferData.NumYDie.Valid && !waferData.NumYDie.Range.empty())
                            subInfo.numYDie = atoi(waferData.NumYDie.Range.c_str());

                        // wafer points
                        rval.pointResults.reserve(waferData.Points.size());
                        for (auto& point : waferData.Points)
                            rval.pointResults.emplace_back(point.Site,
                                                           point.XCoord,
                                                           point.YCoord,
                                                           point.State == LTXC::UBI::WaferTestState::WAFER_PASS,
                                                           point.HwBin,
                                                           point.SwBin,
                                                           point.SerialN);
                    }
                }
            }
            catch (std::exception&)
            {
            }
        }
    }
    catch (std::exception&)
    {
    }
    return rval;
}

void ProductionImpl::SetWaferCoordinates(vector<Uxi::WaferCoordinate>&& Coordinates)
{
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    size_t  size = Coordinates.size();
    int32_t sites[size];
    int32_t xcoords[size];
    int32_t ycoords[size];

    for (size_t idx = 0; idx < size; ++idx)
    {
        Uxi::WaferCoordinate coord = Coordinates[idx];
        sites[idx]                 = coord.enabled ? TRUE : FALSE;
        xcoords[idx]               = coord.x;
        ycoords[idx]               = coord.y;
    }

    programControl->setWaferCoords(size, sites, xcoords, ycoords);
    throwIfStatusNotOk(programControl);
}

std::vector<LTXC::Uxi::WaferCoordinate> ProductionImpl::GetWaferCoordinates()
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    vector<Uxi::WaferCoordinate> waferCoords {};
    int numSites = programControl->getNumberOfSelectedSites() + 1;
    if (numSites > 0)
    {
        int siteArray[numSites];
        int xCoords[numSites];
        int yCoords[numSites];
        programControl->getWaferCoords(numSites, siteArray, xCoords, yCoords);
        throwIfStatusNotOk(programControl);

        waferCoords.resize(numSites);
        for (int ii = 0; ii < numSites; ++ii)
        {
            LTXC::Uxi::WaferCoordinate coord(siteArray[ii], xCoords[ii], yCoords[ii]);
            waferCoords[ii] = coord;
        }
    }

    return waferCoords;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

#if UNISON_RELEASE >= 420
static EVX_WAFER_UNIT changeToEVXAWaferUnit(Uxi::LengthUnit waferUnit)
{
    switch (waferUnit)
    {
    case Uxi::LengthUnit::Inches: return EVX_InchUnits;
    case Uxi::LengthUnit::Centimeters: return EVX_CentimeterUnits;
    case Uxi::LengthUnit::Millimeters: return EVX_MillimeterUnits;
    case Uxi::LengthUnit::MilInches: return EVX_MilUnits;
    case Uxi::LengthUnit::Unknown: return EVX_UnknownUnits;
    }
    return EVX_UnknownUnits;
}
static EVX_SUBSTRATE_ORIGIN changeToEVXASubstrateOrigin(Uxi::SubstrateOrigin origin)
{
    switch(origin)
    {
        case Uxi::SubstrateOrigin::LowerLeft: return EVX_LowerLeft;
        case Uxi::SubstrateOrigin::UpperRight: return EVX_UpperRight;
        case Uxi::SubstrateOrigin::LowerRight: return EVX_LowerRight;
        case Uxi::SubstrateOrigin::UpperLeft: return EVX_UpperLeft;
        case Uxi::SubstrateOrigin::Center: return EVX_Center;
    }
    return EVX_LowerLeft;
}
#endif



void ProductionImpl::SetWaferInformation(Uxi::LengthUnit Unit, double WaferSize, double DieHeight, double DieWidth, double Orientation, uint32_t NumberOfDies)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_WAFER_UNIT waferUnit = changeToEVXAWaferUnit(Unit);
    programControl->setWaferInformation(waferUnit, WaferSize, DieHeight,
                                        DieWidth, Orientation, NumberOfDies);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::SetSubstrateInformation(std::string &&SubstrateType , LTXC::Uxi::LengthUnit Unit , double WaferSize , double DieHeight , double DieWidth , 
                                             uint32_t NumberOfXDies , uint32_t NumberOfYDies , double Orientation , uint32_t NumberOfDies , LTXC::Uxi::SubstrateOrigin Origin )
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_WAFER_UNIT waferUnit = changeToEVXAWaferUnit(Unit);
    EVX_SUBSTRATE_ORIGIN substrateOrigin = changeToEVXASubstrateOrigin(Origin);

    programControl->setSubstrateInformation(SubstrateType.c_str(), waferUnit, WaferSize, DieHeight,
                                        DieWidth, NumberOfXDies, NumberOfYDies, Orientation, NumberOfDies, substrateOrigin);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


void ProductionImpl::SetWaferCenterDie(int32_t X, int32_t Y)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setWaferCenterDie(X, Y);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::SetWaferCoordDirection(bool Left, bool Up)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setWaferCoordDirection(Left, Up);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::SetWaferFirstDie(int32_t X, int32_t Y)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setWaferFirstDie(X, Y);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::SetWaferReferenceDie(int32_t X, int32_t Y)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setWaferReferenceDie(X, Y);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::SetSummaryType(Uxi::SummaryQAProd Type)
{
#if UNISON_RELEASE >= 520
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_SUMMARY_QA_PROD summaryType = EVX_ILQA_SUMMARY;

    switch (Type)
    {
    case Uxi::SummaryQAProd::InlineQA: summaryType = EVX_ILQA_SUMMARY; break;
    case Uxi::SummaryQAProd::ProductionQA: summaryType = EVX_PROD_SUMMARY; break;
    case Uxi::SummaryQAProd::CompleteQA: summaryType = EVX_COMPLETE_SUMMARY; break;
    }

    programControl->setSummaryType(summaryType);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

//--------------------------------------------------------------------


void ProductionImpl::SetQAMode(Uxi::QAMode Mode)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_QA_MODE mode = EVX_QA_INLINE;

    switch (Mode)
    {
    case Uxi::QAMode::Off: mode = EVX_QA_OFF; break;
    case Uxi::QAMode::Inline: mode = EVX_QA_INLINE; break;
    case Uxi::QAMode::Percent100: mode = EVX_QA_100PCT; break;
    }

    programControl->setQAMode(mode);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

Uxi::QAMode ProductionImpl::GetQAMode()
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    EVX_QA_MODE mode = programControl->getQAMode();
    throwIfStatusNotOk(programControl);

    switch (mode)
    {
    case EVX_QA_OFF: return Uxi::QAMode::Off;
    case EVX_QA_INLINE: return Uxi::QAMode::Inline;
    case EVX_QA_100PCT: return Uxi::QAMode::Percent100;
    }

    return Uxi::QAMode::Inline;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::SetQARetestCount(uint32_t RetestCount)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setQARetestCount(RetestCount);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

uint32_t ProductionImpl::GetQARetestCount()
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    int retestCount = programControl->getQARetestCount();

    throwIfStatusNotOk(programControl);
    return retestCount;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::EnableSampling(bool Enable)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setSamplingEnable(Enable);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool ProductionImpl::IsSamplingEnabled()
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enable = programControl->getSamplingEnable();

    throwIfStatusNotOk(programControl);
    return enable;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif    
}

void ProductionImpl::EnableTestSampling(int32_t TestNumber, bool Enable)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setSamplingEnable(TestNumber, Enable, 0, 1);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool ProductionImpl::IsTestSamplingEnabled(int32_t TestNumber)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enable = programControl->getSamplingEnable(TestNumber);

    throwIfStatusNotOk(programControl);
    return enable;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

int32_t ProductionImpl::GetSamplingStartAfter(int32_t TestNumber)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    int startAfter = programControl->getSamplingStartAfter(TestNumber);

    throwIfStatusNotOk(programControl);
    return startAfter;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::SetSamplingStartAfter(int32_t TestNumber, int32_t StartAfter)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enable = programControl->getSamplingEnable(TestNumber);
    throwIfStatusNotOk(programControl);

    programControl->setSamplingEnable(TestNumber, enable, StartAfter, GetSamplingInterval(TestNumber));
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


int32_t ProductionImpl::GetSamplingInterval(int32_t TestNumber)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    int interval = programControl->getSamplingInterval(TestNumber);

    throwIfStatusNotOk(programControl);
    return interval;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::SetSamplingInterval(int32_t TestNumber, int32_t Interval)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enable = programControl->getSamplingEnable(TestNumber);
    throwIfStatusNotOk(programControl);

    programControl->setSamplingEnable(TestNumber, enable, GetSamplingStartAfter(TestNumber), Interval);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}


void ProductionImpl::EnableSkipping(bool Enable)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setSkippingEnable(Enable);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool ProductionImpl::IsSkippingEnabled()
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enable = programControl->getSkippingEnable();

    throwIfStatusNotOk(programControl);
    return enable;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::EnableTestSkipping(int32_t TestNumber, bool Enable)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setSkipping(TestNumber, Enable);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

bool ProductionImpl::IsTestSkippingEnabled(int32_t TestNumber)
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    bool enable = programControl->getSkipping(TestNumber);

    throwIfStatusNotOk(programControl);
    return enable;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

vector<int32_t> ProductionImpl::GetTestNumbers()
{
#if UNISON_RELEASE >= 430
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    vector<int> testNumbers = programControl->getTestNumbers();

    throwIfStatusNotOk(programControl);
    return testNumbers;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ProductionImpl::SetLotRetest(bool lotRetest )
{
    EvxaMutex mutexLock(evxaMutex);
    bool currentRetest;
    std::vector<int32_t> currentBins;
    programControl->getLotRetest(currentRetest, currentBins);
    programControl->setLotRetest(lotRetest, currentBins);
    throwIfStatusNotOk(programControl);
}

bool ProductionImpl::GetLotRetest()
{
    EvxaMutex mutexLock(evxaMutex);
    bool rval;
    std::vector<int32_t> dummy;
    programControl->getLotRetest(rval, dummy); 
    throwIfStatusNotOk(programControl);
    return rval;
}

void ProductionImpl::SetLotRetestBins(std::vector<int32_t> &&bins )
{
    EvxaMutex mutexLock(evxaMutex);
    bool currentRetest;
    std::vector<int32_t> currentBins;
    programControl->getLotRetest(currentRetest, currentBins);
    programControl->setLotRetest(currentRetest, move(bins));
    throwIfStatusNotOk(programControl);
}

void ProductionImpl::SetLotRetestBinNames(std::vector<std::string> &&bins )
{
    EvxaMutex mutexLock(evxaMutex);
    bool currentRetest;
    std::vector<std::string> currentBins;
    programControl->getLotRetest(currentRetest, currentBins);
    programControl->setLotRetest(currentRetest, move(bins));
    throwIfStatusNotOk(programControl);
}

std::vector<int32_t> ProductionImpl::GetLotRetestBinNumbers()
{
    EvxaMutex mutexLock(evxaMutex);
    bool dummy;
    std::vector<int32_t> rval;
    programControl->getLotRetest(dummy, rval); 
    throwIfStatusNotOk(programControl);
    return rval;
}

std::vector<std::string> ProductionImpl::GetLotRetestBinNames()
{
    EvxaMutex mutexLock(evxaMutex);
    bool dummy;
    std::vector<std::string> rval;
    programControl->clearStatus();
    programControl->getLotRetest(dummy, rval); 
    throwIfStatusNotOk(programControl);
    return rval;
}