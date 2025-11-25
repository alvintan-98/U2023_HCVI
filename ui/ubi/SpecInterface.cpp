#include "SpecInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::UBI::CategoryValue::CategoryValue()
    : IsInherited()
    , Value()
{
}

LTXC::UBI::CategoryValue::CategoryValue(const CategoryValue& rhs)
    : IsInherited(rhs.IsInherited)
    , Value(rhs.Value)
{
}

LTXC::UBI::CategoryValue::CategoryValue(bool IsInherited, const LTXC::UBI::ExpressionValue &Value)
    : IsInherited(IsInherited)
    , Value(Value)
{
}

LTXC::UBI::CategoryValue& LTXC::UBI::CategoryValue::operator=(const CategoryValue& rhs)
{
    IsInherited = rhs.IsInherited;
    Value = rhs.Value;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::CategoryValue &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(1214104234U);
    comms->writeBool(arg.IsInherited);
    comms->writeUint(3702945584U);
    uipcEncodeStruct(comms, arg.Value);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::CategoryValue &arg)
{
    arg.IsInherited = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1214104234U:
            arg.IsInherited = comms->readBool();
            break;
        case 3702945584U:
            uipcDecodeStruct(comms, arg.Value);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::CategoryParameter::CategoryParameter()
    : Min()
    , Max()
    , Typ()
{
}

LTXC::UBI::CategoryParameter::CategoryParameter(const CategoryParameter& rhs)
    : Min(rhs.Min)
    , Max(rhs.Max)
    , Typ(rhs.Typ)
{
}

LTXC::UBI::CategoryParameter::CategoryParameter(const LTXC::UBI::CategoryValue &Min, const LTXC::UBI::CategoryValue &Max, const LTXC::UBI::CategoryValue &Typ)
    : Min(Min)
    , Max(Max)
    , Typ(Typ)
{
}

LTXC::UBI::CategoryParameter& LTXC::UBI::CategoryParameter::operator=(const CategoryParameter& rhs)
{
    Min = rhs.Min;
    Max = rhs.Max;
    Typ = rhs.Typ;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::CategoryParameter &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(3);
    comms->writeUint(2570476336U);
    uipcEncodeStruct(comms, arg.Min);
    comms->writeUint(2772132969U);
    uipcEncodeStruct(comms, arg.Max);
    comms->writeUint(973925629U);
    uipcEncodeStruct(comms, arg.Typ);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::CategoryParameter &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2570476336U:
            uipcDecodeStruct(comms, arg.Min);
            break;
        case 2772132969U:
            uipcDecodeStruct(comms, arg.Max);
            break;
        case 973925629U:
            uipcDecodeStruct(comms, arg.Typ);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::Parameter::Parameter()
    : MaskedItem()
    , IsActiveMasked()
    , IsBlankRow()
    , Selected()
    , Measured()
    , CategoryValues()
{
}

LTXC::UBI::Parameter::Parameter(const Parameter& rhs)
    : BaseDataType(rhs)
    , MaskedItem(rhs.MaskedItem)
    , IsActiveMasked(rhs.IsActiveMasked)
    , IsBlankRow(rhs.IsBlankRow)
    , Selected(rhs.Selected)
    , Measured(rhs.Measured)
    , CategoryValues(rhs.CategoryValues)
{
}

LTXC::UBI::Parameter::Parameter(int32_t MaskedItem, bool IsActiveMasked, bool IsBlankRow, const LTXC::UBI::CategoryValue &Selected, const LTXC::UBI::CategoryValue &Measured, const std::vector<LTXC::UBI::CategoryParameter> &CategoryValues)
    : MaskedItem(MaskedItem)
    , IsActiveMasked(IsActiveMasked)
    , IsBlankRow(IsBlankRow)
    , Selected(Selected)
    , Measured(Measured)
    , CategoryValues(CategoryValues)
{
}

LTXC::UBI::Parameter& LTXC::UBI::Parameter::operator=(const Parameter& rhs)
{
    BaseDataType::operator=(rhs);
    MaskedItem = rhs.MaskedItem;
    IsActiveMasked = rhs.IsActiveMasked;
    IsBlankRow = rhs.IsBlankRow;
    Selected = rhs.Selected;
    Measured = rhs.Measured;
    CategoryValues = rhs.CategoryValues;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::Parameter &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(10);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(3260999093U);
    comms->writeInt(arg.MaskedItem);
    comms->writeUint(2676020621U);
    comms->writeBool(arg.IsActiveMasked);
    comms->writeUint(622089461U);
    comms->writeBool(arg.IsBlankRow);
    comms->writeUint(1642061264U);
    uipcEncodeStruct(comms, arg.Selected);
    comms->writeUint(707787716U);
    uipcEncodeStruct(comms, arg.Measured);
    comms->writeUint(2456064733U);
    comms->writeArrayHeader(arg.CategoryValues.size(), 's');
    for (size_t i1 = 0; i1 != arg.CategoryValues.size(); ++i1)
        uipcEncodeStruct(comms, arg.CategoryValues[i1]);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::Parameter &arg)
{
    arg.TransactionId = 0;
    arg.MaskedItem = 0;
    arg.IsActiveMasked = false;
    arg.IsBlankRow = false;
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
        case 3260999093U:
            arg.MaskedItem = comms->readInt();
            break;
        case 2676020621U:
            arg.IsActiveMasked = comms->readBool();
            break;
        case 622089461U:
            arg.IsBlankRow = comms->readBool();
            break;
        case 1642061264U:
            uipcDecodeStruct(comms, arg.Selected);
            break;
        case 707787716U:
            uipcDecodeStruct(comms, arg.Measured);
            break;
        case 2456064733U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.CategoryValues.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.CategoryValues[i4]);
            }
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::SpecMasks::SpecMasks()
    : Masks()
    , ActiveMask()
{
}

LTXC::UBI::SpecMasks::SpecMasks(const SpecMasks& rhs)
    : Masks(rhs.Masks)
    , ActiveMask(rhs.ActiveMask)
{
}

LTXC::UBI::SpecMasks::SpecMasks(const std::vector<std::string> &Masks, const std::string &ActiveMask)
    : Masks(Masks)
    , ActiveMask(ActiveMask)
{
}

LTXC::UBI::SpecMasks& LTXC::UBI::SpecMasks::operator=(const SpecMasks& rhs)
{
    Masks = rhs.Masks;
    ActiveMask = rhs.ActiveMask.c_str();
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::SpecMasks &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(4234788704U);
    comms->writeArrayOfString(arg.Masks);
    comms->writeUint(3013118502U);
    comms->writeString(arg.ActiveMask);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::SpecMasks &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 4234788704U:
            arg.Masks = comms->readArrayOfString();
            break;
        case 3013118502U:
            arg.ActiveMask = comms->readString();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllSpecData::AllSpecData()
    : ActiveCatNum()
    , CatNames()
    , CatInhPars()
    , Parameters()
{
}

LTXC::UBI::AllSpecData::AllSpecData(const AllSpecData& rhs)
    : BaseDataType(rhs)
    , ActiveCatNum(rhs.ActiveCatNum)
    , CatNames(rhs.CatNames)
    , CatInhPars(rhs.CatInhPars)
    , Parameters(rhs.Parameters)
{
}

LTXC::UBI::AllSpecData::AllSpecData(int32_t ActiveCatNum, const std::vector<std::string> &CatNames, const std::vector<int32_t> &CatInhPars, const std::vector<LTXC::UBI::Parameter> &Parameters)
    : ActiveCatNum(ActiveCatNum)
    , CatNames(CatNames)
    , CatInhPars(CatInhPars)
    , Parameters(Parameters)
{
}

LTXC::UBI::AllSpecData& LTXC::UBI::AllSpecData::operator=(const AllSpecData& rhs)
{
    BaseDataType::operator=(rhs);
    ActiveCatNum = rhs.ActiveCatNum;
    CatNames = rhs.CatNames;
    CatInhPars = rhs.CatInhPars;
    Parameters = rhs.Parameters;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllSpecData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(8);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(2004485609U);
    comms->writeInt(arg.ActiveCatNum);
    comms->writeUint(2324857784U);
    comms->writeArrayOfString(arg.CatNames);
    comms->writeUint(3912706323U);
    comms->writeArrayOfInt(arg.CatInhPars);
    comms->writeUint(1238256430U);
    comms->writeArrayHeader(arg.Parameters.size(), 's');
    for (size_t i1 = 0; i1 != arg.Parameters.size(); ++i1)
        uipcEncodeStruct(comms, arg.Parameters[i1]);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllSpecData &arg)
{
    arg.TransactionId = 0;
    arg.ActiveCatNum = 0;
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
        case 2004485609U:
            arg.ActiveCatNum = comms->readInt();
            break;
        case 2324857784U:
            arg.CatNames = comms->readArrayOfString();
            break;
        case 3912706323U:
            arg.CatInhPars = comms->readArrayOfInt();
            break;
        case 1238256430U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Parameters.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Parameters[i4]);
            }
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

static LTXC::Uipc::ClassHierarchy uipcUBISpec(LTXC::UBI::UBISpec::uipcClassId, {LTXC::UBI::UBIBaseSymbol::uipcClassId});

LTXC::UBI::UBISpec::UBISpec() : LTXC::UBI::UBIBaseSymbol()
{
    oref->classId = LTXC::UBI::UBISpec::uipcClassId;
}

LTXC::UBI::UBISpec::UBISpec(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::UBI::UBIBaseSymbol(server.getNamedObject(LTXC::UBI::UBISpec::uipcClassId, name))
{
}

LTXC::UBI::UBISpec::UBISpec(const LTXC::Uipc::Object &obj) : LTXC::UBI::UBIBaseSymbol(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBISpec::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBISpec &LTXC::UBI::UBISpec::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBISpec::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::UBI::UBIBaseSymbol::operator=(rhs);
    return *this;
}

LTXC::UBI::UBISpec::~UBISpec()
{
}


LTXC::UBI::AllSpecData LTXC::UBI::UBISpec::GetData(const LTXC::UBI::GetDataContext &context)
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
        LTXC::UBI::AllSpecData uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::GetData";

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


LTXC::UBI::SpecMasks LTXC::UBI::UBISpec::GetMasksOfSpec()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3532462229U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::UBI::SpecMasks uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::GetMasksOfSpec";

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


void LTXC::UBI::UBISpec::SetCell(int32_t row, int32_t column, const std::string &str)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2446001010U);
        comms->writeUint(3);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(2102626174U); //column
        comms->writeInt(column);
        comms->writeUint(1554949113U); //str
        comms->writeString(str);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::SetCell";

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


void LTXC::UBI::UBISpec::SetActiveMask(const std::string &maskName)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 355255556U);
        comms->writeUint(1);
        comms->writeUint(3205241413U); //maskName
        comms->writeString(maskName);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::SetActiveMask";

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


void LTXC::UBI::UBISpec::SetMask(int32_t row, int32_t ui_col)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 623069088U);
        comms->writeUint(2);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(26286203U); //ui_col
        comms->writeInt(ui_col);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::SetMask";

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


void LTXC::UBI::UBISpec::SetFixedMask(int32_t row, int32_t ui_col)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2569597484U);
        comms->writeUint(2);
        comms->writeUint(2217801435U); //row
        comms->writeInt(row);
        comms->writeUint(26286203U); //ui_col
        comms->writeInt(ui_col);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::SetFixedMask";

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


void LTXC::UBI::UBISpec::SetMaskForColumn(int32_t ui_col)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2622013505U);
        comms->writeUint(1);
        comms->writeUint(26286203U); //ui_col
        comms->writeInt(ui_col);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::SetMaskForColumn";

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


void LTXC::UBI::UBISpec::InsertCategory(int32_t catNum)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2113776996U);
        comms->writeUint(1);
        comms->writeUint(1692567037U); //catNum
        comms->writeInt(catNum);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::InsertCategory";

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


void LTXC::UBI::UBISpec::RenameCategory(int32_t catNum, const std::string &str)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4241360513U);
        comms->writeUint(2);
        comms->writeUint(1692567037U); //catNum
        comms->writeInt(catNum);
        comms->writeUint(1554949113U); //str
        comms->writeString(str);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::RenameCategory";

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


void LTXC::UBI::UBISpec::DeleteCategory(int32_t catNum)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3857135204U);
        comms->writeUint(1);
        comms->writeUint(1692567037U); //catNum
        comms->writeInt(catNum);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::DeleteCategory";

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


void LTXC::UBI::UBISpec::SetActiveCategory(int32_t catNum)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 196845061U);
        comms->writeUint(1);
        comms->writeUint(1692567037U); //catNum
        comms->writeInt(catNum);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::SetActiveCategory";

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


void LTXC::UBI::UBISpec::InheritFromCategory(const std::string &fromName, const std::string &toName)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4187767766U);
        comms->writeUint(2);
        comms->writeUint(1325709056U); //fromName
        comms->writeString(fromName);
        comms->writeUint(3846570188U); //toName
        comms->writeString(toName);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::InheritFromCategory";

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


void LTXC::UBI::UBISpec::UninheritFromCategory(const std::string &catName, const std::string &catInhParName)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1087265380U);
        comms->writeUint(2);
        comms->writeUint(933043666U); //catName
        comms->writeString(catName);
        comms->writeUint(142324885U); //catInhParName
        comms->writeString(catInhParName);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISpec::UninheritFromCategory";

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

LTXC::UBI::UBISpecServant::UBISpecServant() : UBIBaseSymbolServant()
{
    oref->classId = LTXC::UBI::UBISpecServant::uipcClassId;
}

LTXC::UBI::UBISpecServant::~UBISpecServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBISpecServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    result.push_back(1202818133U);
    return result;
}

bool LTXC::UBI::UBISpecServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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

            LTXC::UBI::AllSpecData uipcResult;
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
    case 3532462229U: // GetMasksOfSpec
        {

            LTXC::UBI::SpecMasks uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetMasksOfSpec();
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
    case 2446001010U: // SetCell
        {
            int32_t row = 0;
            int32_t column = 0;
            std::string str;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 2102626174U:
                    column = comms->readInt();
                    break;
                case 1554949113U:
                    str = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetCell(row, column, std::move(str));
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
    case 355255556U: // SetActiveMask
        {
            std::string maskName;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3205241413U:
                    maskName = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetActiveMask(std::move(maskName));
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
    case 623069088U: // SetMask
        {
            int32_t row = 0;
            int32_t ui_col = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 26286203U:
                    ui_col = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetMask(row, ui_col);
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
    case 2569597484U: // SetFixedMask
        {
            int32_t row = 0;
            int32_t ui_col = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2217801435U:
                    row = comms->readInt();
                    break;
                case 26286203U:
                    ui_col = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetFixedMask(row, ui_col);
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
    case 2622013505U: // SetMaskForColumn
        {
            int32_t ui_col = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 26286203U:
                    ui_col = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetMaskForColumn(ui_col);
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
    case 2113776996U: // InsertCategory
        {
            int32_t catNum = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1692567037U:
                    catNum = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                InsertCategory(catNum);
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
    case 4241360513U: // RenameCategory
        {
            int32_t catNum = 0;
            std::string str;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1692567037U:
                    catNum = comms->readInt();
                    break;
                case 1554949113U:
                    str = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                RenameCategory(catNum, std::move(str));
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
    case 3857135204U: // DeleteCategory
        {
            int32_t catNum = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1692567037U:
                    catNum = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                DeleteCategory(catNum);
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
    case 196845061U: // SetActiveCategory
        {
            int32_t catNum = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1692567037U:
                    catNum = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetActiveCategory(catNum);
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
    case 4187767766U: // InheritFromCategory
        {
            std::string fromName;
            std::string toName;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1325709056U:
                    fromName = comms->readString();
                    break;
                case 3846570188U:
                    toName = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                InheritFromCategory(std::move(fromName), std::move(toName));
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
    case 1087265380U: // UninheritFromCategory
        {
            std::string catName;
            std::string catInhParName;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 933043666U:
                    catName = comms->readString();
                    break;
                case 142324885U:
                    catInhParName = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                UninheritFromCategory(std::move(catName), std::move(catInhParName));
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

void LTXC::UBI::UBISpecServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::UBI::AllSpecData GetData(const LTXC::UBI::GetDataContext &)");
    methods.push_back("LTXC::UBI::SpecMasks GetMasksOfSpec()");
    methods.push_back("void SetCell(int32_t , int32_t , const std::string &)");
    methods.push_back("void SetActiveMask(const std::string &)");
    methods.push_back("void SetMask(int32_t , int32_t )");
    methods.push_back("void SetFixedMask(int32_t , int32_t )");
    methods.push_back("void SetMaskForColumn(int32_t )");
    methods.push_back("void InsertCategory(int32_t )");
    methods.push_back("void RenameCategory(int32_t , const std::string &)");
    methods.push_back("void DeleteCategory(int32_t )");
    methods.push_back("void SetActiveCategory(int32_t )");
    methods.push_back("void InheritFromCategory(const std::string &, const std::string &)");
    methods.push_back("void UninheritFromCategory(const std::string &, const std::string &)");
UBIBaseSymbolServant::uipcGetInterfaceMethods(methods);
}

