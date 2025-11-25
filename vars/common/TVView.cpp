#include "VarInternals.h"
#include "VarDoubleDispatch.h"

#include "TestProg.hxx"

#include <boost/utility/enable_if.hpp>
#include <boost/type_traits/is_same.hpp>

#include <iostream>
#include <sstream>

#include "tv_data_display.h"

typedef int (*add_row_func)(const char *, const char *, const void *);

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG, bool is_multi_site = sv_traits::cfg_traits::is_multi_site<CFG>::value> struct TotalViewBasicVar_callback_impl
{
};

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG> struct TotalViewBasicVar_callback_impl<TYPE,CFG,true>;
template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG> struct TotalViewBasicVar_callback_impl<TYPE,CFG,false>;

template<UTL::SV_CONFIG CFG> struct TotalViewBasicVar_callback_impl<UTL::SV_PIN,CFG,true>
{
    template<class F> static bool execute(F f) { return false; }
};
template<> struct TotalViewBasicVar_callback_impl<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE,false>
{
    template<class F> static bool execute(F f) { return false; }
};

class TotalViewBasicVar_callback
{
public:
    TotalViewBasicVar_callback(const UTL::BasicVar & ot, add_row_func add_row) : _ref(ot), _add_row(add_row) {}
    template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
    bool operator()()
    {
        return TotalViewBasicVar_callback_impl<TYPE,CFG>::execute(*this);
    }
    const UTL::BasicVar & data() const
    {
        return _ref;
    }
    int add_row(const char * a1, const char * a2, const void * a3)
    {
        return _add_row(a1,a2,a3);
    }
private:
    const UTL::BasicVar & _ref;
    add_row_func _add_row;
    template<UTL::SV_TYPE,UTL::SV_CONFIG,bool> friend struct TotalViewBasicVar_callback_impl;
};

template<UTL::SV_TYPE TYPE,UTL::SV_CONFIG CFG> struct TotalViewDataTypes;

template<UTL::SV_CONFIG CFG> struct TotalViewDataTypes<UTL::SV_INT,CFG> { static const char * Type(const UTL::BasicVar &) { return "int"; } };
template<UTL::SV_CONFIG CFG> struct TotalViewDataTypes<UTL::SV_UINT,CFG> { static const char * Type(const UTL::BasicVar &) { return "$unsigned_int"; } };
template<UTL::SV_CONFIG CFG> struct TotalViewDataTypes<UTL::SV_FLOAT,CFG> { static const char * Type(const UTL::BasicVar &) { return "double"; } };
template<UTL::SV_CONFIG CFG> struct TotalViewDataTypes<UTL::SV_BOOL,CFG> { static const char * Type(const UTL::BasicVar &) { return "bool"; } };
template<UTL::SV_CONFIG CFG> struct TotalViewDataTypes<UTL::SV_STRING,CFG> { static const char * Type(const UTL::BasicVar &) { return "UTL::StringS"; } };
template<> struct TotalViewDataTypes<UTL::SV_STRING,UTL::SV_SCALAR_S> { static const char * Type(const UTL::BasicVar &) { return "$string"; } };
template<UTL::SV_CONFIG CFG> struct TotalViewDataTypes<UTL::SV_OBJECT,CFG> { static const char * Type(const UTL::BasicVar &) { return "$string"; } };
template<UTL::SV_CONFIG CFG> struct TotalViewDataTypes<UTL::SV_ENUM,CFG> { static const char * Type(const UTL::BasicVar &) { return "int"; } };

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG> struct SizeHelper
{
    template<class T>
    static int Size(const T * ptr, int dim)
    {
        return ptr->GetSize(dim);
    }
};

template<UTL::SV_TYPE TYPE> struct SizeHelper<TYPE,UTL::SV_SCALAR_S>
{
    template<class T>
    static int Size(const T *, int)
    {
        return 0;
    }
};

template<class T>
typename boost::enable_if<boost::is_same<T,UTL::StringS> >::type
StringHack(const T * start, const T * end)
{
    T * ptr = const_cast<T*>(start);
    for(; ptr != end; ++ptr)
    {
        utl_StdHdr & hd = reinterpret_cast<utl_StdHdr&>(*ptr);
        utl_StringS * ptr = dynamic_cast<utl_StringS *>(hd.RD.GetPtr());
        if (ptr)
            ptr->TotalViewHack = true;
    }
}

template<class T> typename boost::disable_if<boost::is_same<T,UTL::StringS> >::type StringHack(const T * start, const T * end) { }


template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct TotalViewFormatHelper
{
    typedef Common<TYPE,CFG> COMMON;
    typedef sv_traits::types<TYPE,CFG> traits;
    typedef TotalViewDataTypes<TYPE,CFG> tv_type;
    typedef typename traits::data_type DT;
    typedef typename traits::external_type EXT;
    typedef typename traits::internal_type INT;

    static void SingleSite(TotalViewBasicVar_callback & ot, const EXT & var, const char * name = "data")
    {
        if (var.Valid())
        {
            BOOST_AUTO(ptr,COMMON::GetPtr(var));
        
            const DT * start = NULL, * end = NULL;
            if (ptr && ptr->GetPointers(start,end))
            {
                if (CFG != UTL::SV_SCALAR_S)
                {
                    char type_name[256];
                    StringHack(start,end);
        
                    if (CFG == UTL::SV_ARRAY_S2D)
                    {
                        int dim1 = SizeHelper<TYPE,CFG>::Size(ptr,1);
                        int dim2 = SizeHelper<TYPE,CFG>::Size(ptr,2);
        
                        snprintf(type_name,sizeof(type_name),"%s[%d][%d]", tv_type::Type(var), dim2, dim1);
                    }
                    else
                    {
                        int dim1 = SizeHelper<TYPE,CFG>::Size(ptr,1);
                        snprintf(type_name,sizeof(type_name),"%s[%d]", tv_type::Type(var), dim1);
                    }
                    (void) ot.add_row(name,type_name,start);
                }
                else
                    (void) ot.add_row(name,tv_type::Type(var),start);
            }
        }
        else
            (void) ot.add_row(name,TV_ttf_type_ascii_string,"UTL_VOID");
    }
};

template<>
struct TotalViewFormatHelper<UTL::SV_STRING,UTL::SV_SCALAR_S>
{
    static const UTL::SV_TYPE TYPE = UTL::SV_STRING;
    static const UTL::SV_CONFIG CFG = UTL::SV_SCALAR_S;

    typedef Common<TYPE,CFG> COMMON;
    typedef sv_traits::types<TYPE,CFG> traits;
    typedef TotalViewDataTypes<TYPE,CFG> tv_type;
    typedef traits::data_type DT;
    typedef traits::external_type EXT;
    typedef traits::internal_type INT;

    static void SingleSite(TotalViewBasicVar_callback & ot, const EXT & var, const char * name = "data")
    {
        const INT * ptr = COMMON::GetPtr(var);
        if (ptr)
            (void) ot.add_row(name,TV_ttf_type_ascii_string,ptr->GetSingleValue().c_str());
    }
};

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct TotalViewBasicVar_callback_impl<TYPE,CFG,true>
{
    typedef Common<TYPE,CFG> COMMON;
    typedef sv_traits::types<TYPE,CFG> traits;
    typedef typename traits::external_type EXT;
    typedef typename sv_traits::cfg_traits::decay<CFG>::single single_decay;
    typedef sv_traits::types<TYPE,single_decay::value> site_traits;
    static bool execute(TotalViewBasicVar_callback & ot)
    {
        const EXT & var = static_cast<const EXT &>(ot.data());
        BOOST_AUTO(ptr,COMMON::GetPtr(var));
        if (ptr)
        {
            char site_name[] = "SITE_XXXX";
            char & site_num = site_name[5];
            int nsites;
            const UTL::SITE *sites = utl_Sites::GetLoadedSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                snprintf(&site_num,5,"%i",(int)sites[ii]);
                const UTL::BasicVar * svar = ptr->GetSlaveVar(sites[ii]);
                typedef typename site_traits::external_type S_EXT;
                const S_EXT * sptr = static_cast<const S_EXT*>(svar);
                if (sptr)
                    TotalViewFormatHelper<TYPE,single_decay::value>::SingleSite(ot,*sptr,site_name);
                else
                    (void) ot.add_row(site_name,TV_ttf_type_ascii_string,"UTL_VOID");
            }
        }
        else
            (void) ot.add_row("data",TV_ttf_type_ascii_string,"UTL_VOID");
        return true;
    }
};

template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
struct TotalViewBasicVar_callback_impl<TYPE,CFG,false>
{
    typedef sv_traits::types<TYPE,CFG> traits;
    typedef typename traits::external_type EXT;
    static bool execute(TotalViewBasicVar_callback & ot)
    {
        const EXT & var = static_cast<const EXT &>(ot.data());
        TotalViewFormatHelper<TYPE,CFG>::SingleSite(ot,var);
        return true;
    }
};

void AddHdrInfo(const UTL::BasicVar * bvar, add_row_func add_row)
{
#ifdef DEBUG
    const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr&>(*bvar);
    if (hd.RD.IsObj == false)
    {
        if (hd.IsValid() && !hd.RD.IsInHdr && hd.RD.GetPtr() && hd.RD.Type != UTL::SV_ARRAY_OF)
            (void) add_row("Ptr","utl_BasicVar",hd.RD.GetPtr());
        (void) add_row("Header","utl_StdHdr::RD_type",&hd);
    }
    else
        (void) add_row("Header","utl_StdHdr",&hd);
#endif
}

int TV_ttf_display_type_int ( const UTL::BasicVar * bvar, add_row_func add_row )
{
    if (EV_CURTP->debugger_pid == 0 && bvar)
    {
        const UTL::hdr_handle & HD = reinterpret_cast<const UTL::hdr_handle&>(*bvar);
        const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr&>(*bvar);

        if (hd.RD.Cfg == UTL::SV_SCALAR_S && hd.RD.Type == UTL::SV_STRING)
        {
            const utl_StringS * ptr = dynamic_cast<const utl_StringS *>(hd.RD.GetPtr());
            if (!ptr || !ptr->TotalViewHack)
            {
                (void) add_row("HD","$double",&HD);
                AddHdrInfo(bvar, add_row);
            }
        }
        else
        {
            (void) add_row("HD","$double",&HD);
            AddHdrInfo(bvar, add_row);
        }

    
        if (bvar && bvar->Valid())
        {
            const utl_StdHdr & hdr = CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE>::GetHdr(*bvar);
            SV_DoubleDispatch(hdr.RD.Type,hdr.RD.Cfg, TotalViewBasicVar_callback(*bvar, add_row));
        }
        else
        {
            (void) add_row("string",TV_ttf_type_ascii_string,"UTL_VOID");
        }
        return TV_ttf_format_ok_elide;
    }
    return TV_ttf_format_raw;
}
