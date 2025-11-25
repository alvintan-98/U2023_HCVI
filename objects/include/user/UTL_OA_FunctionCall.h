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
    /** @file
    @brief Defines @ref FunctionCallAPIs "FunctionCall" object APIs */
    /** @defgroup FunctionCallAPIs FunctionCall
    @{
    @ingroup ObjectAccess
    @par Description
            
    The FunctionCall object is a reference to an instance of the
    Unison FunctionCall object as programmed by the Unison 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_TestTool">Test Tool</a>
    FunctionCall Editor.
    The FunctionCall object provides access to the parameters of the FunctionCall
    object for read and situational modification.
            
    FunctionCall objects include the Unison function code and its
    argument values. These objects can be passed into other functions
    or into methods for execution. Also see       
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Unison_Test_Language&topic=section_FunctionTypes">Unison Function Types</a>.

    @par Instantiation
            
    The FunctionCall object is a reference object. It is not
    possible to create or delete FunctionCall objects. Please use the TestTool or
    the %Object tab in the TestTool browser to perform these operations.
    */
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************

    /** @brief %Object used for execution of Unison function calls */
    class FunctionCall : public Object
    {
        public:
            /**
            @par Synopsis
            - FunctionCall myFunctionCall(Name);
            - FunctionCall myFunctionCall = Name;
            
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
            FunctionCall fc1 = "SetRelays";
            fc1 = "SetContLevels";
            @endcode
            @par See also
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */

            FunctionCall();
            /** See @ref FunctionCall() */
            FunctionCall( const Object & );
            /** See @ref FunctionCall() */
            FunctionCall( const FunctionCall & );
            /** See @ref FunctionCall() */
            explicit FunctionCall( const MagicVar & );
            /** See @ref FunctionCall() */
            FunctionCall( const StringS & );
            /** See @ref FunctionCall() */
            FunctionCall( const char * );
            /** See @ref FunctionCall() */
            ~FunctionCall();

            /** See @ref FunctionCall() */
            FunctionCall & operator= ( const Object & );
            /** See @ref FunctionCall() */
            FunctionCall & operator= ( const FunctionCall & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            - StringS myExecName = myFunctionCall.GetExecName(); 
            @par Description
                    
            The GetExecName method returns the name of the function that is installed
            into the FunctionCall object.
                     
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ The name of the function that is installed into the FunctionCall object.  }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            **/
            StringS GetExecName() const; 

            /**
            @par Synopsis
            - int myParamCount = myFunctionCall.GetNumberOfParameters ();
            @par Description
                    
            The GetNumberOfParameters method returns the total number of
            parameters defined for the FunctionCall. The number of parameters is determined
            by the function that is installed into the FunctionCall object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the number of parameters for the function. }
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
            int num_params = fc1.GetNumberOfParameters();
            @endcode
            @par See also
            - GetParameter() method - GetParameter at specified index.
            - GetParameterType() method - Get variable type at specified index.
            */
            int      GetNumberOfParameters() const;

            /**
            @par Synopsis
            - BasicVar myParam = myFunctionCall.GetParameter (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfParameters() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetParameter method returns a variable of the parameter at
            the specified index. If the parameter has not been programmed, the method will
            return #UTL_VOID.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Integer index into the list of parameters for the function. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ BasicVar (base class of variables) assigned to the variable or 
                        #UTL_VOID. }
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
            int num_params = fc1.GetNumberOfParameter();
            for (int ii = 0; ii < num_params; ii++) {
             BasicVar bvar = fc1.GetParameter(ii);
            }
            @endcode
            @par See also
            - GetNumberOfParameters() method - get the number of parameters for function.
            - GetParameterType() method - Get variable type at specified index.
            */
            BasicVar GetParameter( int Index ) const;

            /**
            @par Synopsis
            - VarTypeS myParamType = myFunctionCall.GetParameterType (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfParameters() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetParameterType method returns the variable type at the
            specified index into the list of parameters of the FunctionCall. If the type is
            an Enum, use the GetParameterTypeName() method to figure out if the enumerated
            type that is defined for the parameter.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Integer index into the list of parameters for the function. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ #SV_TYPE enumeration:          
                         - #SV_INT - Int variable.          
                         - #SV_UINT - Unsigned variable.          
                         - #SV_FLOAT - Float variable.          
                         - #SV_BOOL - Bool variable.          
                         - #SV_STRING - String variable.          
                         - #SV_PIN - Pin variable.          
                         - #SV_ENUM - Enum variable.          
                         - #SV_TYPE_NONE - No variable type defined. }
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
            int num_params = fc1.GetNumberOfParameter();
            for (int ii = 0; ii < num_params; ii++) {
             if (fc1.GetParameterType(ii) == SV_FLOAT) {
             }
            }
            @endcode
            @par See also
            - GetParameterTypeName() method - get ASCII version of parameter type.
            - GetParameterConfig() method - get the variable configuration of parameter.
            */
            VarTypeS GetParameterType( int Index ) const;

            /**
            @par Synopsis
            - StringS myParamType = myFunctionCall.GetParameterTypeName (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfParameters() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetParameterTypeName method will return a string
            representing the variable type. The main value of this method is to return the
            type name for enumerated variables which all return #SV_ENUM from the
            GetParameterType() method.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Integer index into the list of parameters for the function. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ String variable containing one of the following or the enum type 
                        for an #SV_ENUM variable:          
                         - #SV_INT : "int"          
                         - #SV_UINT : "unsigned"          
                         - #SV_FLOAT : "double"          
                         - #SV_BOOL : "bool"          
                         - #SV_STRING : "string"          
                         - #SV_PIN : "pin"          
                         - #SV_TYPE_NONE : "none"          
                         - #SV_ENUM : enum type (VarTypeS would return "#SV_TYPE") }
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
            if (fc1.GetParameterType(ii) == "TM_RESULT") {
            }
            @endcode
            @par See also
            - GetParameterType() method - get parameter type.
            - GetParameterConfig() method - get the variable configuration of parameter.
            */
            StringS  GetParameterTypeName( int Index ) const;

            /**
            @par Synopsis
            - VarConfigS myParamConfig = myFunctionCall.GetParameterConfig (Index);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfParameters() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetParameterConfig method returns the variable configuration
            at the specified index into the list of parameters of the FunctionCall.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index  }
                 @cell{ Integer index into the list of parameters for the function. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ #SV_CONFIG enumeration:          
                         - #SV_SCALAR_S - Site-less scalar (single value) variable.          
                         - #SV_SCALAR_M - Multisite scalar variable.          
                         - #SV_ARRAY_S1D - Site-less array variable.          
                         - #SV_ARRAY_M1D - Multisite array variable.          
                         - #SV_ARRAY_S2D - Site-less two dimensional array variable.          
                         - #SV_ARRAY_M2D - Multisite two dimensional array variable.          
                         - #SV_ARRAY_S3D - Site-less three dimensional array variable.
                         - #SV_ARRAY_M3D - Multisite three dimensional array variable. 
                         - #SV_LIST_S - Site-less list variable.          
                         - #SV_LIST_M - Multisite list variable. }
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
            int num_params = fc1.GetNumberOfParameter();
            for (int ii = 0; ii < num_params; ii++) {
             if (fc1.GetParameterConfig(ii) == SV_ARRAY_M1D) {
             }
            }
            @endcode
            @par See also
            - GetParameterType() method - get parameter type.
            - GetParameterTypeName() method - get ASCII version of parameter type.
            */
            VarConfigS GetParameterConfig( int Index ) const;

            /**
            @par Synopsis
            - myFunctionCall.SetParameter (Index, Value);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfParameters() method. }
              @endrow
              @startrow
                 @cell{ const StringS Value }
                 @cell{ I }
                 @cell{ Input string for the expression which holds the parameter
                        value. }
              @endrow
            @endtable
            @par Description
                      
            The SetParameter method is used to modify a parameter to a
            FunctionCall. The specified value string must produce an expression whose type
            and configuration is compatible with the type and configuration of the
            parameter of the specified function in the FunctionCall. 
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ Integer index into the list of parameters for the function. }
              @endrow
              @startrow
                 @cell{ Value }
                 @cell{ Input string for the expression which holds the parameter 
                        value.  }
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
            if (fc1.GetParameterType(2) == SV_FLOAT) && 
             (fc1.GetParameterConfig() == SV_SCALAR_M) {
             FloatM val = 2.3;
             fc1.SetParameter(2, val);
            }
            @endcode
            @par See also
            - GetParameterType() method - get parameter type.
            - GetParameterConfig() method - get the variable configuration of parameter.
            */
            void     SetParameter( int ParamIndex, const StringS &Value );
	    
            /** See @ref SetParameter() */
            void     SetParameter( int ParamIndex, int ArrayOfElem, const StringS &Value );

            /**
            @par Synopsis
            - VarTypeS myReturnType = myFunctionCall.GetReturnType ();
            
            @par Description
                    
            The GetReturnType method returns the variable type of the
            variable returned from the function in the FunctionCall.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Structured variable type. }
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
             
            @endcode
            @par See also
             
            */
            VarTypeS GetReturnType() const;

            /**
            @par Synopsis
            - StringS myReturnType = myFunctionCall.GetReturnTypeName ();
            @par Description
                    
            Returns the structured variable return type name.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Structured variable type name. }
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
             
            @endcode
            @par See also
             
            */
            StringS  GetReturnTypeName() const;

            /**
            @par Synopsis
            - VarConfigS myReturnConfig = myFunctionCall.GetReturnConfig ();
            
            @par Description
                    
            The GetReturnConfig method returns the variable configuration of
            the return variable of the FunctionCall.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ #SV_CONFIG enumeration:          
                         - #SV_SCALAR_S - Site-less scalar (single value) variable.          
                         - #SV_SCALAR_M - Multisite scalar variable.          
                         - #SV_ARRAY_S1D - Site-less array variable.          
                         - #SV_ARRAY_M1D - Multisite array variable.          
                         - #SV_ARRAY_S2D - Site-less two dimensional array variable.          
                         - #SV_ARRAY_M2D - Multisite two dimensional array variable.          
                         - #SV_ARRAY_S3D - Site-less three dimensional array variable. 
                         - #SV_ARRAY_M3D - Multisite three dimensional array variable.
                         - #SV_LIST_S - Site-less list variable.          
                         - #SV_LIST_M - Multisite list variable. }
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
            if (fc1.GetReturnConfig() == SV_SCALAR_S) {
            }
            @endcode
            @par See also
            */
            VarConfigS GetReturnConfig() const;

            /**
            @par Synopsis
            - bool isValid = myFunctionCall.Valid ();
            @par Description
                    
            Returns whether the FunctionCall is valid.
             
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return } 
                 @cell{ True if the FunctionCall is valid. }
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
             
            @endcode
            @par See also
             
            */
            bool Valid() const;

            /**
            @par Synopsis
            - TMResultM myResult = myFunctionCall.Execute ();
            @par Description
                    
            Execute the FunctionCall.
             
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return } 
                 @cell{ Result from executing the FunctionCall. }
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
             
            @endcode
            @par See also
            */
            BasicVar Execute();

            /**
            @par Synopsis
            - FunctionCall myFunctionCall = FunctionCall::Find(Name);
            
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
                      
            The Find static method is used to look up a Unison FunctionCall
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison FunctionCall to look up in the form of a StringS 
                        structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type FunctionCall which will be either invalid or a 
                        valid reference to the requested FunctionCall. If the Name parameter 
                        matches a Unison object of a different type than FunctionCall\, 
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
            FunctionCall fc1 = FunctionCall::Find("SetRelays");
            @endcode
            @par See also       
            - FindObject() function - Look up of an existing object by name.
            */

            static FunctionCall Find( const StringS & ); // finds an object by name
	    /** See @ref Find() */
            static FunctionCall Find( const char * );    // finds an object by name


        private:
    };
	/** @} */

} // namespace UTL
//------------------------------------------------------------------------------

