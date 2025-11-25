#include "SVs.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::Uipc::SVs::Object::Object() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::Uipc::SVs::Object::uipcClassId;
}

LTXC::Uipc::SVs::Object::Object(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::Uipc::SVs::Object::uipcClassId, name))
{
}

LTXC::Uipc::SVs::Object::Object(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uipc::SVs::Object::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::Uipc::SVs::Object &LTXC::Uipc::SVs::Object::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uipc::SVs::Object::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::Uipc::SVs::Object::~Object()
{
}

LTXC::Uipc::SVs::ObjectServant::ObjectServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::Uipc::SVs::ObjectServant::uipcClassId;
}

LTXC::Uipc::SVs::ObjectServant::~ObjectServant()
{
}

std::vector<uint32_t> LTXC::Uipc::SVs::ObjectServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::Uipc::SVs::ObjectServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    default:
        return false;
    }
    return true;
}

void LTXC::Uipc::SVs::ObjectServant::uipcGetInterfaceMethods(std::vector<std::string> &)
{
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::TYPE arg)
{
    switch (arg)
    {
    case LTXC::Uipc::SVs::TYPE::TYPE_NONE:
        comms->writeUint(765260844U);
        break;
    case LTXC::Uipc::SVs::TYPE::TYPE_INT:
        comms->writeUint(1883705122U);
        break;
    case LTXC::Uipc::SVs::TYPE::TYPE_UINT:
        comms->writeUint(3300489458U);
        break;
    case LTXC::Uipc::SVs::TYPE::TYPE_FLOAT:
        comms->writeUint(3415916907U);
        break;
    case LTXC::Uipc::SVs::TYPE::TYPE_BOOL:
        comms->writeUint(126730865U);
        break;
    case LTXC::Uipc::SVs::TYPE::TYPE_STRING:
        comms->writeUint(4292309733U);
        break;
    case LTXC::Uipc::SVs::TYPE::TYPE_PIN:
        comms->writeUint(3516135520U);
        break;
    case LTXC::Uipc::SVs::TYPE::TYPE_OBJECT:
        comms->writeUint(3385093024U);
        break;
    case LTXC::Uipc::SVs::TYPE::TYPE_ENUM:
        comms->writeUint(1555192498U);
        break;
    case LTXC::Uipc::SVs::TYPE::TYPE_ARRAY_OF:
        comms->writeUint(2252380349U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::TYPE &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 765260844U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_NONE;
        break;
    case 1883705122U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_INT;
        break;
    case 3300489458U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_UINT;
        break;
    case 3415916907U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_FLOAT;
        break;
    case 126730865U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_BOOL;
        break;
    case 4292309733U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_STRING;
        break;
    case 3516135520U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_PIN;
        break;
    case 3385093024U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_OBJECT;
        break;
    case 1555192498U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_ENUM;
        break;
    case 2252380349U:
        result = LTXC::Uipc::SVs::TYPE::TYPE_ARRAY_OF;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::CONFIG arg)
{
    switch (arg)
    {
    case LTXC::Uipc::SVs::CONFIG::CONFIG_NONE:
        comms->writeUint(2750603731U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_SCALAR_S:
        comms->writeUint(2337872104U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_SCALAR_M:
        comms->writeUint(1901471115U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_S1D:
        comms->writeUint(692937542U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_M1D:
        comms->writeUint(1073081660U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_S2D:
        comms->writeUint(39858309U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_M2D:
        comms->writeUint(349748991U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_S3D:
        comms->writeUint(461046212U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_M3D:
        comms->writeUint(230920126U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_LIST_S:
        comms->writeUint(2392827460U);
        break;
    case LTXC::Uipc::SVs::CONFIG::CONFIG_LIST_M:
        comms->writeUint(1955633959U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::CONFIG &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 2750603731U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_NONE;
        break;
    case 2337872104U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_SCALAR_S;
        break;
    case 1901471115U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_SCALAR_M;
        break;
    case 692937542U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_S1D;
        break;
    case 1073081660U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_M1D;
        break;
    case 39858309U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_S2D;
        break;
    case 349748991U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_M2D;
        break;
    case 461046212U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_S3D;
        break;
    case 230920126U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_ARRAY_M3D;
        break;
    case 2392827460U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_LIST_S;
        break;
    case 1955633959U:
        result = LTXC::Uipc::SVs::CONFIG::CONFIG_LIST_M;
        break;
    }
}

LTXC::Uipc::SVs::PinML::PinML()
    : name()
    , pins()
{
}

LTXC::Uipc::SVs::PinML::PinML(const PinML& rhs)
    : name(rhs.name)
    , pins(rhs.pins)
{
}

LTXC::Uipc::SVs::PinML::PinML(const std::string &name, const std::vector<std::string> &pins)
    : name(name)
    , pins(pins)
{
}

LTXC::Uipc::SVs::PinML& LTXC::Uipc::SVs::PinML::operator=(const PinML& rhs)
{
    name = rhs.name.c_str();
    pins = rhs.pins;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::PinML &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(1579384326U);
    comms->writeString(arg.name);
    comms->writeUint(1058007424U);
    comms->writeArrayOfString(arg.pins);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::PinML &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1579384326U:
            arg.name = comms->readString();
            break;
        case 1058007424U:
            arg.pins = comms->readArrayOfString();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::Uipc::SVs::notset::notset()
{
}

LTXC::Uipc::SVs::notset::notset(const notset& rhs)
{
}

LTXC::Uipc::SVs::notset& LTXC::Uipc::SVs::notset::operator=(const notset& rhs)
{
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::notset &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(0);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::notset &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::Uipc::SVs::ValueUnion::ValueUnion()
{
    uipcWhichMember = UipcMember::na;
    bvUipcValue = false;
    ivUipcValue = 0;
    uvUipcValue = 0;
    dvUipcValue = 0.0;
}

LTXC::Uipc::SVs::ValueUnion::UipcMember LTXC::Uipc::SVs::ValueUnion::uipcGetWhichMember() const
{
    return uipcWhichMember;
}

void LTXC::Uipc::SVs::ValueUnion::uipcEncode(LTXC::Uipc::Comms *comms) const
{
    comms->writeFieldId('u');

    switch (uipcWhichMember)
    {
    case UipcMember::na:
        comms->writeUint(2148664600U);
        uipcEncodeStruct(comms, naUipcValue);
        break;
    case UipcMember::bv:
        comms->writeUint(2943668179U);
        comms->writeBool(bvUipcValue);
        break;
    case UipcMember::iv:
        comms->writeUint(1283462680U);
        comms->writeInt(ivUipcValue);
        break;
    case UipcMember::uv:
        comms->writeUint(2868333381U);
        comms->writeUint(uvUipcValue);
        break;
    case UipcMember::dv:
        comms->writeUint(4180568149U);
        comms->writeDouble(dvUipcValue);
        break;
    case UipcMember::sv:
        comms->writeUint(4239256771U);
        comms->writeString(svUipcValue);
        break;
    case UipcMember::ov:
        comms->writeUint(450539934U);
        comms->writeObject(ovUipcValue);
        break;
    case UipcMember::pv:
        comms->writeUint(3615538944U);
        uipcEncodeStruct(comms, pvUipcValue);
        break;
    case UipcMember::ba:
        comms->writeUint(749160980U);
        comms->writeArrayOfBool(baUipcValue);
        break;
    case UipcMember::ia:
        comms->writeUint(3478361055U);
        comms->writeArrayOfInt(iaUipcValue);
        break;
    case UipcMember::ua:
        comms->writeUint(690278018U);
        comms->writeArrayOfUint(uaUipcValue);
        break;
    case UipcMember::da:
        comms->writeUint(2063461778U);
        comms->writeArrayOfDouble(daUipcValue);
        break;
    case UipcMember::sa:
        comms->writeUint(2138990852U);
        comms->writeArrayOfString(saUipcValue);
        break;
    case UipcMember::oa:
        comms->writeUint(2567517273U);
        comms->writeArrayHeader(oaUipcValue.size(), 'o');
        for (size_t i2 = 0; i2 != oaUipcValue.size(); ++i2)
            comms->writeObject(oaUipcValue[i2]);
        break;
    }
}

void LTXC::Uipc::SVs::ValueUnion::uipcDecode(LTXC::Uipc::Comms *comms)
{
    comms->checkFieldId('u');
    uint32_t uipcDiscriminator = comms->readUint();
    switch (uipcDiscriminator)
    {
    case 2148664600U:
        uipcDecodeStruct(comms, naUipcValue);
        uipcWhichMember = UipcMember::na;
        break;
    case 2943668179U:
        bvUipcValue = comms->readBool();
        uipcWhichMember = UipcMember::bv;
        break;
    case 1283462680U:
        ivUipcValue = comms->readInt();
        uipcWhichMember = UipcMember::iv;
        break;
    case 2868333381U:
        uvUipcValue = comms->readUint();
        uipcWhichMember = UipcMember::uv;
        break;
    case 4180568149U:
        dvUipcValue = comms->readDouble();
        uipcWhichMember = UipcMember::dv;
        break;
    case 4239256771U:
        svUipcValue = comms->readString();
        uipcWhichMember = UipcMember::sv;
        break;
    case 450539934U:
        ovUipcValue = comms->readObject();
        uipcWhichMember = UipcMember::ov;
        break;
    case 3615538944U:
        uipcDecodeStruct(comms, pvUipcValue);
        uipcWhichMember = UipcMember::pv;
        break;
    case 749160980U:
        baUipcValue = comms->readArrayOfBool();
        uipcWhichMember = UipcMember::ba;
        break;
    case 3478361055U:
        iaUipcValue = comms->readArrayOfInt();
        uipcWhichMember = UipcMember::ia;
        break;
    case 690278018U:
        uaUipcValue = comms->readArrayOfUint();
        uipcWhichMember = UipcMember::ua;
        break;
    case 2063461778U:
        daUipcValue = comms->readArrayOfDouble();
        uipcWhichMember = UipcMember::da;
        break;
    case 2138990852U:
        saUipcValue = comms->readArrayOfString();
        uipcWhichMember = UipcMember::sa;
        break;
    case 2567517273U:
        {
            size_t uipcLength3 = comms->readArrayHeader('o');
            oaUipcValue.resize(uipcLength3);
            for (size_t i3 = 0; i3 != uipcLength3; ++i3)
                oaUipcValue[i3] = comms->readObject();
        }
        uipcWhichMember = UipcMember::oa;
        break;
    default:
        comms->skipField();
        break;
    }
}

LTXC::Uipc::SVs::notset &LTXC::Uipc::SVs::ValueUnion::na()
{
    if (uipcWhichMember != UipcMember::na)
        throw std::runtime_error("value not set");
    return naUipcValue;
}

const LTXC::Uipc::SVs::notset &LTXC::Uipc::SVs::ValueUnion::na() const
{
    if (uipcWhichMember != UipcMember::na)
        throw std::runtime_error("value not set");
    return naUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::na(const LTXC::Uipc::SVs::notset &value)
{
    naUipcValue = value;
    uipcWhichMember = UipcMember::na;
}

void LTXC::Uipc::SVs::ValueUnion::na(LTXC::Uipc::SVs::notset &&value)
{
    naUipcValue = value;
    uipcWhichMember = UipcMember::na;
}

bool & LTXC::Uipc::SVs::ValueUnion::bv()
{
    if (uipcWhichMember != UipcMember::bv)
        throw std::runtime_error("value not set");
    return bvUipcValue;
}

bool LTXC::Uipc::SVs::ValueUnion::bv() const
{
    if (uipcWhichMember != UipcMember::bv)
        throw std::runtime_error("value not set");
    return bvUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::bv(bool value)
{
    bvUipcValue = std::move(value);
    uipcWhichMember = UipcMember::bv;
}

int32_t & LTXC::Uipc::SVs::ValueUnion::iv()
{
    if (uipcWhichMember != UipcMember::iv)
        throw std::runtime_error("value not set");
    return ivUipcValue;
}

int32_t LTXC::Uipc::SVs::ValueUnion::iv() const
{
    if (uipcWhichMember != UipcMember::iv)
        throw std::runtime_error("value not set");
    return ivUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::iv(int32_t value)
{
    ivUipcValue = std::move(value);
    uipcWhichMember = UipcMember::iv;
}

uint32_t & LTXC::Uipc::SVs::ValueUnion::uv()
{
    if (uipcWhichMember != UipcMember::uv)
        throw std::runtime_error("value not set");
    return uvUipcValue;
}

uint32_t LTXC::Uipc::SVs::ValueUnion::uv() const
{
    if (uipcWhichMember != UipcMember::uv)
        throw std::runtime_error("value not set");
    return uvUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::uv(uint32_t value)
{
    uvUipcValue = std::move(value);
    uipcWhichMember = UipcMember::uv;
}

double & LTXC::Uipc::SVs::ValueUnion::dv()
{
    if (uipcWhichMember != UipcMember::dv)
        throw std::runtime_error("value not set");
    return dvUipcValue;
}

double LTXC::Uipc::SVs::ValueUnion::dv() const
{
    if (uipcWhichMember != UipcMember::dv)
        throw std::runtime_error("value not set");
    return dvUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::dv(double value)
{
    dvUipcValue = std::move(value);
    uipcWhichMember = UipcMember::dv;
}

std::string &LTXC::Uipc::SVs::ValueUnion::sv()
{
    if (uipcWhichMember != UipcMember::sv)
        throw std::runtime_error("value not set");
    return svUipcValue;
}

const std::string &LTXC::Uipc::SVs::ValueUnion::sv() const
{
    if (uipcWhichMember != UipcMember::sv)
        throw std::runtime_error("value not set");
    return svUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::sv(const std::string &value)
{
    svUipcValue = value;
    uipcWhichMember = UipcMember::sv;
}

void LTXC::Uipc::SVs::ValueUnion::sv(std::string &&value)
{
    svUipcValue = value;
    uipcWhichMember = UipcMember::sv;
}

LTXC::Uipc::SVs::Object &LTXC::Uipc::SVs::ValueUnion::ov()
{
    if (uipcWhichMember != UipcMember::ov)
        throw std::runtime_error("value not set");
    return ovUipcValue;
}

const LTXC::Uipc::SVs::Object &LTXC::Uipc::SVs::ValueUnion::ov() const
{
    if (uipcWhichMember != UipcMember::ov)
        throw std::runtime_error("value not set");
    return ovUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::ov(const LTXC::Uipc::SVs::Object &value)
{
    ovUipcValue = value;
    uipcWhichMember = UipcMember::ov;
}

void LTXC::Uipc::SVs::ValueUnion::ov(LTXC::Uipc::SVs::Object &&value)
{
    ovUipcValue = value;
    uipcWhichMember = UipcMember::ov;
}

LTXC::Uipc::SVs::PinML &LTXC::Uipc::SVs::ValueUnion::pv()
{
    if (uipcWhichMember != UipcMember::pv)
        throw std::runtime_error("value not set");
    return pvUipcValue;
}

const LTXC::Uipc::SVs::PinML &LTXC::Uipc::SVs::ValueUnion::pv() const
{
    if (uipcWhichMember != UipcMember::pv)
        throw std::runtime_error("value not set");
    return pvUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::pv(const LTXC::Uipc::SVs::PinML &value)
{
    pvUipcValue = value;
    uipcWhichMember = UipcMember::pv;
}

void LTXC::Uipc::SVs::ValueUnion::pv(LTXC::Uipc::SVs::PinML &&value)
{
    pvUipcValue = value;
    uipcWhichMember = UipcMember::pv;
}

std::vector<bool> &LTXC::Uipc::SVs::ValueUnion::ba()
{
    if (uipcWhichMember != UipcMember::ba)
        throw std::runtime_error("value not set");
    return baUipcValue;
}

const std::vector<bool> &LTXC::Uipc::SVs::ValueUnion::ba() const
{
    if (uipcWhichMember != UipcMember::ba)
        throw std::runtime_error("value not set");
    return baUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::ba(const std::vector<bool> &value)
{
    baUipcValue = value;
    uipcWhichMember = UipcMember::ba;
}

void LTXC::Uipc::SVs::ValueUnion::ba(std::vector<bool> &&value)
{
    baUipcValue = value;
    uipcWhichMember = UipcMember::ba;
}

std::vector<int32_t> &LTXC::Uipc::SVs::ValueUnion::ia()
{
    if (uipcWhichMember != UipcMember::ia)
        throw std::runtime_error("value not set");
    return iaUipcValue;
}

const std::vector<int32_t> &LTXC::Uipc::SVs::ValueUnion::ia() const
{
    if (uipcWhichMember != UipcMember::ia)
        throw std::runtime_error("value not set");
    return iaUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::ia(const std::vector<int32_t> &value)
{
    iaUipcValue = value;
    uipcWhichMember = UipcMember::ia;
}

void LTXC::Uipc::SVs::ValueUnion::ia(std::vector<int32_t> &&value)
{
    iaUipcValue = value;
    uipcWhichMember = UipcMember::ia;
}

std::vector<uint32_t> &LTXC::Uipc::SVs::ValueUnion::ua()
{
    if (uipcWhichMember != UipcMember::ua)
        throw std::runtime_error("value not set");
    return uaUipcValue;
}

const std::vector<uint32_t> &LTXC::Uipc::SVs::ValueUnion::ua() const
{
    if (uipcWhichMember != UipcMember::ua)
        throw std::runtime_error("value not set");
    return uaUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::ua(const std::vector<uint32_t> &value)
{
    uaUipcValue = value;
    uipcWhichMember = UipcMember::ua;
}

void LTXC::Uipc::SVs::ValueUnion::ua(std::vector<uint32_t> &&value)
{
    uaUipcValue = value;
    uipcWhichMember = UipcMember::ua;
}

std::vector<double> &LTXC::Uipc::SVs::ValueUnion::da()
{
    if (uipcWhichMember != UipcMember::da)
        throw std::runtime_error("value not set");
    return daUipcValue;
}

const std::vector<double> &LTXC::Uipc::SVs::ValueUnion::da() const
{
    if (uipcWhichMember != UipcMember::da)
        throw std::runtime_error("value not set");
    return daUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::da(const std::vector<double> &value)
{
    daUipcValue = value;
    uipcWhichMember = UipcMember::da;
}

void LTXC::Uipc::SVs::ValueUnion::da(std::vector<double> &&value)
{
    daUipcValue = value;
    uipcWhichMember = UipcMember::da;
}

std::vector<std::string> &LTXC::Uipc::SVs::ValueUnion::sa()
{
    if (uipcWhichMember != UipcMember::sa)
        throw std::runtime_error("value not set");
    return saUipcValue;
}

const std::vector<std::string> &LTXC::Uipc::SVs::ValueUnion::sa() const
{
    if (uipcWhichMember != UipcMember::sa)
        throw std::runtime_error("value not set");
    return saUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::sa(const std::vector<std::string> &value)
{
    saUipcValue = value;
    uipcWhichMember = UipcMember::sa;
}

void LTXC::Uipc::SVs::ValueUnion::sa(std::vector<std::string> &&value)
{
    saUipcValue = value;
    uipcWhichMember = UipcMember::sa;
}

std::vector<LTXC::Uipc::SVs::Object> &LTXC::Uipc::SVs::ValueUnion::oa()
{
    if (uipcWhichMember != UipcMember::oa)
        throw std::runtime_error("value not set");
    return oaUipcValue;
}

const std::vector<LTXC::Uipc::SVs::Object> &LTXC::Uipc::SVs::ValueUnion::oa() const
{
    if (uipcWhichMember != UipcMember::oa)
        throw std::runtime_error("value not set");
    return oaUipcValue;
}

void LTXC::Uipc::SVs::ValueUnion::oa(const std::vector<LTXC::Uipc::SVs::Object> &value)
{
    oaUipcValue = value;
    uipcWhichMember = UipcMember::oa;
}

void LTXC::Uipc::SVs::ValueUnion::oa(std::vector<LTXC::Uipc::SVs::Object> &&value)
{
    oaUipcValue = value;
    uipcWhichMember = UipcMember::oa;
}

LTXC::Uipc::SVs::Site::Site()
    : site()
    , value()
    , dims()
    , isVoid()
{
}

LTXC::Uipc::SVs::Site::Site(const Site& rhs)
    : site(rhs.site)
    , value(rhs.value)
    , dims(rhs.dims)
    , isVoid(rhs.isVoid)
{
}

LTXC::Uipc::SVs::Site::Site(uint32_t site, const LTXC::Uipc::SVs::ValueUnion &value, const std::vector<uint64_t> &dims, bool isVoid)
    : site(site)
    , value(value)
    , dims(dims)
    , isVoid(isVoid)
{
}

LTXC::Uipc::SVs::Site& LTXC::Uipc::SVs::Site::operator=(const Site& rhs)
{
    site = rhs.site;
    value = rhs.value;
    dims = rhs.dims;
    isVoid = rhs.isVoid;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::Site &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(4);
    comms->writeUint(1766001124U);
    comms->writeUint(arg.site);
    comms->writeUint(494360628U);
    arg.value.uipcEncode(comms);
    comms->writeUint(3411638923U);
    comms->writeArrayOfUlong(arg.dims);
    comms->writeUint(1934019810U);
    comms->writeBool(arg.isVoid);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::Site &arg)
{
    arg.site = 0;
    arg.isVoid = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1766001124U:
            arg.site = comms->readUint();
            break;
        case 494360628U:
            arg.value.uipcDecode(comms);
            break;
        case 3411638923U:
            arg.dims = comms->readArrayOfUlong();
            break;
        case 1934019810U:
            arg.isVoid = comms->readBool();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::Uipc::SVs::Var::Var()
    : type()
    , cfg()
    , dims()
    , sites()
    , value()
    , isVoid()
{
}

LTXC::Uipc::SVs::Var::Var(const Var& rhs)
    : type(rhs.type)
    , cfg(rhs.cfg)
    , dims(rhs.dims)
    , sites(rhs.sites)
    , value(rhs.value)
    , isVoid(rhs.isVoid)
{
}

LTXC::Uipc::SVs::Var::Var(LTXC::Uipc::SVs::TYPE type, LTXC::Uipc::SVs::CONFIG cfg, const std::vector<uint64_t> &dims, const std::vector<LTXC::Uipc::SVs::Site> &sites, const LTXC::Uipc::SVs::ValueUnion &value, bool isVoid)
    : type(type)
    , cfg(cfg)
    , dims(dims)
    , sites(sites)
    , value(value)
    , isVoid(isVoid)
{
}

LTXC::Uipc::SVs::Var& LTXC::Uipc::SVs::Var::operator=(const Var& rhs)
{
    type = rhs.type;
    cfg = rhs.cfg;
    dims = rhs.dims;
    sites = rhs.sites;
    value = rhs.value;
    isVoid = rhs.isVoid;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::Var &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(6);
    comms->writeUint(2363381545U);
    uipcEncodeEnum(comms, arg.type);
    comms->writeUint(1436652721U);
    uipcEncodeEnum(comms, arg.cfg);
    comms->writeUint(3411638923U);
    comms->writeArrayOfUlong(arg.dims);
    comms->writeUint(3154160227U);
    comms->writeArrayHeader(arg.sites.size(), 's');
    for (size_t i1 = 0; i1 != arg.sites.size(); ++i1)
        uipcEncodeStruct(comms, arg.sites[i1]);
    comms->writeUint(494360628U);
    arg.value.uipcEncode(comms);
    comms->writeUint(1934019810U);
    comms->writeBool(arg.isVoid);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::Var &arg)
{
    arg.type = LTXC::Uipc::SVs::TYPE::TYPE_NONE;
    arg.cfg = LTXC::Uipc::SVs::CONFIG::CONFIG_NONE;
    arg.isVoid = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2363381545U:
            uipcDecodeEnum(comms, arg.type);
            break;
        case 1436652721U:
            uipcDecodeEnum(comms, arg.cfg);
            break;
        case 3411638923U:
            arg.dims = comms->readArrayOfUlong();
            break;
        case 3154160227U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.sites.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.sites[i4]);
            }
            break;
        case 494360628U:
            arg.value.uipcDecode(comms);
            break;
        case 1934019810U:
            arg.isVoid = comms->readBool();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::Uipc::SVs::BasicVar::BasicVar()
    : arrayOfData()
    , data()
    , arrayType()
{
}

LTXC::Uipc::SVs::BasicVar::BasicVar(const BasicVar& rhs)
    : arrayOfData(rhs.arrayOfData)
    , data(rhs.data)
    , arrayType(rhs.arrayType)
{
}

LTXC::Uipc::SVs::BasicVar::BasicVar(const std::vector<LTXC::Uipc::SVs::BasicVar> &arrayOfData, const LTXC::Uipc::SVs::Var &data, LTXC::Uipc::SVs::TYPE arrayType)
    : arrayOfData(arrayOfData)
    , data(data)
    , arrayType(arrayType)
{
}

LTXC::Uipc::SVs::BasicVar& LTXC::Uipc::SVs::BasicVar::operator=(const BasicVar& rhs)
{
    arrayOfData = rhs.arrayOfData;
    data = rhs.data;
    arrayType = rhs.arrayType;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::BasicVar &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(3);
    comms->writeUint(2004666922U);
    comms->writeArrayHeader(arg.arrayOfData.size(), 's');
    for (size_t i1 = 0; i1 != arg.arrayOfData.size(); ++i1)
        uipcEncodeStruct(comms, arg.arrayOfData[i1]);
    comms->writeUint(2918445923U);
    uipcEncodeStruct(comms, arg.data);
    comms->writeUint(38907884U);
    uipcEncodeEnum(comms, arg.arrayType);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::BasicVar &arg)
{
    arg.arrayType = LTXC::Uipc::SVs::TYPE::TYPE_NONE;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2004666922U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.arrayOfData.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.arrayOfData[i4]);
            }
            break;
        case 2918445923U:
            uipcDecodeStruct(comms, arg.data);
            break;
        case 38907884U:
            uipcDecodeEnum(comms, arg.arrayType);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::Uipc::SVs::BasicVarCom::BasicVarCom() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::Uipc::SVs::BasicVarCom::uipcClassId;
}

LTXC::Uipc::SVs::BasicVarCom::BasicVarCom(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::Uipc::SVs::BasicVarCom::uipcClassId, name))
{
}

LTXC::Uipc::SVs::BasicVarCom::BasicVarCom(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uipc::SVs::BasicVarCom::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::Uipc::SVs::BasicVarCom &LTXC::Uipc::SVs::BasicVarCom::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uipc::SVs::BasicVarCom::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::Uipc::SVs::BasicVarCom::~BasicVarCom()
{
}


LTXC::Uipc::SVs::BasicVar LTXC::Uipc::SVs::BasicVarCom::get(const std::string &input)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4248514160U);
        comms->writeUint(1);
        comms->writeUint(3626513111U); //input
        comms->writeString(input);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::Uipc::SVs::BasicVar uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uipc::SVs::BasicVarCom::get";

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

LTXC::Uipc::SVs::BasicVarComServant::BasicVarComServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::Uipc::SVs::BasicVarComServant::uipcClassId;
}

LTXC::Uipc::SVs::BasicVarComServant::~BasicVarComServant()
{
}

std::vector<uint32_t> LTXC::Uipc::SVs::BasicVarComServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::Uipc::SVs::BasicVarComServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 4248514160U: // get
        {
            std::string input;

            LTXC::Uipc::SVs::BasicVar uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3626513111U:
                    input = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = get(std::move(input));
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
    default:
        return false;
    }
    return true;
}

void LTXC::Uipc::SVs::BasicVarComServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::Uipc::SVs::BasicVar get(const std::string &)");
}

