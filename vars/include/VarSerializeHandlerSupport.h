#pragma once

#include "templates/ExtendedData.h"
#include "dev/UnisonErrors.h"
template<class Archive>
struct VarSerializeHandlerBase
{
    VarSerializeHandlerBase()
    {
        if (GetHandler())
            utl_SVReportError(UTL_ERR_INTERNAL, "Serialization handler already set");
        SetHandler(this);
    }
    virtual ~VarSerializeHandlerBase()
    {
        if (GetHandler() == this)
            SetHandler(NULL);
    }
    virtual bool handles(UTL::SV_TYPE type, UTL::SV_CONFIG cfg) const = 0;
    virtual void execute(Archive & ar, UTL::BasicVar & bv, UTL::SV_TYPE type, UTL::SV_CONFIG cfg, const unsigned int version) = 0;


    static bool Handle(Archive & ar, UTL::BasicVar & bv, UTL::SV_TYPE type, UTL::SV_CONFIG cfg, const unsigned int version)
    {
        VarSerializeHandlerBase * ptr = GetHandler();
        if (ptr && ptr->handles(type,cfg))
        {
            ptr->execute(ar, bv, type, cfg, version);
            return true;
        }
        return false;
    }

    static VarSerializeHandlerBase * GetHandler()
    {
        return handler;
    }
    
    static void SetHandler(VarSerializeHandlerBase * ptr)
    {
        handler = ptr;
    }
private:
    static VarSerializeHandlerBase * handler;
};
template<class Archive> VarSerializeHandlerBase<Archive> * VarSerializeHandlerBase<Archive>::handler = NULL;
