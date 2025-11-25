#include <type_traits>
#include "UnisonVars.h"
#include "SVs.h"

#include "VarDoubleDispatch.h"

#include "VarInternals.h"

namespace SVs = LTXC::Uipc::SVs;

namespace LTXC {

    UTL::SV_TYPE GetType(SVs::TYPE type)
    {
        switch(type)
        {
        case SVs::TYPE::TYPE_INT:       return UTL::SV_INT;
        case SVs::TYPE::TYPE_UINT:      return UTL::SV_UINT;
        case SVs::TYPE::TYPE_FLOAT:     return UTL::SV_FLOAT;
        case SVs::TYPE::TYPE_BOOL:      return UTL::SV_BOOL;
        case SVs::TYPE::TYPE_STRING:    return UTL::SV_STRING;
        case SVs::TYPE::TYPE_PIN:       return UTL::SV_PIN;
        case SVs::TYPE::TYPE_OBJECT:    return UTL::SV_OBJECT;
        case SVs::TYPE::TYPE_ENUM:      return UTL::SV_ENUM;
        case SVs::TYPE::TYPE_ARRAY_OF:  return UTL::SV_ARRAY_OF;
        default:                return UTL::SV_TYPE_NONE;
        }
    }

    UTL::SV_CONFIG GetConfig(SVs::CONFIG cfg)
    {
        switch(cfg)
        {
        case SVs::CONFIG::CONFIG_SCALAR_S:  return UTL::SV_SCALAR_S;
        case SVs::CONFIG::CONFIG_SCALAR_M:  return UTL::SV_SCALAR_M;
        case SVs::CONFIG::CONFIG_ARRAY_S1D: return UTL::SV_ARRAY_S1D;
        case SVs::CONFIG::CONFIG_ARRAY_M1D: return UTL::SV_ARRAY_M1D;
        case SVs::CONFIG::CONFIG_ARRAY_S2D: return UTL::SV_ARRAY_S2D;
        case SVs::CONFIG::CONFIG_ARRAY_M2D: return UTL::SV_ARRAY_M2D;
        case SVs::CONFIG::CONFIG_ARRAY_S3D: return UTL::SV_ARRAY_S3D;
        case SVs::CONFIG::CONFIG_ARRAY_M3D: return UTL::SV_ARRAY_M3D;
        case SVs::CONFIG::CONFIG_LIST_S:    return UTL::SV_LIST_S;
        case SVs::CONFIG::CONFIG_LIST_M:    return UTL::SV_LIST_M;
        default:                return UTL::SV_CONFIG_NONE;
        }
    }

namespace
{

    //Enums needs typ_info when calling resize for dims
    template<class T, UTL::SV_TYPE TYPE = T::TYPE>
    struct Resize1D
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
            var.Resize(bv.data.dims[0]);
        }
    };

    template<class T>
    struct Resize1D<T, UTL::SV_ENUM>
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
            var.Resize(typeid(T),bv.data.dims[0]); 
        }
    };

    template<class T, UTL::SV_TYPE TYPE = T::TYPE>
    struct Resize2D
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
            var.Resize(bv.data.dims[0], bv.data.dims[1]);
        }
    };

    template<class T>
    struct Resize2D<T, UTL::SV_ENUM>
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
            var.Resize(typeid(T),bv.data.dims[0], bv.data.dims[1]);
        }
    };

    template<class T, UTL::SV_TYPE TYPE = T::TYPE>
    struct Resize3D
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
            var.Resize(bv.data.dims[0], bv.data.dims[1], bv.data.dims[2]);
        }
    };

    template<class T>
    struct Resize3D<T, UTL::SV_ENUM>
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
            var.Resize(typeid(T),bv.data.dims[0], bv.data.dims[1], bv.data.dims[2]);
        }
    };

    // Sets Dimensions for 1D, 2D, and 3D
    template<class T, UTL::SV_CONFIG CFG = T::CFG>
    struct SetDims
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
        }
    };

    template<class T>
    struct SetDims<T, UTL::SV_ARRAY_S1D>
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
            Resize1D<T>()(var, bv);
        }
    };

    template<class T>
    struct SetDims<T, UTL::SV_ARRAY_S2D>
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
            Resize2D<T>()(var, bv);
        }
    };

    template<class T>
    struct SetDims<T, UTL::SV_ARRAY_S3D>
    {
        void operator()(T & var, SVs::BasicVar const &bv) const
        {
            Resize3D<T>()(var, bv);
        }
    };

    // SL is essentially S1D:
    template<class T> struct SetDims<T, UTL::SV_LIST_S> : SetDims<T, UTL::SV_ARRAY_S1D> {};

    // Multisite give the same return as single site:
    template<class T> struct SetDims<T, UTL::SV_ARRAY_M1D> : SetDims<T, UTL::SV_ARRAY_S1D> {};
    template<class T> struct SetDims<T, UTL::SV_ARRAY_M2D> : SetDims<T, UTL::SV_ARRAY_S2D> {};
    template<class T> struct SetDims<T, UTL::SV_ARRAY_M3D> : SetDims<T, UTL::SV_ARRAY_S3D> {};


    template<class T>
    void copyToSV(UTL::BasicVar &var, std::vector<T> const & vec)
    {   
        T *start, *end;
        UTL_SV_Helpers::GetPointers(var, start, end);
        if(start && (end - start) >= vec.size())
            std::copy( vec.begin(), vec.end(), start );
    }
    template<>
    void copyToSV(UTL::BasicVar &var, std::vector<std::string> const & vec)
    {
        UTL::StringS *start, *end;
        UTL_SV_Helpers::GetPointers(var, start, end);
        unsigned size = (end - start);
        if(start && size >= vec.size())
        {
            for(unsigned i = 0; i < vec.size(); ++i)
            {
                start[i] = vec[i].c_str();
            }
        }
    }

    //Set single value
    template<class T, UTL::SV_TYPE TYPE = T::TYPE>
    struct SetValue
    {
        void operator()(T & var, SVs::ValueUnion const &val) const
        {
        }
    };

    template<class T>
    struct SetValue<T, UTL::SV_BOOL>
    {
        void operator()(T & var, SVs::ValueUnion const &val) const
        {
            auto const&  type = val.uipcGetWhichMember();
            if(type == SVs::ValueUnion::UipcMember::bv)
                var = val.bv();
            else if(type == SVs::ValueUnion::UipcMember::ba)
                copyToSV<bool>(var, val.ba());
        }
    };

    template<class T>
    struct SetValue<T, UTL::SV_INT>
    {
        void operator()(T & var, SVs::ValueUnion const &val) const
        {
            auto const &  type = val.uipcGetWhichMember();
            if(type == SVs::ValueUnion::UipcMember::iv)
                var = val.iv();
            else if(type == SVs::ValueUnion::UipcMember::ia)
                copyToSV<int>(var, val.ia());
        }
    };

    template<class T>
    struct SetValue<T, UTL::SV_UINT>
    {
        void operator()(T & var, SVs::ValueUnion const &val) const
        {
            auto const&  type = val.uipcGetWhichMember();
            if(type == SVs::ValueUnion::UipcMember::uv)
                var = val.uv();
            else if (type == SVs::ValueUnion::UipcMember::ua)
                copyToSV<unsigned>(var, val.ua());
        }
    };

    template<class T>
    struct SetValue<T, UTL::SV_FLOAT>
    {
        void operator()(T & var, SVs::ValueUnion const &val) const
        {
            auto const&  type = val.uipcGetWhichMember();
            if(type == SVs::ValueUnion::UipcMember::dv)
                var = val.dv();
            else if(type == SVs::ValueUnion::UipcMember::da) 
                copyToSV<double>(var, val.da());
        }
    };

    template<class T>
    struct SetValue<T, UTL::SV_STRING>
    {
        void operator()(T & var, SVs::ValueUnion const &val) const
        {
            auto const&  type = val.uipcGetWhichMember();
            if(type == SVs::ValueUnion::UipcMember::sv)
                var = val.sv().c_str();
            else if(type == SVs::ValueUnion::UipcMember::sa)
                copyToSV<std::string>(var, val.sa());
        }
    };

    template<class T>
    struct SetValue<T, UTL::SV_OBJECT>
    {
        void operator()(T & var, SVs::ValueUnion const &val) const
        {
            auto const&  type = val.uipcGetWhichMember();
            if(type == SVs::ValueUnion::UipcMember::ov){}
        }
    };

    template<class T>
    struct SetValue<T, UTL::SV_PIN>
    {
        void operator()(T & var, SVs::ValueUnion const &val) const
        {
            auto const&  type = val.uipcGetWhichMember();
            //PinM
            if(type == SVs::ValueUnion::UipcMember::sv)
            {
                var = val.sv().c_str();
            }
        }
    }; 

       

    struct false_ { enum { value = false }; };
    struct true_ { enum { value = true }; };

    template<UTL::SV_CONFIG CFG> struct is_multisite : false_ {};
    template<> struct is_multisite<UTL::SV_SCALAR_M>  : true_ {};
    template<> struct is_multisite<UTL::SV_ARRAY_M1D> : true_ {};
    template<> struct is_multisite<UTL::SV_ARRAY_M2D> : true_ {};
    template<> struct is_multisite<UTL::SV_ARRAY_M3D> : true_ {};
    template<> struct is_multisite<UTL::SV_LIST_M> : true_ {};

    template<typename T, bool M = is_multisite<T::CFG>::value> struct ConvertValue {};

    //Singlesite
    template<typename T>
    struct ConvertValue<T, false>
    {
        void operator()(SVs::BasicVar const & v, T & b) const
        {
            SetValue<T>()(b, v.data.value);
        }
    };

    //Multisite
    template<class T>
    struct ConvertValue<T, true>
    {
        void operator()(SVs::BasicVar const & bv, T & multiSlotVar) const
        {
            if(bv.data.value.uipcGetWhichMember() != SVs::ValueUnion::UipcMember::na)
            {
                SetValue<T>()(multiSlotVar, bv.data.value);
            }
            else
            {
                auto const * ptr = CommonUtils<T::TYPE, T::CFG>::GetPtr(multiSlotVar);
                if(!ptr)
                    return;
                auto & internalData = *ptr;

                for(unsigned i = 0; i < bv.data.sites.size(); ++i)
                {
                    auto & site = bv.data.sites[i];
                    typedef
                        typename std::remove_const<
                            typename std::remove_reference<decltype(internalData[UTL::SITE(site.site)])>::type
                               >::type type;
                        
                    if(site.isVoid)
                    {
                        multiSlotVar[UTL::SITE(site.site)] = UTL::UTL_VOID;
                    }
                    else
                    {
                        type siteValue = internalData[UTL::SITE(site.site)];
                        SetValue<type>()(siteValue, site.value);
                        multiSlotVar[UTL::SITE(site.site)] = siteValue;
                    }
                }
            }
        }
    };

    template<>
    struct ConvertValue<UTL::PinM, true>
    {
        void operator()(SVs::BasicVar const & v, UTL::PinM & b) const
        {
            SetValue<UTL::PinM>()(b, v.data.value);
        }
    };

    template<>
    struct ConvertValue<UTL::PinML, true>
    {
        void operator()(SVs::BasicVar const & v, UTL::PinML & b) const
        {
            auto pins = v.data.value.pv();
                if(!pins.name.empty())
                    b = pins.name.c_str();
                for(unsigned i = 0; i < pins.pins.size(); ++i)
                    b += UTL::PinM(pins.pins[i].c_str());
        }
    };


    // The Dispatch
    template<class T>
    void Convert(T & var, SVs::BasicVar const &bv)
    {
        if (bv.data.isVoid)
        {
            var = UTL::UTL_VOID;
            return;
        }
    
        //Set dims
        SetDims<T>()(var, bv);
        if(bv.data.value.uipcGetWhichMember() != SVs::ValueUnion::UipcMember::na)
            SetValue<T>()(var, bv.data.value);
    
        // Next, either we're multisite or single site
        // Split that out here.
        ConvertValue<T>()(bv, var);
        return;
    }


// An empty basic var doesn't need to be anything other than empty
void Convert(UTL::BasicVar &var, SVs::BasicVar const &bv)
{
    var = UTL::BasicVar();
}

struct Dispatcher
    {
        template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
        void operator()() const
        {
            typedef sv_traits::types<TYPE,CFG> type;
            typedef typename type::external_type ext_type;

            ext_type & var = static_cast<ext_type &>(ret);
            Convert(var, bv);
        }
        SVs::BasicVar const &bv;
        UTL::BasicVar &ret;
    };

}

void MakeBasicVar(Uipc::SVs::BasicVar const & val, UTL::BasicVar & ret)
{
    SV_DoubleDispatch(GetType(val.data.type), GetConfig(val.data.cfg), Dispatcher { val, ret });
}


}

