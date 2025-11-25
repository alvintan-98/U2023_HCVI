#include "EnumSupport.h"
#include "VarInternals.h"

#include <boost/make_shared.hpp>
#include <boost/container/flat_map.hpp>

#include <sstream>

using namespace LTXC::SVEnumMap;
using namespace UTL;

namespace
{
    static const std::type_info * TM_RESULT_TYPE = &typeid(TM_RESULT);

    struct Impl
    {
        typedef boost::container::flat_map<std::type_info const *, data_ptr_type> type_to_data_type;
        typedef boost::container::flat_map<std::string, data_ptr_type> name_to_data_type;
        type_to_data_type type_to_data;
        name_to_data_type name_to_data;

        // Optimize TM_RESULT as it's the most commonly used in datalog
        data_ptr_type TM_RESULT_ptr;

        Impl()
        {
            // We're gonna try to optimize TM_RESULT due to how often it is used
            TM_RESULT_ptr = boost::make_shared<Data>();
            TM_RESULT_ptr->name = "TM_RESULT";
            TM_RESULT_ptr->info = TM_RESULT_TYPE;
            
            type_to_data.insert(type_to_data_type::value_type{TM_RESULT_TYPE, TM_RESULT_ptr});
            name_to_data.insert(name_to_data_type::value_type{"TM_RESULT", TM_RESULT_ptr});
        }
    };

    Impl & instance()
    {
        static Impl * instance = new Impl();
        return *instance;
    }
}

namespace LTXC { namespace SVEnumMap {

    data_ptr_type GetData(std::string const & name, bool createIfMissing)
    {
        data_ptr_type ret;
        Impl::name_to_data_type & map = instance().name_to_data;
        Impl::name_to_data_type::iterator it = map.lower_bound(name);

        // If the entry was not found, either error or create depending on createIfMissing
        if (it == map.end() || map.key_comp()(name, it->first))
        {
            if (!createIfMissing)
                throw std::runtime_error("Unknown enum: " + name);

            // Create an empty data entry
            ret = boost::make_shared<Data>();
            ret->name = name;

            map.insert(it, std::make_pair(name, ret));
        }
        else
            ret = it->second;

        return ret;
    }

    data_ptr_type GetData(std::type_info const * info)
    {
        if (!info)
            return data_ptr_type();

        if (info == TM_RESULT_TYPE)
            return instance().TM_RESULT_ptr;

        Impl::type_to_data_type & map = instance().type_to_data;
        Impl::type_to_data_type::iterator it = map.lower_bound(info);
        
        // If the type info isn't found, we're gonna have to insert an entry for it
        // Hopefully it will be updated later with proper values
        if (it == map.end() || map.key_comp()(info, it->first))
        {
            // This is slower than the map lookup, but only needs to happen once per type_info
            // Generally this isn't an issue because after global initialization, the enums from applibs will already
            // be in the map, loaded from the MID data.
            std::string name = utl_GetTypeName(info);

            data_ptr_type data;

            // See if this enum is in the name map already:
            Impl::name_to_data_type & nameMap = instance().name_to_data;
            Impl::name_to_data_type::iterator nameIt = nameMap.lower_bound(name);
            if (nameIt == nameMap.end() || nameMap.key_comp()(name, nameIt->first))
            {
                // If not, add it
                data = boost::make_shared<Data>();
                data->name = name;
                data->info = info;
                nameMap.insert(nameIt, std::make_pair(name, data));
            }
            else
                data = nameIt->second;

            map.insert(it, std::make_pair(info, data));
            return data;
        }

        return it->second;
    }

    namespace
    {
        template<SV_CONFIG CFG>
        data_ptr_type GetDataPtrImpl(BasicVar const & var)
        {
            typedef Common<UTL::SV_ENUM,CFG> COMMON;
            typedef typename COMMON::EXT EXT;
            const EXT & ext = static_cast<const EXT &>(var);
            BOOST_AUTO_TPL(ptr,COMMON::GetPtr(ext));
            if (!ptr)
                throw std::runtime_error("Enum was UTL_VOID and has no type info");

            return ptr->GetExt().ptr;
        }
    }

    data_ptr_type GetData(BasicVar const & var)
    {
        data_ptr_type ret;
        
        UTL::SV_TYPE type = var.GetType();
        if (type != UTL::SV_ENUM)
            throw std::runtime_error("Expected Enum SV type, saw " + std::string(utl_TypeName(type)));

        UTL::SV_CONFIG cfg = var.GetConfig();
        switch(cfg)
        {
        case UTL::SV_SCALAR_S: ret = GetDataPtrImpl<UTL::SV_SCALAR_S>(var); break;
        case UTL::SV_SCALAR_M: ret = GetDataPtrImpl<UTL::SV_SCALAR_M>(var); break;
        case UTL::SV_ARRAY_S1D: ret = GetDataPtrImpl<UTL::SV_ARRAY_S1D>(var); break;
        case UTL::SV_ARRAY_M1D: ret = GetDataPtrImpl<UTL::SV_ARRAY_M1D>(var); break;
        case UTL::SV_ARRAY_S2D: ret = GetDataPtrImpl<UTL::SV_ARRAY_S2D>(var); break;
        case UTL::SV_ARRAY_M2D: ret = GetDataPtrImpl<UTL::SV_ARRAY_M2D>(var); break;
        case UTL::SV_ARRAY_S3D: ret = GetDataPtrImpl<UTL::SV_ARRAY_S3D>(var); break;
        case UTL::SV_ARRAY_M3D: ret = GetDataPtrImpl<UTL::SV_ARRAY_M3D>(var); break;
        case UTL::SV_LIST_S: ret = GetDataPtrImpl<UTL::SV_LIST_S>(var); break;
        case UTL::SV_LIST_M: ret = GetDataPtrImpl<UTL::SV_LIST_M>(var); break;

        case UTL::SV_CONFIG_NONE:
        case UTL::SV_MAX_CONFIG:
            throw std::runtime_error("Invalid SV config in Enum");
        }

        return ret;
    }

    namespace
    {
        void GetValueName(data_ptr_type const & data, int value, std::ostream & strm, bool fullName, const char * passedInName)
        {
            if (fullName)
            {
                if (!data)
                    strm << (passedInName ? : "UNKNOWN_ENUM::");
                else
                    strm << data->name << "::";
            }

            if (!data)
            {
                strm << value;
                return;
            }

            Data::values_map & values = data->values;
            Data::values_map::right_iterator it = values.right.find(value);
            if (it != values.right.end())
                strm << it->second;
            else
                strm << value;
        }
    }

    void GetValueName(data_ptr_type const & data, int value, std::ostream & strm, bool fullName)
    {
        GetValueName(data, value, strm, fullName, NULL);
    }

    std::string GetValueName(data_ptr_type const & data, int value, bool fullName)
    {
        std::ostringstream strm;
        GetValueName(data, value, strm, fullName, NULL);
        return strm.str();
    }

    std::string GetValueName(std::string const & name, int value, bool fullName)
    {
        std::ostringstream strm;
        data_ptr_type data = GetData(name);
        GetValueName(data, value, strm, fullName, name.c_str());
        return strm.str();
    }

    std::string GetValueName(BasicVar const & var, int value, bool fullName)
    {
        data_ptr_type data = GetData(var);
        return GetValueName(data, value, fullName);
    }

    // DLOG requires the following rules for formatting:
    // If we have the value name, use that. ie: TM_PASS
    // If we have the enum name, but not the value name, use ENUM_VAME(value). ie: TM_RESULT(0)
    // Otherwise, just use the value. ie: 0
    std::string GetDlogValueName(BasicVar const & var, int value)
    {
        std::ostringstream strm;

        data_ptr_type data = GetData(var);
        if (!data)
            strm << value;
        else
        {
            Data::values_map & values = data->values;
            Data::values_map::right_iterator it = values.right.find(value);
            if (it != values.right.end())
                strm << it->second;
            else
                strm << data->name << "(" << value << ")";
        }

        return strm.str();
    }


} }

namespace UTL_SV_Helpers
{
    void AddEnum(std::string const & name, std::type_info const * type,
             std::vector<UTL::EnumData::EnumValue> const & vals)
    {
        typedef Impl::name_to_data_type::iterator name_it_type;
        typedef Impl::type_to_data_type::iterator type_it_type;

        Impl & impl = instance();

        name_it_type name_it = impl.name_to_data.lower_bound(name);
        type_it_type type_it = impl.type_to_data.lower_bound(type);

        bool nameFound = name_it != impl.name_to_data.end() && !impl.name_to_data.key_comp()(name, name_it->first);
        bool typeFound = type_it != impl.type_to_data.end() && !impl.type_to_data.key_comp()(type, type_it->first);

        // This is the bidirectional map of value name <-> integer value.
        Data::values_map values;
        for(UTL::EnumData::EnumValue const & val : vals)
        {
            values.left.insert(Data::values_map::left_value_type(val.valueName, val.value));
        }

        // If we found the name and type
        if (nameFound && typeFound)
        {
            // and they point to the same data
            if (name_it->second == type_it->second)
            {
                // Swap in the new values, which is going to be faster
                // than checking if they are the same and then swapping
                data_ptr_type & data = name_it->second;
                data->values.swap(values);
                return;
            }

            // Otherwise, if they point to different things, change the type_info iter to point to the name iter
            // because it appears to have changed.
            // We'll also clear the type info pointer on the old type_it value for safety.
            type_it->second->info = NULL;
            type_it->second = name_it->second;
            return;
        }
        // Otherwise, we're missing the name or type, or both, in the maps

        // If the name is found, we reproduce the checks above
        // and add the type to the map
        if (nameFound)
        {
            data_ptr_type & data = name_it->second;
            data->values.swap(values);

            impl.type_to_data.insert(type_it, std::make_pair(type, data));
            return;
        }

        // Otherwise, we'll add a new entry and if the type was found, update it, otherwise add
        // a new value for it.

        data_ptr_type data = boost::make_shared<Data>();
        data->name = name;
        data->values.swap(values);
        data->info = type;

        impl.name_to_data.insert(name_it, std::make_pair(name, data));

        // If the type was found, it means the name that type was pointing to may have changed
        // So we'll add the new name and change the type_it to point to the new one while clearing
        // the info pointer on the old one.
        if (typeFound)
        {
            type_it->second->info = NULL;
            type_it->second = data;
        }
        else
            impl.type_to_data.insert(type_it, std::make_pair(type, data));
    }
}
