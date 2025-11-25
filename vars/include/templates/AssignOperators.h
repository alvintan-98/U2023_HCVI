#pragma once
#include "templates/OperatorsGeneric.h"
#include <boost/static_assert.hpp>

namespace UTL {

namespace Operators
{
    class Plus
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh += rh;
        }
        static const char * str() { return  "+="; }
    };
    class Minus
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh -= rh;
        }
        static const char * str() { return  "-="; }
    };
    class Divide
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh /= rh;
        }
        static const char * str() { return  "/="; }
    };
    class Multiply
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh *= rh;
        }
        static const char * str() { return  "*="; }
    };
    class Modulus
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh %= rh;
        }
        static const char * str() { return  "%="; }
    };
    class BitwiseAnd
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh &= rh;
        }
        static const char * str() { return  "&="; }
    };
    class BitwiseOr
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh |= rh;
        }
        static const char * str() { return  "|="; }
    };
    class BitwiseXOr
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh ^= rh;
        }
        static const char * str() { return  "^="; }
    };
    class LeftShift
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh <<= rh;
        }
        static const char * str() { return  "<<="; }
    };
    class RightShift
    {
    public:
        template<class LH, class RH> __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh)
        {
            lh >>= rh;
        }
        static const char * str() { return  ">>="; }
    };
}

} // End namespace UTL

namespace SVOpsImpl
{
    typedef CommonUtils<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE> COMMON_UTILS;

    template<class Op, class LH, class RH> inline __attribute__((always_inline))
    std::string error_func()
    {
        std::stringstream strm;
        std::string lhType = GetTypeName<LH>();
        std::string rhType = GetTypeName<RH>();
        strm << lhType << "& " << lhType << "::operator" << Op::str() << "(const " << rhType << "&)";
        return strm.str();
    }

    class SvException : public std::runtime_error
    {
    public:
        SvException(UTL_ERR_CODE code, std::string const & str) : std::runtime_error(str), _code(code) {};
        UTL_ERR_CODE code() { return _code; }
    private:
        UTL_ERR_CODE _code;
    };

    template<class LH, class RH, class Eval> inline __attribute__((always_inline))
    typename boost::enable_if<IsSInHdr<RH> >::type
    scalar_test(LH & lh, RH const & rh, Eval eval)
    {
        const bool rhVoid = IsVoid(rh);

        if (!rhVoid)
        {
            typedef typename scalar_type<RH>::type scalar_t;

            scalar_t rhVal = scalar_type<RH>::get(rh);

            eval(lh,ScalarValue(rhVal), true_());
        }
        else
            SetVoid(lh);
    }

    template<class LH, class RH, class Eval> inline __attribute__((always_inline))
    typename boost::disable_if<IsSInHdr<RH> >::type
    scalar_test(LH & lh, RH const & rh, Eval eval)
    {
        const bool rhVoid = IsVoid(rh);

        if (!rhVoid)
        {
            typedef typename scalar_type<RH>::type scalar_t;
            typedef typename boost::remove_const<typename boost::remove_reference<scalar_t>::type>::type clean_scalar_t;
            typedef typename if_<is_sv<clean_scalar_t>::value,false_,true_>::type scalar_bool_type;

            scalar_t rhVal = scalar_type<RH>::get(rh);

            bool rhScalar = IsScalar(rhVal);

            if ( rhScalar )
                eval(lh,ScalarValue(rhVal), true_());
            else
                eval(lh,rhVal, scalar_bool_type());
        }
        else
            SetVoid(lh);
    }

    template<class Op>
    struct EvalS
    {
        typedef Op op;
        template<class LH, class RH> inline __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh, true_)
        {
            BOOST_AUTO_TPL(lhData, COMMON_UTILS::GetPtr(lh));
            Op()(*lhData, rh);
        }
        template<class LH, class RH> inline __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh, false_)
        {
            typename FuncImpl<LH>::data_type lhData = Data(lh);
            typename FuncImpl<RH>::const_data_type rhData = Data(rh);
            eval_op<Op>(lhData, rhData);
        }
    };

    template<class Op>
    struct EvalM
    {
        typedef Op op;
        template<class LH, class RH> inline __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh, true_)
        {
            BOOST_AUTO_TPL(lhData, COMMON_UTILS::GetPtr(lh));
            Op()(*lhData, rh);
        }
        // Has non-scalar
        template<class LH, class RH> inline __attribute__((always_inline))
        void operator()(LH & lh, RH const & rh, false_)
        {
            int nsites;
            const UTL::SITE *sites = CurrentSites(nsites);
            for (int ii = 0; ii < nsites; ii++)
            {
                UTL::SITE site = sites[ii];
                typename FuncImpl<LH>::site_type lhRef = Site(lh,site);
                typename FuncImpl<RH>::const_site_type rhRef = Site(rh,site);

                typename FuncImpl<LH>::site_sv_type lhVal = static_cast<typename FuncImpl<LH>::site_sv_type>(lhRef);
                typename FuncImpl<RH>::const_site_sv_type rhVal = static_cast<typename FuncImpl<RH>::const_site_sv_type>(rhRef);

                scalar_test(lhVal, rhVal, EvalS<Op>());
            }
        }
    };

    template<class Op, UTL::SV_CONFIG CFG, bool = (CFG == UTL::SV_LIST_S || CFG == UTL::SV_LIST_M)>
    struct Impl
    {
        template<class LH, class RH> inline __attribute__((always_inline))
        static void eval(LH & lh, RH const & rh, const std::type_info * type)
        {
            if (lh.Valid())
            {
                typedef typename if_<is_multisite<LH>::value, EvalM<Op>, EvalS<Op> >::type eval_type;
            
                scalar_test(lh, rh, eval_type());
            }
        }
    };

    // Construct the L variable, posibly with an enum std::type_info when required
    template<class RV, bool = RV::TYPE == UTL::SV_ENUM>
    struct ConstructL
    {
        inline __attribute__((always_inline))
        static RV eval(const std::type_info * type)
        {
            return RV();
        }
    };

    template<class RV>
    struct ConstructL<RV,true>
    {
        inline __attribute__((always_inline))
        static RV eval(const std::type_info * type)
        {
            return RV(*type);
        }
    };

    template<class T> struct is_list_or_m_sv { enum { value = (T::CFG == UTL::SV_LIST_S || T::CFG == UTL::SV_LIST_M || T::CFG == UTL::SV_SCALAR_M) }; };

    // Get the data from the var:
    // For SL/ML types, this gives back the utl_BasicSL/utl_BasicML types
    // For M types, it gives back utl_BasicM
    // For S types, it gives back the data type (ie int from an IntS)
    template<class T, bool = if_<is_sv<T>::value, is_list_or_m_sv<T>, false_>::type::value>
    struct get_list_data
    {
        typedef typename scalar_type<T>::type type;
        inline __attribute__((always_inline))
        static type data(T const & ot)
        {
            return scalar_type<T>::get(ot);
        }
    };

    template<class T>
    struct get_list_data<T,true>
    {
        typedef typename boost::remove_const<typename boost::remove_reference<T>::type>::type clean_T;
        typedef const typename sv_traits::external_types<clean_T>::types::internal_type & type;
        inline __attribute__((always_inline))
        static type data(T const & ot)
        {
            return *COMMON_UTILS::GetPtr(ot);
        }
    };

    template<class Op,UTL::SV_CONFIG CFG>
    struct Impl<Op,CFG,true>
    {
        template<class LH, class RH> inline __attribute__((always_inline))
        static void eval(LH & lh, RH const & rh, const std::type_info * type)
        {
            if (!IsVoid(rh))
            {
                BOOST_AUTO_TPL(lhData, COMMON_UTILS::GetPtr(lh));
                typedef typename get_list_data<RH>::type data_type;
                data_type rhData = get_list_data<RH>::data(rh);

                if (lh.Valid())
                    Op()(*lhData,rhData);
                else if (UTL::SVOps::is_same<Op,UTL::Operators::Plus>::value)
                {
                    lh = ConstructL<LH>::eval(type);
                    *lhData += rhData;
                }
            }
        }
    };
}

namespace UTL {

template<class Op, class LHT, class RHT>
void ExecuteAssignOperator(LHT & lh, const RHT & rh, const std::type_info * type)
{
    using namespace SVOpsImpl;
    static std::string funcName = error_func<Op,LHT,RHT>();
    

    typedef SVOps::assign_enable<LHT,RHT,Op> enable_type;
    BOOST_STATIC_ASSERT(enable_type::value);

    try
    {
        if (lh.Valid())
        {
            BOOST_AUTO_TPL(lhPtr, COMMON_UTILS::GetPtr(lh));
            COMMON_UTILS::SmartCopyCheck(&lh, lhPtr);
            Impl<Op,LHT::CFG>::eval(lh, rh, type);
        }
    }
    catch(SvException & ex)
    {
        BackTrace::utl_BackTrace __BT(funcName.c_str(), &lh);
        utl_SVReportError(ex.code(), ex.what());
    }
}

}
