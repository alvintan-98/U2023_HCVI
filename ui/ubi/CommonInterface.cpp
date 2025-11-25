#include "CommonInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::UBI::UBIReference::UBIReference()
    : Object()
    , Name()
    , DisplayName()
{
}

LTXC::UBI::UBIReference::UBIReference(const UBIReference& rhs)
    : Object(rhs.Object)
    , Name(rhs.Name)
    , DisplayName(rhs.DisplayName)
{
}

LTXC::UBI::UBIReference::UBIReference(const LTXC::Uipc::Object &Object, const std::string &Name, const std::string &DisplayName)
    : Object(Object)
    , Name(Name)
    , DisplayName(DisplayName)
{
}

LTXC::UBI::UBIReference& LTXC::UBI::UBIReference::operator=(const UBIReference& rhs)
{
    Object = rhs.Object;
    Name = rhs.Name.c_str();
    DisplayName = rhs.DisplayName.c_str();
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::UBIReference &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(3);
    comms->writeUint(2936123098U);
    comms->writeObject(arg.Object);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::UBIReference &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2936123098U:
            arg.Object = comms->readObject();
            break;
        case 4262580536U:
            arg.Name = comms->readString();
            break;
        case 3786665039U:
            arg.DisplayName = comms->readString();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::ExpressionValue::ExpressionValue()
    : Valid()
    , Name()
    , Expr()
    , Units()
    , Range()
{
}

LTXC::UBI::ExpressionValue::ExpressionValue(const ExpressionValue& rhs)
    : Valid(rhs.Valid)
    , Name(rhs.Name)
    , Expr(rhs.Expr)
    , Units(rhs.Units)
    , Range(rhs.Range)
{
}

LTXC::UBI::ExpressionValue::ExpressionValue(bool Valid, const std::string &Name, const std::string &Expr, const std::string &Units, const std::string &Range)
    : Valid(Valid)
    , Name(Name)
    , Expr(Expr)
    , Units(Units)
    , Range(Range)
{
}

LTXC::UBI::ExpressionValue& LTXC::UBI::ExpressionValue::operator=(const ExpressionValue& rhs)
{
    Valid = rhs.Valid;
    Name = rhs.Name.c_str();
    Expr = rhs.Expr.c_str();
    Units = rhs.Units.c_str();
    Range = rhs.Range.c_str();
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::ExpressionValue &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(5);
    comms->writeUint(1304828667U);
    comms->writeBool(arg.Valid);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(1180182301U);
    comms->writeString(arg.Expr);
    comms->writeUint(678517581U);
    comms->writeString(arg.Units);
    comms->writeUint(1380349261U);
    comms->writeString(arg.Range);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::ExpressionValue &arg)
{
    arg.Valid = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1304828667U:
            arg.Valid = comms->readBool();
            break;
        case 4262580536U:
            arg.Name = comms->readString();
            break;
        case 1180182301U:
            arg.Expr = comms->readString();
            break;
        case 678517581U:
            arg.Units = comms->readString();
            break;
        case 1380349261U:
            arg.Range = comms->readString();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::GetDataContext::GetDataContext()
    : sites()
{
}

LTXC::UBI::GetDataContext::GetDataContext(const GetDataContext& rhs)
    : sites(rhs.sites)
{
}

LTXC::UBI::GetDataContext::GetDataContext(const std::vector<uint64_t> &sites)
    : sites(sites)
{
}

LTXC::UBI::GetDataContext& LTXC::UBI::GetDataContext::operator=(const GetDataContext& rhs)
{
    sites = rhs.sites;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::GetDataContext &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(1);
    comms->writeUint(3154160227U);
    comms->writeArrayOfUlong(arg.sites);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::GetDataContext &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 3154160227U:
            arg.sites = comms->readArrayOfUlong();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

