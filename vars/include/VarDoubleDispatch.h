#pragma once

#include <templates/Traits.h>
#include <boost/static_assert.hpp>


/* Double dispatch code to convert runtime TYPE/CFG to compile-time TYPE/CFG */

template<class FT>
struct dispatch_return_type
{
    // This trick creates a T at compile time without needing to use any constructor, which may be disabled
    static FT F_helper();
    // Determine the return type of the function or functor T
    typedef __typeof__(F_helper().template operator()<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE>()) type;
};

// Only execute callback for types that have a valid external type
template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG, bool valid = sv_traits::types<TYPE,CFG>::valid_external_type>
struct SV_DoubleDispatchImpl
{
    template<class FT>
    static typename dispatch_return_type<FT>::type execute(FT f)
    {
        return f.template operator()<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE>();
    }
};

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct SV_DoubleDispatchImpl<TYPE,CFG,true>
{
    template<class FT>
    static typename dispatch_return_type<FT>::type execute(FT f)
    {
        return f.template operator()<TYPE,CFG>();
    }
};

template<UTL::SV_TYPE TYPE, class FT>
typename dispatch_return_type<FT>::type SV_DoubleDispatch(UTL::SV_CONFIG cfg, FT f)
{
    switch(cfg)
    {
    case UTL::SV_SCALAR_S:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_SCALAR_S>::execute(f);
        break;
    case UTL::SV_SCALAR_M:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_SCALAR_M>::execute(f);
        break;
    case UTL::SV_ARRAY_S1D:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_ARRAY_S1D>::execute(f);
        break;
    case UTL::SV_ARRAY_M1D:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_ARRAY_M1D>::execute(f);
        break;
    case UTL::SV_ARRAY_S2D:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_ARRAY_S2D>::execute(f);
        break;
    case UTL::SV_ARRAY_M2D:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_ARRAY_M2D>::execute(f);
        break;
    case UTL::SV_LIST_S:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_LIST_S>::execute(f);
        break;
    case UTL::SV_LIST_M:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_LIST_M>::execute(f);
        break;
    case UTL::SV_ARRAY_S3D:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_ARRAY_S3D>::execute(f);
        break;
    case UTL::SV_ARRAY_M3D:
        return SV_DoubleDispatchImpl<TYPE,UTL::SV_ARRAY_M3D>::execute(f);
        break;
    default: break;
    }

    // Anything else goes to NONE:
    return SV_DoubleDispatchImpl<TYPE,UTL::SV_CONFIG_NONE>::execute(f);
}

template<class FT>
typename dispatch_return_type<FT>::type SV_DoubleDispatch(UTL::SV_TYPE type, UTL::SV_CONFIG cfg, FT f)
{
    switch(type)
    {
    case UTL::SV_INT:
        return SV_DoubleDispatch<UTL::SV_INT>(cfg, f);
        break;
    case UTL::SV_UINT:
        return SV_DoubleDispatch<UTL::SV_UINT>(cfg, f);
        break;
    case UTL::SV_FLOAT:
        return SV_DoubleDispatch<UTL::SV_FLOAT>(cfg, f);
        break;
    case UTL::SV_BOOL:
        return SV_DoubleDispatch<UTL::SV_BOOL>(cfg, f);
        break;
    case UTL::SV_STRING:
        return SV_DoubleDispatch<UTL::SV_STRING>(cfg, f);
        break;
    case UTL::SV_OBJECT:
        return SV_DoubleDispatch<UTL::SV_OBJECT>(cfg, f);
        break;
    case UTL::SV_ENUM:
        return SV_DoubleDispatch<UTL::SV_ENUM>(cfg, f);
        break;
    case UTL::SV_PIN:
        return SV_DoubleDispatch<UTL::SV_PIN>(cfg, f);
        break;
    default: break;
    }

    // Anything else goes to NONE:
    return SV_DoubleDispatchImpl<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE>::execute(f);
}

// End double dispatch code
