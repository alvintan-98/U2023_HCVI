#include "PatternSetupInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PS_CELL_STATUS arg)
{
    switch (arg)
    {
    case LTXC::UBI::PS_CELL_STATUS::PS_CELL_VIRGIN:
        comms->writeUint(2199204888U);
        break;
    case LTXC::UBI::PS_CELL_STATUS::PS_CELL_USER_DEFINED:
        comms->writeUint(1620391447U);
        break;
    case LTXC::UBI::PS_CELL_STATUS::PS_CELL_NONHOMOGENEOUS:
        comms->writeUint(1134552462U);
        break;
    case LTXC::UBI::PS_CELL_STATUS::PS_CELL_NONEDITABLE:
        comms->writeUint(1238361849U);
        break;
    case LTXC::UBI::PS_CELL_STATUS::PS_CELL_ERROR:
        comms->writeUint(725602647U);
        break;
    case LTXC::UBI::PS_CELL_STATUS::PS_CELL_MATCH:
        comms->writeUint(213493795U);
        break;
    case LTXC::UBI::PS_CELL_STATUS::PS_CELL_NO_STATUS:
        comms->writeUint(2372704432U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PS_CELL_STATUS &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 2199204888U:
        result = LTXC::UBI::PS_CELL_STATUS::PS_CELL_VIRGIN;
        break;
    case 1620391447U:
        result = LTXC::UBI::PS_CELL_STATUS::PS_CELL_USER_DEFINED;
        break;
    case 1134552462U:
        result = LTXC::UBI::PS_CELL_STATUS::PS_CELL_NONHOMOGENEOUS;
        break;
    case 1238361849U:
        result = LTXC::UBI::PS_CELL_STATUS::PS_CELL_NONEDITABLE;
        break;
    case 725602647U:
        result = LTXC::UBI::PS_CELL_STATUS::PS_CELL_ERROR;
        break;
    case 213493795U:
        result = LTXC::UBI::PS_CELL_STATUS::PS_CELL_MATCH;
        break;
    case 2372704432U:
        result = LTXC::UBI::PS_CELL_STATUS::PS_CELL_NO_STATUS;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PMODE_COL_TYPE arg)
{
    switch (arg)
    {
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_HASH_NAME:
        comms->writeUint(3348640773U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_BUSPIN:
        comms->writeUint(1275201644U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_DRIVE:
        comms->writeUint(951599707U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_COMPARE:
        comms->writeUint(2742188710U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_TERMINATION:
        comms->writeUint(688279070U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_MUX:
        comms->writeUint(2144525596U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_DIFF:
        comms->writeUint(3853955067U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_CLK_SOURCE:
        comms->writeUint(1953024159U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_SS_CLK_PIN:
        comms->writeUint(2117344826U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_INSTR_MODE:
        comms->writeUint(2236322567U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_DEFAULT_DRV_FORMAT:
        comms->writeUint(1112952078U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_DEFAULT_CMP_FORMAT:
        comms->writeUint(362598992U);
        break;
    case LTXC::UBI::PMODE_COL_TYPE::PS_PM_IOTYPE:
        comms->writeUint(2453734442U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PMODE_COL_TYPE &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 3348640773U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_HASH_NAME;
        break;
    case 1275201644U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_BUSPIN;
        break;
    case 951599707U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_DRIVE;
        break;
    case 2742188710U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_COMPARE;
        break;
    case 688279070U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_TERMINATION;
        break;
    case 2144525596U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_MUX;
        break;
    case 3853955067U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_DIFF;
        break;
    case 1953024159U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_CLK_SOURCE;
        break;
    case 2117344826U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_SS_CLK_PIN;
        break;
    case 2236322567U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_INSTR_MODE;
        break;
    case 1112952078U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_DEFAULT_DRV_FORMAT;
        break;
    case 362598992U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_DEFAULT_CMP_FORMAT;
        break;
    case 2453734442U:
        result = LTXC::UBI::PMODE_COL_TYPE::PS_PM_IOTYPE;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PS_BURST_ACTION arg)
{
    switch (arg)
    {
    case LTXC::UBI::PS_BURST_ACTION::PS_ACTION_NOACTION:
        comms->writeUint(1721770554U);
        break;
    case LTXC::UBI::PS_BURST_ACTION::PS_ACTION_ENTER:
        comms->writeUint(2603576652U);
        break;
    case LTXC::UBI::PS_BURST_ACTION::PS_ACTION_EXIT:
        comms->writeUint(3383893912U);
        break;
    case LTXC::UBI::PS_BURST_ACTION::PS_ACTION_ENTER_EXIT:
        comms->writeUint(173199675U);
        break;
    case LTXC::UBI::PS_BURST_ACTION::PS_ACTION_CONTINUE:
        comms->writeUint(1592816696U);
        break;
    case LTXC::UBI::PS_BURST_ACTION::PS_ACTION_REFERENCE:
        comms->writeUint(2884504926U);
        break;
    case LTXC::UBI::PS_BURST_ACTION::PS_ACTION_ERROR:
        comms->writeUint(2139230547U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PS_BURST_ACTION &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 1721770554U:
        result = LTXC::UBI::PS_BURST_ACTION::PS_ACTION_NOACTION;
        break;
    case 2603576652U:
        result = LTXC::UBI::PS_BURST_ACTION::PS_ACTION_ENTER;
        break;
    case 3383893912U:
        result = LTXC::UBI::PS_BURST_ACTION::PS_ACTION_EXIT;
        break;
    case 173199675U:
        result = LTXC::UBI::PS_BURST_ACTION::PS_ACTION_ENTER_EXIT;
        break;
    case 1592816696U:
        result = LTXC::UBI::PS_BURST_ACTION::PS_ACTION_CONTINUE;
        break;
    case 2884504926U:
        result = LTXC::UBI::PS_BURST_ACTION::PS_ACTION_REFERENCE;
        break;
    case 2139230547U:
        result = LTXC::UBI::PS_BURST_ACTION::PS_ACTION_ERROR;
        break;
    }
}

LTXC::UBI::PinModesCell::PinModesCell()
    : CellExpr()
    , CellStatus()
{
}

LTXC::UBI::PinModesCell::PinModesCell(const PinModesCell& rhs)
    : CellExpr(rhs.CellExpr)
    , CellStatus(rhs.CellStatus)
{
}

LTXC::UBI::PinModesCell::PinModesCell(const LTXC::UBI::ExpressionValue &CellExpr, int32_t CellStatus)
    : CellExpr(CellExpr)
    , CellStatus(CellStatus)
{
}

LTXC::UBI::PinModesCell& LTXC::UBI::PinModesCell::operator=(const PinModesCell& rhs)
{
    CellExpr = rhs.CellExpr;
    CellStatus = rhs.CellStatus;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::PinModesCell &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(1599525961U);
    uipcEncodeStruct(comms, arg.CellExpr);
    comms->writeUint(2261730002U);
    comms->writeInt(arg.CellStatus);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::PinModesCell &arg)
{
    arg.CellStatus = 0;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1599525961U:
            uipcDecodeStruct(comms, arg.CellExpr);
            break;
        case 2261730002U:
            arg.CellStatus = comms->readInt();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::PinModesInstrModes::PinModesInstrModes()
    : Instrument()
    , Field()
    , Value()
    , InstrModesValOptions()
{
}

LTXC::UBI::PinModesInstrModes::PinModesInstrModes(const PinModesInstrModes& rhs)
    : Instrument(rhs.Instrument)
    , Field(rhs.Field)
    , Value(rhs.Value)
    , InstrModesValOptions(rhs.InstrModesValOptions)
{
}

LTXC::UBI::PinModesInstrModes::PinModesInstrModes(const std::string &Instrument, const std::string &Field, const std::string &Value, const std::vector<std::string> &InstrModesValOptions)
    : Instrument(Instrument)
    , Field(Field)
    , Value(Value)
    , InstrModesValOptions(InstrModesValOptions)
{
}

LTXC::UBI::PinModesInstrModes& LTXC::UBI::PinModesInstrModes::operator=(const PinModesInstrModes& rhs)
{
    Instrument = rhs.Instrument.c_str();
    Field = rhs.Field.c_str();
    Value = rhs.Value.c_str();
    InstrModesValOptions = rhs.InstrModesValOptions;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::PinModesInstrModes &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(4);
    comms->writeUint(1944218125U);
    comms->writeString(arg.Instrument);
    comms->writeUint(2587126364U);
    comms->writeString(arg.Field);
    comms->writeUint(3702945584U);
    comms->writeString(arg.Value);
    comms->writeUint(1585515484U);
    comms->writeArrayOfString(arg.InstrModesValOptions);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::PinModesInstrModes &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1944218125U:
            arg.Instrument = comms->readString();
            break;
        case 2587126364U:
            arg.Field = comms->readString();
            break;
        case 3702945584U:
            arg.Value = comms->readString();
            break;
        case 1585515484U:
            arg.InstrModesValOptions = comms->readArrayOfString();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::PinModesRow::PinModesRow()
    : Cells()
    , InstrModes()
    , MainRowIndx()
    , SubRowIndx()
{
}

LTXC::UBI::PinModesRow::PinModesRow(const PinModesRow& rhs)
    : Cells(rhs.Cells)
    , InstrModes(rhs.InstrModes)
    , MainRowIndx(rhs.MainRowIndx)
    , SubRowIndx(rhs.SubRowIndx)
{
}

LTXC::UBI::PinModesRow::PinModesRow(const std::vector<LTXC::UBI::PinModesCell> &Cells, const std::vector<LTXC::UBI::PinModesInstrModes> &InstrModes, int32_t MainRowIndx, int32_t SubRowIndx)
    : Cells(Cells)
    , InstrModes(InstrModes)
    , MainRowIndx(MainRowIndx)
    , SubRowIndx(SubRowIndx)
{
}

LTXC::UBI::PinModesRow& LTXC::UBI::PinModesRow::operator=(const PinModesRow& rhs)
{
    Cells = rhs.Cells;
    InstrModes = rhs.InstrModes;
    MainRowIndx = rhs.MainRowIndx;
    SubRowIndx = rhs.SubRowIndx;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::PinModesRow &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(4);
    comms->writeUint(2483086556U);
    comms->writeArrayHeader(arg.Cells.size(), 's');
    for (size_t i1 = 0; i1 != arg.Cells.size(); ++i1)
        uipcEncodeStruct(comms, arg.Cells[i1]);
    comms->writeUint(887650206U);
    comms->writeArrayHeader(arg.InstrModes.size(), 's');
    for (size_t i1 = 0; i1 != arg.InstrModes.size(); ++i1)
        uipcEncodeStruct(comms, arg.InstrModes[i1]);
    comms->writeUint(2162151618U);
    comms->writeInt(arg.MainRowIndx);
    comms->writeUint(1683205023U);
    comms->writeInt(arg.SubRowIndx);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::PinModesRow &arg)
{
    arg.MainRowIndx = 0;
    arg.SubRowIndx = 0;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2483086556U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Cells.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Cells[i4]);
            }
            break;
        case 887650206U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.InstrModes.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.InstrModes[i4]);
            }
            break;
        case 2162151618U:
            arg.MainRowIndx = comms->readInt();
            break;
        case 1683205023U:
            arg.SubRowIndx = comms->readInt();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllPinModesData::AllPinModesData()
    : Rows()
{
}

LTXC::UBI::AllPinModesData::AllPinModesData(const AllPinModesData& rhs)
    : BaseDataType(rhs)
    , Rows(rhs.Rows)
{
}

LTXC::UBI::AllPinModesData::AllPinModesData(const std::vector<LTXC::UBI::PinModesRow> &Rows)
    : Rows(Rows)
{
}

LTXC::UBI::AllPinModesData& LTXC::UBI::AllPinModesData::operator=(const AllPinModesData& rhs)
{
    BaseDataType::operator=(rhs);
    Rows = rhs.Rows;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllPinModesData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(5);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(2864274335U);
    comms->writeArrayHeader(arg.Rows.size(), 's');
    for (size_t i1 = 0; i1 != arg.Rows.size(); ++i1)
        uipcEncodeStruct(comms, arg.Rows[i1]);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllPinModesData &arg)
{
    arg.TransactionId = 0;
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
        case 2864274335U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Rows.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Rows[i4]);
            }
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::TIMING_COL_TYPE arg)
{
    switch (arg)
    {
    case LTXC::UBI::TIMING_COL_TYPE::CLOCK_USER_VALUE_COL:
        comms->writeUint(1099416802U);
        break;
    case LTXC::UBI::TIMING_COL_TYPE::CLOCK_ACTUAL_COL:
        comms->writeUint(1594239319U);
        break;
    case LTXC::UBI::TIMING_COL_TYPE::CLOCK_ERROR_COL:
        comms->writeUint(1707543212U);
        break;
    case LTXC::UBI::TIMING_COL_TYPE::CLOCK_NAME_COL:
        comms->writeUint(423605415U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::TIMING_COL_TYPE &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 1099416802U:
        result = LTXC::UBI::TIMING_COL_TYPE::CLOCK_USER_VALUE_COL;
        break;
    case 1594239319U:
        result = LTXC::UBI::TIMING_COL_TYPE::CLOCK_ACTUAL_COL;
        break;
    case 1707543212U:
        result = LTXC::UBI::TIMING_COL_TYPE::CLOCK_ERROR_COL;
        break;
    case 423605415U:
        result = LTXC::UBI::TIMING_COL_TYPE::CLOCK_NAME_COL;
        break;
    }
}

LTXC::UBI::WfRefSubRowData::WfRefSubRowData()
    : Primary()
    , UserValue()
    , Actual()
    , Error()
    , WaveformTableName()
{
}

LTXC::UBI::WfRefSubRowData::WfRefSubRowData(const WfRefSubRowData& rhs)
    : Primary(rhs.Primary)
    , UserValue(rhs.UserValue)
    , Actual(rhs.Actual)
    , Error(rhs.Error)
    , WaveformTableName(rhs.WaveformTableName)
{
}

LTXC::UBI::WfRefSubRowData::WfRefSubRowData(bool Primary, const LTXC::UBI::ExpressionValue &UserValue, const LTXC::UBI::ExpressionValue &Actual, const LTXC::UBI::ExpressionValue &Error, const std::string &WaveformTableName)
    : Primary(Primary)
    , UserValue(UserValue)
    , Actual(Actual)
    , Error(Error)
    , WaveformTableName(WaveformTableName)
{
}

LTXC::UBI::WfRefSubRowData& LTXC::UBI::WfRefSubRowData::operator=(const WfRefSubRowData& rhs)
{
    Primary = rhs.Primary;
    UserValue = rhs.UserValue;
    Actual = rhs.Actual;
    Error = rhs.Error;
    WaveformTableName = rhs.WaveformTableName.c_str();
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::WfRefSubRowData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(5);
    comms->writeUint(3640185626U);
    comms->writeBool(arg.Primary);
    comms->writeUint(2044971329U);
    uipcEncodeStruct(comms, arg.UserValue);
    comms->writeUint(634494738U);
    uipcEncodeStruct(comms, arg.Actual);
    comms->writeUint(2619118453U);
    uipcEncodeStruct(comms, arg.Error);
    comms->writeUint(2960901328U);
    comms->writeString(arg.WaveformTableName);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::WfRefSubRowData &arg)
{
    arg.Primary = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 3640185626U:
            arg.Primary = comms->readBool();
            break;
        case 2044971329U:
            uipcDecodeStruct(comms, arg.UserValue);
            break;
        case 634494738U:
            uipcDecodeStruct(comms, arg.Actual);
            break;
        case 2619118453U:
            uipcDecodeStruct(comms, arg.Error);
            break;
        case 2960901328U:
            arg.WaveformTableName = comms->readString();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::WaveformRefRowData::WaveformRefRowData()
    : WaveformRef()
    , Rows()
    , WFRefTables()
{
}

LTXC::UBI::WaveformRefRowData::WaveformRefRowData(const WaveformRefRowData& rhs)
    : WaveformRef(rhs.WaveformRef)
    , Rows(rhs.Rows)
    , WFRefTables(rhs.WFRefTables)
{
}

LTXC::UBI::WaveformRefRowData::WaveformRefRowData(const std::string &WaveformRef, const std::vector<LTXC::UBI::WfRefSubRowData> &Rows, const std::vector<std::string> &WFRefTables)
    : WaveformRef(WaveformRef)
    , Rows(Rows)
    , WFRefTables(WFRefTables)
{
}

LTXC::UBI::WaveformRefRowData& LTXC::UBI::WaveformRefRowData::operator=(const WaveformRefRowData& rhs)
{
    WaveformRef = rhs.WaveformRef.c_str();
    Rows = rhs.Rows;
    WFRefTables = rhs.WFRefTables;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::WaveformRefRowData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(3);
    comms->writeUint(2540502005U);
    comms->writeString(arg.WaveformRef);
    comms->writeUint(2864274335U);
    comms->writeArrayHeader(arg.Rows.size(), 's');
    for (size_t i1 = 0; i1 != arg.Rows.size(); ++i1)
        uipcEncodeStruct(comms, arg.Rows[i1]);
    comms->writeUint(3074823912U);
    comms->writeArrayOfString(arg.WFRefTables);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::WaveformRefRowData &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2540502005U:
            arg.WaveformRef = comms->readString();
            break;
        case 2864274335U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Rows.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Rows[i4]);
            }
            break;
        case 3074823912U:
            arg.WFRefTables = comms->readArrayOfString();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllWaveformRefData::AllWaveformRefData()
    : Rows()
    , MaxWFTables()
{
}

LTXC::UBI::AllWaveformRefData::AllWaveformRefData(const AllWaveformRefData& rhs)
    : Rows(rhs.Rows)
    , MaxWFTables(rhs.MaxWFTables)
{
}

LTXC::UBI::AllWaveformRefData::AllWaveformRefData(const std::vector<LTXC::UBI::WaveformRefRowData> &Rows, int32_t MaxWFTables)
    : Rows(Rows)
    , MaxWFTables(MaxWFTables)
{
}

LTXC::UBI::AllWaveformRefData& LTXC::UBI::AllWaveformRefData::operator=(const AllWaveformRefData& rhs)
{
    Rows = rhs.Rows;
    MaxWFTables = rhs.MaxWFTables;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllWaveformRefData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(2864274335U);
    comms->writeArrayHeader(arg.Rows.size(), 's');
    for (size_t i1 = 0; i1 != arg.Rows.size(); ++i1)
        uipcEncodeStruct(comms, arg.Rows[i1]);
    comms->writeUint(1226110895U);
    comms->writeInt(arg.MaxWFTables);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllWaveformRefData &arg)
{
    arg.MaxWFTables = 0;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2864274335U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Rows.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Rows[i4]);
            }
            break;
        case 1226110895U:
            arg.MaxWFTables = comms->readInt();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::InstrumentPinsRow::InstrumentPinsRow()
    : Pins()
    , Primary()
    , UserValue()
    , Actual()
    , Error()
{
}

LTXC::UBI::InstrumentPinsRow::InstrumentPinsRow(const InstrumentPinsRow& rhs)
    : Pins(rhs.Pins)
    , Primary(rhs.Primary)
    , UserValue(rhs.UserValue)
    , Actual(rhs.Actual)
    , Error(rhs.Error)
{
}

LTXC::UBI::InstrumentPinsRow::InstrumentPinsRow(const LTXC::UBI::ExpressionValue &Pins, bool Primary, const LTXC::UBI::ExpressionValue &UserValue, const LTXC::UBI::ExpressionValue &Actual, const LTXC::UBI::ExpressionValue &Error)
    : Pins(Pins)
    , Primary(Primary)
    , UserValue(UserValue)
    , Actual(Actual)
    , Error(Error)
{
}

LTXC::UBI::InstrumentPinsRow& LTXC::UBI::InstrumentPinsRow::operator=(const InstrumentPinsRow& rhs)
{
    Pins = rhs.Pins;
    Primary = rhs.Primary;
    UserValue = rhs.UserValue;
    Actual = rhs.Actual;
    Error = rhs.Error;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::InstrumentPinsRow &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(5);
    comms->writeUint(2671593150U);
    uipcEncodeStruct(comms, arg.Pins);
    comms->writeUint(3640185626U);
    comms->writeBool(arg.Primary);
    comms->writeUint(2044971329U);
    uipcEncodeStruct(comms, arg.UserValue);
    comms->writeUint(634494738U);
    uipcEncodeStruct(comms, arg.Actual);
    comms->writeUint(2619118453U);
    uipcEncodeStruct(comms, arg.Error);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::InstrumentPinsRow &arg)
{
    arg.Primary = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2671593150U:
            uipcDecodeStruct(comms, arg.Pins);
            break;
        case 3640185626U:
            arg.Primary = comms->readBool();
            break;
        case 2044971329U:
            uipcDecodeStruct(comms, arg.UserValue);
            break;
        case 634494738U:
            uipcDecodeStruct(comms, arg.Actual);
            break;
        case 2619118453U:
            uipcDecodeStruct(comms, arg.Error);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllInstrumentPinsData::AllInstrumentPinsData()
    : Rows()
{
}

LTXC::UBI::AllInstrumentPinsData::AllInstrumentPinsData(const AllInstrumentPinsData& rhs)
    : Rows(rhs.Rows)
{
}

LTXC::UBI::AllInstrumentPinsData::AllInstrumentPinsData(const std::vector<LTXC::UBI::InstrumentPinsRow> &Rows)
    : Rows(Rows)
{
}

LTXC::UBI::AllInstrumentPinsData& LTXC::UBI::AllInstrumentPinsData::operator=(const AllInstrumentPinsData& rhs)
{
    Rows = rhs.Rows;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllInstrumentPinsData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(1);
    comms->writeUint(2864274335U);
    comms->writeArrayHeader(arg.Rows.size(), 's');
    for (size_t i1 = 0; i1 != arg.Rows.size(); ++i1)
        uipcEncodeStruct(comms, arg.Rows[i1]);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllInstrumentPinsData &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2864274335U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Rows.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Rows[i4]);
            }
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::SyncNameRow::SyncNameRow()
    : SyncName()
    , Primary()
    , UserValue()
    , Actual()
    , Error()
{
}

LTXC::UBI::SyncNameRow::SyncNameRow(const SyncNameRow& rhs)
    : SyncName(rhs.SyncName)
    , Primary(rhs.Primary)
    , UserValue(rhs.UserValue)
    , Actual(rhs.Actual)
    , Error(rhs.Error)
{
}

LTXC::UBI::SyncNameRow::SyncNameRow(const std::string &SyncName, bool Primary, const LTXC::UBI::ExpressionValue &UserValue, const LTXC::UBI::ExpressionValue &Actual, const LTXC::UBI::ExpressionValue &Error)
    : SyncName(SyncName)
    , Primary(Primary)
    , UserValue(UserValue)
    , Actual(Actual)
    , Error(Error)
{
}

LTXC::UBI::SyncNameRow& LTXC::UBI::SyncNameRow::operator=(const SyncNameRow& rhs)
{
    SyncName = rhs.SyncName.c_str();
    Primary = rhs.Primary;
    UserValue = rhs.UserValue;
    Actual = rhs.Actual;
    Error = rhs.Error;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::SyncNameRow &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(5);
    comms->writeUint(4098020135U);
    comms->writeString(arg.SyncName);
    comms->writeUint(3640185626U);
    comms->writeBool(arg.Primary);
    comms->writeUint(2044971329U);
    uipcEncodeStruct(comms, arg.UserValue);
    comms->writeUint(634494738U);
    uipcEncodeStruct(comms, arg.Actual);
    comms->writeUint(2619118453U);
    uipcEncodeStruct(comms, arg.Error);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::SyncNameRow &arg)
{
    arg.Primary = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 4098020135U:
            arg.SyncName = comms->readString();
            break;
        case 3640185626U:
            arg.Primary = comms->readBool();
            break;
        case 2044971329U:
            uipcDecodeStruct(comms, arg.UserValue);
            break;
        case 634494738U:
            uipcDecodeStruct(comms, arg.Actual);
            break;
        case 2619118453U:
            uipcDecodeStruct(comms, arg.Error);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllSyncNameData::AllSyncNameData()
    : Rows()
{
}

LTXC::UBI::AllSyncNameData::AllSyncNameData(const AllSyncNameData& rhs)
    : Rows(rhs.Rows)
{
}

LTXC::UBI::AllSyncNameData::AllSyncNameData(const std::vector<LTXC::UBI::SyncNameRow> &Rows)
    : Rows(Rows)
{
}

LTXC::UBI::AllSyncNameData& LTXC::UBI::AllSyncNameData::operator=(const AllSyncNameData& rhs)
{
    Rows = rhs.Rows;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllSyncNameData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(1);
    comms->writeUint(2864274335U);
    comms->writeArrayHeader(arg.Rows.size(), 's');
    for (size_t i1 = 0; i1 != arg.Rows.size(); ++i1)
        uipcEncodeStruct(comms, arg.Rows[i1]);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllSyncNameData &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2864274335U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Rows.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Rows[i4]);
            }
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllTimingData::AllTimingData()
    : AutoComputeBase()
    , Period()
    , WFRefData()
    , InstrPinsData()
    , SyncNameData()
{
}

LTXC::UBI::AllTimingData::AllTimingData(const AllTimingData& rhs)
    : AutoComputeBase(rhs.AutoComputeBase)
    , Period(rhs.Period)
    , WFRefData(rhs.WFRefData)
    , InstrPinsData(rhs.InstrPinsData)
    , SyncNameData(rhs.SyncNameData)
{
}

LTXC::UBI::AllTimingData::AllTimingData(bool AutoComputeBase, bool Period, const LTXC::UBI::AllWaveformRefData &WFRefData, const LTXC::UBI::AllInstrumentPinsData &InstrPinsData, const LTXC::UBI::AllSyncNameData &SyncNameData)
    : AutoComputeBase(AutoComputeBase)
    , Period(Period)
    , WFRefData(WFRefData)
    , InstrPinsData(InstrPinsData)
    , SyncNameData(SyncNameData)
{
}

LTXC::UBI::AllTimingData& LTXC::UBI::AllTimingData::operator=(const AllTimingData& rhs)
{
    AutoComputeBase = rhs.AutoComputeBase;
    Period = rhs.Period;
    WFRefData = rhs.WFRefData;
    InstrPinsData = rhs.InstrPinsData;
    SyncNameData = rhs.SyncNameData;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllTimingData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(5);
    comms->writeUint(3126692452U);
    comms->writeBool(arg.AutoComputeBase);
    comms->writeUint(3256097784U);
    comms->writeBool(arg.Period);
    comms->writeUint(3377239200U);
    uipcEncodeStruct(comms, arg.WFRefData);
    comms->writeUint(1496913168U);
    uipcEncodeStruct(comms, arg.InstrPinsData);
    comms->writeUint(3346291505U);
    uipcEncodeStruct(comms, arg.SyncNameData);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllTimingData &arg)
{
    arg.AutoComputeBase = false;
    arg.Period = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 3126692452U:
            arg.AutoComputeBase = comms->readBool();
            break;
        case 3256097784U:
            arg.Period = comms->readBool();
            break;
        case 3377239200U:
            uipcDecodeStruct(comms, arg.WFRefData);
            break;
        case 1496913168U:
            uipcDecodeStruct(comms, arg.InstrPinsData);
            break;
        case 3346291505U:
            uipcDecodeStruct(comms, arg.SyncNameData);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::BurstCellInfo::BurstCellInfo()
    : Readonly()
    , Error()
    , Value()
    , ExpValue()
{
}

LTXC::UBI::BurstCellInfo::BurstCellInfo(const BurstCellInfo& rhs)
    : Readonly(rhs.Readonly)
    , Error(rhs.Error)
    , Value(rhs.Value)
    , ExpValue(rhs.ExpValue)
{
}

LTXC::UBI::BurstCellInfo::BurstCellInfo(bool Readonly, bool Error, const std::string &Value, const LTXC::UBI::ExpressionValue &ExpValue)
    : Readonly(Readonly)
    , Error(Error)
    , Value(Value)
    , ExpValue(ExpValue)
{
}

LTXC::UBI::BurstCellInfo& LTXC::UBI::BurstCellInfo::operator=(const BurstCellInfo& rhs)
{
    Readonly = rhs.Readonly;
    Error = rhs.Error;
    Value = rhs.Value.c_str();
    ExpValue = rhs.ExpValue;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::BurstCellInfo &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(4);
    comms->writeUint(3307776430U);
    comms->writeBool(arg.Readonly);
    comms->writeUint(2619118453U);
    comms->writeBool(arg.Error);
    comms->writeUint(3702945584U);
    comms->writeString(arg.Value);
    comms->writeUint(3396206656U);
    uipcEncodeStruct(comms, arg.ExpValue);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::BurstCellInfo &arg)
{
    arg.Readonly = false;
    arg.Error = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 3307776430U:
            arg.Readonly = comms->readBool();
            break;
        case 2619118453U:
            arg.Error = comms->readBool();
            break;
        case 3702945584U:
            arg.Value = comms->readString();
            break;
        case 3396206656U:
            uipcDecodeStruct(comms, arg.ExpValue);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::BurstDataRow::BurstDataRow()
    : RowName()
    , StatusMessage()
    , PatternName()
    , Action()
    , RowExec()
    , StartLabel()
    , EndLabel()
    , Grafic()
    , LebelsList()
{
}

LTXC::UBI::BurstDataRow::BurstDataRow(const BurstDataRow& rhs)
    : RowName(rhs.RowName)
    , StatusMessage(rhs.StatusMessage)
    , PatternName(rhs.PatternName)
    , Action(rhs.Action)
    , RowExec(rhs.RowExec)
    , StartLabel(rhs.StartLabel)
    , EndLabel(rhs.EndLabel)
    , Grafic(rhs.Grafic)
    , LebelsList(rhs.LebelsList)
{
}

LTXC::UBI::BurstDataRow::BurstDataRow(const std::string &RowName, const std::string &StatusMessage, const LTXC::UBI::BurstCellInfo &PatternName, const LTXC::UBI::BurstCellInfo &Action, const LTXC::UBI::BurstCellInfo &RowExec, const LTXC::UBI::BurstCellInfo &StartLabel, const LTXC::UBI::BurstCellInfo &EndLabel, LTXC::UBI::PS_BURST_ACTION Grafic, const std::vector<std::string> &LebelsList)
    : RowName(RowName)
    , StatusMessage(StatusMessage)
    , PatternName(PatternName)
    , Action(Action)
    , RowExec(RowExec)
    , StartLabel(StartLabel)
    , EndLabel(EndLabel)
    , Grafic(Grafic)
    , LebelsList(LebelsList)
{
}

LTXC::UBI::BurstDataRow& LTXC::UBI::BurstDataRow::operator=(const BurstDataRow& rhs)
{
    RowName = rhs.RowName.c_str();
    StatusMessage = rhs.StatusMessage.c_str();
    PatternName = rhs.PatternName;
    Action = rhs.Action;
    RowExec = rhs.RowExec;
    StartLabel = rhs.StartLabel;
    EndLabel = rhs.EndLabel;
    Grafic = rhs.Grafic;
    LebelsList = rhs.LebelsList;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::BurstDataRow &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(9);
    comms->writeUint(1143187604U);
    comms->writeString(arg.RowName);
    comms->writeUint(2382826968U);
    comms->writeString(arg.StatusMessage);
    comms->writeUint(3464103605U);
    uipcEncodeStruct(comms, arg.PatternName);
    comms->writeUint(1080068516U);
    uipcEncodeStruct(comms, arg.Action);
    comms->writeUint(2708445271U);
    uipcEncodeStruct(comms, arg.RowExec);
    comms->writeUint(3802620389U);
    uipcEncodeStruct(comms, arg.StartLabel);
    comms->writeUint(1173873125U);
    uipcEncodeStruct(comms, arg.EndLabel);
    comms->writeUint(2412375840U);
    uipcEncodeEnum(comms, arg.Grafic);
    comms->writeUint(1044533811U);
    comms->writeArrayOfString(arg.LebelsList);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::BurstDataRow &arg)
{
    arg.Grafic = LTXC::UBI::PS_BURST_ACTION::PS_ACTION_NOACTION;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1143187604U:
            arg.RowName = comms->readString();
            break;
        case 2382826968U:
            arg.StatusMessage = comms->readString();
            break;
        case 3464103605U:
            uipcDecodeStruct(comms, arg.PatternName);
            break;
        case 1080068516U:
            uipcDecodeStruct(comms, arg.Action);
            break;
        case 2708445271U:
            uipcDecodeStruct(comms, arg.RowExec);
            break;
        case 3802620389U:
            uipcDecodeStruct(comms, arg.StartLabel);
            break;
        case 1173873125U:
            uipcDecodeStruct(comms, arg.EndLabel);
            break;
        case 2412375840U:
            uipcDecodeEnum(comms, arg.Grafic);
            break;
        case 1044533811U:
            arg.LebelsList = comms->readArrayOfString();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::ExecModiffiersData::ExecModiffiersData()
    : ExecRows()
    , IgnorCount()
    , SingleRowExec()
    , StopCount()
{
}

LTXC::UBI::ExecModiffiersData::ExecModiffiersData(const ExecModiffiersData& rhs)
    : ExecRows(rhs.ExecRows)
    , IgnorCount(rhs.IgnorCount)
    , SingleRowExec(rhs.SingleRowExec)
    , StopCount(rhs.StopCount)
{
}

LTXC::UBI::ExecModiffiersData::ExecModiffiersData(int32_t ExecRows, const LTXC::UBI::ExpressionValue &IgnorCount, const LTXC::UBI::ExpressionValue &SingleRowExec, const LTXC::UBI::ExpressionValue &StopCount)
    : ExecRows(ExecRows)
    , IgnorCount(IgnorCount)
    , SingleRowExec(SingleRowExec)
    , StopCount(StopCount)
{
}

LTXC::UBI::ExecModiffiersData& LTXC::UBI::ExecModiffiersData::operator=(const ExecModiffiersData& rhs)
{
    ExecRows = rhs.ExecRows;
    IgnorCount = rhs.IgnorCount;
    SingleRowExec = rhs.SingleRowExec;
    StopCount = rhs.StopCount;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::ExecModiffiersData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(4);
    comms->writeUint(3599669851U);
    comms->writeInt(arg.ExecRows);
    comms->writeUint(3311932997U);
    uipcEncodeStruct(comms, arg.IgnorCount);
    comms->writeUint(554267349U);
    uipcEncodeStruct(comms, arg.SingleRowExec);
    comms->writeUint(1898601409U);
    uipcEncodeStruct(comms, arg.StopCount);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::ExecModiffiersData &arg)
{
    arg.ExecRows = 0;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 3599669851U:
            arg.ExecRows = comms->readInt();
            break;
        case 3311932997U:
            uipcDecodeStruct(comms, arg.IgnorCount);
            break;
        case 554267349U:
            uipcDecodeStruct(comms, arg.SingleRowExec);
            break;
        case 1898601409U:
            uipcDecodeStruct(comms, arg.StopCount);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::BurstData::BurstData()
    : Name()
    , Inherited()
    , BurstRows()
    , ExecModif()
{
}

LTXC::UBI::BurstData::BurstData(const BurstData& rhs)
    : Name(rhs.Name)
    , Inherited(rhs.Inherited)
    , BurstRows(rhs.BurstRows)
    , ExecModif(rhs.ExecModif)
{
}

LTXC::UBI::BurstData::BurstData(const std::string &Name, bool Inherited, const std::vector<LTXC::UBI::BurstDataRow> &BurstRows, const LTXC::UBI::ExecModiffiersData &ExecModif)
    : Name(Name)
    , Inherited(Inherited)
    , BurstRows(BurstRows)
    , ExecModif(ExecModif)
{
}

LTXC::UBI::BurstData& LTXC::UBI::BurstData::operator=(const BurstData& rhs)
{
    Name = rhs.Name.c_str();
    Inherited = rhs.Inherited;
    BurstRows = rhs.BurstRows;
    ExecModif = rhs.ExecModif;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::BurstData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(4);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(1973976601U);
    comms->writeBool(arg.Inherited);
    comms->writeUint(2201214010U);
    comms->writeArrayHeader(arg.BurstRows.size(), 's');
    for (size_t i1 = 0; i1 != arg.BurstRows.size(); ++i1)
        uipcEncodeStruct(comms, arg.BurstRows[i1]);
    comms->writeUint(3326200487U);
    uipcEncodeStruct(comms, arg.ExecModif);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::BurstData &arg)
{
    arg.Inherited = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 4262580536U:
            arg.Name = comms->readString();
            break;
        case 1973976601U:
            arg.Inherited = comms->readBool();
            break;
        case 2201214010U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.BurstRows.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.BurstRows[i4]);
            }
            break;
        case 3326200487U:
            uipcDecodeStruct(comms, arg.ExecModif);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllBurstData::AllBurstData()
    : Data()
{
}

LTXC::UBI::AllBurstData::AllBurstData(const AllBurstData& rhs)
    : Data(rhs.Data)
{
}

LTXC::UBI::AllBurstData::AllBurstData(const std::vector<LTXC::UBI::BurstData> &Data)
    : Data(Data)
{
}

LTXC::UBI::AllBurstData& LTXC::UBI::AllBurstData::operator=(const AllBurstData& rhs)
{
    Data = rhs.Data;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllBurstData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(1);
    comms->writeUint(230775901U);
    comms->writeArrayHeader(arg.Data.size(), 's');
    for (size_t i1 = 0; i1 != arg.Data.size(); ++i1)
        uipcEncodeStruct(comms, arg.Data[i1]);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllBurstData &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 230775901U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Data.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Data[i4]);
            }
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::PatternBurstListRow::PatternBurstListRow()
    : BurstName()
    , PerSiteExecute()
    , IsInherited()
{
}

LTXC::UBI::PatternBurstListRow::PatternBurstListRow(const PatternBurstListRow& rhs)
    : BurstName(rhs.BurstName)
    , PerSiteExecute(rhs.PerSiteExecute)
    , IsInherited(rhs.IsInherited)
{
}

LTXC::UBI::PatternBurstListRow::PatternBurstListRow(const std::string &BurstName, bool PerSiteExecute, bool IsInherited)
    : BurstName(BurstName)
    , PerSiteExecute(PerSiteExecute)
    , IsInherited(IsInherited)
{
}

LTXC::UBI::PatternBurstListRow& LTXC::UBI::PatternBurstListRow::operator=(const PatternBurstListRow& rhs)
{
    BurstName = rhs.BurstName.c_str();
    PerSiteExecute = rhs.PerSiteExecute;
    IsInherited = rhs.IsInherited;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::PatternBurstListRow &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(3);
    comms->writeUint(3617281693U);
    comms->writeString(arg.BurstName);
    comms->writeUint(2034604761U);
    comms->writeBool(arg.PerSiteExecute);
    comms->writeUint(1214104234U);
    comms->writeBool(arg.IsInherited);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::PatternBurstListRow &arg)
{
    arg.PerSiteExecute = false;
    arg.IsInherited = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 3617281693U:
            arg.BurstName = comms->readString();
            break;
        case 2034604761U:
            arg.PerSiteExecute = comms->readBool();
            break;
        case 1214104234U:
            arg.IsInherited = comms->readBool();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllPatternBurstListData::AllPatternBurstListData()
    : Rows()
    , NamespaceBursts()
{
}

LTXC::UBI::AllPatternBurstListData::AllPatternBurstListData(const AllPatternBurstListData& rhs)
    : Rows(rhs.Rows)
    , NamespaceBursts(rhs.NamespaceBursts)
{
}

LTXC::UBI::AllPatternBurstListData::AllPatternBurstListData(const std::vector<LTXC::UBI::PatternBurstListRow> &Rows, const std::vector<std::string> &NamespaceBursts)
    : Rows(Rows)
    , NamespaceBursts(NamespaceBursts)
{
}

LTXC::UBI::AllPatternBurstListData& LTXC::UBI::AllPatternBurstListData::operator=(const AllPatternBurstListData& rhs)
{
    Rows = rhs.Rows;
    NamespaceBursts = rhs.NamespaceBursts;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllPatternBurstListData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(2864274335U);
    comms->writeArrayHeader(arg.Rows.size(), 's');
    for (size_t i1 = 0; i1 != arg.Rows.size(); ++i1)
        uipcEncodeStruct(comms, arg.Rows[i1]);
    comms->writeUint(597731757U);
    comms->writeArrayOfString(arg.NamespaceBursts);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllPatternBurstListData &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2864274335U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Rows.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Rows[i4]);
            }
            break;
        case 597731757U:
            arg.NamespaceBursts = comms->readArrayOfString();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllPatternSetupData::AllPatternSetupData()
    : PatternsList()
    , PinModes()
    , Timing()
    , Burst()
    , PatternBurstList()
{
}

LTXC::UBI::AllPatternSetupData::AllPatternSetupData(const AllPatternSetupData& rhs)
    : PatternsList(rhs.PatternsList)
    , PinModes(rhs.PinModes)
    , Timing(rhs.Timing)
    , Burst(rhs.Burst)
    , PatternBurstList(rhs.PatternBurstList)
{
}

LTXC::UBI::AllPatternSetupData::AllPatternSetupData(const std::vector<std::string> &PatternsList, const LTXC::UBI::AllPinModesData &PinModes, const LTXC::UBI::AllTimingData &Timing, const LTXC::UBI::AllBurstData &Burst, const LTXC::UBI::AllPatternBurstListData &PatternBurstList)
    : PatternsList(PatternsList)
    , PinModes(PinModes)
    , Timing(Timing)
    , Burst(Burst)
    , PatternBurstList(PatternBurstList)
{
}

LTXC::UBI::AllPatternSetupData& LTXC::UBI::AllPatternSetupData::operator=(const AllPatternSetupData& rhs)
{
    PatternsList = rhs.PatternsList;
    PinModes = rhs.PinModes;
    Timing = rhs.Timing;
    Burst = rhs.Burst;
    PatternBurstList = rhs.PatternBurstList;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllPatternSetupData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(5);
    comms->writeUint(785871218U);
    comms->writeArrayOfString(arg.PatternsList);
    comms->writeUint(1101720710U);
    uipcEncodeStruct(comms, arg.PinModes);
    comms->writeUint(337482717U);
    uipcEncodeStruct(comms, arg.Timing);
    comms->writeUint(3170865076U);
    uipcEncodeStruct(comms, arg.Burst);
    comms->writeUint(2755737522U);
    uipcEncodeStruct(comms, arg.PatternBurstList);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllPatternSetupData &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 785871218U:
            arg.PatternsList = comms->readArrayOfString();
            break;
        case 1101720710U:
            uipcDecodeStruct(comms, arg.PinModes);
            break;
        case 337482717U:
            uipcDecodeStruct(comms, arg.Timing);
            break;
        case 3170865076U:
            uipcDecodeStruct(comms, arg.Burst);
            break;
        case 2755737522U:
            uipcDecodeStruct(comms, arg.PatternBurstList);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

static LTXC::Uipc::ClassHierarchy uipcUBIPatternSetup(LTXC::UBI::UBIPatternSetup::uipcClassId, {LTXC::UBI::UBIBaseSymbol::uipcClassId});

LTXC::UBI::UBIPatternSetup::UBIPatternSetup() : LTXC::UBI::UBIBaseSymbol()
{
    oref->classId = LTXC::UBI::UBIPatternSetup::uipcClassId;
}

LTXC::UBI::UBIPatternSetup::UBIPatternSetup(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::UBI::UBIBaseSymbol(server.getNamedObject(LTXC::UBI::UBIPatternSetup::uipcClassId, name))
{
}

LTXC::UBI::UBIPatternSetup::UBIPatternSetup(const LTXC::Uipc::Object &obj) : LTXC::UBI::UBIBaseSymbol(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIPatternSetup::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIPatternSetup &LTXC::UBI::UBIPatternSetup::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIPatternSetup::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::UBI::UBIBaseSymbol::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIPatternSetup::~UBIPatternSetup()
{
}


LTXC::UBI::AllPinModesData LTXC::UBI::UBIPatternSetup::GetPinModes(const LTXC::UBI::GetDataContext &context)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 721277826U);
        comms->writeUint(1);
        comms->writeUint(3797779838U); //context
        uipcEncodeStruct(comms, context);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::UBI::AllPinModesData uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIPatternSetup::GetPinModes";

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


std::vector<std::string> LTXC::UBI::UBIPatternSetup::GetPinModesColumns()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2541467591U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        std::vector<std::string> uipcResult;
        uipcResult = comms->readArrayOfString();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIPatternSetup::GetPinModesColumns";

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


std::vector<std::string> LTXC::UBI::UBIPatternSetup::GetPinModesSelections(LTXC::UBI::PMODE_COL_TYPE colType)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2360077609U);
        comms->writeUint(1);
        comms->writeUint(2415561166U); //colType
        uipcEncodeEnum(comms, colType);
        comms->writeEndOfData();
        comms->checkExceptions();
        std::vector<std::string> uipcResult;
        uipcResult = comms->readArrayOfString();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIPatternSetup::GetPinModesSelections";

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


void LTXC::UBI::UBIPatternSetup::SetPinModesRowCell(int32_t mainRow, int32_t subRow, LTXC::UBI::PMODE_COL_TYPE colType, const std::string &value)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 8688770U);
        comms->writeUint(4);
        comms->writeUint(3091387009U); //mainRow
        comms->writeInt(mainRow);
        comms->writeUint(3746949074U); //subRow
        comms->writeInt(subRow);
        comms->writeUint(2415561166U); //colType
        uipcEncodeEnum(comms, colType);
        comms->writeUint(494360628U); //value
        comms->writeString(value);
        comms->writeEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIPatternSetup::SetPinModesRowCell";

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


void LTXC::UBI::UBIPatternSetup::InsertPinModesRow(int32_t row, const std::string &pinName)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4176337375U);
        comms->writeUint(2);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(2812843727U); //pinName
        comms->writeString(pinName);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIPatternSetup::InsertPinModesRow";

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


void LTXC::UBI::UBIPatternSetup::DeletePinModesRow(int32_t row)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2537190380U);
        comms->writeUint(1);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIPatternSetup::DeletePinModesRow";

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


void LTXC::UBI::UBIPatternSetup::PinModesDeepPaste(int32_t mainRow, const std::string &pinName, const std::vector<std::string> &values)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1384790650U);
        comms->writeUint(3);
        comms->writeUint(3091387009U); //mainRow
        comms->writeInt(mainRow);
        comms->writeUint(2812843727U); //pinName
        comms->writeString(pinName);
        comms->writeUint(984042726U); //values
        comms->writeArrayOfString(values);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIPatternSetup::PinModesDeepPaste";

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

LTXC::UBI::UBIPatternSetupServant::UBIPatternSetupServant() : UBIBaseSymbolServant()
{
    oref->classId = LTXC::UBI::UBIPatternSetupServant::uipcClassId;
}

LTXC::UBI::UBIPatternSetupServant::~UBIPatternSetupServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIPatternSetupServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    result.push_back(1202818133U);
    return result;
}

bool LTXC::UBI::UBIPatternSetupServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 721277826U: // GetPinModes
        {
            LTXC::UBI::GetDataContext context;

            LTXC::UBI::AllPinModesData uipcResult;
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
                uipcResult = GetPinModes(std::move(context));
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
    case 2541467591U: // GetPinModesColumns
        {

            std::vector<std::string> uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetPinModesColumns();
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeArrayOfString(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 2360077609U: // GetPinModesSelections
        {
            LTXC::UBI::PMODE_COL_TYPE colType = LTXC::UBI::PMODE_COL_TYPE::PS_PM_HASH_NAME;

            std::vector<std::string> uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2415561166U:
                    uipcDecodeEnum(comms, colType);
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetPinModesSelections(colType);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeArrayOfString(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 8688770U: // SetPinModesRowCell
        {
            int32_t mainRow = 0;
            int32_t subRow = 0;
            LTXC::UBI::PMODE_COL_TYPE colType = LTXC::UBI::PMODE_COL_TYPE::PS_PM_HASH_NAME;
            std::string value;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3091387009U:
                    mainRow = comms->readInt();
                    break;
                case 3746949074U:
                    subRow = comms->readInt();
                    break;
                case 2415561166U:
                    uipcDecodeEnum(comms, colType);
                    break;
                case 494360628U:
                    value = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetPinModesRowCell(mainRow, subRow, colType, std::move(value));
            }
            catch (std::exception &)
            {
            }
        }
    break;
    case 4176337375U: // InsertPinModesRow
        {
            int32_t row = 0;
            std::string pinName;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 2812843727U:
                    pinName = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                InsertPinModesRow(row, std::move(pinName));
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
    case 2537190380U: // DeletePinModesRow
        {
            int32_t row = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2217801435U:
                    row = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                DeletePinModesRow(row);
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
    case 1384790650U: // PinModesDeepPaste
        {
            int32_t mainRow = 0;
            std::string pinName;
            std::vector<std::string> values;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3091387009U:
                    mainRow = comms->readInt();
                    break;
                case 2812843727U:
                    pinName = comms->readString();
                    break;
                case 984042726U:
                    values = comms->readArrayOfString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                PinModesDeepPaste(mainRow, std::move(pinName), std::move(values));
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

void LTXC::UBI::UBIPatternSetupServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::UBI::AllPinModesData GetPinModes(const LTXC::UBI::GetDataContext &)");
    methods.push_back("std::vector<std::string> GetPinModesColumns()");
    methods.push_back("std::vector<std::string> GetPinModesSelections(LTXC::UBI::PMODE_COL_TYPE )");
    methods.push_back("void SetPinModesRowCell(int32_t , int32_t , LTXC::UBI::PMODE_COL_TYPE , const std::string &)");
    methods.push_back("void InsertPinModesRow(int32_t , const std::string &)");
    methods.push_back("void DeletePinModesRow(int32_t )");
    methods.push_back("void PinModesDeepPaste(int32_t , const std::string &, const std::vector<std::string> &)");
UBIBaseSymbolServant::uipcGetInterfaceMethods(methods);
}

