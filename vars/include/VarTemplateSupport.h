#ifndef VAR_TEMPLATE_SUPPORT_H
#define VAR_TEMPLATE_SUPPORT_H
// *****************************************************************************
// VarTemplateSupport.h
// Template support classes to simplify SV class definitions
// *****************************************************************************

// Include type/config definitions
#include <UnisonVars.h>

// Predeclare the classes:
template<UTL::SV_TYPE> class utl_BasicS;
template<UTL::SV_TYPE> class utl_BasicS1D;
template<UTL::SV_TYPE> class utl_BasicS2D;
template<UTL::SV_TYPE> class utl_BasicS3D;
template<UTL::SV_TYPE> class utl_BasicSL;
template<UTL::SV_TYPE> class utl_BasicM;
template<UTL::SV_TYPE> class utl_BasicM1D;
template<UTL::SV_TYPE> class utl_BasicM2D;
template<UTL::SV_TYPE> class utl_BasicM3D;
template<UTL::SV_TYPE> class utl_BasicML;

// Staticly assigned definitions
template<UTL::SV_TYPE VT, UTL::SV_CONFIG CFG = UTL::SV_CONFIG_NONE> struct UTL_SV_DATA_TYPE { };

template<UTL::SV_CONFIG CFG> struct UTL_SV_DATA_TYPE<UTL::SV_INT,CFG>             { typedef int                  data_type; static inline data_type GetDefaultVal() { return 0;  }; };
template<UTL::SV_CONFIG CFG> struct UTL_SV_DATA_TYPE<UTL::SV_FLOAT,CFG>           { typedef double               data_type; static inline data_type GetDefaultVal() { return 0;  }; };
template<UTL::SV_CONFIG CFG> struct UTL_SV_DATA_TYPE<UTL::SV_BOOL,CFG>            { typedef bool                 data_type; static inline data_type GetDefaultVal() { return 0;  }; };
// String is special because all types but StringS are implemented with StringS as the data type
// This is mainly due to StringS1D returning a StringS & instead of a std::string &
// This should ultimately be resolved by having StringS1D return a special StringS which is a reference to an S1D
template<UTL::SV_CONFIG CFG> struct UTL_SV_DATA_TYPE<UTL::SV_STRING,CFG>          { typedef UTL::StringS         data_type; static inline const char * GetDefaultVal() { return ""; }; };
template<>              struct UTL_SV_DATA_TYPE<UTL::SV_STRING,UTL::SV_SCALAR_S>  { typedef std::string          data_type; static inline const char * GetDefaultVal() { return ""; }; };
template<UTL::SV_CONFIG CFG> struct UTL_SV_DATA_TYPE<UTL::SV_UINT,CFG>            { typedef unsigned             data_type; static inline data_type GetDefaultVal() { return 0;  }; };
template<UTL::SV_CONFIG CFG> struct UTL_SV_DATA_TYPE<UTL::SV_ENUM,CFG>            { typedef int                  data_type; static inline data_type GetDefaultVal() { return 0;  }; };
template<UTL::SV_CONFIG CFG> struct UTL_SV_DATA_TYPE<UTL::SV_OBJECT,CFG>          { typedef UTL::Object          data_type; static inline data_type GetDefaultVal() { return UTL::Object();  }; };

// The data for this is filled out below
template<UTL::SV_TYPE VT> struct UTL_SV_VAR_TYPES { };

// Provides typedefs and functions useful with SVs, such as:
//        typedef utl_IntS sv_internal_type;
//        inline static SV_TYPE GetType() { return SV_INT; };
//        inline static SV_CONFIG GetConfig() { return SV_SCALAR_S; };
template<class T> struct UTL_EXTERNAL_SV_TYPE {  };

template<> struct UTL_EXTERNAL_SV_TYPE<UTL::BasicVar> {
    inline static UTL::SV_TYPE GetType()     { return UTL::SV_TYPE_NONE; };
    inline static UTL::SV_CONFIG GetConfig() { return UTL::SV_CONFIG_NONE; };
    static const UTL::SV_TYPE   TYPE   = UTL::SV_TYPE_NONE;
    static const UTL::SV_CONFIG CONFIG = UTL::SV_CONFIG_NONE;
};

template<UTL::SV_TYPE VT, UTL::SV_CONFIG CFG> struct UTL_SV_EXT_TYPEDEF { };
template<> struct UTL_SV_EXT_TYPEDEF<UTL::SV_TYPE_NONE, UTL::SV_CONFIG_NONE> { typedef UTL::BasicVar EXT_TYPE; };

// SV MACROS used to typedef and instantiate internal SV types

#define UTL_SV_TYPEDEF(_name,_type,_cfg) \
    //typedef utl_Basic ## _cfg <_type> utl_ ## _name ## _cfg;

#define UTL_SV_INSTANTIATE(_type,_cfg)

#define UTL_SV_VAR_TYPES_DEF(_name,_type) \
    template<> struct UTL_SV_VAR_TYPES<_type> \
    { \
        /* (Ext)ernal types */ \
        typedef UTL::_name ## S               sv_ext_type_S;       \
        typedef UTL::_name ## S1D             sv_ext_type_S1D;     \
        typedef UTL::_name ## S2D             sv_ext_type_S2D;     \
        typedef UTL::_name ## S3D             sv_ext_type_S3D;     \
        typedef UTL::_name ## SL              sv_ext_type_SL;      \
        typedef UTL::_name ## M               sv_ext_type_M;       \
        typedef UTL::_name ## M1D             sv_ext_type_M1D;     \
        typedef UTL::_name ## M2D             sv_ext_type_M2D;     \
        typedef UTL::_name ## M3D             sv_ext_type_M3D;     \
        typedef UTL::_name ## ML              sv_ext_type_ML;      \
        /* (Int)ernal types */ \
        typedef utl_BasicS<_type>       sv_int_type_S;       \
        typedef utl_BasicS1D<_type>     sv_int_type_S1D;     \
        typedef utl_BasicS2D<_type>     sv_int_type_S2D;     \
        typedef utl_BasicS3D<_type>     sv_int_type_S3D;     \
        typedef utl_BasicM<_type>       sv_int_type_M;       \
        typedef utl_BasicM1D<_type>     sv_int_type_M1D;     \
        typedef utl_BasicM2D<_type>     sv_int_type_M2D;     \
        typedef utl_BasicM3D<_type>     sv_int_type_M3D;     \
    };

#define UTL_SV_CLASS_TEMPLATE_DEF(_name,_type,_cfg,_cfgname) \
    template<> struct UTL_EXTERNAL_SV_TYPE<UTL::_name ## _cfg> { \
        typedef utl_Basic ## _cfg<_type>            sv_internal_type; \
        typedef UTL_SV_DATA_TYPE<_type>             sv_data_type; \
        typedef UTL_SV_VAR_TYPES<_type>             sv_var_types; \
        typedef sv_data_type::data_type             data_type; \
        inline static UTL::SV_TYPE GetType()     { return _type; }; \
        inline static UTL::SV_CONFIG GetConfig() { return UTL::_cfgname; }; \
        static const UTL::SV_TYPE   TYPE   = _type; \
        static const UTL::SV_CONFIG CONFIG = UTL::_cfgname; \
    }; \
    template<> struct UTL_SV_EXT_TYPEDEF<_type, UTL::_cfgname> { typedef UTL::_name ## _cfg EXT_TYPE; };

#define UTL_SV_TEMPLATE_DEF(_name,_type,_cfg,_cfgname) \
    UTL_SV_CLASS_TEMPLATE_DEF(_name,_type,_cfg,_cfgname);

#define UTL_SV_CFG(_name,_type,_cfg,_cfgtype)   \
    UTL_SV_INSTANTIATE(_type,_cfg);             \
    UTL_SV_TYPEDEF(_name,_type,_cfg);           \
    UTL_SV_TEMPLATE_DEF(_name,_type,_cfg,SV_ ## _cfgtype ## _ ## _cfg);

// ML/SL version
#define UTL_SV_CFG_L(_name,_type,_cfg,_cfgtype) \
    UTL_SV_INSTANTIATE(_type,_cfg ## L);        \
    UTL_SV_TYPEDEF(_name,_type,_cfg ## L);      \
    UTL_SV_TEMPLATE_DEF(_name,_type,_cfg ## L,SV_LIST_ ## _cfg);

#define UTL_SV_HDR_S(_name,_type)       \
    UTL_SV_CFG(_name,_type,S,SCALAR);   \
    UTL_SV_CFG(_name,_type,S1D,ARRAY);  \
    UTL_SV_CFG(_name,_type,S2D,ARRAY);  \
    UTL_SV_CFG_L(_name,_type,S,LIST);   \
    UTL_SV_CFG(_name,_type,S3D,ARRAY);

#define UTL_SV_HDR_M(_name,_type)       \
    UTL_SV_CFG(_name,_type,M,SCALAR);   \
    UTL_SV_CFG(_name,_type,M1D,ARRAY);  \
    UTL_SV_CFG(_name,_type,M2D,ARRAY);  \
    UTL_SV_CFG_L(_name,_type,M,LIST);   \
    UTL_SV_CFG(_name,_type,M3D,ARRAY);

#define UTL_SV_HDR(_name,_type)         \
    UTL_SV_VAR_TYPES_DEF(_name,_type);  \
    UTL_SV_HDR_S(_name,_type);          \
    UTL_SV_HDR_M(_name,_type);

// Bool hack - Xlib.h #defines Bool as 'int' and we include this file from the IDE tools which include Xlib.h first
#ifdef _BoolHack
#undef _BoolHack
#endif

#ifdef Bool
#if #Bool == #int
#undef Bool
#define _BoolHack 1
#else
#error Bool is defined as something else
#endif
#endif

//UTL_SV_HDR(Bool,SV_BOOL);
UTL_SV_HDR(Int,UTL::SV_INT);
UTL_SV_HDR(Float,UTL::SV_FLOAT);
UTL_SV_HDR(String,UTL::SV_STRING);
UTL_SV_HDR(Unsigned,UTL::SV_UINT);
UTL_SV_HDR(BasicEnum,UTL::SV_ENUM);
UTL_SV_HDR(Object,UTL::SV_OBJECT);

template<> struct UTL_SV_VAR_TYPES<UTL::SV_BOOL>
{
    /* (Ext)ernal types */
    typedef UTL::BoolS               sv_ext_type_S;
    typedef UTL::BoolS1D             sv_ext_type_S1D;
    typedef UTL::BoolS2D             sv_ext_type_S2D;
    typedef UTL::BoolS3D             sv_ext_type_S3D;
    typedef UTL::BoolM               sv_ext_type_M;
    typedef UTL::BoolM1D             sv_ext_type_M1D;
    typedef UTL::BoolM2D             sv_ext_type_M2D;
    typedef UTL::BoolM3D             sv_ext_type_M3D;
    /* (Int)ernal types */
    typedef utl_BasicS<UTL::SV_BOOL>       sv_int_type_S;
    typedef utl_BasicS1D<UTL::SV_BOOL>     sv_int_type_S1D;
    typedef utl_BasicS2D<UTL::SV_BOOL>     sv_int_type_S2D;
    typedef utl_BasicM3D<UTL::SV_BOOL>     sv_int_type_S3D;
    typedef utl_BasicM<UTL::SV_BOOL>       sv_int_type_M;
    typedef utl_BasicM1D<UTL::SV_BOOL>     sv_int_type_M1D;
    typedef utl_BasicM2D<UTL::SV_BOOL>     sv_int_type_M2D;
    typedef utl_BasicM3D<UTL::SV_BOOL>     sv_int_type_M3D;
};

UTL_SV_CFG(Bool,UTL::SV_BOOL,S,SCALAR);
UTL_SV_CFG(Bool,UTL::SV_BOOL,S1D,ARRAY);
UTL_SV_CFG(Bool,UTL::SV_BOOL,S2D,ARRAY);
UTL_SV_CFG(Bool,UTL::SV_BOOL,S3D,ARRAY);
UTL_SV_CFG(Bool,UTL::SV_BOOL,M,SCALAR);
UTL_SV_CFG(Bool,UTL::SV_BOOL,M1D,ARRAY);
UTL_SV_CFG(Bool,UTL::SV_BOOL,M2D,ARRAY);
UTL_SV_CFG(Bool,UTL::SV_BOOL,M3D,ARRAY);


// Enum specializations
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumS<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumS> { typedef T ENUM_TYPE; };
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumS1D<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumS1D> { typedef T ENUM_TYPE; };
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumS2D<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumS2D> { typedef T ENUM_TYPE; };
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumS3D<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumS3D> { typedef T ENUM_TYPE; };
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumM<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumM> { typedef T ENUM_TYPE; };
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumM1D<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumM1D> { typedef T ENUM_TYPE; };
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumM2D<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumM2D> { typedef T ENUM_TYPE; };
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumM3D<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumM3D> { typedef T ENUM_TYPE; };
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumSL<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumSL> { typedef T ENUM_TYPE; };
template<class T> struct UTL_EXTERNAL_SV_TYPE< UTL::EnumML<T> > : public UTL_EXTERNAL_SV_TYPE<UTL::BasicEnumML> { typedef T ENUM_TYPE; };


#ifdef _BoolHack
#define Bool int
#undef _BoolHack
#endif

#undef UTL_SV_HDR
#undef UTL_SV_CFG
#undef UTL_SV_TYPEDEF
#undef UTL_SV_INSTANTIATE
#undef UTL_SV_TEMPLATE_DEF
#undef UTL_SV_CLASS_TEMPLATE_DEF
#undef UTL_SV_REF_TEMPLATE_DEF
#undef UTL_SV_VAR_TYPES_DEF


#endif
