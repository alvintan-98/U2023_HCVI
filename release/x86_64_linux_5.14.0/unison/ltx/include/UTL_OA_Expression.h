////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Expression.h
// Created: Tuesday January 29, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/29       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include <UnisonEnums.h>


// UTL namespace
namespace UTL
{

    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************
    struct ExprAttributeInfo
    {    
	bool IsJammed;           /* Expression is Jammed. */
	bool IsVolatile;         /* Expression will re-evaluate each read. */
	bool HasBadString;       /* Input string was invalid. */
	bool IsRTV;              /* Expression is run time variant. */
	bool IsOutput;           /* Expression is an output expression. */
	bool IsSystemDefined;    /* System software defined expression. */
	bool IsMultiValued;      /* Multi valued (multisite) expression. */
	bool HasFixedType;       /* Expression type has been fixed. */
    };

    //--------------------------------------------------------------------------
    class Expression : public Object
    {

        public:

            Expression();
            Expression( const Object & );
            Expression( const Expression & );
            explicit Expression( const MagicVar & );
            Expression( const StringS & ); // given expression string, not name
            Expression( const char * );    // given expression string, not name
            ~Expression();

            Expression & operator= ( const Object & );
            Expression & operator= ( const Expression & );
            Expression & operator= ( const MagicVar & );
            Expression & operator= ( const StringS & );
            Expression & operator= ( const char * );


            StringS GetInputString() const;

            StringS GetName() const;

            StringS GetDisplayString() const;
            StringS GetDisplayString( SITE Site ) const;


            VarTypeS GetType() const;

            SV_CONFIG GetConfig() const;


            ExprAttributeInfo GetAttributes() const;


            StringS GetUnits() const;

            bool SameComposition(const Expression &other) const;

            BoolS GetRuntimeVariant() const;

            void  SetRuntimeVariant();

            BasicVar GetValue() const;
            FloatM   GetFloatValue() const;
            IntM     GetIntValue() const;
            BoolM    GetBoolValue() const;
            PinML    GetPinValue() const;
            StringM  GetStringValue() const;


            bool SetValue( const StringS& Str );
            bool SetValue( const char *Str );


            bool SetValue( const StringM& Str );


            int  GetNumberOfDescendants() const;

            Expression GetDescendant( int DesIndex ) const;


            int GetNumberOfAncestors() const;

            Expression GetAncestor( int AncIndex ) const;


            static bool IsEnumTypeDefined(const StringS &Name);			// will return true if type is already defined


            static int GetEnumValue(const StringS &EnumStr);			// will return -1 if Type or Value is not defined


            static bool CreateEnumType(const StringS &Name, int NumElems);	// will return true if type is created by this action


            static bool AddEnumValue(const StringS &Name, const StringS &ElemName, const IntS &Value);		// will return trye if value is created by this action


            static Expression Find( const StringS & ); // finds an expression by name
            static Expression Find( const char * );    // finds an expression by name


            static Expression Create(); // create an empty expression
            static Expression Create( const StringS & ); // create with given expression
            static Expression Create( const char * );    // create with given expression

        private:
    };

    // FUNCTION DECLARATION ****************************************************

    Expression CreateExpression();
    Expression CreateExpression( const StringS & );
    Expression CreateExpression( const char* );
} // namespace UTL
//------------------------------------------------------------------------------

