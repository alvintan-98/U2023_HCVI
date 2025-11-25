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
    /** @file
    @brief Defines @ref PinTypeAPIs "PinType" object APIs */
    /** @defgroup PinTypeAPIs PinType
    @{
    @ingroup ObjectAccess
    @par Description
            
    The PinType object is a reference to an instance of the Unison
    PinType object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_PackageTool">Package Tool</a>.
    The PinType object provides
    access to the parameters of the PinType object for read and situational
    modification.
            
    The PinType object is used to define DUT pin attributes such as
    type and direction and to define user level constraints for DUT pin levels. The
    user creates PinType objects for the various buses of the DUT and then assigns
    this PinType to the pins of that bus as part of the Adapterboard object.
    Because the selection and resolve of the Adapterboard is very atomic, the
    object access of the PinType mainly supports reading of the object. Changes to
    the PinType object after resolve of the Adapterboard can cause very large
    incremental operations.
    
    @par Instantiation
    
    The PinType object is a reference object. It is not possible to
    create or delete PinType objects. Please use the PackageTool or the
    %Object tab in the TestTool browser to perform these operations.
    */
    // CLASS DECLARATION ***********************************************************
    /** @brief %Object for access to PackageTool pin types */
    class PinType : public Object
    {
        public:
            /**
            @par Synopsis
            - PinType myPinType(Name);
            - PinType myPinType = Name;
            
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
                 @cell{ Name of Unison object to look up in the form of a StringS structured 
                        variable. }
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
            PinType pt1 = "InputPins";
            pt1 = "BidirectPins";
            @endcode
            @par See also
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            PinType();
            /** See @ref PinType() */
            PinType( const Object & );
            /** See @ref PinType() */
            PinType( const PinType & );
            /** See @ref PinType() */
            explicit PinType( const MagicVar & );
            /** See @ref PinType() */
            PinType( const StringS & );
            /** See @ref PinType() */
            PinType( const char * );
            ~PinType();

            /** See @ref PinType() */    
            PinType & operator= ( const Object & );
            /** See @ref PinType() */
            PinType & operator= ( const PinType & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            GetIdentifier
            @par Synopsis
            - int myPinID = myPinType.GetIdentifier ();
            @par Description
                    
            The GetIdentifier returns a unique integer that the system
            software assigns to each PinType. This number provides the user with a way to
            associate a unique number to a PinType.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer number greater than or equal to zero. }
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
            int pt_id = pt1.GetIdentifier();
            @endcode
            @par See also
            */
	    int GetIdentifier() const;

            /**
            @par Synopsis
            - PintypeTypeS myType = myPinType.GetBasicType ();
            
            @par Description
                    
            The GetBasicType method returns the fundamental DUT pin type
            assignment of the PinType object. <br>
             The present list of supported types is:
            - #PINTYPE_CBIT_PIN - Used to identify control bits
            - #PINTYPE_DIGITAL_PIN - Digital DUT pin
            - #PINTYPE_DSP_PIN - DSP (DIG/AWG) pin
            - #PINTYPE_GROUND_PIN - Non active DUT ground pin
            - #PINTYPE_NULL_PIN - Not a DUT pin (usually used to identify internal bond pins)
            - #PINTYPE_RESOURCE_PIN General resource, way to disable pin type features
            - #PINTYPE_RF_PIN - RF pin
            - #PINTYPE_SERDES_PIN - Serdes DUT pin
            - #PINTYPE_TMU_PIN - TMU pin
            - #PINTYPE_VI_PIN - DUT power pin <br>
            The Null PinType is typically used to identify internal nodes
            that are connected on another package or in probe. Selecting the Null PinType
            disables all loading of patterns removing the need to separate patterns for
            different packages.

            The Resource PinType is used to identify a adapter board
            resource pin which does not need the features of the PinType for protection of
            the DUT or for defaults on how to program the setup objects.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell #PINTYPE_TYPE enumerated:
                             - #PINTYPE_CBIT_PIN - Used to identify control bits.
                             - #PINTYPE_DIGITAL_PIN - Digital DUT pin.
                             - #PINTYPE_DSP_PIN - DSP (DIG/AWG) pin.
                             - #PINTYPE_GROUND_PIN - Non active DUT ground pin.
                             - #PINTYPE_NULL_PIN - Not a DUT pin (typically internal node).
                             - #PINTYPE_RESOURCE_PIN - General resource, way to disable type features.
                             - #PINTYPE_RF_PIN - RF pin.
                             - #PINTYPE_SERDES_PIN - Serdes DUT pin.
                             - #PINTYPE_TMU_PIN - TMU pin.
                             - #PINTYPE_VI_PIN - DUT power pin.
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
            PintypeTypeS type = pt1.GetBasicType();
            @endcode
            @par See also
            - GetDirection() method - get pin direction from PinType.
            - GetMode() method - get pin mode from PinType.
            */    
            PintypeTypeS      GetBasicType() const;

            /**
            @par Synopsis
            - PintypeDirectionS myDirection = myPinType.GetDirection ();
            @par Description
                    
            The GetDirection method returns the DUT pin direction assigned
            to the PinType. This field is used as the default in ambiguous situations by
            the digital drivers and otherwise is only informational.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell #PINTYPE_DIRECTION enumeration:          
                             - #PINTYPE_INPUT - tester drives into DUT.          
                             - #PINTYPE_OUTPUT - DUT drives into tester          
                             - #PINTYPE_BIDIRECT - DUT pin is an I/O pin. 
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
            PintypeDirectionS dir =
            pt1.GetDirection();
            @endcode
            @par See also
            - GetBasicType() method - get pin basic type from PinType.
            - GetMode() method - get pin mode from PinType.
            */
            PintypeDirectionS GetDirection() const;

            /**
            @par Synopsis
            - DIGITAL_LOAD_MODE myLoadMode = myPinType.GetMode ();
            @par Description
                    
            The GetMode method returns the pin mode field of the PinType.
            This field is used as a default for the digital drivers for the output loading
            mode of the DUT pin. This method will return #DIGITAL_LD_MODE_OFF for any
            PinType where the basic type is not equal to #PINTYPE_DIGITAL_PIN.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell #DIGITAL_LOAD_MODE enumerated:          
                            - #DIGITAL_LD_MODE_OFF - Active load disabled.
                            - #DIGITAL_LD_MODE_ACTIVE_LOAD - Load under pattern control.
                            - #DIGITAL_LD_MODE_RLOAD - Programmable resistive load to 
                              Vref under pattern control, on when driver is off, 
                              off when driver is on.          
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
            DIGITAL_LOAD_MODE mode = pt1.GetMode();
            @endcode
            @par See also
            - GetBasicType() method - get pin basic type from PinType.
            - GetDirection() method - get pin direction from PinType.
            */
            DigitalLoadModeS  GetMode() const;

            /**
            @par Synopsis
            - bool myPowerEnabled = myPinType.GetManagedPower ();
            @par Description
                    
            The GetManagedPower method returns the state of the Managed
            Power enable of the PinType. The Managed Power field is used for ultra high
            current supplies (such as the ECPS+ instrument) to monitor the supplies and
            insure that the instrument stays within safe operating conditions. This
            parameter is valid on the HighPower type of PinType. The feature gives the user
            access to 50% more current at the possible expense of injected wait time during
            program execution.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Bool variable\, if true the user has specified managed power for 
                        this PinType\, if false the user has not specified managed power. }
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
            if (pt1.GetManagedPower()) {
            }
            @endcode
            @par See also
            */
            bool GetManagedPower() const;

            /**
            @par Synopsis
            - PinML myPins = myPinType.GetPins ();
            @par Description
                    
            The GetPins method will return a pin group representing the set
            of device pins that are assigned to this PinType. The order of the pins in the
            group will be arbitrary. The set of pins can change as a function of the
            Adapterboard resolve.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PinML variable representing the set of device pins assigned to the PinType. }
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
            PinML pt_pins = pt1.GetPins();
            if (pt_pins.Valid()) {
            }
            @endcode
            @par See also
            */
            PinML GetPins() const;

            /**
            @par Synopsis
            - int myConstraintCount = myPinType.GetNumberOfConstraints ();
            @par Description
                    
            The GetNumberOfConstraints method will return the number of
            valid user constraint fields for the PinType. The user constraints are also
            called The number of constraints changes with the type of the PinType. The
            Constraint fields can be seen in the PackageTool under the PinType editor when
            the "Show Parameters" field is selected. This method is used to iterate through
            the other Constraint methods of the PinType.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the number of user constraint fields available 
                        for the PinType given assigned type. }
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
            int num_cs = pt1.GetNumberOfConstraints();
            @endcode
            @par See also
            - GetConstraintName() method - read the name of the constraint based off index.        
            - GetUserConstraint() method - read the user assigned value of constraint based off index.
            */
            int GetNumberOfConstraints() const;

            /**
            @par Synopsis
            - StringS myConstraintName = myPinType.GetConstraintName (Index)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the 
                        number returned from the GetNumberOfConstraints method. }
              @endrow
            @endtable
            @par Description
                      
            The GetConstraintName method returns the name of a constraint
            based off an index. The name should be the same name as appears in the
            Parameters table in the PinType editor of the PackageTool.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ The index of the specific parameter (row) of the user constraint table. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ A string variable containing a valid string representing the 
                        constraint name. }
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
            int num_cs = pt1.GetNumberOfConstraints();
            for (int ii = 0; ii < num_cs; ii++) {
             StringS cs_name = pt1.GetConstraintName(ii);
            }
            @endcode
            @par See also        
            - GetNumberOfConstraints() method - get number of constraint parameters for PinType.        
            - GetUserConstraint() method - read the user assigned value of constraint based off index.
            */
            StringS GetConstraintName( int Index ) const;

            /**
            @par Synopsis
            - FloatM myConstraint = myPinType.GetUserConstraint (Index, Column);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int Index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the 
                        number returned from the GetNumberOfConstraints method. }
              @endrow
              @startrow
                 @cell{ #PINTYPE_COL_TYPE Column }
                 @cell{ I }
                 @startcell Enumerated value for which of the parameter columns to read, 
                        one of:          
                             - #PINTYPE_COL_MIN          
                             - #PINTYPE_COL_MAX 
                 @endcell
              @endrow
            @endtable
            @par Description
                         
            The GetUserConstraint method will return the floating point
            value assigned to a user constraint based off a specified index into the
            parameters and a specified column type, either minimum or maximum constraint.
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ The index of the specific parameter (row) of the user constraint table. }
              @endrow
              @startrow
                 @cell{ Column }
                 @cell{ Which column of the PinType parameters to read the value from\, 
                        either the minimum constraint column or the maximum constraint column. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ A valid floating point value or UTL_VOID if the user has not 
                        specified anything in the specified parameter cell (indicates that 
                        the cell is empty). }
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
            int num_cs = pt1.GetNumberOfConstraints();
            for (int ii = 0; ii < num_cs; ii++) {
             if (pt1.GetConstraintValue(ii, PINTYPE_COL_MIN) != UTL_VOID) {
             }
             if (pt1.GetConstraintValue(ii, PINTYPE_COL_MAX) != UTL_VOID) {
             }
            }
            @endcode
            @par See also
            - GetNumberOfConstraints() method - get number of constraint parameters for PinType.
            - GetConstraintName() method - read the name of the constraint based off index.
            */
            FloatM  GetUserConstraint( int Index,
                                       const PintypeColTypeS& Column ) const;

            /**
            @par Synopsis
            - PinType myPinType = PinType::Find (Name);
            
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
                      
            The Find static method is used to look up a Unison PinType
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison PinType to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type PinType which will be either invalid or a valid reference to the requested PinType. If the Name parameter matches a Unison object of a different type than PinType\, an invalid object reference will be returned. }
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
            PinType pt1 = PinType::Find("InputPins");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static PinType Find( const StringS & ); // finds an object by name

            /** See @ref Find() */
            static PinType Find( const char * );    // finds an object by name
    
    
        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------

