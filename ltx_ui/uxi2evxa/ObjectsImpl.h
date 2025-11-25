#pragma once

#include "uxi/idl/UxiIf.h"

//-----------------------------------------------------------------------------
//
// This class implements the Objects servant.
//
//-----------------------------------------------------------------------------

class ObjectsImpl : public LTXC::Uxi::ObjectsServant
{
public:
    ObjectsImpl();
    virtual ~ObjectsImpl();

    virtual std::string              GetActive(LTXC::Uxi::ObjectType Type) CLASS_MEMBER_OVERRIDE;
    virtual void                     SetActive(LTXC::Uxi::ObjectType Type, std::string&& ObjectName) CLASS_MEMBER_OVERRIDE;
    virtual std::vector<std::string> GetNames(LTXC::Uxi::ObjectType Type) CLASS_MEMBER_OVERRIDE;
};
