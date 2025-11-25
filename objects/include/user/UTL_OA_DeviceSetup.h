////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Cohu Corporation  2022
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  DeviceSetup.h
// Created: Monday June 6, 2022
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2022/06/06       Initial implementation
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
    @brief Defines @ref DeviceSetupAPIs "DeviceSetup" object APIs */
    /** @brief %Object for access to DeviceSetup's setup in %Test-IP */
    /** @defgroup DeviceSetupAPIs DeviceSetup
    @{
    @ingroup ObjectAccess
    @par Description

    The DeviceSetup object will be used to prepare the DUT for testing.
    It will be used to transition the DUT from its current state to its new state prior to the test.
    The DeviceSetup object will not include any test or measure functionality, only device setup.

    @par Instantiation

    The DeviceSetup object is a reference object. It is not possible to
    create or delete DeviceSetup objects. Please use the DeviceSetup editor in Testool under the "Panels"
    tab in the TestTool browser to perform these operations.
    */

    // STRUCT DECLARATIONS *********************************************************
    /** @brief Struct used for a DeviceSetup's task row.  Data is not modifiable */
    struct DeviceSetupRow
    {
        StringS     tag;        /**<Tag assigned to row.*/
        StringS     task;       /**<Task assigned to row.*/
        PinML       pins;       /**<Pins assigned to row.*/
        Expression  value;      /**<Value assigned to row.*/
        StringS     comment;    /**<Comment assigned to row.*/
    };

    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************
    class DeviceSetup : public Object
    {
        public:
            /**
            @par Synopsis
            - DeviceSetup myDeviceSetup(Name);
            - DeviceSetup myDeviceSetup = Name;
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from a 
                        string as needed. }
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
                 @cell{ Name of Unison object to look up in the form of a StringS structured variable. }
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
// The following statement creates a reference ("deviceSetup1") to a 
// DeviceSetup object (named "MyDeviceSetup1") that exists in the program.

DeviceSetup deviceSetup1 = "MyDeviceSetup1";

// The following statement changes the DeviceSetup object referenced by 
// "deviceSetup1". "deviceSetup1" is now a reference to a different DeviceSetup object, 
// "MyDeviceSetup2".

deviceSetup1 = "MyDeviceSetup2";
            @endcode
            @par See also        
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            DeviceSetup();
            DeviceSetup( const Object & );
    	    /** See @ref DeviceSetup( const Object & ) */
            DeviceSetup( const DeviceSetup & );
	    /** See @ref DeviceSetup( const Object & ) */
            explicit DeviceSetup( const MagicVar & );
	    /** See @ref DeviceSetup( const Object & ) */
            DeviceSetup( const StringS & );
    	    /** See @ref DeviceSetup( const Object & ) */
            DeviceSetup( const char * );
            ~DeviceSetup();

            /** See @ref DeviceSetup() */    
            DeviceSetup & operator= ( const Object & );
            /** See @ref DeviceSetup() */
            DeviceSetup & operator= ( const DeviceSetup & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

        /**
        @par Synopsis
        
        - DeviceSetup myDeviceSetup = DeviceSetup::Find(Name);
        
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
        
        The Find static method is used to look up an Unison DeviceSetup based on a specified name.
        
        @starttable 
        @startrow
            @header{ Argument }
            @header{ Description }
        @endrow
        @startrow
            @cell{ Name }
            @cell{ Name of Unison DeviceSetup to look up in the form of a StringS structured variable. }
        @endrow
        @startrow
            @cell{ Return }
            @cell{ Variable of type DeviceSetup which will be either
                    invalid or a valid reference to the requested DeviceSetup.
                    If the Name parameter matches an enVision object
                    of a different type than DeviceSetup\, an invalid object reference will be returned. }
        @endrow
        @endtable
        
        @par Examples
        
        @code
    DeviceSetup DeviceSetup1 = DeviceSetup::Find("DeviceSetup1");
        @endcode
        
        @par See Also
        
        -  FindObject() function - Look up of an existing object by name.
        */
        static DeviceSetup Find(const StringS &);
        /** See @ref Find() */
        static DeviceSetup Find(const char *);

        /**
        @par Synopsis
        - bool myDeviceSetupOK = myDeviceSetup.Execute();
        @par Description
                
        The Execute method will execute the DeviceSetup.
        False will be returned if the execution contains a resolver error or has been aborted from the GUI.
                
        @starttable
            @startrow
                @header{ Argument }
                @header{ Description }
            @endrow
            @startrow
                @cell{ Return }
            @cell{ False if failed to execute, true otherwise. }
            @endrow
        @endtable
        
        @par Errors
        - ERR0010 - Invalid object
        
        @par Examples
        
        @code
        bool status = deviceSetup1.Execute();
        @endcode
        */
        bool Execute() const;

        /**
        @par Synopsis

        - int myRowsCount = myDeviceSetup.GetNumRows();

        @par Description
                
        The GetNumRows method returns the total number of
        rows in the DeviceSetup object.
                
        @starttable
            @startrow
                @header{ Argument }
                @header{ Description }
            @endrow
            @startrow
                @cell{ Return }
                @cell{ Integer value greater than or equal to zero representing the number of 
                    rows in the DeviceSetup object. }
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
        int num_rows = myDeviceSetup.GetNumRows();
        @endcode
        */
        int GetNumRows() const;

        /**
        @par Synopsis
        - DeviceSetupRow deviceSetupRow = myDeviceSetup.GetRow(0);
        @par Description
                
        The GetRow method returns a data structure that is associated with the indexed row
                
        @starttable
            @startrow
                @header{ Argument }
                @header{ Description }
            @endrow
            @startrow
                @cell{ row_index }
                @cell{ Integer value to access specified index. }
            @endrow
            @startrow
                @cell{ Return }
                @cell{ An array of DeviceSetupRow data structures associated with the DeviceSetup Object. }
            @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR0010 - Invalid object
        - ERR0009 - Index access value is out of scope of rows count
        @par Examples  
        @code
        DeviceSetupRow deviceSetupRow = myDeviceSetup.GetRow(0);
        @endcode
        */
        DeviceSetupRow GetRow(int row_index) const;

        private:
    };
	/** @} */
} // namespace UTL
//------------------------------------------------------------------------------
