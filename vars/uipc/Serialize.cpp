#include <type_traits>
#include "Serialize.h"

#include "VarDoubleDispatch.h"

#include "VarInternals.h"

namespace SVs = LTXC::Uipc::SVs;

namespace LTXC {

namespace
{
    SVs::TYPE GetType(UTL::SV_TYPE type)
    {
        switch(type)
        {
        case UTL::SV_INT:       return SVs::TYPE::TYPE_INT;
        case UTL::SV_UINT:      return SVs::TYPE::TYPE_UINT;
        case UTL::SV_FLOAT:     return SVs::TYPE::TYPE_FLOAT;
        case UTL::SV_BOOL:      return SVs::TYPE::TYPE_BOOL;
        case UTL::SV_STRING:    return SVs::TYPE::TYPE_STRING;
        case UTL::SV_PIN:       return SVs::TYPE::TYPE_PIN;
        case UTL::SV_OBJECT:    return SVs::TYPE::TYPE_OBJECT;
        case UTL::SV_ENUM:      return SVs::TYPE::TYPE_ENUM;
        case UTL::SV_ARRAY_OF:  return SVs::TYPE::TYPE_ARRAY_OF;
        default:                return SVs::TYPE::TYPE_NONE;
        }
    }
    SVs::CONFIG GetConfig(UTL::SV_CONFIG cfg)
    {
        switch(cfg)
        {
        case UTL::SV_SCALAR_S:  return SVs::CONFIG::CONFIG_SCALAR_S;
        case UTL::SV_SCALAR_M:  return SVs::CONFIG::CONFIG_SCALAR_M;
        case UTL::SV_ARRAY_S1D: return SVs::CONFIG::CONFIG_ARRAY_S1D;
        case UTL::SV_ARRAY_M1D: return SVs::CONFIG::CONFIG_ARRAY_M1D;
        case UTL::SV_ARRAY_S2D: return SVs::CONFIG::CONFIG_ARRAY_S2D;
        case UTL::SV_ARRAY_M2D: return SVs::CONFIG::CONFIG_ARRAY_M2D;
        case UTL::SV_ARRAY_S3D: return SVs::CONFIG::CONFIG_ARRAY_S3D;
        case UTL::SV_ARRAY_M3D: return SVs::CONFIG::CONFIG_ARRAY_M3D;
        case UTL::SV_LIST_S:    return SVs::CONFIG::CONFIG_LIST_S;
        case UTL::SV_LIST_M:    return SVs::CONFIG::CONFIG_LIST_M;
        default:                return SVs::CONFIG::CONFIG_NONE;
        }
    }

    // Get Dimensions implementation for 1D, 2D, and 3D
    template<class T, UTL::SV_CONFIG CFG = T::CFG>
    struct GetDims
    {
        std::vector<size_t> operator()(T const & var) const
        {
            return std::vector<size_t>{};
        }
    };

    template<class T>
    struct GetDims<T, UTL::SV_ARRAY_S1D>
    {
        std::vector<size_t> operator()(T const & var) const
        {
            return std::vector<size_t>{ 
                static_cast<size_t>(var.GetSize(0))
            };
        }
    };

    template<class T>
    struct GetDims<T, UTL::SV_ARRAY_S2D>
    {
        std::vector<size_t> operator()(T const & var) const
        {
            return std::vector<size_t>{ 
                static_cast<size_t>(var.GetSize(2)),
                static_cast<size_t>(var.GetSize(1))
            };
        }
    };

    template<class T>
    struct GetDims<T, UTL::SV_ARRAY_S3D>
    {
        std::vector<size_t> operator()(T const & var) const
        {
            return std::vector<size_t>{ 
                static_cast<size_t>(var.GetSize(3)),
                static_cast<size_t>(var.GetSize(2)),
                static_cast<size_t>(var.GetSize(1))
            };
        }
    };

    // SL is essentially S1D:
    template<class T> struct GetDims<T, UTL::SV_LIST_S> : GetDims<T, UTL::SV_ARRAY_S1D> {};

    // Multisite give the same return as single site:
    template<class T> struct GetDims<T, UTL::SV_ARRAY_M1D> : GetDims<T, UTL::SV_ARRAY_S1D> {};
    template<class T> struct GetDims<T, UTL::SV_ARRAY_M2D> : GetDims<T, UTL::SV_ARRAY_S2D> {};
    template<class T> struct GetDims<T, UTL::SV_ARRAY_M3D> : GetDims<T, UTL::SV_ARRAY_S3D> {};
    
    // Wrapper for storing values in the union...
    template<class T> struct SetValueUnion {};

    template<>
    struct SetValueUnion<bool>
    {
        void operator()(SVs::ValueUnion & u, bool v) { u.bv(v); }
    };

    template<>
    struct SetValueUnion<int32_t>
    {
        void operator()(SVs::ValueUnion & u, int32_t v) { u.iv(v); }
    };

    template<>
    struct SetValueUnion<uint32_t>
    {
        void operator()(SVs::ValueUnion & u, uint32_t v) { u.uv(v); }
    };

    template<>
    struct SetValueUnion<double>
    {
        void operator()(SVs::ValueUnion & u, double v) { u.dv(v); }
    };

    template<>
    struct SetValueUnion<std::string>
    {
        void operator()(SVs::ValueUnion & u, std::string && v) { u.sv(std::forward<std::string>(v)); }
        void operator()(SVs::ValueUnion & u, std::string const & v) { u.sv(v); }
    };

    template<>
    struct SetValueUnion<UTL::StringS>
    {
        void operator()(SVs::ValueUnion & u, UTL::StringS const & v) { u.sv(v.operator const char *()); }
    };

    template<>
    struct SetValueUnion<UTL::Object>
    {
        void operator()(SVs::ValueUnion & u, UTL::Object const & v) { /* u.ov(std::forward<LTXC::Uipc::Object>(v)); */ }
    };

    template<>
    struct SetValueUnion<std::vector<bool>>
    {
        void operator()(SVs::ValueUnion & u, std::vector<bool> && v) { u.ba(std::forward<std::vector<bool>>(v)); }
        void operator()(SVs::ValueUnion & u, std::vector<bool> const & v) { u.ba(v); }
    };

    template<>
    struct SetValueUnion<std::vector<int32_t>>
    {
        void operator()(SVs::ValueUnion & u, std::vector<int32_t> && v) { u.ia(std::forward<std::vector<int32_t>>(v)); }
        void operator()(SVs::ValueUnion & u, std::vector<int32_t> const & v) { u.ia(v); }
    };

    template<>
    struct SetValueUnion<std::vector<uint32_t>>
    {
        void operator()(SVs::ValueUnion & u, std::vector<uint32_t> && v) { u.ua(std::forward<std::vector<uint32_t>>(v)); }
        void operator()(SVs::ValueUnion & u, std::vector<uint32_t> const & v) { u.ua(v); }
    };

    template<>
    struct SetValueUnion<std::vector<double>>
    {
        void operator()(SVs::ValueUnion & u, std::vector<double> && v) { u.da(std::forward<std::vector<double>>(v)); }
        void operator()(SVs::ValueUnion & u, std::vector<double> const & v) { u.da(v); }
    };

    template<>
    struct SetValueUnion<std::vector<UTL::StringS>>
    {
        void operator()(SVs::ValueUnion & u, std::vector<UTL::StringS> const & v)
        {
            std::vector<std::string> vec;
            vec.reserve(v.size());
            for(unsigned i = 0; i < v.size(); ++i)
            {
                auto & val = v[i];
                vec.emplace_back(val);
            }
            u.sa(std::move(vec));
        }
    };

    template<>
    struct SetValueUnion<std::vector<UTL::Object>>
    {
        void operator()(SVs::ValueUnion & u, std::vector<UTL::Object> && v) { /* u.oa(std::forward<std::vector<LTXC::Uipc::Object>>(v)); */ }
        void operator()(SVs::ValueUnion & u, std::vector<UTL::Object> const & v) { /* u.oa(std::forward<std::vector<LTXC::Uipc::Object>>(v)); */ }
    };

    template<class T, UTL::SV_TYPE = T::TYPE>
    struct SetScalarValueUnion
    {
        void operator()(SVs::ValueUnion & u, T const & var) const
        {
            SetValueUnion<typename T::type>()(u, var.GetScalarValue());            
        }
    };

    // The following types don't support GetScalarValue:
    template<>
    struct SetScalarValueUnion<UTL::PinM>
    {
        void operator()(SVs::ValueUnion &, UTL::PinM const &) const {}
    };
    template<>
    struct SetScalarValueUnion<UTL::PinML>
    {
        void operator()(SVs::ValueUnion &, UTL::PinML const &) const {}
    };
    template<class T>
    struct SetScalarValueUnion<T, UTL::SV_STRING>
    {
        void operator()(SVs::ValueUnion &, T const &) const {}
    };
    template<class T>
    struct SetScalarValueUnion<T, UTL::SV_OBJECT>
    {
        void operator()(SVs::ValueUnion &, T const &) const {}
    };

    struct false_ { enum { value = false }; };
    struct true_ { enum { value = true }; };

    template<UTL::SV_CONFIG CFG> struct is_multisite : false_ {};
    template<> struct is_multisite<UTL::SV_SCALAR_M>  : true_ {};
    template<> struct is_multisite<UTL::SV_ARRAY_M1D> : true_ {};
    template<> struct is_multisite<UTL::SV_ARRAY_M2D> : true_ {};
    template<> struct is_multisite<UTL::SV_ARRAY_M3D> : true_ {};
    template<> struct is_multisite<UTL::SV_LIST_M> : true_ {};


    template<class T, UTL::SV_CONFIG CFG = T::CFG>
    struct GetData
    {
        void operator()(SVs::Var & v, T const & b) const
        {
            auto const * ptr = CommonUtils<T::TYPE, T::CFG>::GetPtr(b);
            if (!ptr)
                return;
            auto const & arr = ptr->GetArray();
            
            auto data = arr.getVectorCopy();

            typedef 
                typename std::remove_const<
                    typename std::remove_reference<decltype(data)>::type
                >::type type;

            SetValueUnion<type>()(v.value, std::move(data));
        }
    };

    template<class T>
    struct GetData<T, UTL::SV_LIST_S>
    {
        void operator()(SVs::Var & v, T const & b) const
        {
            auto const * ptr = CommonUtils<T::TYPE, T::CFG>::GetPtr(b);
            if (!ptr)
                return;
            auto const & data = ptr->data();
            typedef 
                typename std::remove_const<
                    typename std::remove_reference<decltype(data)>::type
                >::type type;
            SetValueUnion<type>()(v.value, data);
        }
    };

    template<class T>
    struct GetData<T, UTL::SV_SCALAR_S>
    {
        void operator()(SVs::Var & v, T const & b) const
        {
            auto const * ptr = CommonUtils<T::TYPE, T::CFG>::GetPtr(b);
            if (!ptr)
                return;
            typedef typename sv_traits::types<T::TYPE,T::CFG>::data_type ST;
            SetValueUnion<ST>()(v.value, ptr->GetValue());
        }
    };


    template<class T, bool M = is_multisite<T::CFG>::value> struct ConvertValue {};

    // Singlesite
    template<class T>
    struct ConvertValue<T, false>
    {
        void operator()(SVs::Var & v, T const & b) const
        {
            GetData<T>()(v, b);
        }
    };

    // Multisite
    template<class T>
    struct ConvertValue<T, true>
    {
        void operator()(SVs::Var & v, T const & b) const
        {
            auto const * ptr = CommonUtils<T::TYPE, T::CFG>::GetPtr(b);
            if (!ptr)
                return;

            auto const & internalData = *ptr;

            UTL::SiteIter it = UTL::LoadedSites.Begin();
            for(; !it.End(); ++it)
            {
                UTL::SITE site = *it;
                auto sVar = LTXC::MakeUipc(internalData[site]);

                SVs::Site siteVal {};
                siteVal.site = static_cast<unsigned int>(site);
                siteVal.value = std::move(sVar.data.value);
                if (T::CFG == UTL::SV_LIST_M)
                    siteVal.dims = std::move(sVar.data.dims);
                siteVal.isVoid = sVar.data.isVoid;
                v.sites.emplace_back(std::move(siteVal));
            }
        }
    };

    template<>
    struct ConvertValue<UTL::PinM, true>
    {
        void operator()(SVs::Var & v, UTL::PinM const & b) const
        {
            v.value.sv(b.GetName().operator const char *());
        }
    };

    template<>
    struct ConvertValue<UTL::PinML, true>
    {
        void operator()(SVs::Var & v, UTL::PinML const & b) const
        {
            SVs::PinML grp;
            grp.name = b.GetName().operator const char *();
            UTL::PinMLIter it = b.Begin();
            for(; !it.End(); ++it)
            {
                grp.pins.emplace_back((*it).GetName().operator const char *());
            }
            v.value.pv(grp);
        }
    };

    // The Dispatch
    template<class T>
    SVs::BasicVar Convert(T const & var)
    {
        SVs::BasicVar ret {};

        ret.data.type = GetType(T::TYPE);
        ret.data.cfg  = GetConfig(T::CFG);

        // Process UTL_VOID early
        if (!var.Valid())
        {
            ret.data.isVoid = true;
            return ret;
        }

        // Always get dims, will short circuit to an empty array
        // for non-array types
        ret.data.dims = GetDims<T>()(var);

        // Next, scalar values
        if (var.GetDataConfig() == UTL::SV_SCALAR_S && T::TYPE != UTL::SV_STRING && T::TYPE != UTL::SV_PIN)
        {
            SetScalarValueUnion<T>()(ret.data.value, var);
            return ret;
        }

        // Next, either we're multisite or single site
        // Split that out here.
        ConvertValue<T>()(ret.data, var);

        return ret;



    }

    // An empty basic var doesn't need to be anything other than empty
    SVs::BasicVar Convert(UTL::BasicVar const & var)
    {
        return SVs::BasicVar{};
    }

    struct Dispatcher
    {
        template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
        void operator()() const
        {
            typedef sv_traits::types<TYPE,CFG> type;
            typedef typename type::external_type ext_type;

            ext_type const & var = static_cast<ext_type const &>(bv);
            ret = Convert(var);
        }
        UTL::BasicVar const & bv;
        SVs::BasicVar & ret;
    };
}

SVs::BasicVar MakeUipc(UTL::BasicVar const & val)
{
    SVs::BasicVar ret {};

    UTL::SV_TYPE type = val.GetType();

    // ArrayOf...
    if (type == UTL::SV_ARRAY_OF)
    {
        auto & arr = static_cast<UTL::ArrayOfBasicVar const &>(val);

        ret.arrayType = GetType(arr.GetArrayType());

        size_t size = arr.GetSize();
        ret.arrayOfData.reserve(size);
        for(size_t it = 0; it < size; ++it)
        {
            ret.arrayOfData.emplace_back(MakeUipc(arr[it]));
        }
        return ret;
    }

    // Everything else.
    // Note that SV_DoubleDispatch does nothing for SV_ARRAY_OF type, which is what we want.
    SV_DoubleDispatch(val.GetType(), val.GetConfig(), Dispatcher { val, ret });

    return ret;
}


}
