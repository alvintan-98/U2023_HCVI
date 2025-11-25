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
    /** @file
    @brief Defines @ref OpVarAPIs "OpVar" object APIs */
    /** @defgroup OpVarAPIs Operator Variables
    @{
    @ingroup ObjectAccess
            
    Operator variables are user defined expressions. They are normally
    created using the
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_OperatorTool">Operator Tool</a>.
    Information on how to use Operator Variables can be found in the help on           
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Objects_and_Expressions&topic=subsection_OpVars">Operator Variables</a>.
    */
    // CONSTANT DECLARATION ****************************************************

    // ENUM DECLARATIONS *******************************************************
    enum OP_DIRECTION 
    {
       OPVAR_INPUT,            ///< Input operator variable
       OPVAR_OUTPUT            ///< Output operator variable
    };

    //--------------------------------------------------------------------------
    enum OP_MODE
    {
       OPVAR_PROD,            ///< Production mode
       OPVAR_ENG              ///< Engineering mode
    };

    //--------------------------------------------------------------------------
    typedef EnumS<OP_DIRECTION>  OpDirectionS;
    typedef EnumS<OP_MODE>       OpModeS;

    // CLASS DECLARATION *******************************************************
    /** @brief %Object used for user-defined operator variables */
    class OpVar : public Object
    {
        public:

        /**
        @par Synopsis
        - OpVar myOpVar(Name);
        - OpVar myOpVar = Name;
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS Name }
             @cell{ I }
             @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
          @endrow
        @endtable
        @par Description
                  
        The string initialization constructor and operator equal string
        method are supplied as a convenient way to lookup a Unison object by name.
        These services are functionally the same as the global GetObject function. If
        the Unison object is not found they will fault, forcing the developer to fix
        the situation.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ Name of Unison object to look up in the form of a StringS structured variable. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0013 - Object not found.
        - ERR0014 - Object does not match type.
        @par Examples
        @code
OpVar var1 = "STDFNeeded";
var1 = "ASCIINeeded";
        @endcode
        @par See also
        - GetType() - Use of object type enumeration.
        - GetObject() - Find object with faults enabled.
        */

            OpVar();

            /** See @ref OpVar() */
            OpVar( const Object & );

            /** See @ref OpVar() */
            OpVar( const OpVar & );

            /** See @ref OpVar() */
            explicit OpVar( const MagicVar & );

            /** See @ref OpVar() */
            OpVar( const StringS & );

            /** See @ref OpVar() */
            OpVar( const char * );

            /** See @ref OpVar() */
            ~OpVar();

            /** See @ref OpVar() */
            OpVar & operator= ( const Object & );

            /** See @ref OpVar() */
            OpVar & operator= ( const OpVar & );

            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

        /**
        @par Synopsis
        - OpDirectionS myOpVarDir = myOpVar.GetDirection()
        @par Description
        
        The GetDirection method returns the configured direction of the
        OpVar, either input or output.
         
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ #OP_DIRECTION enumerated: #OPVAR_INPUT #OPVAR_OUTPUT }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        @par Examples
        @code
OpDirectionS dir = var1.GetDirection();
if (dir == OPVAR_OUTPUT) {
}
        @endcode
        @par See also
        - SetDirection() - change direction configuration of OpVar.
        */
        
                    OpDirectionS GetDirection() const;
        
        /**
        @par Synopsis
        - myOpVar.SetDirection(Dir);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ OpDirectionS Dir }
             @cell{ I }
             @cell{ One of: #OPVAR_INPUT #OPVAR_OUTPUT }
          @endrow
        @endtable
        @par Description
                  
        The SetDirection method is used to update the configured
        direction of an OpVar object, either input or output.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Dir }
             @cell{ #OP_DIRECTION enumerated: #OPVAR_INPUT #OPVAR_OUTPUT }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0002 - Invalid parameter
        @par Examples
        @code
var1.SetDirection(OPVAR_INPUT);
        @endcode
        @par See also
        - GetDirection() - read current setting of direction on OpVar.
        */
        
        
                    void         SetDirection( const OpDirectionS& Dir );
        
        /**
        @par Synopsis
        - OpModeS myMode = myOpVar.GetMode();
        @par Description
                
        The GetMode method returns the configured mode of an OpVar
        object, either production or engineering.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ #OP_MODE enumerated: #OPVAR_PROD #OPVAR_ENG }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        @par Examples
        @code
OPMODES mode = var1.GetMode();
if (mode == OPVAR_ENG) {
}
        @endcode
        @par See also
        - SetMode() - change configured mode of OpVar.
        */
        
        
                    OpModeS GetMode() const;
        /**
        @par Synopsis
        - myOpVar.SetMode(Mode);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ OpModeS Mode }
             @cell{ I }
             @cell{ One of: #OPVAR_PROD #OPVAR_ENG }
          @endrow
        @endtable
        @par Description
         
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Mode }
             @cell{ #OP_MODE enumerated: #OPVAR_PROD #OPVAR_ENG }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0002 - Invalid parameter
        @par Examples
        @code
var1.SetMode(OPVAR_PROD);
        @endcode
        @par See also
        - GetMode() - read configured mode of OpVar.
        */
        
        
        
                    void    SetMode( const OpModeS& Mode );
        
        /**
        @par Synopsis
        - Expression myExpr = myOpVar.GetContent();
        
        @par Description
                
        The GetContent method will return the expression object inside
        the OpVar object. Use the services of the Expression object to view the input
        string or the resolved value of the expression.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Valid Expression object or UTL_VOID upon an error. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        @par Examples
        @code
const Expression expr1 = var1.GetContent();
if ((expr1.GetType() == SV_BOOL) && (expr1.GetBoolValue() == true)) {
}
        @endcode
        @par See also
        - SetContent() - change content of OpVar.
        - Expression object - various services.
        */
        
        
                    Expression GetContent() const;
        
        /**
        @par Synopsis
        - myOpVar.SetContent(Value);
        - myOpVar.SetContent(Str);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ Expression Value }
             @cell{ I }
             @cell{ Valid Expression object reference. }
          @endrow
          @startrow
             @cell{ StringS Str }
             @cell{ I }
             @cell{ Valid StringS variable. }
          @endrow
        @endtable
        @par Description
                  
        The SetContent method is used to update the content of an OpVar.
        The method will optionally take an Expression object or an expression string as
        input.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ An Expression object that can be formatted to be equal to any of the expression compatible structured variable types. }
          @endrow
          @startrow
             @cell{ Str }
             @cell{ A string to be used as the expression string input. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0002 - Invalid parameter
        @par Examples
        @code
void SetOpVar(OpVar OpVar_name, const StringS value) {
    OpVar_name.SetContent(value);
}
        @endcode
        @par See also
        - GetContent() - read content of OpVar.
        - Expression object - various services.
        */ 
        
                    void SetContent( const Expression& Value );
        
                    /** See @ref SetContent() */            
                    void SetContent( const StringS& Str );
        
        /**
        @par Synopsis
        - OpVar myOpVar = OpVar::Find(Name);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS Name }
             @cell{ I }
             @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
          @endrow
        @endtable
        @par Description
                  
        The Find static method is used to look up a Unison OpVar
        based on a specified name.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ Name of Unison Parameter to look up in the form of a StringS structured variable. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Variable of type Parameter which will be either invalid or a valid reference to the requested Parameter. If the Name parameter matches a Unison object of a different type than Parameter\, an invalid object reference will be returned. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        No errors apply.
        @par Examples
        @code
Parameter param1 = Parameter::Find("VCC");
        @endcode
        @par See also
        - FindObject() - Look up of an existing object by name.
        */
        
        
                    static OpVar Find( const StringS & ); // finds an object by name
                    
                    
        
                    /** See @ref Find() */            
                    static OpVar Find( const char * );    // finds an object by name
        
        /**
        @par Synopsis 
        - OpVar myOpVar = myOpVar.Create();
        - OpVar myOpVar = myOpVar.Create(Name); 
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS Name }
             @cell{ I }
             @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
          @endrow
        @endtable
        @par Description
                  
        The Create method is used to create an OpVar in the role of
        support object, optionally based on a specified name. Any Unison object
        created as a result of this function will not be saved in the program ASCII
        source.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ Optional name of OpVar to create in the form of a StringS structured variable. If the Name parameter is not supplied the Unison version of the object will be created as a temporary and automatically deleted once the OpVar variable goes out of scope. If the name is supplied\, the Unison OpVar object will not be automatically deleted so it can be found later. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Variable of type OpVar which will be either invalid or a valid reference to the requested OpVar. If any error occurs in the creation due to the input parameters\, an invalid object reference will be returned. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0012 - String already in use.
        @par Examples
        @code
OpVar src = OpVar::Find("MyOpVar");
if (src == UTL_VOID)
 src = OpVar::Create("MyOpVar");
        @endcode
        @par See also
        - Find() - Look up of an existing OpVar by name.
        - DeleteObject() - Delete a support object.
        */
        
        
                    static OpVar Create(); // create an anonymous object
                    
                    /** See @ref Create() */    
                    static OpVar Create( const StringS & ); // create a named object
                    
                    /** See @ref Create() */    
                    static OpVar Create( const char * );    // create a named object


        private:
    };

    // FUNCTION DECLARATION ****************************************************
    OpVar CreateOpVar();
    OpVar CreateOpVar( const StringS & );
    OpVar CreateOpVar( const char* );
    /** @} end OpVar*/

} // namespace UTL
//------------------------------------------------------------------------------

