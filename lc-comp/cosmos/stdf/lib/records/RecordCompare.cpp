#include "STDFv4Adapted.h"
#include <boost/mpl/range_c.hpp>
#include <boost/fusion/include/for_each.hpp>
#include <boost/fusion/include/zip.hpp>
#include <boost/fusion/include/at_c.hpp>
#include <boost/fusion/include/mpl.hpp>
#include <boost/format.hpp>
#include <sstream>
#include <iomanip>

using namespace LTXC::STDFv4;
namespace fz = boost::fusion;
namespace mpl = boost::mpl;

namespace
{
    struct CompareRecord
    {
        template<class T>
        void operator()(T const & ot)
        {
            equal = (rec.Type() == ot.Type()) && (rec.Get<T>() == ot);
        }
        Record const & rec;
        bool equal;
    };            
}

namespace
{
    template<class T>
    struct DisplayType
    {
        friend std::ostream & operator<<(std::ostream & strm, DisplayType const & v)
        {
            strm << v.val;
            return strm;
        }
        T const & val;
    };

    template<class T>
    DisplayType<T> MakeDisplayType(T const & val)
    {
        return DisplayType<T>{val};
    }

    template<>
    struct DisplayType<_cn>
    {
        friend std::ostream & operator<<(std::ostream & strm, DisplayType const & v)
        {
            strm << '"' << v.val << '"';
            return strm;
        }
        _cn const & val;
    };

    template<>
    struct DisplayType<_n1>
    {
        friend std::ostream & operator<<(std::ostream & strm, DisplayType const & v)
        {
            strm << "n1(" << static_cast<int>(v.val.first) << "," << static_cast<int>(v.val.second) << ")";
            return strm;
        }
        _n1 const & val;
    };

    template<>
    struct DisplayType<_c1>
    {
        friend std::ostream & operator<<(std::ostream & strm, DisplayType const & v)
        {
            strm << static_cast<short>(v.val);
            return strm;
        }
        _c1 const & val;
    };

    template<>
    struct DisplayType<_u1>
    {
        friend std::ostream & operator<<(std::ostream & strm, DisplayType const & v)
        {
            strm << static_cast<unsigned short>(v.val);
            return strm;
        }
        _u1 const & val;
    };

    template<>
    struct DisplayType<_dn>
    {
        friend std::ostream & operator<<(std::ostream & strm, DisplayType const & v)
        {
            strm << "dn(" << v.val << ")";
            return strm;
        }
        _dn const & val;
    };

    template<>
    struct DisplayType<_vn>
    {
        struct Impl : public boost::static_visitor<>
        {
            Impl(std::ostream & strm) : strm(strm) {}
            template<class T>
            void operator()(T const & v) const
            {
                strm << MakeDisplayType(v);
            }
            std::ostream & strm;
        };
        friend std::ostream & operator<<(std::ostream & strm, DisplayType const & v)
        {
            boost::apply_visitor(Impl{strm}, v.val);
            return strm;
        }
        _vn const & val;
    };

    template<class T>
    struct DisplayType<std::vector<T>>
    {
        friend std::ostream & operator<<(std::ostream & strm, DisplayType const & v)
        {
            strm << "{";
            for(size_t it = 0; it < v.val.size(); ++it)
            {
                if (it > 9)
                {
                    strm << ", + " << (v.val.size() - it) << " more elements";
                    break;
                }
                if (it)
                    strm << ", ";
                strm << MakeDisplayType(v.val[it]);
            }
            strm << "}";

            return strm;
        }
        std::vector<T> const & val;
    };

    struct DiffRecord
    {
        template<class T>
        struct Impl
        {
            template<class Index>
            void operator()(Index)
            {
                auto & lhVal = fz::at_c<Index::value>(lh);
                auto & rhVal = fz::at_c<Index::value>(rh);
                if (lhVal == rhVal)
                    return;

                equal = false;
                using boost::format;

                strm << format("  %1%.%2%: %|16t|%3% != %4%\n")
                            % RecordTypeName(T::TYPE) % boost::fusion::extension::struct_member_name<T, Index::value>::call()
                            % MakeDisplayType(lhVal) % MakeDisplayType(rhVal);
            }
            T const & lh, & rh;
            std::ostream & strm;
            bool & equal;
        };

        template<class T>
        void operator()(T const & rec)
        {
            if (rec.Type() != otRec.Type())
            {
                strm << "Records do not match - expected type " << otRec.Type() << " but was " << rec.Type() << "\n";
                equal = false;
                return;
            }
            equal = true;
            auto & ot = otRec.Get<T>();

            std::stringstream strStrm;

            typedef mpl::range_c<unsigned, 0, fz::result_of::size<T>::value > Indices;
            Impl<T> impl {rec, ot, strStrm, equal};
            fz::for_each(Indices{}, std::ref(impl));
            if (equal)
                return;
            strm << "Records do not match:\n"
                 << strStrm.str();
        }
        Record const & otRec;
        std::ostream & strm;
        bool equal;
    };            
}

bool Record::Diff(Record const & ot, std::ostream & strm) const
{
    DiffRecord dr {ot, strm, false};
    Dispatch(std::ref(dr));
    return dr.equal;
}