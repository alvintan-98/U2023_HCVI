////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Spec.h
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonVars.h"

// UTL namespace
namespace UTL
{


    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************
    struct SpecCategoryInfo
    {
    StringS Name;             /* Category name.*/
    int     Value;            /* Value of the category.*/
    int     ParamOffset;      /* Index into the Param expression array.*/
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    class Spec : public Object
    {
        public:

            Spec();
            Spec( const Object & );
            Spec( const Spec & );
            explicit Spec( const MagicVar & );
            Spec( const StringS & );
            Spec( const char * );
            ~Spec();

            Spec & operator= ( const Object & );
            Spec & operator= ( const Spec & );
            OA_INHERIT_ASSIGN(Object);


            int GetIdentifier() const;


            int GetNumberOfCategories() const;


            SpecCategoryInfo GetCategoryInfo( int CatIndex ) const;


            SpecCategoryInfo GetActiveCategory() const;


            int  GetNumberOfMasks() const;

             
            Mask GetMask( int MaskIndex ) const;


            Mask GetActiveMask() const;


            int       GetNumberOfParameters() const;


            Parameter GetParameter( int ParamIndex ) const;


            static Spec Find( const StringS & ); // finds an object by name
            static Spec Find( const char * );    // finds an object by name


        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

