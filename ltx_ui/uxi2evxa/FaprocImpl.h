#include "uxi/idl/UxiIf.h"

//-----------------------------------------------------------------------------
//
// This class implements the FaprocImpl servant.
//
//-----------------------------------------------------------------------------

class FaprocImpl : public LTXC::Uxi::FamoduleServant
{
public:
    virtual bool                     Invoke(std::string&& Command) CLASS_MEMBER_OVERRIDE;
    virtual bool                     InvokeParam(std::string&& Command, std::string&& Param) CLASS_MEMBER_OVERRIDE;
    virtual bool                     InvokeSite(std::string&& Command, uint32_t Site) CLASS_MEMBER_OVERRIDE;
    virtual bool                     InvokeParamSite(std::string&& Command, std::string&& Param, uint32_t Site) CLASS_MEMBER_OVERRIDE;
    virtual bool                     SetInt(std::string&& Token, int32_t Value) CLASS_MEMBER_OVERRIDE;
    virtual bool                     SetSiteInt(std::string&& Token, int32_t Value, uint32_t Site) CLASS_MEMBER_OVERRIDE;
    virtual bool                     SetString(std::string&& Token, std::string&& Value) CLASS_MEMBER_OVERRIDE;
    virtual bool                     SetSiteString(std::string&& Token, std::string&& Value, uint32_t Site) CLASS_MEMBER_OVERRIDE;
    virtual int32_t                  GetInt(std::string&& Token) CLASS_MEMBER_OVERRIDE;
    virtual int32_t                  GetSiteInt(std::string&& Token, uint32_t Site) CLASS_MEMBER_OVERRIDE;
    virtual std::string              GetString(std::string&& Token) CLASS_MEMBER_OVERRIDE;
    virtual std::string              GetSiteString(std::string&& Token, uint32_t Site) CLASS_MEMBER_OVERRIDE;
    virtual std::vector<std::string> GetEquipmentList() CLASS_MEMBER_OVERRIDE;
    virtual void                     SendCommand(std::string&& /* Command*/, std::string&& /* StringParam*/, int32_t /* LongParam*/, bool /* BoolParam*/) CLASS_MEMBER_OVERRIDE;
};
