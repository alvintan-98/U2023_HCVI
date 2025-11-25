////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  PatternBurst.h
// Created: Thursday August 02, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/02       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "UTL_OA_Expression.h"
#include "UTL_OA_Pattern.h"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
namespace UTL
{
// ENUM DECLARATIONS ***********************************************************
/** @file
@brief Defines @ref PatternBurstAPIs "PatternBurst" object APIs */
/** @defgroup PatternBurstAPIs PatternBurst
@{
@ingroup ObjectAccess
*/
    /** @defgroup PatternBurst_Enums PatternBurst API Support Enums
    @{
    @ingroup PatternBurstAPIs
    @par PatternBurst Support Enums

    These enumerations allow the driver to restrict the user to a fixed
    list of options or actions.
        
    @par Enum Typedefs
               
    The typedefs supply ready-made EnumS and EnumM
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #BURST_ACTION values to the my_mode argument.

    @code
IntS MyRoutine(BurstActionM my_mode)
{
    
    @endcode
*/
    typedef EnumS<BURST_ACTION>          BurstActionS;	// BURST_ACTION Enum is declared in DigitalEnums.h
    typedef EnumM<BURST_ACTION>          BurstActionM;	// BURST_ACTION Enum is declared in DigitalEnums.h


// STRUCT DECLARATIONS *********************************************************
    /** @brief Struct used for digital PatternBurst objects */
   struct PatternBurstRowInfo
   {
         StringS         Tag;        ///< Tag name of row.
         Expression      StartLabel; ///< Start Pattern label expression.
         Expression      EndLabel;   ///< End Pattern label expression.
         Expression      ActionExpr; ///< Action event expression.
         BurstActionS    Action;     ///< Actual Action event.
         Pattern         Pat;        ///< Pattern object.
   };

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	/** @} end PatternBurst_Enums */
    /** @brief %Object used for digital patterns
    */
    class PatternBurst : public Object
    {
    /** @addtogroup PatternBurstAPIs
    @{
    @ingroup ObjectAccess
    
    The PatternBurst object is a reference to an instance of the
    Unison PatternBurst object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">Pattern Setup Tool</a>.
    */
        public:

            
        /**
        @par Synopsis
        
        - PatternBurst myPatternBurst(Name);
        - PatternBurst myPatternBurst = Name;
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS Name }
             @cell{ I }
             @cell{ The burst name string is composed of a PatternSetup object name and a Burst name separated by a period (&lt;patsetup&gt;.&lt;burst&gt;). }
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
                  
        - ERR0013 - Object not found.
        - ERR0014 - Object does not match type.

        @par Examples
        
        @code
PatternBurst burst1("DSPPatSetup.DSPPatBurst");
PatternBurst burst2 = "DSPPatSetup.FuncBurst";
burst1 = "DSPPatSetup.StressBurst";
        @endcode
        @par See also
                
        - GetType() - Use of object type enumeration.
        - GetObject() - Find object with faults enabled.
        */
        
                    PatternBurst();
                    
                    /** See @ref PatternBurst() */    
                    PatternBurst( const Object & );
                    
                    
                    
                    /** See @ref PatternBurst() */    
                    PatternBurst( const PatternBurst & );
                    
                    
                    /** See @ref PatternBurst() */    
                    explicit PatternBurst( const MagicVar & );
                    
                    
                    
                    /** See @ref PatternBurst() */    
                    PatternBurst( const StringS & );
                    
                    
                    
                    /** See @ref PatternBurst() */    
                    PatternBurst( const char * );
                    
                    
                    
                    /** See @ref PatternBurst() */    
                    ~PatternBurst();
            
                    
                    /** See @ref PatternBurst() */    
                    PatternBurst & operator= ( const Object & );
                    
                    
                    /** See @ref PatternBurst() */    
                    PatternBurst & operator= ( const PatternBurst & );
                    /** @cond OMIT */
                    OA_INHERIT_ASSIGN(Object);
                    /** @endcond */
           
        /**
        @par Synopsis
        
        - int myBurstID = myPatternBurst.GetIdentifier ();
        
        @par Description
                
        The GetIdentifier returns a unique integer that the system
        software assigns to each PatternBurst. This number provides the user with a way to
        associate a unique number to a PatternBurst.
                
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
int burst_id = burst1.GetIdentifier();
        @endcode
        @par See also
                
        - Pattern.GetIdentifier() - same feature on Pattern object.
        */
        
        
                     int GetIdentifier () const;
                    
                    
        /**
        @par Synopsis
        
        - int myPatCount = myPatternBurst.GetNumberOfPatterns ();
        
        @par Description
                
        The GetNumberOfPatterns method returns the total number of
        unique patterns referenced in the PatternBurst. The user can then use the
        GetPattern() method to read each pattern.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer representing the total number of unique patterns in the PatternBurst. This is the list of patterns loaded by the PatternBurst. }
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
int num_pats = burst1.GetNumberOfPatterns();
        @endcode
        @par See also
                
        - GetPattern() - read a pattern out of the list.
        */
        
        
                    int GetNumberOfPatterns () const;
                    
        /**
        @par Synopsis
        
        - Pattern myPattern = myPatternBurst.GetPattern (PatIndex);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ PatIndex }
             @cell{ I }
             @cell{ Integer value greater than or equal to zero and less than the value returned from the GetNumberOfPatterns method. }
          @endrow
        @endtable
                  
        @par Description
                  
        The GetPattern method returns a pattern from a specified pattern
        index. This method provides the user with the ability to get every unique
        pattern referenced by the PatternBurst. The list of patterns is the pattern
        load list of patterns. There is no significance to the order of the pattern
        indexes.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ PatIndex }
             @cell{ Integer value representing the pattern index. If the value is not valid the method will error. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Pattern object from the specified index. Should always be valid. }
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
int num_pats = burst1.GetNumberOfPatterns();
for (int ii = 0; ii < num_pats; ii++) {
 Pattern Pat = burst1.GetPattern(ii);
}
        @endcode
        @par See also
                
        - GetNumberOfPatterns() - number of patterns in list.
        */
        
                    
                    Pattern GetPattern ( const int PatIndex ) const;
                    
                    
        /**
        @par Synopsis
        
        - int myStopCount = myPatternBurst.GetStopCount ();
        
        @par Description
                
        The GetStopCount method returns the present setting of the
        StopCount field of the PatternBurst as seen in the 
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">Pattern Setup Tool</a>.
        If using the Multiple Time Domain, it will return the Reference Domain and DataRatio
        perspective of the stop count and that the value for all other Domain and
        DataRatio combinations will be computed based off the Domain Ratios and
        Data Ratios specified in the Patterns. The Reference is the highest DataRatio
        of the first Domain identified in the setup.
         
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer representing the StopCount value. If the field in the PatternSetupTool is empty\, this method will return a negative one (-1). }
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
int present_stop = burst1.GetStopCount();
        @endcode
        @par See also
                
        - SetStopCount() - setting the stop count of the burst.
        - SetIgnoreCount() - setting the ignore fail count value of the burst.
        - GetIgnoreCount() - read present ignore fail count value of the burst.
        */
        
        
                    
                    int GetStopCount () const;
                    
                    
        /**
        @par Synopsis
        
        - myPatternBurst.SetStopCount (Count);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ Count }
             @cell{ I }
             @cell{ Integer value between -1 and positive full scale. }
          @endrow
        @endtable
        @par Description
                  
        The SetStopCount method is used to temporarily override the stop
        cycle count of a PatternBurst. The user can manipulate this field and
        re-execute the pattern burst. Writing a value less than 1 will negate
        the stop cycle count feature of a PatternBurst.
        If using the Multiple Time Domain, it will assume the specified stop count
        to be in the perspective of the Reference Domain and DataRatio and
        that the value for all other Domain and DataRatio combinations will be
        computed based off the Domain Ratios and Data Ratios specified in the Patterns.
        The Reference is the highest DataRatio of the first Domain identified in the setup.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Count }
             @cell{ Integer value representing the desired stop count. Enter a value less than 1 to negate the StopCount feature of a PatternBurst. }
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
burst1.SetStopCount(20000);
        @endcode
        @par See also
                
        - GetStopCount() - read the present stop count value of the burst.
        - SetIgnoreCount() - setting the ignore fail count value of the burst.
        - GetIgnoreCount() - read present ignore fail count value of the burst.
        */
        
                    
                    void SetStopCount ( const int Count );
                    
        /**
        @par Synopsis
        
        - int myIgnoreCount = myPatternBurst.GetIgnoreCount ();
        
        @par Description
                
        The GetIgnoreCount method returns the present setting of the
        IgnoreCount field of the PatternBurst as seen in the 
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">Pattern Setup Tool</a>.
        The IgnoreCount field controls a tester counter that will ignore failures until the
        cycle count reaches the counter providing a simple mechanism to ignore failures
        up to a point in the pattern.
        If using the Multiple Time Domain, it will return the Reference Domain and DataRatio
        perspective of the ignore count and that the value for all other Domain and
        DataRatio combinations will be computed based off the Domain Ratios and
        Data Ratios specified in the Patterns. The Reference is the highest DataRatio
        of the first Domain identified in the setup.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer representing the IgnoreCount value. If the field in the Pattern Burst is empty\, this method will return a negative one (-1). }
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
int present_ignore = burst1.GetIgnoreCount();
        @endcode
        @par See also
                
        - SetIgnoreCount() - setting the ignore fail count value of the burst.
        - SetStopCount() - setting the stop count of the burst.
        - GetStopCount() - read the present stop count value of the burst.
        */
        
                    
                    int GetIgnoreCount () const;
                    
        /**
        @par Synopsis
        
        - myPatternBurst.SetIgnoreCount (Count);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ Count }
             @cell{ I }
             @cell{ Integer value between -1 and positive full scale. }
          @endrow
        @endtable
        @par Description
                  
        The SetIgnoreCount method is used to temporarily override the
        ignore fail cycle count of a PatternBurst. The IgnoreCount field controls a
        tester counter that will ignore failures until the cycle count reaches the
        counter providing a simple mechanism to ignore failures up to a point in the
        pattern. The user can manipulate this field and re-execute the pattern burst.
        Writing a value less than 1 will negate the ignore fail cycle count feature of a PatternBurst.
        If using the Multiple Time Domain, it will assume the specified ignore count
        to be in the perspective of the Reference Domain and DataRatio and
        that the value for all other Domain and DataRatio combinations will be
        computed based off the Domain Ratios and Data Ratios specified in the Patterns.
        The Reference is the highest DataRatio of the first Domain identified in the setup.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Count }
             @cell{ Integer value representing the ignore fail count. Enter a value less than 1 to negate the IgnoreCount feature of a PatternBurst. }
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
burst1.SetIgnoreCount(10000);
        @endcode
        @par See also
                
        - GetIgnoreCount() - read present ignore fail count value of the burst.
        - SetStopCount() - setting the stop count of the burst.
        - GetStopCount() - read the present stop count value of the burst.
        */
        
                    
                    void SetIgnoreCount ( const int Count );
                    
                    
        /**
        @par Synopsis
        
        - int myPatRowCount = myPatternBurst.GetNumberOfRows ();
        
        @par Description
                
        The GetNumberOfRows method returns the number of rows on the
        PatternBurst as programmed in the 
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">Pattern Setup Tool</a>.
                
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Integer representing the total number of rows on the PatternBurst. }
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
int num_rows = burst1.GetNumberOfRows();
        @endcode
        @par See also
                
        - GetRowInfo() method - get row information on a specified row.
        */
        
        
                    int GetNumberOfRows () const;
                    
                    
        /**
        @par Synopsis
        
        - PatternBurstRowInfo myPatRowInfo = myPatternBurst.GetRowInfo (RowIndex);
        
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
                  
        The GetRowInfo method returns the programmed information on the
        specified row of the PatternBurst.
                  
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
             @cell{ Single site structure:          
			 - StringS Tag - Optional tag name of row.          
			 - Expression StartLabel - Optional starting pattern label expression.          
			 - Expression EndLabel - Optional ending pattern label expression.          
			 - Expression ActionExpr - Burst: Action expression.          
			 <p>
             #BURST_ACTION Action - One of:          
			 - #ACTION_NOACTION - No action.          
			 - #ACTION_ENTER_EXIT - Execute this pattern   
			 - #ACTION_REFERENCE - Reference pattern definition.          
			 - #ACTION_ERROR - Some error on row.          
			 <p>
			 - Pattern Pat - Pattern object. }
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
int num_rows = burst1.GetNumberOfRows();
for (int row = 0; row < num_rows; row++) {
 PatternBurstRowInfo row = burst1.GetRowInfo(row);
}
        @endcode
        @par See also
                
        - GetNumberOfRows() - get number of rows on the PatternBurst.
        */
        
                    
                    PatternBurstRowInfo GetRowInfo ( const int RowIndex ) const;
                    
                    
        /**
        @par Synopsis
        
        - PatternBurst myPatternBurst = PatternBurst::Find (Name);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS Name }
             @cell{ I }
             @cell{ The burst name string is composed of a PatternSetup object name and a Burst name separated by a period (&lt;patsetup&gt;.&lt;burst&gt;). }
          @endrow
        @endtable
        @par Description
                  
        The Find static method is used to look up a Unison PatternBurst
        based on a specified name.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
             @cell{ Name of Unison PatternBurst to look up in the form of a StringS structured variable. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Variable of type PatternBurst which will be either invalid or a valid reference to the requested PatternBurst. If the Name parameter matches a Unison object of a different type than PatternBurst\, an invalid object reference will be returned. }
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
PatternBurst pb1 = PatternBurst::Find("PatSetup1.Burst1");
        @endcode
        @par See also
                
        - FindObject() - Look up of an existing object by name.
        */


            static PatternBurst Find( const StringS & ); // finds an object by name
            
            
            /** See @ref Find() */    
            static PatternBurst Find( const char * );    // finds an object by name
    
    
        private:
    };
	/** @} end PatternBurstAPIs */
}
//------------------------------------------------------------------------------

