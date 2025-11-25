#pragma once
#include <stdexcept>
#include <string>
#include <sstream>
#include <algorithm>
#include "templates/OperatorsGeneric.h"

namespace UTL {

inline bool operator==(StringS const & lh, std::string const & rh)  { return UTL_SV_Helpers::GetScalarValue<std::string>(lh) == rh; }
inline bool operator!=(StringS const & lh, std::string const & rh)  { return UTL_SV_Helpers::GetScalarValue<std::string>(lh) != rh; }
inline bool operator<(StringS const & lh, std::string const & rh)   { return UTL_SV_Helpers::GetScalarValue<std::string>(lh) < rh; }
inline bool operator<=(StringS const & lh, std::string const & rh)  { return UTL_SV_Helpers::GetScalarValue<std::string>(lh) <= rh; }
inline bool operator>(StringS const & lh, std::string const & rh)   { return UTL_SV_Helpers::GetScalarValue<std::string>(lh) > rh; }
inline bool operator>=(StringS const & lh, std::string const & rh)  { return UTL_SV_Helpers::GetScalarValue<std::string>(lh) >= rh; }

inline bool operator==(std::string const & lh, StringS const & rh)  { return rh == lh; }
inline bool operator!=(std::string const & lh, StringS const & rh)  { return rh != lh; }
inline bool operator<(std::string const & lh, StringS const & rh)   { return rh >= lh; }
inline bool operator<=(std::string const & lh, StringS const & rh)  { return rh > lh;  }
inline bool operator>(std::string const & lh, StringS const & rh)   { return rh <= lh; }
inline bool operator>=(std::string const & lh, StringS const & rh)  { return rh < lh;  }

inline bool operator==(const char * lh, StringS const & rh)     { return UTL_SV_Helpers::GetScalarValue<std::string>(rh) == lh; }
inline bool operator!=(const char * lh, StringS const & rh)     { return UTL_SV_Helpers::GetScalarValue<std::string>(rh) != lh; }
inline bool operator<(const char * lh, StringS const & rh)      { return UTL_SV_Helpers::GetScalarValue<std::string>(rh) >= lh; }
inline bool operator<=(const char * lh, StringS const & rh)     { return UTL_SV_Helpers::GetScalarValue<std::string>(rh) > lh;  }
inline bool operator>(const char * lh, StringS const & rh)      { return UTL_SV_Helpers::GetScalarValue<std::string>(rh) <= lh; }
inline bool operator>=(const char * lh, StringS const & rh)     { return UTL_SV_Helpers::GetScalarValue<std::string>(rh) < lh;  }


inline StringS operator+(StringS const & lh, std::string const & rh)  { return (UTL_SV_Helpers::GetScalarValue<std::string>(lh) + rh).c_str(); }
inline StringS operator+(std::string const & lh, StringS const & rh)  { return (lh + UTL_SV_Helpers::GetScalarValue<std::string>(rh)).c_str(); }

namespace Operators
{
    class Plus
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type1<LH,RH>::plus operator()(LH const & lh, RH const & rh)
        {
            return lh + rh;
        }
        template<class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(LH & lh, RH const & rh)
        {
            lh += rh;
        }
        template<class LH> inline __attribute__((always_inline)) static
        void list_eval(LH & lh, std::string const & rh)
        {
            lh += rh.c_str();
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class Minus
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type2<LH,RH>::minus operator()(LH const & lh, RH const & rh)
        {
            return lh - rh;
        }
        template<class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(LH & lh, RH const & rh)
        {
            lh -= rh;
        }
        template<class LH> inline __attribute__((always_inline)) static
        void list_eval(LH & lh, std::string const & rh)
        {
            lh += rh.c_str();
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class Divide
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type2<LH,RH>::divide operator()(LH const & lh, RH const & rh)
        {
            return lh / rh;
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class Multiply
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type2<LH,RH>::multiply operator()(LH const & lh, RH const & rh)
        {
            return lh * rh;
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class Modulus
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type3<LH,RH>::modulus operator()(LH const & lh, RH const & rh)
        {
            return lh % rh;
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class BitwiseAnd
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type3<LH,RH>::bitwiseand operator()(LH const & lh, RH const & rh)
        {
            return lh & rh;
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class BitwiseOr
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type3<LH,RH>::bitwiseor operator()(LH const & lh, RH const & rh)
        {
            return lh | rh;
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class BitwiseXOr
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type3<LH,RH>::bitwisexor operator()(LH const & lh, RH const & rh)
        {
            return lh ^ rh;
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class LeftShift
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type3<LH,RH>::leftshift operator()(LH const & lh, RH const & rh)
        {
            return lh << rh;
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class RightShift
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) typename type3<LH,RH>::rightshift operator()(LH const & lh, RH const & rh)
        {
            return lh >> rh;
        }
        enum { is_compare_op = false, is_equal_op = false, is_nequal_op = false };
    };
    class LessThan
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) bool operator()(LH const & lh, RH const & rh)
        {
            return lh < rh;
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, LH const & lh, RH const & rh)
        {
            SVOpsImpl::eval_op<LessThan>(ret, lh, rh);
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, SVOpsImpl::range<LH> const & lh, SVOpsImpl::range<RH> const & rh)
        {
            if (lh == rh)
                ret = false;
            else
                ret = std::lexicographical_compare(lh.start, lh.end, rh.start, rh.end);
        }
        enum { is_compare_op = true, is_equal_op = false, is_nequal_op = true };
    };
    class GreaterThan
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) bool operator()(LH const & lh, RH const & rh)
        {
            return lh > rh;
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, LH const & lh, RH const & rh)
        {
            SVOpsImpl::eval_op<GreaterThan>(ret, lh, rh);
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, SVOpsImpl::range<LH> const & lh, SVOpsImpl::range<RH> const & rh)
        {
            LessThan::list_eval(ret, rh, lh);
        }
        enum { is_compare_op = true, is_equal_op = false, is_nequal_op = true };
    };
    class LessThanEqual
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) bool operator()(LH const & lh, RH const & rh)
        {
            return lh <= rh;
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, LH const & lh, RH const & rh)
        {
            SVOpsImpl::eval_op<LessThanEqual>(ret, lh, rh);
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, SVOpsImpl::range<LH> const & lh, SVOpsImpl::range<RH> const & rh)
        {
            GreaterThan::list_eval(ret, lh, rh);
            ret.swap();
        }
        enum { is_compare_op = true, is_equal_op = true, is_nequal_op = false };
    };
    class GreaterThanEqual
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) bool operator()(LH const & lh, RH const & rh)
        {
            return lh >= rh;
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, LH const & lh, RH const & rh)
        {
            SVOpsImpl::eval_op<GreaterThanEqual>(ret, lh, rh);
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, SVOpsImpl::range<LH> const & lh, SVOpsImpl::range<RH> const & rh)
        {
            LessThan::list_eval(ret, lh, rh);
            ret.swap();
        }
        enum { is_compare_op = true, is_equal_op = true, is_nequal_op = false };
    };
    class Equal
    {
    public:
        template<class LH, class RH>
        bool operator()(LH const & lh, RH const & rh)
        {
            return lh == rh;
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, LH const & lh, RH const & rh)
        {
            SVOpsImpl::eval_op<Equal>(ret, lh, rh);
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, SVOpsImpl::range<LH> const & lh, SVOpsImpl::range<RH> const & rh)
        {
            if (lh.length() == rh.length())
                SVOpsImpl::eval_op<Equal>(ret, lh, rh);
            else
                ret = false;
        }
        enum { is_compare_op = true, is_equal_op = true, is_nequal_op = false };
    };
    class NotEqual
    {
    public:
        template<class LH, class RH> inline __attribute__((always_inline)) bool operator()(LH const & lh, RH const & rh)
        {
            return !Equal()(lh,rh);
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, LH const & lh, RH const & rh)
        {
            SVOpsImpl::eval_op<NotEqual>(ret, lh, rh);
        }
        template<class RV, class LH, class RH> inline __attribute__((always_inline)) static
        void list_eval(RV & ret, SVOpsImpl::range<LH> const & lh, SVOpsImpl::range<RH> const & rh)
        {
            if (lh.length() == rh.length())
                SVOpsImpl::eval_op<NotEqual>(ret, lh, rh);
            else
                ret = true;
        }
        enum { is_compare_op = true, is_equal_op = false, is_nequal_op = true };
    };
};

} // End namespace UTL

namespace SVOpsImpl
{
    // All values are scalar as RV is a Scalar SV that can be stored in the header for speed
    template<class RV, class LH, class RH, class Eval> inline __attribute__((always_inline))
    typename boost::enable_if<IsSInHdr<RV> >::type
    scalar_test(RV & rv, LH const & lh, RH const & rh, Eval eval, bool lhVoid, bool rhVoid)
    {
        if (!(lhVoid || rhVoid))
        {
            typename scalar_type<LH>::type lhVal = scalar_type<LH>::get(lh);
            typename scalar_type<RH>::type rhVal = scalar_type<RH>::get(rh);

            eval(rv,ScalarValue(lhVal),ScalarValue(rhVal),true_());
        }
        else
            SetVoid(rv);
    }

    template<class RV, class LH, class RH, class Eval> inline __attribute__((always_inline))
    typename boost::disable_if<IsSInHdr<RV> >::type
    scalar_test(RV & rv, LH const & lh, RH const & rh, Eval eval, bool lhVoid, bool rhVoid)
    {
        if (!(lhVoid || rhVoid))
        {
            typename scalar_type<LH>::type lhVal = scalar_type<LH>::get(lh);
            typename scalar_type<RH>::type rhVal = scalar_type<RH>::get(rh);

            bool lhScalar = IsScalar(lhVal);
            bool rhScalar = IsScalar(rhVal);

            if ( lhScalar && rhScalar )
                eval(rv,ScalarValue(lhVal),ScalarValue(rhVal),true_());
            else if ( lhScalar )
                eval(rv,ScalarValue(lhVal),rhVal,false_());
            else if ( rhScalar )
                eval(rv,lhVal,ScalarValue(rhVal),false_());
            else
                eval(rv,lhVal,rhVal,false_());
        }
        else if (is_eq<typename Eval::op>::value)
            SetBool(rv,lhVoid == rhVoid);
        else if (is_neq<typename Eval::op>::value)
            SetBool(rv,lhVoid != rhVoid);
        else
            SetVoid(rv);
    }

    template<class Op>
    struct EvalS
    {
        typedef Op op;
        // Both scalar
        template<class RV, class LH, class RH> inline __attribute__((always_inline))
        void operator()(RV & rv, LH const & lh, RH const & rh, true_)
        {
            eval_op<Op>(rv, lh, rh);
        }
        // Has non-scalar
        template<class RV, class LH, class RH> inline __attribute__((always_inline))
        void operator()(RV & rv, LH const & lh, RH const & rh, false_)
        {
            typename FuncImpl<RV>::data_type rvData = Data(rv);
            typename FuncImpl<LH>::const_data_type lhData = Data(lh);
            typename FuncImpl<RH>::const_data_type rhData = Data(rh);
            eval_op<Op>(rvData, lhData, rhData);
        }
    };

    template<class Op>
    struct EvalM
    {
        typedef Op op;
        // Both scalar
        template<class RV, class LH, class RH> inline __attribute__((always_inline))
        void operator()(RV & rv, LH const & lh, RH const & rh, true_)
        {
            eval_op<Op>(rv, lh, rh);
        }
        // Has non-scalar
        template<class RV, class LH, class RH> inline __attribute__((always_inline))
        void operator()(RV & rv, LH const & lh, RH const & rh, false_)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites && !end(rv); ii++)
            {
                UTL::SITE site = sites[ii];
                typename FuncImpl<RV>::site_type rvRef = Site(rv,site);
                typename FuncImpl<LH>::const_site_type lhRef = Site(lh,site);
                typename FuncImpl<RH>::const_site_type rhRef = Site(rh,site);

                typename FuncImpl<RV>::site_sv_type rvVal = static_cast<typename FuncImpl<RV>::site_sv_type>(rvRef);
                typename FuncImpl<LH>::const_site_sv_type lhVal = static_cast<typename FuncImpl<LH>::const_site_sv_type>(lhRef);
                typename FuncImpl<RH>::const_site_sv_type rhVal = static_cast<typename FuncImpl<RH>::const_site_sv_type>(rhRef);

                scalar_test(rvVal, lhVal, rhVal, EvalS<Op>(), IsVoid(lhVal), IsVoid(rhVal));
            }
        }
    };

    // Resize / return type support below:

    template<class T> struct ret_type : UTL::identity<T> {};
    template<> struct ret_type<bool&> : UTL::identity<ShortCircuitBool> {};
    
    template<class LH, class RH>
    struct size_type
    {
        typedef rank<config<LH>::CFG> lhRankType;
        typedef rank<config<RH>::CFG> rhRankType;
        enum {
            lhRank = lhRankType::value,
            rhRank = rhRankType::value,
            value = if_<(lhRank > rhRank),lhRankType,rhRankType>::type::value
        };
    };

    template<class RV, bool = RV::TYPE == UTL::SV_ENUM>
    struct ResizeEnum
    {
        inline __attribute__((always_inline))
        static RV eval(const std::type_info * type)
        {
            return RV();
        }
        inline __attribute__((always_inline))
        static RV eval(int i1, const std::type_info * type)
        {
            return RV(i1);
        }
        inline __attribute__((always_inline))
        static RV eval(int i1, int i2, const std::type_info * type)
        {
            return RV(i1,i2);
        }
        inline __attribute__((always_inline))
        static RV eval(int i1, int i2, int i3, const std::type_info * type)
        {
            return RV(i1,i2,i3);
        }
    };
    template<class RV>
    struct ResizeEnum<RV,true>
    {
        inline __attribute__((always_inline))
        static RV eval(const std::type_info * type)
        {
            if (type)
                return RV(*type);
            else
                throw std::runtime_error("Unknown enum type");
        }
        inline __attribute__((always_inline))
        static RV eval(int i1, const std::type_info * type)
        {
            if (type)
                return RV(*type,i1);
            else
                throw std::runtime_error("Unknown enum type");
        }
        inline __attribute__((always_inline))
        static RV eval(int i1, int i2, const std::type_info * type)
        {
            if (type)
                return RV(*type,i1,i2);
            else
                throw std::runtime_error("Unknown enum type");
        }
        inline __attribute__((always_inline))
        static RV eval(int i1, int i2, int i3, const std::type_info * type)
        {
            if (type)
                return RV(*type,i1,i2,i3);
            else
                throw std::runtime_error("Unknown enum type");
        }
    };


    template<class RV, class LH, class RH, bool = (rank<config<LH>::CFG>::value > 0), bool = (rank<config<RH>::CFG>::value > 0)>
    struct ResizeImpl
    {
        inline __attribute__((always_inline))
        static RV eval(LH const &, RH const &, const std::type_info * type, int_<0>)
        {
            return ResizeEnum<RV>::eval(type);
        }
        inline __attribute__((always_inline))
        static bool valid_size(LH const & lh, RH const & rh, int_<0>)
        {
            return true;
        }
    };

    template<class RV, class LH, class RH>
    struct ResizeImpl<RV,LH,RH,true,false>
    {
        inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const &, const std::type_info * type, int_<1>)
        {
            return ResizeEnum<RV>::eval(lh.GetSize(1),type);
        }
        inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const &, const std::type_info * type, int_<2>)
        {
            return ResizeEnum<RV>::eval(lh.GetSize(2),lh.GetSize(1),type);
        }
        inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const &, const std::type_info * type, int_<3>)
        {
            return ResizeEnum<RV>::eval(lh.GetSize(3),lh.GetSize(2),lh.GetSize(1),type);
        }
        template<int I> inline __attribute__((always_inline))
        static bool valid_size(LH const & lh, RH const & rh, int_<I>)
        {
            return true;
        }
    };

    template<class RV, class LH, class RH>
    struct ResizeImpl<RV,LH,RH,false,true>
    {
        template<int I> inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const & rh, const std::type_info * type, int_<I> i)
        {
            return ResizeImpl<RV,RH,LH,true,false>::eval(rh,lh,type,i);
        }
        template<int I> inline __attribute__((always_inline))
        static bool valid_size(LH const & lh, RH const & rh, int_<I>)
        {
            return true;
        }
    };

    template<class RV, class LH, class RH>
    struct ResizeImpl<RV,LH,RH,true,true>
    {
        inline __attribute__((always_inline))
        static bool valid_size(LH const & lh, RH const & rh, int_<1>)
        {
            return (lh.GetSize(1) == rh.GetSize(1));
        }
        inline __attribute__((always_inline))
        static bool valid_size(LH const & lh, RH const & rh, int_<2>)
        {
            return (lh.GetSize(1) == rh.GetSize(1) &&
                    lh.GetSize(2) == rh.GetSize(2));
        }
        inline __attribute__((always_inline))
        static bool valid_size(LH const & lh, RH const & rh, int_<3>)
        {
            return (lh.GetSize(1) == rh.GetSize(1) &&
                    lh.GetSize(2) == rh.GetSize(2) &&
                    lh.GetSize(3) == rh.GetSize(3));
        }
        inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const & rh, const std::type_info * type, int_<1> i)
        {
            if (valid_size(lh, rh, i))
                return ResizeImpl<RV,LH,RH,true,false>::eval(lh,rh,type,i);
            else
            {
                std::stringstream strm;
                strm << "Operands are of different sizes: "
                     << GetTypeName<LH>() << "(" << lh.GetSize(1) << ") and "
                     << GetTypeName<RH>() << "(" << rh.GetSize(1) << ")";
                throw std::runtime_error(strm.str());
            }
        }
        inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const & rh, const std::type_info * type, int_<2> i)
        {
            if (valid_size(lh, rh, i))
                return ResizeImpl<RV,LH,RH,true,false>::eval(lh,rh,type,i);
            else
            {
                std::stringstream strm;
                strm << "Operands are of different sizes: "
                     << GetTypeName<LH>() << "(" << lh.GetSize(2) << "," << lh.GetSize(1) << ") and "
                     << GetTypeName<RH>() << "(" << rh.GetSize(2) << "," << rh.GetSize(1) << ")";
                throw std::runtime_error(strm.str());
            }
        }
        inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const & rh, const std::type_info * type, int_<3> i)
        {
            if (valid_size(lh, rh, i))
                return ResizeImpl<RV,LH,RH,true,false>::eval(lh,rh,type,i);
            else
            {
                std::stringstream strm;
                strm << "Operands are of different sizes: "
                     << GetTypeName<LH>() << "(" << lh.GetSize(3) << "," << lh.GetSize(2) << "," << lh.GetSize(1) << ") and "
                     << GetTypeName<RH>() << "(" << rh.GetSize(3) << "," << rh.GetSize(2) << "," << rh.GetSize(1) << ")";
                throw std::runtime_error(strm.str());
            }
        }
    };

    template<class RV>
    struct ResizeNoBool
    {
        template<class RVT, class LH, class RH> inline __attribute__((always_inline)) static
        typename boost::disable_if_c<config<RVT>::CFG == UTL::SV_SCALAR_S,RVT>::type
        impl_eval(LH const & lh, RH const & rh, const std::type_info * type, bool lhVoid, bool rhVoid)
        {
            RVT ret(UTL::UTL_VOID);
            if (!(lhVoid || rhVoid))
            {
                try
                {
                    ret = ResizeImpl<RVT,LH,RH>::eval(lh,rh,type,int_<size_type<LH,RH>::value>());
                }
                catch(std::exception & ex)
                {
                    utl_SVReportError(UTL_ERR_GENERIC_CRITICAL, ex.what());
                }
            }
            return ret;
        }
        template<class RVT, class LH, class RH> inline __attribute__((always_inline)) static
        typename boost::enable_if_c<config<RVT>::CFG == UTL::SV_SCALAR_S,RVT>::type
        impl_eval(LH const & lh, RH const & rh, const std::type_info * type, bool lhVoid, bool rhVoid)
        {
            return ResizeEnum<RV>::eval(type);
        }
        template<class LH, class RH> inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const & rh, const std::type_info * type, bool lhVoid, bool rhVoid)
        {
            return impl_eval<RV,LH,RH>(lh,rh,type,lhVoid,rhVoid);
        }
    };

    template<>
    struct ResizeNoBool<bool>
    {
        template<class LH, class RH> inline __attribute__((always_inline))
        static bool eval(LH const &, RH const &, const std::type_info * type, bool lhVoid, bool rhVoid)
        {
            return true;
        }
    };

    
    template<class RV, class LH, class RH> inline __attribute__((always_inline))
    RV CreateRet(LH const & lh, RH const & rh, const std::type_info * type, bool lhVoid, bool rhVoid)
    {
        return ResizeNoBool<RV>::eval(lh,rh,type,lhVoid,rhVoid);
    }

    // SL and ML need to be handled differently for +/- operators

    template<class Op, class RV, class LH, class RH, bool = Op::is_compare_op>
    struct CheckSize_impl
    {
        inline __attribute__((always_inline))
        static bool eval(RV & ret, LH const & lh, RH const & rh, bool lhVoid, bool rhVoid)
        {
            if (!(lhVoid || rhVoid))
            {
                bool valid = ResizeImpl<RV,LH,RH>::valid_size(lh,rh,int_<size_type<LH,RH>::value>());
    
                // If the sizes match or it is a scalar + array or scalar + scalar,
                // continue doing the op
                if (valid)
                {
                    if (is_neq<Op>::value)
                        ret.reverse();
                    return true;
                }
                // If the sizes do not match but the op is !=, return true
                else if (Op::is_nequal_op)
                    ret = true;
                // Otherwise, return false
                else
                    ret = false;
    
                return false;
            }
            else if (is_eq<Op>::value && lhVoid == rhVoid)
                ret = true;
            else
                ret = false;
            return true;
        }
    };

    template<class Op, class RV, class LH, class RH>
    struct CheckSize_impl<Op,RV,LH,RH,false>
    {
        inline __attribute__((always_inline))
        static bool eval(RV & ret, LH const & lh, RH const & rh, bool lhVoid, bool rhVoid)
        {
            return true;
        }
    };
    
    template<class Op, class RV, class LH, class RH> inline __attribute__((always_inline))
    bool CheckSize(RV & ret, LH const & lh, RH const & rh, bool lhVoid, bool rhVoid)
    {
        return CheckSize_impl<Op,RV,LH,RH>::eval(ret,lh,rh,lhVoid,rhVoid);
    }

    template<class RV, class Op, UTL::SV_CONFIG CFG, bool = (CFG == UTL::SV_LIST_S || CFG == UTL::SV_LIST_M)>
    struct Impl
    {
        template<class LH, class RH> inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const & rh, const std::type_info * type)
        {
            bool lhVoid = IsVoid(lh);
            bool rhVoid = IsVoid(rh);
            RV ret = CreateRet<RV>(lh,rh,type,lhVoid,rhVoid);
        
            typename ret_type<RV&>::type retVal(ret);

            if (CheckSize<Op>(retVal, lh, rh, lhVoid, rhVoid))
            {
                typedef typename if_<is_multisite<LH>::value || is_multisite<RH>::value, EvalM<Op>, EvalS<Op> >::type eval_type;
            
                scalar_test(retVal, lh, rh, eval_type(), lhVoid, rhVoid);
            }
            return ret;
        }
    };

    // SL/ML +/-:

    

    template<class RV, class LH, class RH, class Eval> inline __attribute__((always_inline))
    void void_test(RV & rv, LH const & lh, RH const & rh, Eval eval)
    {
        const bool lhVoid = IsVoid(lh);
        const bool rhVoid = IsVoid(rh);

        if (!(lhVoid || rhVoid))
        {
            typename scalar_type<LH>::type lhVal = scalar_type<LH>::get(lh);
            typename scalar_type<RH>::type rhVal = scalar_type<RH>::get(rh);

            eval(rv,lhVal,rhVal);
        }
        else if (is_eq<typename Eval::op>::value)
            SetBool(rv,lhVoid == rhVoid);
        else if (is_neq<typename Eval::op>::value)
            SetBool(rv,lhVoid != rhVoid);
        else
            SetVoid(rv);
    }

    template<class Op>
    struct EvalSL
    {
        typedef Op op;
        // Has non-scalar
        template<class RV, class LH, class RH> inline __attribute__((always_inline))
        void operator()(RV & rv, LH const & lh, RH const & rh)
        {
            typename FuncImpl<LH>::const_data_type lhData = Data(lh);
            typename FuncImpl<RH>::const_data_type rhData = Data(rh);

            Op::list_eval(rv, lhData, rhData);
        }
    };

    template<class Op>
    struct EvalML
    {
        typedef Op op;
        // Has non-scalar
        template<class RV, class LH, class RH> inline __attribute__((always_inline))
        void operator()(RV & rv, LH const & lh, RH const & rh)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites && !end(rv); ii++)
            {
                UTL::SITE site = sites[ii];
                typename FuncImpl<RV>::site_type rvRef = Site(rv,site);
                typename FuncImpl<LH>::const_site_type lhRef = Site(lh,site);
                typename FuncImpl<RH>::const_site_type rhRef = Site(rh,site);

                typename FuncImpl<RV>::site_sv_type rvVal = static_cast<typename FuncImpl<RV>::site_sv_type>(rvRef);
                typename FuncImpl<LH>::const_site_sv_type lhVal = static_cast<typename FuncImpl<LH>::const_site_sv_type>(lhRef);
                typename FuncImpl<RH>::const_site_sv_type rhVal = static_cast<typename FuncImpl<RH>::const_site_sv_type>(rhRef);

                void_test(rvVal, lhVal, rhVal, EvalSL<Op>());
            }
        }
    };

    template<class RV, bool = RV::TYPE == UTL::SV_ENUM>
    struct ConstructL
    {
        inline __attribute__((always_inline))
        static RV eval(bool Void, const std::type_info * type)
        {
            if (Void)
                return RV(UTL::UTL_VOID);
            return RV();
        }
    };

    template<class RV>
    struct ConstructL<RV,true>
    {
        inline __attribute__((always_inline))
        static RV eval(bool Void, const std::type_info * type)
        {
            if (Void)
                return RV(UTL::UTL_VOID);
            return RV(*type);
        }
    };

    template<class RV, class Op>
    struct ImplL
    {
        template<class LH, class RH> inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const & rh, const std::type_info * type)
        {
            bool lhVoid = IsVoid(lh);
            bool rhVoid = IsVoid(rh);
            bool isVoid = lhVoid  ? rhVoid || UTL::SVOps::is_same<Op, UTL::Operators::Minus>::value : false;
            RV ret = ConstructL<RV>::eval(isVoid, type);

            if (!isVoid)
            {
                typename scalar_type<LH>::type lhVal = scalar_type<LH>::get(lh);
                typename scalar_type<RH>::type rhVal = scalar_type<RH>::get(rh);

                ret += lhVal;
                Op::list_eval(ret,rhVal);
            }
            return ret;
        }
    };

    template<class Op>
    struct ImplL<bool,Op>
    {
        template<class LH, class RH> inline __attribute__((always_inline))
        static bool eval(LH const & lh, RH const & rh, const std::type_info * type)
        {
            bool ret = true;
            bool lhVoid = IsVoid(lh);
            bool rhVoid = IsVoid(rh);
            if (!(lhVoid || rhVoid))
            {
                ShortCircuitBool retVal(ret);
                if (is_neq<Op>::value)
                    retVal.reverse();

                typedef typename if_<is_multisite<LH>::value || is_multisite<RH>::value, EvalML<Op>, EvalSL<Op> >::type eval_type;
                void_test(retVal, lh, rh, eval_type());
            }
            else if (is_eq<Op>::value)
                ret = lhVoid == rhVoid;
            else if (is_neq<Op>::value)
                ret = lhVoid != rhVoid;
            else
                ret = false;
            return ret;
        }
    };

    template<class RV,class Op,UTL::SV_CONFIG CFG>
    struct Impl<RV,Op,CFG,true>
    {
        template<class LH, class RH> inline __attribute__((always_inline))
        static RV eval(LH const & lh, RH const & rh, const std::type_info * type)
        {
            return ImplL<RV,Op>::eval(lh, rh, type);
        }
    };
}

/*

Resize retVal if needed

Singlesite:
    If lh & rh scalar, do single op on scalar values
    If lh scalar, do std::list op on lh scalar value + rh
    If rh scalar, do std::list op on lh + rh scalar value
    Else do std::list op on lh + rh
Multisite:
    Check MS vars for scalar like above
    If either non-scalar, do site iteration:
    Per site: Singlesite eval above

*/
namespace UTL {

template<class Op, class RV, class LH, class RH>
RV ExecuteOperator(const LH & lh, const RH & rh, const std::type_info * type)
{
    using namespace SVOpsImpl;

    return Impl<RV,Op,context<LH,RH,Op>::return_CFG::CFG>::eval(lh,rh,type);
}

}

