////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  SyncTable.h
// Created: Thursday December 10, 2009
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2009/12/10       Initial implementation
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
    @brief Defines @ref SyncTableAPIs "SyncTable" object APIs */
    /** @defgroup SyncTableAPIs SyncTable
    @{
    @ingroup ObjectAccess
    @par Description
            
    The SyncTable object is a reference to an instance of the
    Unison %SyncTable as programmed by the  
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">Pattern Setup Tool</a>.
    The SyncTable object provides read-only access to the parameters of
    the %SyncTable.

    The SyncTable and its SyncRef row entries can be used for
    instrument-to-instrument trigger connections, allowing one
    instrument to trigger activites on other listening
    instruments. For usage, see 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=subsection_SyncTable">PatternSetup Tool SyncTable and SyncRefs</a>.
    For information on hardware, including restrictions and limitations, see
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Diamond_Triggers&topic=section_Triggers">Triggers</a>.
    
    @par Instantiation
    
    The SyncTable is a reference object. It is not
    possible to create or delete %SyncTables. Please use the PatternSetupTool
    to perform these operations.
    */
    // ENUM DECLARATIONS *******************************************************
    enum SYNC_REF_TYPE
    {
        SYNC_REF_PIN,       ///< Pin based sync reference.
        SYNC_REF_PATTERN,   ///< Pattern based sync reference.
        SYNC_REF_NO_CONNECT ///< No connect sync reference
    };

    typedef EnumS<SYNC_REF_TYPE> SyncRefTypeS;

    // STRUCT DECLARATIONS *****************************************************
    /** @brief container for SyncTable SyncRef info */
    struct SyncTableRowInfo
    {
        StringS SyncRefName;      ///< Name of the sync reference.
        SyncRefTypeS Type;        ///< The type of sync reference.
        PinML SourcePin;          ///< Pin designated as the trigger source.
        PinML DestinationPins;    ///< Pin or Pins designated to receive the trigger.
        bool GlobalFlag;          /**< @brief Make a trigger connection from the SyncBus into the digital hardware.
                                       Supported on X-Series only. */
        char GroupId;             /**< @brief Character to indicate common SyncBus latency
                                   requirements across different sync references.
                                   Supported on X-Series only. */
    };

    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************

    /** @brief %Object used for trigger definitions as set in the %PatternSetup Tool */
    class SyncTable : public Object
    {
        public:
            /**
            Initialization constructor and operator equal
            @par Synopsis
            
            - SyncTable mySyncTable(Name);
            - SyncTable mySyncTable = Name;
            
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
            - ERR0013 - Object not found.
            - ERR0014 - Object does not match type.
            @par Examples
            @code
SyncTable hdr1 = "SyncRef1";
bin1 = "SynRef2";
            @endcode
            @par See also
                    
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            SyncTable();
            /** See @ref SyncTable() */
            SyncTable( const Object & );
            /** See @ref SyncTable() */
            SyncTable( const SyncTable & );
            /** See @ref SyncTable() */
            explicit SyncTable( const MagicVar & );
            /** See @ref SyncTable() */
            SyncTable( const StringS & );
            /** See @ref SyncTable() */
            SyncTable( const char * );
            /** See @ref SyncTable() */
            ~SyncTable();

            /** See @ref SyncTable() */
            SyncTable & operator= ( const Object & );
            /** See @ref SyncTable() */
            SyncTable & operator= ( const SyncTable & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            
            - SyncTable mySyncTable = SyncTable::Find (Name);
            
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
                      
            The Find static method is used to look up a Unison SyncTable
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison SyncTable to look up in the form of a StringS 
                        structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type SyncTable which will be either invalid or a valid 
                        reference to the requested SyncTable. If the Name parameter matches 
                        a Unison object of a different type than SyncTable\, an invalid 
                        object reference will be returned. }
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
SyncTable hdr1 = SyncTable::Find("SyncTable1");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static SyncTable Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static SyncTable Find( const char * );    // finds an object by name

            /**
            @par Synopsis
            
            - int mySyncID = mySyncTable.GetIdentifier ();
            
            @par Description
            
            The GetIdentifier returns a unique integer that the system software
            assigns to each SyncTable. This number provides the user with a
            way to associate a unique number to a SyncTable.
            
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
            
            @par Errors
            
            - ERR0010 - Invalid object.
            
            @par Examples
            
            @code
int syncTable_id = st1.GetIdentifier();
            @endcode
            
            @par See Also
            
            -  GetRowInfo() - use the ID to get the SyncTable row info
            */
            int GetIdentifier() const;
            /**
            @par Synopsis
            
            - int myRowCount = mySyncTable.GetNumberOfRows ();
            
            @par Description
                    
            The GetNumberOfRows method returns the number of rows
            (SyncRefs) on the SyncTable as programmed in the
            PatternSetupTool. 

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the total number of rows on the SyncTable. }
              @endrow
            @endtable
            
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            @par Examples
            @code
int num_rows = st1.GetNumberOfRows();
            @endcode
            @par See also
            - SyncTableRowInfo method - get row information on a specified row.
            */
            int GetNumberOfRows() const;
            /**
            @par Synopsis
            
            - SyncTableRowInfo myRowInfo = mySyncTable.GetRowInfo (RowIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int RowIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned from the GetNumberOfRows method. }
              @endrow
            @endtable
            @par Description
                      
            The GetRowInfo method returns the programmed SyncRef information on the
            specified row of the SyncTable.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ RowIndex }
                 @cell{ Integer indicating the row to read the information from. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return  }
                 @cell{ Single site structure #SyncTableRowInfo containing one SyncRef}          
              @endrow
            @endtable
            
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter
            @par Examples
            @code
int num_rows = st1.GetNumberOfRows();
for (int row = 0; row < num_rows; row++) {
 SyncTableRowInfo row = st1.GetRowInfo(row);
}
            @endcode
            @par See also
            - GetNumberOfRows method - get row information on a specified row.
            */
            SyncTableRowInfo GetRowInfo(int) const;
        private:
    };
  /** @} end SyncTable */

} // namespace UTL
//------------------------------------------------------------------------------

