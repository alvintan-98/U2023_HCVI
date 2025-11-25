#pragma once
#include "uxi/UxiIf.h"

//-----------------------------------------------------------------------------
//
// This class implements the Objects servant.
//
//-----------------------------------------------------------------------------

class ObjectsImpl : public LTXC::Uxi::ObjectsServant
{
public:
    ObjectsImpl();
    ~ObjectsImpl();

    virtual std::string GetActive(LTXC::Uxi::ObjectType Type) override;
    virtual void SetActive(LTXC::Uxi::ObjectType Type, std::string &&ObjectName) override;
    virtual std::vector<std::string> GetNames(LTXC::Uxi::ObjectType Type) override;
};
