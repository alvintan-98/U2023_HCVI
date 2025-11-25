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
    /** @file
    @brief Defines @ref ParameterAPIs "Parameter" object APIs */
    /** @defgroup ParameterAPIs Parameter
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Parameter object is a reference to an instance of the
    Unison Parameter object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_SpecTool">Spec Tool</a>.
             The Parameter object
    provides access to the parameters of the Parameter object for read and
    situational modification.
            
    @par Instantiation
    
    The Parameter object is a reference object. It is not possible
    to create or delete Parameter objects. Please use the SpecTool or the
    %Object tab in the TestTool browser to perform these operations.
    */
    // CONSTANT DECLARATION ****************************************************
    // CLASS DECLARATION *******************************************************
    /** @brief %Object used for Spec parameters */
    class Parameter : public Object
    {
        public:
            /**
            @par Synopsis
            
            - Parameter myParameter(Name);
            - Parameter myParameter = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will 
                        create from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The string initialization constructor and operator equal string
            method are supplied as a convenient way to lookup a Unison object by name.
            These services are functionally the same as the global GetObject() function. If
            the Unison object is not found they will fault, forcing the developer to fix
            the situation.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison object to look up in the form of a StringS 
                        structured variable. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors        
            - ERR0013 - %Object not found.        
            - ERR0014 - %Object does not match type.
            @par Examples
            @code
Parameter param1 = "VCC";
param1 = "VDD";
            @endcode
            @par See also        
            - Object::GetType - Use of object type enumeration.        
            - GetObject() function - Find object with faults enabled. 
            */
            Parameter();
            /** See @ref Parameter() */
            Parameter( const Object & );
            /** See @ref Parameter() */
            Parameter( const Parameter & );
            /** See @ref Parameter() */
            explicit Parameter( const MagicVar & );
            /** See @ref Parameter() */
            Parameter( const StringS & );
            /** See @ref Parameter() */
            Parameter( const char * );
            /** See @ref Parameter() */
            ~Parameter();

            /** See @ref Parameter() */
            Parameter & operator= ( const Object & );
            /** See @ref Parameter() */
            Parameter & operator= ( const Parameter & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            GetSpec
            @par Synopsis
            
            - Spec mySpec = myParameter.GetSpec ();
            
            @par Description
                    
            The GetSpec method is used to get the Spec object parent of the Parameter
            object. The Parameter object is created within a Spec object but it is possible
            for it to exist independent to the Spec object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Valid Spec object reference or an invalid object in rare cases. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
             - ERR0010 - Invalid object.
            @par Examples
            @code
Spec parent = param1.GetSpec();
            @endcode
            @par See also
            - Spec object - various services.
            - GetSpecIndex() method - Parameter index into parent Spec.
            */
            Spec     GetSpec() const;

            /**
            GetSpecIndex
            @par Synopsis
            
            - int myIndex = myParameter.GetSpecIndex ();
            
            @par Description
                    
            The GetSpecIndex method returns the Parameter objects index into
            its parent Spec object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value greater than or equal to zero. If the Parameter 
                        does not have a parent this method will return a negative one (-1). }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            @par Examples
            @code
int spec_index = param1.GetSpecIndex();
            @endcode
            @par See also
            - Spec object - various services.
            - GetSpec() method - get parent Spec object.
            */
            int      GetSpecIndex() const;

            /**
            @par Synopsis
            
            - VarTypeS myType = myParameter.GetType ();
            
            @par Description
                    
            The GetType method returns the structured variable type that
            matches the expression type or the Parameter object.
                     
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell #SV_TYPE enumeration:          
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
if (param1.GetType() == SV_FLOAT) {
}
            @endcode
            @par See also
            - GetUnits() method - get units assigned to Parameter.
            */
            VarTypeS GetType() const;

            /**
            @par Synopsis
            
            - StringS myUnits = myParameter.GetUnits ();
            
            @par Description
                    
            The GetUnits method returns the unit string inferred from the
            expression type of the Parameter object. This field is valuable for Float based
            expressions where it will indicate if the expression is volts ("V"), current
            ("A"), time ("s"), or frequency ("Hz") for example.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ String variable representing the units or an empty string if the 
                        units are not assigned or are not applicable to the expression type. }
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
if (param1.GetUnits() == "Hz") {
}
            @endcode
            @par See also
            - GetType() method - get type assigned to Parameter.
            */
            StringS  GetUnits() const;

            /**
            @par Synopsis
            
            - bool myTypeOK = myParameter.SetMeasureValue (Value);
            
            @par Description
                    
            The SetMeasureValue method is used to set a value into the Measure column of
            of the Parameter. This action is equivalent to using the assignment operator (->)
            in the expression syntax. The Measure column expression is an output expression
            which is runtime variant by design. The system software will optimize for RTV
            values to be faster than dynamically changing the expressions but they will be
            slower than a static or runtime invariant expression. For test program configuration
            it is advised to use the SetParameterValue method.
                    
            Not all Unison variable types are supported in expressions. This method 
            will return true if assignment is properly supported and false if the
            Value variable is not supported at this time.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ const BasicVar Value }
                 @cell{ BasicVar variable to be assigned to the Measure expression of the Parameter. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool value\, true indicates the variable type was supported. }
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
IntM value = my_measure_function(my_pin);
p1.SetMeasureValue(value);
            @endcode
            @par See also
            - GetExpression() method - get Expression from specified Parameter column.
            */
            bool SetMeasureValue(const BasicVar &Value);

            /**
            @par Synopsis
            
            - bool updateOK = myParameter.SetParameterValue (CatName, Type, Value);
            - bool updateOK = myParameter.SetParameterValue (CatNum, Type, Value);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ ParamMaskTypeS Type }
                 @cell{ I }
                 @startcell #PARAM_MASK_TYPE enumerated:          
                          - #PARAM_MIN - Min mask slot.          
                          - #PARAM_TYP - Typical mask slot.          
                          - #PARAM_MAX - Max mask slot.          
                 @endcell
              @endrow
              @startrow
                 @cell{ StringS CatName }
                 @cell{ I }
                 @cell{ StringS name of a valid Category. }
              @endrow
              @startrow
                 @cell{ int CatNum }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the parent Spec object's GetNumberOfCategories method. }
              @endrow
              @startrow
                 @cell{ StringS Value }
                 @cell{ I }
                 @cell{ Valid expression string. }
              @endrow
            @endtable
            @par Description
                      
            The SetParameterValue method is used to configure Parameter variables as part of
            test program configuration. To that end, this method will work only when executed
            within the OnLoad Flow execution. The Parameter values within the Category Min,
            Typ, and Max are input expressions (versus output expressions). Any change made
            to input expressions dynamically can cause severe test time and incremental issues.
 
            For values that need to change dynamically on a per execution basis use the 
            SetMeasureValue() method. 
            
            This method will return false if executed outside of the OnLoad Flow. Not all 
            Unison variable types are supported in expressions. This method will return 
            true if assignment is properly supported and false if the Value variable is 
            not supported at this time.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Type }
                 @startcell #PARAM_MASK_TYPE enumerated value indicating:<br> 
                              Global access method (Type parameter only):<br> 
                                 - #PARAM_MIN - Global Min Expression (Category only). 
                                 - #PARAM_TYP - Global Typ Expression (Category only). 
                                 - #PARAM_MAX - Global Max Expression (Category only). 
                                 - #PARAM_SELECTED - Overall selected Expression (Category and Mask). 
                                 - #PARAM_MEAS - Measure expression.<br> 
                         
                              Supported by this method: 
                                 - #PARAM_MIN - Min Expression on specified Category. 
                                 - #PARAM_TYP - Typ Expression on specified Category. 
                                 - #PARAM_MAX - Max Expression on specified Category. 
                 @endcell
              @endrow
              @startrow
                 @cell{ CatName }
                 @cell{ Valid Category name. If the name cannot be found the method will error. }
              @endrow
              @startrow
                 @cell{ CatNum }
                 @cell{ Valid Category index number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ const StringS Value }
                 @cell{ Expression string value for expression in specified cell. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ bool value\, true indicates the variable was updated. }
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
Parameter vcc("VCC");
vcc.SetParameterValue("LoStress", PARAM_TYP, "2.7V");
            @endcode
            @par See also
            - SetMeasureValue() method - update Measure value in Parameter.
            */
            bool SetParameterValue(const StringS& CatName, const ParamMaskTypeS& Type, const StringS &Value);
            /** See @ref SetParameterValue() */
            bool SetParameterValue(int CatNum, const ParamMaskTypeS& Type, const StringS &Value);

            /**
            @par Synopsis
            
            - Expression myExpr = myParameter.GetExpression (Type);
            - Expression myExpr = myParameter.GetExpression (CatName, Type);
            - Expression myExpr = myParameter.GetExpression (CatNum, Type);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ ParamMaskTypeS Type }
                 @cell{ I }
                 @startcell #PARAM_MASK_TYPE enumerated:          
                          - #PARAM_MIN - Min mask slot.          
                          - #PARAM_TYP - Typical mask slot.          
                          - #PARAM_MAX - Max mask slot.          
                          - #PARAM_SELECTED - Selected slot.          
                          - #PARAM_MEAS - Meas mask slot. 
                 @endcell
              @endrow
              @startrow
                 @cell{ StringS CatName }
                 @cell{ I }
                 @cell{ StringS name of a valid Category. }
              @endrow
              @startrow
                 @cell{ int CatNum }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the parent Spec object's GetNumberOfCategories method. }
              @endrow
            @endtable
            @par Description
                      
            The GetExpression method is used to read an Expression object
            out of a Parameter object. There are three variations of this method:
            The variation with just a ParamMaskTypeS parameter is used to
            access the global expressions of the overall Selected expression, the selected
            Min, Typ, and Max (through active Category), and the Measure expression.
                      
            The variations with a Category identifier (name or number) and a
            ParamMaskTypeS parameter is used to access information on a specified Category.
            In the case the #PARAM_SELECTED value indicates the Masked expression and the
            Min, Typ, and Max values are specific slots. The #PARAM_MEAS selection is not
            allowed on these variations.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Type }
                 @startcell #PARAM_MASK_TYPE enumerated value indicating:<br> 
                              Global access method (Type parameter only):<br> 
                                 - #PARAM_MIN - Global Min Expression (Category only). 
                                 - #PARAM_TYP - Global Typ Expression (Category only). 
                                 - #PARAM_MAX - Global Max Expression (Category only). 
                                 - #PARAM_SELECTED - Overall selected Expression (Category and Mask). 
                                 - #PARAM_MEAS - Measure expression.<br> 

                              Category specific access methods: 
                                 - #PARAM_MIN - Min Expression on specified Category. 
                                 - #PARAM_TYP - Typ Expression on specified Category. 
                                 - #PARAM_MAX - Max Expression on specified Category. 
                                 - #PARAM_SELECTED - Masked expression on specified Category. 
                 @endcell
              @endrow
              @startrow
                 @cell{ CatName }
                 @cell{ Valid Category name. If the name cannot be found the method will error. }
              @endrow
              @startrow
                 @cell{ CatNum }
                 @cell{ Valid Category index number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Expression object representing the expression on the specified cell. 
                        If the cell is empty an invalid object will be returned. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter
            @par Examples
            @code
Expression ee1 = param1.GetExpression(PARAM_SELECTED);
Expression ee2 = param1.GetExpression("HighStress", PARAM_TYP);
            @endcode
            @par See also
            - Expression object - various services.
            - Spec object - various services.
            */
            Expression GetExpression( const ParamMaskTypeS& Type ) const;

            /** See @ref GetExpression() */
            Expression GetExpression( const StringS&        CatName,
                                      const ParamMaskTypeS& Type ) const;
            /** See @ref GetExpression() */
            Expression GetExpression( int CatNum, const ParamMaskTypeS& Type ) const;

            /**
            @par Synopsis
            
            - Parameter myParameter = Parameter::Find (Name);
                                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create 
                        from a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The Find static method is used to look up a Unison Parameter
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Parameter to look up in the form of a StringS 
                        structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Parameter which will be either invalid or a 
                        valid reference to the requested Parameter. If the Name parameter 
                        matches a Unison object of a different type than Parameter\, 
                        an invalid object reference will be returned. }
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
            - FindObject() function - Look up of an existing object by name.
            */
            static Parameter Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static Parameter Find( const char * );    // finds an object by name


        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------

