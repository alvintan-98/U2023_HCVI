#pragma once
// Typedefs and helpers for /vobs/vars/ unit tests
#include "UnitTestTraits.h"
#include "ExternalVarSupport.h"
#include <boost/mpl/vector/vector10.hpp>
#include <boost/mpl/vector/vector20.hpp>
#include <boost/mpl/vector/vector30.hpp>
#include <boost/mpl/joint_view.hpp>
#include <boost/mpl/filter_view.hpp>
#include <boost/mpl/contains.hpp>
#include <boost/type_traits/is_floating_point.hpp>

namespace LTXC { namespace UnitTest {

typedef boost::mpl::vector3<UTL::IntS,UTL::FloatS,UTL::UnsignedS> s_test_types;
typedef boost::mpl::vector3<UTL::IntM,UTL::FloatM,UTL::UnsignedM> m_test_types;
typedef boost::mpl::vector3<UTL::IntS1D,UTL::FloatS1D,UTL::UnsignedS1D> s1d_test_types;
typedef boost::mpl::vector3<UTL::IntM1D,UTL::FloatM1D,UTL::UnsignedM1D> m1d_test_types;
typedef boost::mpl::vector3<UTL::IntS2D,UTL::FloatS2D,UTL::UnsignedS2D> s2d_test_types;
typedef boost::mpl::vector3<UTL::IntM2D,UTL::FloatM2D,UTL::UnsignedM2D> m2d_test_types;
typedef boost::mpl::vector3<UTL::IntS3D,UTL::FloatS3D,UTL::UnsignedS3D> s3d_test_types;
typedef boost::mpl::vector3<UTL::IntM3D,UTL::FloatM3D,UTL::UnsignedM3D> m3d_test_types;
typedef boost::mpl::vector3<UTL::IntSL,UTL::FloatSL,UTL::UnsignedSL> sl_test_types;
typedef boost::mpl::vector3<UTL::IntML,UTL::FloatML,UTL::UnsignedML> ml_test_types;

typedef boost::mpl::joint_view<s_test_types,m_test_types> sm_test_types;
typedef boost::mpl::joint_view<s1d_test_types,m1d_test_types> sm1d_test_types;
typedef boost::mpl::joint_view<s2d_test_types,m2d_test_types> sm2d_test_types;
typedef boost::mpl::joint_view<s3d_test_types,m3d_test_types> sm3d_test_types;
typedef boost::mpl::joint_view<sl_test_types,ml_test_types> sml_test_types;

typedef boost::mpl::joint_view<s1d_test_types,sl_test_types> singlesite1d_test_types;
typedef boost::mpl::joint_view<m1d_test_types,ml_test_types> multisite1d_test_types;

typedef boost::mpl::vector15<UTL::IntS,UTL::FloatS,UTL::UnsignedS,
                             UTL::IntS1D,UTL::FloatS1D,UTL::UnsignedS1D,
                             UTL::IntS2D,UTL::FloatS2D,UTL::UnsignedS2D,
                             UTL::IntS3D,UTL::FloatS3D,UTL::UnsignedS3D,
                             UTL::IntSL,UTL::FloatSL,UTL::UnsignedSL> singlesite_test_types;
typedef boost::mpl::vector15<UTL::IntM,UTL::FloatM,UTL::UnsignedM,
                             UTL::IntM1D,UTL::FloatM1D,UTL::UnsignedM1D,
                             UTL::IntM2D,UTL::FloatM2D,UTL::UnsignedM2D,
                             UTL::IntM3D,UTL::FloatM3D,UTL::UnsignedM3D,
                             UTL::IntML,UTL::FloatML,UTL::UnsignedML> multisite_test_types;

typedef boost::mpl::vector30<UTL::IntS,UTL::FloatS,UTL::UnsignedS,
                             UTL::IntS1D,UTL::FloatS1D,UTL::UnsignedS1D,
                             UTL::IntS2D,UTL::FloatS2D,UTL::UnsignedS2D,
                             UTL::IntS3D,UTL::FloatS3D,UTL::UnsignedS3D,
                             UTL::IntSL,UTL::FloatSL,UTL::UnsignedSL,
                             UTL::IntM,UTL::FloatM,UTL::UnsignedM,
                             UTL::IntM1D,UTL::FloatM1D,UTL::UnsignedM1D,
                             UTL::IntM2D,UTL::FloatM2D,UTL::UnsignedM2D,
                             UTL::IntM3D,UTL::FloatM3D,UTL::UnsignedM3D,
                             UTL::IntML,UTL::FloatML,UTL::UnsignedML> all_test_types;

typedef boost::mpl::joint_view<sm1d_test_types,sml_test_types> all1d_test_types;
typedef sm2d_test_types all2d_test_types;
typedef sm3d_test_types all3d_test_types;

template<class T> struct IsFloatingPoint : boost::is_floating_point<typename traits::primitive<traits::type<T>::value>::type> {};

#define BOOST_REQUIRE_EQUAL_PERSITE(v1, v2, m)      \
    for(UTL::SITE site : GetActiveSites()) \
    {                                               \
        BOOST_REQUIRE_EQUAL(v1, v2[site]m);         \
    }

template<class T>
struct ref_type
{
    typedef typename traits::sv<traits::type<T>::value,traits::config<T>::value>::ref_type type;
};

template<class T, int Rank = traits::rank<traits::config<T>::value>::value> struct GenerateData { };
template<class T> struct GenerateData<T,0> { static T val(size_t    = 0,size_t    = 0,size_t    = 0) { return T(); } };
template<class T> struct GenerateData<T,1> { static T val(size_t d1 = 2,size_t    = 0,size_t    = 0) { return T(d1); } };
template<class T> struct GenerateData<T,2> { static T val(size_t d1 = 2,size_t d2 = 3,size_t    = 0) { return T(d1,d2); } };
template<class T> struct GenerateData<T,3> { static T val(size_t d1 = 2,size_t d2 = 3,size_t d3 = 4) { return T(d1,d2,d3); } };


class Timer
{
public:
    Timer(const char * txt, size_t runs = 1) : Header(txt),Start(clock()),Runs(runs) { }
    ~Timer()
    {
        clock_t End = clock();
    
        double elapsed = (double)(End - Start) / CLOCKS_PER_SEC;
        std::cout << Header << std::endl << "-----------------" << std::endl;
        std::cout << "Elapsed: " << elapsed << std::endl;
        std::cout << "Per run: " << ((elapsed / Runs) * 1e9) << "ns" << std::endl << std::endl;
    }
private:
    const char * Header;
    clock_t Start;
    size_t Runs;
};

template<class T> std::string GetTypeName()
{
    std::string name = __PRETTY_FUNCTION__;
    size_t pos = name.find('=');
    return name.substr(pos+2,name.length() - (pos+3));
}


typedef std::set<UTL::SITE> siteset_type;
inline siteset_type & GetActiveSites()
{
    static siteset_type _sites;
    return _sites;
}
inline siteset_type & GetLoadedSites()
{
    static siteset_type _sites;
    return _sites;
}
inline void SetActiveSites(const siteset_type & sites)
{
    UTL_SV_Helpers::SetActiveSites(sites);
    GetActiveSites() = sites;
}

inline void SetLoadedSites(const siteset_type  & sites)
{
    UTL_SV_Helpers::SetLoadedSites(sites);
    GetLoadedSites() = sites;
}


struct UT_SitesContext
{
    UT_SitesContext(UTL::SITE site):
        _backup(GetActiveSites())
    {
        siteset_type sites;
        sites.insert(site);
        SetActiveSites(sites);
    }
    template<class T>
    UT_SitesContext(const T & sites) :
        _backup(GetActiveSites())
    {
        siteset_type _set = sites;
        SetActiveSites(_set);
    }
    ~UT_SitesContext()
    {
        SetActiveSites(_backup);
    }
private:
    siteset_type _backup;
};

struct UT_LoadedSitesContext
{
    UT_LoadedSitesContext(UTL::SITE site):
        _backup(GetLoadedSites())
    {
        siteset_type sites;
        sites.insert(site);
        SetLoadedSites(sites);
    }
    template<class T>
    UT_LoadedSitesContext(const T & sites) :
        _backup(GetLoadedSites())
    {
        siteset_type _set = sites;
        SetLoadedSites(_set);
    }
    ~UT_LoadedSitesContext()
    {
        SetLoadedSites(_backup);
    }
private:
    siteset_type _backup;
};

template<class T, bool MS = boost::mpl::contains<multisite_test_types,T>::value >
struct SetValue
{
    SetValue(T & var) : _var(var) {}
    template<class OT>
    void operator()(int index, const OT & val)
    {
        _var[index] = val;
    }
    T & _var;
};

template<class T>
struct SetValue<T,true>
{
    SetValue(T & var) : _var(var) {}
    template<class OT>
    void operator()(int index, const OT & val)
    {
        for(UTL::SITE site : GetActiveSites())
            _var[site][index] = val;
    }
    T & _var;
};

} }