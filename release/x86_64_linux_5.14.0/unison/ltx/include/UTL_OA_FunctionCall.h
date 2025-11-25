////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  FunctionCall.h
// Created: Friday February 01, 2008
//�
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/02/01       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonVars.h"
#include "ObjectEnums.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{


    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************

    class FunctionCall : public Object
    {
        public:


            FunctionCall();
            FunctionCall( const Object & );
            FunctionCall( const FunctionCall & );
            explicit FunctionCall( const MagicVar & );
            FunctionCall( const StringS & );
            FunctionCall( const char * );
            ~FunctionCall();

            FunctionCall & operator= ( const Object & );
            FunctionCall & operator= ( const FunctionCall & );
            OA_INHERIT_ASSIGN(Object);


            StringS GetExecName() const; 


            int      GetNumberOfParameters() const;


            BasicVar GetParameter( int Index ) const;


            VarTypeS GetParameterType( int Index ) const;


            StringS  GetParameterTypeName( int Index ) const;


            VarConfigS GetParameterConfig( int Index ) const;


            void     SetParameter( int ParamIndex, const StringS &Value );
	    
            void     SetParameter( int ParamIndex, int ArrayOfElem, const StringS &Value );


            VarTypeS GetReturnType() const;


            StringS  GetReturnTypeName() const;


            VarConfigS GetReturnConfig() const;


            bool Valid() const;


            BasicVar Execute();



            static FunctionCall Find( const StringS & ); // finds an object by name
            static FunctionCall Find( const char * );    // finds an object by name


        private:
    };

} // namespace UTL
//------------------------------------------------------------------------------

