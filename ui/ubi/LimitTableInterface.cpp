#include "LimitTableInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitIncrementType arg)
{
    switch (arg)
    {
    case LTXC::UBI::LimitIncrementType::NO_INC:
        comms->writeUint(859430461U);
        break;
    case LTXC::UBI::LimitIncrementType::INC_BY_TESTNUM:
        comms->writeUint(457846326U);
        break;
    case LTXC::UBI::LimitIncrementType::INC_BY_LIMITSTRUCT:
        comms->writeUint(263680710U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitIncrementType &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 859430461U:
        result = LTXC::UBI::LimitIncrementType::NO_INC;
        break;
    case 457846326U:
        result = LTXC::UBI::LimitIncrementType::INC_BY_TESTNUM;
        break;
    case 263680710U:
        result = LTXC::UBI::LimitIncrementType::INC_BY_LIMITSTRUCT;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitColumnType arg)
{
    switch (arg)
    {
    case LTXC::UBI::LimitColumnType::TESTNUM:
        comms->writeUint(2602209309U);
        break;
    case LTXC::UBI::LimitColumnType::NAME:
        comms->writeUint(1756795826U);
        break;
    case LTXC::UBI::LimitColumnType::LOWLIMIT:
        comms->writeUint(4130924761U);
        break;
    case LTXC::UBI::LimitColumnType::HIGHLIMIT:
        comms->writeUint(2580968012U);
        break;
    case LTXC::UBI::LimitColumnType::BIN:
        comms->writeUint(1015027815U);
        break;
    case LTXC::UBI::LimitColumnType::UNITS:
        comms->writeUint(518305529U);
        break;
    case LTXC::UBI::LimitColumnType::DLOGTEXT:
        comms->writeUint(1943643644U);
        break;
    case LTXC::UBI::LimitColumnType::SIMVALUE:
        comms->writeUint(4041174989U);
        break;
    case LTXC::UBI::LimitColumnType::INCREMENTBY:
        comms->writeUint(1133351692U);
        break;
    case LTXC::UBI::LimitColumnType::ARRAYEND:
        comms->writeUint(3482703232U);
        break;
    case LTXC::UBI::LimitColumnType::QA_LOWLIMIT:
        comms->writeUint(2638112385U);
        break;
    case LTXC::UBI::LimitColumnType::QA_HIGHLIMIT:
        comms->writeUint(4228754692U);
        break;
    case LTXC::UBI::LimitColumnType::QA_BIN:
        comms->writeUint(1127011721U);
        break;
    case LTXC::UBI::LimitColumnType::SKIP_ENABLE:
        comms->writeUint(2895218509U);
        break;
    case LTXC::UBI::LimitColumnType::SAMPLE_ENABLE:
        comms->writeUint(2330345425U);
        break;
    case LTXC::UBI::LimitColumnType::SAMPLE_STARTAFTER:
        comms->writeUint(653661364U);
        break;
    case LTXC::UBI::LimitColumnType::SAMPLE_INTERVAL:
        comms->writeUint(3785774455U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitColumnType &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 2602209309U:
        result = LTXC::UBI::LimitColumnType::TESTNUM;
        break;
    case 1756795826U:
        result = LTXC::UBI::LimitColumnType::NAME;
        break;
    case 4130924761U:
        result = LTXC::UBI::LimitColumnType::LOWLIMIT;
        break;
    case 2580968012U:
        result = LTXC::UBI::LimitColumnType::HIGHLIMIT;
        break;
    case 1015027815U:
        result = LTXC::UBI::LimitColumnType::BIN;
        break;
    case 518305529U:
        result = LTXC::UBI::LimitColumnType::UNITS;
        break;
    case 1943643644U:
        result = LTXC::UBI::LimitColumnType::DLOGTEXT;
        break;
    case 4041174989U:
        result = LTXC::UBI::LimitColumnType::SIMVALUE;
        break;
    case 1133351692U:
        result = LTXC::UBI::LimitColumnType::INCREMENTBY;
        break;
    case 3482703232U:
        result = LTXC::UBI::LimitColumnType::ARRAYEND;
        break;
    case 2638112385U:
        result = LTXC::UBI::LimitColumnType::QA_LOWLIMIT;
        break;
    case 4228754692U:
        result = LTXC::UBI::LimitColumnType::QA_HIGHLIMIT;
        break;
    case 1127011721U:
        result = LTXC::UBI::LimitColumnType::QA_BIN;
        break;
    case 2895218509U:
        result = LTXC::UBI::LimitColumnType::SKIP_ENABLE;
        break;
    case 2330345425U:
        result = LTXC::UBI::LimitColumnType::SAMPLE_ENABLE;
        break;
    case 653661364U:
        result = LTXC::UBI::LimitColumnType::SAMPLE_STARTAFTER;
        break;
    case 3785774455U:
        result = LTXC::UBI::LimitColumnType::SAMPLE_INTERVAL;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitBinPriority arg)
{
    switch (arg)
    {
    case LTXC::UBI::LimitBinPriority::SOFT_BIN:
        comms->writeUint(1224044583U);
        break;
    case LTXC::UBI::LimitBinPriority::EXECUTION_ORDER:
        comms->writeUint(3414914168U);
        break;
    case LTXC::UBI::LimitBinPriority::UNDEFINED:
        comms->writeUint(3122540192U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitBinPriority &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 1224044583U:
        result = LTXC::UBI::LimitBinPriority::SOFT_BIN;
        break;
    case 3414914168U:
        result = LTXC::UBI::LimitBinPriority::EXECUTION_ORDER;
        break;
    case 3122540192U:
        result = LTXC::UBI::LimitBinPriority::UNDEFINED;
        break;
    }
}

LTXC::UBI::LimitFileHeader::LimitFileHeader()
    : Name()
    , FileType()
    , Revision()
    , Date()
    , Comment()
    , QAEnable()
    , QASubFlow()
    , QABin()
    , QASampleBin()
    , QAStartAfter()
    , QAInterval()
    , QAStopAfter()
    , QARetestCount()
    , QAKeepProductionPassBin()
    , QALimitsRequired()
    , DowngradingEnable()
    , SkippingEnable()
    , SamplingEnable()
    , BinPriority()
{
}

LTXC::UBI::LimitFileHeader::LimitFileHeader(const LimitFileHeader& rhs)
    : Name(rhs.Name)
    , FileType(rhs.FileType)
    , Revision(rhs.Revision)
    , Date(rhs.Date)
    , Comment(rhs.Comment)
    , QAEnable(rhs.QAEnable)
    , QASubFlow(rhs.QASubFlow)
    , QABin(rhs.QABin)
    , QASampleBin(rhs.QASampleBin)
    , QAStartAfter(rhs.QAStartAfter)
    , QAInterval(rhs.QAInterval)
    , QAStopAfter(rhs.QAStopAfter)
    , QARetestCount(rhs.QARetestCount)
    , QAKeepProductionPassBin(rhs.QAKeepProductionPassBin)
    , QALimitsRequired(rhs.QALimitsRequired)
    , DowngradingEnable(rhs.DowngradingEnable)
    , SkippingEnable(rhs.SkippingEnable)
    , SamplingEnable(rhs.SamplingEnable)
    , BinPriority(rhs.BinPriority)
{
}

LTXC::UBI::LimitFileHeader::LimitFileHeader(const std::string &Name, const std::string &FileType, const std::string &Revision, const std::string &Date, const std::string &Comment, bool QAEnable, const LTXC::UBI::UBIReference &QASubFlow, const LTXC::UBI::UBIReference &QABin, const LTXC::UBI::UBIReference &QASampleBin, int32_t QAStartAfter, int32_t QAInterval, int32_t QAStopAfter, int32_t QARetestCount, bool QAKeepProductionPassBin, bool QALimitsRequired, bool DowngradingEnable, bool SkippingEnable, bool SamplingEnable, LTXC::UBI::LimitBinPriority BinPriority)
    : Name(Name)
    , FileType(FileType)
    , Revision(Revision)
    , Date(Date)
    , Comment(Comment)
    , QAEnable(QAEnable)
    , QASubFlow(QASubFlow)
    , QABin(QABin)
    , QASampleBin(QASampleBin)
    , QAStartAfter(QAStartAfter)
    , QAInterval(QAInterval)
    , QAStopAfter(QAStopAfter)
    , QARetestCount(QARetestCount)
    , QAKeepProductionPassBin(QAKeepProductionPassBin)
    , QALimitsRequired(QALimitsRequired)
    , DowngradingEnable(DowngradingEnable)
    , SkippingEnable(SkippingEnable)
    , SamplingEnable(SamplingEnable)
    , BinPriority(BinPriority)
{
}

LTXC::UBI::LimitFileHeader& LTXC::UBI::LimitFileHeader::operator=(const LimitFileHeader& rhs)
{
    Name = rhs.Name.c_str();
    FileType = rhs.FileType.c_str();
    Revision = rhs.Revision.c_str();
    Date = rhs.Date.c_str();
    Comment = rhs.Comment.c_str();
    QAEnable = rhs.QAEnable;
    QASubFlow = rhs.QASubFlow;
    QABin = rhs.QABin;
    QASampleBin = rhs.QASampleBin;
    QAStartAfter = rhs.QAStartAfter;
    QAInterval = rhs.QAInterval;
    QAStopAfter = rhs.QAStopAfter;
    QARetestCount = rhs.QARetestCount;
    QAKeepProductionPassBin = rhs.QAKeepProductionPassBin;
    QALimitsRequired = rhs.QALimitsRequired;
    DowngradingEnable = rhs.DowngradingEnable;
    SkippingEnable = rhs.SkippingEnable;
    SamplingEnable = rhs.SamplingEnable;
    BinPriority = rhs.BinPriority;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitFileHeader &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(19);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3081899298U);
    comms->writeString(arg.FileType);
    comms->writeUint(2484434842U);
    comms->writeString(arg.Revision);
    comms->writeUint(179083332U);
    comms->writeString(arg.Date);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(1528577627U);
    comms->writeBool(arg.QAEnable);
    comms->writeUint(528576207U);
    uipcEncodeStruct(comms, arg.QASubFlow);
    comms->writeUint(2379410209U);
    uipcEncodeStruct(comms, arg.QABin);
    comms->writeUint(671316614U);
    uipcEncodeStruct(comms, arg.QASampleBin);
    comms->writeUint(1292042521U);
    comms->writeInt(arg.QAStartAfter);
    comms->writeUint(4180132016U);
    comms->writeInt(arg.QAInterval);
    comms->writeUint(946969306U);
    comms->writeInt(arg.QAStopAfter);
    comms->writeUint(2650791204U);
    comms->writeInt(arg.QARetestCount);
    comms->writeUint(83720606U);
    comms->writeBool(arg.QAKeepProductionPassBin);
    comms->writeUint(3431400384U);
    comms->writeBool(arg.QALimitsRequired);
    comms->writeUint(1187570433U);
    comms->writeBool(arg.DowngradingEnable);
    comms->writeUint(3758483508U);
    comms->writeBool(arg.SkippingEnable);
    comms->writeUint(3838759947U);
    comms->writeBool(arg.SamplingEnable);
    comms->writeUint(2718041430U);
    uipcEncodeEnum(comms, arg.BinPriority);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitFileHeader &arg)
{
    arg.QAEnable = false;
    arg.QAStartAfter = 0;
    arg.QAInterval = 0;
    arg.QAStopAfter = 0;
    arg.QARetestCount = 0;
    arg.QAKeepProductionPassBin = false;
    arg.QALimitsRequired = false;
    arg.DowngradingEnable = false;
    arg.SkippingEnable = false;
    arg.SamplingEnable = false;
    arg.BinPriority = LTXC::UBI::LimitBinPriority::SOFT_BIN;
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
        case 3081899298U:
            arg.FileType = comms->readString();
            break;
        case 2484434842U:
            arg.Revision = comms->readString();
            break;
        case 179083332U:
            arg.Date = comms->readString();
            break;
        case 1539927024U:
            arg.Comment = comms->readString();
            break;
        case 1528577627U:
            arg.QAEnable = comms->readBool();
            break;
        case 528576207U:
            uipcDecodeStruct(comms, arg.QASubFlow);
            break;
        case 2379410209U:
            uipcDecodeStruct(comms, arg.QABin);
            break;
        case 671316614U:
            uipcDecodeStruct(comms, arg.QASampleBin);
            break;
        case 1292042521U:
            arg.QAStartAfter = comms->readInt();
            break;
        case 4180132016U:
            arg.QAInterval = comms->readInt();
            break;
        case 946969306U:
            arg.QAStopAfter = comms->readInt();
            break;
        case 2650791204U:
            arg.QARetestCount = comms->readInt();
            break;
        case 83720606U:
            arg.QAKeepProductionPassBin = comms->readBool();
            break;
        case 3431400384U:
            arg.QALimitsRequired = comms->readBool();
            break;
        case 1187570433U:
            arg.DowngradingEnable = comms->readBool();
            break;
        case 3758483508U:
            arg.SkippingEnable = comms->readBool();
            break;
        case 3838759947U:
            arg.SamplingEnable = comms->readBool();
            break;
        case 2718041430U:
            uipcDecodeEnum(comms, arg.BinPriority);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::LimitColumn::LimitColumn()
    : Type()
    , LimitSetId()
{
}

LTXC::UBI::LimitColumn::LimitColumn(const LimitColumn& rhs)
    : Type(rhs.Type)
    , LimitSetId(rhs.LimitSetId)
{
}

LTXC::UBI::LimitColumn::LimitColumn(LTXC::UBI::LimitColumnType Type, int32_t LimitSetId)
    : Type(Type)
    , LimitSetId(LimitSetId)
{
}

LTXC::UBI::LimitColumn& LTXC::UBI::LimitColumn::operator=(const LimitColumn& rhs)
{
    Type = rhs.Type;
    LimitSetId = rhs.LimitSetId;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitColumn &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(753727511U);
    uipcEncodeEnum(comms, arg.Type);
    comms->writeUint(426272903U);
    comms->writeInt(arg.LimitSetId);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitColumn &arg)
{
    arg.Type = LTXC::UBI::LimitColumnType::TESTNUM;
    arg.LimitSetId = 0;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 753727511U:
            uipcDecodeEnum(comms, arg.Type);
            break;
        case 426272903U:
            arg.LimitSetId = comms->readInt();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::LimitSet::LimitSet()
    : LowLimit()
    , HighLimit()
    , Bin()
{
}

LTXC::UBI::LimitSet::LimitSet(const LimitSet& rhs)
    : LowLimit(rhs.LowLimit)
    , HighLimit(rhs.HighLimit)
    , Bin(rhs.Bin)
{
}

LTXC::UBI::LimitSet::LimitSet(const LTXC::UBI::ExpressionValue &LowLimit, const LTXC::UBI::ExpressionValue &HighLimit, const LTXC::UBI::UBIReference &Bin)
    : LowLimit(LowLimit)
    , HighLimit(HighLimit)
    , Bin(Bin)
{
}

LTXC::UBI::LimitSet& LTXC::UBI::LimitSet::operator=(const LimitSet& rhs)
{
    LowLimit = rhs.LowLimit;
    HighLimit = rhs.HighLimit;
    Bin = rhs.Bin;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitSet &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(3);
    comms->writeUint(146553287U);
    uipcEncodeStruct(comms, arg.LowLimit);
    comms->writeUint(2653208836U);
    uipcEncodeStruct(comms, arg.HighLimit);
    comms->writeUint(2456427533U);
    uipcEncodeStruct(comms, arg.Bin);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitSet &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 146553287U:
            uipcDecodeStruct(comms, arg.LowLimit);
            break;
        case 2653208836U:
            uipcDecodeStruct(comms, arg.HighLimit);
            break;
        case 2456427533U:
            uipcDecodeStruct(comms, arg.Bin);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::LimitStruct::LimitStruct()
    : TestNumber()
    , Name()
    , Units()
    , DlogText()
    , IncrementBy()
    , ArrayEnd()
    , SimValue()
    , LimitSets()
    , QALimitSet()
    , SkippingEnable()
    , SamplingEnable()
    , SamplingStartAfter()
    , SamplingInterval()
{
}

LTXC::UBI::LimitStruct::LimitStruct(const LimitStruct& rhs)
    : TestNumber(rhs.TestNumber)
    , Name(rhs.Name)
    , Units(rhs.Units)
    , DlogText(rhs.DlogText)
    , IncrementBy(rhs.IncrementBy)
    , ArrayEnd(rhs.ArrayEnd)
    , SimValue(rhs.SimValue)
    , LimitSets(rhs.LimitSets)
    , QALimitSet(rhs.QALimitSet)
    , SkippingEnable(rhs.SkippingEnable)
    , SamplingEnable(rhs.SamplingEnable)
    , SamplingStartAfter(rhs.SamplingStartAfter)
    , SamplingInterval(rhs.SamplingInterval)
{
}

LTXC::UBI::LimitStruct::LimitStruct(int32_t TestNumber, const std::string &Name, const std::string &Units, const std::string &DlogText, LTXC::UBI::LimitIncrementType IncrementBy, bool ArrayEnd, const LTXC::UBI::ExpressionValue &SimValue, const std::vector<LTXC::UBI::LimitSet> &LimitSets, const LTXC::UBI::LimitSet &QALimitSet, bool SkippingEnable, bool SamplingEnable, int32_t SamplingStartAfter, int32_t SamplingInterval)
    : TestNumber(TestNumber)
    , Name(Name)
    , Units(Units)
    , DlogText(DlogText)
    , IncrementBy(IncrementBy)
    , ArrayEnd(ArrayEnd)
    , SimValue(SimValue)
    , LimitSets(LimitSets)
    , QALimitSet(QALimitSet)
    , SkippingEnable(SkippingEnable)
    , SamplingEnable(SamplingEnable)
    , SamplingStartAfter(SamplingStartAfter)
    , SamplingInterval(SamplingInterval)
{
}

LTXC::UBI::LimitStruct& LTXC::UBI::LimitStruct::operator=(const LimitStruct& rhs)
{
    TestNumber = rhs.TestNumber;
    Name = rhs.Name.c_str();
    Units = rhs.Units.c_str();
    DlogText = rhs.DlogText.c_str();
    IncrementBy = rhs.IncrementBy;
    ArrayEnd = rhs.ArrayEnd;
    SimValue = rhs.SimValue;
    LimitSets = rhs.LimitSets;
    QALimitSet = rhs.QALimitSet;
    SkippingEnable = rhs.SkippingEnable;
    SamplingEnable = rhs.SamplingEnable;
    SamplingStartAfter = rhs.SamplingStartAfter;
    SamplingInterval = rhs.SamplingInterval;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitStruct &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(13);
    comms->writeUint(1602704165U);
    comms->writeInt(arg.TestNumber);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(678517581U);
    comms->writeString(arg.Units);
    comms->writeUint(3970888920U);
    comms->writeString(arg.DlogText);
    comms->writeUint(3717638801U);
    uipcEncodeEnum(comms, arg.IncrementBy);
    comms->writeUint(3365760378U);
    comms->writeBool(arg.ArrayEnd);
    comms->writeUint(240893651U);
    uipcEncodeStruct(comms, arg.SimValue);
    comms->writeUint(3443023718U);
    comms->writeArrayHeader(arg.LimitSets.size(), 's');
    for (size_t i1 = 0; i1 != arg.LimitSets.size(); ++i1)
        uipcEncodeStruct(comms, arg.LimitSets[i1]);
    comms->writeUint(4188326029U);
    uipcEncodeStruct(comms, arg.QALimitSet);
    comms->writeUint(3758483508U);
    comms->writeBool(arg.SkippingEnable);
    comms->writeUint(3838759947U);
    comms->writeBool(arg.SamplingEnable);
    comms->writeUint(3400225357U);
    comms->writeInt(arg.SamplingStartAfter);
    comms->writeUint(54733136U);
    comms->writeInt(arg.SamplingInterval);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitStruct &arg)
{
    arg.TestNumber = 0;
    arg.IncrementBy = LTXC::UBI::LimitIncrementType::NO_INC;
    arg.ArrayEnd = false;
    arg.SkippingEnable = false;
    arg.SamplingEnable = false;
    arg.SamplingStartAfter = 0;
    arg.SamplingInterval = 0;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1602704165U:
            arg.TestNumber = comms->readInt();
            break;
        case 4262580536U:
            arg.Name = comms->readString();
            break;
        case 678517581U:
            arg.Units = comms->readString();
            break;
        case 3970888920U:
            arg.DlogText = comms->readString();
            break;
        case 3717638801U:
            uipcDecodeEnum(comms, arg.IncrementBy);
            break;
        case 3365760378U:
            arg.ArrayEnd = comms->readBool();
            break;
        case 240893651U:
            uipcDecodeStruct(comms, arg.SimValue);
            break;
        case 3443023718U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.LimitSets.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.LimitSets[i4]);
            }
            break;
        case 4188326029U:
            uipcDecodeStruct(comms, arg.QALimitSet);
            break;
        case 3758483508U:
            arg.SkippingEnable = comms->readBool();
            break;
        case 3838759947U:
            arg.SamplingEnable = comms->readBool();
            break;
        case 3400225357U:
            arg.SamplingStartAfter = comms->readInt();
            break;
        case 54733136U:
            arg.SamplingInterval = comms->readInt();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::LimitGroup::LimitGroup()
    : Name()
    , Limits()
{
}

LTXC::UBI::LimitGroup::LimitGroup(const LimitGroup& rhs)
    : Name(rhs.Name)
    , Limits(rhs.Limits)
{
}

LTXC::UBI::LimitGroup::LimitGroup(const std::string &Name, const std::vector<LTXC::UBI::LimitStruct> &Limits)
    : Name(Name)
    , Limits(Limits)
{
}

LTXC::UBI::LimitGroup& LTXC::UBI::LimitGroup::operator=(const LimitGroup& rhs)
{
    Name = rhs.Name.c_str();
    Limits = rhs.Limits;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitGroup &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(1366244749U);
    comms->writeArrayHeader(arg.Limits.size(), 's');
    for (size_t i1 = 0; i1 != arg.Limits.size(); ++i1)
        uipcEncodeStruct(comms, arg.Limits[i1]);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitGroup &arg)
{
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
        case 1366244749U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Limits.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Limits[i4]);
            }
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllLimitTableData::AllLimitTableData()
    : CSVFile()
    , Groups()
    , Columns()
    , FileHeader()
    , LimitDefault()
{
}

LTXC::UBI::AllLimitTableData::AllLimitTableData(const AllLimitTableData& rhs)
    : BaseDataType(rhs)
    , CSVFile(rhs.CSVFile)
    , Groups(rhs.Groups)
    , Columns(rhs.Columns)
    , FileHeader(rhs.FileHeader)
    , LimitDefault(rhs.LimitDefault)
{
}

LTXC::UBI::AllLimitTableData::AllLimitTableData(const std::string &CSVFile, const std::vector<LTXC::UBI::LimitGroup> &Groups, const std::vector<LTXC::UBI::LimitColumn> &Columns, const LTXC::UBI::LimitFileHeader &FileHeader, const LTXC::UBI::LimitStruct &LimitDefault)
    : CSVFile(CSVFile)
    , Groups(Groups)
    , Columns(Columns)
    , FileHeader(FileHeader)
    , LimitDefault(LimitDefault)
{
}

LTXC::UBI::AllLimitTableData& LTXC::UBI::AllLimitTableData::operator=(const AllLimitTableData& rhs)
{
    BaseDataType::operator=(rhs);
    CSVFile = rhs.CSVFile.c_str();
    Groups = rhs.Groups;
    Columns = rhs.Columns;
    FileHeader = rhs.FileHeader;
    LimitDefault = rhs.LimitDefault;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllLimitTableData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(9);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(3627005594U);
    comms->writeString(arg.CSVFile);
    comms->writeUint(4156636230U);
    comms->writeArrayHeader(arg.Groups.size(), 's');
    for (size_t i1 = 0; i1 != arg.Groups.size(); ++i1)
        uipcEncodeStruct(comms, arg.Groups[i1]);
    comms->writeUint(1668544811U);
    comms->writeArrayHeader(arg.Columns.size(), 's');
    for (size_t i1 = 0; i1 != arg.Columns.size(); ++i1)
        uipcEncodeStruct(comms, arg.Columns[i1]);
    comms->writeUint(104395404U);
    uipcEncodeStruct(comms, arg.FileHeader);
    comms->writeUint(677991883U);
    uipcEncodeStruct(comms, arg.LimitDefault);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllLimitTableData &arg)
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
        case 3627005594U:
            arg.CSVFile = comms->readString();
            break;
        case 4156636230U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Groups.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Groups[i4]);
            }
            break;
        case 1668544811U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Columns.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Columns[i4]);
            }
            break;
        case 104395404U:
            uipcDecodeStruct(comms, arg.FileHeader);
            break;
        case 677991883U:
            uipcDecodeStruct(comms, arg.LimitDefault);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

static LTXC::Uipc::ClassHierarchy uipcUBILimitTable(LTXC::UBI::UBILimitTable::uipcClassId, {LTXC::UBI::UBIBaseSymbol::uipcClassId});

LTXC::UBI::UBILimitTable::UBILimitTable() : LTXC::UBI::UBIBaseSymbol()
{
    oref->classId = LTXC::UBI::UBILimitTable::uipcClassId;
}

LTXC::UBI::UBILimitTable::UBILimitTable(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::UBI::UBIBaseSymbol(server.getNamedObject(LTXC::UBI::UBILimitTable::uipcClassId, name))
{
}

LTXC::UBI::UBILimitTable::UBILimitTable(const LTXC::Uipc::Object &obj) : LTXC::UBI::UBIBaseSymbol(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBILimitTable::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBILimitTable &LTXC::UBI::UBILimitTable::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBILimitTable::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::UBI::UBIBaseSymbol::operator=(rhs);
    return *this;
}

LTXC::UBI::UBILimitTable::~UBILimitTable()
{
}


LTXC::UBI::AllLimitTableData LTXC::UBI::UBILimitTable::GetData(const LTXC::UBI::GetDataContext &context)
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
        LTXC::UBI::AllLimitTableData uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::GetData";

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


void LTXC::UBI::UBILimitTable::SetCSVFile(const std::string &file)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3389286232U);
        comms->writeUint(1);
        comms->writeUint(2359244304U); //file
        comms->writeString(file);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetCSVFile";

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


void LTXC::UBI::UBILimitTable::LoadCSVFile()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3452123003U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::LoadCSVFile";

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


void LTXC::UBI::UBILimitTable::SaveCSVFile(const std::string &file)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3926857955U);
        comms->writeUint(1);
        comms->writeUint(2359244304U); //file
        comms->writeString(file);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SaveCSVFile";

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


void LTXC::UBI::UBILimitTable::SetGroupName(int32_t group, const std::string &name)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3120687037U);
        comms->writeUint(2);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(1579384326U); //name
        comms->writeString(name);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetGroupName";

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


void LTXC::UBI::UBILimitTable::InsertGroup(int32_t group, const std::string &name)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3656311171U);
        comms->writeUint(2);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(1579384326U); //name
        comms->writeString(name);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::InsertGroup";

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


void LTXC::UBI::UBILimitTable::DeleteGroup(int32_t group)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 851001047U);
        comms->writeUint(1);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::DeleteGroup";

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


void LTXC::UBI::UBILimitTable::StartNewGroup(int32_t group, int32_t row, const std::string &name)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3410770698U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(1579384326U); //name
        comms->writeString(name);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::StartNewGroup";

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


void LTXC::UBI::UBILimitTable::SetTestNumber(int32_t group, int32_t row, int32_t testNum)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4180876295U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(2618435815U); //testNum
        comms->writeInt(testNum);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetTestNumber";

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


void LTXC::UBI::UBILimitTable::SetName(int32_t group, int32_t row, const std::string &name)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 74447510U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(1579384326U); //name
        comms->writeString(name);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetName";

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


void LTXC::UBI::UBILimitTable::SetUnits(int32_t group, int32_t row, const std::string &units)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 434482057U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(3920655433U); //units
        comms->writeString(units);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetUnits";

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


void LTXC::UBI::UBILimitTable::SetDlogText(int32_t group, int32_t row, const std::string &text)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2580970645U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(999008199U); //text
        comms->writeString(text);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetDlogText";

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


void LTXC::UBI::UBILimitTable::SetIncrementBy(int32_t group, int32_t row, LTXC::UBI::LimitIncrementType incBy)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 139484986U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(687797111U); //incBy
        uipcEncodeEnum(comms, incBy);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetIncrementBy";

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


void LTXC::UBI::UBILimitTable::SetArrayEnd(int32_t group, int32_t row, bool arrayEnd)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3185960247U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(837488428U); //arrayEnd
        comms->writeBool(arrayEnd);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetArrayEnd";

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


void LTXC::UBI::UBILimitTable::SetSimValue(int32_t group, int32_t row, const std::string &value)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2065905310U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(494360628U); //value
        comms->writeString(value);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetSimValue";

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


void LTXC::UBI::UBILimitTable::SetSkippingEnable(int32_t group, int32_t row, bool enable)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 786704413U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(4087400498U); //enable
        comms->writeBool(enable);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetSkippingEnable";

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


void LTXC::UBI::UBILimitTable::SetSamplingEnable(int32_t group, int32_t row, bool enable)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 707728418U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(4087400498U); //enable
        comms->writeBool(enable);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetSamplingEnable";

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


void LTXC::UBI::UBILimitTable::SetSamplingStartAfter(int32_t group, int32_t row, int32_t num)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3179743651U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(3695423342U); //num
        comms->writeInt(num);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetSamplingStartAfter";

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


void LTXC::UBI::UBILimitTable::SetSamplingInterval(int32_t group, int32_t row, int32_t num)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3697392362U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(3695423342U); //num
        comms->writeInt(num);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetSamplingInterval";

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


void LTXC::UBI::UBILimitTable::SetQALowLimit(int32_t group, int32_t row, const std::string &value)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3080666056U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(494360628U); //value
        comms->writeString(value);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetQALowLimit";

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


void LTXC::UBI::UBILimitTable::SetQAHighLimit(int32_t group, int32_t row, const std::string &value)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 237305751U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(494360628U); //value
        comms->writeString(value);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetQAHighLimit";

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


void LTXC::UBI::UBILimitTable::SetQABin(int32_t group, int32_t row, const LTXC::UBI::UBIBin &bin)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3158711269U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(2854705901U); //bin
        comms->writeObject(bin);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetQABin";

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


void LTXC::UBI::UBILimitTable::ClearQABin(int32_t group, int32_t row)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2491481885U);
        comms->writeUint(2);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::ClearQABin";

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


void LTXC::UBI::UBILimitTable::SetLowLimit(int32_t group, int32_t row, int32_t limitSet, const std::string &value)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2110042506U);
        comms->writeUint(4);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(424011766U); //limitSet
        comms->writeInt(limitSet);
        comms->writeUint(494360628U); //value
        comms->writeString(value);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetLowLimit";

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


void LTXC::UBI::UBILimitTable::SetHighLimit(int32_t group, int32_t row, int32_t limitSet, const std::string &value)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2520548513U);
        comms->writeUint(4);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(424011766U); //limitSet
        comms->writeInt(limitSet);
        comms->writeUint(494360628U); //value
        comms->writeString(value);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetHighLimit";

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


void LTXC::UBI::UBILimitTable::SetBin(int32_t group, int32_t row, int32_t limitSet, const LTXC::UBI::UBIBin &bin)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3816608019U);
        comms->writeUint(4);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(424011766U); //limitSet
        comms->writeInt(limitSet);
        comms->writeUint(2854705901U); //bin
        comms->writeObject(bin);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetBin";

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


void LTXC::UBI::UBILimitTable::ClearBin(int32_t group, int32_t row, int32_t limitSet)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3729805802U);
        comms->writeUint(3);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(424011766U); //limitSet
        comms->writeInt(limitSet);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::ClearBin";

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


void LTXC::UBI::UBILimitTable::InsertRow(int32_t group, int32_t row)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4036209257U);
        comms->writeUint(2);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::InsertRow";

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


void LTXC::UBI::UBILimitTable::DeleteRow(int32_t group, int32_t row)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2865068053U);
        comms->writeUint(2);
        comms->writeUint(1841317061U); //group
        comms->writeInt(group);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::DeleteRow";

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


void LTXC::UBI::UBILimitTable::AddLimitSet()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 550721960U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::AddLimitSet";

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


void LTXC::UBI::UBILimitTable::AddQALimitSet()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3189251226U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::AddQALimitSet";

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


void LTXC::UBI::UBILimitTable::AddSkippingCol()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3943009183U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::AddSkippingCol";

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


void LTXC::UBI::UBILimitTable::AddSamplingCols()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3137706191U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::AddSamplingCols";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderName(const std::string &name)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3754141410U);
        comms->writeUint(1);
        comms->writeUint(1579384326U); //name
        comms->writeString(name);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderName";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderFileType(const std::string &type)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1350737353U);
        comms->writeUint(1);
        comms->writeUint(2363381545U); //type
        comms->writeString(type);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderFileType";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderRevision(const std::string &revision)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1931863921U);
        comms->writeUint(1);
        comms->writeUint(1835210188U); //revision
        comms->writeString(revision);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderRevision";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderDate(const std::string &date)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 729739166U);
        comms->writeUint(1);
        comms->writeUint(2862495610U); //date
        comms->writeString(date);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderDate";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderComment(const std::string &comment)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3547629566U);
        comms->writeUint(1);
        comms->writeUint(2490651244U); //comment
        comms->writeString(comment);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderComment";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQAEnable(bool enable)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3157044912U);
        comms->writeUint(1);
        comms->writeUint(4087400498U); //enable
        comms->writeBool(enable);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQAEnable";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQAStartAfter(int32_t num)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1346780920U);
        comms->writeUint(1);
        comms->writeUint(3695423342U); //num
        comms->writeInt(num);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQAStartAfter";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQAInterval(int32_t num)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3030556387U);
        comms->writeUint(1);
        comms->writeUint(3695423342U); //num
        comms->writeInt(num);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQAInterval";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQAStopAfter(int32_t num)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3395166154U);
        comms->writeUint(1);
        comms->writeUint(3695423342U); //num
        comms->writeInt(num);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQAStopAfter";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQARetestCount(int32_t num)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1257196277U);
        comms->writeUint(1);
        comms->writeUint(3695423342U); //num
        comms->writeInt(num);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQARetestCount";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQAKeepProductionPassBin(bool keep)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 134594302U);
        comms->writeUint(1);
        comms->writeUint(3421521931U); //keep
        comms->writeBool(keep);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQAKeepProductionPassBin";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQALimitsRequired(bool required)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1669025961U);
        comms->writeUint(1);
        comms->writeUint(3768296713U); //required
        comms->writeBool(required);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQALimitsRequired";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderDowngradingEnable(bool enable)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1913243310U);
        comms->writeUint(1);
        comms->writeUint(4087400498U); //enable
        comms->writeBool(enable);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderDowngradingEnable";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderSkippingEnable(bool enable)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 285612769U);
        comms->writeUint(1);
        comms->writeUint(4087400498U); //enable
        comms->writeBool(enable);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderSkippingEnable";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderSamplingEnable(bool enable)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 365766366U);
        comms->writeUint(1);
        comms->writeUint(4087400498U); //enable
        comms->writeBool(enable);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderSamplingEnable";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderBinPriority(LTXC::UBI::LimitBinPriority priority)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1345159238U);
        comms->writeUint(1);
        comms->writeUint(1655102503U); //priority
        uipcEncodeEnum(comms, priority);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderBinPriority";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQASubFlow(const LTXC::UBI::UBISubFlow &subflow)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 683566511U);
        comms->writeUint(1);
        comms->writeUint(2339742971U); //subflow
        comms->writeObject(subflow);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQASubFlow";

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


void LTXC::UBI::UBILimitTable::ClearFileHeaderQASubFlow()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2669519235U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::ClearFileHeaderQASubFlow";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQABin(const LTXC::UBI::UBIBin &bin)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3958702748U);
        comms->writeUint(1);
        comms->writeUint(2854705901U); //bin
        comms->writeObject(bin);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQABin";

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


void LTXC::UBI::UBILimitTable::ClearFileHeaderQABin()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3475973981U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::ClearFileHeaderQABin";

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


void LTXC::UBI::UBILimitTable::SetFileHeaderQASampleBin(const LTXC::UBI::UBIBin &bin)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3660382102U);
        comms->writeUint(1);
        comms->writeUint(2854705901U); //bin
        comms->writeObject(bin);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::SetFileHeaderQASampleBin";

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


void LTXC::UBI::UBILimitTable::ClearFileHeaderQASampleBin()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2132026674U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBILimitTable::ClearFileHeaderQASampleBin";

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

LTXC::UBI::UBILimitTableServant::UBILimitTableServant() : UBIBaseSymbolServant()
{
    oref->classId = LTXC::UBI::UBILimitTableServant::uipcClassId;
}

LTXC::UBI::UBILimitTableServant::~UBILimitTableServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBILimitTableServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    result.push_back(1202818133U);
    return result;
}

bool LTXC::UBI::UBILimitTableServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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

            LTXC::UBI::AllLimitTableData uipcResult;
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
    case 3389286232U: // SetCSVFile
        {
            std::string file;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2359244304U:
                    file = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetCSVFile(std::move(file));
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
    case 3452123003U: // LoadCSVFile
        {

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                LoadCSVFile();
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
    case 3926857955U: // SaveCSVFile
        {
            std::string file;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2359244304U:
                    file = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SaveCSVFile(std::move(file));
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
    case 3120687037U: // SetGroupName
        {
            int32_t group = 0;
            std::string name;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 1579384326U:
                    name = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetGroupName(group, std::move(name));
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
    case 3656311171U: // InsertGroup
        {
            int32_t group = 0;
            std::string name;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 1579384326U:
                    name = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                InsertGroup(group, std::move(name));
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
    case 851001047U: // DeleteGroup
        {
            int32_t group = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                DeleteGroup(group);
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
    case 3410770698U: // StartNewGroup
        {
            int32_t group = 0;
            int32_t row = 0;
            std::string name;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 1579384326U:
                    name = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                StartNewGroup(group, row, std::move(name));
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
    case 4180876295U: // SetTestNumber
        {
            int32_t group = 0;
            int32_t row = 0;
            int32_t testNum = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 2618435815U:
                    testNum = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetTestNumber(group, row, testNum);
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
    case 74447510U: // SetName
        {
            int32_t group = 0;
            int32_t row = 0;
            std::string name;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 1579384326U:
                    name = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetName(group, row, std::move(name));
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
    case 434482057U: // SetUnits
        {
            int32_t group = 0;
            int32_t row = 0;
            std::string units;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 3920655433U:
                    units = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetUnits(group, row, std::move(units));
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
    case 2580970645U: // SetDlogText
        {
            int32_t group = 0;
            int32_t row = 0;
            std::string text;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 999008199U:
                    text = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetDlogText(group, row, std::move(text));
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
    case 139484986U: // SetIncrementBy
        {
            int32_t group = 0;
            int32_t row = 0;
            LTXC::UBI::LimitIncrementType incBy = LTXC::UBI::LimitIncrementType::NO_INC;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 687797111U:
                    uipcDecodeEnum(comms, incBy);
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetIncrementBy(group, row, incBy);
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
    case 3185960247U: // SetArrayEnd
        {
            int32_t group = 0;
            int32_t row = 0;
            bool arrayEnd = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 837488428U:
                    arrayEnd = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetArrayEnd(group, row, arrayEnd);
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
    case 2065905310U: // SetSimValue
        {
            int32_t group = 0;
            int32_t row = 0;
            std::string value;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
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
                SetSimValue(group, row, std::move(value));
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
    case 786704413U: // SetSkippingEnable
        {
            int32_t group = 0;
            int32_t row = 0;
            bool enable = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 4087400498U:
                    enable = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetSkippingEnable(group, row, enable);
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
    case 707728418U: // SetSamplingEnable
        {
            int32_t group = 0;
            int32_t row = 0;
            bool enable = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 4087400498U:
                    enable = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetSamplingEnable(group, row, enable);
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
    case 3179743651U: // SetSamplingStartAfter
        {
            int32_t group = 0;
            int32_t row = 0;
            int32_t num = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 3695423342U:
                    num = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetSamplingStartAfter(group, row, num);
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
    case 3697392362U: // SetSamplingInterval
        {
            int32_t group = 0;
            int32_t row = 0;
            int32_t num = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 3695423342U:
                    num = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetSamplingInterval(group, row, num);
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
    case 3080666056U: // SetQALowLimit
        {
            int32_t group = 0;
            int32_t row = 0;
            std::string value;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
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
                SetQALowLimit(group, row, std::move(value));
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
    case 237305751U: // SetQAHighLimit
        {
            int32_t group = 0;
            int32_t row = 0;
            std::string value;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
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
                SetQAHighLimit(group, row, std::move(value));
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
    case 3158711269U: // SetQABin
        {
            int32_t group = 0;
            int32_t row = 0;
            LTXC::UBI::UBIBin bin;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 2854705901U:
                    bin = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetQABin(group, row, bin);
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
    case 2491481885U: // ClearQABin
        {
            int32_t group = 0;
            int32_t row = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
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
                ClearQABin(group, row);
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
    case 2110042506U: // SetLowLimit
        {
            int32_t group = 0;
            int32_t row = 0;
            int32_t limitSet = 0;
            std::string value;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 424011766U:
                    limitSet = comms->readInt();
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
                SetLowLimit(group, row, limitSet, std::move(value));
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
    case 2520548513U: // SetHighLimit
        {
            int32_t group = 0;
            int32_t row = 0;
            int32_t limitSet = 0;
            std::string value;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 424011766U:
                    limitSet = comms->readInt();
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
                SetHighLimit(group, row, limitSet, std::move(value));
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
    case 3816608019U: // SetBin
        {
            int32_t group = 0;
            int32_t row = 0;
            int32_t limitSet = 0;
            LTXC::UBI::UBIBin bin;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 424011766U:
                    limitSet = comms->readInt();
                    break;
                case 2854705901U:
                    bin = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetBin(group, row, limitSet, bin);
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
    case 3729805802U: // ClearBin
        {
            int32_t group = 0;
            int32_t row = 0;
            int32_t limitSet = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 424011766U:
                    limitSet = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                ClearBin(group, row, limitSet);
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
    case 4036209257U: // InsertRow
        {
            int32_t group = 0;
            int32_t row = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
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
                InsertRow(group, row);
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
    case 2865068053U: // DeleteRow
        {
            int32_t group = 0;
            int32_t row = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1841317061U:
                    group = comms->readInt();
                    break;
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
                DeleteRow(group, row);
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
    case 550721960U: // AddLimitSet
        {

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                AddLimitSet();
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
    case 3189251226U: // AddQALimitSet
        {

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                AddQALimitSet();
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
    case 3943009183U: // AddSkippingCol
        {

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                AddSkippingCol();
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
    case 3137706191U: // AddSamplingCols
        {

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                AddSamplingCols();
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
    case 3754141410U: // SetFileHeaderName
        {
            std::string name;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1579384326U:
                    name = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderName(std::move(name));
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
    case 1350737353U: // SetFileHeaderFileType
        {
            std::string type;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2363381545U:
                    type = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderFileType(std::move(type));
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
    case 1931863921U: // SetFileHeaderRevision
        {
            std::string revision;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1835210188U:
                    revision = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderRevision(std::move(revision));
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
    case 729739166U: // SetFileHeaderDate
        {
            std::string date;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2862495610U:
                    date = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderDate(std::move(date));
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
    case 3547629566U: // SetFileHeaderComment
        {
            std::string comment;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2490651244U:
                    comment = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderComment(std::move(comment));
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
    case 3157044912U: // SetFileHeaderQAEnable
        {
            bool enable = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4087400498U:
                    enable = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQAEnable(enable);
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
    case 1346780920U: // SetFileHeaderQAStartAfter
        {
            int32_t num = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3695423342U:
                    num = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQAStartAfter(num);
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
    case 3030556387U: // SetFileHeaderQAInterval
        {
            int32_t num = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3695423342U:
                    num = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQAInterval(num);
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
    case 3395166154U: // SetFileHeaderQAStopAfter
        {
            int32_t num = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3695423342U:
                    num = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQAStopAfter(num);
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
    case 1257196277U: // SetFileHeaderQARetestCount
        {
            int32_t num = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3695423342U:
                    num = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQARetestCount(num);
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
    case 134594302U: // SetFileHeaderQAKeepProductionPassBin
        {
            bool keep = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3421521931U:
                    keep = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQAKeepProductionPassBin(keep);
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
    case 1669025961U: // SetFileHeaderQALimitsRequired
        {
            bool required = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3768296713U:
                    required = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQALimitsRequired(required);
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
    case 1913243310U: // SetFileHeaderDowngradingEnable
        {
            bool enable = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4087400498U:
                    enable = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderDowngradingEnable(enable);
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
    case 285612769U: // SetFileHeaderSkippingEnable
        {
            bool enable = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4087400498U:
                    enable = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderSkippingEnable(enable);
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
    case 365766366U: // SetFileHeaderSamplingEnable
        {
            bool enable = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4087400498U:
                    enable = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderSamplingEnable(enable);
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
    case 1345159238U: // SetFileHeaderBinPriority
        {
            LTXC::UBI::LimitBinPriority priority = LTXC::UBI::LimitBinPriority::SOFT_BIN;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1655102503U:
                    uipcDecodeEnum(comms, priority);
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderBinPriority(priority);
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
    case 683566511U: // SetFileHeaderQASubFlow
        {
            LTXC::UBI::UBISubFlow subflow;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2339742971U:
                    subflow = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQASubFlow(subflow);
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
    case 2669519235U: // ClearFileHeaderQASubFlow
        {

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                ClearFileHeaderQASubFlow();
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
    case 3958702748U: // SetFileHeaderQABin
        {
            LTXC::UBI::UBIBin bin;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2854705901U:
                    bin = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQABin(bin);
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
    case 3475973981U: // ClearFileHeaderQABin
        {

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                ClearFileHeaderQABin();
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
    case 3660382102U: // SetFileHeaderQASampleBin
        {
            LTXC::UBI::UBIBin bin;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2854705901U:
                    bin = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFileHeaderQASampleBin(bin);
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
    case 2132026674U: // ClearFileHeaderQASampleBin
        {

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                ClearFileHeaderQASampleBin();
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

void LTXC::UBI::UBILimitTableServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::UBI::AllLimitTableData GetData(const LTXC::UBI::GetDataContext &)");
    methods.push_back("void SetCSVFile(const std::string &)");
    methods.push_back("void LoadCSVFile()");
    methods.push_back("void SaveCSVFile(const std::string &)");
    methods.push_back("void SetGroupName(int32_t , const std::string &)");
    methods.push_back("void InsertGroup(int32_t , const std::string &)");
    methods.push_back("void DeleteGroup(int32_t )");
    methods.push_back("void StartNewGroup(int32_t , int32_t , const std::string &)");
    methods.push_back("void SetTestNumber(int32_t , int32_t , int32_t )");
    methods.push_back("void SetName(int32_t , int32_t , const std::string &)");
    methods.push_back("void SetUnits(int32_t , int32_t , const std::string &)");
    methods.push_back("void SetDlogText(int32_t , int32_t , const std::string &)");
    methods.push_back("void SetIncrementBy(int32_t , int32_t , LTXC::UBI::LimitIncrementType )");
    methods.push_back("void SetArrayEnd(int32_t , int32_t , bool )");
    methods.push_back("void SetSimValue(int32_t , int32_t , const std::string &)");
    methods.push_back("void SetSkippingEnable(int32_t , int32_t , bool )");
    methods.push_back("void SetSamplingEnable(int32_t , int32_t , bool )");
    methods.push_back("void SetSamplingStartAfter(int32_t , int32_t , int32_t )");
    methods.push_back("void SetSamplingInterval(int32_t , int32_t , int32_t )");
    methods.push_back("void SetQALowLimit(int32_t , int32_t , const std::string &)");
    methods.push_back("void SetQAHighLimit(int32_t , int32_t , const std::string &)");
    methods.push_back("void SetQABin(int32_t , int32_t , const LTXC::UBI::UBIBin &)");
    methods.push_back("void ClearQABin(int32_t , int32_t )");
    methods.push_back("void SetLowLimit(int32_t , int32_t , int32_t , const std::string &)");
    methods.push_back("void SetHighLimit(int32_t , int32_t , int32_t , const std::string &)");
    methods.push_back("void SetBin(int32_t , int32_t , int32_t , const LTXC::UBI::UBIBin &)");
    methods.push_back("void ClearBin(int32_t , int32_t , int32_t )");
    methods.push_back("void InsertRow(int32_t , int32_t )");
    methods.push_back("void DeleteRow(int32_t , int32_t )");
    methods.push_back("void AddLimitSet()");
    methods.push_back("void AddQALimitSet()");
    methods.push_back("void AddSkippingCol()");
    methods.push_back("void AddSamplingCols()");
    methods.push_back("void SetFileHeaderName(const std::string &)");
    methods.push_back("void SetFileHeaderFileType(const std::string &)");
    methods.push_back("void SetFileHeaderRevision(const std::string &)");
    methods.push_back("void SetFileHeaderDate(const std::string &)");
    methods.push_back("void SetFileHeaderComment(const std::string &)");
    methods.push_back("void SetFileHeaderQAEnable(bool )");
    methods.push_back("void SetFileHeaderQAStartAfter(int32_t )");
    methods.push_back("void SetFileHeaderQAInterval(int32_t )");
    methods.push_back("void SetFileHeaderQAStopAfter(int32_t )");
    methods.push_back("void SetFileHeaderQARetestCount(int32_t )");
    methods.push_back("void SetFileHeaderQAKeepProductionPassBin(bool )");
    methods.push_back("void SetFileHeaderQALimitsRequired(bool )");
    methods.push_back("void SetFileHeaderDowngradingEnable(bool )");
    methods.push_back("void SetFileHeaderSkippingEnable(bool )");
    methods.push_back("void SetFileHeaderSamplingEnable(bool )");
    methods.push_back("void SetFileHeaderBinPriority(LTXC::UBI::LimitBinPriority )");
    methods.push_back("void SetFileHeaderQASubFlow(const LTXC::UBI::UBISubFlow &)");
    methods.push_back("void ClearFileHeaderQASubFlow()");
    methods.push_back("void SetFileHeaderQABin(const LTXC::UBI::UBIBin &)");
    methods.push_back("void ClearFileHeaderQABin()");
    methods.push_back("void SetFileHeaderQASampleBin(const LTXC::UBI::UBIBin &)");
    methods.push_back("void ClearFileHeaderQASampleBin()");
UBIBaseSymbolServant::uipcGetInterfaceMethods(methods);
}

