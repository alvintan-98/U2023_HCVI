#include "WaferDescriptorInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferTestState arg)
{
    switch (arg)
    {
    case LTXC::UBI::WaferTestState::WAFER_NOTEST:
        comms->writeUint(3247441833U);
        break;
    case LTXC::UBI::WaferTestState::WAFER_PASS:
        comms->writeUint(2865652957U);
        break;
    case LTXC::UBI::WaferTestState::WAFER_FAIL:
        comms->writeUint(3801717680U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferTestState &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 3247441833U:
        result = LTXC::UBI::WaferTestState::WAFER_NOTEST;
        break;
    case 2865652957U:
        result = LTXC::UBI::WaferTestState::WAFER_PASS;
        break;
    case 3801717680U:
        result = LTXC::UBI::WaferTestState::WAFER_FAIL;
        break;
    }
}

LTXC::UBI::AllWaferPointData::AllWaferPointData()
    : XCoord()
    , YCoord()
    , SwBin()
    , HwBin()
    , SwBinName()
    , SerialN()
    , State()
    , Site()
    , RetestFlag()
{
}

LTXC::UBI::AllWaferPointData::AllWaferPointData(const AllWaferPointData& rhs)
    : BaseDataType(rhs)
    , XCoord(rhs.XCoord)
    , YCoord(rhs.YCoord)
    , SwBin(rhs.SwBin)
    , HwBin(rhs.HwBin)
    , SwBinName(rhs.SwBinName)
    , SerialN(rhs.SerialN)
    , State(rhs.State)
    , Site(rhs.Site)
    , RetestFlag(rhs.RetestFlag)
{
}

LTXC::UBI::AllWaferPointData::AllWaferPointData(int32_t XCoord, int32_t YCoord, int32_t SwBin, int32_t HwBin, const std::string &SwBinName, uint32_t SerialN, LTXC::UBI::WaferTestState State, int32_t Site, bool RetestFlag)
    : XCoord(XCoord)
    , YCoord(YCoord)
    , SwBin(SwBin)
    , HwBin(HwBin)
    , SwBinName(SwBinName)
    , SerialN(SerialN)
    , State(State)
    , Site(Site)
    , RetestFlag(RetestFlag)
{
}

LTXC::UBI::AllWaferPointData& LTXC::UBI::AllWaferPointData::operator=(const AllWaferPointData& rhs)
{
    BaseDataType::operator=(rhs);
    XCoord = rhs.XCoord;
    YCoord = rhs.YCoord;
    SwBin = rhs.SwBin;
    HwBin = rhs.HwBin;
    SwBinName = rhs.SwBinName.c_str();
    SerialN = rhs.SerialN;
    State = rhs.State;
    Site = rhs.Site;
    RetestFlag = rhs.RetestFlag;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllWaferPointData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(13);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(961862877U);
    comms->writeInt(arg.XCoord);
    comms->writeUint(4060614520U);
    comms->writeInt(arg.YCoord);
    comms->writeUint(575807292U);
    comms->writeInt(arg.SwBin);
    comms->writeUint(895662511U);
    comms->writeInt(arg.HwBin);
    comms->writeUint(242945118U);
    comms->writeString(arg.SwBinName);
    comms->writeUint(57495728U);
    comms->writeUint(arg.SerialN);
    comms->writeUint(1649606143U);
    uipcEncodeEnum(comms, arg.State);
    comms->writeUint(3379668698U);
    comms->writeInt(arg.Site);
    comms->writeUint(1752015896U);
    comms->writeBool(arg.RetestFlag);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllWaferPointData &arg)
{
    arg.TransactionId = 0;
    arg.XCoord = 0;
    arg.YCoord = 0;
    arg.SwBin = 0;
    arg.HwBin = 0;
    arg.SerialN = 0;
    arg.State = LTXC::UBI::WaferTestState::WAFER_NOTEST;
    arg.Site = 0;
    arg.RetestFlag = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1904900833U:
            arg.TransactionId = comms->readUlong();
            break;
        case 4262580536U:
            arg.Name = comms->readString();
            break;
        case 3786665039U:
            arg.DisplayName = comms->readString();
            break;
        case 1539927024U:
            arg.Comment = comms->readString();
            break;
        case 961862877U:
            arg.XCoord = comms->readInt();
            break;
        case 4060614520U:
            arg.YCoord = comms->readInt();
            break;
        case 575807292U:
            arg.SwBin = comms->readInt();
            break;
        case 895662511U:
            arg.HwBin = comms->readInt();
            break;
        case 242945118U:
            arg.SwBinName = comms->readString();
            break;
        case 57495728U:
            arg.SerialN = comms->readUint();
            break;
        case 1649606143U:
            uipcDecodeEnum(comms, arg.State);
            break;
        case 3379668698U:
            arg.Site = comms->readInt();
            break;
        case 1752015896U:
            arg.RetestFlag = comms->readBool();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferDirection arg)
{
    switch (arg)
    {
    case LTXC::UBI::WaferDirection::UNDEFINED_DIRECTION:
        comms->writeUint(961220182U);
        break;
    case LTXC::UBI::WaferDirection::LEFT:
        comms->writeUint(1290930908U);
        break;
    case LTXC::UBI::WaferDirection::RIGHT:
        comms->writeUint(1134475172U);
        break;
    case LTXC::UBI::WaferDirection::TOP:
        comms->writeUint(2289982784U);
        break;
    case LTXC::UBI::WaferDirection::BOTTOM:
        comms->writeUint(2041034018U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferDirection &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 961220182U:
        result = LTXC::UBI::WaferDirection::UNDEFINED_DIRECTION;
        break;
    case 1290930908U:
        result = LTXC::UBI::WaferDirection::LEFT;
        break;
    case 1134475172U:
        result = LTXC::UBI::WaferDirection::RIGHT;
        break;
    case 2289982784U:
        result = LTXC::UBI::WaferDirection::TOP;
        break;
    case 2041034018U:
        result = LTXC::UBI::WaferDirection::BOTTOM;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferIndicator arg)
{
    switch (arg)
    {
    case LTXC::UBI::WaferIndicator::UNDEFINED_INDICATOR:
        comms->writeUint(3593814614U);
        break;
    case LTXC::UBI::WaferIndicator::FLAT:
        comms->writeUint(1675577328U);
        break;
    case LTXC::UBI::WaferIndicator::NOTCH:
        comms->writeUint(711985750U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferIndicator &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 3593814614U:
        result = LTXC::UBI::WaferIndicator::UNDEFINED_INDICATOR;
        break;
    case 1675577328U:
        result = LTXC::UBI::WaferIndicator::FLAT;
        break;
    case 711985750U:
        result = LTXC::UBI::WaferIndicator::NOTCH;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferDisplayMode arg)
{
    switch (arg)
    {
    case LTXC::UBI::WaferDisplayMode::DISPLAY_HW_BIN:
        comms->writeUint(1809910580U);
        break;
    case LTXC::UBI::WaferDisplayMode::DISPLAY_SW_BIN:
        comms->writeUint(49346924U);
        break;
    case LTXC::UBI::WaferDisplayMode::DISPLAY_SERIAL_NUM:
        comms->writeUint(3145699002U);
        break;
    case LTXC::UBI::WaferDisplayMode::DISPLAY_SITE_NUM:
        comms->writeUint(421865763U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::WaferDisplayMode &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 1809910580U:
        result = LTXC::UBI::WaferDisplayMode::DISPLAY_HW_BIN;
        break;
    case 49346924U:
        result = LTXC::UBI::WaferDisplayMode::DISPLAY_SW_BIN;
        break;
    case 3145699002U:
        result = LTXC::UBI::WaferDisplayMode::DISPLAY_SERIAL_NUM;
        break;
    case 421865763U:
        result = LTXC::UBI::WaferDisplayMode::DISPLAY_SITE_NUM;
        break;
    }
}

LTXC::UBI::AllWaferDescriptorData::AllWaferDescriptorData()
    : SubstrateType()
    , NumXDie()
    , NumYDie()
    , OriginLocation()
    , Diameter()
    , DieXLength()
    , DieYLength()
    , Orientation()
    , NumberOfDie()
    , XCoord1stDie()
    , YCoord1stDie()
    , XPosition1stDie()
    , YPosition1stDie()
    , IncXDirection()
    , IncYDirection()
    , DisplayMode()
    , IsWafer()
    , SaveDestination()
    , AutoSaveEnable()
    , NumPoints()
    , NumTested()
    , Points()
    , RunPointIndex()
{
}

LTXC::UBI::AllWaferDescriptorData::AllWaferDescriptorData(const AllWaferDescriptorData& rhs)
    : BaseDataType(rhs)
    , SubstrateType(rhs.SubstrateType)
    , NumXDie(rhs.NumXDie)
    , NumYDie(rhs.NumYDie)
    , OriginLocation(rhs.OriginLocation)
    , Diameter(rhs.Diameter)
    , DieXLength(rhs.DieXLength)
    , DieYLength(rhs.DieYLength)
    , Orientation(rhs.Orientation)
    , NumberOfDie(rhs.NumberOfDie)
    , XCoord1stDie(rhs.XCoord1stDie)
    , YCoord1stDie(rhs.YCoord1stDie)
    , XPosition1stDie(rhs.XPosition1stDie)
    , YPosition1stDie(rhs.YPosition1stDie)
    , IncXDirection(rhs.IncXDirection)
    , IncYDirection(rhs.IncYDirection)
    , DisplayMode(rhs.DisplayMode)
    , IsWafer(rhs.IsWafer)
    , SaveDestination(rhs.SaveDestination)
    , AutoSaveEnable(rhs.AutoSaveEnable)
    , NumPoints(rhs.NumPoints)
    , NumTested(rhs.NumTested)
    , Points(rhs.Points)
    , RunPointIndex(rhs.RunPointIndex)
{
}

LTXC::UBI::AllWaferDescriptorData::AllWaferDescriptorData(const std::string &SubstrateType, const LTXC::UBI::ExpressionValue &NumXDie, const LTXC::UBI::ExpressionValue &NumYDie, const std::string &OriginLocation, const LTXC::UBI::ExpressionValue &Diameter, const LTXC::UBI::ExpressionValue &DieXLength, const LTXC::UBI::ExpressionValue &DieYLength, LTXC::UBI::WaferDirection Orientation, uint32_t NumberOfDie, int32_t XCoord1stDie, int32_t YCoord1stDie, int32_t XPosition1stDie, int32_t YPosition1stDie, LTXC::UBI::WaferDirection IncXDirection, LTXC::UBI::WaferDirection IncYDirection, LTXC::UBI::WaferDisplayMode DisplayMode, bool IsWafer, const std::string &SaveDestination, const LTXC::UBI::ExpressionValue &AutoSaveEnable, int32_t NumPoints, int32_t NumTested, const std::vector<LTXC::UBI::AllWaferPointData> &Points, const std::vector<int32_t> &RunPointIndex)
    : SubstrateType(SubstrateType)
    , NumXDie(NumXDie)
    , NumYDie(NumYDie)
    , OriginLocation(OriginLocation)
    , Diameter(Diameter)
    , DieXLength(DieXLength)
    , DieYLength(DieYLength)
    , Orientation(Orientation)
    , NumberOfDie(NumberOfDie)
    , XCoord1stDie(XCoord1stDie)
    , YCoord1stDie(YCoord1stDie)
    , XPosition1stDie(XPosition1stDie)
    , YPosition1stDie(YPosition1stDie)
    , IncXDirection(IncXDirection)
    , IncYDirection(IncYDirection)
    , DisplayMode(DisplayMode)
    , IsWafer(IsWafer)
    , SaveDestination(SaveDestination)
    , AutoSaveEnable(AutoSaveEnable)
    , NumPoints(NumPoints)
    , NumTested(NumTested)
    , Points(Points)
    , RunPointIndex(RunPointIndex)
{
}

LTXC::UBI::AllWaferDescriptorData& LTXC::UBI::AllWaferDescriptorData::operator=(const AllWaferDescriptorData& rhs)
{
    BaseDataType::operator=(rhs);
    SubstrateType = rhs.SubstrateType.c_str();
    NumXDie = rhs.NumXDie;
    NumYDie = rhs.NumYDie;
    OriginLocation = rhs.OriginLocation.c_str();
    Diameter = rhs.Diameter;
    DieXLength = rhs.DieXLength;
    DieYLength = rhs.DieYLength;
    Orientation = rhs.Orientation;
    NumberOfDie = rhs.NumberOfDie;
    XCoord1stDie = rhs.XCoord1stDie;
    YCoord1stDie = rhs.YCoord1stDie;
    XPosition1stDie = rhs.XPosition1stDie;
    YPosition1stDie = rhs.YPosition1stDie;
    IncXDirection = rhs.IncXDirection;
    IncYDirection = rhs.IncYDirection;
    DisplayMode = rhs.DisplayMode;
    IsWafer = rhs.IsWafer;
    SaveDestination = rhs.SaveDestination.c_str();
    AutoSaveEnable = rhs.AutoSaveEnable;
    NumPoints = rhs.NumPoints;
    NumTested = rhs.NumTested;
    Points = rhs.Points;
    RunPointIndex = rhs.RunPointIndex;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllWaferDescriptorData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(27);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(2955487551U);
    comms->writeString(arg.SubstrateType);
    comms->writeUint(1138276796U);
    uipcEncodeStruct(comms, arg.NumXDie);
    comms->writeUint(4217691865U);
    uipcEncodeStruct(comms, arg.NumYDie);
    comms->writeUint(2880661333U);
    comms->writeString(arg.OriginLocation);
    comms->writeUint(2370845956U);
    uipcEncodeStruct(comms, arg.Diameter);
    comms->writeUint(3141127035U);
    uipcEncodeStruct(comms, arg.DieXLength);
    comms->writeUint(491700431U);
    uipcEncodeStruct(comms, arg.DieYLength);
    comms->writeUint(2954644097U);
    uipcEncodeEnum(comms, arg.Orientation);
    comms->writeUint(1707459590U);
    comms->writeUint(arg.NumberOfDie);
    comms->writeUint(1473209113U);
    comms->writeInt(arg.XCoord1stDie);
    comms->writeUint(3429511030U);
    comms->writeInt(arg.YCoord1stDie);
    comms->writeUint(1448843862U);
    comms->writeInt(arg.XPosition1stDie);
    comms->writeUint(4020257214U);
    comms->writeInt(arg.YPosition1stDie);
    comms->writeUint(3444052972U);
    uipcEncodeEnum(comms, arg.IncXDirection);
    comms->writeUint(579500242U);
    uipcEncodeEnum(comms, arg.IncYDirection);
    comms->writeUint(677041634U);
    uipcEncodeEnum(comms, arg.DisplayMode);
    comms->writeUint(574303078U);
    comms->writeBool(arg.IsWafer);
    comms->writeUint(551050019U);
    comms->writeString(arg.SaveDestination);
    comms->writeUint(2717009916U);
    uipcEncodeStruct(comms, arg.AutoSaveEnable);
    comms->writeUint(1868321878U);
    comms->writeInt(arg.NumPoints);
    comms->writeUint(1080179051U);
    comms->writeInt(arg.NumTested);
    comms->writeUint(538348319U);
    comms->writeArrayHeader(arg.Points.size(), 's');
    for (size_t i1 = 0; i1 != arg.Points.size(); ++i1)
        uipcEncodeStruct(comms, arg.Points[i1]);
    comms->writeUint(3777575864U);
    comms->writeArrayOfInt(arg.RunPointIndex);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllWaferDescriptorData &arg)
{
    arg.TransactionId = 0;
    arg.Orientation = LTXC::UBI::WaferDirection::UNDEFINED_DIRECTION;
    arg.NumberOfDie = 0;
    arg.XCoord1stDie = 0;
    arg.YCoord1stDie = 0;
    arg.XPosition1stDie = 0;
    arg.YPosition1stDie = 0;
    arg.IncXDirection = LTXC::UBI::WaferDirection::UNDEFINED_DIRECTION;
    arg.IncYDirection = LTXC::UBI::WaferDirection::UNDEFINED_DIRECTION;
    arg.DisplayMode = LTXC::UBI::WaferDisplayMode::DISPLAY_HW_BIN;
    arg.IsWafer = false;
    arg.NumPoints = 0;
    arg.NumTested = 0;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1904900833U:
            arg.TransactionId = comms->readUlong();
            break;
        case 4262580536U:
            arg.Name = comms->readString();
            break;
        case 3786665039U:
            arg.DisplayName = comms->readString();
            break;
        case 1539927024U:
            arg.Comment = comms->readString();
            break;
        case 2955487551U:
            arg.SubstrateType = comms->readString();
            break;
        case 1138276796U:
            uipcDecodeStruct(comms, arg.NumXDie);
            break;
        case 4217691865U:
            uipcDecodeStruct(comms, arg.NumYDie);
            break;
        case 2880661333U:
            arg.OriginLocation = comms->readString();
            break;
        case 2370845956U:
            uipcDecodeStruct(comms, arg.Diameter);
            break;
        case 3141127035U:
            uipcDecodeStruct(comms, arg.DieXLength);
            break;
        case 491700431U:
            uipcDecodeStruct(comms, arg.DieYLength);
            break;
        case 2954644097U:
            uipcDecodeEnum(comms, arg.Orientation);
            break;
        case 1707459590U:
            arg.NumberOfDie = comms->readUint();
            break;
        case 1473209113U:
            arg.XCoord1stDie = comms->readInt();
            break;
        case 3429511030U:
            arg.YCoord1stDie = comms->readInt();
            break;
        case 1448843862U:
            arg.XPosition1stDie = comms->readInt();
            break;
        case 4020257214U:
            arg.YPosition1stDie = comms->readInt();
            break;
        case 3444052972U:
            uipcDecodeEnum(comms, arg.IncXDirection);
            break;
        case 579500242U:
            uipcDecodeEnum(comms, arg.IncYDirection);
            break;
        case 677041634U:
            uipcDecodeEnum(comms, arg.DisplayMode);
            break;
        case 574303078U:
            arg.IsWafer = comms->readBool();
            break;
        case 551050019U:
            arg.SaveDestination = comms->readString();
            break;
        case 2717009916U:
            uipcDecodeStruct(comms, arg.AutoSaveEnable);
            break;
        case 1868321878U:
            arg.NumPoints = comms->readInt();
            break;
        case 1080179051U:
            arg.NumTested = comms->readInt();
            break;
        case 538348319U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Points.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Points[i4]);
            }
            break;
        case 3777575864U:
            arg.RunPointIndex = comms->readArrayOfInt();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

static LTXC::Uipc::ClassHierarchy uipcUBIWaferDescriptor(LTXC::UBI::UBIWaferDescriptor::uipcClassId, {LTXC::UBI::UBIBaseSymbol::uipcClassId});

LTXC::UBI::UBIWaferDescriptor::UBIWaferDescriptor() : LTXC::UBI::UBIBaseSymbol()
{
    oref->classId = LTXC::UBI::UBIWaferDescriptor::uipcClassId;
}

LTXC::UBI::UBIWaferDescriptor::UBIWaferDescriptor(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::UBI::UBIBaseSymbol(server.getNamedObject(LTXC::UBI::UBIWaferDescriptor::uipcClassId, name))
{
}

LTXC::UBI::UBIWaferDescriptor::UBIWaferDescriptor(const LTXC::Uipc::Object &obj) : LTXC::UBI::UBIBaseSymbol(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIWaferDescriptor::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIWaferDescriptor &LTXC::UBI::UBIWaferDescriptor::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIWaferDescriptor::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::UBI::UBIBaseSymbol::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIWaferDescriptor::~UBIWaferDescriptor()
{
}


LTXC::UBI::AllWaferDescriptorData LTXC::UBI::UBIWaferDescriptor::GetData(const LTXC::UBI::GetDataContext &context)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1680789294U);
        comms->writeUint(1);
        comms->writeUint(3797779838U); //context
        uipcEncodeStruct(comms, context);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::UBI::AllWaferDescriptorData uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIWaferDescriptor::GetData";

        if (oref)
        {
            error << ", object " << oref->objectId;
            error << ", class " << oref->classId;
            error << ", server host " << oref->ipAddress.host;
            error << ", server port " << oref->ipAddress.port;
            error << ", server pid " << oref->pid;
        }
        else
            error << ", object reference is null";

        exp.addContext(error.str());
        throw;
    }
}


void LTXC::UBI::UBIWaferDescriptor::SetPoint(int32_t swBin, bool isPass, int32_t hwBin, uint32_t serialNum, int32_t siteNum, const std::string &binName)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1206922468U);
        comms->writeUint(6);
        comms->writeUint(3818074168U); //swBin
        comms->writeInt(swBin);
        comms->writeUint(1867366696U); //isPass
        comms->writeBool(isPass);
        comms->writeUint(4104361643U); //hwBin
        comms->writeInt(hwBin);
        comms->writeUint(768474155U); //serialNum
        comms->writeUint(serialNum);
        comms->writeUint(1962031864U); //siteNum
        comms->writeInt(siteNum);
        comms->writeUint(1474894632U); //binName
        comms->writeString(binName);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIWaferDescriptor::SetPoint";

        if (oref)
        {
            error << ", object " << oref->objectId;
            error << ", class " << oref->classId;
            error << ", server host " << oref->ipAddress.host;
            error << ", server port " << oref->ipAddress.port;
            error << ", server pid " << oref->pid;
        }
        else
            error << ", object reference is null";

        exp.addContext(error.str());
        throw;
    }
}

LTXC::UBI::UBIWaferDescriptorServant::UBIWaferDescriptorServant() : UBIBaseSymbolServant()
{
    oref->classId = LTXC::UBI::UBIWaferDescriptorServant::uipcClassId;
}

LTXC::UBI::UBIWaferDescriptorServant::~UBIWaferDescriptorServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIWaferDescriptorServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    result.push_back(1202818133U);
    return result;
}

bool LTXC::UBI::UBIWaferDescriptorServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
{
    switch (methodId)
    {
    case 3003593107U:
        {
        comms->readEndOfData();
        std::vector<std::string> methods;
        uipcGetInterfaceMethods(methods);
        comms->writeNoException();
        comms->writeArrayOfString(methods);
        comms->writeEndOfData();
        }
        break;
    case 4004447272U: // uipcPing()
        {
        comms->readEndOfData();
        comms->writeNoException();
        comms->writeEndOfData();
        }
        break;
    case 1680789294U: // GetData
        {
            LTXC::UBI::GetDataContext context;

            LTXC::UBI::AllWaferDescriptorData uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3797779838U:
                    uipcDecodeStruct(comms, context);
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetData(std::move(context));
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            uipcEncodeStruct(comms, uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 1206922468U: // SetPoint
        {
            int32_t swBin = 0;
            bool isPass = false;
            int32_t hwBin = 0;
            uint32_t serialNum = 0;
            int32_t siteNum = 0;
            std::string binName;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3818074168U:
                    swBin = comms->readInt();
                    break;
                case 1867366696U:
                    isPass = comms->readBool();
                    break;
                case 4104361643U:
                    hwBin = comms->readInt();
                    break;
                case 768474155U:
                    serialNum = comms->readUint();
                    break;
                case 1962031864U:
                    siteNum = comms->readInt();
                    break;
                case 1474894632U:
                    binName = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetPoint(swBin, isPass, hwBin, serialNum, siteNum, std::move(binName));
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeEndOfData();
        }
    break;
    default:
        return UBIBaseSymbolServant::uipcDecodeMethodCall(comms, methodId);
    }
    return true;
}

void LTXC::UBI::UBIWaferDescriptorServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::UBI::AllWaferDescriptorData GetData(const LTXC::UBI::GetDataContext &)");
    methods.push_back("void SetPoint(int32_t , bool , int32_t , uint32_t , int32_t , const std::string &)");
UBIBaseSymbolServant::uipcGetInterfaceMethods(methods);
}

