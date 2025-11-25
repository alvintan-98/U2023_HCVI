////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  PinType.h
// Created: Friday July 13, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/07/13       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "ObjectBase.h"
#include <UnisonDriversCommon.h>

// CONSTANT DECLARATION ********************************************************

namespace UTL
{


    // CLASS DECLARATION ***********************************************************
    class PinType : public Object
    {
        public:

            PinType();
            PinType( const Object & );
            PinType( const PinType & );
            explicit PinType( const MagicVar & );
            PinType( const StringS & );
            PinType( const char * );
            ~PinType();

            PinType & operator= ( const Object & );
            PinType & operator= ( const PinType & );
            OA_INHERIT_ASSIGN(Object);


	    int GetIdentifier() const;

    
            PintypeTypeS      GetBasicType() const;


            PintypeDirectionS GetDirection() const;


            DigitalLoadModeS  GetMode() const;


            bool GetManagedPower() const;


            PinML GetPins() const;


            int GetNumberOfConstraints() const;


            StringS GetConstraintName( int Index ) const;


            FloatM  GetUserConstraint( int Index,
                                       const PintypeColTypeS& Column ) const;


            static PinType Find( const StringS & ); // finds an object by name

            static PinType Find( const char * );    // finds an object by name
    
    
        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

