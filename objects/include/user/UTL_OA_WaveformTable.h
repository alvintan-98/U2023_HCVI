////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  WaveformTable.h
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
#include "UnisonObjectsCommon.h"

// UTL namespace
namespace UTL
{
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************
    /** @file
    @brief Defines @ref WaveformTableAPIs "WaveformTable" object APIs */
    /** @defgroup WaveformTableAPIs WaveformTable 
    @{
    @ingroup ObjectAccess
    The WaveformTable object is a reference to an instance of the Unison WaveformTable
    object as programmed in the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=subsection_WaveformTableEditor">Waveform Table Editor</a>
     section of the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">PatternSetupTool</a>.
    */

    /** @brief %Object used for digital patterns */
    class WaveformTable : public Object
    {
        public:
            /**
            @par Synopsis
            
            - WaveformTable myWaveformTable = Name;
            - WaveformTable myWaveformTable(Name);
            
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
            method are supplied as a convenient way to lookup a Unison
            object by name. These services are functionally the same as
            the global GetObject() function. If the Unison object is not
            found they will fault, forcing the developer to fix the situation.
            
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
            
            @par Errors
            
            - ERR0013 - Object not found.
            
            - ERR0014 - Object does not match type.
            
            @par Examples
            
            @code
WaveformTable wf1 = "TS0_Timing";
wf1 = "TS1_Timing";
            @endcode
            
            @par See Also
            
            -  GetType() - Use of object type enumeration.
            -  GetObject() - Find object with faults enabled.
            */
            WaveformTable();

            /** See @ref WaveformTable() */
            WaveformTable( const Object & );

            /** See @ref WaveformTable() */
            WaveformTable( const WaveformTable & );

            /** See @ref WaveformTable() */
            explicit WaveformTable( const MagicVar & );

            /** See @ref WaveformTable() */
            WaveformTable( const StringS & );

            /** See @ref WaveformTable() */
            WaveformTable( const char * );
            ~WaveformTable();

            WaveformTable & operator= ( const Object & );
            WaveformTable & operator= ( const WaveformTable & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            
            - int myWTId = myWaveformTable.GetIdentifier ();
            
            @par Description
            
            The GetIdentifier returns a unique integer that the system software
            assigns to each BitMap. This number provides the user with a
            way to associate a unique number to a BitMap.
            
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
int bm_id = bm1.GetIdentifier();
            @endcode
            
            @par See Also
            
            -  MemoryDescriptor.GetIdentifier() - same feature on MemoryDescriptor().
            */
            int    GetIdentifier() const;

            /**
            @par Synopsis
            
            - FloatM myWTPeriod = myWaveformTable.GetT0PeriodValue ();
            
            @par Description
            
            The GetT0PeriodValue method returns the present value of the T0 Period expression of the WaveformTable.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM variable representing the period value. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object.
            
            @par Examples
            
            @code
FloatM per = wf1.GetT0PeriodValue();
            @endcode
            
            @par See Also
            
            -  PatternSetup.GetTimingInfo() - read WaveformTable assignments.
            -  GetT0FrequencyValue() -  get T0 Frequency value.
            -  GetClockPeriodValue() -  get specified clock Period value.
            -  GetClockFrequencyValue() -  get specified clock Frequency value.
            */
            FloatM GetT0PeriodValue() const;
            
            /**
            @par Synopsis
            
            - FloatM myWTFreq = myWaveformTable.GetT0FrequencyValue ();
            
            @par Description
            
            The GetT0FrequencyValue method returns the present value of the T0 Frequency expression of the WaveformTable.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM variable representing the Frequency value. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object.
            
            @par Examples
            
            @code
FloatM per = wf1.GetT0FrequencyValue();
            @endcode
            
            @par See Also
            
            -  PatternSetup.GetTimingInfo() - read WaveformTable assignments.
            -  GetT0PeriodValue() -  get T0 Period value.
            -  GetClockPeriodValue() -  get specified clock Period value.
            -  GetClockFrequencyValue() -  get specified clock Frequency value.
            */
            FloatM GetT0FrequencyValue() const;
            
            /**
            @par Synopsis
            
            - FloatM myWTClockPeriod = myWaveformTable.GetClockPeriodValue ( clock_number );

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int clock_number }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero. }
              @endrow
            @endtable
            
            @par Description
            
            The GetClockPeriodValue method returns the present value of the specified clock Period expression of the WaveformTable.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ClockNumber }
                 @cell{ Valid clock number. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM variable representing the period value. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter
            
            @par Examples
            
            @code
FloatM per = wf1.GetClockPeriodValue( clock_num );
            @endcode
            
            @par See Also
            
            -  PatternSetup.GetTimingInfo() - read WaveformTable assignments.
            -  GetT0PeriodValue() -  get T0 Period value.
            -  GetT0FrequencyValue() -  get T0 Frequency value.
            -  GetClockFrequencyValue() -  get specified clock Frequency value.
            */
            FloatM GetClockPeriodValue(int clock_number) const;

            /**
            @par Synopsis
            
            - FloatM myWTClockFreq = myWaveformTable.GetClockFrequencyValue ( clock_number );

            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int clock_number }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero. }
              @endrow
            @endtable
            
            @par Description
            
            The GetClockFrequencyValue method returns the present value of the specified clock Frequency expression of the WaveformTable.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ClockNumber }
                 @cell{ Valid clock number. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatM variable representing the Frequency value. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter
            
            @par Examples
            
            @code
FloatM per = wf1.GetClockFrequencyValue( clock_num );
            @endcode
            
            @par See Also
            
            -  PatternSetup.GetTimingInfo() - read WaveformTable assignments.
            -  GetT0PeriodValue() -  get T0 Period value.
            -  GetT0FrequencyValue() -  get T0 Frequency value.
            -  GetClockPeriodValue() -  get specified clock Period value.
            */
            FloatM GetClockFrequencyValue(int clock_number) const;

            /**
            @par Synopsis
            
            - int myWTRowCount = myWaveformTable.GetNumberOfRows ();
            
            @par Description
            
            The GetNumberOfRows method returns the number of WaveformRow objects in the WaveformTable.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value greater than or equal to zero. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object.
            
            @par Examples
            
            @code
int num_rows = wf1.GetNumberOfRows();
            @endcode
            
            @par See Also
            
            -  GetRowInfo() - read the information on the WaveformRow.
            -  GetNumberOfSubRows() - number of subrows.
            */
            int              GetNumberOfRows() const;

            /**
            @par Synopsis
            
            - int myWTSubRowCount = myWaveformTable.GetNumberOfSubRows ();
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int main_row_index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero. }
              @endrow
            @endtable
            
            @par Description
            
            The GetNumberOfSubRows method returns the number of WaveformRow objects in the WaveformTable for the specified main row.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ RowIndex }
                 @cell{ Valid row number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value greater than or equal to zero. }
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter
            
            @par Examples
            
            @code
int num_rows = wf1.GetNumberOfSubRows( main_row );
            @endcode
            
            @par See Also
            
            -  GetRowInfo() - read the information on the WaveformRow.
            -  GetNumberOfRows() - number of rows.
            */
            int              GetNumberOfSubRows(int main_row_index) const;

            /**
            @par Synopsis
            
            - WaveformRowInfo myWTRowInfo = myWaveformTable.GetRowInfo ( row_index );
            - WaveformRowInfo myWTRowInfo = myWaveformTable.GetRowInfo ( row_index, sub_row_index );
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int row_index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero. }
              @endrow
              @startrow
                 @cell{ int sub_row_index }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero. }
              @endrow
            @endtable
            
            @par Description
            
            The GetRowInfo method returns the information assigned to a
            WaveformRow specified by the index.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ RowIndex }
                 @cell{ Valid row number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ SubRowIndex }
                 @cell{ Optional valid subrow number. If the value is out of range the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell
                 #WaveformRowInfo Structure: 
				   - int Identifier - WaveformRow identifier number. 
				   - StringS Tag - WaveformRow name. 
				   - PinML Pins - Pins assigned to WaveformRow. 
				   - StringS Alias - Alias characters separated by comma. 
				   - EdgeEventS1D DriveEvents - Array of edge events for drive. 
				   - FloatM1D DriveTiming - Array of timing values for drive. 
				   - EdgeEventS1D CompareEvents - Array of edge events for compare. 
				   - FloatM1D CompareTiming - Array of timing values for compare. 
				  @endcell
              @endrow
            @endtable
            
            @par Errors
            
            - ERR0010 - Invalid object.
            
            - ERR0002 - Invalid parameter
            
            @par Examples
            
            @code
WaveformRowInfo info = obj.GetRowInfo(index);
            @endcode
            
            @par See Also
            
            -  WaveformTable() - various services.
            */
            WaveformRowInfo GetRowInfo( int row_index ) const;

            /** See @ref GetRowInfo() */
            WaveformRowInfo GetRowInfo( int row_index, int sub_row_index ) const;

            /**
            @par Synopsis
            
            - WaveformTable myWaveformTable = WaveformTable::Find("myWTName")
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS which the compiler will create from a string as needed. }
              @endrow
              @startrow
                 @cell{ OBJECT_TYPE Type }
                 @cell{ I }
                 @cell{ #OBJECT_TYPE enumerated value. }
              @endrow
            @endtable
            
            @par Description
            
            The Find method will do a safe search for a Unison object
            with the specified name. If the Unison object is found a valid
            Object will be returned. If the Unison object is not found
            #UTL_VOID will be returned. If the optional type parameter is
            used, the lookup of the name will be restricted to Unison
            objects that match the specified type. This method is implemented
            as a static method so it can be called without the context of
            a valid Object. This method has the same functionality as the
            global FindObject function and is provided for convenience.
            
            @starttable 
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison object to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Type }
                 @cell{ Optional object type parameter to reduce the look up to objects of a specific type. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Valid Object variable if the Unison object is found or #UTL_VOID if the Unison object is not found. }
              @endrow
            @endtable
            
            @par Examples
            
            @code
WaveformTable myWaveformTable = WaveformTable::Find("WTName");                    
Object obj = Object::Find("MyLevels");
obj = obj.Find("MySpec");
            @endcode
            
            @par See Also
            
            -  FindObject() - Look up of an existing object by name.
            -  CreateObject() - Creating a support object variation
            */
            static WaveformTable Find( const StringS & ); // finds an object by name

            /** See @ref Find() */
            static WaveformTable Find( const char * );    // finds an object by name


        private:
    };
    /** @} */
} // namespace UTL
//------------------------------------------------------------------------------

