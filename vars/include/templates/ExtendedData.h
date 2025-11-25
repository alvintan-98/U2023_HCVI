#pragma once

#include <UnisonGlobals.h>
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/make_shared.hpp>
#include <boost/tuple/tuple.hpp>
#include <boost/tuple/tuple_comparison.hpp>
#include <boost/container/flat_map.hpp>
#include <typeinfo>
#include <mutex>
#include "EnumSupport.h"

namespace LTXC
{
template<UTL::SV_TYPE TYPE> struct ExtendedData;
struct BaseExtendedData
{
    template<UTL::SV_TYPE TYPE>
    static boost::shared_ptr<ExtendedData<TYPE> > Find(const ExtendedData<TYPE> & ot)
    {
        typedef ExtendedData<TYPE> ext_type;
        
        typename ext_type::mutex_lock lock;

        typename ext_type::data_map_type::iterator it = ext_type::data_map().find(ot);
        if (it != ext_type::data_map().end())
            return it->second;

        boost::shared_ptr<ext_type> ptr = boost::make_shared<ext_type>(ot);
        ext_type::data_map().insert(it,std::make_pair(ot,ptr));
        return ptr;
    }
};

template<UTL::SV_TYPE TYPE>
struct ExtendedData : public BaseExtendedData
{
    const static bool HasExt = false;

    template<UTL::SV_TYPE FTYPE>
    static boost::shared_ptr<ExtendedData<FTYPE> > Find(const ExtendedData<FTYPE>  & ot)
    {
        return boost::shared_ptr<ExtendedData<FTYPE> >();
    }

    void Clear() {}
    template<class Archive> void serialize(Archive & ar, const unsigned int version) {}

    struct mutex_lock {};
};

template<>
struct ExtendedData<UTL::SV_ENUM> : public BaseExtendedData
{
    const static bool HasExt = true;

    LTXC::SVEnumMap::data_ptr_type ptr;

    using BaseExtendedData::Find;

    void Clear()
    {
        ptr.reset();
    }

    const std::type_info * GetType() const
    {
        if (ptr)
            return ptr->info;
        return NULL;
    }

    const std::string & GetName() const
    {
        if (ptr)
            return ptr->name;
        throw std::runtime_error("Invalid enum data");
    }

    void SetType(const std::type_info * val)
    {
        ptr = LTXC::SVEnumMap::GetData(val);
    }

    void SetTypeByName(std::string const & name)
    {
        ptr = LTXC::SVEnumMap::GetData(name, true);
    }

    void SetData(LTXC::SVEnumMap::data_ptr_type const & inPtr)
    {
        ptr = inPtr;
    }

    template<class Archive> void serialize(Archive & ar, const unsigned int version)
    {
        if (ptr)
        {
            std::string & name = ptr->name;
            ar & name;
        }
        else
        {
            std::string name = "UNKNOWN_ENUM";
            ar & name;
        }
    }

    struct mutex_lock
    {
        mutex_lock() : lock(mutex()) {}
        std::lock_guard<std::mutex> lock;
        static std::mutex & mutex();
    };
private:
    friend struct BaseExtendedData;
    struct Compare
    {
        bool operator()(const ExtendedData & lh, const ExtendedData & rh) const
        {
            return lh.ptr < rh.ptr;
        }
    };
    typedef boost::container::flat_map<ExtendedData,boost::shared_ptr<ExtendedData>, Compare> data_map_type;
    static data_map_type & data_map();
};

template<>
struct ExtendedData<UTL::SV_FLOAT> : public BaseExtendedData
{
    const static bool HasExt = true;

    typedef boost::tuple<int,UTL::SV_UNIT_RANGE,std::string> data_type;
    data_type data;
    enum 
    {
        Precision, Range, Units
    };

    using BaseExtendedData::Find;

    ExtendedData() : data(-1, UTL::SV_RANGE_AUTO, "")
    {
    }

    void Clear()
    {
        SetPrecision(-1);
        SetRange(UTL::SV_RANGE_AUTO);
        SetUnits("");
    }

    int GetPrecision() const
    {
        return boost::get<Precision>(data);
    }

    UTL::SV_UNIT_RANGE GetRange() const
    {
        return boost::get<Range>(data);
    }

    const std::string & GetUnits() const
    {
        return boost::get<Units>(data);
    }

    void SetPrecision(int val)
    {
        boost::get<Precision>(data) = val;
    }

    void SetRange(UTL::SV_UNIT_RANGE val)
    {
        boost::get<Range>(data) = val;
    }

    void SetUnits(const std::string & val)
    {
        boost::get<Units>(data) = val;
    }

    bool SetUnitsIfUndefined(const std::string & val)
    {
        std::string & units = boost::get<Units>(data);
        if (units.empty())
        {
            units = val;
            return true;
        }
        return false;
    }

    template<class Archive> void serialize(Archive & ar, const unsigned int version)
    {
        std::string & units = boost::get<Units>(data);
        UTL::SV_UNIT_RANGE & range = boost::get<Range>(data);
        int & precision = boost::get<Precision>(data);
        ar & units;
        ar & range;
        ar & precision;
    }

    struct mutex_lock
    {
        mutex_lock() : lock(mutex()) {}
        std::lock_guard<std::mutex> lock;
        static std::mutex & mutex();
    };

private:
    friend struct BaseExtendedData;
    struct Compare
    {
        bool operator()(const ExtendedData & lh, const ExtendedData & rh) const
        {
            return lh.data < rh.data;
        }
    };
    typedef boost::container::flat_map<ExtendedData,boost::shared_ptr<ExtendedData>, Compare> data_map_type;
    static data_map_type & data_map();
};

struct IfDefault
{
    template<class T> bool operator()(const T & ot)
    {
        return true;
    }
};

struct IfUndefinedStr
{
    template<class T> bool operator()(const T & ot)
    {
        return ot.empty();
    }
};

template<UTL::SV_TYPE> class utl_SInHdr;

template<UTL::SV_TYPE TYPE, class IF = IfDefault>
struct ExtVal
{
    typedef ExtendedData<TYPE> ext_type;

    template<size_t V, class T> static
    typename boost::tuples::element<V,ext_type>::type
    Get(const T & ot)
    {
        return boost::get<V>(ot.GetExt().data);
    }

    template< size_t V, class T, class Val> static
    void Set(T & ot, const Val & val)
    {
        boost::get<V>(ot.GetExt().data) = val;
    }

    template<class Val,size_t V> static void Set(utl_SInHdr<TYPE> & ot, const Val & val);

};
}