////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  OpVar.h
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation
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

    // ENUM DECLARATIONS *******************************************************
    enum OP_DIRECTION 
    {
       OPVAR_INPUT,            // Input operator variable
       OPVAR_OUTPUT            // Output operator variable
    };

    //--------------------------------------------------------------------------
    enum OP_MODE
    {
       OPVAR_PROD,            // Production mode
       OPVAR_ENG              // Engineering mode
    };

    //--------------------------------------------------------------------------
    typedef EnumS<OP_DIRECTION>  OpDirectionS;
    typedef EnumS<OP_MODE>       OpModeS;

    // CLASS DECLARATION *******************************************************
    class OpVar : public Object
    {
        public:



            OpVar();

            OpVar( const Object & );

            OpVar( const OpVar & );

            explicit OpVar( const MagicVar & );

            OpVar( const StringS & );

            OpVar( const char * );

            ~OpVar();

            OpVar & operator= ( const Object & );

            OpVar & operator= ( const OpVar & );

            OA_INHERIT_ASSIGN(Object);


        
                    OpDirectionS GetDirection() const;
        

        
        
                    void         SetDirection( const OpDirectionS& Dir );
        

        
        
                    OpModeS GetMode() const;

        
        
        
                    void    SetMode( const OpModeS& Mode );
        

        
        
                    Expression GetContent() const;
        
 
        
                    void SetContent( const Expression& Value );
        
                    void SetContent( const StringS& Str );
        

        
        
                    static OpVar Find( const StringS & ); // finds an object by name
                    
                    
        
                    static OpVar Find( const char * );    // finds an object by name
        

        
        
                    static OpVar Create(); // create an anonymous object
                    
                    static OpVar Create( const StringS & ); // create a named object
                    
                    static OpVar Create( const char * );    // create a named object


        private:
    };

    // FUNCTION DECLARATION ****************************************************
    OpVar CreateOpVar();
    OpVar CreateOpVar( const StringS & );
    OpVar CreateOpVar( const char* );

} // namespace UTL
//------------------------------------------------------------------------------

