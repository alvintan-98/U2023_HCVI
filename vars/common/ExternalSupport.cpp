#include "VarInternals.h"
#include "VarDoubleDispatch.h"
#include "SiteSupport.h"

#include <boost/mpl/set.hpp>
#include <boost/static_assert.hpp>
#include <boost/assign.hpp>
#include <boost/bimap.hpp>

#include <type_traits>

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
using DT = typename sv_traits::types<TYPE,CFG>::data_type;

template<
    UTL::SV_TYPE TYPE,
    UTL::SV_CONFIG CFG,
    class T,
    bool Valid = std::is_same<T, DT<TYPE,CFG>>::value ||
                 (std::is_convertible<DT<TYPE,CFG>, T>::value && std::is_arithmetic<DT<TYPE,CFG>>::value)
> struct GetScalarValue_callback_impl;

template<class T>
class GetScalarValue_callback
{
public:
    GetScalarValue_callback(const UTL::BasicVar & ot, T & rv) : _ref(ot),_rv(rv) {}
    template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
    bool operator()()
    {
        return GetScalarValue_callback_impl<TYPE,CFG,T>::execute(*this);
    }
private:
    const UTL::BasicVar & _ref;
    T & _rv;
    template<UTL::SV_TYPE,UTL::SV_CONFIG,class,bool> friend struct GetScalarValue_callback_impl;
};


template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG, class T>
struct GetScalarValue_callback_impl<TYPE,CFG,T,true>
{
    typedef sv_traits::types<TYPE,CFG> traits;
    typedef typename traits::external_type EXT;
    static bool execute(GetScalarValue_callback<T> & ot)
    {
        const EXT & var = static_cast<const EXT&>(ot._ref);
        ot._rv = var.GetScalarValue();
        return true;
    }
};

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG, class T> struct GetScalarValue_callback_impl<TYPE,CFG,T,false> { static bool execute(GetScalarValue_callback<T> & ot) { return false; } };
template<UTL::SV_CONFIG CFG, class T> struct GetScalarValue_callback_impl<UTL::SV_OBJECT,CFG,T,true> { static bool execute(GetScalarValue_callback<T> & ot) { return false; } };
template<UTL::SV_CONFIG CFG, class T> struct GetScalarValue_callback_impl<UTL::SV_STRING,CFG,T,true> { static bool execute(GetScalarValue_callback<T> & ot) { return false; } };

template<class T> struct GetScalarValue_callback_impl<UTL::SV_OBJECT,UTL::SV_SCALAR_S,T,true>
{
    static bool execute(GetScalarValue_callback<T> & ot)
    {
        const UTL::ObjectS & var = static_cast<const UTL::ObjectS&>(ot._ref);
        if (var.Valid())
        {
            ot._rv = var.operator UTL::Object();
            return true;
        }
        return false;
    }
};
template<class T> struct GetScalarValue_callback_impl<UTL::SV_STRING,UTL::SV_SCALAR_S,T,true>
{
    typedef Common<UTL::SV_STRING,UTL::SV_SCALAR_S> COMMON;
    static bool execute(GetScalarValue_callback<T> & ot)
    {
        const UTL::StringS & var = static_cast<const UTL::StringS&>(ot._ref);
        BOOST_AUTO(ptr,COMMON::GetPtr(var));
        if (ptr)
        {
            ot._rv = ptr->GetValueReference();
            return true;
        }
        return false;
    }
};

template<UTL::SV_TYPE,UTL::SV_CONFIG> struct SetupBasicVar_callback_impl;

class SetupBasicVar_callback
{
public:
    SetupBasicVar_callback(UTL::BasicVar & ot, const std::type_info * info) : _ref(ot),_info(info) {}
    template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
    bool operator()()
    {
        return SetupBasicVar_callback_impl<TYPE,CFG>::execute(*this);
    }
private:
    UTL::BasicVar & _ref;
    const std::type_info * _info;
    template<UTL::SV_TYPE,UTL::SV_CONFIG> friend struct SetupBasicVar_callback_impl;
};


template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct SetupBasicVar_callback_impl
{
    typedef sv_traits::types<TYPE,CFG> traits;
    typedef typename traits::external_type EXT;
    static bool execute(SetupBasicVar_callback & ot)
    {
        ot._ref = EXT();
        return true;
    }
};


// Enum uses type_info
template<UTL::SV_CONFIG CFG>
struct SetupBasicVar_callback_impl<UTL::SV_ENUM,CFG>
{
    const static UTL::SV_TYPE TYPE = UTL::SV_ENUM;

    typedef Common<TYPE,CFG> COMMON;
    typedef sv_traits::types<TYPE,CFG> traits;

    typedef typename traits::internal_type INT;
    typedef typename traits::external_type EXT;

    static bool execute(SetupBasicVar_callback & ot)
    {
        if (ot._info)
        {
            EXT temp;
            BOOST_AUTO(ptr,COMMON::GetPtr(temp));
            if (ptr)
            {
                ptr->SetEnumType(ot._info);
                ot._ref = temp;
                return true;
            }
        }
        ot._ref = UTL::UTL_VOID;
        return false;
    }
};

// Float keeps units
template<UTL::SV_CONFIG CFG>
struct SetupBasicVar_callback_impl<UTL::SV_FLOAT,CFG>
{
    const static UTL::SV_TYPE TYPE = UTL::SV_FLOAT;

    typedef Common<TYPE,CFG> COMMON;
    typedef sv_traits::types<UTL::SV_FLOAT,CFG> traits;

    typedef typename traits::internal_type INT;
    typedef typename traits::external_type EXT;

    typedef LTXC::ExtendedData<UTL::SV_FLOAT> extended_data_type;

    static bool execute(SetupBasicVar_callback & ot)
    {
        EXT & var = static_cast<EXT&>(ot._ref);
        utl_StdHdr & hd = COMMON::GetHdr(var);
        BOOST_AUTO(ptr,COMMON::GetPtr(var));
        if (ptr)
        {
            extended_data_type Ext = ptr->GetExt();
            ot._ref = EXT();
            BOOST_AUTO(ptr,COMMON::GetPtr(var));
            if (ptr)
            {
                ptr->SetExt(Ext);
                return true;
            }
            else
                return false;

        }

        ot._ref = EXT();
        return true;
    }
};

// Return for TYPE_NONE, CONFIG_NONE
template<> struct SetupBasicVar_callback_impl<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> { static bool execute(SetupBasicVar_callback & ot) { return true; } };


// AssignValueToSite impl:

template<UTL::SV_TYPE,UTL::SV_CONFIG> struct AssignValueToSite_callback_impl;

class AssignValueToSite_callback
{
public:
    AssignValueToSite_callback(UTL::BasicVar & lh, const UTL::BasicVar & rh, UTL::SITE site, bool silentErrors) 
        : _lh(lh),_rh(rh),_site(site),_silentErrors(silentErrors) {}

    template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
    bool operator()()
    {
        return AssignValueToSite_callback_impl<TYPE,CFG>::execute(*this);
    }
private:
    UTL::BasicVar & _lh;
    const UTL::BasicVar & _rh;
    UTL::SITE _site;
    bool _silentErrors;
    template<UTL::SV_TYPE,UTL::SV_CONFIG> friend struct AssignValueToSite_callback_impl;
};

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct CheckResize_impl
{
    template<class L, class R>
    bool operator()(L & lh, const R & rh)
    {
        return true;
    }
};

template<UTL::SV_TYPE TYPE>
struct CheckResize_impl<TYPE,UTL::SV_ARRAY_M1D>
{
    template<class L, class R>
    bool operator()(L & lh, const R & rh)
    {
        if (lh.GetSize() == 0)
        {
            lh.Resize(rh.GetSize());
            return true;
        }
        return (lh.GetSize() == rh.GetSize());
    }
};

template<UTL::SV_TYPE TYPE>
struct CheckResize_impl<TYPE,UTL::SV_ARRAY_M2D>
{
    template<class L, class R>
    bool operator()(L & lh, const R & rh)
    {
        if (lh.GetSize() == 0)
        {
            lh.Resize(rh.GetSize(2),rh.GetSize(1));
            return true;
        }
        return (lh.GetSize(2) == rh.GetSize(2) && lh.GetSize(1) == rh.GetSize(1));
    }
};

template<UTL::SV_TYPE TYPE>
struct CheckResize_impl<TYPE,UTL::SV_ARRAY_M3D>
{
    template<class L, class R>
    bool operator()(L & lh, const R & rh)
    {
        if (lh.GetSize() == 0)
        {
            lh.Resize(rh.GetSize(3),rh.GetSize(2),rh.GetSize(1));
            return true;
        }
        return (lh.GetSize(3) == rh.GetSize(3) && lh.GetSize(2) == rh.GetSize(2) && lh.GetSize(1) == rh.GetSize(1));
    }
};

template<UTL::SV_TYPE TYPE>
struct CheckResize_impl<TYPE,UTL::SV_LIST_M>
{
    template<class L, class R>
    bool operator()(L & lh, const R & rh)
    {
        return true;
    }
};

template<>
struct CheckResize_impl<UTL::SV_ENUM,UTL::SV_ARRAY_M1D>
{
    template<class L, class R>
    bool operator()(L & lh, const R & rh)
    {
        return false;
    }
};

template<>
struct CheckResize_impl<UTL::SV_ENUM,UTL::SV_ARRAY_M2D>
{
    template<class L, class R>
    bool operator()(L & lh, const R & rh)
    {
        return false;
    }
};

template<>
struct CheckResize_impl<UTL::SV_ENUM,UTL::SV_ARRAY_M3D>
{
    template<class L, class R>
    bool operator()(L & lh, const R & rh)
    {
        return false;
    }
};

template<>
struct CheckResize_impl<UTL::SV_ENUM,UTL::SV_LIST_M>
{
    template<class L, class R>
    bool operator()(L & lh, const R & rh)
    {
        return false;
    }
};

template<class L, class R>
bool CheckResize(L & lh, const R & rh)
{
    typedef sv_traits::external_types<L> traits;

    return CheckResize_impl<traits::TYPE,traits::CFG>()(lh,rh);
}


template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct AssignValueToSite_callback_impl
{
    typedef Common<TYPE,CFG> COMMON;
    typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
    typedef sv_traits::types<TYPE,CFG> traits;
    typedef sv_traits::types<TYPE,sv_traits::cfg_traits::decay<CFG>::single::value> site_traits;
    typedef typename traits::external_type EXT;
    typedef typename site_traits::external_type SEXT;
    static bool execute(AssignValueToSite_callback & ot)
    {
        utl_StdHdr & lhd = UTILS::GetHdr(ot._lh);
        const utl_StdHdr & rhd = UTILS::GetHdr(ot._rh);

        EXT & var = reinterpret_cast<EXT&>(ot._lh);
        const SEXT & svar = reinterpret_cast<const SEXT&>(ot._rh);
        if (ot._rh.Valid())
        {
            if (rhd.RD.Cfg != site_traits::CFG || rhd.RD.Type != lhd.RD.Type)
                return false;
    
            // If this fails, we'll get an error on the var[site] = svar line
            // So no need to check it.
            if (!CheckResize(var,svar) && ot._silentErrors)
                return false;

            var[ot._site] = svar;
        }
        else
            var[ot._site] = UTL::UTL_VOID;

        return true;
    }
};

template<UTL::SV_TYPE TYPE> struct AssignValueToSite_callback_impl<TYPE,UTL::SV_SCALAR_S> { static bool execute(AssignValueToSite_callback & ot) { return false; } };
template<UTL::SV_TYPE TYPE> struct AssignValueToSite_callback_impl<TYPE,UTL::SV_ARRAY_S1D> { static bool execute(AssignValueToSite_callback & ot) { return false; } };
template<UTL::SV_TYPE TYPE> struct AssignValueToSite_callback_impl<TYPE,UTL::SV_ARRAY_S2D> { static bool execute(AssignValueToSite_callback & ot) { return false; } };
template<UTL::SV_TYPE TYPE> struct AssignValueToSite_callback_impl<TYPE,UTL::SV_ARRAY_S3D> { static bool execute(AssignValueToSite_callback & ot) { return false; } };
template<UTL::SV_TYPE TYPE> struct AssignValueToSite_callback_impl<TYPE,UTL::SV_LIST_S> { static bool execute(AssignValueToSite_callback & ot) { return false; } };

template<> struct AssignValueToSite_callback_impl<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> { static bool execute(AssignValueToSite_callback & ot) { return false; } };
template<UTL::SV_CONFIG CFG> struct AssignValueToSite_callback_impl<UTL::SV_PIN,CFG> { static bool execute(AssignValueToSite_callback & ot) { return false; } };

namespace UTL_SV_Helpers
{
    bool SetupBasicVar(UTL::BasicVar & ot, const std::type_info * info)
    {
        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        const utl_StdHdr & hd = UTILS::GetHdr(ot);
        return SV_DoubleDispatch(hd.RD.Type,hd.RD.Cfg,SetupBasicVar_callback(ot,info));
    }

    bool SetupBasicVarHdr(UTL::BasicVar &ot, UTL::SV_TYPE type, UTL::SV_CONFIG config)
    {
        utl_StdHdr &hd = reinterpret_cast<utl_StdHdr &>(ot);
        if (hd.RD.IsBasic) {
          hd.RD.Type = type;
          hd.RD.Cfg = config;
          if (IsInHeader(type,config))
          {
              hd.RD.IsInHdr = true;
              hd.RD.Val().SetVoid(true);
          }
          
          return true;
        }
        return false;
    }
    
    bool AssignValueToSite(UTL::BasicVar & lh, const UTL::BasicVar & rh, UTL::SITE site, bool silentErrors)
    {
        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        utl_StdHdr & lhd = UTILS::GetHdr(lh);
        const utl_StdHdr & rhd = UTILS::GetHdr(rh);

        if (lhd.RD.Type == UTL::SV_TYPE_NONE && lhd.RD.Cfg == UTL::SV_CONFIG_NONE)
        {
            lh.Clear();
            lhd.RD.Type = rhd.RD.Type;
            switch(rhd.RD.Cfg)
            {
            case UTL::SV_SCALAR_S:
                lhd.RD.Cfg = UTL::SV_SCALAR_M;
                break;
            case UTL::SV_ARRAY_S1D:
                lhd.RD.Cfg = UTL::SV_ARRAY_M1D;
                break;
            case UTL::SV_ARRAY_S2D:
                lhd.RD.Cfg = UTL::SV_ARRAY_M2D;
                break;
            case UTL::SV_ARRAY_S3D:
                lhd.RD.Cfg = UTL::SV_ARRAY_M3D;
                break;
            case UTL::SV_LIST_S:
                lhd.RD.Cfg = UTL::SV_LIST_M;
                break;
            default:
                return false;
            };
            if (!UTL_SV_Helpers::SetupBasicVar(lh))
                return false;
        }

        return SV_DoubleDispatch(lhd.RD.Type,lhd.RD.Cfg,AssignValueToSite_callback(lh,rh,site,silentErrors));
    }
    
    
    std::vector<int> GetDimensions(const UTL::BasicVar & ot)
    {
        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        std::vector<int> ret;
        UTL::SV_CONFIG CFG = ot.GetConfig();
        if (CFG == UTL::SV_LIST_M)
            return ret;
        if (CFG == UTL::SV_SCALAR_S || CFG == UTL::SV_SCALAR_M)
        {
            ret.push_back(1);
            return ret;
        }
    
        const utl_BasicVar * ptr = UTILS::GetPtr(ot);
        if (!ptr)
            return ret;
    
        int numDims = ptr->GetDimension(0);
        for(int it = 1; it <= numDims; ++it)
            ret.push_back(ptr->GetDimension(it));
    
        return ret;
    }

    utl_BasicVar * GetPointer(UTL::BasicVar & ot)
    {
        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        return UTILS::GetPtr(ot);
    }

    const utl_BasicVar * GetPointer(const UTL::BasicVar & ot)
    {
        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        return UTILS::GetPtr(ot);
    }
    
    template<UTL::SV_CONFIG CFG>
    void SetUnits_impl(UTL::BasicVar & var, const std::string & units)
    {
        typedef Common<UTL::SV_FLOAT,CFG> COMMON;
        typedef typename COMMON::EXT EXT;
        EXT & ext = static_cast<EXT &>(var);
        BOOST_AUTO_TPL(ptr,COMMON::GetPtr(ext));
        if (ptr)
            ptr->SetUnits(units);
    }
    
    void SetUnits(UTL::BasicVar & var, const std::string & units)
    {
        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        utl_StdHdr & hd = UTILS::GetHdr(var);
        if (hd.RD.Type == UTL::SV_FLOAT)
        {
            switch(hd.RD.Cfg)
            {
            case UTL::SV_SCALAR_S: SetUnits_impl<UTL::SV_SCALAR_S>(var,units); break;
            case UTL::SV_SCALAR_M: SetUnits_impl<UTL::SV_SCALAR_M>(var,units); break;
            case UTL::SV_ARRAY_S1D: SetUnits_impl<UTL::SV_ARRAY_S1D>(var,units); break;
            case UTL::SV_ARRAY_M1D: SetUnits_impl<UTL::SV_ARRAY_M1D>(var,units); break;
            case UTL::SV_ARRAY_S2D: SetUnits_impl<UTL::SV_ARRAY_S2D>(var,units); break;
            case UTL::SV_ARRAY_M2D: SetUnits_impl<UTL::SV_ARRAY_M2D>(var,units); break;
            case UTL::SV_ARRAY_S3D: SetUnits_impl<UTL::SV_ARRAY_S3D>(var,units); break;
            case UTL::SV_ARRAY_M3D: SetUnits_impl<UTL::SV_ARRAY_M3D>(var,units); break;
            case UTL::SV_LIST_S: SetUnits_impl<UTL::SV_LIST_S>(var,units); break;
            case UTL::SV_LIST_M: SetUnits_impl<UTL::SV_LIST_M>(var,units); break;
            default: break;
            }
        }
    }

    template<UTL::SV_CONFIG CFG>
    const std::type_info * GetEnumType_impl(const UTL::BasicVar & var)
    {
        typedef Common<UTL::SV_ENUM,CFG> COMMON;
        typedef typename COMMON::EXT EXT;
        const EXT & ext = static_cast<const EXT &>(var);
        BOOST_AUTO_TPL(ptr,COMMON::GetPtr(ext));
        if (ptr)
            return ptr->GetEnumType();
        return NULL;
    }

    const std::type_info * GetEnumType(const UTL::BasicVar & var)
    {
        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        const utl_StdHdr & hd = UTILS::GetHdr(var);
        if (hd.RD.Type == UTL::SV_ENUM)
        {
            switch(hd.RD.Cfg)
            {
            case UTL::SV_SCALAR_S: return GetEnumType_impl<UTL::SV_SCALAR_S>(var); break;
            case UTL::SV_SCALAR_M: return GetEnumType_impl<UTL::SV_SCALAR_M>(var); break;
            case UTL::SV_ARRAY_S1D: return GetEnumType_impl<UTL::SV_ARRAY_S1D>(var); break;
            case UTL::SV_ARRAY_M1D: return GetEnumType_impl<UTL::SV_ARRAY_M1D>(var); break;
            case UTL::SV_ARRAY_S2D: return GetEnumType_impl<UTL::SV_ARRAY_S2D>(var); break;
            case UTL::SV_ARRAY_M2D: return GetEnumType_impl<UTL::SV_ARRAY_M2D>(var); break;
            case UTL::SV_ARRAY_S3D: return GetEnumType_impl<UTL::SV_ARRAY_S3D>(var); break;
            case UTL::SV_ARRAY_M3D: return GetEnumType_impl<UTL::SV_ARRAY_M3D>(var); break;
            case UTL::SV_LIST_S: return GetEnumType_impl<UTL::SV_LIST_S>(var); break;
            case UTL::SV_LIST_M: return GetEnumType_impl<UTL::SV_LIST_M>(var); break;
            default: break;
            }
        }

        const utl_BasicVar * ptr = UTILS::GetPtr(var);
        if (ptr)
            return ptr->GetEnumType();

        return NULL;
    }

    template<UTL::SV_CONFIG CFG>
    UTL::StringS GetEnumName_impl(const UTL::BasicVar & var)
    {
        typedef Common<UTL::SV_ENUM,CFG> COMMON;
        typedef typename COMMON::EXT EXT;
        const EXT & ext = static_cast<const EXT &>(var);
        BOOST_AUTO_TPL(ptr,COMMON::GetPtr(ext));
        if (ptr)
            return ptr->GetEnumName();
        return UTL::UTL_VOID;
    }

    UTL::StringS GetEnumName(const UTL::BasicVar & var)
    {
        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        const utl_StdHdr & hd = UTILS::GetHdr(var);
        if (hd.RD.Type == UTL::SV_ENUM)
        {
            switch(hd.RD.Cfg)
            {
            case UTL::SV_SCALAR_S: return GetEnumName_impl<UTL::SV_SCALAR_S>(var); break;
            case UTL::SV_SCALAR_M: return GetEnumName_impl<UTL::SV_SCALAR_M>(var); break;
            case UTL::SV_ARRAY_S1D: return GetEnumName_impl<UTL::SV_ARRAY_S1D>(var); break;
            case UTL::SV_ARRAY_M1D: return GetEnumName_impl<UTL::SV_ARRAY_M1D>(var); break;
            case UTL::SV_ARRAY_S2D: return GetEnumName_impl<UTL::SV_ARRAY_S2D>(var); break;
            case UTL::SV_ARRAY_M2D: return GetEnumName_impl<UTL::SV_ARRAY_M2D>(var); break;
            case UTL::SV_ARRAY_S3D: return GetEnumName_impl<UTL::SV_ARRAY_S3D>(var); break;
            case UTL::SV_ARRAY_M3D: return GetEnumName_impl<UTL::SV_ARRAY_M3D>(var); break;
            case UTL::SV_LIST_S: return GetEnumName_impl<UTL::SV_LIST_S>(var); break;
            case UTL::SV_LIST_M: return GetEnumName_impl<UTL::SV_LIST_M>(var); break;
            default: break;
            }
        }

        const utl_BasicVar * ptr = UTILS::GetPtr(var);
        if (ptr)
            return ptr->GetEnumName();

        return UTL::UTL_VOID;
    }

    std::string GetEnumValueName(UTL::BasicVar const & var, int val, EnumValueNameType formatType)
    {
        if (formatType == DLOG)
            return LTXC::SVEnumMap::GetDlogValueName(var, val);
        else
            return LTXC::SVEnumMap::GetValueName(var, val, formatType == FULLNAME);
    }

    
    // SV Enum Support
    
    namespace check_plot_enums
    {
        // Ensure that the SV enums haven't had new entries added before updating the code below
        // If new entries are added, make sure to update the maps below

        // If these do change, also make sure to update templates/Traits.h and VarMacros.h

        BOOST_STATIC_ASSERT((int)UTL::SV_MAX_TYPE   == 10);
        BOOST_STATIC_ASSERT((int)UTL::SV_MAX_CONFIG == 11);
    }
    
    typedef boost::bimap<UTL::SV_TYPE,      std::string> SV_TYPE_type;
    typedef boost::bimap<UTL::SV_CONFIG,    std::string> SV_CONFIG_type;
    
    // SV_TYPE
    const SV_TYPE_type SV_TYPE_MAP = boost::assign::list_of<SV_TYPE_type::relation>
        (UTL::SV_TYPE_NONE, "UTL::SV_TYPE_NONE")
        (UTL::SV_INT,       "UTL::SV_INT")
        (UTL::SV_UINT,      "UTL::SV_UINT")
        (UTL::SV_FLOAT,     "UTL::SV_FLOAT")
        (UTL::SV_BOOL,      "UTL::SV_BOOL")
        (UTL::SV_STRING,    "UTL::SV_STRING")
        (UTL::SV_PIN,       "UTL::SV_PIN")
        (UTL::SV_OBJECT,    "UTL::SV_OBJECT")
        (UTL::SV_ENUM,      "UTL::SV_ENUM")
        (UTL::SV_ARRAY_OF,  "UTL::SV_ARRAY_OF")
        (UTL::SV_MAX_TYPE,  "UTL::SV_MAX_TYPE");

    // SV_CONFIG
    const SV_CONFIG_type SV_CONFIG_MAP = boost::assign::list_of<SV_CONFIG_type::relation>
        (UTL::SV_CONFIG_NONE,   "UTL::SV_CONFIG_NONE")
        (UTL::SV_SCALAR_S,      "UTL::SV_SCALAR_S")
        (UTL::SV_SCALAR_M,      "UTL::SV_SCALAR_M")
        (UTL::SV_ARRAY_S1D,     "UTL::SV_ARRAY_S1D")
        (UTL::SV_ARRAY_M1D,     "UTL::SV_ARRAY_M1D")
        (UTL::SV_ARRAY_S2D,     "UTL::SV_ARRAY_S2D")
        (UTL::SV_ARRAY_M2D,     "UTL::SV_ARRAY_M2D")
        (UTL::SV_ARRAY_S3D,     "UTL::SV_ARRAY_S3D")
        (UTL::SV_ARRAY_M3D,     "UTL::SV_ARRAY_M3D")
        (UTL::SV_LIST_S,        "UTL::SV_LIST_S")
        (UTL::SV_LIST_M,        "UTL::SV_LIST_M")
        (UTL::SV_MAX_CONFIG,    "UTL::SV_MAX_CONFIG");

    // SV_TYPE
    const SV_TYPE_type SV_TYPE_PREFIX_MAP = boost::assign::list_of<SV_TYPE_type::relation>
        (UTL::SV_TYPE_NONE, "UTL::BasicVar")
        (UTL::SV_INT,       "UTL::Int")
        (UTL::SV_UINT,      "UTL::Unsigned")
        (UTL::SV_FLOAT,     "UTL::Float")
        (UTL::SV_BOOL,      "UTL::Bool")
        (UTL::SV_STRING,    "UTL::String")
        (UTL::SV_PIN,       "UTL::Pin")
        (UTL::SV_OBJECT,    "UTL::Object")
        (UTL::SV_ENUM,      "UTL::Enum")
        (UTL::SV_ARRAY_OF,  "UTL::ArrayOfBasicVar")
        (UTL::SV_MAX_TYPE,  "UTL::BasicVar");

    // SV_CONFIG
    const SV_CONFIG_type SV_CONFIG_SUFFIX_MAP = boost::assign::list_of<SV_CONFIG_type::relation>
        (UTL::SV_CONFIG_NONE,   "")
        (UTL::SV_SCALAR_S,      "S")
        (UTL::SV_SCALAR_M,      "M")
        (UTL::SV_ARRAY_S1D,     "S1D")
        (UTL::SV_ARRAY_M1D,     "M1D")
        (UTL::SV_ARRAY_S2D,     "S2D")
        (UTL::SV_ARRAY_M2D,     "M2D")
        (UTL::SV_ARRAY_S3D,     "S3D")
        (UTL::SV_ARRAY_M3D,     "M3D")
        (UTL::SV_LIST_S,        "SL")
        (UTL::SV_LIST_M,        "ML")
        (UTL::SV_MAX_CONFIG,    "");

    std::string TypeToString(UTL::SV_TYPE val)
    {
        return SV_TYPE_MAP.left.at(val);
    }

    std::string ConfigToString(UTL::SV_CONFIG val)
    {
        return SV_CONFIG_MAP.left.at(val);
    }


    UTL::SV_TYPE StringToType(const std::string & val)
    {
        return SV_TYPE_MAP.right.at(val);
    }

    UTL::SV_CONFIG StringToConfig(const std::string & val)
    {
        return SV_CONFIG_MAP.right.at(val);
    }

    std::string TypeConfigToExternal(UTL::SV_TYPE type, UTL::SV_CONFIG cfg)
    {
        return SV_TYPE_PREFIX_MAP.left.at(type) + SV_CONFIG_SUFFIX_MAP.left.at(cfg);
    }

    
    // utility function to get some config and array stats about a var
    bool GetVarSetup (const UTL::BasicVar &var, UTL::SV_TYPE &type, UTL::SV_CONFIG &cfg, int &ndim, int &count1, int &count2, int &count3 )
    {
        cfg = var.GetConfig();
        type = var.GetType();
        if (cfg == UTL::SV_SCALAR_M && type == UTL::SV_PIN) // Special case for PinM
        {
            ndim = 0;
            count1 = count2 = count3 = -1;
            return true;
        }
        else if (cfg == UTL::SV_SCALAR_S || cfg == UTL::SV_SCALAR_M)
        {
            ndim = 1;
            count1 = 1;
            count2 = count3 = 0;
            return true;
        }
        else
        {
            const utl_BasicVar *iVar = GetPointer(var);
            if (iVar && var.Valid())
            {
                ndim = iVar->GetDimension(0);
                count1 = iVar->GetDimension(1);
                count2 = iVar->GetDimension(2);
                count3 = iVar->GetDimension(3);
                return true;
            }
        }
        return false;  
    }

    // fast access for var config (bypasses trace)
    UTL::SV_TYPE GetVarType(const UTL::BasicVar &var)
    {
        const utl_StdHdr &hd = CommonGeneric::GetStdHdr(var);
        return hd.RD.Type;
    }

    // fast access for var config (bypasses trace)
    UTL::SV_CONFIG GetVarConfig(const UTL::BasicVar &var)
    {
        const utl_StdHdr &hd = CommonGeneric::GetStdHdr(var);
        return hd.RD.Cfg;
    }

    const UTL::Object *GetObject(const UTL::BasicVar &ot)
    {
        const utl_StdHdr &hd = CommonGeneric::GetStdHdr(ot);
        if (hd.IsObject())
            return ((const UTL::Object *)&ot);
        return NULL;
    }
    UTL::Object *GetObject(UTL::BasicVar &ot)
    {
        utl_StdHdr &hd = CommonGeneric::GetStdHdr(ot);
        if (hd.IsObject())
            return ((UTL::Object *)&ot);
        return NULL;
    }


    void AssignObject(UTL::BasicVar &ot, const UTL::Object &obj)
    {
        utl_StdHdr &hd = CommonGeneric::GetStdHdr(ot);
        const utl_StdHdr &ohd = CommonGeneric::GetStdHdr(obj);
        if (hd.IsObject())
            ((UTL::Object *)&ot) -> Clear();
        else
            ot.Clear();
        hd.HD = ohd.HD;                     // assume all the object configuration
        hd.EO.PtrIndex = 0;                 // remove any pointers to internal data
        *((UTL::Object *)&ot) = obj;        // have Object copy internal content
    }

    BaseSymbol *GetBaseSymbol(const UTL::Object &ot)
    {
        const utl_ObjHdr &hd = CommonGeneric::GetStdHdr(ot);
        if (hd.LO.IsLocal && hd.LO.Ptr && hd.LO.Ptr->BaseSymbolDefined())
            return hd.LO.Ptr->GetBaseSymbol();
        return UTL::utl_ObjectAccessor::instance().FindSymbol(hd);
    }

    void SetActiveSites(const std::set<UTL::SITE> & sites)
    {
        std::vector<UTL::SITE> vec;
        vec.reserve(sites.size());
        std::copy(sites.begin(), sites.end(), std::back_inserter(vec));
        utl_Sites::SetActiveSites(&vec.front(),vec.size());
    }

    void SetLoadedSites(const std::set<UTL::SITE> & sites)
    {
        using namespace UTL::SV::Sites::Internal;
        StaticSiteData::siteset_type sitesSet;
        sitesSet.reserve(sites.size());

        std::vector<UTL::SITE> vec;
        vec.reserve(sites.size());
        std::copy(sites.begin(), sites.end(), std::back_inserter(vec));
        std::copy(sites.begin(), sites.end(), std::inserter(sitesSet, sitesSet.begin()));
        utl_Sites::SetLoadedSites(&vec.front(),vec.size());
        StaticSiteData::SetLoadedSites(sitesSet);
    }
    void ClearScalarValue(UTL::BasicVar& var)
    {
        if (var.GetConfig() == UTL::SV_SCALAR_S)
            return;

        utl_BackDoor::ForceSmartCopy(var);

        utl_BasicVar * ptr = GetPointer(var);
        if (ptr)
            ptr->ClearScalarValue();
    }

    const char * TypeName(UTL::SV_TYPE type)
    {
        return utl_TypeName(type);
    }

    const char * ConfigName(UTL::SV_CONFIG cfg)
    {
        return utl_ConfigName(cfg);
    }


    template<class T> bool GetPointers(UTL::BasicVar & bv, T *& start, T *& end)
    {
        return ::GetPointers(bv,start,end);
    }

    template<class T> bool GetPointers(const UTL::BasicVar & bv, const T *& start, const T *& end)
    {
        return ::GetPointers(bv,start,end);
    }

    template bool GetPointers<int>(UTL::BasicVar & bv, int *& start, int *& end);
    template bool GetPointers<const int>(UTL::BasicVar & bv, const int *& start, const int *& end);
    template bool GetPointers<int>(const UTL::BasicVar & bv, const int *& start, const int *& end);

    template bool GetPointers<unsigned>(UTL::BasicVar & bv, unsigned *& start, unsigned *& end);
    template bool GetPointers<const unsigned>(UTL::BasicVar & bv, const unsigned *& start, const unsigned *& end);
    template bool GetPointers<unsigned>(const UTL::BasicVar & bv, const unsigned *& start, const unsigned *& end);

    template bool GetPointers<double>(UTL::BasicVar & bv, double *& start, double *& end);
    template bool GetPointers<const double>(UTL::BasicVar & bv, const double *& start, const double *& end);
    template bool GetPointers<double>(const UTL::BasicVar & bv, const double *& start, const double *& end);

    template bool GetPointers<bool>(UTL::BasicVar & bv, bool *& start, bool *& end);
    template bool GetPointers<const bool>(UTL::BasicVar & bv, const bool *& start, const bool *& end);
    template bool GetPointers<bool>(const UTL::BasicVar & bv, const bool *& start, const bool *& end);

    template bool GetPointers<UTL::StringS>(UTL::BasicVar & bv, UTL::StringS *& start, UTL::StringS *& end);
    template bool GetPointers<const UTL::StringS>(UTL::BasicVar & bv, const UTL::StringS *& start, const UTL::StringS *& end);
    template bool GetPointers<UTL::StringS>(const UTL::BasicVar & bv, const UTL::StringS *& start, const UTL::StringS *& end);

    template bool GetPointers<std::string>(UTL::BasicVar & bv, std::string *& start, std::string *& end);
    template bool GetPointers<const std::string>(UTL::BasicVar & bv, const std::string *& start, const std::string *& end);
    template bool GetPointers<std::string>(const UTL::BasicVar & bv, const std::string *& start, const std::string *& end);

    template bool GetPointers<UTL::Object>(UTL::BasicVar & bv, UTL::Object *& start, UTL::Object *& end);
    template bool GetPointers<const UTL::Object>(UTL::BasicVar & bv, const UTL::Object *& start, const UTL::Object *& end);
    template bool GetPointers<UTL::Object>(const UTL::BasicVar & bv, const UTL::Object *& start, const UTL::Object *& end);

    int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const double *& start, const double *& end)
    {
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_FLOAT)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                const UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                if (svar != nullptr) {
                    const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                    if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_FLOAT)) {
                        const utl_BasicVar *sptr = shdr -> RD.GetPtr();
                        if (sptr != nullptr) {
                            if (sptr -> GetPointers(start, end))
                                return end - start;
                        }
                    }
                }
            }
        }
        return 0;
    }

    int GetPointersForSite(UTL::BasicVar &bv, const UTL::SITE &site, double *& start, double *& end)
    {
        utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_FLOAT)) {
            utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                if (svar != nullptr) {
                    utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                    if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_FLOAT)) {
                        utl_BasicVar *sptr = shdr -> RD.GetPtr();
                        if (sptr != nullptr) {
                            if (sptr -> GetPointers(start, end))
                                return end - start;
                        }
                    }
                }
            }
        }
        return 0;
    }

    int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const int *& start, const int *& end)
    {
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_INT)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                const UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                if (svar != nullptr) {
                    const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                    if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_INT)) {
                        const utl_BasicVar *sptr = shdr -> RD.GetPtr();
                        if (sptr != nullptr) {
                            if (sptr -> GetPointers(start, end))
                                return end - start;
                        }
                    }
                }
            }
        }
        return 0;
    }

    int GetPointersForSite(UTL::BasicVar &bv, const UTL::SITE &site, int *& start, int *& end)
    {
        utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_INT)) {
            utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                if (svar != nullptr) {
                    utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                    if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_INT)) {
                        utl_BasicVar *sptr = shdr -> RD.GetPtr();
                        if (sptr != nullptr) {
                            if (sptr -> GetPointers(start, end))
                                return end - start;
                        }
                    }
                }
            }
        }
        return 0;
    }

    int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const unsigned int *& start, const unsigned int *& end)
    {
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_UINT)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                const UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                if (svar != nullptr) {
                    const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                    if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_UINT)) {
                        const utl_BasicVar *sptr = shdr -> RD.GetPtr();
                        if (sptr != nullptr) {
                            if (sptr -> GetPointers(start, end))
                                return end - start;
                        }
                    }
                }
            }
        }
        return 0;
    }

    int GetPointersForSite(UTL::BasicVar &bv, const UTL::SITE &site, unsigned int *& start, unsigned int *& end)
    {
        utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_UINT)) {
            utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                if (svar != nullptr) {
                    utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                    if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_UINT)) {
                        utl_BasicVar *sptr = shdr -> RD.GetPtr();
                        if (sptr != nullptr) {
                            if (sptr -> GetPointers(start, end))
                                return end - start;
                        }
                    }
                }
            }
        }
        return 0;
    }

    int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const UTL::TM_RESULT *& start, const UTL::TM_RESULT *& end)
    {
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_ENUM)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                const UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                if (svar != nullptr) {
                    const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                    if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_ENUM)) {
                        const utl_BasicVar *sptr = shdr -> RD.GetPtr();
                        if (sptr != nullptr) {
                            if (sptr -> GetPointers((const int *&)start, (const int *&)end))
                                return end - start;
                        }
                    }
                }
            }
        }
        return 0;
    }

    int GetPointersForSite(UTL::BasicVar &bv, const UTL::SITE &site, UTL::TM_RESULT *& start, UTL::TM_RESULT *& end)
    {
        utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_ENUM)) {
            utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                if (svar != nullptr) {
                    utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                    if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_ENUM)) {
                        utl_BasicVar *sptr = shdr -> RD.GetPtr();
                        if (sptr != nullptr) {
                            if (sptr -> GetPointers((int *&)start, (int *&)end))
                                return end - start;
                        }
                    }
                }
            }
        }
        return 0;
    }

    int GetPointersForActive(const UTL::BasicVar &bv, std::vector<const double *> &pointers)
    {
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        int ret = 0;
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_FLOAT)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                pointers.resize(size, nullptr);
                for (int si = 0; si < nsites; ++si) {
                    UTL::SITE site = sites[si];
                    const UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                    if (svar != nullptr) {
                        const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_FLOAT)) {
                            const utl_BasicVar *sptr = shdr -> RD.GetPtr();
                            if (sptr != nullptr) {
                                const double *start = nullptr, *end = nullptr;
                                if (sptr -> GetPointers(start, end)) {
                                    pointers[site] = start;
                                    int size = end - start;
                                    if (size > ret)
                                        ret = size;
                                }
                            }
                        }
                    }
                }
            }
        }
        return ret;
    }

    int GetPointersForActive(UTL::BasicVar &bv, std::vector<double *> &pointers)
    {
        utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        int ret = 0;
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_FLOAT)) {
            utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                pointers.resize(size, nullptr);
                for (int si = 0; si < nsites; ++si) {
                    UTL::SITE site = sites[si];
                    UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                    if (svar != nullptr) {
                        utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_FLOAT)) {
                            utl_BasicVar *sptr = shdr -> RD.GetPtr();
                            if (sptr != nullptr) {
                                double *start = nullptr, *end = nullptr;
                                if (sptr -> GetPointers(start, end)) {
                                    pointers[site] = start;
                                    int size = end - start;
                                    if (size > ret)
                                        ret = size;
                                }
                            }
                        }
                    }
                }
            }
        }
        return ret;
    }

    int GetPointersForActive(const UTL::BasicVar &bv, std::vector<const int *> &pointers)
    {
        int ret = 0;
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_INT)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                pointers.resize(size, nullptr);
                for (int si = 0; si < nsites; ++si) {
                    UTL::SITE site = sites[si];
                    const UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                    if (svar != nullptr) {
                        const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_INT)) {
                            const utl_BasicVar *sptr = shdr -> RD.GetPtr();
                            if (sptr != nullptr) {
                                const int *start = nullptr, *end = nullptr;
                                if (sptr -> GetPointers(start, end)) {
                                    pointers[site] = start;
                                    int size = end - start;
                                    if (size > ret)
                                        ret = size;
                                }
                            }
                        }
                    }
                }
            }
        }
        return ret;
    }

    int GetPointersForActive(UTL::BasicVar &bv, std::vector<int *> &pointers)
    {
        int ret = 0;
        utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_INT)) {
            utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                pointers.resize(size, nullptr);
                for (int si = 0; si < nsites; ++si) {
                    UTL::SITE site = sites[si];
                    UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                    if (svar != nullptr) {
                        utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_INT)) {
                            utl_BasicVar *sptr = shdr -> RD.GetPtr();
                            if (sptr != nullptr) {
                                int *start = nullptr, *end = nullptr;
                                if (sptr -> GetPointers(start, end)) {
                                    pointers[site] = start;
                                    int size = end - start;
                                    if (size > ret)
                                        ret = size;
                                }
                            }
                        }
                    }
                }
            }
        }
        return ret;
    }

    int GetPointersForActive(const UTL::BasicVar &bv, std::vector<const unsigned int *> &pointers)
    {
        int ret = 0;
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_UINT)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                pointers.resize(size, nullptr);
                for (int si = 0; si < nsites; ++si) {
                    UTL::SITE site = sites[si];
                    const UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                    if (svar != nullptr) {
                        const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_UINT)) {
                            const utl_BasicVar *sptr = shdr -> RD.GetPtr();
                            if (sptr != nullptr) {
                                const unsigned int *start = nullptr, *end = nullptr;
                                if (sptr -> GetPointers(start, end)) {
                                    pointers[site] = start;
                                    int size = end - start;
                                    if (size > ret)
                                        ret = size;
                                }
                            }
                        }
                    }
                }
            }
        }
        return ret;
    }

    int GetPointersForActive(UTL::BasicVar &bv, std::vector<unsigned int *> &pointers)
    {
        int ret = 0;
        utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_UINT)) {
            utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                pointers.resize(size, nullptr);
                for (int si = 0; si < nsites; ++si) {
                    UTL::SITE site = sites[si];
                    UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                    if (svar != nullptr) {
                        utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_UINT)) {
                            utl_BasicVar *sptr = shdr -> RD.GetPtr();
                            if (sptr != nullptr) {
                                unsigned int *start = nullptr, *end = nullptr;
                                if (sptr -> GetPointers(start, end)) {
                                    pointers[site] = start;
                                    int size = end - start;
                                    if (size > ret)
                                        ret = size;
                                }
                            }
                        }
                    }
                }
            }
        }
        return ret;
    }

    int GetPointersForActive(const UTL::BasicVar &bv, std::vector<const UTL::TM_RESULT *> &pointers)
    {
        int ret = 0;
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_ENUM)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                pointers.resize(size, nullptr);
                for (int si = 0; si < nsites; ++si) {
                    UTL::SITE site = sites[si];
                    const UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                    if (svar != nullptr) {
                        const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_ENUM)) {
                            const utl_BasicVar *sptr = shdr -> RD.GetPtr();
                            if (sptr != nullptr) {
                                const UTL::TM_RESULT *start = nullptr, *end = nullptr;
                                if (sptr -> GetPointers((const int *&)start, (const int *&)end)) {
                                    pointers[site] = start;
                                    int size = end - start;
                                    if (size > ret)
                                        ret = size;
                                }
                            }
                        }
                    }
                }
            }
        }
        return ret;
    }

    int GetPointersForActive(UTL::BasicVar &bv, std::vector<UTL::TM_RESULT *> &pointers)
    {
        int ret = 0;
        utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_ENUM)) {
            utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D))) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                pointers.resize(size, nullptr);
                for (int si = 0; si < nsites; ++si) {
                    UTL::SITE site = sites[si];
                    UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                    if (svar != nullptr) {
                        utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_ENUM)) {
                            utl_BasicVar *sptr = shdr -> RD.GetPtr();
                            if (sptr != nullptr) {
                                UTL::TM_RESULT *start = nullptr, *end = nullptr;
                                if (sptr -> GetPointers((int *&)start, (int *&)end)) {
                                    pointers[site] = start;
                                    int size = end - start;
                                    if (size > ret)
                                        ret = size;
                                }
                            }
                        }
                    }
                }
            }
        }
        return ret;
    }

    std::vector<double> GetSiteData(const UTL::FloatM &val)
    {
        std::vector<double> arr;
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(val);	// static utl_BackDoor methods do not construct a BasicVar (heavy overhead)
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_FLOAT)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && (cfg == UTL::SV_SCALAR_M)) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                arr.resize(size, (double)UTL::UTL_VOID_VALUE);
                for (int si = 0; si < nsites; ++si) {
                    const UTL::BasicVar *svar = ptr -> GetSlaveVar(sites[si]);
                    if (svar != nullptr) {
                        const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_FLOAT) && (shdr -> RD.IsInHdr) && (shdr -> RD.Cfg == UTL::SV_SCALAR_S)) 
                            arr[sites[si]] = (double)reinterpret_cast<const utl_SInHdr<UTL::SV_FLOAT>&>(*svar);
                    }
                }
            }
        }
        return arr;
    }

    std::vector<int> GetSiteData(const UTL::IntM &val)
    {
        std::vector<int> arr;
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(val);	// static utl_BackDoor methods do not construct a BasicVar (heavy overhead)
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_INT)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && (cfg == UTL::SV_SCALAR_M)) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                arr.resize(size, (int)UTL::UTL_VOID_VALUE);
                for (int si = 0; si < nsites; ++si) {
                    const UTL::BasicVar *svar = ptr -> GetSlaveVar(sites[si]);
                    if (svar != nullptr) {
                        const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_INT) && (shdr -> RD.IsInHdr) && (shdr -> RD.Cfg == UTL::SV_SCALAR_S)) 
                            arr[sites[si]] = (int)reinterpret_cast<const utl_SInHdr<UTL::SV_INT>&>(*svar);
                    }
                }
            }
        }
        return arr;
    }

    std::vector<unsigned int> GetSiteData(const UTL::UnsignedM &val)
    {
        std::vector<unsigned int> arr;
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(val);	// static utl_BackDoor methods do not construct a BasicVar (heavy overhead)
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_UINT)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && (cfg == UTL::SV_SCALAR_M)) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                arr.resize(size, (unsigned int)UTL::UTL_VOID_VALUE);
                for (int si = 0; si < nsites; ++si) {
                    const UTL::BasicVar *svar = ptr -> GetSlaveVar(sites[si]);
                    if (svar != nullptr) {
                        const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_UINT) && (shdr -> RD.IsInHdr) && (shdr -> RD.Cfg == UTL::SV_SCALAR_S)) 
                            arr[sites[si]] = (unsigned int)reinterpret_cast<const utl_SInHdr<UTL::SV_UINT>&>(*svar);
                    }
                }
            }
        }
        return arr;
    }

    std::vector<UTL::TM_RESULT> GetSiteData(const UTL::TMResultM &val)
    {
        std::vector<UTL::TM_RESULT> arr;
        const utl_StdHdr *hdr = utl_BackDoor::GetHeader(val);	// static utl_BackDoor methods do not construct a BasicVar (heavy overhead)
        if ((hdr != nullptr) && (hdr -> RD.Type == UTL::SV_ENUM)) {
            const utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && (cfg == UTL::SV_SCALAR_M)) {
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                int size = UTL::ActiveSites.GetLargestSite() + 1;
                arr.resize(size, UTL::TM_NOTEST);
                for (int si = 0; si < nsites; ++si) {
                    const UTL::BasicVar *svar = ptr -> GetSlaveVar(sites[si]);
                    if (svar != nullptr) {
                        const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                        if ((shdr != nullptr) && (shdr -> RD.Type == UTL::SV_ENUM) && (shdr -> RD.IsInHdr) && (shdr -> RD.Cfg == UTL::SV_SCALAR_S)) 
                            arr[sites[si]] = UTL::TM_RESULT((int)reinterpret_cast<const utl_SInHdr<UTL::SV_ENUM>&>(*svar));
                    }
                }
            }
        }
        return arr;
    }

    bool SetupMultisiteVariable(UTL::BasicVar &bv, bool set_as_single)
    {
        utl_StdHdr *hdr = utl_BackDoor::GetHeader(bv);
        if (hdr != nullptr) {
            utl_BasicVar *ptr = hdr -> RD.GetPtr();
            UTL::SV_CONFIG cfg = hdr -> RD.Cfg;
            if ((ptr != nullptr) && ((cfg == UTL::SV_SCALAR_M) || (cfg == UTL::SV_ARRAY_M1D) || (cfg == UTL::SV_ARRAY_M2D) || (cfg == UTL::SV_ARRAY_M3D) || (cfg == UTL::SV_LIST_M))) {
                if ((ptr -> GetNumCopys() > 1) && (ptr -> GetNumRefs() == 0)) {
                    utl_BackDoor::ForceSmartCopy(bv);
                    hdr = utl_BackDoor::GetHeader(bv);
                    ptr = hdr -> RD.GetPtr();
                }
                int nsites = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                if (set_as_single) {
                    UTL::BasicVar *ref = nullptr;
                    for (int si = 0; si < nsites; ++si) {
                        const UTL::SITE site = sites[si];
                        UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                        if (svar != nullptr) {
                            if (ref == nullptr)
                                ref = svar;
                            else if (svar != ref)
                                *svar = *ref;
                        }
                    }
                }
                else {
                    for (int si = 0; si < nsites; ++si) {
                        const UTL::SITE site = sites[si];
                        UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
                        if (svar != nullptr) {
                            utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
                            if (shdr != nullptr) {
                                utl_BasicVar *sptr = shdr -> RD.GetPtr();
                                if (sptr != nullptr) {
                                    if ((sptr -> GetNumCopys() > 1) && (sptr -> GetNumRefs() == 0))
                                        utl_BackDoor::ForceSmartCopy(*svar);
                                }
                            }
                        }
                    }
                }
                return true;
            }
        }
        return false;
    }

    /*struct GlobalSiteData
    {
    public:
        static std::vector<UTL::SITE> & LoadedSites()
        {
            return instance()->_LoadedSites;
        }
        static std::vector<UTL::SITE> & ActiveSites()
        {
            return instance()->_ActiveSites;
        }
    private:
        GlobalSiteData() : _LoadedSites(),_ActiveSites()
        {
            _LoadedSites.reserve(256);
            _ActiveSites.reserve(256);
        }
        std::vector<UTL::SITE> _LoadedSites,_ActiveSites;

        static GlobalSiteData * _instance;
        static inline __attribute__((always_inline)) GlobalSiteData * instance()
        {
            return _instance ? _instance : (_instance = new GlobalSiteData());
        }
    };

    GlobalSiteData * GlobalSiteData::_instance = NULL;

    const std::vector<UTL::SITE> & GetLoadedSites()
    {
        return GlobalSiteData::LoadedSites();
    }

    const std::vector<UTL::SITE> & GetActiveSites()
    {
        return GlobalSiteData::ActiveSites();
    }

    void SetLoadedSites(const UTL::SITE sites[], int N)
    {
        utl_Sites::SetLoadedSites(const_cast<UTL::SITE*>(sites), N);
        std::vector<UTL::SITE> & sitesVec = GlobalSiteData::LoadedSites();
        sitesVec.resize(N);
        std::copy(sites,sites+N,sitesVec.begin());
    }

    void SetActiveSites(const UTL::SITE sites[], int N)
    {
        utl_Sites::SetLoadedSites(const_cast<UTL::SITE*>(sites), N);
        std::vector<UTL::SITE> & sitesVec = GlobalSiteData::ActiveSites();
        sitesVec.resize(N);
        std::copy(sites,sites+N,sitesVec.begin());
    }*/


    bool IsScalarValue(UTL::BasicVar const & ot)
    {
        const utl_BasicVar * ptr = GetPointer(ot);
        return ptr ? ptr->GetDataConfig() == UTL::SV_SCALAR_S : false;
    }
    bool IsScalarValue(UTL::BasicVar const & ot,UTL::SITE site)
    {
        const utl_BasicVar * ptr = GetPointer(ot);
        if (ptr)
        {
            if (ptr->GetDataConfig() == UTL::SV_SCALAR_S)
                return true;
            const UTL::BasicVar * bv = ptr->GetSlaveVar(site);
            if (bv)
                return IsScalarValue(*bv);
        }

        return false;
    }


    template<class T>
    T GetScalarValue(UTL::BasicVar const & ot)
    {
        T retVal;

        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        const utl_StdHdr & hd = UTILS::GetHdr(ot);
        SV_DoubleDispatch(hd.RD.Type,hd.RD.Cfg,GetScalarValue_callback<T>(ot,retVal));

        return retVal;
    }

    template<class T>
    T GetScalarValue(UTL::BasicVar const & ot, UTL::SITE site)
    {
        T retVal;

        typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
        const utl_StdHdr & hd = UTILS::GetHdr(ot);
        SV_DoubleDispatch(hd.RD.Type,hd.RD.Cfg,GetScalarValue_callback<T>(ot,retVal));

        return retVal;
    }


    template int GetScalarValue<int>(UTL::BasicVar const &);
    template unsigned GetScalarValue<unsigned>(UTL::BasicVar const &);
    template double GetScalarValue<double>(UTL::BasicVar const &);
    template bool GetScalarValue<bool>(UTL::BasicVar const &);
    template std::string GetScalarValue<std::string>(UTL::BasicVar const &);
    template UTL::StringS GetScalarValue<UTL::StringS>(UTL::BasicVar const &);
    template UTL::Object GetScalarValue<UTL::Object>(UTL::BasicVar const &);

    std::string const & GetStdString(UTL::StringS const & str)
    {
        static const std::string emptyStr;
        typedef Common<UTL::SV_STRING,UTL::SV_SCALAR_S> COMMON;
        auto const * ptr = COMMON::GetPtr(str);
        if (ptr)
            return ptr->GetValueReference();
        return emptyStr;
    }
}

bool NeedsEvaluation(const UTL::BasicVar & ot)
{
    typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> UTILS;
    const utl_StdHdr & hd = UTILS::GetHdr(ot);
    if (!hd.RD.IsObj && hd.IsValid())
    {
        const utl_BasicVar * ptr = hd.RD.GetPtr();
        if (ptr)
            return ptr->NeedsEvaluation();
    }
    return false;
}

// *****************************************************************************
// This support is part of the 3rd party support so the include is in: /vobs/vars/include/dev/PinSupport.h
// Driver helper functions. These are used to emplace 1D memory into temporary
// 2D variables in driver methods that support both 1D (PinM) and 2D (PinML)
// driver methods with a single 2D physical driver interface. This is done for
// performance reasons, so there is a single copy of the data.

bool UTL_UseArrayFrom(UTL::IntM2D &to, UTL::IntM1D &from)
{
    utl_BackDoor::ForceSmartCopy(from);       // Insure both from and to variables has no other copies
    utl_BackDoor::ForceSmartCopy(to);
    
    utl_BackDoor tobd(to);
    utl_BasicM2D<UTL::SV_INT> *to_ptr = dynamic_cast<utl_BasicM2D<UTL::SV_INT> *>(tobd.GetPtr(UTL::SV_INT, UTL::SV_ARRAY_M2D));
    if (to_ptr != NULL) {
        utl_BackDoor frombd(from);
        utl_BasicM1D<UTL::SV_INT> *from_ptr = dynamic_cast<utl_BasicM1D<UTL::SV_INT> *>(frombd.GetPtr(UTL::SV_INT, UTL::SV_ARRAY_M1D));
        if (from_ptr != NULL)
            return to_ptr -> UseArrayFrom(from_ptr);
    }
    return false;
}

bool UTL_UseArrayFrom(UTL::UnsignedM2D &to, UTL::UnsignedM1D &from)
{
    utl_BackDoor::ForceSmartCopy(from);       // Insure both from and to variables has no other copies
    utl_BackDoor::ForceSmartCopy(to);
    utl_BackDoor tobd(to);
    utl_BasicM2D<UTL::SV_UINT> *to_ptr = dynamic_cast<utl_BasicM2D<UTL::SV_UINT> *>(tobd.GetPtr(UTL::SV_UINT, UTL::SV_ARRAY_M2D));
    if (to_ptr != NULL) {
        utl_BackDoor frombd(from);
        utl_BasicM1D<UTL::SV_UINT> *from_ptr = dynamic_cast<utl_BasicM1D<UTL::SV_UINT> *>(frombd.GetPtr(UTL::SV_UINT, UTL::SV_ARRAY_M1D));
        if (from_ptr != NULL)
            return to_ptr -> UseArrayFrom(from_ptr);
    }
    return false;
}

bool UTL_UseArrayFrom(UTL::FloatM2D &to, UTL::FloatM1D &from)
{
    utl_BackDoor::ForceSmartCopy(from);       // Insure both from and to variables has no other copies
    utl_BackDoor::ForceSmartCopy(to);
    utl_BackDoor tobd(to);
    utl_BasicM2D<UTL::SV_FLOAT> *to_ptr = dynamic_cast<utl_BasicM2D<UTL::SV_FLOAT> *>(tobd.GetPtr(UTL::SV_FLOAT, UTL::SV_ARRAY_M2D));
    if (to_ptr != NULL) {
        utl_BackDoor frombd(from);
        utl_BasicM1D<UTL::SV_FLOAT> *from_ptr = dynamic_cast<utl_BasicM1D<UTL::SV_FLOAT> *>(frombd.GetPtr(UTL::SV_FLOAT, UTL::SV_ARRAY_M1D));
        if (from_ptr != NULL)
            return to_ptr -> UseArrayFrom(from_ptr);
    }
    return false;
}

bool UTL_ArrayIsSameMemory(const UTL::IntM2D &two, const UTL::IntM1D &one)
{
    utl_BackDoor twobd(two);
    utl_BasicM2D<UTL::SV_INT> *two_ptr = dynamic_cast<utl_BasicM2D<UTL::SV_INT> *>(twobd.GetPtr(UTL::SV_INT, UTL::SV_ARRAY_M2D));
    if (two_ptr != NULL) {
        utl_BackDoor onebd(one);
        utl_BasicM1D<UTL::SV_INT> *one_ptr = dynamic_cast<utl_BasicM1D<UTL::SV_INT> *>(onebd.GetPtr(UTL::SV_INT, UTL::SV_ARRAY_M1D));
        if (one_ptr != NULL) {
            const int *start1 = NULL, *end1 = NULL, *start2 = NULL, *end2 = NULL;
            int nsites = 0;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++) {
                (*one_ptr)[sites[ii]].GetPointers(start1, end1);
                (*two_ptr)[sites[ii]].GetPointers(start2, end2);
                if (start1 != start2)
                    return false;
            }
            return true;
        }
    }
    return false;
}

bool UTL_ArrayIsSameMemory(const UTL::UnsignedM2D &two, const UTL::UnsignedM1D &one)
{
    utl_BackDoor twobd(two);
    utl_BasicM2D<UTL::SV_UINT> *two_ptr = dynamic_cast<utl_BasicM2D<UTL::SV_UINT> *>(twobd.GetPtr(UTL::SV_UINT, UTL::SV_ARRAY_M2D));
    if (two_ptr != NULL) {
        utl_BackDoor onebd(one);
        utl_BasicM1D<UTL::SV_UINT> *one_ptr = dynamic_cast<utl_BasicM1D<UTL::SV_UINT> *>(onebd.GetPtr(UTL::SV_UINT, UTL::SV_ARRAY_M1D));
        if (one_ptr != NULL) {
            const unsigned int *start1 = NULL, *end1 = NULL, *start2 = NULL, *end2 = NULL;
            int nsites = 0;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++) {
                (*one_ptr)[sites[ii]].GetPointers(start1, end1);
                (*two_ptr)[sites[ii]].GetPointers(start2, end2);
                if (start1 != start2)
                    return false;
            }
            return true;
        }
    }
    return false;
}

bool UTL_ArrayIsSameMemory(const UTL::FloatM2D &two, const UTL::FloatM1D &one)
{
    utl_BackDoor twobd(two);
    utl_BasicM2D<UTL::SV_FLOAT> *two_ptr = dynamic_cast<utl_BasicM2D<UTL::SV_FLOAT> *>(twobd.GetPtr(UTL::SV_FLOAT, UTL::SV_ARRAY_M2D));
    if (two_ptr != NULL) {
        utl_BackDoor onebd(one);
        utl_BasicM1D<UTL::SV_FLOAT> *one_ptr = dynamic_cast<utl_BasicM1D<UTL::SV_FLOAT> *>(onebd.GetPtr(UTL::SV_FLOAT, UTL::SV_ARRAY_M1D));
        if (one_ptr != NULL) {
            const double *start1 = NULL, *end1 = NULL, *start2 = NULL, *end2 = NULL;
            int nsites = 0;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++) {
                (*one_ptr)[sites[ii]].GetPointers(start1, end1);
                (*two_ptr)[sites[ii]].GetPointers(start2, end2);
                if (start1 != start2)
                    return false;
            }
            return true;
        }
    }
    return false;
}
