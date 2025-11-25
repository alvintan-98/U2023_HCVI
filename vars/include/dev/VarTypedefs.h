/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include <UnisonVars.h>

namespace UTL
{
    namespace SVTraits
    {
        template<SV_TYPE TYPE, SV_CONFIG CFG> struct primitive    { typedef void type; };
        template<SV_CONFIG CFG> struct primitive<SV_INT, CFG>     { typedef int type; };
        template<SV_CONFIG CFG> struct primitive<SV_UINT, CFG>    { typedef unsigned type; };
        template<SV_CONFIG CFG> struct primitive<SV_FLOAT, CFG>   { typedef double type; };
        template<SV_CONFIG CFG> struct primitive<SV_ENUM, CFG>    { typedef int type; };
        template<SV_CONFIG CFG> struct primitive<SV_BOOL, CFG>    { typedef bool type; };
        template<SV_CONFIG CFG> struct primitive<SV_OBJECT, CFG>  { typedef Object type; };
        template<SV_CONFIG CFG> struct primitive<SV_STRING, CFG>  { typedef StringS type; };
        template<> struct primitive<SV_STRING, SV_SCALAR_S>       { typedef std::string type; };

        template<SV_TYPE TYPE, SV_CONFIG CFG> struct sv {};
        template<> struct sv<SV_INT,SV_SCALAR_S>    { typedef IntS type; };
        template<> struct sv<SV_INT,SV_SCALAR_M>    { typedef IntM type; };
        template<> struct sv<SV_INT,SV_ARRAY_S1D>   { typedef IntS1D type; };
        template<> struct sv<SV_INT,SV_ARRAY_M1D>   { typedef IntM1D type; };
        template<> struct sv<SV_INT,SV_ARRAY_S2D>   { typedef IntS2D type; };
        template<> struct sv<SV_INT,SV_ARRAY_M2D>   { typedef IntM2D type; };
        template<> struct sv<SV_INT,SV_ARRAY_S3D>   { typedef IntS3D type; };
        template<> struct sv<SV_INT,SV_ARRAY_M3D>   { typedef IntM3D type; };
        template<> struct sv<SV_INT,SV_LIST_S>      { typedef IntSL type; };
        template<> struct sv<SV_INT,SV_LIST_M>      { typedef IntML type; };

        template<> struct sv<SV_UINT,SV_SCALAR_S>   { typedef UnsignedS type; };
        template<> struct sv<SV_UINT,SV_SCALAR_M>   { typedef UnsignedM type; };
        template<> struct sv<SV_UINT,SV_ARRAY_S1D>  { typedef UnsignedS1D type; };
        template<> struct sv<SV_UINT,SV_ARRAY_M1D>  { typedef UnsignedM1D type; };
        template<> struct sv<SV_UINT,SV_ARRAY_S2D>  { typedef UnsignedS2D type; };
        template<> struct sv<SV_UINT,SV_ARRAY_M2D>  { typedef UnsignedM2D type; };
        template<> struct sv<SV_UINT,SV_ARRAY_S3D>  { typedef UnsignedS3D type; };
        template<> struct sv<SV_UINT,SV_ARRAY_M3D>  { typedef UnsignedM3D type; };
        template<> struct sv<SV_UINT,SV_LIST_S>     { typedef UnsignedSL type; };
        template<> struct sv<SV_UINT,SV_LIST_M>     { typedef UnsignedML type; };

        template<> struct sv<SV_FLOAT,SV_SCALAR_S>  { typedef FloatS type; };
        template<> struct sv<SV_FLOAT,SV_SCALAR_M>  { typedef FloatM type; };
        template<> struct sv<SV_FLOAT,SV_ARRAY_S1D> { typedef FloatS1D type; };
        template<> struct sv<SV_FLOAT,SV_ARRAY_M1D> { typedef FloatM1D type; };
        template<> struct sv<SV_FLOAT,SV_ARRAY_S2D> { typedef FloatS2D type; };
        template<> struct sv<SV_FLOAT,SV_ARRAY_M2D> { typedef FloatM2D type; };
        template<> struct sv<SV_FLOAT,SV_ARRAY_S3D> { typedef FloatS3D type; };
        template<> struct sv<SV_FLOAT,SV_ARRAY_M3D> { typedef FloatM3D type; };
        template<> struct sv<SV_FLOAT,SV_LIST_S>    { typedef FloatSL type; };
        template<> struct sv<SV_FLOAT,SV_LIST_M>    { typedef FloatML type; };

        template<> struct sv<SV_ENUM,SV_SCALAR_S>   { typedef BasicEnumS type; };
        template<> struct sv<SV_ENUM,SV_SCALAR_M>   { typedef BasicEnumM type; };
        template<> struct sv<SV_ENUM,SV_ARRAY_S1D>  { typedef BasicEnumS1D type; };
        template<> struct sv<SV_ENUM,SV_ARRAY_M1D>  { typedef BasicEnumM1D type; };
        template<> struct sv<SV_ENUM,SV_ARRAY_S2D>  { typedef BasicEnumS2D type; };
        template<> struct sv<SV_ENUM,SV_ARRAY_M2D>  { typedef BasicEnumM2D type; };
        template<> struct sv<SV_ENUM,SV_ARRAY_S3D>  { typedef BasicEnumS3D type; };
        template<> struct sv<SV_ENUM,SV_ARRAY_M3D>  { typedef BasicEnumM3D type; };
        template<> struct sv<SV_ENUM,SV_LIST_S>     { typedef BasicEnumSL type; };
        template<> struct sv<SV_ENUM,SV_LIST_M>     { typedef BasicEnumML type; };

        template<> struct sv<SV_STRING,SV_SCALAR_S>  { typedef StringS type; };
        template<> struct sv<SV_STRING,SV_SCALAR_M>  { typedef StringM type; };
        template<> struct sv<SV_STRING,SV_ARRAY_S1D> { typedef StringS1D type; };
        template<> struct sv<SV_STRING,SV_ARRAY_M1D> { typedef StringM1D type; };
        template<> struct sv<SV_STRING,SV_ARRAY_S2D> { typedef StringS2D type; };
        template<> struct sv<SV_STRING,SV_ARRAY_M2D> { typedef StringM2D type; };
        template<> struct sv<SV_STRING,SV_ARRAY_S3D> { typedef StringS3D type; };
        template<> struct sv<SV_STRING,SV_ARRAY_M3D> { typedef StringM3D type; };
        template<> struct sv<SV_STRING,SV_LIST_S>    { typedef StringSL type; };
        template<> struct sv<SV_STRING,SV_LIST_M>    { typedef StringML type; };

        template<> struct sv<SV_OBJECT,SV_SCALAR_S>  { typedef ObjectS type; };
        template<> struct sv<SV_OBJECT,SV_SCALAR_M>  { typedef ObjectM type; };
        template<> struct sv<SV_OBJECT,SV_ARRAY_S1D> { typedef ObjectS1D type; };
        template<> struct sv<SV_OBJECT,SV_ARRAY_M1D> { typedef ObjectM1D type; };
        template<> struct sv<SV_OBJECT,SV_ARRAY_S2D> { typedef ObjectS2D type; };
        template<> struct sv<SV_OBJECT,SV_ARRAY_M2D> { typedef ObjectM2D type; };
        template<> struct sv<SV_OBJECT,SV_ARRAY_S3D> { typedef ObjectS3D type; };
        template<> struct sv<SV_OBJECT,SV_ARRAY_M3D> { typedef ObjectM3D type; };
        template<> struct sv<SV_OBJECT,SV_LIST_S>    { typedef ObjectSL type; };
        template<> struct sv<SV_OBJECT,SV_LIST_M>    { typedef ObjectML type; };

        template<> struct sv<SV_BOOL,SV_SCALAR_S>   { typedef BoolS type; };
        template<> struct sv<SV_BOOL,SV_SCALAR_M>   { typedef BoolM type; };
        template<> struct sv<SV_BOOL,SV_ARRAY_S1D>  { typedef BoolS1D type; };
        template<> struct sv<SV_BOOL,SV_ARRAY_M1D>  { typedef BoolM1D type; };
        template<> struct sv<SV_BOOL,SV_ARRAY_S2D>  { typedef BoolS2D type; };
        template<> struct sv<SV_BOOL,SV_ARRAY_M2D>  { typedef BoolM2D type; };
        template<> struct sv<SV_BOOL,SV_ARRAY_S3D>  { typedef BoolS3D type; };
        template<> struct sv<SV_BOOL,SV_ARRAY_M3D>  { typedef BoolM3D type; };
    }
}
