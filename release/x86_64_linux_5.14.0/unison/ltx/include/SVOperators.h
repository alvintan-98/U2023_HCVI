#pragma once

#include <typeinfo>
#include <SVOperatorTraits.h>

namespace UTL
{
    namespace SVOps
    {
        template<class T> struct KnownPrimitives : false_ {};
        template<> struct KnownPrimitives<int> : true_ {};
        template<> struct KnownPrimitives<unsigned> : true_ {};
        template<> struct KnownPrimitives<bool> : true_ {};
        template<> struct KnownPrimitives<double> : true_ {};
        template<> struct KnownPrimitives<const char *> : true_ {};
        template<> struct KnownPrimitives<Object> : true_ {};
    
        // Cast any non-known types to the known primitive types
        // ie: long double -> double
        // 
        // This is used when one of the types is not a primitive and not an SV, but has
        // a conversion operator that allows it to be used together with the SV.
        template<class T, bool IsKnownSV = is_sv<T>::value, bool IsKnownPrim = KnownPrimitives<T>::value, bool IsArith = primitive_TYPE<T>::value>
        struct Convert
        {
            typedef T type;
    
            // DT is provided by the operator and is computed through use of the primitive<>
            // template and the return types TYPE
            template<class DT> struct result_type : identity<const DT> { };
        };
        // If the type is an SV, it might be a Ref class, so cast it to the normal class
        template<class T, bool IsArith>
        struct Convert<T,true,false,IsArith>
        {
            typedef typename sv<T::TYPE,T::CFG>::type type;
            template<class> struct result_type : identity<const type &> { };
            static const std::type_info * typeinfo() { return NULL; }
        };
        // If the type is a known primitive, pass it through as is
        template<class T, bool IsArith>
        struct Convert<T,false,true,IsArith>
        {
            typedef T type;
            template<class> struct result_type : identity<const T &> { };
            static const std::type_info * typeinfo() { return NULL; }
        };
        // If the type is an arithmetic type but not one of the known ones above, convert it
        template<class T>
        struct Convert<T,false,false,true>
        {
            typedef typename primitive_TYPE<T>::type type;
            template<class> struct result_type : identity<const type> { };
            static const std::type_info * typeinfo() { return NULL; }
        };
        // For Enums, cast to the BasicEnum type
        template<template<class> class T, class ENCT>
        struct Convert<T<ENCT>,true,false,false>
        {
            typedef T<ENCT> enum_type;
            typedef typename sv<static_cast<UTL::SV_TYPE>(enum_type::TYPE),static_cast<UTL::SV_CONFIG>(enum_type::CFG)>::type type; //SPR 158280, vkurkchi
    
            template<class> struct result_type : identity<const type &> { };
            static const std::type_info * typeinfo() { return &typeid(ENCT); }
        };

    }

    // This is the outlined operator, defined in libvars.so for all valid combinations
    // This is limited to SV types (BasicEnum for any enum) and the known primitive types:
    // int, unsigned, double, bool, const char *, and Object
    template<class Op, class RVT, class LHT, class RHT>
    RVT ExecuteOperator(const LHT & lh, const RHT & rh, const std::type_info *);

    template<class Op, class LHT, class RHT>
    void ExecuteAssignOperator(LHT & lh, const RHT & rh, const std::type_info *);


    // This combination of #line and always_inline prevents the debugger from stepping into the implementation
#ifdef __GNUC__
#line 0 "/dev/null"
#define GCC_ALWAYS_INLINE inline __attribute__((always_inline))
#else
#define GCC_ALWAYS_INLINE inline
#endif

    template<class Op, class LHT, class RHT>
    GCC_ALWAYS_INLINE typename SVOps::return_type<LHT,RHT,Op>::type OperatorImplementation(LHT const & lh, RHT const & rh)
    {
        typedef SVOps::return_type<LHT,RHT,Op> RT_type;
        typedef typename RT_type::type RVT;
        typedef typename SVOps::primitive<RT_type::ctx::return_TYPE::TYPE>::type DT_type;
        typedef typename SVOps::Convert<LHT>::template result_type<DT_type>::type lh_type;
        typedef typename SVOps::Convert<RHT>::template result_type<DT_type>::type rh_type;
        return ExecuteOperator<Op,typename SVOps::Convert<RVT>::type>(
            static_cast<lh_type>(lh),
            static_cast<rh_type>(rh),
            SVOps::Convert<RVT>::typeinfo()
        );
    }

    // If ReturnType<LHT,RHT,Name>::type is not defined for the arguments LHT, RHT, Name
    // Then the compiler will consider the operator to not exist through use of SFINAE
    #define DEFINE_UTL_OPERATOR(Op,Sym) \
        template<class LHT, class RHT> \
        GCC_ALWAYS_INLINE typename SVOps::return_type<LHT,RHT,Op>::type operator Sym(LHT const & lh, RHT const & rh) \
        { \
            return OperatorImplementation<Op>(lh,rh); \
        }

    DEFINE_UTL_OPERATOR(Operators::Plus,+)
    DEFINE_UTL_OPERATOR(Operators::Minus,-)
    DEFINE_UTL_OPERATOR(Operators::Multiply,*)
    DEFINE_UTL_OPERATOR(Operators::Divide,/)
    DEFINE_UTL_OPERATOR(Operators::Modulus,%)
    DEFINE_UTL_OPERATOR(Operators::BitwiseOr,|)
    DEFINE_UTL_OPERATOR(Operators::BitwiseAnd,&)
    DEFINE_UTL_OPERATOR(Operators::BitwiseXOr,^)
    DEFINE_UTL_OPERATOR(Operators::LeftShift,<<)
    DEFINE_UTL_OPERATOR(Operators::RightShift,>>)
    DEFINE_UTL_OPERATOR(Operators::Equal,==)
    DEFINE_UTL_OPERATOR(Operators::NotEqual,!=)
    DEFINE_UTL_OPERATOR(Operators::LessThan,<)
    DEFINE_UTL_OPERATOR(Operators::LessThanEqual,<=)
    DEFINE_UTL_OPERATOR(Operators::GreaterThan,>)
    DEFINE_UTL_OPERATOR(Operators::GreaterThanEqual,>=)


    template<class Op, class LHT, class RHT>
    GCC_ALWAYS_INLINE void AssignOperatorImplementation(LHT & lh, RHT const & rh)
    {
        typedef SVOps::return_type<LHT,RHT,Op> RT_type;
        typedef typename RT_type::type RVT;
        typedef typename SVOps::primitive<RT_type::ctx::return_TYPE::TYPE>::type DT_type;
        typedef typename SVOps::Convert<RHT>::template result_type<DT_type>::type rh_type;
        return ExecuteAssignOperator<Op>(
            lh,
            static_cast<rh_type>(rh),
            SVOps::Convert<RVT>::typeinfo()
        );
    }

    #define DEFINE_UTL_ASSIGN_OPERATOR(Op,Sym) \
        template<class LHT, class RHT> GCC_ALWAYS_INLINE \
        typename SVOps::enable_if<SVOps::assign_enable<LHT,RHT,Op>,LHT&>::type \
        operator Sym(LHT & lh, RHT const & rh) \
        { \
            AssignOperatorImplementation<Op>(lh, rh); \
            return lh; \
        }

    DEFINE_UTL_ASSIGN_OPERATOR(Operators::Plus,+=)
    DEFINE_UTL_ASSIGN_OPERATOR(Operators::Minus,-=)
    DEFINE_UTL_ASSIGN_OPERATOR(Operators::Multiply,*=)
    DEFINE_UTL_ASSIGN_OPERATOR(Operators::Divide,/=)
    DEFINE_UTL_ASSIGN_OPERATOR(Operators::Modulus,%=)
    DEFINE_UTL_ASSIGN_OPERATOR(Operators::BitwiseOr,|=)
    DEFINE_UTL_ASSIGN_OPERATOR(Operators::BitwiseAnd,&=)
    DEFINE_UTL_ASSIGN_OPERATOR(Operators::BitwiseXOr,^=)
    DEFINE_UTL_ASSIGN_OPERATOR(Operators::LeftShift,<<=)
    DEFINE_UTL_ASSIGN_OPERATOR(Operators::RightShift,>>=)

    #undef DEFINE_UTL_ASSIGN_OPERATOR
    #undef DEFINE_UTL_OPERATOR
    #undef GCC_ALWAYS_INLINE
}
