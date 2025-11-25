////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Levels.h
// Created: Tuesday August 14, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/14       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "UnisonDriversCommon.h"

// CONSTANT DECLARATION ********************************************************
    
namespace UTL
{
    /** @file
    @brief Defines @ref LevelsAPIs "Levels" object APIs */
    /** @defgroup LevelsAPIs Levels
    @{
    @ingroup ObjectAccess
    @par Description
            
    The Levels object is a reference to an instance of the Unison Levels
    object as programmed by the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_LevelsTool">Levels Tool</a>.
    The Levels object provides access to
    the parameters of the Levels object for read and situational modification.
            
    The Levels object is composed of an array of columns each of
    which represents a setup for a set of pins. Each column can be one of a set of
    types, digital setup, power setup, sequenced power setup, DC test setup, and DC
    reference setup. All column types have a column name, pin group field, and a
    sequence order field. The sequence order field is a number that resolves the order
    of execution using the rule of lowest number first and left to right when the
    numbers are equal. The interface to the Levels object below will present the
    information in proper sequence order instead of the order defined on the tool.
    
    @par Instantiation
    
    The Levels object is a reference object. It is not possible to
    create or delete Levels objects. Please use the LevelsTool or the
    %Object tab in the TestTool browser to perform these operations.
    */

// ENUM DECLARATIONS ***********************************************************
    /** Flow entry point */
    enum LEVELS_COL_TYPE
    {
      DIGITAL_COLUMN,            /**<Digital pin setup.*/
      SEQ_POWER_COLUMN,          /**<Sequenced power setup.*/
      DCTEST_COLUMN,             /**<DC test setup.*/
      VI_COLUMN,                 /**<VI setup.*/
      SERDES_COLUMN,             /**<Serdes pin setup.*/
      DIGITAL_CAL_COLUMN,        /**<Digital calibration setup.*/
      INVALID_COLUMN = -1,       /**<Designation for an invalid type*/
    };

    //--------------------------------------------------------------------------
    typedef EnumS<LEVELS_COL_TYPE>       LevelsColTypeS;
    typedef EnumM<LEVELS_COL_TYPE>       LevelsColTypeM;

// STRUCT DECLARATIONS *********************************************************
   /** @brief Struct used for Levels DigitalType columns */
   struct LevelsDigitalInfo
   {
     StringS Name;        /**<Name or title of column.*/
     PinML   Pins;        /**<Pins assigned to column.*/
     FloatM  Vil;         /**<DVL value.*/
     FloatM  Vih;         /**<DVH value.*/
     FloatM  Vol;         /**<CVL value.*/
     FloatM  Voh;         /**<CVH value.*/
     FloatM  Voc;         /**<Differential common mode.*/
     FloatM  Iol;         /**<ISRC value.*/
     FloatM  Ioh;         /**<ISNK value.*/
     FloatM  Vref;        /**<Load voltage reference value.*/
     FloatM  ClampLo;     /**<TCL value.*/
     FloatM  ClampHi;     /**<TCH value.*/
   };

   //---------------------------------------------------------------------------
   /** @brief Struct used for Levels VIType columns */
   struct LevelsVIInfo
   {
     StringS       Name;         /**<Name or title of column.*/
     PinML         Pins;         /**<Pins assigned to column.*/
     VIForceTypeS  Force;        /** #VI_FORCE_V or #VI_FORCE_I.*/
     FloatM        ForceValue;   /**<Force value.*/
     FloatM        ForceRange;   /**<Force range.*/
     VIMeasureTypeS  Meas;       /** #VI_MEASURE_V or #VI_MEASURE_I.*/
     FloatM        MeasureRange; /**<Measure range.*/
     FloatM        LowClamp;     /**<Low protection value.*/
     FloatM        HighClamp;    /**<High protection value.*/
     FloatM        Delay;        /**<Settling delay.*/
   };

   //---------------------------------------------------------------------------
   /** @brief Struct used for Levels DCTestType columns */
   struct LevelsDCTestInfo
   /// DCTest Levels - note that these are cached, not applied to the hardware; see #UTL_DCTEST.Setup().
   {
     StringS         Name;            /**<Name or title of column.*/
     PinML           Pins;            /**<Pins assigned to column.*/
     VIForceTypeS    Force;           /** #VI_FORCE_V or #VI_FORCE_I.*/
     FloatM          ForceValue;      /**<Force value.*/
     FloatM          ForceRange;      /**<Force range.*/
     VIMeasureTypeS  Meas;            /** #VI_MEASURE_V or #VI_MEASURE_I.*/
     FloatM          MeasureRange;    /**<Measure range.*/
     FloatM          LowClamp;        /**<Low protection value.*/
     FloatM          HighClamp;       /**<High protection value.*/
     FloatM          LowLimit;        /**<Low test limit.*/
     FloatM          HighLimit;       /**<High test limit.*/
   };

   //---------------------------------------------------------------------------
   /** @brief Struct used for Levels SeqPowerType columns */
   struct LevelsSeqPowerInfo
   {
     StringS Name;                    /**<Name or title of column.*/
     PinML   Pins;                    /**<Pins assigned to column.*/
     FloatM  PowerSupply;             /**<Force voltage value.*/
     FloatM  StepSize;                /**<Voltage value per sequence step.*/
     FloatM  StepDelay;               /**<Delay per sequence step.*/
     FloatS  Delay;                   /**<Delay after sequence.*/
   };

   //---------------------------------------------------------------------------
   /** @brief Struct used for Levels SerDesType columns */
   struct LevelsSerdesInfo
   {
     StringS Name;                    /**<Name or title of column.*/
     PinML   Pins;                    /**<Pins assigned to column.*/
     FloatM  Vswing;                  /**<Voltage swing value.*/
     FloatM  Vil;                     /**<DVL value.*/
     FloatM  Vih;                     /**<DVH value.*/
     FloatM  Vob;                     /**<VOB value.*/
     FloatM  Vod;                     /**<VOD value.*/
     FloatM  Vcom;                    /**<Differential common mode value.*/
     FloatM  Vref;                    /**<Load voltage reference value.*/
     FloatM  Emphasis;                /**<Emphasis value.*/
     FloatM  Equalization;            /**<Equalization value.*/
   };

   //---------------------------------------------------------------------------
   /** @brief Struct used for Levels DigitalCalibrationType columns */
   struct LevelsDigitalCalInfo
   {
     StringS       Name;        /**<Name or title of column.*/
     PinML         Pins;        /**<Pins assigned to column.*/
     FloatM        VrefVih;     /**<Vref to Vih transition point.*/
     FloatM        VrefVil;     /**<Vref to Vil transition point.*/
     FloatM        VihVref;     /**<Vih to Vref transition point.*/
     FloatM        VilVref;     /**<Vil to Vref transition point.*/
     FloatM        VilVih;      /**<Vil to Vih transition point.*/
     FloatM        VihVil;      /**<Vih to Vil transition point.*/
   };

// CLASS DECLARATION ***********************************************************
    /** @brief %Object used for defining static instrument level settings */
    class Levels : public Object
    {
        public:
            /**
            @par Synopsis
            - Levels myLevels(Name);
            - Levels myLevels = Name;
            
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
// The following statement creates a reference ("level1") to a 
// Levels object (named "HiLevels") that exists in the program.

Levels level1 = "HiLevels";

// The following statement changes the Levels object referenced by 
// "level1". "level1" is now a reference to a different Levels object, 
// "LoLevels".

level1 = "LoLevels";
            @endcode
            @par See also        
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            Levels();
            /** See @ref Levels() */
            Levels( const Object & );
            /** See @ref Levels() */
            Levels( const Levels & );
            /** See @ref Levels() */
            explicit Levels( const MagicVar & );
            /** See @ref Levels() */
            Levels( const StringS & );
            /** See @ref Levels() */
            Levels( const char * );
            /** See @ref Levels() */
            ~Levels();

            /** See @ref Levels() */    
            Levels & operator= ( const Object & );
            /** See @ref Levels() */
            Levels & operator= ( const Levels & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /**
            @par Synopsis
            - Levels myLevels = Levels::Find(Name);
            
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
                      
            The Find static method is used to look up a Unison Levels
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison Levels to look up in the form of a StringS structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type Levels which will be either invalid or a valid 
                        reference to the requested Levels. If the Name parameter matches an 
                        Unison object of a different type than Levels\, an invalid object 
                        reference will be returned. }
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
            Levels level1 = Levels::Find("HiLevels");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */    
            static Levels Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static Levels Find( const char * );    // finds an object by name

            /**
            @par Synopsis
            - int myColumn = myLevels.FindColumn (ColName);
            - int myColumn = myLevels.FindColumn (Pin);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS ColName }
                 @cell{ I }
                 @cell{ Valid name of a column within Levels object. }
              @endrow
              @startrow
                 @cell{ PinML Pin }
                 @cell{ I }
                 @cell{ Valid pin or pin group object. }
              @endrow
            @endtable
            @par Description
                      
            The FindColumn method is used to locate a column number based
            off either a column name or a pin. The method will return the column index when
            found or return a negative one if the column is not located.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColName }
                 @cell{ Name of a column as seen at the top of column in the LevelsTool. }
              @endrow
              @startrow
                 @cell{ Pin }
                 @cell{ PinML with a valid pin or pingroup. If a pin group is supplied the routine 
                        will locate the first pin in the group. If the pin is in more than one column 
                        the first column containing the pin will be returned. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer column number or negative one (-1) if the column could not be located. }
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
            int column1 = level1.FindColumn("VCC_core");
            int column2 = level1.FindColumn(power_pins);
            @endcode
            @par See also        
            - GetColumnType() method - type of Levels column.
            - GetDigitalInfo() method - get information of digital column type.
            - GetSequencedPowerInfo() method - get information on power sequence column type.        
            - GetDCTestInfo() method - get information on DCTest column type.        
            - GetVIInfo() method - get information on VI column type. 
            - GetSerdesInfo() method - get information on serdes column type. 
            */
            int FindColumn ( const StringS & );
            /** See @ref FindColumn() */
            int FindColumn ( const PinML & );

            /**
            @par Synopsis
            - int myColumnCount = myLevels.GetNumberOfColumns ();
            @par Description
                    
            The GetNumberOfColumns method returns the total number of
            columns in the Levels object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value greater than or equal to zero representing the number of 
                        columns in the Levels object. }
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
            int num_cols = level1.GetNumberOfColumns();
            @endcode
            @par See also
            - GetColumnType() method - type of Levels column.
            - GetDigitalInfo() method - get information of digital column type.
            - GetSequencedPowerInfo() method - get information on power sequence column type.
            - GetDCTestInfo() method - get information on DCTest column type.
            - GetVIInfo() method - get information on VI column type.
            - GetSerdesInfo() method - get information on serdes column type. 
            */
            int GetNumberOfColumns ();

            /**
            @par Synopsis
            - BoolS myRTVar = myLevels.GetRuntimeVariant ();
            - BoolS myRTVar = myLevels.GetRuntimeVariant (ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfColumns method. }
              @endrow
            @endtable
            @par Description
                      
            The GetRuntimeVariant method returns a status within the present
            Spec context (Category and Mask) on if any expression in the Levels object or
            any expression within a specified column is considered run time variant. If any
            expression refers to Spec parameters, it is possible that the expression is
            variant with one Mask or Category selection and invariant with another. This
            method is supplied to determine the condition under the present context.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex }
                 @cell{ Integer column number to get the status from. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ BoolS variable indicating if the object or column is variant (true) or not. }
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
            if (levels1.GetRuntimeVariant()) {
             int num_cols = level1.GetNumberOfColumns();
             for (int ii = 0; ii < num_cols; ii++) {
             if (levels1.GetRuntimeVariant(ii)) {
             }
             }
            }
            @endcode
            @par See also        
            - Expression: GetRuntimeVariant() method - expression functionality.
            */
            BoolS GetRuntimeVariant ();
            /** See @ref GetRuntimeVariant() */
            BoolS GetRuntimeVariant ( const int );

            /**
            @par Synopsis
            - LevelsColTypeS myColumnType = myLevels.GetColumnType (ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfColumns method. }
              @endrow
            @endtable
            @par Description
                      
            The GetColumnType method returns an enumerated value indicating
            the type of column of a specified index into the Levels object. The user should
            use this method to decide which column specific access method to use.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex }
                 @cell{ Integer column number to get the type from. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell #LEVELS_COL_TYPE enumerated:          
                           - #DIGITAL_COLUMN - Digital pin setup.          
                           - #SEQ_POWER_COLUMN - Sequenced power setup.          
                           - #DCTEST_COLUMN - DC test setup.          
                           - #VI_COLUMN - VI setup.          
                           - #SERDES_COLUMN - Serdes pin setup.          
                           - #DIGITAL_CAL_COLUMN - Digital calibration transition points.          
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
            if (level1.GetColumnType(0) == DIGITAL_COLUMN) {
            }
            @endcode
            @par See also
            - GetNumberOfColumns() method - number of columns in Levels object.
            - GetDigitalInfo() method - get information of digital column type.
            - GetSequencedPowerInfo() method - get information on power sequence column type.
            - GetDCTestInfo() method - get information on DCTest column type.
            - GetVIInfo() method - get information on VI column type. 
            - GetSerdesInfo() method - get information on serdes column type. 
            - GetDigitalCalInfo() method - get information on digital calibration column type. 
            */
            LevelsColTypeS GetColumnType ( const int );

            /**
            @par Synopsis
            - LevelsDigitalInfo myInfo = myLevels.GetDigitalInfo (ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfColumns method. }
              @endrow
            @endtable
            @par Description
                      
            The GetDigitalInfo method will return the information for a
            Levels column of the digital pin type. Any value that is not defined will
            returned as #UTL_VOID.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex }
                 @cell{ Integer column index to read the information from. If the index is out of 
                        range the method will error. If the column of the index is not a digital 
                        column the method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:          
                         - StringS Name - name or title of column.          
                         - PinML Pins - pins assigned to column.          
                         - FloatM Vil - DVL value.          
                         - FloatM Vih - DVH value.          
                         - FloatM Vol - CVL value.          
                         - FloatM Voh - CVH value.          
                         - FloatM Voc - Differential common mode.          
                         - FloatM Iol - ISRC value.          
                         - FloatM Ioh - ISNK value.          
                         - FloatM Vref - Load voltage reference value.          
                         - FloatM ClampLo - TCL value.          
                         - FloatM ClampHi - TCH value. 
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
            int num_cols = level1.GetNumberOfColumns();
            for (int ii = 0; ii < num_cols; ii++) {
             if (level1.GetColumnType(ii) == DIGITAL_COLUMN) {
             LevelsDigitalInfo info = level1.GetDigitalInfo(ii);
             }
            }
            @endcode
            @par See also
            - GetNumberOfColumns() method - number of columns in Levels object.        
            - GetColumnType() method - type of Levels column.
            */
            LevelsDigitalInfo GetDigitalInfo ( const int );

            /**
            @par Synopsis
            - LevelsSeqPowerInfo myInfo = myLevels.GetSequencedPowerInfo (ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfColumns method. }
              @endrow
            @endtable
            @par Description
                      
            The GetSequencedPowerInfo method will return the information for
            a Levels column of the sequenced power type. Any value that is not defined will
            returned as #UTL_VOID.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex }
                 @cell{ Integer column index to read the information from. If the index is out of range the 
                        method will error. If the column of the index is not a sequenced power column the 
                        method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:          
                        - StringS Name - Name or title of column.          
                        - PinML Pins - Pins assigned to column.          
                        - FloatM PowerSupply - Force voltage value.          
                        - FloatM StepSize - Voltage value per sequence step.          
                        - FloatM StepDelay - Delay per sequence step.          
                        - FloatM Delay - Delay after sequence. 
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
            int num_cols = level1.GetNumberOfColumns();
            for (int ii = 0; ii < num_cols; ii++) {
             if (level1.GetColumnType(ii) == SEQ_POWER_COLUMN) {
             LevelsSeqPowerInfo info = level1.GetSequencedPowerInfo(ii);
             }
            }
            @endcode
            @par See also        
            - GetNumberOfColumns() method - number of columns in Levels object.        
            - GetColumnType() method - type of Levels column. 
            */
            LevelsSeqPowerInfo GetSequencedPowerInfo ( const int );

            /**
            @par Synopsis
            
            - LevelsDCTestInfo myInfo = myLevels.GetDCTestInfo (ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfColumns() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetDCTestInfo method will return the information for a
            Levels column of the DC test type. Any value that is not defined will returned
            as #UTL_VOID.
                      
            Note that #DCTEST_COLUMN type Levels columns are values that
            are cached for the specified pins, the settings are not applied
            to the hardware.

            A DCTEST setup can be created in three ways: by a DCTest
            column in a Levels object (entry object or part of the test
            block), by calling the #UTL_DCTEST.Setup() API, or by entering the
            local setup arguments in the #LTXC::DCTest method, which causes the
            #UTL_DCTEST.Setup() API to be called. A DCTEST setup caches
            settings for the specified pins.

            As the program execution progresses, if new DCTEST settings
            are passed for a given pin in one of the above three ways,
            the previous DCTEST settings for this pin get overwritten in
            the cache with the new ones.

            There are two ways to flush the last DCTEST settings for a
            given pin to the hardware and make a measurement: by calling
            the #UTL_DCTEST.Measure() API or by executing the #LTXC::DCTest method,
            which calls the #UTL_DCTEST.Measure() API.
                                          
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex }
                 @cell{ Integer column index to read the information from. If the index is out of 
                        range the method will error. If the column of the index is not a DC test 
                        column the method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:          
                         - StringS Name - Name or title of column.          
                         - PinML Pins - Pins assigned to column.          
                         - #VI_FORCE_TYPE Force - #VI_FORCE_V or #VI_FORCE_I.          
                         - FloatM ForceValue - Force value.          
                         - FloatM ForceRange -Force range.          
                         - #VI_MEASURE_TYPE Meas - #VI_MEASURE_V or #VI_MEASURE_I.          
                         - FloatM MeasureRange - Measure range.          
                         - FloatM LowClamp - Low protection value.          
                         - FloatM HighClamp - High protection value.          
                         - FloatM LowLimit - Low test limit.          
                         - FloatM HighLimit - High test limit. 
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
            int num_cols = level1.GetNumberOfColumns();
            for (int ii = 0; ii < num_cols; ii++) {
             if (level1.GetColumnType(ii) == DCTEST_COLUMN) {
             LevelsDCTestInfo info = level1.GetDCTestInfo(ii);
             }
            }
            @endcode
            @par See also
            - GetColumnType() method - type of Levels column.
            */
            LevelsDCTestInfo GetDCTestInfo ( const int );

            /**
            @par Synopsis
            - LevelsVIInfo myInfo = myLevels.GetVIInfo (ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfColumns() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetVIInfo method will return the information for a Levels
            column of the VI type. Any value that is not defined will returned as
            #UTL_VOID.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex }
                 @cell{ Integer column index to read the information from. If the index is out of range 
                        the method will error. If the column of the index is not a VI column the 
                        method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:          
                         - StringS Name - name or title of column.          
                         - PinML Pins - pins assigned to column.          
                         - #VI_FORCE_TYPE Force - #VI_FORCE_V or #VI_FORCE_I.          
                         - FloatM ForceValue - Force value.          
                         - FloatM ForceRange -Force range.          
                         - #VI_MEASURE_TYPE Meas - #VI_MEASURE_V or #VI_MEASURE_I.          
                         - FloatM MeasureRange - Measure range.          
                         - FloatM LowClamp - Low protection value.          
                         - FloatM HighClamp - High protection value.          
                         - FloatM Delay - Settling delay. 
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
            int num_cols = level1.GetNumberOfColumns();
            for (int ii = 0; ii < num_cols; ii++) {
             if (level1.GetColumnType(ii) == VI_COLUMN) {
             LevelsVIInfo info = level1.GetVIInfo(ii);
             }
            }
            @endcode
            @par See also        
            - GetNumberOfColumns() method - number of columns in Levels object.        
            - GetColumnType() method - type of Levels column.
            */
            LevelsVIInfo GetVIInfo ( const int );

            /**
            @par Synopsis
            - LevelsSerdesInfo myInfo = myLevels.GetSerdesInfo (ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned
                        from the GetNumberOfColumns() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetSerdesInfo method will return the information for a
            Levels column of the serdes pin type. Any value that is not defined will
            returned as #UTL_VOID.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex }
                 @cell{ Integer column index to read the information from. If the index is out of
                        range the method will error. If the column of the index is not a serdes
                        column the method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:
                         - StringS Name - name or title of column.
                         - PinML Pins - pins assigned to column.
                         - FloatM Vswing - Voltage swing value.
                         - FloatM Vil - DVL value.
                         - FloatM Vih - DVH value.
                         - FloatM Vob - VOB value.
                         - FloatM Vod - VOD value.
                         - FloatM Vcom - Differential common mode value.
                         - FloatM Vref - Load voltage reference value.
                         - FloatM Emphasis - Emphasis value.
                         - FloatM Equalization - Equalization value.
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
            int num_cols = level1.GetNumberOfColumns();
            for (int ii = 0; ii < num_cols; ii++) {
             if (level1.GetColumnType(ii) == SERDES_COLUMN) {
             LevelsSerdesInfo info = level1.GetSerdesInfo(ii);
             }
            }
            @endcode
            @par See also
            - GetNumberOfColumns() method - number of columns in Levels object.
            - GetColumnType() method - type of Levels column.
            */
            LevelsSerdesInfo GetSerdesInfo ( const int );

            /**
            @par Synopsis
            - LevelsDigitalCalInfo myInfo = myLevels.GetDigitalCalInfo (ColIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int ColIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfColumns() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetDigitalCalInfo method will return the information for a
            Levels column of the digital calibration type. Any value that is not defined will
            returned as #UTL_VOID.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ ColIndex }
                 @cell{ Integer column index to read the information from. If the index is out of 
                        range the method will error. If the column of the index is not a digital 
                        column the method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:          
                         - StringS Name - name or title of column.          
                         - PinML Pins - pins assigned to column.          
                         - FloatM VrefVih - Vref to Vih transition point.
                         - FloatM VrefVil - Vref to Vil transition point.
                         - FloatM VihVref - Vih to Vref transition point.
                         - FloatM VilVref - Vih to Vref transition point.
                         - FloatM VilVih - Vil to Vih transition point.
                         - FloatM VihVil - Vih to Vil transition point.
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
            int num_cols = level1.GetNumberOfColumns();
            for (int ii = 0; ii < num_cols; ii++) {
             if (level1.GetColumnType(ii) == DIGITAL_CAL_COLUMN) {
             LevelsDigitalCalInfo info = level1.GetDigitalCalInfo(ii);
             }
            }
            @endcode
            @par See also
            - GetNumberOfColumns() method - number of columns in Levels object.        
            - GetColumnType() method - type of Levels column.
            */
            LevelsDigitalCalInfo GetDigitalCalInfo ( const int );

            /**
            @par Synopsis
            - myLevels.Execute ();
            @par Description
                    
            The Execute method will execute the Levels object which will
            transfer all the setups into the tester hardware in the sequence order defined.

            @par DCTest Levels Objects
            Note that #DCTEST_COLUMN type Levels columns are values that
            are cached for the specified pins, the settings are not applied
            to the hardware.
            <br>
            A DCTEST setup can be created in three ways: by a DCTest
            column in a Levels object (entry object or part of the test
            block), by calling the #UTL_DCTEST.Setup() API, or by entering the
            local setup arguments in the #LTXC::DCTest method, which causes the
            #UTL_DCTEST.Setup() API to be called. A DCTEST setup caches
            settings for the specified pins.
            <br>
            As the program execution progresses, if new DCTEST settings
            are passed for a given pin in one of the above three ways,
            the previous DCTEST settings for this pin get overwritten in
            the cache with the new ones.
            <br>
            There are two ways to flush the last DCTEST settings for a
            given pin to the hardware and make a measurement: by calling
            the #UTL_DCTEST.Measure() API or by executing the #LTXC::DCTest method,
            which calls the #UTL_DCTEST.Measure() API.
            
            @note
            On some VI instruments, clamp values can have dependencies on the
            seemingly unused measure range, see @ref UTL_VI::SetClampsV()
            "VI.SetClampsV()" and @ref UTL_VI::SetClampsI() "VI.SetClampsI()".
        
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            @par Examples
            @code
            level1.Execute();
            @endcode
            @par See also        
            - ExecuteInReverse() method - reverse execution of a Levels object. 
            */
            void Execute ();

            /**
            @par Synopsis
            - myLevels.ExecuteInReverse ();
            @par Description
                    
            The ExecuteInReverse method will execute the Levels object in
            reverse of the defined order, last to first. This method is provided as a
            feature to use the same Levels object to increase levels as used to decrease
            levels on a level sensitive DUT.
                    
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object
            @par Examples
            @code
            level1.ExecuteInReverse();
            @endcode
            @par See also
            - Execute() method - Execute in normal order.
            */
            void ExecuteInReverse ();
    
        private:
    };
	/** @} */

} // namespace UTL
//------------------------------------------------------------------------------

