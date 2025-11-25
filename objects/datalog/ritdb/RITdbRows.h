#pragma once
#include "RITdbInterface.h"
#include <boost/optional.hpp>
#include <boost/utility/string_view.hpp>
#include <boost/variant.hpp>
#include <mutex>
#include <vector>

namespace UTL
{
    struct RITRows::Impl
    {
        Impl() {}
        Impl(Impl const & ot) : rows(ot.rows) {}

        using strview_t = boost::string_view;
        using ostrview_t = boost::optional<boost::string_view>;
        using ostr_t = boost::optional<std::string>;

        typedef boost::variant<
            Entity,
            int,
            unsigned,
            int64_t,
            float,
            double,
            std::string,
            std::vector<Entity>,
            std::vector<int>,
            std::vector<unsigned>,
            std::vector<int64_t>,
            std::vector<float>,
            std::vector<double>
        > value_t;

        using oval_t = boost::optional<value_t>;

        struct Row
        {
            Entity entity;
            EntityOrIndex index;
            std::string name;
            oval_t value;
            ostr_t value2;
        };

        std::vector<Row> rows;
        std::mutex mtx;

        std::string str(strview_t const & val)
        {
            return std::string(val.data(), val.size());
        }

        ostr_t ostr(ostrview_t const & val)
        {
            ostr_t ret;
            if (val)
                ret = str(*val);
            return ret;
        }

        template<class T>
        oval_t variantVal(T val)
        {
            return value_t{val};
        }
        oval_t variantVal(strview_t const & val)
        {
            return value_t{str(val)};
        }
        oval_t variantVal(ostrview_t const & val)
        {
            value_t ret;
            if (val)
                ret = str(*val);
            return ret;
        }

        template<class T>
        std::vector<T> vec(std::pair<T const *,T const *> const & value)
        {
            return std::vector<T>(value.first, value.second);
        }

        void writeValue2(const Entity & entity, const EntityOrIndex & index, strview_t const & name, ostrview_t const & value2)
        {
            rows.push_back(Row{entity, index, str(name), oval_t{}, ostr(value2)});
        }

        template<class T>
        void write(const Entity & entity, const EntityOrIndex & index, strview_t const & name, T && value, ostrview_t const & value2)
        {
            rows.push_back(Row{entity, index, str(name), variantVal(value), ostr(value2)});
        }

        template<class T>
        void write(const Entity & entity, strview_t const & name, std::pair<T const *,T const *> const & value, ostrview_t const & value2)
        {
            rows.push_back(Row{entity, EntityOrIndex{-1}, str(name), oval_t{vec(value)}, ostr(value2)});
        }

        void WriteValue2Impl(const Entity & entity, const EntityOrIndex & index, StringRef const & name, StringRef const & value2);

        void WriteImpl(const Entity & entity, const EntityOrIndex & index, StringRef const & name, const Entity & value, StringRef const & value2);
        void WriteImpl(const Entity & entity, const EntityOrIndex & index, StringRef const & name, int value, StringRef const & value2);
        void WriteImpl(const Entity & entity, const EntityOrIndex & index, StringRef const & name, unsigned value, StringRef const & value2);
        void WriteImpl(const Entity & entity, const EntityOrIndex & index, StringRef const & name, int64_t value, StringRef const & value2);
        void WriteImpl(const Entity & entity, const EntityOrIndex & index, StringRef const & name, float value, StringRef const & value2);
        void WriteImpl(const Entity & entity, const EntityOrIndex & index, StringRef const & name, double value, StringRef const & value2);
        void WriteImpl(const Entity & entity, const EntityOrIndex & index, StringRef const & name, StringRef const & value, StringRef const & value2);

        void WriteImpl(const Entity & entity, StringRef const & name, std::pair<int const *,int const *> const & value, StringRef const & value2);
        void WriteImpl(const Entity & entity, StringRef const & name, std::pair<unsigned const *,unsigned const *> const & value, StringRef const & value2);
        void WriteImpl(const Entity & entity, StringRef const & name, std::pair<int64_t const *,int64_t const *> const & value, StringRef const & value2);
        void WriteImpl(const Entity & entity, StringRef const & name, std::pair<float const *,float const *> const & value, StringRef const & value2);
        void WriteImpl(const Entity & entity, StringRef const & name, std::pair<double const *,double const *> const & value, StringRef const & value2);
        void WriteImpl(const Entity & entity, StringRef const & name, std::pair<Entity const *,Entity const *> const & value, StringRef const & value2);

        static void CopyOnWrite(RITRows &);
    };
}