////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Parameter.h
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
#include "ObjectEnums.h"
#include "UnisonObjectsCommon.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{


    // CONSTANT DECLARATION ****************************************************
    // CLASS DECLARATION *******************************************************
    class Parameter : public Object
    {
        public:

            Parameter();
            Parameter( const Object & );
            Parameter( const Parameter & );
            explicit Parameter( const MagicVar & );
            Parameter( const StringS & );
            Parameter( const char * );
            ~Parameter();

            Parameter & operator= ( const Object & );
            Parameter & operator= ( const Parameter & );
            OA_INHERIT_ASSIGN(Object);


            Spec     GetSpec() const;


            int      GetSpecIndex() const;


            VarTypeS GetType() const;


            StringS  GetUnits() const;


            bool SetMeasureValue(const BasicVar &Value);


            bool SetParameterValue(const StringS& CatName, const ParamMaskTypeS& Type, const StringS &Value);
            bool SetParameterValue(int CatNum, const ParamMaskTypeS& Type, const StringS &Value);


            Expression GetExpression( const ParamMaskTypeS& Type ) const;

            Expression GetExpression( const StringS&        CatName,
                                      const ParamMaskTypeS& Type ) const;
            Expression GetExpression( int CatNum, const ParamMaskTypeS& Type ) const;


            static Parameter Find( const StringS & ); // finds an object by name
            static Parameter Find( const char * );    // finds an object by name


        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

