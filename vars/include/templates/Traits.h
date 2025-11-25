#pragma once

#include <UnisonVars.h>

// These can be defined by some older header files and breaks boost
#ifdef data_t
#undef data_t
#endif

#ifdef A
#undef A
#endif

#ifdef V
#undef V
#endif

#include <boost/type_traits.hpp>
#include <boost/static_assert.hpp>
#include <boost/mpl/if.hpp>
#include <boost/mpl/not.hpp>
#include <boost/mpl/and.hpp>

// Forward Declarations

class utl_BasicVar;
template<UTL::SV_TYPE> class utl_BasicS;
template<UTL::SV_TYPE> class utl_BasicM;
template<UTL::SV_TYPE> class utl_BasicS1D;
template<UTL::SV_TYPE> class utl_BasicM1D;
template<UTL::SV_TYPE> class utl_BasicS2D;
template<UTL::SV_TYPE> class utl_BasicM2D;
template<UTL::SV_TYPE> class utl_BasicS3D;
template<UTL::SV_TYPE> class utl_BasicM3D;
template<UTL::SV_TYPE> class utl_BasicSL;
template<UTL::SV_TYPE> class utl_BasicML;

template<class, UTL::SV_TYPE> class utl_Basic1DRIter;
template<class, UTL::SV_TYPE> class utl_Basic1DRWIter;
template<class, UTL::SV_TYPE> class utl_Basic2DRIter;
template<class, UTL::SV_TYPE> class utl_Basic2DRWIter;
template<class, UTL::SV_TYPE> class utl_Basic3DRIter;
template<class, UTL::SV_TYPE> class utl_Basic3DRWIter;
template<UTL::SV_TYPE> class utl_BasicLIter;

template<class, UTL::SV_TYPE, UTL::SV_CONFIG> class utl_BasicArrayOf;

template<class, UTL::SV_TYPE, UTL::SV_CONFIG> class utl_BasicArrayOfRIter;
template<class, UTL::SV_TYPE, UTL::SV_CONFIG> class utl_BasicArrayOfRWIter;

class utl_PinML;


namespace sv_traits
{
    template<UTL::SV_TYPE TYPE> struct primitive    { typedef void type; };
    template<> struct primitive<UTL::SV_INT>        { typedef int type; };
    template<> struct primitive<UTL::SV_UINT>       { typedef unsigned type; };
    template<> struct primitive<UTL::SV_FLOAT>      { typedef double type; };
    template<> struct primitive<UTL::SV_ENUM>       { typedef int type; };

    template<UTL::SV_TYPE _TYPE, UTL::SV_CONFIG _CFG>
    struct constants
    {
        static const UTL::SV_TYPE   TYPE    = _TYPE;
        static const UTL::SV_CONFIG CFG     = _CFG;
    };

    template<UTL::SV_TYPE _TYPE, UTL::SV_CONFIG _CFG>
    struct types : public constants<_TYPE,_CFG>
    {
        typedef int     data_type;

        typedef void    external_type;
        typedef void    internal_type;
        typedef void    reference_type;

        typedef void    r_external_iter;
        typedef void    r_internal_iter;
        typedef void    rw_internal_iter;
        typedef void    rw_external_iter;

        enum {
            valid_data_type         = false,
            valid_external_type     = false,
            valid_internal_type     = false,
            valid_reference_type    = false,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef void    external_type;
            typedef void    internal_type;
    
            typedef void    r_external_iter;
            typedef void    r_internal_iter;
            typedef void    rw_internal_iter;
            typedef void    rw_external_iter;

            enum {
                valid_external_type     = false,
                valid_internal_type     = false,
                valid_r_external_iter   = false,
                valid_r_internal_iter   = false,
                valid_rw_internal_iter  = false,
                valid_rw_external_iter  = false
            };
        };
    };

    template<class T>
    struct external_types : public constants<UTL::SV_MAX_TYPE,UTL::SV_MAX_CONFIG>
    {
        enum {
            is_valid        = false,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * Special case for MagicVar                             *
    ********************************************************/

    template<>
    struct external_types<UTL::MagicVar> : public constants<UTL::SV_MAX_TYPE,UTL::SV_MAX_CONFIG>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * Special case for BasicVar                             *
    ********************************************************/

    template<>
    struct types<UTL::SV_TYPE_NONE, UTL::SV_CONFIG_NONE> : public constants<UTL::SV_TYPE_NONE, UTL::SV_CONFIG_NONE>
    {
        typedef void*               data_type;

        typedef UTL::BasicVar       external_type;
        typedef utl_BasicVar        internal_type;
        typedef void                reference_type;

        typedef void*               r_external_iter;
        typedef void*               r_internal_iter;
        typedef void*               rw_internal_iter;
        typedef void*               rw_external_iter;

        enum {
            valid_data_type         = false,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = false,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicVar                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef UTL::RArrayOfBasicVarIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicVarIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicVar> : public constants<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicVar> : public constants<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicVarIter> : public constants<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicVarIter> : public constants<UTL::SV_TYPE_NONE,UTL::SV_CONFIG_NONE>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_ARRAY_M1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_ARRAY_M1D> : public constants<UTL::SV_ENUM, UTL::SV_ARRAY_M1D>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumM1D   external_type;
        typedef utl_BasicM1D<TYPE>  internal_type;
        typedef UTL::BasicEnumM1DRef reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumM1D                external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumM1DIter           r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumM1DIter          rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumM1D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumM1DRef> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumM1D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumM1DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumM1DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_SCALAR_M  *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_SCALAR_M> : public constants<UTL::SV_ENUM, UTL::SV_SCALAR_M>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumM     external_type;
        typedef utl_BasicM<TYPE>    internal_type;
        typedef UTL::BasicEnumMRef  reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumM                  external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumMIter             r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumMIter            rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumM> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumMRef> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumM> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumMIter> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumMIter> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_ARRAY_M2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_ARRAY_M2D> : public constants<UTL::SV_ENUM, UTL::SV_ARRAY_M2D>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumM2D   external_type;
        typedef utl_BasicM2D<TYPE>  internal_type;
        typedef UTL::BasicEnumM2DRef reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumM2D                external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumM2DIter           r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumM2DIter          rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumM2D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumM2DRef> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumM2D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumM2DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumM2DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_ARRAY_S3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_ARRAY_S3D> : public constants<UTL::SV_ENUM, UTL::SV_ARRAY_S3D>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumS3D   external_type;
        typedef utl_BasicS3D<TYPE>  internal_type;
        typedef UTL::BasicEnumS3DRef reference_type;

        typedef UTL::RBasicEnumS3DIter r_external_iter;
        typedef utl_Basic3DRIter<int,TYPE> r_internal_iter;
        typedef utl_Basic3DRWIter<int,TYPE> rw_internal_iter;
        typedef UTL::RWBasicEnumS3DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumS3D                external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumS3DIter           r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumS3DIter          rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumS3D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RBasicEnumS3DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWBasicEnumS3DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumS3DRef> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumS3D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumS3DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumS3DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_ARRAY_M3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_ARRAY_M3D> : public constants<UTL::SV_ENUM, UTL::SV_ARRAY_M3D>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumM3D   external_type;
        typedef utl_BasicM3D<TYPE>  internal_type;
        typedef UTL::BasicEnumM3DRef reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumM3D                external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumM3DIter           r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumM3DIter          rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumM3D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumM3DRef> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumM3D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumM3DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumM3DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_LIST_M    *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_LIST_M> : public constants<UTL::SV_ENUM, UTL::SV_LIST_M>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumML    external_type;
        typedef utl_BasicML<TYPE>   internal_type;
        typedef UTL::BasicEnumMLRef reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumML                 external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumMLIter            r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumMLIter           rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumML> : public constants<UTL::SV_ENUM,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumMLRef> : public constants<UTL::SV_ENUM,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumML> : public constants<UTL::SV_ENUM,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumMLIter> : public constants<UTL::SV_ENUM,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumMLIter> : public constants<UTL::SV_ENUM,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_LIST_S    *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_LIST_S> : public constants<UTL::SV_ENUM, UTL::SV_LIST_S>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumSL    external_type;
        typedef utl_BasicSL<TYPE>   internal_type;
        typedef UTL::BasicEnumSLRef reference_type;

        typedef UTL::BasicEnumSLIter r_external_iter;
        typedef utl_BasicLIter<TYPE> r_internal_iter;
        typedef utl_BasicLIter<TYPE> rw_internal_iter;
        typedef UTL::BasicEnumSLIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumSL                 external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumSLIter            r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumSLIter           rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumSL> : public constants<UTL::SV_ENUM,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumSLIter> : public constants<UTL::SV_ENUM,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumSLRef> : public constants<UTL::SV_ENUM,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumSL> : public constants<UTL::SV_ENUM,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumSLIter> : public constants<UTL::SV_ENUM,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumSLIter> : public constants<UTL::SV_ENUM,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_ARRAY_S1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_ARRAY_S1D> : public constants<UTL::SV_ENUM, UTL::SV_ARRAY_S1D>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumS1D   external_type;
        typedef utl_BasicS1D<TYPE>  internal_type;
        typedef UTL::BasicEnumS1DRef reference_type;

        typedef UTL::RBasicEnumS1DIter r_external_iter;
        typedef utl_Basic1DRIter<int,TYPE> r_internal_iter;
        typedef utl_Basic1DRWIter<int,TYPE> rw_internal_iter;
        typedef UTL::RWBasicEnumS1DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumS1D                external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumS1DIter           r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumS1DIter          rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumS1D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RBasicEnumS1DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWBasicEnumS1DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumS1DRef> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumS1D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumS1DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumS1DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_SCALAR_S  *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_SCALAR_S> : public constants<UTL::SV_ENUM, UTL::SV_SCALAR_S>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumS     external_type;
        typedef utl_BasicS<TYPE>    internal_type;
        typedef UTL::BasicEnumSRef  reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumS                  external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumSIter             r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumSIter            rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumS> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumSRef> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumS> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumSIter> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumSIter> : public constants<UTL::SV_ENUM,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_ENUM    SV_CONFIG: UTL::SV_ARRAY_S2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_ENUM, UTL::SV_ARRAY_S2D> : public constants<UTL::SV_ENUM, UTL::SV_ARRAY_S2D>
    {
        typedef int                 data_type;

        typedef UTL::BasicEnumS2D   external_type;
        typedef utl_BasicS2D<TYPE>  internal_type;
        typedef UTL::BasicEnumS2DRef reference_type;

        typedef UTL::RBasicEnumS2DIter r_external_iter;
        typedef utl_Basic2DRIter<int,TYPE> r_internal_iter;
        typedef utl_Basic2DRWIter<int,TYPE> rw_internal_iter;
        typedef UTL::RWBasicEnumS2DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBasicEnumS2D                external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBasicEnumS2DIter           r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBasicEnumS2DIter          rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BasicEnumS2D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RBasicEnumS2DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWBasicEnumS2DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BasicEnumS2DRef> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBasicEnumS2D> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBasicEnumS2DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBasicEnumS2DIter> : public constants<UTL::SV_ENUM,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_ARRAY_M1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_ARRAY_M1D> : public constants<UTL::SV_FLOAT, UTL::SV_ARRAY_M1D>
    {
        typedef double              data_type;

        typedef UTL::FloatM1D       external_type;
        typedef utl_BasicM1D<TYPE>  internal_type;
        typedef UTL::FloatM1DRef    reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatM1D                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatM1DIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatM1DIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatM1D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatM1DRef> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatM1D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatM1DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatM1DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_SCALAR_M  *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_SCALAR_M> : public constants<UTL::SV_FLOAT, UTL::SV_SCALAR_M>
    {
        typedef double              data_type;

        typedef UTL::FloatM         external_type;
        typedef utl_BasicM<TYPE>    internal_type;
        typedef UTL::FloatMRef      reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatM                      external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatMIter                 r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatMIter                rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatM> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatMRef> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatM> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatMIter> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatMIter> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_ARRAY_M2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_ARRAY_M2D> : public constants<UTL::SV_FLOAT, UTL::SV_ARRAY_M2D>
    {
        typedef double              data_type;

        typedef UTL::FloatM2D       external_type;
        typedef utl_BasicM2D<TYPE>  internal_type;
        typedef UTL::FloatM2DRef    reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatM2D                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatM2DIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatM2DIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatM2D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatM2DRef> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatM2D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatM2DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatM2DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_ARRAY_S3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_ARRAY_S3D> : public constants<UTL::SV_FLOAT, UTL::SV_ARRAY_S3D>
    {
        typedef double              data_type;

        typedef UTL::FloatS3D       external_type;
        typedef utl_BasicS3D<TYPE>  internal_type;
        typedef UTL::FloatS3DRef    reference_type;

        typedef UTL::RFloatS3DIter  r_external_iter;
        typedef utl_Basic3DRIter<double,TYPE> r_internal_iter;
        typedef utl_Basic3DRWIter<double,TYPE> rw_internal_iter;
        typedef UTL::RWFloatS3DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatS3D                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatS3DIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatS3DIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatS3D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RFloatS3DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWFloatS3DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatS3DRef> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatS3D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatS3DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatS3DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_ARRAY_M3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_ARRAY_M3D> : public constants<UTL::SV_FLOAT, UTL::SV_ARRAY_M3D>
    {
        typedef double              data_type;

        typedef UTL::FloatM3D       external_type;
        typedef utl_BasicM3D<TYPE>  internal_type;
        typedef UTL::FloatM3DRef    reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatM3D                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatM3DIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatM3DIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatM3D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatM3DRef> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatM3D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatM3DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatM3DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_LIST_M    *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_LIST_M> : public constants<UTL::SV_FLOAT, UTL::SV_LIST_M>
    {
        typedef double              data_type;

        typedef UTL::FloatML        external_type;
        typedef utl_BasicML<TYPE>   internal_type;
        typedef UTL::FloatMLRef     reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatML                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatMLIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatMLIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatML> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatMLRef> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatML> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatMLIter> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatMLIter> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_LIST_S    *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_LIST_S> : public constants<UTL::SV_FLOAT, UTL::SV_LIST_S>
    {
        typedef double              data_type;

        typedef UTL::FloatSL        external_type;
        typedef utl_BasicSL<TYPE>   internal_type;
        typedef UTL::FloatSLRef     reference_type;

        typedef UTL::FloatSLIter    r_external_iter;
        typedef utl_BasicLIter<TYPE> r_internal_iter;
        typedef utl_BasicLIter<TYPE> rw_internal_iter;
        typedef UTL::FloatSLIter    rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatSL                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatSLIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatSLIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatSL> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatSLIter> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatSLRef> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatSL> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatSLIter> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatSLIter> : public constants<UTL::SV_FLOAT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_ARRAY_S1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_ARRAY_S1D> : public constants<UTL::SV_FLOAT, UTL::SV_ARRAY_S1D>
    {
        typedef double              data_type;

        typedef UTL::FloatS1D       external_type;
        typedef utl_BasicS1D<TYPE>  internal_type;
        typedef UTL::FloatS1DRef    reference_type;

        typedef UTL::RFloatS1DIter  r_external_iter;
        typedef utl_Basic1DRIter<double,TYPE> r_internal_iter;
        typedef utl_Basic1DRWIter<double,TYPE> rw_internal_iter;
        typedef UTL::RWFloatS1DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatS1D                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatS1DIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatS1DIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatS1D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RFloatS1DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWFloatS1DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatS1DRef> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatS1D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatS1DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatS1DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_SCALAR_S  *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_SCALAR_S> : public constants<UTL::SV_FLOAT, UTL::SV_SCALAR_S>
    {
        typedef double              data_type;

        typedef UTL::FloatS         external_type;
        typedef utl_BasicS<TYPE>    internal_type;
        typedef UTL::FloatSRef      reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatS                      external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatSIter                 r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatSIter                rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatS> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatSRef> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatS> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatSIter> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatSIter> : public constants<UTL::SV_FLOAT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_FLOAT   SV_CONFIG: UTL::SV_ARRAY_S2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_FLOAT, UTL::SV_ARRAY_S2D> : public constants<UTL::SV_FLOAT, UTL::SV_ARRAY_S2D>
    {
        typedef double              data_type;

        typedef UTL::FloatS2D       external_type;
        typedef utl_BasicS2D<TYPE>  internal_type;
        typedef UTL::FloatS2DRef    reference_type;

        typedef UTL::RFloatS2DIter  r_external_iter;
        typedef utl_Basic2DRIter<double,TYPE> r_internal_iter;
        typedef utl_Basic2DRWIter<double,TYPE> rw_internal_iter;
        typedef UTL::RWFloatS2DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfFloatS2D                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfFloatS2DIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfFloatS2DIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::FloatS2D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RFloatS2DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWFloatS2DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::FloatS2DRef> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfFloatS2D> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfFloatS2DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfFloatS2DIter> : public constants<UTL::SV_FLOAT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_BOOL    SV_CONFIG: UTL::SV_ARRAY_M1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_BOOL, UTL::SV_ARRAY_M1D> : public constants<UTL::SV_BOOL, UTL::SV_ARRAY_M1D>
    {
        typedef bool                data_type;

        typedef UTL::BoolM1D        external_type;
        typedef utl_BasicM1D<TYPE>  internal_type;
        typedef UTL::BoolM1DRef     reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBoolM1D                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBoolM1DIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBoolM1DIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BoolM1D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BoolM1DRef> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBoolM1D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBoolM1DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBoolM1DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_BOOL    SV_CONFIG: UTL::SV_SCALAR_M  *
    ********************************************************/

    template<>
    struct types<UTL::SV_BOOL, UTL::SV_SCALAR_M> : public constants<UTL::SV_BOOL, UTL::SV_SCALAR_M>
    {
        typedef bool                data_type;

        typedef UTL::BoolM          external_type;
        typedef utl_BasicM<TYPE>    internal_type;
        typedef UTL::BoolMRef       reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBoolM                       external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBoolMIter                  r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBoolMIter                 rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BoolM> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BoolMRef> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBoolM> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBoolMIter> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBoolMIter> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_BOOL    SV_CONFIG: UTL::SV_ARRAY_M2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_BOOL, UTL::SV_ARRAY_M2D> : public constants<UTL::SV_BOOL, UTL::SV_ARRAY_M2D>
    {
        typedef bool                data_type;

        typedef UTL::BoolM2D        external_type;
        typedef utl_BasicM2D<TYPE>  internal_type;
        typedef UTL::BoolM2DRef     reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBoolM2D                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBoolM2DIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBoolM2DIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BoolM2D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BoolM2DRef> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBoolM2D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBoolM2DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBoolM2DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_BOOL    SV_CONFIG: UTL::SV_ARRAY_S3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_BOOL, UTL::SV_ARRAY_S3D> : public constants<UTL::SV_BOOL, UTL::SV_ARRAY_S3D>
    {
        typedef bool                data_type;

        typedef UTL::BoolS3D        external_type;
        typedef utl_BasicS3D<TYPE>  internal_type;
        typedef UTL::BoolS3DRef     reference_type;

        typedef UTL::RBoolS3DIter   r_external_iter;
        typedef utl_Basic3DRIter<bool,TYPE> r_internal_iter;
        typedef utl_Basic3DRWIter<bool,TYPE> rw_internal_iter;
        typedef UTL::RWBoolS3DIter  rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBoolS3D                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBoolS3DIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBoolS3DIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BoolS3D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RBoolS3DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWBoolS3DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BoolS3DRef> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBoolS3D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBoolS3DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBoolS3DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_BOOL    SV_CONFIG: UTL::SV_ARRAY_M3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_BOOL, UTL::SV_ARRAY_M3D> : public constants<UTL::SV_BOOL, UTL::SV_ARRAY_M3D>
    {
        typedef bool                data_type;

        typedef UTL::BoolM3D        external_type;
        typedef utl_BasicM3D<TYPE>  internal_type;
        typedef UTL::BoolM3DRef     reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBoolM3D                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBoolM3DIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBoolM3DIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BoolM3D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BoolM3DRef> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBoolM3D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBoolM3DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBoolM3DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_BOOL    SV_CONFIG: UTL::SV_ARRAY_S1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_BOOL, UTL::SV_ARRAY_S1D> : public constants<UTL::SV_BOOL, UTL::SV_ARRAY_S1D>
    {
        typedef bool                data_type;

        typedef UTL::BoolS1D        external_type;
        typedef utl_BasicS1D<TYPE>  internal_type;
        typedef UTL::BoolS1DRef     reference_type;

        typedef UTL::RBoolS1DIter   r_external_iter;
        typedef utl_Basic1DRIter<bool,TYPE> r_internal_iter;
        typedef utl_Basic1DRWIter<bool,TYPE> rw_internal_iter;
        typedef UTL::RWBoolS1DIter  rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBoolS1D                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBoolS1DIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBoolS1DIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BoolS1D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RBoolS1DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWBoolS1DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BoolS1DRef> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBoolS1D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBoolS1DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBoolS1DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_BOOL    SV_CONFIG: UTL::SV_SCALAR_S  *
    ********************************************************/

    template<>
    struct types<UTL::SV_BOOL, UTL::SV_SCALAR_S> : public constants<UTL::SV_BOOL, UTL::SV_SCALAR_S>
    {
        typedef bool                data_type;

        typedef UTL::BoolS          external_type;
        typedef utl_BasicS<TYPE>    internal_type;
        typedef UTL::BoolSRef       reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBoolS                       external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBoolSIter                  r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBoolSIter                 rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BoolS> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BoolSRef> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBoolS> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBoolSIter> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBoolSIter> : public constants<UTL::SV_BOOL,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_BOOL    SV_CONFIG: UTL::SV_ARRAY_S2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_BOOL, UTL::SV_ARRAY_S2D> : public constants<UTL::SV_BOOL, UTL::SV_ARRAY_S2D>
    {
        typedef bool                data_type;

        typedef UTL::BoolS2D        external_type;
        typedef utl_BasicS2D<TYPE>  internal_type;
        typedef UTL::BoolS2DRef     reference_type;

        typedef UTL::RBoolS2DIter   r_external_iter;
        typedef utl_Basic2DRIter<bool,TYPE> r_internal_iter;
        typedef utl_Basic2DRWIter<bool,TYPE> rw_internal_iter;
        typedef UTL::RWBoolS2DIter  rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfBoolS2D                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfBoolS2DIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfBoolS2DIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::BoolS2D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RBoolS2DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWBoolS2DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::BoolS2DRef> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfBoolS2D> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfBoolS2DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfBoolS2DIter> : public constants<UTL::SV_BOOL,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_ARRAY_M1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_ARRAY_M1D> : public constants<UTL::SV_INT, UTL::SV_ARRAY_M1D>
    {
        typedef int                 data_type;

        typedef UTL::IntM1D         external_type;
        typedef utl_BasicM1D<TYPE>  internal_type;
        typedef UTL::IntM1DRef      reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntM1D                      external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntM1DIter                 r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntM1DIter                rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntM1D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntM1DRef> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntM1D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntM1DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntM1DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_SCALAR_M  *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_SCALAR_M> : public constants<UTL::SV_INT, UTL::SV_SCALAR_M>
    {
        typedef int                 data_type;

        typedef UTL::IntM           external_type;
        typedef utl_BasicM<TYPE>    internal_type;
        typedef UTL::IntMRef        reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntM                        external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntMIter                   r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntMIter                  rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntM> : public constants<UTL::SV_INT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntMRef> : public constants<UTL::SV_INT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntM> : public constants<UTL::SV_INT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntMIter> : public constants<UTL::SV_INT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntMIter> : public constants<UTL::SV_INT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_ARRAY_M2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_ARRAY_M2D> : public constants<UTL::SV_INT, UTL::SV_ARRAY_M2D>
    {
        typedef int                 data_type;

        typedef UTL::IntM2D         external_type;
        typedef utl_BasicM2D<TYPE>  internal_type;
        typedef UTL::IntM2DRef      reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntM2D                      external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntM2DIter                 r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntM2DIter                rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntM2D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntM2DRef> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntM2D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntM2DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntM2DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_ARRAY_S3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_ARRAY_S3D> : public constants<UTL::SV_INT, UTL::SV_ARRAY_S3D>
    {
        typedef int                 data_type;

        typedef UTL::IntS3D         external_type;
        typedef utl_BasicS3D<TYPE>  internal_type;
        typedef UTL::IntS3DRef      reference_type;

        typedef UTL::RIntS3DIter    r_external_iter;
        typedef utl_Basic3DRIter<int,TYPE> r_internal_iter;
        typedef utl_Basic3DRWIter<int,TYPE> rw_internal_iter;
        typedef UTL::RWIntS3DIter   rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntS3D                      external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntS3DIter                 r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntS3DIter                rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntS3D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RIntS3DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWIntS3DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntS3DRef> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntS3D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntS3DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntS3DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_ARRAY_M3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_ARRAY_M3D> : public constants<UTL::SV_INT, UTL::SV_ARRAY_M3D>
    {
        typedef int                 data_type;

        typedef UTL::IntM3D         external_type;
        typedef utl_BasicM3D<TYPE>  internal_type;
        typedef UTL::IntM3DRef      reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntM3D                      external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntM3DIter                 r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntM3DIter                rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntM3D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntM3DRef> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntM3D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntM3DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntM3DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_LIST_M    *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_LIST_M> : public constants<UTL::SV_INT, UTL::SV_LIST_M>
    {
        typedef int                 data_type;

        typedef UTL::IntML          external_type;
        typedef utl_BasicML<TYPE>   internal_type;
        typedef UTL::IntMLRef       reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntML                       external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntMLIter                  r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntMLIter                 rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntML> : public constants<UTL::SV_INT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntMLRef> : public constants<UTL::SV_INT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntML> : public constants<UTL::SV_INT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntMLIter> : public constants<UTL::SV_INT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntMLIter> : public constants<UTL::SV_INT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_LIST_S    *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_LIST_S> : public constants<UTL::SV_INT, UTL::SV_LIST_S>
    {
        typedef int                 data_type;

        typedef UTL::IntSL          external_type;
        typedef utl_BasicSL<TYPE>   internal_type;
        typedef UTL::IntSLRef       reference_type;

        typedef UTL::IntSLIter      r_external_iter;
        typedef utl_BasicLIter<TYPE> r_internal_iter;
        typedef utl_BasicLIter<TYPE> rw_internal_iter;
        typedef UTL::IntSLIter      rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntSL                       external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntSLIter                  r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntSLIter                 rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntSL> : public constants<UTL::SV_INT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntSLIter> : public constants<UTL::SV_INT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntSLRef> : public constants<UTL::SV_INT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntSL> : public constants<UTL::SV_INT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntSLIter> : public constants<UTL::SV_INT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntSLIter> : public constants<UTL::SV_INT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_ARRAY_S1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_ARRAY_S1D> : public constants<UTL::SV_INT, UTL::SV_ARRAY_S1D>
    {
        typedef int                 data_type;

        typedef UTL::IntS1D         external_type;
        typedef utl_BasicS1D<TYPE>  internal_type;
        typedef UTL::IntS1DRef      reference_type;

        typedef UTL::RIntS1DIter    r_external_iter;
        typedef utl_Basic1DRIter<int,TYPE> r_internal_iter;
        typedef utl_Basic1DRWIter<int,TYPE> rw_internal_iter;
        typedef UTL::RWIntS1DIter   rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntS1D                      external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntS1DIter                 r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntS1DIter                rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntS1D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RIntS1DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWIntS1DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntS1DRef> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntS1D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntS1DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntS1DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_SCALAR_S  *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_SCALAR_S> : public constants<UTL::SV_INT, UTL::SV_SCALAR_S>
    {
        typedef int                 data_type;

        typedef UTL::IntS           external_type;
        typedef utl_BasicS<TYPE>    internal_type;
        typedef UTL::IntSRef        reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntS                        external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntSIter                   r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntSIter                  rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntS> : public constants<UTL::SV_INT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntSRef> : public constants<UTL::SV_INT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntS> : public constants<UTL::SV_INT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntSIter> : public constants<UTL::SV_INT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntSIter> : public constants<UTL::SV_INT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_INT     SV_CONFIG: UTL::SV_ARRAY_S2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_INT, UTL::SV_ARRAY_S2D> : public constants<UTL::SV_INT, UTL::SV_ARRAY_S2D>
    {
        typedef int                 data_type;

        typedef UTL::IntS2D         external_type;
        typedef utl_BasicS2D<TYPE>  internal_type;
        typedef UTL::IntS2DRef      reference_type;

        typedef UTL::RIntS2DIter    r_external_iter;
        typedef utl_Basic2DRIter<int,TYPE> r_internal_iter;
        typedef utl_Basic2DRWIter<int,TYPE> rw_internal_iter;
        typedef UTL::RWIntS2DIter   rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfIntS2D                      external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfIntS2DIter                 r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfIntS2DIter                rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::IntS2D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RIntS2DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWIntS2DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::IntS2DRef> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfIntS2D> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfIntS2DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfIntS2DIter> : public constants<UTL::SV_INT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_ARRAY_M1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_ARRAY_M1D> : public constants<UTL::SV_UINT, UTL::SV_ARRAY_M1D>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedM1D    external_type;
        typedef utl_BasicM1D<TYPE>  internal_type;
        typedef UTL::UnsignedM1DRef reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedM1D                 external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedM1DIter            r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedM1DIter           rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedM1D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedM1DRef> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedM1D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedM1DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedM1DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_SCALAR_M  *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_SCALAR_M> : public constants<UTL::SV_UINT, UTL::SV_SCALAR_M>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedM      external_type;
        typedef utl_BasicM<TYPE>    internal_type;
        typedef UTL::UnsignedMRef   reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedM                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedMIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedMIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedM> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedMRef> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedM> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedMIter> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedMIter> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_ARRAY_M2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_ARRAY_M2D> : public constants<UTL::SV_UINT, UTL::SV_ARRAY_M2D>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedM2D    external_type;
        typedef utl_BasicM2D<TYPE>  internal_type;
        typedef UTL::UnsignedM2DRef reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedM2D                 external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedM2DIter            r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedM2DIter           rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedM2D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedM2DRef> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedM2D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedM2DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedM2DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_ARRAY_S3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_ARRAY_S3D> : public constants<UTL::SV_UINT, UTL::SV_ARRAY_S3D>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedS3D    external_type;
        typedef utl_BasicS3D<TYPE>  internal_type;
        typedef UTL::UnsignedS3DRef reference_type;

        typedef UTL::RUnsignedS3DIter r_external_iter;
        typedef utl_Basic3DRIter<unsigned,TYPE> r_internal_iter;
        typedef utl_Basic3DRWIter<unsigned,TYPE> rw_internal_iter;
        typedef UTL::RWUnsignedS3DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedS3D                 external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedS3DIter            r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedS3DIter           rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedS3D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RUnsignedS3DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWUnsignedS3DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedS3DRef> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedS3D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedS3DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedS3DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_ARRAY_M3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_ARRAY_M3D> : public constants<UTL::SV_UINT, UTL::SV_ARRAY_M3D>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedM3D    external_type;
        typedef utl_BasicM3D<TYPE>  internal_type;
        typedef UTL::UnsignedM3DRef reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedM3D                 external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedM3DIter            r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedM3DIter           rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedM3D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedM3DRef> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedM3D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedM3DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedM3DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_LIST_M    *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_LIST_M> : public constants<UTL::SV_UINT, UTL::SV_LIST_M>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedML     external_type;
        typedef utl_BasicML<TYPE>   internal_type;
        typedef UTL::UnsignedMLRef  reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedML                  external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedMLIter             r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedMLIter            rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedML> : public constants<UTL::SV_UINT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedMLRef> : public constants<UTL::SV_UINT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedML> : public constants<UTL::SV_UINT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedMLIter> : public constants<UTL::SV_UINT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedMLIter> : public constants<UTL::SV_UINT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_LIST_S    *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_LIST_S> : public constants<UTL::SV_UINT, UTL::SV_LIST_S>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedSL     external_type;
        typedef utl_BasicSL<TYPE>   internal_type;
        typedef UTL::UnsignedSLRef  reference_type;

        typedef UTL::UnsignedSLIter r_external_iter;
        typedef utl_BasicLIter<TYPE> r_internal_iter;
        typedef utl_BasicLIter<TYPE> rw_internal_iter;
        typedef UTL::UnsignedSLIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedSL                  external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedSLIter             r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedSLIter            rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedSL> : public constants<UTL::SV_UINT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedSLIter> : public constants<UTL::SV_UINT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedSLRef> : public constants<UTL::SV_UINT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedSL> : public constants<UTL::SV_UINT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedSLIter> : public constants<UTL::SV_UINT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedSLIter> : public constants<UTL::SV_UINT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_ARRAY_S1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_ARRAY_S1D> : public constants<UTL::SV_UINT, UTL::SV_ARRAY_S1D>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedS1D    external_type;
        typedef utl_BasicS1D<TYPE>  internal_type;
        typedef UTL::UnsignedS1DRef reference_type;

        typedef UTL::RUnsignedS1DIter r_external_iter;
        typedef utl_Basic1DRIter<unsigned,TYPE> r_internal_iter;
        typedef utl_Basic1DRWIter<unsigned,TYPE> rw_internal_iter;
        typedef UTL::RWUnsignedS1DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedS1D                 external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedS1DIter            r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedS1DIter           rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedS1D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RUnsignedS1DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWUnsignedS1DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedS1DRef> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedS1D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedS1DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedS1DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_SCALAR_S  *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_SCALAR_S> : public constants<UTL::SV_UINT, UTL::SV_SCALAR_S>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedS      external_type;
        typedef utl_BasicS<TYPE>    internal_type;
        typedef UTL::UnsignedSRef   reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedS                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedSIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedSIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedS> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedSRef> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedS> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedSIter> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedSIter> : public constants<UTL::SV_UINT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_UINT    SV_CONFIG: UTL::SV_ARRAY_S2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_UINT, UTL::SV_ARRAY_S2D> : public constants<UTL::SV_UINT, UTL::SV_ARRAY_S2D>
    {
        typedef unsigned            data_type;

        typedef UTL::UnsignedS2D    external_type;
        typedef utl_BasicS2D<TYPE>  internal_type;
        typedef UTL::UnsignedS2DRef reference_type;

        typedef UTL::RUnsignedS2DIter r_external_iter;
        typedef utl_Basic2DRIter<unsigned,TYPE> r_internal_iter;
        typedef utl_Basic2DRWIter<unsigned,TYPE> rw_internal_iter;
        typedef UTL::RWUnsignedS2DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfUnsignedS2D                 external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfUnsignedS2DIter            r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfUnsignedS2DIter           rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::UnsignedS2D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RUnsignedS2DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWUnsignedS2DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::UnsignedS2DRef> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfUnsignedS2D> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfUnsignedS2DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfUnsignedS2DIter> : public constants<UTL::SV_UINT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_ARRAY_M1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_ARRAY_M1D> : public constants<UTL::SV_OBJECT, UTL::SV_ARRAY_M1D>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectM1D      external_type;
        typedef utl_BasicM1D<TYPE>  internal_type;
        typedef UTL::ObjectM1DRef   reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectM1D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectM1DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectM1DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectM1D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectM1DRef> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectM1D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectM1DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectM1DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_SCALAR_M  *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_SCALAR_M> : public constants<UTL::SV_OBJECT, UTL::SV_SCALAR_M>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectM        external_type;
        typedef utl_BasicM<TYPE>    internal_type;
        typedef UTL::ObjectMRef     reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectM                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectMIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectMIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectM> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectMRef> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectM> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectMIter> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectMIter> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_ARRAY_M2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_ARRAY_M2D> : public constants<UTL::SV_OBJECT, UTL::SV_ARRAY_M2D>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectM2D      external_type;
        typedef utl_BasicM2D<TYPE>  internal_type;
        typedef UTL::ObjectM2DRef   reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectM2D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectM2DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectM2DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectM2D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectM2DRef> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectM2D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectM2DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectM2DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_ARRAY_S3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_ARRAY_S3D> : public constants<UTL::SV_OBJECT, UTL::SV_ARRAY_S3D>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectS3D      external_type;
        typedef utl_BasicS3D<TYPE>  internal_type;
        typedef UTL::ObjectS3DRef   reference_type;

        typedef UTL::RObjectS3DIter r_external_iter;
        typedef utl_Basic3DRIter<UTL::Object,TYPE> r_internal_iter;
        typedef utl_Basic3DRWIter<UTL::Object,TYPE> rw_internal_iter;
        typedef UTL::RWObjectS3DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectS3D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectS3DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectS3DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectS3D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RObjectS3DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWObjectS3DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectS3DRef> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectS3D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectS3DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectS3DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_ARRAY_M3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_ARRAY_M3D> : public constants<UTL::SV_OBJECT, UTL::SV_ARRAY_M3D>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectM3D      external_type;
        typedef utl_BasicM3D<TYPE>  internal_type;
        typedef UTL::ObjectM3DRef   reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectM3D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectM3DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectM3DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectM3D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectM3DRef> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectM3D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectM3DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectM3DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_LIST_M    *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_LIST_M> : public constants<UTL::SV_OBJECT, UTL::SV_LIST_M>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectML       external_type;
        typedef utl_BasicML<TYPE>   internal_type;
        typedef UTL::ObjectMLRef    reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectML                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectMLIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectMLIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectML> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectMLRef> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectML> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectMLIter> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectMLIter> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_LIST_S    *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_LIST_S> : public constants<UTL::SV_OBJECT, UTL::SV_LIST_S>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectSL       external_type;
        typedef utl_BasicSL<TYPE>   internal_type;
        typedef UTL::ObjectSLRef    reference_type;

        typedef UTL::ObjectSLIter   r_external_iter;
        typedef utl_BasicLIter<TYPE> r_internal_iter;
        typedef utl_BasicLIter<TYPE> rw_internal_iter;
        typedef UTL::ObjectSLIter   rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectSL                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectSLIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectSLIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectSL> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectSLIter> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectSLRef> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectSL> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectSLIter> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectSLIter> : public constants<UTL::SV_OBJECT,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_ARRAY_S1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_ARRAY_S1D> : public constants<UTL::SV_OBJECT, UTL::SV_ARRAY_S1D>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectS1D      external_type;
        typedef utl_BasicS1D<TYPE>  internal_type;
        typedef UTL::ObjectS1DRef   reference_type;

        typedef UTL::RObjectS1DIter r_external_iter;
        typedef utl_Basic1DRIter<UTL::Object,TYPE> r_internal_iter;
        typedef utl_Basic1DRWIter<UTL::Object,TYPE> rw_internal_iter;
        typedef UTL::RWObjectS1DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectS1D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectS1DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectS1DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectS1D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RObjectS1DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWObjectS1DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectS1DRef> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectS1D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectS1DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectS1DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_SCALAR_S  *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_SCALAR_S> : public constants<UTL::SV_OBJECT, UTL::SV_SCALAR_S>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectS        external_type;
        typedef utl_BasicS<TYPE>    internal_type;
        typedef UTL::ObjectSRef     reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectS                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectSIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectSIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectS> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectSRef> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectS> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectSIter> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectSIter> : public constants<UTL::SV_OBJECT,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_OBJECT  SV_CONFIG: UTL::SV_ARRAY_S2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_OBJECT, UTL::SV_ARRAY_S2D> : public constants<UTL::SV_OBJECT, UTL::SV_ARRAY_S2D>
    {
        typedef UTL::Object         data_type;

        typedef UTL::ObjectS2D      external_type;
        typedef utl_BasicS2D<TYPE>  internal_type;
        typedef UTL::ObjectS2DRef   reference_type;

        typedef UTL::RObjectS2DIter r_external_iter;
        typedef utl_Basic2DRIter<UTL::Object,TYPE> r_internal_iter;
        typedef utl_Basic2DRWIter<UTL::Object,TYPE> rw_internal_iter;
        typedef UTL::RWObjectS2DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfObjectS2D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfObjectS2DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfObjectS2DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::ObjectS2D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RObjectS2DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWObjectS2DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ObjectS2DRef> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfObjectS2D> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfObjectS2DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfObjectS2DIter> : public constants<UTL::SV_OBJECT,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_PIN     SV_CONFIG: UTL::SV_LIST_M    *
    ********************************************************/

    template<>
    struct types<UTL::SV_PIN, UTL::SV_LIST_M> : public constants<UTL::SV_PIN, UTL::SV_LIST_M>
    {
        typedef void                data_type;

        typedef UTL::PinML          external_type;
        typedef utl_PinML           internal_type;
        typedef void                reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = false,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfPinML                       external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfPinMLIter                  r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfPinMLIter                 rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::PinML> : public constants<UTL::SV_PIN,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfPinML> : public constants<UTL::SV_PIN,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfPinMLIter> : public constants<UTL::SV_PIN,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfPinMLIter> : public constants<UTL::SV_PIN,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_PIN     SV_CONFIG: UTL::SV_SCALAR_M  *
    ********************************************************/

    template<>
    struct types<UTL::SV_PIN, UTL::SV_SCALAR_M> : public constants<UTL::SV_PIN, UTL::SV_SCALAR_M>
    {
        typedef void                data_type;

        typedef UTL::PinM           external_type;
        typedef void                internal_type;
        typedef void                reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = false,
            valid_external_type     = true,
            valid_reference_type    = false,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfPinM                        external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfPinMIter                   r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfPinMIter                  rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::PinM> : public constants<UTL::SV_PIN,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfPinM> : public constants<UTL::SV_PIN,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfPinMIter> : public constants<UTL::SV_PIN,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfPinMIter> : public constants<UTL::SV_PIN,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_ARRAY_M1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_ARRAY_M1D> : public constants<UTL::SV_STRING, UTL::SV_ARRAY_M1D>
    {
        typedef UTL::StringS        data_type;

        typedef UTL::StringM1D      external_type;
        typedef utl_BasicM1D<TYPE>  internal_type;
        typedef UTL::StringM1DRef   reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringM1D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringM1DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringM1DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringM1D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringM1DRef> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringM1D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringM1DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringM1DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_SCALAR_M  *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_SCALAR_M> : public constants<UTL::SV_STRING, UTL::SV_SCALAR_M>
    {
        typedef UTL::StringS        data_type;

        typedef UTL::StringM        external_type;
        typedef utl_BasicM<TYPE>    internal_type;
        typedef UTL::StringMRef     reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringM                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringMIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringMIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringM> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringMRef> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringM> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringMIter> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringMIter> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_ARRAY_M2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_ARRAY_M2D> : public constants<UTL::SV_STRING, UTL::SV_ARRAY_M2D>
    {
        typedef UTL::StringS        data_type;

        typedef UTL::StringM2D      external_type;
        typedef utl_BasicM2D<TYPE>  internal_type;
        typedef UTL::StringM2DRef   reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringM2D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringM2DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringM2DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringM2D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringM2DRef> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringM2D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringM2DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringM2DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_ARRAY_S3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_ARRAY_S3D> : public constants<UTL::SV_STRING, UTL::SV_ARRAY_S3D>
    {
        typedef UTL::StringS        data_type;

        typedef UTL::StringS3D      external_type;
        typedef utl_BasicS3D<TYPE>  internal_type;
        typedef UTL::StringS3DRef   reference_type;

        typedef UTL::RStringS3DIter r_external_iter;
        typedef utl_Basic3DRIter<UTL::StringS,TYPE> r_internal_iter;
        typedef utl_Basic3DRWIter<UTL::StringS,TYPE> rw_internal_iter;
        typedef UTL::RWStringS3DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringS3D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringS3DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringS3DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringS3D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RStringS3DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWStringS3DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringS3DRef> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringS3D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringS3DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringS3DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_ARRAY_M3D *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_ARRAY_M3D> : public constants<UTL::SV_STRING, UTL::SV_ARRAY_M3D>
    {
        typedef UTL::StringS        data_type;

        typedef UTL::StringM3D      external_type;
        typedef utl_BasicM3D<TYPE>  internal_type;
        typedef UTL::StringM3DRef   reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringM3D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringM3DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringM3DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringM3D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringM3DRef> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringM3D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringM3DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringM3DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_M3D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_LIST_M    *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_LIST_M> : public constants<UTL::SV_STRING, UTL::SV_LIST_M>
    {
        typedef UTL::StringS        data_type;

        typedef UTL::StringML       external_type;
        typedef utl_BasicML<TYPE>   internal_type;
        typedef UTL::StringMLRef    reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringML                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringMLIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringMLIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringML> : public constants<UTL::SV_STRING,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringMLRef> : public constants<UTL::SV_STRING,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringML> : public constants<UTL::SV_STRING,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringMLIter> : public constants<UTL::SV_STRING,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringMLIter> : public constants<UTL::SV_STRING,UTL::SV_LIST_M>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_LIST_S    *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_LIST_S> : public constants<UTL::SV_STRING, UTL::SV_LIST_S>
    {
        typedef UTL::StringS        data_type;

        typedef UTL::StringSL       external_type;
        typedef utl_BasicSL<TYPE>   internal_type;
        typedef UTL::StringSLRef    reference_type;

        typedef UTL::StringSLIter   r_external_iter;
        typedef utl_BasicLIter<TYPE> r_internal_iter;
        typedef utl_BasicLIter<TYPE> rw_internal_iter;
        typedef UTL::StringSLIter   rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringSL                    external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringSLIter               r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringSLIter              rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringSL> : public constants<UTL::SV_STRING,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringSLIter> : public constants<UTL::SV_STRING,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringSLRef> : public constants<UTL::SV_STRING,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringSL> : public constants<UTL::SV_STRING,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringSLIter> : public constants<UTL::SV_STRING,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringSLIter> : public constants<UTL::SV_STRING,UTL::SV_LIST_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_ARRAY_S1D *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_ARRAY_S1D> : public constants<UTL::SV_STRING, UTL::SV_ARRAY_S1D>
    {
        typedef UTL::StringS        data_type;

        typedef UTL::StringS1D      external_type;
        typedef utl_BasicS1D<TYPE>  internal_type;
        typedef UTL::StringS1DRef   reference_type;

        typedef UTL::RStringS1DIter r_external_iter;
        typedef utl_Basic1DRIter<UTL::StringS,TYPE> r_internal_iter;
        typedef utl_Basic1DRWIter<UTL::StringS,TYPE> rw_internal_iter;
        typedef UTL::RWStringS1DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringS1D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringS1DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringS1DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringS1D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RStringS1DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWStringS1DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringS1DRef> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringS1D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringS1DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringS1DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S1D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_SCALAR_S  *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_SCALAR_S> : public constants<UTL::SV_STRING, UTL::SV_SCALAR_S>
    {
        typedef std::string         data_type;

        typedef UTL::StringS        external_type;
        typedef utl_BasicS<TYPE>    internal_type;
        typedef UTL::StringSRef     reference_type;

        typedef void                r_external_iter;
        typedef void                r_internal_iter;
        typedef void                rw_internal_iter;
        typedef void                rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = false,
            valid_r_internal_iter   = false,
            valid_rw_internal_iter  = false,
            valid_rw_external_iter  = false
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringS                     external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringSIter                r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringSIter               rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringS> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringSRef> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringS> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringSIter> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringSIter> : public constants<UTL::SV_STRING,UTL::SV_SCALAR_S>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    /********************************************************
    * SV_TYPE: UTL::SV_STRING  SV_CONFIG: UTL::SV_ARRAY_S2D *
    ********************************************************/

    template<>
    struct types<UTL::SV_STRING, UTL::SV_ARRAY_S2D> : public constants<UTL::SV_STRING, UTL::SV_ARRAY_S2D>
    {
        typedef UTL::StringS        data_type;

        typedef UTL::StringS2D      external_type;
        typedef utl_BasicS2D<TYPE>  internal_type;
        typedef UTL::StringS2DRef   reference_type;

        typedef UTL::RStringS2DIter r_external_iter;
        typedef utl_Basic2DRIter<UTL::StringS,TYPE> r_internal_iter;
        typedef utl_Basic2DRWIter<UTL::StringS,TYPE> rw_internal_iter;
        typedef UTL::RWStringS2DIter rw_external_iter;

        enum {
            valid_data_type         = true,
            valid_internal_type     = true,
            valid_external_type     = true,
            valid_reference_type    = true,
            valid_r_external_iter   = true,
            valid_r_internal_iter   = true,
            valid_rw_internal_iter  = true,
            valid_rw_external_iter  = true
        };

        struct arrayof
        {
            typedef types::external_type _ext;

            typedef UTL::ArrayOfStringS2D                   external_type;
            typedef utl_BasicArrayOf<_ext,TYPE,CFG>         internal_type;

            typedef void                                    reference_type;
            typedef UTL::RArrayOfStringS2DIter              r_external_iter;
            typedef utl_BasicArrayOfRIter<_ext,TYPE,CFG>    r_internal_iter;
            typedef utl_BasicArrayOfRWIter<_ext,TYPE,CFG>   rw_internal_iter;
            typedef UTL::RWArrayOfStringS2DIter             rw_external_iter;

            enum {
                valid_internal_type     = true,
                valid_external_type     = true,
                valid_r_external_iter   = true,
                valid_r_internal_iter   = true,
                valid_rw_internal_iter  = true,
                valid_rw_external_iter  = true
            };
        };
    };

    template<>
    struct external_types<UTL::StringS2D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RStringS2DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWStringS2DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::StringS2DRef> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = false,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::ArrayOfStringS2D> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = false,
            is_r_iterator   = false,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RArrayOfStringS2DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = true,
            is_rw_iterator  = false
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<>
    struct external_types<UTL::RWArrayOfStringS2DIter> : public constants<UTL::SV_STRING,UTL::SV_ARRAY_S2D>
    {
        enum {
            is_valid        = true,
            is_arrayof      = true,
            is_iterator     = true,
            is_r_iterator   = false,
            is_rw_iterator  = true
        };
        typedef sv_traits::types<TYPE,CFG> types;
    };

    template<class T> struct external_types<UTL::EnumS<T> > : public external_types<UTL::BasicEnumS> {};
    template<class T> struct external_types<UTL::EnumS1D<T> > : public external_types<UTL::BasicEnumS1D> {};
    template<class T> struct external_types<UTL::EnumS2D<T> > : public external_types<UTL::BasicEnumS2D> {};
    template<class T> struct external_types<UTL::EnumS3D<T> > : public external_types<UTL::BasicEnumS3D> {};
    template<class T> struct external_types<UTL::EnumSL<T> > : public external_types<UTL::BasicEnumSL> {};
    template<class T> struct external_types<UTL::EnumM<T> > : public external_types<UTL::BasicEnumM> {};
    template<class T> struct external_types<UTL::EnumM1D<T> > : public external_types<UTL::BasicEnumM1D> {};
    template<class T> struct external_types<UTL::EnumM2D<T> > : public external_types<UTL::BasicEnumM2D> {};
    template<class T> struct external_types<UTL::EnumM3D<T> > : public external_types<UTL::BasicEnumM3D> {};
    template<class T> struct external_types<UTL::EnumML<T> > : public external_types<UTL::BasicEnumML> {};
    /********************************************************
    * DECAY TRAITS                                          *
    ********************************************************/

    template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG> 
    struct external_type { typedef typename types<TYPE,CFG>::external_type type; };

    namespace cfg_traits
    {
        // is_single_site<CFG>::value == true if CFG is a single-site cfg
        template<UTL::SV_CONFIG CFG>
        struct is_single_site : boost::mpl::false_
        {
            BOOST_STATIC_ASSERT(CFG > UTL::SV_CONFIG_NONE && CFG < UTL::SV_MAX_CONFIG);
        };
        template<> struct is_single_site<UTL::SV_SCALAR_S> : boost::mpl::true_ { };
        template<> struct is_single_site<UTL::SV_ARRAY_S1D> : boost::mpl::true_ { };
        template<> struct is_single_site<UTL::SV_ARRAY_S2D> : boost::mpl::true_ { };
        template<> struct is_single_site<UTL::SV_ARRAY_S3D> : boost::mpl::true_ { };
        template<> struct is_single_site<UTL::SV_LIST_S> : boost::mpl::true_ { };

        // Multisite = !Singlesite
        // Except in the case of UTL::SV_CONFIG_NONE
        template<UTL::SV_CONFIG CFG> struct is_multi_site : boost::mpl::not_<is_single_site<CFG> > { };
        template<> struct is_multi_site<UTL::SV_CONFIG_NONE> : boost::mpl::false_ { };

        // Check if a type can decay for single or multi-site decay
        // UTL::SV_SCALAR_S can never decay
        // UTL::SV_SCALAR_M can only decay to single-site
        // UTL::SV_LIST_S single-site decays to UTL::SV_SCALAR_S
        // UTL::SV_LIST_M multi-site decays to UTL::SV_SCALAR_M
        template<UTL::SV_CONFIG CFG>
        struct can_decay
        {
            BOOST_STATIC_ASSERT(CFG < UTL::SV_MAX_CONFIG);
            enum
            {
                value = (CFG > UTL::SV_CONFIG_NONE && CFG != UTL::SV_SCALAR_S),
            };
            struct single
            {
                enum
                {
                    value = (can_decay<CFG>::value)
                };
            };
            struct multi
            {
                enum
                {
                    value = (can_decay<CFG>::value && CFG != UTL::SV_SCALAR_M && is_multi_site<CFG>::value)
                };
            };
        };

        // Gives the pair alternate to the CFG's site type
        // ie: UTL::SV_SCALAR_S <-> UTL::SV_SCALAR_M
        template<UTL::SV_CONFIG CFG>
        struct cfg_pair
        {
            BOOST_STATIC_ASSERT(CFG > UTL::SV_CONFIG_NONE && CFG < UTL::SV_MAX_CONFIG);
            const static UTL::SV_CONFIG value = UTL::SV_CONFIG_NONE;
        };

        #define DEFINE_PAIR(single,multi) \
            template<> struct cfg_pair<single> { const static UTL::SV_CONFIG value = multi; }; \
            template<> struct cfg_pair<multi> { const static UTL::SV_CONFIG value = single; };

        DEFINE_PAIR(UTL::SV_SCALAR_S,    UTL::SV_SCALAR_M);
        DEFINE_PAIR(UTL::SV_ARRAY_S1D,   UTL::SV_ARRAY_M1D);
        DEFINE_PAIR(UTL::SV_ARRAY_S2D,   UTL::SV_ARRAY_M2D);
        DEFINE_PAIR(UTL::SV_ARRAY_S3D,   UTL::SV_ARRAY_M3D);
        DEFINE_PAIR(UTL::SV_LIST_S,      UTL::SV_LIST_M);

        #undef DEFINE_PAIR

        // Provides decay down the same path, ie single-site to single-site, multi to multi
        template<UTL::SV_CONFIG CFG>
        struct decay_helper
        {
            BOOST_STATIC_ASSERT(can_decay<CFG>::value && CFG != UTL::SV_SCALAR_M);
            const static UTL::SV_CONFIG value = UTL::SV_CONFIG_NONE;
        };

        #define DEFINE_DECAY(cfg1,cfg2) \
            template<> struct decay_helper<cfg1> { const static UTL::SV_CONFIG value = cfg2; };

        DEFINE_DECAY(UTL::SV_ARRAY_S1D,UTL::SV_SCALAR_S);
        DEFINE_DECAY(UTL::SV_ARRAY_S2D,UTL::SV_ARRAY_S1D);
        DEFINE_DECAY(UTL::SV_ARRAY_S3D,UTL::SV_ARRAY_S2D);
        DEFINE_DECAY(UTL::SV_LIST_S,   UTL::SV_SCALAR_S);

        DEFINE_DECAY(UTL::SV_ARRAY_M1D,UTL::SV_SCALAR_M);
        DEFINE_DECAY(UTL::SV_ARRAY_M2D,UTL::SV_ARRAY_M1D);
        DEFINE_DECAY(UTL::SV_ARRAY_M3D,UTL::SV_ARRAY_M2D);
        DEFINE_DECAY(UTL::SV_LIST_M,   UTL::SV_SCALAR_M);

        #undef DEFINE_DECAY

        // Provides single and multi-site decays of the passed in CFG
        // ie:  decay<UTL::SV_SCALAR_M>::single::value == UTL::SV_SCALAR_S
        //      decay<UTL::SV_ARRAY_M2D>::multi::value == UTL::SV_ARRAY_M1D
        template<UTL::SV_CONFIG CFG>
        struct decay
        {
            struct single
            {
                BOOST_STATIC_ASSERT(can_decay<CFG>::single::value);
                const static UTL::SV_CONFIG value = boost::mpl::if_c< // if template to prevent unnecessary instantiation
                                is_multi_site<CFG>::value,  // condition
                                    cfg_pair<CFG>,          // then
                                    decay_helper<CFG>       // else
                                >::type::value;
            };
            struct multi
            {
                BOOST_STATIC_ASSERT(can_decay<CFG>::multi::value);
                const static UTL::SV_CONFIG value = decay_helper<CFG>::value;
            };
        };

        template<int CFG> struct rank : boost::mpl::int_<0> {};
        template<> struct rank<UTL::SV_ARRAY_S1D> : boost::mpl::int_<1> {};
        template<> struct rank<UTL::SV_ARRAY_M1D> : boost::mpl::int_<1> {};
        template<> struct rank<UTL::SV_ARRAY_S2D> : boost::mpl::int_<2> {};
        template<> struct rank<UTL::SV_ARRAY_M2D> : boost::mpl::int_<2> {};
        template<> struct rank<UTL::SV_ARRAY_S3D> : boost::mpl::int_<3> {};
        template<> struct rank<UTL::SV_ARRAY_M3D> : boost::mpl::int_<3> {};
        template<> struct rank<UTL::SV_LIST_S> : boost::mpl::int_<1> {};
        template<> struct rank<UTL::SV_LIST_M> : boost::mpl::int_<1> {};
    }

    template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG, bool single_site>
    struct decay
    {
        BOOST_STATIC_ASSERT(cfg_traits::can_decay<CFG>::value);
        typedef void type;
    };

    template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
    struct decay<TYPE,CFG,true>
    {
        BOOST_STATIC_ASSERT(cfg_traits::can_decay<CFG>::single::value);
        typedef typename external_type<TYPE,cfg_traits::decay<CFG>::single::value>::type type;
    };

    template<UTL::SV_TYPE TYPE, UTL::SV_CONFIG CFG>
    struct decay<TYPE,CFG,false>
    {
        BOOST_STATIC_ASSERT(cfg_traits::can_decay<CFG>::single::value);
        typedef typename external_type<TYPE,cfg_traits::decay<CFG>::multi::value>::type type;
    };

}

