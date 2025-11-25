////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Mask.h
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

#include "UnisonObjectsCommon.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{


    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************

    class Mask : public Object
    {
        public:

            Mask();
            Mask( const Object & );
            Mask( const Mask & );
            explicit Mask( const MagicVar & );
            Mask( const StringS & );
            Mask( const char * );
            ~Mask();

            Mask & operator= ( const Object & );
            Mask & operator= ( const Mask & );
            OA_INHERIT_ASSIGN(Object);


            int GetIdentifier() const;


            ParamMaskTypeS GetDefaultMask() const;


            int GetNumberOfParameters() const;


            int FindParameter( const Parameter& Par ) const;


            Parameter GetParameter( int Index ) const;


            ParamMaskTypeS GetMask( int Index ) const;


            int GetMaskCategory( int Index ) const;


            void ChangeMask( int Index, const ParamMaskTypeS& Value );
            void ChangeMask( int Index, const ParamMaskTypeS& Value, int CatNum );


            int GetNumberOfSpecs() const;


            Spec GetSpec( int Index ) const;


            static Mask Find( const StringS & ); // finds an object by name
            static Mask Find( const char * );    // finds an object by name


        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

