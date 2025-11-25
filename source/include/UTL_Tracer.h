#pragma once
#include <cstddef>
// Make sure these are not defined as they break boost
#undef A
#undef data_t

#include <boost/version.hpp>

#if BOOST_VERSION < 104200
#error Invalid boost version - must use version 1.42 or newer
#endif

#include <boost/mpl/if.hpp>
#include <boost/mpl/or.hpp>
#include <boost/mpl/not.hpp>
#include <boost/mpl/assert.hpp>
#include <boost/mpl/identity.hpp>
#include <boost/type_traits/is_arithmetic.hpp>
#include <boost/type_traits/is_pointer.hpp>
#include <boost/type_traits/is_same.hpp>
#include <boost/utility/enable_if.hpp>
#include <boost/call_traits.hpp>

namespace UTL_Tracer
{

// The below macro defines templates to check if a class
// contains a specific member function as well as a template
// to call that member function
    #define UTL_TRACER_HAS_MEMBER(name)                             \
    template<class T> struct has_member_ ## name;                   \
    template<class RT, class CT>                                    \
    class has_member_ ## name <RT CT::*>                            \
    {                                                               \
    private:                                                        \
        template<RT CT::*> struct helper;                           \
        template<class T> static char check(helper<&T::name>*);     \
        template<class T> static char (& check(...))[2];            \
    public:                                                         \
        enum { value = (sizeof(check<CT>(0)) == sizeof(char)) };    \
        typedef CT type;                                            \
    };                                                              \
    template<class T>                                               \
    class call_member_ ## name                                      \
    {                                                               \
    private:                                                        \
        typedef has_member_ ## name<T> has_mem;                     \
        typedef typename has_mem::type type;                        \
        struct CT                                                   \
        {                                                           \
            static void call(type & obj)                            \
            {                                                       \
                obj.type::name();                                   \
            }                                                       \
            template<class AT>                                      \
            static void call(type & obj, AT & arg)                  \
            {                                                       \
                obj.type::name(arg);                                \
            }                                                       \
        };                                                          \
        struct FT                                                   \
        {                                                           \
            static void call(type &) {}                             \
            template<class AT>                                      \
            static void call(type &, AT &) {}                       \
        };                                                          \
    public:                                                         \
        static void call(type & obj)                                \
        {                                                           \
            typedef typename boost::mpl::if_c<                      \
                    has_mem::value,                                 \
                        CT, /* Call */                              \
                        FT  /* Fallback */                          \
                >::type type;                                       \
            type::call(obj);                                        \
        }                                                           \
        template<class AT>                                          \
        static void call(type & obj, AT & arg)                      \
        {                                                           \
            typedef typename boost::mpl::if_c<                      \
                    has_mem::value,                                 \
                        CT, /* Call */                              \
                        FT  /* Fallback */                          \
                >::type type;                                       \
            type::call(obj, arg);                                   \
        }                                                           \
    };
    
    // The macro has to be defined for each method name called later
    UTL_TRACER_HAS_MEMBER(EnterTop);
    UTL_TRACER_HAS_MEMBER(EnterOther);
    UTL_TRACER_HAS_MEMBER(LeaveTop);
    UTL_TRACER_HAS_MEMBER(LeaveOther);
    UTL_TRACER_HAS_MEMBER(AcceptAny);
    UTL_TRACER_HAS_MEMBER(AcceptTop);
    UTL_TRACER_HAS_MEMBER(AcceptOther);
    
    #undef UTL_TRACER_HAS_MEMBER
    
    // Always inline, even in debug
    #define UTL_TRACER_ALWAYS_INLINE() inline __attribute__((always_inline))


    // Use the 'curiously recurring template pattern' to create unique
    // parent classes without needing to use virtual's.
    // This macro creates a class of the format:
    // __COUNT_UTE, ie: __1_UTE, __2_UTE, etc
    // Which contains a single constructor as required by the tracer
    #define INTERNAL_TRACE_DEFINE_CLASS(COUNT) \
        class __ ## COUNT ## _UTE { public: template<class T> __ ## COUNT ## _UTE (T, bool) {} };

    INTERNAL_TRACE_DEFINE_CLASS(1);
    INTERNAL_TRACE_DEFINE_CLASS(2);
    INTERNAL_TRACE_DEFINE_CLASS(3);
    INTERNAL_TRACE_DEFINE_CLASS(4);
    #undef INTERNAL_TRACE_DEFINE_CLASS


    // The concise data struct to store the current context
    struct DataStruct
    {
        struct ContextStruct
        {
            const char * FILE;
            std::size_t LINE;
            const char * FUNC;
        } Context;
        bool InTracedFunc;
    };

    // Function to create a DataStruct::ContextStruct used in the Tracer constructor
    inline DataStruct::ContextStruct context(const char * FILE, std::size_t LINE, const char * FUNC)
    {
        DataStruct::ContextStruct ctx = {FILE,LINE,FUNC};
        return ctx;
    }
    // Macro to help simplify writing the tracer macros
    #define UTL_TRACER_CONTEXT() UTL_Tracer::context(__FILE__,__LINE__,__PRETTY_FUNCTION__)

    // Data class to store a singleton of the above DataStruct
    // Or any other struct so long as it has a ContextStruct type,
    // a ContextStruct element named Context, and a bool named
    // InTracedFunc
    template<class T, class Q>
    struct DataType
    {
        typedef T type;
        typedef typename type::ContextStruct context_type;
        // This method creates a singleton DataStruct
        UTL_TRACER_ALWAYS_INLINE() static
        type & data()
        {
            // initial-exec is what should be used but gcc chooses not to use it in this case
            // which breaks support with shared libraries, so we force it with an attribute:
            static  __thread type Data __attribute__((tls_model ("initial-exec") )) {};
            return Data;
        }
        // Returns the Context from the data struct
        // See DataStruct::ContextStruct for members
        UTL_TRACER_ALWAYS_INLINE() static
        context_type & context()
        {
            return data().Context;
        }
        // Returns true if inside of a traced function, false otherwise
        // Allows modification of the bool for special cases
        UTL_TRACER_ALWAYS_INLINE() static
        bool & InTracedFunc()
        {
            return data().InTracedFunc;
        }
    };

    // Unison specific data / context class
    struct UnisonData : public DataType<DataStruct,UnisonData> {};

    // Extension visible class to hold optional arguments
    template<class Type>
    struct arg
    {
        Type value;
    };

    // Internal class to hold the above + Extension information
    template<class Extension, class Type>
    struct arg_holder
    {
        arg<Type> internal_data;
    };

    // make_arg<Extension>(Data)
    // The follow implement the make_arg function for optional arguments
    // Only one version is enabled depending on the type Type

    // Type is a: Non-primitive / Non-pointer
    // Stored by: reference (const only if Type is const)
    template<class Extension, class Type> inline
    typename boost::disable_if_c<
            boost::is_arithmetic<Type>::value ||
            boost::is_pointer<Type>::value,
        arg_holder<Extension,Type&>
    >::type
    make_arg(Type & data)
    {
        arg_holder<Extension,Type&> ret = {data};
        return ret;
    }

    // Type is a: Primitive / pointer
    // Stored by: value
    template<class Extension, class Type> inline
    typename boost::enable_if_c<
            boost::is_arithmetic<Type>::value ||
            boost::is_pointer<Type>::value,
        arg_holder<Extension,Type>
    >::type
    make_arg(Type data)
    {
        arg_holder<Extension,Type> ret = {data};
        return ret;
    }

    // This struct handles checking and calling of the callback functions for the tracer
    template<class> struct Calls {};
    template<
        template<typename,typename,typename,typename,typename> class QT,
            class DT, 
            class _1,class _2,class _3,class _4>
    struct Calls< QT<DT,_1,_2,_3,_4> >
    {
        // This template is used to tell if the ArgType is from make_arg
        // The default is false
        template<class T> struct is_made_arg
        {
            typedef void Extension;
            typedef void ArgType;
            enum { value = false };
        };
        // Only handle the const & version as it's what the ArgType will be for these
        template<class ET, class AT> struct is_made_arg<const arg_holder<ET,AT> &>
        {
            typedef ET Extension;
            typedef AT ArgType;
            enum { value = true };
        };

        // This template checks make_arg'd arguments to verify that their extension
        // if one of _1, _2, _3, or _4
        template<typename T>
        struct valid_arg
        {
            // param_type returns the const & version of T
            typedef is_made_arg<typename boost::call_traits<T>::param_type> is_arg;
            typedef typename is_arg::Extension ET;

            enum
            {
                value = boost::mpl::or_<
                    boost::mpl::not_<boost::mpl::identity<is_arg> >,
                    boost::is_same<ET,_1>, boost::is_same<ET,_2>,
                    boost::is_same<ET,_3>, boost::is_same<ET,_4>
                >::type::value
            };
        };

        // Call EnterTop() on all extensions
        template<class T>
        static void EnterTop(T * obj)
        {
            call_member_EnterTop<void( _1::*)()>::call(*obj);
            call_member_EnterTop<void( _2::*)()>::call(*obj);
            call_member_EnterTop<void( _3::*)()>::call(*obj);
            call_member_EnterTop<void( _4::*)()>::call(*obj);
        }
        // Call LeaveTop() on all extensions
        template<class T>
        static void LeaveTop(T * obj)
        {
            call_member_LeaveTop<void( _1::*)()>::call(*obj);
            call_member_LeaveTop<void( _2::*)()>::call(*obj);
            call_member_LeaveTop<void( _3::*)()>::call(*obj);
            call_member_LeaveTop<void( _4::*)()>::call(*obj);
        }
        // Call EnterOther() on all extensions
        template<class T>
        static void EnterOther(T * obj)
        {
            call_member_EnterOther<void( _1::*)()>::call(*obj);
            call_member_EnterOther<void( _2::*)()>::call(*obj);
            call_member_EnterOther<void( _3::*)()>::call(*obj);
            call_member_EnterOther<void( _4::*)()>::call(*obj);
        }
        // Call LeaveOther() on all extensions
        template<class T>
        static void LeaveOther(T * obj)
        {
            call_member_LeaveOther<void( _1::*)()>::call(*obj);
            call_member_LeaveOther<void( _2::*)()>::call(*obj);
            call_member_LeaveOther<void( _3::*)()>::call(*obj);
            call_member_LeaveOther<void( _4::*)()>::call(*obj);
        }

        // Below is the optional argument code
        // If make_arg was used, send the argument to the proper extension
        // Otherwise, send the argument to every extension

        // For arguments made with make_arg, the data is stored in a temporary
        // arg_holder class which keeps track of the extension
        // The data (an arg<ArgType> struct) is pulled from this holder and passed
        // to the specific extension

        // AcceptAny is called after both AcceptTop or AcceptOther
        template<class T, class ArgType1> static
        typename boost::enable_if< is_made_arg<ArgType1>, void>::type
        AcceptAny(T * obj, ArgType1 arg1)
        {
            typedef typename is_made_arg<ArgType1>::Extension ET;
            typedef typename is_made_arg<ArgType1>::ArgType AT;

            call_member_AcceptAny<void( ET::*)(const arg<AT> &)>::call(*obj,arg1.internal_data);
        }

        template<class T, class ArgType1> static
        typename boost::disable_if< is_made_arg<ArgType1>, void>::type
        AcceptAny(T * obj, ArgType1 arg1)
        {
            call_member_AcceptAny<void( _1::*)(ArgType1)>::call(*obj,arg1);
            call_member_AcceptAny<void( _2::*)(ArgType1)>::call(*obj,arg1);
            call_member_AcceptAny<void( _3::*)(ArgType1)>::call(*obj,arg1);
            call_member_AcceptAny<void( _4::*)(ArgType1)>::call(*obj,arg1);
        }

        // AcceptTop is called only for the top-most traced function
        template<class T, class ArgType1> static
        typename boost::enable_if< is_made_arg<ArgType1>, void>::type
        AcceptTop(T * obj, ArgType1 arg1)
        {
            typedef typename is_made_arg<ArgType1>::Extension ET;
            typedef typename is_made_arg<ArgType1>::ArgType AT;
            call_member_AcceptTop<void( ET::*)(const arg<AT> &)>::call(*obj,arg1.internal_data);
        }

        template<class T, class ArgType1> static
        typename boost::disable_if< is_made_arg<ArgType1>, void>::type
        AcceptTop(T * obj, ArgType1 arg1)
        {
            call_member_AcceptTop<void( _1::*)(ArgType1)>::call(*obj,arg1);
            call_member_AcceptTop<void( _2::*)(ArgType1)>::call(*obj,arg1);
            call_member_AcceptTop<void( _3::*)(ArgType1)>::call(*obj,arg1);
            call_member_AcceptTop<void( _4::*)(ArgType1)>::call(*obj,arg1);
        }

        // AcceptOther is called when not in the top-most traced function
        template<class T, class ArgType1> static
        typename boost::enable_if< is_made_arg<ArgType1>, void>::type
        AcceptOther(T * obj, ArgType1 arg1)
        {
            typedef typename is_made_arg<ArgType1>::Extension ET;
            typedef typename is_made_arg<ArgType1>::ArgType AT;
            call_member_AcceptOther<void( ET::*)(const arg<AT> &)>::call(*obj,arg1.internal_data);
        }

        template<class T, class ArgType1> static
        typename boost::disable_if< is_made_arg<ArgType1>, void>::type
        AcceptOther(T * obj, ArgType1 arg1)
        {
            call_member_AcceptOther<void( _1::*)(ArgType1)>::call(*obj,arg1);
            call_member_AcceptOther<void( _2::*)(ArgType1)>::call(*obj,arg1);
            call_member_AcceptOther<void( _3::*)(ArgType1)>::call(*obj,arg1);
            call_member_AcceptOther<void( _4::*)(ArgType1)>::call(*obj,arg1);
        }
    };

    // Allow up to 4 extensions
    template<
            typename DataClass = UnisonData,
            typename _1 = __1_UTE, typename _2 = __2_UTE,
            typename _3 = __3_UTE, typename _4 = __4_UTE
        >
    class Tracer : public _1, public _2, public _3, public _4
    {
    public:
        typedef Calls<Tracer> Call;

        // Macro to construct the extensions, ... is used to simplify it
        #define CONSTRUCT_EXTENSIONS(...) _1(__VA_ARGS__),_2(__VA_ARGS__),_3(__VA_ARGS__),_4(__VA_ARGS__)

        UTL_TRACER_ALWAYS_INLINE()
        Tracer(const typename DataClass::context_type & ctx)
            : CONSTRUCT_EXTENSIONS(ctx, !DataClass::data().InTracedFunc)  // Construct the extensions
            , Backup(DataClass::data())                                   // Copy the current full context
        {
            EnterFunc<NullType>(ctx,NullType());
        }

        // This constructor takes one optional argument
        // To make an argument go to a specific extension, use make_arg<Extension>(argument)
        template<class ArgType1> UTL_TRACER_ALWAYS_INLINE()
        Tracer(const typename DataClass::context_type & ctx, const ArgType1 & arg)
            : CONSTRUCT_EXTENSIONS(ctx, !DataClass::data().InTracedFunc)
            , Backup(DataClass::data())
        {
            // This assert will prevent make_arg arguments with extensions that are not part of this object
            // The purpose of this assert is to display only one error instead of screenfulls of errors
            BOOST_MPL_ASSERT_MSG((Call::template valid_arg<ArgType1>::value), ___ERROR_INVALID_EXTENSION_FOR_MAKE_ARG___, (ArgType1) );
            typedef typename boost::call_traits<ArgType1>::param_type type;
            EnterFunc<type>(ctx, arg);
        }

        #undef CONSTRUCT_EXTENSIONS

        UTL_TRACER_ALWAYS_INLINE() ~Tracer()
        {
            LeaveFunc();
        }
    protected:
        typename DataClass::type Backup;
        struct NullType {};
        // Disable default/copy construction and assignment
        Tracer();
        Tracer(const Tracer &);
        Tracer & operator= (const Tracer &);

        // Otherwise, however, this EnterFunc is enabled and properly calls the callbacks
        // on the extensions
        template<class ArgType1> UTL_TRACER_ALWAYS_INLINE()
        void EnterFunc(const typename DataClass::context_type & ctx, ArgType1 arg1)
        {
            // Only do Accept* calls if the ArgType1 is not NullType
            typedef typename boost::is_same<ArgType1,NullType> is_null;

            // If this is the first traced function
            if (Backup.InTracedFunc == false)
            {
                // Change the global data to reflect that
                // we are now inside of traced code
                DataClass::data().InTracedFunc = true;
                // Store the context into the global data
                DataClass::data().Context = ctx;
                Call::EnterTop(this);
                if (is_null::value == false)
                    Call::template AcceptTop<Tracer,ArgType1>(this,arg1);
            }
            else
            {
                Call::EnterOther(this);
                if (is_null::value == false)
                    Call::template AcceptOther<Tracer,ArgType1>(this,arg1);
            }
            if (is_null::value == false)
                Call::template AcceptAny<Tracer,ArgType1>(this,arg1);
        }
        UTL_TRACER_ALWAYS_INLINE()
        void LeaveFunc()
        {
            // If our backup was for an untraced function
            if (Backup.InTracedFunc == false)
            {
                // Restore the backup to the global data
                Call::LeaveTop(this);
                DataClass::data() = Backup;
            }
            else
                Call::LeaveOther(this);
        }
    };
}

