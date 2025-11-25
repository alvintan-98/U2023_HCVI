////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Axis.h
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

// UTL namespace
namespace UTL
{
    /** @file
    @brief Defines @ref AxisAPIs "Axis" object APIs */
    /** @defgroup AxisAPIs Axis
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Axis object is a data structure that is used to define a
    variance in value to be used by tools that vary expressions and Spec
    parameters. In Unison, some of the tools that use Axis for variance
    definitions are Plot, Margin, Characterization, and the Shmoo and Search
    objects.
            
    The Axis object is a reference to an instance of the Unison Axis
    object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Characterization&topic=section_AxisTool">Axis Tool</a>.
    The Axis object provides access to the
    parameters of the Axis object for read and situational modification. The Axis
    object fills the role of both Access object and Support object. In the support
    object role, the Axis is used to dynamically create variance definitions for
    custom search and characterization.
    
    @par Instantiation
    
    The Axis object is both an access and a support object, and can
    be created and deleted by the user.
    */
    // CONSTANT DECLARATION ****************************************************

    /// Axis variance type:
    enum AXIS_VARIANCE_TYPE
    {
        /// Parameter variance
        AXIS_PARAMETER_VARIANCE, 
        /// Expression variance
        AXIS_EXPRESSION_VARIANCE 
    };
    typedef EnumS<AXIS_VARIANCE_TYPE> AxisVarianceTypeS;

    // CLASS DECLARATION *******************************************************

    /** @brief %Object used in search and characterization */
    class Axis : public Object
    {
        public:
            /**
            Constructor
            @par Synopsis
	    
            - Axis myAxis();
                    
            The constructor allows creation of an uninitialized Axis object.
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            No errors apply.
            @par Examples
            @code
            Axis axis;
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Axis();
            /**
            Initialization constructor
            @par Synopsis
	    
            - Axis myAxis(Name);
            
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
                      
            The string initialization constructor  string
            method is supplied as a convenient way to lookup a Unison object by name.
            This service is functionally the same as the global GetObject function. If
            the Unison object is not found it will fault, forcing the developer to fix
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
            Axis axis1 = "VccAxis";
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Axis( const Object & );
            /**  See @ref Axis( const Object & ) */
            Axis( const Axis & );
            /**  See @ref Axis( const Object & ) */
            explicit Axis( const MagicVar & );
            /**  See @ref Axis( const Object & ) */
            Axis( const StringS & );
            /**  See @ref Axis( const Object & ) */
            Axis( const char * );
            ~Axis();

            /**
            @anchor AxisOperEqual
            Operator equal
            @par Synopsis
	    
            - Axis myAxis = Name;
            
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
                      
            The operator equal  string
            method is supplied as a convenient way to lookup a Unison object by name.
            This service is functionally the same as the global GetObject function. If
            the Unison object is not found it will fault, forcing the developer to fix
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
            Axis axis1 = "VccAxis";
            axis1 = "VddAxis";
            @endcode
            @par See also
            - Object::GetType() - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Axis & operator= ( const Object & );
            /** See @ref AxisOperEqual "operator=" */
            Axis & operator= ( const Axis & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            
            - int myVarCount = myAxis.GetNumberOfVariances ();
                    
            @par Description

            The GetNumberOfVariances() method returns the number of unique
            variance definitions within the Axis. Typically this method will return one
            unless tracking parameters are used on the Axis. Many of the methods of the
            Axis object will require a VarIndex parameter which will be the index into this
            aspect of the Axis object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer returned that represents the number of variance setups on the Axis object. }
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
            int num_variance = axis1.GetNumVariances();
            @endcode
            @par See also
            - GetNumberOfSteps() - return the number of Axis steps
            */
            int  GetNumberOfVariances() const;
            /**
            @par Synopsis
            
            - int myStepCount = myAxis.GetNumberOfSteps ();
                    
            @par Description

            The GetNumberOfSteps() method returns the integer value of the
            number of steps parameter on the Axis object. Each Axis provides the user with
            an array of points for controlling the variance. The number of steps defines
            the number of points. The object will take the Start and Stop parameters and
            compute a set of values for each point between them.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the number of points defined for the Axis object. }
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
            int num_points = axis1.GetNumberOfSteps();
            @endcode
            @par See also
            - SetNumberOfSteps() - sets the number of Axis steps
            - GetValue() - Get value of present step.
            - GetPresentStep() - Get the step value presently applied to the Axis.
            */
            int  GetNumberOfSteps() const;
            /**
            @par Synopsis
	    
            - myAxis.SetNumberOfSteps (NumSteps);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int NumSteps }
                 @cell{ I }
                 @cell{ Positive integer value. }
              @endrow
            @endtable
            @par Description
                      
            The SetNumberOfSteps() method programs the integer value of the
            number of steps parameter on the Axis object. Each Axis provides the user with
            an array of points for controlling the variance. The number of steps defines
            the number of points. The object will take the Start and Stop parameters and
            compute a set of values for each point between them. Changing this parameter
            will cause the Axis to resolve the next time it is executed.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ NumSteps }
                 @startcell 
                    Integer value to program the number of steps to. Should be a positive integer value 
                    and will issue an error if passed a negative value. 
                 @endcell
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
            axis1.SetNumberOfSteps(100);
            @endcode
            @par See also
            - SetStartValue() - Set starting value.
            - SetStopValue() - Set ending value.
            - SetParameter() - Setup Parameter to vary.
            */
            void SetNumberOfSteps( int NumSteps );

            /**
            @par Synopsis
	    
            - int myParamCount = myAxis.GetNumberOfParameters ();
            - int myParamCount = myAxis.GetNumberOfParameters (int VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances. }
              @endrow
            @endtable
            @par Description
                      
            The GetNumberOfParameters() method returns the number of
            parameters that the optionally specified variance index modifies when executing
            a variance.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell
                    Optional integer representing the variance index to perform the service upon. 
                    The version without this parameter will always operate on variance index zero. If 
                    the specified value is not greater than or equal to zero and less than the number 
                    returned from the GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the number of parameters being varied. }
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
            int NumParams = axis1.GetNumberOfParameters();
            @endcode
            @par See also
            - GetNumberOfVariances() - Number of variances on Axis.
            - SetParameter() - Setup a parameter on a variance.
            */
            int GetNumberOfParameters() const;
            /** See @ref GetNumberOfParameters() */
            int GetNumberOfParameters( int VarIndex ) const;

            /**
            @par Synopsis
	    
            - Parameter myParam = myAxis.GetParameter ();
            - Parameter myParam = myAxis.GetParameter (ParamIndex);
            - Parameter myParam = myAxis.GetParameter (VarIndex, ParamIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
              @startrow
                 @cell{ int ParamIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfParameters(). }
              @endrow
            @endtable
            @par Description
                      
            The GetParameter() method will return an object reference to a
            parameter object that is to be varied by the Axis object at an optionally
            specified variance index and optionally specified parameter index. Each variance
            on the Axis can have multiple parameters that get varied together, but the
            typical usage is to vary a single parameter.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell
                    Optional integer representing the variance index to read. The version without this 
                    parameter will always operate on variance index zero. If the specified value is not greater 
                    than or equal to zero and less than the number returned from the GetNumberOfVariances() method, 
                    this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ ParamIndex }
                 @startcell 
                    Optional integer representing the parameter index to read. The version without this parameter 
                    will always operate on parameter index zero. If the specified value is not greater than or equal 
                    to zero and less than the number returned from the GetNumberOfParameters() method, this method will error.
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Parameter object reference representing the parameter to be varied by the Axis. }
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
            Parameter parameter = axis1.GetParameter(0);
            @endcode
            @par See also
            - Parameter object - Various services.
            - GetNumberOfParameters() - number of parameter indexes.
            */
            Parameter GetParameter() const;
            /** See @ref GetParameter() */
            Parameter GetParameter( int ParamIndex ) const;
            /** See @ref GetParameter() */
            Parameter GetParameter( int VarIndex, int ParamIndex ) const;

            /**
            @par Synopsis
	    
            - myAxis.SetParameter (Parameter);
            - myAxis.SetParameter (ParamIndex, Parameter);
            - myAxis.SetParameter (VarIndex, ParamIndex, Param);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Optional integer value greater than or equal to zero and less than or equal to the value returned from GetNumberOfVariances(). }
              @endrow
              @startrow
                 @cell{ int ParamIndex }
                 @cell{ I }
                 @cell{ Optional integer value greater than or equal to zero and less than or equal to the value returned from GetNumberOfParameters(). }
              @endrow
              @startrow
                 @cell{ Parameter Param }
                 @cell{ I }
                 @cell{ Valid Parameter object. }
              @endrow
            @endtable
            @par Description
                      
            The SetParameter method is used to assign a parameter to be
            varied by an optionally specified variance. This method is typically used to
            dynamically create an Axis from a Parameter object.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to update. The version without 
                    this parameter will always operate on variance index zero. If the specified value is 
                    equal to the number returned from the GetNumberOfVariances() method, this method will 
                    add a variance index at that position. 
                 @endcell
              @endrow
              @startrow
                 @cell{ ParamIndex }
                 @startcell 
                    Optional integer representing the parameter index to read. The version without 
                    this parameter will always operate on parameter index zero. If the specified value 
                    is equal to the number returned from the GetNumberOfParameters() method, this method
                    will add a parameter index at that position. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Param }
                 @cell{ Valid Parameter object. }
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
            axis1.SetParameter(param);
            @endcode
            @par See also
            - Parameter object - Various services.
            - GetNumberOfParameters() - number of parameter indexes.
            */
            void SetParameter( const Parameter& Parameter );
            /** See @ref SetParameter( const Parameter& Parameter ) */
            void SetParameter( int ParamIndex, const Parameter& Parameter );
            /** See @ref SetParameter( const Parameter& Parameter ) */
            void SetParameter( int VarIndex, int ParamIndex, const Parameter& Parameter );

            /**
            @par Synopsis
	    
            - PinML myPins = myAxis.GetPinFilter ();
            - PinML myPins = myAxis.GetPinFilter (VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description
                      
            The GetPinFilter method is used to return the currently set pin filter.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without this 
                    parameter will always operate on variance index zero. If the specified value is not 
                    greater than or equal to zero and less than the number returned from the GetNumberOfVariances() 
                    method, this method will error.
                 @endcell 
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
            PinML axis_pins = axis1.GetPinFilter();
            @endcode
            @par See also
            - SavePinFilter() - saves the current pin filter;
            - RestorePinFilter() - restore the value saved by SavePinFilter.
            - ChangePinFilter() - modify the Axis PinFilter value.
            */
            PinML GetPinFilter() const;
	    /** See @ref GetPinFilter() */
            PinML GetPinFilter( int VarIndex ) const;

            /**
            @par Synopsis
	    
            - myAxis.SavePinFilter ();
            - myAxis.SavePinFilter (VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description
                      
            The SavePinFilter method is used to request the Axis object to
            temporarily save the user defined PinFilter setting so the value can be
            restored after execution. The Axis object will save the content internally.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without this 
                    parameter will always operate on variance index zero. If the specified value is not 
                    greater than or equal to zero and less than the number returned from the GetNumberOfVariances() 
                    method, this method will error.
                 @endcell 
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
            axis1.SavePinFilter();
            @endcode
            @par See also
            - RestorePinFilter() - restore the value saved by SavePinFilter.
            - ChangePinFilter() - modify the Axis PinFilter value.
            */
            void SavePinFilter() const;
            /** See @ref SavePinFilter() */
            void SavePinFilter( int VarIndex ) const;

            /**
            @par Synopsis
	    
            - BoolS successful = myAxis.RestorePinFilter ();
            - BoolS successful = myAxis.RestorePinFilter (VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description
                      
            The RestorePinFilter() method is used to restore a PinFilter setting
            that was saved using the SavePinFilter() method. The value is saved within the                      
            Axis object.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfVariances() method, this method will error.
                 @endcell 
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell 
                    BoolS status, true if there was a preceding SavePinFilter() and it was successfully 
                    restored, otherwise the status will be false. 
                 @endcell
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
            axis1.RestorePinFilter();
            @endcode
            @par See also
            - SavePinFilter() - save a PinFilter.
            - ChangePinFilter() - modify the Axis PinFilter value.
            */
            BoolS RestorePinFilter();
            /** See @ref RestorePinFilter() */
            BoolS RestorePinFilter( int VarIndex );

            /**
            @par Synopsis
	    
            - myAxis.ChangePinFilter (Pin);
            - myAxis.ChangePinFilter (VarIndex, Pin);
            - myAxis.ChangePinFilter (Str);
            - myAxis.ChangePinFilter (VarIndex, Str);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances. }
              @endrow
              @startrow
                 @cell{ PinML Pin }
                 @cell{ I }
                 @cell{ Valid PinML object. }
              @endrow
              @startrow
                 @cell{ StringS Str }
                 @cell{ I }
                 @cell{ Valid string that parses to a valid Pin or PinGroup expression. }
              @endrow
            @endtable
            @par Description
                      
            The ChangePinFilter() method is used to modify the PinFilter field
            of an Axis using either a PinML object or an expression string that resolves to
            a Pin expression. The PinFilter feature of the Axis will limit the DUT pins
            that are affected by the variance upon execution. This method is typically used
            between the SavePinFilter() and RestorePinFilter() methods, to leave the original
            information in the Axis intact. The save and restore are not necessary when
            creating an Axis from scratch.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version 
                    without this parameter will always operate on variance index zero. If the 
                    specified value is not greater than or equal to zero and less than the number 
                    returned from the GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Pin }
                 @cell{ Optional PinML object representing the pin or pins to filter the variance to. }
              @endrow
              @startrow
                 @cell{ Str }
                 @cell{ Optional StringS variable representing the pin or pins to filter the variance to. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0001 - Invalid pins
            - ERR0010 - Invalid object
            - ERR0002 - Invalid parameter
            @par Examples
            @code
            axis1.ChangePinFilter(Pin);
            axis1.ChangePinFilter("DataBus");
            @endcode
            @par See also
            - SavePinFilter() - save a PinFilter.
            - RestorePinFilter() - restore the value saved by SavePinFilter.
            */
            void ChangePinFilter( const PinML& Pin );
            /** See @ref ChangePinFilter( const PinML& Pin ) */
            void ChangePinFilter( int VarIndex, const PinML& Pin );
            /** See @ref ChangePinFilter( const PinML& Pin ) */
            void ChangePinFilter( const StringS& Str);
            /** See @ref ChangePinFilter( const PinML& Pin ) */
            void ChangePinFilter( int VarIndex, const StringS& Str );
            /** See @ref ChangePinFilter( const PinML& Pin ) */
            void ChangePinFilter( const char * Str);
            /** See @ref ChangePinFilter( const PinML& Pin ) */
            void ChangePinFilter( int VarIndex, const char * Str );

            /**
            @par Synopsis
            
            - StringS myTitle = myAxis.GetTitle ();
                    
            @par Description

            The GetTitle() method will return a StringS representing the Title
            information assigned to the Axis in the AxisTool. The Title is a feature that
            provides the user with the means to describe the variance which is typically
            output into the display created by the variance engine.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS variable with a copy of the string assigned to the Title field in the Axis. }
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
            StringS title = axis1.GetTitle();
            @endcode
            @par See also
            - SetTitle() - set Title of Axis.
            */
            StringS GetTitle() const;
            /**
            @par Synopsis
	    
            - myAxis.SetTitle (Str);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Str }
                 @cell{ I }
                 @cell{ Valid StringS variable. Can be zero length. }
              @endrow
            @endtable
            @par Description
                      
            The SetTitle() method is used to update the Title field of the
            Axis. The Title is a feature that provides the user with the means to describe
            the variance which is typically output into the display created by the variance
            engine.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Str }
                 @cell{ StringS representing the information to be displayed in the Title field. }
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
            axis1.SetTitle("Vcc versus tpd");
            @endcode
            @par See also
            - GetTitle() - read Title information from Axis.
            */
            void    SetTitle( const char* );
	    /** See @ref SetTitle( const char* ) */
            void    SetTitle( const StringS& );

            /**
            @par Synopsis
	    
            - StringS myUnits = myAxis.GetUnits ()
            - StringS myUnits = myAxis.GetUnits (VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description
                      
            The GetUnits() method will return a string representing the
            expression units of an optionally specified variance. The units are inferred
            from the expressions used to program the Start and Stop values of the variance.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version 
                    without this parameter will always operate on variance index zero. If the 
                    specified value is not greater than or equal to zero and less than the number 
                    returned from the GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS representing the expression units of the variance. }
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
            MyResult.SetUnits(axis1.GetUnits());
            @endcode
            @par See also
            - SetStartValue() - setup starting value of variance.
            - SetStopValue() - setup ending value of variance.
            */
            StringS GetUnits() const;
            /** See @ref GetUnits() const */
            StringS GetUnits( int VarIndex ) const;

            /**
            @par Synopsis
	    
            - FloatM myStart = myAxis.GetStartValue ();
            - FloatM myStart = myAxis.GetStartValue (VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description
                      
            The GetStartValue() method is used to return the resolved value of
            the Start field of the Axis, optionally on a specified variance index. The
            variance will establish a set of points between the Start and Stop values using
            the number of steps setting.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM representing the value of the Start expression in the Axis object. }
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
            FloatM start = axis1.GetStartValue();
            @endcode
            @par See also
            - SetStartValue() - setup starting value of variance.
            - GetStopValue() - read ending value of variance.
            */
            FloatM GetStartValue() const;
            /** See @ref GetStartValue() */
            FloatM GetStartValue( int VarIndex ) const;

            /**
            @par Synopsis
            
            - myAxis.SetStartValue (Value);
            - myAxis.SetStartValue (Value, Units);
            - myAxis.SetStartValue (VarIndex, Value, Units);
            - myAxis.SetStartValue (Str);
            - myAxis.SetStartValue (VarIndex, Str);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
              @startrow
                 @cell{ FloatM Value }
                 @cell{ I }
                 @cell{ Valid value within range of instruments being varied. }
              @endrow
              @startrow
                 @cell{ StringS Units }
                 @cell{ I }
                 @cell{ Valid string representing expression units. }
              @endrow
              @startrow
                 @cell{ StringM Str }
                 @cell{ I }
                 @cell{ Valid expression string representing the value. }
              @endrow
            @endtable
            @par Description
                      
            The SetStartValue() method is used to assign the Start parameter
            of the Axis on an optionally specified variance index. There are two variations
            of the SetStartValue() method, one that accepts a FloatM value and optional
            expression units, and one that accepts an expression string.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfVariances method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Value }
                 @startcell 
                    Optional floating point value to assign the Start field to. If the Units 
                    parameter is not defined but the expression units is already assigned on the 
                    field, the Units will be left intact and not changed. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Units }
                 @cell{ Optional string specifying the expression units of the Value parameter. }
              @endrow
              @startrow
                 @cell{ Str }
                 @cell{ Optional expression string that will have both value and units within it. }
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
            axis1.SetStartValue("10nS");
            axis1.SetStartValue(value1, "V");
            @endcode
            @par See also
            - SetStopValue() - setup ending value of variance.
            - GetStartValue() - read value assigned to Start field.
            */
            void SetStartValue( const FloatM& Value );
            /** See @ref SetStartValue( const FloatM& Value ) */
            void SetStartValue( int VarIndex, const FloatM& Value);
            /** See @ref SetStartValue( const FloatM& Value ) */
            void SetStartValue( const StringM& Str );
            /** See @ref SetStartValue( const FloatM& Value ) */
            void SetStartValue( int VarIndex, const StringM& Str);

            /**
            @par Synopsis
	    
            - FloatM myStop = myAxis.GetStopValue ();
            - FloatM myStop = myAxis.GetStopValue (VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description
                      
            The GetStopValue() method is used to return the resolved value of
            the Stop field of the Axis, optionally on a specified variance index. The
            variance will establish a set of points between the Start and Stop values using
            the number of steps setting.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell Optional integer representing the variance index to read. The version 
                    without this parameter will always operate on variance index zero. If the 
                    specified value is not greater than or equal to zero and less than the number 
                    returned from the GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM representing the value of the Stop expression in the Axis object. }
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
            FloatM stop = axis1.GetStopValue();
            @endcode
            @par See also
            - SetStopValue() - setup ending value of variance.
            - GetStartValue() - read value assigned to Start field.
            */
            FloatM GetStopValue() const;
            /** See @ref GetStopValue() */
            FloatM GetStopValue( int VarIndex ) const;

            /**
            @par Synopsis
            
            - myAxis.SetStopValue (Value);
            - myAxis.SetStopValue (Value, Units);
            - myAxis.SetStopValue (VarIndex, Value, Units);
            - myAxis.SetStopValue (Str);
            - myAxis.SetStopValue (VarIndex, Str);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
              @startrow
                 @cell{ FloatM Value }
                 @cell{ I }
                 @cell{ Valid value within range of instruments being varied. }
              @endrow
              @startrow
                 @cell{ StringS Units }
                 @cell{ I }
                 @cell{ Valid string representing expression units. }
              @endrow
              @startrow
                 @cell{ StringM Str }
                 @cell{ I }
                 @cell{ Valid expression string representing the value. }
              @endrow
            @endtable
            @par Description

            The SetStopValue() method is used to assign the Stop parameter of
            the Axis on an optionally specified variance index. There are two variations of
            the SetStopValue() method, one that accepts a FloatM value and optional
            expression units, and one that accepts an expression string.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell Optional integer representing the variance index to read. The version 
                    without this parameter will always operate on variance index zero. If the 
                    specified value is not greater than or equal to zero and less than the number 
                    returned from the GetNumberOfVariances() method, this method will error. 
                @endcell
              @endrow
              @startrow
                 @cell{ Value }
                 @startcell 
                    Optional floating point value to assign the Stop field to. If the Units 
                    parameter is not defined but the expression units are already assigned on the field, 
                    the Units will be left intact and not changed. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Units }
                 @cell{ Optional string specifying the expression units of the Value parameter. }
              @endrow
              @startrow
                 @cell{ Str }
                 @cell{ Optional expression string with both value and units within it. }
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
            axis1.SetStopValue("20nS");
            axis1.SetStopValue(value2, "V");
            @endcode
            @par See also
            - SetStartValue() - setup starting value of variance.
            - GetStopValue() - read ending value of variance.
            */
            void SetStopValue( const FloatM& Value);
            /** See @ref SetStopValue( const FloatM& Value) */
            void SetStopValue( int VarIndex, const FloatM& Value);
            /** See @ref SetStopValue( const FloatM& Value) */
            void SetStopValue( const StringS& Str );
            /** See @ref SetStopValue( const FloatM& Value) */
            void SetStopValue( int VarIndex, const StringS& Str );

            /**
            @par Synopsis
            
            - FloatM myValue = myAxis.GetValue (StepIndex);
            - FloatM myValue = myAxis.GetValue (VarIndex, StepIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
              @startrow
                 @cell{ IntM StepIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than or equal to the value returned from GetNumberOfSteps(). }
              @endrow
            @endtable
            @par Description
                      
            The GetValue method will return the value of the variance at a
            specified step value. The search engines typically operate on the step indexes.
            This method is typically used to get a user value back out of the axis once the
            search or characterization has converged.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfVariances method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ StepIndex }
                 @startcell 
                    Integer representing the step index to read the value back out of. The variance 
                    will calculate this value based off the specified index, the Start, the Stop and 
                    number of steps parameters. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM value representing the user value at the specified step index. }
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
            FloatM returned = axis1.GetValue(axis1.GetPresentStep());
            @endcode
            @par See also
            - GetPresentStep() - read presently assigned step value.
            */
            FloatM GetValue( const IntM& StepIndex ) const;
            /** See @ref GetValue() */
            FloatM GetValue( int VarIndex, const IntM& StepIndex ) const;

            /**
            @par Synopsis
            
            - IntM myStep = myAxis.GetPresentStep ();
                    
            @par Description

            The GetPresentStep method is used to read the presently assigned
            step of the Axis during execution.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer variable representing the present step value per site. }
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
            FloatM returned = axis1.GetValue(axis1.GetPresentStep());
            @endcode
            @par See also
            - GetValue() - read user value based off specified step value.
            */
            int GetPresentStep() const;

            /**
            @par Synopsis
	    
            - AxisVarianceTypeS myType = myAxis.GetVarianceType();
            - AxisVarianceTypeS myType = myAxis.GetVarianceType(VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description

            Get the variance type for variance index 0 or as specified.
            The type is established by the SetParameter() or SetExpression() call.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variance type, one of #AXIS_VARIANCE_TYPE. }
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
            AxisVarianceTypeS type = axis1.GetVarianceType(1);
            @endcode
            @par See also
            - GetNumberOfVariances() - get the number of variances
            */
            AxisVarianceTypeS GetVarianceType () const;
            /** See @ref GetVarianceType() */
            AxisVarianceTypeS GetVarianceType (int VarIndex) const;

            /**
            @par Synopsis
            
            - int myExpCount = myAxis.GetNumberOfExpressions ();
            - int myExpCount = myAxis.GetNumberOfExpressions (VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description

            Get the number of expressions for variance index 0 or as 
            specified.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Number of expressions. }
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
            AxisVarianceTypeS type = axis1.GetVarianceType(1);
            @endcode
            @par See also
            - GetExpression() method - get expression.
            - SetExpression() method - set expression.
            */
            int GetNumberOfExpressions () const;
            /** See @ref GetNumberOfExpressions() */
            int GetNumberOfExpressions (int VarIndex) const;

            /**
            @par Synopsis
            
            - myAxis.SetExpression (Expr);
            - myAxis.SetExpression (ExpressionIndex, Expr);
            - myAxis.SetExpression (VarIndex, ExpressionIndex, Expr);

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ Expression Expr }
                 @cell{ I }
                 @cell{ Expression to set. }
              @endrow
              @startrow
                 @cell{ int ExpressionIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfExpressions(). }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description

            Set the variance expression for index 0 or as specified. If the variance index is
            equal to GetNumberOfVariances(), a new expression variance will be allocated.
            If the expression index is equal to GetNumberOfExpressions(), a new expression
            for that index will be allocated.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Expr }
                 @cell{ Expression value to set. }
              @endrow
              @startrow
                 @cell{ ExpressionIndex }
                 @startcell 
                    Optional integer representing the expression index to write. The version without 
                    this parameter will always operate on index zero. If the specified value 
                    is not greater than or equal to zero and less than or equal to the number returned
                    from the GetNumberOfExpressions() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to write. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than or equal to the number returned
                    from the GetNumberOfVariances() method, this method will error. 
                 @endcell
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
            axis1.SetExpression(1, expr);
            @endcode
            @par See also
            - GetNumberOfExpressions() method - get number of expressions.
            - GetExpression() method - get expression.
            */
            void SetExpression (const Expression& Expr);
            /** See @ref SetExpression() */
            void SetExpression (int ExpressionIndex, const Expression& Expr);
            /** See @ref SetExpression() */
            void SetExpression (int VarIndex, int ExpressionIndex, const Expression& Expr);

            /**
            @par Synopsis
            
            - Expression myExp = myAxis.GetExpression ();
            - Expression myExp = myAxis.GetExpression (ExpressionIndex);
            - Expression myExp = myAxis.GetExpression (VarIndex, ExpressionIndex);

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ExpressionIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfExpressions(). }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description

            Get variance expression for index 0 or as specified.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ExpressionIndex }
                 @startcell 
                    Optional integer representing the expression index to read. The version without 
                    this parameter will always operate on index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfExpressions() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Expression value. }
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
            Expression expr = axis1.GetExpression(0, 1);
            @endcode
            @par See also
            - GetNumberOfExpressions() method - get number of expressions.
            - SetExpression() method - set expression.
            */
            Expression GetExpression () const;

            /** See @ref GetExpression() */
            Expression GetExpression (int ExpressionIndex) const;

            /** See @ref GetExpression() */
            Expression GetExpression (int VarIndex, int ExpressionIndex) const;

            /**
            @par Synopsis
            
            - myAxis.SetFunction (ExprString);
            - myAxis.SetFunction (VarIndex, ExprString);

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS ExprString }
                 @cell{ I }
                 @cell{ Expression input string to set. }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description

            Set a variance function for index 0 or as specified.
            This is valid only for expression variances.
            The function is given as an expression in lieu of start,
            stop, or increment expressions. For example:@newline
            <tt>"selectx(#, 1.0, 1.2, 1.25, 1.2, 1.0)"</tt>@newline
            This function will make the Axis use the specified values in
            that order.
            If the variance index is equal to GetNumberOfExpressions(), a new
            expression variance is allocated for that position.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Expr }
                 @cell{ Expression value to set. }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the expression index to write. The version without 
                    this parameter will always operate on index zero. If the specified value 
                    is not greater than or equal to zero and less than or equal to the number returned
                    from the GetNumberOfExpressions() method, this method will error. 
                 @endcell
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
            axis1.SetFunction("selectx(#, 1.0, 1.2, 1.25, 1.2, 1.0)");
            @endcode
            @par See also
            - GetFunction() method - get function.
            */
            void SetFunction (const StringS& Function);
            /** See @ref SetFunction() */
            void SetFunction (int VarIndex, const StringS& Function);

            /**
            @par Synopsis
            
            - Expression myFunction = myAxis.GetFunction ();
            - Expression myFunction = myAxis.GetFunction (VarIndex);

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description

            Get the expression variance function for index 0 or as specified.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Function expression. }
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
            Expression expr = axis1.GetFunction();
            @endcode
            @par See also
            - SetFunction() method - set function.
            */
            Expression GetFunction () const;
            /** See @ref GetFunction() */
            Expression GetFunction (int VarIndex) const;

            /**
            @par Synopsis
            
            - FloatM myValue = myAxis.GetPresentValue ();
            - FloatM myValue = myAxis.GetPresentValue (ExpressionIndex);
            - FloatM myValue = myAxis.GetPresentValue (VarIndex, ExpressionIndex);

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ExpressionIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfExpressions(). }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from GetNumberOfVariances(). }
              @endrow
            @endtable
            @par Description

            Get the value before and after a sweep for variance 0 or the 
            specified parameter or expression index. This API is in support of 
            the Shmoo Formatter. 
                                 
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ExpressionIndex }
                 @startcell 
                    Optional integer representing the expression index to read. The version without 
                    this parameter will always operate on index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfExpressions() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @startcell 
                    Optional integer representing the variance index to read. The version without 
                    this parameter will always operate on variance index zero. If the specified value 
                    is not greater than or equal to zero and less than the number returned from the 
                    GetNumberOfVariances() method, this method will error. 
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Present FloatM value. }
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
            FloatM val = axis1.GetPresentValue(1);
            @endcode
            @par See also
            - GetStartValue() - get the starting value
            - GetStopValue() - get the ending value
            - GetPresentStep() - get the present step index 
            */
            FloatM GetPresentValue () const;

            /** See @ref GetPresentValue() */
            FloatM GetPresentValue (int ExpressionIndex) const;

            /** See @ref GetPresentValue() */
            FloatM GetPresentValue (int VarIndex, int ExpressionIndex) const;

            /**
            @par Synopsis
            
            - myAxis.SetComment (Comment);

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Comment }
                 @cell{ I }
                 @cell{ Comment to set. }
              @endrow
            @endtable
            @par Description

            Set comment on Axis.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Comment }
                 @cell{ Comment to set. }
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
            axis1.SetComment("This is my axis");
            @endcode
            @par See also
            - GetComment() method - get comment on axis.
            */
            void SetComment (const StringS& Comment);

            /**
            @par Synopsis
            
            - StringS myComment = myAxis.GetComment ();
            
            @par Description

            Get comment on Axis.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Comment set on axis. }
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
            StringS comment = axis1.GetComment();
            @endcode
            @par See also
            - SetComment() method - set comment on axis.
            */
            StringS GetComment() const;

            /**
            @par Synopsis
            
            - Axis myAxis = Axis::Find(Name);
            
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

            The Find static method is used to look up a Unison Axis based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Axis to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    Variable of type Axis which will be either invalid or a valid reference to the requested Axis. 
                    If the Name parameter matches a Unison object of a different type than Axis, an invalid 
                    object reference will be returned. 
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
            Axis axis1 = Axis::Find("VccAxis");
            @endcode
            @par See also
            - FindObject() - Look up of an existing object by name.
            */
            static Axis Find( const StringS & ); // finds an object by name
	    /** See @ref Find( const StringS & ) */
            static Axis Find( const char * );    // finds an object by name

            /**
            @par Synopsis 
	    
            - Axis myAxis = Axis::Create();
            - Axis myAxis = Axis::Create(Name); 
            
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
                      
            The Create() method is used to create an Axis in the role of support
            object, optionally based on a specified name. Any Axis object created as a
            result of this function will not be saved in the program ASCII source.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @startcell
                    Optional name of Axis to create in the form of a StringS structured variable. If the 
                    Name parameter is not supplied the Unison version of the object will be created as a 
                    temporary and automatically deleted once the Axis variable goes out of scope. If the 
                    name is supplied, the Axis object will not be automatically deleted so it can be found later.
                 @endcell
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                    Variable of type Axis which will be either invalid or a valid reference to the requested Axis. 
                    If any error occurs in the creation due to the input parameters, an invalid object reference will be returned.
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
            Axis axis = Axis::Create();
            @endcode
            @par See also
            - Find() - Look up of an existing Axis by name.
            - DeleteObject() - Delete a support object.
            */
            static Axis Create(); // create an anonymous object
            /** See @ref Create() */
            static Axis Create( const StringS & ); // create a named object
            /** See @ref Create() */
            static Axis Create( const char * );    // create a named object

            /**
            @par Synopsis
            
            - FloatS1D myValues = myAxis.GetAllValues();
            @par Description
            
            Get a one-dimensional array of all of the values of an Axis.
            @par Context
            This method cannot be executed during a variance execution.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            - ERR0011 - Invalid context
            @par Examples
            @code
            FloatS1D myValues = myAxis.GetAllValues();
            @endcode
            @par See also
            */
            FloatS1D GetAllValues() const;

        private:
    };

    // FUNCTION DECLARATION ****************************************************
    /**
    @par Synopsis 
    
    - Axis myAxis = CreateAxis();
    - Axis myAxis = CreateAxis(Name); 
    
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
              
    The CreateAxis function is used to create an Axis in the role of support
    object, optionally based on a specified name. An Axis object created as a
    result of this function will not be saved in the program ASCII source.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Name }
         @startcell
            Optional name of Axis to create in the form of a StringS structured variable. If the 
            Name parameter is not supplied the Unison version of the object will be created as a 
            temporary and automatically deleted once the Axis variable goes out of scope. If the 
            name is supplied, the Unison Axis object will not be automatically deleted so it can be found later.
         @endcell
      @endrow
      @startrow
         @cell{ Return }
         @startcell
            Variable of type Axis which will be either invalid or a valid reference to the requested Axis. 
            If any error occurs in the creation due to the input parameters, an invalid object reference will be returned.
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
    Axis axis = CreateAxis();
    @endcode
    @par See also
    - Axis::Find() - Look up of an existing Axis by name.
    - Object::DeleteObject() - Delete a support object.
    */
    Axis CreateAxis();
    /** See @ref CreateAxis() */
    Axis CreateAxis( const StringS & );
    /** See @ref CreateAxis() */
    Axis CreateAxis( const char* );
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------

