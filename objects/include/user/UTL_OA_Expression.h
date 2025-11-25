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
    /** @file
    @brief Defines @ref ExpressionAPIs "Expression" object APIs */
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************
    /** @brief Struct used for GetAttributes() of Expression objects */
    struct ExprAttributeInfo
    {    
	bool IsJammed;           /**< Expression is Jammed. */
	bool IsVolatile;         /**< Expression will re-evaluate each read. */
	bool HasBadString;       /**< Input string was invalid. */
	bool IsRTV;              /**< Expression is run time variant. */
	bool IsOutput;           /**< Expression is an output expression. */
	bool IsSystemDefined;    /**< System software defined expression. */
	bool IsMultiValued;      /**< Multi valued (multisite) expression. */
	bool HasFixedType;       /**< Expression type has been fixed. */
    };

    //--------------------------------------------------------------------------
    /** @brief Defines @ref ExpressionAPIs "Expression" object used for tool cell expressions */
    class Expression : public Object
    {
        /** @defgroup ExpressionAPIs Expression
        @{
        @ingroup ObjectAccess
        @par Description
                
        The Expression object is a reference to an instance of the
        Unison Expr as programmed by most of the Unison GUI tools. The Expression
        object provides access to the parameters of the Expression object for read and
        situational modification. The Expression object is unique in that it has its
        own name space that is separate from the Unison object name space. For
        consistency sake, finding, creating, and deleting an Expression object is
        presented in the same manner as the Unison objects. Expressions
        can be viewed using the 
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_ExprTool">Expression Tool</a>.
        Further help on expressions can be found in the help section on
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Objects_and_Expressions&topic=section_Expressions">Test Program Expressions</a>.
        
                
        @par Instantiation
                
        The Expression object is both an access and a support object,
        and can be created and deleted by the user.
        */
        public:
            /**
            Initialization constructor and operator equal
            @par Synopsis
	    
            - Expression myExpression(Str);
            - Expression myExpression = Str;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Str }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The string initialization constructor and operator equal string
            method are supplied as a convenient way to lookup an expression by name. If the
            expression is not found they will fault, forcing the developer to fix the
            situation.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison expression look up in the form of a StringS structured variable. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0013 - Object not found.
            @par Examples
            @code
            Expression ee1 = "VCC.Typ.HighStress";
            ee1 = "VCC.Max.HighStress";
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Expression();
	    /** See @ref Expression() */
            Expression( const Object & );
	    /** See @ref Expression() */
            Expression( const Expression & );
	    /** See @ref Expression() */
            explicit Expression( const MagicVar & );
	    /** See @ref Expression() */
            Expression( const StringS & ); // given expression string, not name
	    /** See @ref Expression() */
            Expression( const char * );    // given expression string, not name
            ~Expression();

	    /** See @ref Expression() */
            Expression & operator= ( const Object & );
	    /** See @ref Expression() */
            Expression & operator= ( const Expression & );
	    /** See @ref Expression() */
            Expression & operator= ( const MagicVar & );
	    /** See @ref Expression() */
            Expression & operator= ( const StringS & );
	    /** See @ref Expression() */
            Expression & operator= ( const char * );

            /**
            @par Synopsis
	    
            - StringS myExprStr = myExpression.GetInputString ();
                    
            @par Description
	    
            The GetInputString method returns a copy of the string that the
            user input into the expression. This is typically the string that is shown in
            an expression cell when the tool display setting is set to Expression.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell 
                    StringS variable representing input of expression. It is possible that an expression 
                    value was derived from the Jam mechanism and that the input string is empty or in conflict with the value. 
                 @endcell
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
            StringS user_input = ee1.GetInputString();
            @endcode
            @par See also
            - GetDisplayString() method - get the displayed value string.
            */
            StringS GetInputString() const;
            /**
            @par Synopsis
            
            - StringS GetName ();
            
            @par Description
                    
            The GetName() method returns the name of the expression if one exists, #UTL_VOID otherwise.
            An Expression created on-the-fly, such as Expression("1V + 2V")
            won't have a name. An Expression created using Expression::Create("Name")
            will have the name "Unison.Name". An Expression based on another
            Expression, such as Expression("Test1.Block1.ChangeVoltage") will use the
            name from that expression, and GetName() will return "Test1.Block1.ChangeVoltage".
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell 
                    StringS variable representing the name of the expression. #UTL_VOID is returned
                    if there is no name.
                 @endcell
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
            StringS name = ee1.GetName();
            @endcode
            @par See also
            - Find() method - find an expression by name
            - Create() method - create a new expression by name
            */
            StringS GetName() const;
            /**
            @par Synopsis
            
            - StringS myExprStr = myExpression.GetDisplayString ();
            - StringS myExprStr = myExpression.GetDisplayString (Site);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ SITE Site }
                 @cell{ I }
                 @cell{ A value between SITE_1 and the value returned from the GetLargestSite method of the LoadedSites or the present program. }
              @endrow
            @endtable
            @par Description
                      
            The GetDisplayString method returns the formatted display string
            for the expression. This is typically the string that is shown in an expression
            cell when the tool display setting is set to Value (site specific access) or
            MultiValue.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS variable containing the formatted string. If the expression is empty the string will be empty. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0015 - Invalid site.
            @par Examples
            @code
            StringS display_value = ee1.GetDisplayString();
            @endcode
            @par See also
            - GetInputString() method - read expression input string.
            */
            StringS GetDisplayString() const;
   	    /** See @ref GetDisplayString() */
            StringS GetDisplayString( SITE Site ) const;

            /**
            @par Synopsis
	    
            - VarTypeS myExprType = myExpression.GetType ();
            @par Description
                    
            The GetType method returns the structured variable type that
            matches the expression type. This method is required to figure out the form of
            the value returned from the GetValue() method.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                 #SV_TYPE enumeration:
                    - #SV_INT - Int variable.
                    - #SV_UINT - Unsigned variable.
                    - #SV_FLOAT - Float variable.
                    - #SV_BOOL - Bool variable.
                    - #SV_STRING - String variable.
                    - #SV_PIN - PinML object.
                    - #SV_ENUM - Enum variable. 
                 @endcell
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
            if (ee1.GetType() == SV_FLOAT) {
            }
            @endcode
            @par See also
            - GetValue() method - read the value from the expression.
            */
            VarTypeS GetType() const;
            /**
            @par Synopsis
	    
            - VarTypeS myExprConfig = myExpression.GetConfig ();
            @par Description
                    
            The GetConfig method returns the structured variable configuration that
            matches the expression type. This method is required to figure out the form of
            the value returned from the GetValue() method.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    #SV_CONFIG enumeration:
                    - #SV_CONFIG_NONE - Uninitialized configuration.
                    - #SV_SCALAR_S    - Scalar value, single site.
                    - #SV_SCALAR_M    - Scalar value, multisite capable.
                    - #SV_ARRAY_S1D   - One dimensional array, single site.
                    - #SV_ARRAY_M1D   - One dimensional array, multisite capable.
                    - #SV_ARRAY_S2D   - Two dimensional array, single site.
                    - #SV_ARRAY_M2D   - Two dimensional array, multisite capable.
                    - #SV_ARRAY_S3D   - Three dimensional array, single site.
                    - #SV_ARRAY_M3D   - Three dimensional array, multisite capable.
                    - #SV_LIST_S      - One dimensional list, single site.
                    - #SV_LIST_M      - One dimensional list, multisite capable.
                 @endcell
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
            if (ee1.GetConfig() == SV_SCALAR_S) {
            }
            @endcode
            @par See also
            - GetValue() method - read the value from the expression.
            - GetType() method - get the structured variable type of the expression.
            */
            SV_CONFIG GetConfig() const;

            /**
            @par Synopsis
	    
            - ExprAttributeInfo myAttr = myExpression.GetAttributes ();
            @par Description
                    
            The GetAttributes method returns the expression attributes of
            the expression. The attributes describe the construction of the expression
            after it is parsed and used.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    Single site structure #ExprAttributeInfo:
                    - bool IsJammed - expression is Jammed.
                    - bool IsVolatile - expression will re-evaluate each time read.
                    - bool HasBadString - input string was invalid.
                    - bool IsRTV - expression is run time variant.
                    - bool IsOutput - expression is an output expression.
                    - bool IsSystemDefined - system software defined expression.
                    - bool IsMultiValued - multi valued (multisite) expression.
                    - bool HasFixedType - expression type has been fixed. 
                 @endcell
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
            ExprAttributeInfo info = ee1.GetAttributes();
            if (info.IsOutput) {
            }
            @endcode
            @par See also
            - GetValue() method - read the value from the expression
            */
            ExprAttributeInfo GetAttributes() const;

            /**
            @par Synopsis
	    
            - StringS myUnits = myExpression.GetUnits ();
            @par Description
                    
            The GetUnits method returns the unit string inferred from the
            expression. This field is valuable for Float based expressions where it will indicate
            if the expression is volts ("V"), current ("A"), time ("s"), or frequency
            ("Hz") for example.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS variable representing the units or an empty string if the units are not assigned or are not applicable to the expression type. }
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
            if (ee1.GetType() == SV_FLOAT) {
              FloatM value = (FloatM) ee1.GetValue();
              value.SetUnits(ee1.GetUnits());
            }
            @endcode
            @par See also
            - GetValue() method - read the value from the expression.
            - GetType() method - read the variable type from the expression.
            */
            StringS GetUnits() const;
            /**
            @par Synopsis
	    
            - bool same = myExpression.SameComposition (Other);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const Expression &Other }
                 @cell{ I }
                 @cell{ Valid Expression object. }
              @endrow
            @endtable
            @par Description
                      
            The SameComposition method will return true when this expression
            and the specified expression are composed the same through their
            ancestors. This routine has some overhead because it will look
            through its ancestors and check that each of them also result in
            the same composition. The routine considers reference of the same
            Spec parameter as equal. This routine will also indicate true when
            the string is the same but that comparison can be done faster by
            comparing the strings directly. This routine is provided for complex
            expressions such as the timing relationships on the WaveformTable or
            Timeset objects. It should be noted that this routine is used by the
            system software for optimization. It should also be noted that this
            routine will return false if the two expressions do not have the same
            order or associative rules.@newline
            This method will fault if called on an invalid expression but will
            return false if the specified expression is invalid.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool variable indicating if the expression is composed the same or not. }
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
            if (ee1.SameComposition(ee2) == true) {
            }
            @endcode
            @par See also
            - GetStringValue() method - Get input string for expression.
            */
            bool SameComposition(const Expression &other) const;
            /**
            @par Synopsis
	    
            - BoolS isRTV = myExpression.GetRuntimeVariant ();
            @par Description
                    
            The GetRuntimeVariant method returns a status within the present
            Spec context (Category and Mask) on if the expression is considered run time
            variant. If the expression is not variant by construction (volatile in nature)
            but refers to Spec parameters, it is possible that the expression is variant
            with one Mask or Category selection and invariant with another. This method is
            supplied to determine the condition under the present context.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ BoolS variable indicating if the expression is variant (true) or not. }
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
            if (ee1.GetRuntimeVariant() == true) {
            }
            @endcode
            @par See also
            - SetRuntimeVariant() method - setting the expression variant.
            */
            BoolS GetRuntimeVariant() const;
            /**
            @par Synopsis
	    
            - myExpression.SetRuntimeVariant ();
            @par Description
                    
            The SetRuntimeVariant method is used to mark an expression as
            RTV so it does not get handled as a constant or run time invariant expression.
            @newline
            All Unison expressions can be put into one of three
            categories, constant, invariant, or variant. A volatile expression is volatile
            by definition. A constant expression is an expression that does not change
            value during the execution of a program. An invariant expression is an
            expression that does not change value during the execution of a node of the
            Flow and resolves to the same value every time that node is executed. An
            expression usually becomes invariant when it references a Spec parameter which
            through the Category and Mask assignments points to a constant expression
            within the Parameter object. A variant expression is an expression that changes
            during execution or can be different from execution to execution.
            @newline
            There are features within the Unison run time software that
            attempts to optimize program execution. These features take advantage of
            constant and invariant expressions to read the value a single time and cache it
            for fast re-execution. These features handle variant expressions in the most
            efficient manner possible but invariant expressions are typically slower in
            execution than constant or invariant expressions. Conversely these optimization
            features have dirty systems that determine when a constant or invariant
            expression changes (assumed due to user incremental edits) and rebuilds the
            optimization as needed.
            @newline
            The problem is that rebuilding an optimization takes significant
            time. The Expression object gives the user the ability to modify an expression.
            If that modification is a one time or very occasional change it makes sense to
            leave the expression in the optimized state. If the modification is repetitive
            the user should mark the expression as variant so it is removed from the
            optimization opportunities.
            @newline
            This choice is very complex and should be made carefully or
            measured for overall performance. The best solution is to not use the Expression
            object to change an expression that originates from Unison.
            @par Context
            Not context dependent.
            @par Restrictions
            This method will not work on Pin expressions that originated in
            Unison.
            @par Errors
            - ERR0010 - Invalid object
            @par Examples
            @code
            ee1.SetRuntimeVariant();
            @endcode
            @par See also
            - SetValue() method - modifying an expression value.
            */
            void  SetRuntimeVariant();
            /**
            @par Synopsis
	    
            - BasicVar myValue = myExpression.GetValue ();
            - FloatM myValue = myExpression.GetFloatValue ();
            - IntM myValue = myExpression.GetIntValue ();
            - BoolM myValue = myExpression.GetBoolValue ();
            - PinML myValue = myExpression.GetPinValue ();
            - StringM myValue = myExpression.GetStringValue ();
            @par Description
                    
            The GetValue method will return a variable representing the
            value of the expression. Common variable type methods are provided for when the
            user knows the variable type. Casting from the BasicVar to the other types is
            provided through the BasicVar. 
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ BasicVar or specific variable type based on usage. If using the type specific interface when the expression does not match the interface type the method will error. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0014 - Object does not match specified type.
            @par Examples
            @code
            if (ee1.GetType() == SV_FLOAT) {
              FloatM value = ee1.GetFloatValue();
            }
            @endcode
            @par See also
            - GetType() method - read the variable type from the expression.
            */
            BasicVar GetValue() const;
  	    /** See @ref GetValue() */
            FloatM   GetFloatValue() const;
  	    /** See @ref GetValue() */
            IntM     GetIntValue() const;
  	    /** See @ref GetValue() */
            BoolM    GetBoolValue() const;
  	    /** See @ref GetValue() */
            PinML    GetPinValue() const;
  	    /** See @ref GetValue() */
            StringM  GetStringValue() const;

            /**
            @par Synopsis
            
            - bool successful = myExpression.SetValue (Str);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const StringS Str }
                 @cell{ I }
                 @cell{ Valid expression input string. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ Success status bool }
              @endrow
            @endtable
            @par Description
                      
            The SetValue method provides the user with the mechanism to
            modify the value of an expression. If the Expression was locally created this
            method should be safe. If the expression was created by Unison then caution
            should be taken before using this method. Misuse of this method can cause the
            program to fault or cause the program execution to slow down.
                      
            For modifying the values of the Lot Information, for example, use
            @ref TestProgram::SetLotInfo() "TestProg.SetLotInfo()"
            instead.
           
            The SetValue method, which changes the input string of the
            expression, gives full control of the expression to the user. But caution should
            be taken when modifying expressions with descendants in that it will possible
            to start a cascading set of expression errors when changing expression types or
            units.
            
            The string that is passed in to SetValue is evaluated by the expression processor.
            An error is provoked if it does not evaluate to a valid expression.
            If the intent is to enter a literal string, it must be enclosed in
            single quotes (apostrophes), such as 
            @code
            myExpr.SetValue("'MyLiteralTextValue'");
            @endcode
                    
            @newline
            All Unison expressions can be put into one of three
            categories, constant, invariant, or variant. A volatile expression is volatile
            by definition. A constant expression is an expression that does not change
            value during the execution of a program. An invariant expression is an
            expression that does not change value during the execution of a node of the
            Flow and resolves to the same value every time that node is executed. An
            expression usually becomes invariant when it references a Spec parameter which
            through the Category and Mask assignments points to a constant expression
            within the Parameter object. An invariant expression is an expression that
            changes during execution or can be different from execution to execution.
            There are features within the Unison run time software that
            attempts to optimize program execution. These features take advantage of
            constant and invariant expressions to read the value a single time and cache it
            for fast re-execution. These features handle variant expressions is the most
            efficient manner possible but invariant expressions are typically slower in
            execution than constant or invariant expressions. Conversely these optimization
            features have dirty systems that determine when a constant or invariant
            expression changed (assumed due to user incremental edits) and rebuild the
            optimization as needed.
            @newline
            The problem is that rebuilding an optimization takes
            significantly time. The Expression object gives the user the ability to modify
            an expression. If that modification is a one time or very occasional change it
            makes sense to leave the expression in the optimized state. If the modification
            is repetitive the user should mark the expression as variant so it is removed
            from the optimization opportunities.
            @newline
            This choice is very complex and should be made carefully or
            measured for overall performance. The best solution is to not use the Expression
            object to change an expression that originates from Unison.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Str }
                 @cell{ Input string for an expression. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Bool value indicating the expression was successfully changed. }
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
            
            Suppose we have two Output Operator Variables, named
            MyLotName and MyPartName:
            @code
Expression myLotExpr("MyLotName");
myLotExpr.SetValue("TestProgData.LotId"); // set OpVar to the LotId
Expression myExpr("MyPartName");
myExpr.SetValue("'XYZ505'");              // set OpVar to XYZ505

            @endcode
            @par See also
            - GetValue() method - read the value from the expression.
            - SetRuntimeVariant() method - marking the expression as variant.
            */
            bool SetValue( const StringS& Str );
	    /** See @ref SetValue(const StringS&) */
            bool SetValue( const char *Str );

            /**
            @par Synopsis
            
            - bool successful = myExpression.SetValue (Str);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const StringM Str }
                 @cell{ I }
                 @cell{ Valid per-site expression input string. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O }
                 @cell{ Success status bool }
              @endrow
            @endtable
            @par Description

            The SetValue method provides the user with the mechanism to modify
            the multi-site value of an expression using the StringM parameter.
            See SetValue(const StringS&) for more information.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
StringM xcoords(2);
xcoords[SITE_2] = "4";
xcoords[SITE_3] = "6";
Exprssion("TestProgData.XWaferCoords").SetValue(xcoords);

            @endcode
            @par See also
            - GetValue() method - read the value from the expression.
            - SetValue(const StringS&) method
            */
            bool SetValue( const StringM& Str );

            /**
            @par Synopsis
	    
            - int myDescendentCount = myExpression.GetNumberOfDescendants ();
            @par Description
                    
            The GetNumberOfDescendants method returns the number of
            expressions that are directly referencing this expression.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer indicating the number of expressions directly referencing this expression. }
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
            int num_des = ee1.NumberOfDescendants();
            @endcode
            @par See also
            - GetDescendant() method - read an expression descendant.
            - GetNumberOfAncestors() method - number of ancestors.
            */
            int  GetNumberOfDescendants() const;
            /**
            @par Synopsis
	    
            - Expression myExprDescendents = myExpression.GetDescendant (DesIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int DesIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from the GetNumberOfDescendants method. }
              @endrow
            @endtable
            @par Description
                      
            The GetDescendant method returns a descendant expression based
            off the specified descendant index.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ DesIndex }
                 @cell{ Index into the array of expressions that directly reference this expression. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Expression object representing the descendant expression. }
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
            int num_des = ee1.NumberOfDescendants();
            for (int ii = 0; ii < num_des; ii++) {
              Expression ee = ee1.GetDescendant(ii);
            }
            @endcode
            @par See also
            - GetNumberOfDescendants() method - read number of descendant expressions.
            - GetAncestor() method - read an ancestor expression.
            */
            Expression GetDescendant( int DesIndex ) const;

            /**
            @par Synopsis
	    
            - int myExprAncestorCount = myExpression.GetNumberOfAncestors ();
            
            @par Description
                    
            The GetNumberOfAncestors method returns the number of
            expressions that this expression is directly referencing.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer indicating the number of expressions this expression is directly referencing. }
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
            int num_anc = ee1.NumberOfAncestors();
            @endcode
            @par See also
            - GetAncestor() method - read an ancestor expression.
            - GetNumberOfDescendants() method - read number of descendant expressions.
            */
            int GetNumberOfAncestors() const;
            /**
            @par Synopsis
            
            - Expression myExprAncestor = myExpression.GetAncestor (AncIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int AncIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from the GetNumberOfAncestors method. }
              @endrow
            @endtable
            @par Description
                      
            The GetAncestor method returns a ancestor expression based off
            the specified ancestor index. An ancestor is an expression that this expression
            directly references.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ AncIndex }
                 @cell{ Index into the array of expressions that this expression directly references. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Expression object representing the ancestor expression. }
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
            int num_anc = ee1.NumberOfAncestors();
            for (int ii = 0; ii < num_anc; ii++) {
              Expression ee = ee1.GetAncestor(ii);
            }
            @endcode
            @par See also
            - GetNumberOfAncestors() method - number of ancestors.
            - GetDescendant() method - read an expression descendant.
            */
            Expression GetAncestor( int AncIndex ) const;

            /**
            @par Synopsis
            
            - bool myExprDefined = Expression::IsEnumTypeDefined(Name)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Valid string with at least one valid character representing the Expression Enum type name to test for. }
              @endrow
            @endtable
            @par Description
                      
            The IsEnumTypeDefined method will test to see if an Expression Enum type is already
            installed in the test program. If not the method will return false.

            This is a static (global) method that is part of a set of methods for creating
            Expression enums within the software. This set of methods is very rarely needed.
            Expression enums are created automatically for any enums that are used in any
            APIs that can be directly called from the TestTool test block Exec cell and
            appear in its finder. This set of methods is only required when you need to add
            to the Expression processor enums that are not added automatically.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of the enumeration type. If the string is invalid (UTL_VOID) or if the string is not at least one character long the method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ If the Enum type is already defined the method will return true. Otherwise the method will return false. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0002 - Invalid parameter
            @par Examples
                      
            @code
if (Expression::IsEnumTypeDefined("MyEnum1") == false) {
    if (Expression::CreateEnumType("MyEnum1", 3)) {
        Expression::AddEnumValue("MyEnum1", "Element1", 0);
        Expression::AddEnumValue("MyEnum1", "Element2", 1);
        Expression::AddEnumValue("MyEnum1", "Element3", 2);
    }
}
            @endcode
            @par See also
                    
            - CreateEnumType() method - create a user Enum type.
            - AddEnumValue() method - add a user Enum value to specified type.
            - GetEnumValue() method - look up the value of a specified Enum string.
            */
            static bool IsEnumTypeDefined(const StringS &Name);			// will return true if type is already defined

            /**
            @par Synopsis
            
            - int myEnumValue = Expression::GetEnumValue(EnumStr)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS EnumStr }
                 @cell{ I }
                 @cell{ Valid string with format of &lt;Enum Type&gt;:&lt;Element Name&gt; and each part is at least one character. }
              @endrow
            @endtable
            @par Description
                      
            The GetEnumValue method will return the integer value of the specified Enum string. This
            will return the value of both user and system defined enumerations. The Enum string must
            be the same as defined in the Expression syntax which is the type name separated from the
            element name by a colon. If the Enum is not found the method will return a negative one.

            This is a static (global) method that is part of a set of methods for creating
            Expression enums within the software. This set of methods is very rarely needed.
            Expression enums are created automatically for any enums that are used in any
            APIs that can be directly called from the TestTool test block Exec cell and
            appear in its finder. This set of methods is only required when you need to add
            to the Expression processor enums that are not added automatically.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ElemStr }
                 @cell{ If the string is invalid (UTL_VOID) or if the type or element is not at least one character long the method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Assigned integer value of the Enum element or negative one. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0002 - Invalid parameter
            @par Examples
            
            @code
int element_val = Expression::GetEnumValue("MyEnum1:Element2");
            @endcode
            @par See also

            - IsEnumTypeDefined() method - See if Enum type is defined.
            - AddEnumValue() method - add a user Enum value to specified type.
            - CreateEnumType() method - create a user Enum type.
            */
            static int GetEnumValue(const StringS &EnumStr);			// will return -1 if Type or Value is not defined

            /**
            @par Synopsis
            
            - bool successful = Expression::CreateEnumType(Name, NumElems)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Valid string with at least one valid character representing the Expression Enum type name to test for. }
              @endrow
              @startrow
                 @cell{ StringS NumElems }
                 @cell{ I }
                 @cell{ Integer value greater than one. }
              @endrow
            @endtable
            @par Description
                      
            The CreateEnumType method will create a user defined Enum type in the Expression by the
            specified name. The method will return false if the type name is already defined.

            This is a static (global) method that is part of a set of methods for creating
            Expression enums within the software. This set of methods is very rarely needed.
            Expression enums are created automatically for any enums that are used in any
            APIs that can be directly called from the TestTool test block Exec cell and
            appear in its finder. This set of methods is only required when you need to add
            to the Expression processor enums that are not added automatically.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of the enumeration type. If the string is invalid (UTL_VOID) or if the string is not at least one character long the method will fault. }
              @endrow
              @startrow
                 @cell{ NumElems }
                 @cell{ Number of elements that the enumeration type will have. If the number is less than one the method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ If the Enum type is created by this action the method will return true. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0002 - Invalid parameter
            @par Examples
                      
            @code
if (Expression::IsEnumTypeDefined("MyEnum1") == false) {
    if (Expression::CreateEnumType("MyEnum1", 3)) {
        Expression::AddEnumValue("MyEnum1", "Element1", 0);
        Expression::AddEnumValue("MyEnum1", "Element2", 1);
        Expression::AddEnumValue("MyEnum1", "Element3", 2);
    }
}
            @endcode
            @par See also
                    
            - IsEnumTypeDefined() method - See if Enum type is defined.
            - AddEnumValue() method - add a user Enum value to specified type.
            - GetEnumValue() method - look up the value of a specified Enum string.
            */
            static bool CreateEnumType(const StringS &Name, int NumElems);	// will return true if type is created by this action

            /**
            @par Synopsis
            
            - bool successful = Expression::AddEnumValue(Name, ElemName, Value)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Valid user level Enum type name. }
              @endrow
              @startrow
                 @cell{ StringS ElemName }
                 @cell{ I }
                 @cell{ Valid string with at least one character. }
              @endrow
              @startrow
                 @cell{ IntS Value }
                 @cell{ I }
                 @cell{ Integer value. }
              @endrow
            @endtable
            @par Description
                      
            The AddEnumValue method is used to add an element to the specified user defined Enum 
            type. If the specified Enum type is a system defined Enum the method will fault. The
            specified element name will be the name of the element in the Expression syntax. The
            specified element value will be the integer value of the element in the Expression.

            This is a static (global) method that is part of a set of methods for creating
            Expression enums within the software. This set of methods is very rarely needed.
            Expression enums are created automatically for any enums that are used in any
            APIs that can be directly called from the TestTool test block Exec cell and
            appear in its finder. This set of methods is only required when you need to add
            to the Expression processor enums that are not added automatically.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of the enumeration type. If the type is not defined or is a system defined Enum the method will fault. }
              @endrow
              @startrow
                 @cell{ ElemName }
                 @cell{ Name of the enumeration element. If the element name is not valid the method will fault. }
              @endrow
              @startrow
                 @cell{ Value }
                 @cell{ Any integer value. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ If the element is created by this action the method will return true. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            Cannot be used on a system defined Enum.
            @par Errors
            - ERR0002 - Invalid parameter
            @par Examples
                      
            @code
if (Expression::IsEnumTypeDefined("MyEnum1") == false) {
    if (Expression::CreateEnumType("MyEnum1", 3)) {
        Expression::AddEnumValue("MyEnum1", "Element1", 0);
        Expression::AddEnumValue("MyEnum1", "Element2", 1);
        Expression::AddEnumValue("MyEnum1", "Element3", 2);
    }
}
            @endcode
            @par See also
                    
            - IsEnumTypeDefined() method - See if Enum type is defined.
            - CreateEnumType() method - create a user Enum type.
            - GetEnumValue() method - look up the value of a specified Enum string.
            */
            static bool AddEnumValue(const StringS &Name, const StringS &ElemName, const IntS &Value);		// will return trye if value is created by this action

            /**
            @par Synopsis
	    
            - Expression myExpression = Expression::Find(Name);
            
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
                      
            The Find static method is used to look up a Unison Expr based
            on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Expr to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    Variable of type Expression which will be either invalid or a valid reference 
                    to the requested Expr. If the Name parameter matches a Unison object of a different type 
                    than Expr, an invalid object reference will be returned.
                 @endcell 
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
            Expression ee1 = Expression::Find("VCC.Typ.HighStress"); 
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static Expression Find( const StringS & ); // finds an expression by name
	    /** See @ref Find() */
            static Expression Find( const char * );    // finds an expression by name

            /**
            @par Synopsis 
	    
            - Expression myExpression = Expression::Create();
            - Expression myExpression = Expression::Create (Name); 
            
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
                      
            The Create method is used to create an Expression in the role of
            support object, optionally based on a specified name. Any Unison object
            created as a result of this function will not be saved in the program ASCII
            source.
            @note All named expressions that are created will be created in
            the scope of a global object called Global so the real name of the expression
            will be "Global.<name>".
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @startcell
                    Optional name of Expression to create in the form of a StringS structured variable. 
                    If the Name parameter is not supplied the Unison version of the object will be created as a 
                    temporary and automatically deleted once the Expression variable goes out of scope. 
                    If the name is supplied, the Unison Expr object will not be automatically deleted 
                    so it can be found later.
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    Variable of type Expression which will be either invalid or a valid reference to the 
                    requested Expr. If any error occurs in the creation due to the input parameters, an invalid 
                    object reference will be returned.
                 @endcell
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
            Expression ee1 = Expression::Create();
            @endcode
            @par See also
            - FindExpression() function - Look up of an existing Expression by name.
            - DeleteObject() function - Delete a support object.
            */
            static Expression Create(); // create an empty expression
  	    /** See @ref Create() */
            static Expression Create( const StringS & ); // create with given expression
  	    /** See @ref Create() */
            static Expression Create( const char * );    // create with given expression

        private:
        /** @} */
    };

    // FUNCTION DECLARATION ****************************************************
    /**
    @par Synopsis 
    
    - Expression myExpression = CreateExpression ();
    - Expression myExpression = CreateExpression (Name); 
    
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
              
    The CreateExpression method is used to create an Expression in the role of
    support object, optionally based on a specified name. Any Unison object
    created as a result of this function will not be saved in the program ASCII
    source.
    @note All named expressions that are created will be created in
    the scope of a global object called Global so the real name of the expression
    will be "Global.<name>".
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @startcell
            Optional name of Expression to create in the form of a StringS structured variable. 
            If the Name parameter is not supplied the Unison version of the object will be created as a 
            temporary and automatically deleted once the Expression variable goes out of scope. 
            If the name is supplied, the Unison Expr object will not be automatically deleted 
            so it can be found later.
         @endcell
      @endrow
      @startrow
         @cell{ Return }
         @startcell
            Variable of type Expression which will be either invalid or a valid reference to the 
            requested Expr. If any error occurs in the creation due to the input parameters, an invalid 
            object reference will be returned.
         @endcell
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
    Expression ee1 = CreateExpression();
    @endcode
    @par See also
    - FindExpression() function - Look up of an existing Expression by name.
    - DeleteObject() function - Delete a support object.
    */
    Expression CreateExpression();
    /** See @ref CreateExpression() */
    Expression CreateExpression( const StringS & );
    /** See @ref CreateExpression() */
    Expression CreateExpression( const char* );
} // namespace UTL
//------------------------------------------------------------------------------

