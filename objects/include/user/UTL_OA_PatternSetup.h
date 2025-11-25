////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  PatternSetup.h
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonObjectsCommon.h"

// UTL namespace
namespace UTL
{
    /** @file
    @brief Defines @ref PatternSetupAPIs "PatternSetup" object APIs */
    /** @defgroup PatternSetupAPIs PatternSetup
    @ingroup ObjectAccess
    @{
    */
    // CONSTANT DECLARATION ****************************************************

    // ENUM DECLARATIONS *******************************************************
    /** @defgroup PatternSetupFind Instantiation
    @ingroup PatternSetupAPIs
    */
    /** @defgroup PatternSetupInfo PatternSetup Information
    @ingroup PatternSetupAPIs
    */
    /** @defgroup PatternSetupModes Pin Modes
    @ingroup PatternSetupAPIs
    */
    /** @defgroup PatternSetupBursts PatternBursts
    @ingroup PatternSetupAPIs
    */
    /** @defgroup PatternSetupList Pattern List
    @ingroup PatternSetupAPIs
    */
    /** @defgroup PatternSetupTiming Timing Setups
    @ingroup PatternSetupAPIs
    */
    /** @defgroup PatternSetupTrig SyncRef Triggers
    @ingroup PatternSetupAPIs
    */
    /** @defgroup PatternSetupMTD Multi-Time Domain
    @ingroup PatternSetupAPIs
    */
    /** @defgroup PatternSetupEnums PatternSetup Enums and Structs
    @ingroup PatternSetupAPIs
    @{
    */
    enum PINMODE_MUX
    {
      PMMUX_NONE,               /**< No mux mode operation.*/
      PMMUX_DUAL,               /**< Mux two adjacent pins.*/
      PMMUX_QUAD,               /**< Quad mux HS feature.*/
      PMMUX_NOT_DEFINED         /**< Not defined.*/
    };

    enum PINMODE_DIFF
    {
      PMDIF_NONE,               /**< Single ended drive and compare.*/
      PMDIF_BIDIRECT,               /**< Diff on both drive and compare.*/
      PMDIF_IN,                 /**< Diff on drive, single on compare.*/
      PMDIF_OUT,                /**< Single on drive, diff on compare.*/
      PMDIF_NOT_DEFINED         /**< Not defined.*/ 
    };

    enum PINMODE_DRIVE
    {
      PMDRV_PATTERN,            /**< Default driver mode.*/
      PMDRV_LOW,                /**< Static drive low.*/
      PMDRV_HIGH,               /**< Static drive high.*/
      PMDRV_OFF,                /**< Static drive off.*/
      PMDRV_ON,                 /**< Static drive on.*/
      PMDRV_NOT_DEFINED         /**< Not defined.*/
    };

    enum PINMODE_COMPARE
    {
      PMCMP_PATTERN,            /**< Both active and float strobes.*/
      PMCMP_MASK,               /**< %Mask compare.*/
      PMCMP_SRC_SYNC,           /**< Source Synchronous compare.*/
      PMCMP_NOT_DEFINED         /**< Not defined.*/
    };

    enum PINMODE_LOAD
    {
      PMLD_ACTIVE_LOAD,             /**< Normal dynamic load.*/
      PMLD_OFF,                 /**< Load always off.*/
      PMLD_VTT,                 /**< Load using VTT termination.*/
      PMLD_HVTT,                /**< Load using HVTT termination.*/
      PMLD_RLOAD,               /**< Resistive Load. */
      PMLD_NOT_DEFINED          /**< Not defined.*/
    };

    enum PINMODE_CLOCK
    {
        PMCLK_T0,                  /**< Pin is associated with T0 Clock.*/
        PMCLK_C0_SYNC,             /**< Pin is associated with C0 Clock; reset with each T0.*/
        PMCLK_C0_ASYNC,            /**< Pin is associated with C0 Clock; asynchronous to T0.*/
        PMCLK_C1_SYNC,             /**< Pin is associated with C1 Clock; reset with each T0.*/
        PMCLK_C1_ASYNC,            /**< Pin is associated with C1 Clock; asynchronous to T0.*/
        PMCLK_C2_SYNC,             /**< Pin is associated with C2 Clock; reset with each T0.*/
        PMCLK_C2_ASYNC,            /**< Pin is associated with C2 Clock; asynchronous to T0.*/
        PMCLK_C3_SYNC,             /**< Pin is associated with C3 Clock; reset with each T0.*/
        PMCLK_C3_ASYNC,            /**< Pin is associated with C3 Clock; asynchronous to T0.*/
        PMCLK_NOT_DEFINED          /**< Not defined.*/
    };

    /** @deprecated */
    enum PINMODE_IOTYPE
    {
        PMIO_UNIDIRECT,
        PMIO_BIDIRECT,
        PMIO_NOT_DEFINED
    };

    //-------------------------------------------------------------------------

    typedef EnumS<PINMODE_MUX>           PinmodeMuxS;
    typedef EnumM<PINMODE_MUX>           PinmodeMuxM;

    typedef EnumS<PINMODE_DIFF>          PinmodeDiffS;
    typedef EnumM<PINMODE_DIFF>          PinmodeDiffM;

    typedef EnumS<PINMODE_DRIVE>         PinmodeDriveS;
    typedef EnumM<PINMODE_DRIVE>         PinmodeDriveM;

    typedef EnumS<PINMODE_COMPARE>       PinmodeCompareS;
    typedef EnumM<PINMODE_COMPARE>       PinmodeCompareM;

    typedef EnumS<PINMODE_LOAD>          PinmodeLoadS;
    typedef EnumM<PINMODE_LOAD>          PinmodeLoadM;

    typedef EnumS<PINMODE_CLOCK>         PinmodeClockS;
    typedef EnumM<PINMODE_CLOCK>         PinmodeClockM;

    // CLASS DECLARATION *******************************************************
    /** @brief Struct used for digital patterns */
    struct PinModeInfo
    {
          PinML  Pins;
          PinmodeMuxM       Mux;
          PinmodeDiffM      Diff;
          PinmodeDriveM     Drive;
          PinmodeCompareM   Compare;
          PinmodeLoadM      Load;
          PinmodeClockM     Clock;
    };

    //--------------------------------------------------------------------------
    /** @brief Struct used for digital patterns */
    struct TimingInfo
    {
      StringS       WFTRefName;     /**< Name of the WFTRef.*/
      BoolS         PrimaryPeriod;  /**< Is this timeset important to clocking?*/
      StringS1D     WFTables;       /**< List of waveform table assignments.*/
      FloatS        Period;         /**< Programmed user period value.*/
      FloatS        ActualPeriod;   /**< Actual realized period with base period resolution.*/
      FloatS        PeriodError;    /**< Period error between programmed and actual.*/
    };
    
    //--------------------------------------------------------------------------
    /** @brief Struct used for digital patterns */
    struct PatternInfo
    {
        StringS      Name;          /**< Pattern name.*/
        StringS      PatternNamespace; /**< Assigned namespace of pattern.*/
        StringS      FileName;      /**< Name of source and binary files on disk.*/
        StringS      SourcePath;    /**< Path to source file.*/
        StringS      BinaryPath;    /**< Path to binary file.*/
    };

    //--------------------------------------------------------------------------
    struct InstrumentRowInfo
    {
      PinML   InstrumentPins;
      BoolS   PrimaryPeriod;
      FloatS  UserValue;
      FloatS  ActualPeriod;
      FloatS  PeriodError;
      FloatS  ActualFrequency;
      FloatS  FrequencyError;
    };

    //--------------------------------------------------------------------------
    struct SyncRefInfo
    {
      StringS Name;
      BoolS   PrimaryPeriod;
      FloatS  UserValue;
      FloatS  ActualPeriod;
      FloatS  PeriodError;
      FloatS  ActualFrequency;
      FloatS  FrequencyError;
    };
    /** @} */
    /** @} */
    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    /** @brief %Object access to @ref PatternSetupAPIs "PatternSetup" object APIs used for digital patterns */
    class PatternSetup : public Object
    {
        public:
        /** @defgroup PatternSetupAPIs PatternSetup
        @ingroup ObjectAccess
        @{

        The PatternSetup object is a reference to an instance of the
        Unison PatternSetup object as programmed by the 
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">Pattern Setup Tool</a>.
        The PatternSetup
        object provides access to the parameters of the PatternSetup object for read
        and situational modification.

        The PatternSetup object is a setup object of the Digital Tools
        feature of Unison. The PatternSetup object is responsible for the
        setup of functional test, mixed signal test, memory test, and
        structural test (DFT).

        The PatternSetup object is a declarative data structure used to define a setup
        for pattern execution. The PatternSetup has multiple sections for defining
        pattern usage, defining waveforms to resolve the timeset (also known as waveform
        reference), defining clock relationships, and defining digital pin mode
        attributes. The PatternSetup object contains a list of references to Pattern
        objects ready for execution and WFTRef objects to resolve all the pattern
        external requirements. The object also contains the definitions of the
        PatternBursts.

        @par Instantiation

        The PatternSetup object is a reference object. It is not
        possible to create or delete PatternSetup objects. Please use the PatternSetupTool
        or the %Object tab in the TestTool browser to perform these operations.
        */

            /** @addtogroup PatternSetupFind
            @{ */
            /**
            @par Synopsis
            
            - PatternSetup myPatternSetup(Name);
            - PatternSetup myPatternSetup = Name;
            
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
            PatternSetup setup1 = "FuncSetup";
            setup1 = "StressSetup";
            @endcode
            @par See also
            - Object::GetType - Use of object type enumeration.
            - GetObject() function - Find object with faults enabled.
            */
            PatternSetup();
            /** See @ref PatternSetup() */
            PatternSetup( const Object & );
            /** See @ref PatternSetup() */
            PatternSetup( const PatternSetup & );
            /** See @ref PatternSetup() */
            explicit PatternSetup( const MagicVar & );
            /** See @ref PatternSetup() */
            PatternSetup( const StringS & );
            /** See @ref PatternSetup() */
            PatternSetup( const char * );
            /** See @ref PatternSetup() */
            ~PatternSetup();

            /** See @ref PatternSetup() */
            PatternSetup & operator= ( const Object & );
            /** See @ref PatternSetup() */
            PatternSetup & operator= ( const PatternSetup & );
            /** @cond OMIT */
            OA_INHERIT_ASSIGN(Object);
            /** @endcond */

            /** @} */
            /** @addtogroup PatternSetupInfo
            @{ */
            /**
            @par Synopsis
            
            - int mySetupID = myPatternSetup.GetIdentifier ();
            
            @par Description
                    
            The GetIdentifier returns a unique integer that the system software
            assigns to each PatternSetup. This number provides the user with a
            way to associate a unique number to a PatternSetup.
                    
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
int ps_id = ps1.GetIdentifier();
            @endcode
            */
            int GetIdentifier() const;

            /** @} */
            /** @addtogroup PatternSetupModes
            @{ */
            /**
            @par Synopsis
            
            - PinML myPins = myPatternSetup.GetPatternPins ();
            
            @par Description
                    
            The GetPatternPins method returns a PinML object representing
            the set of pins that are setup by the PatternSetup object.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PinML object representing the set of pins setup by PatternSetup. 
                        If the PatternSetup is invalid\, an error will be issued. If the 
                        PatternSetup is empty\, an empty PinML will be returned. }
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
            PinML pattern_pins = setup1.GetPatternPins();
            @endcode
            @par See also
            - GetPinmodeInfo() - get the information for a Pinmode row. 
            */
            const PinML GetPatternPins() const;

            /**
            @par Synopsis
            
            - myPatternSetup.SetActivePins (Pins);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ PinML Pins }
                 @cell{ I }
                 @cell{ Valid PinML object. }
              @endrow
            @endtable
            @par Description
                      
            The SetActivePins method will enable compare on all output
            and bidirect pins within the specified pin group, provided
            the pins are defined in the PatternSetup and not set to Mask
            in the PatternSetup Pin Modes panel. Pins not in the
            PatternSetup or set to Mask in the PatternSetup are ignored.
            This method can mask enabled pins, but cannot enable pins
            set to mask in the object.

            This method provides a mechanism for the user to specify a
            subset of the active pins. The PatternSetup uses the pins
            and its resolve information to enable the compare only on
            the appropriate pins using the compare modes defined on the
            PatternSetup. This method is known as the "TestPins"
            feature of the Unison test methods.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Pins }
                 @cell{ PinML object representing the pins to enable for the next pattern 
                        burst. 
                        - If the PinML is invalid the method will error. 
                        - If the PinML is valid but empty\, or if the pin list is 
                          UTL_VOID, the active pins will be restored to the set of 
                          pins defined as active in the PatternSetup.}
              @endrow
            @endtable
                      
            The compare mask settings set by this method will be overridden
            by any of:
            - Execution of a PatternSetup object with a different context
            - @ref UTL_DIGITAL::SetCompareMode() "DIGITAL.SetCompareMode()"
            - Another SetActivePins()
            - ReloadPinmodes()
            - Restore()

            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            setup1.SetActivePins(TestPins);
            @endcode
            @par See also
            - GetPinmodeInfo() - get the information for a Pinmode row.
            - ReloadPinmodes() - reset the pin modes
            - Restore() - reset the pin modes and timing
            */
            void  SetActivePins( const PinML& Pins );

            /**
            @par Synopsis
            
            - myPatternSetup.ReloadPinmodes ();
            
            @par Description
                    
            The ReloadPinmodes method will reload the defined PatternSetup
            pin modes to the hardware. This service uses stored state accelerators, but
            the service can take a measurable amount of time to execute depending
            on the number of pins in the PatternSetup. The service is provided to give an
            applications service, debug, or characterization routine the ability to restore
            the PatternSequence pin modes after a task.

            This will undo any exceptions set by any of the following:
            - @ref UTL_DIGITAL::SetDriveMode() "DIGITAL.SetDriveMode()"
            - @ref UTL_DIGITAL::SetCompareMode() "DIGITAL.SetCompareMode()"
            - @ref UTL_DIGITAL::SetLoadMode() "DIGITAL.SetLoadMode()"
            - SetActivePins()
                    
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            @par Examples
            @code
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            setup1.ReloadPinmodes();
            @endcode
            @par See also
            - GetPinmodeInfo() - get the information for a Pinmode row.
            - SetActivePins() - set the active pins through the PatternSetup.
            */
            void  ReloadPinmodes();

            /**
            @par Synopsis

            - myPatternSetup.Restore ();

            @par Description
                    
            The Restore method will reload the defined PatternSetup pin 
            modes and timing definitions to the hardware. This service uses 
            stored state accelerators, but the service can take 
            a measurable amount of time to execute depending on the number 
            of pins in the PatternSetup. The service is provided to give an 
            applications service, debug, or characterization routine the 
            ability to restore the PatternSequence pin modes and timing 
            after a task. 

            This will undo any exceptions set by any of the following:
            - @ref UTL_DIGITAL::SetDriveMode() "DIGITAL.SetDriveMode()"
            - @ref UTL_DIGITAL::SetCompareMode() "DIGITAL.SetCompareMode()"
            - @ref UTL_DIGITAL::SetLoadMode() "DIGITAL.SetLoadMode()"
            - @ref UTL_DIGITAL::AdjustPeriod() "DIGITAL.AdjustPeriod()"
            - @ref UTL_DIGITAL::AdjustFrequency() "DIGITAL.AdjustFrequency()"
            - @ref UTL_DIGITAL::AdjustTiming() "DIGITAL.AdjustTiming()"
            - SetActivePins()
            
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            @par Examples
            @code
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            setup1.Restore();
            @endcode
            @par See also
            - GetPinmodeInfo() - get the information for a Pinmode row.
            - ReloadPinmodes() - reset the pin modes
            - SetActivePins() - set the active pins through the PatternSetup.
            */
            void  Restore();

            /** @} */
            /** @addtogroup PatternSetupBursts
            @{ */
            /**
            @par Synopsis
            
            - int myBurstCount = myPatternSetup.GetNumberOfPatternBurst ();
            
            @par Description
                    
            The GetNumberOfPatternBurst method returns the number of
            PatternBurst objects assigned and resolved by this PatternSetup object. 
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the number of PatternBurst objects assigned 
                        to the PatternSetup. If the value is zero\, the PatternSetup is empty. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0017 - Incorrect model.
            @par Examples
            @code
            int num_burst = setup1.GetNumberOfPatternBurst();
            @endcode
            @par See also
            - GetPatternBurst() - get burst based off index.
            - GetPatternBurstIndex() - get the index of the burst object.
            */
            int GetNumberOfPatternBurst() const;


            /**
            @par Synopsis
            
            - int myBurst = myPatternSetup.GetPatternBurstIndex (burst);
            
            @par Description
                    
            The GetPatternBurstIndex method returns the index of the passed in
            PatternBurst object in this PatternSetup object. This index will
            return the same PatternBurst object if passed into GetPatternBurst(int).
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ burst }
                 @cell{ The PatternBurst object whose index is being returned. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the index of the passed in PatternBurst object. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0017 - Incorrect model.
            @par Examples
            @code
            PatternBurst burst = setup1.GetPatternBurst(0);
            int burstIdx = setup1.GetPatternBurstIndex(burst);
            @endcode
            @par See also
            - GetPatternBurst() - get burst based off index.
            */
            int GetPatternBurstIndex(const PatternBurst &burst) const;

            /**
            @par Synopsis
            
            - StringS myBurst = myPatternSetup.GetLastPatternBurst ();
            
            @par Description
                    
            The GetLastPatternBurst method returns the last PatternBurst
            executed on the PatternSetup object if it is the active PatternSetup.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PatternBurst name representing the last executed Pattern or PatternBurst of 
                        the PatternSetup. If the PatternSetup object is not the active 
                        PatternSetup or a DIGITAL pattern driver has not been executed since 
                        the PatternSetup object was made active\, this method will return an 
                        invalid name. }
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
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            if (setup1.Valid()) {
             StringS lastBurst = setup1.GetLastPatternBurst();
            }
            @endcode
            @par See also
            - GetPatternInfo() - get pattern information based off index.
            - GetPatternBurst() - get burst based off index.
            */
            const StringS GetLastPatternBurst() const;

            /**
            @par Synopsis
            
            - PatternBurst myBurst = myPatternSetup.GetPatternBurst (BurstIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int BurstIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfPatternBurst() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetPatternBurst method returns the PatternBurst assigned to
            a specified index into the PatternSetup PatternBurst array.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ BurstIndex }
                 @cell{ Integer representing the index of the PatternBurst in the PatternSetup. 
                        If the number is not within the valid range\, it will result in an error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PatternBurst object reference. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int num_burst = setup1.GetNumberOfPatternBurst ();
            for (int ii = 0; ii < num_burst; ii++) {
             PatternBurst burst = setup1.GetPatternBurst(ii);
            }
            @endcode
            @par See also
            - PatternBurst object - various services.
            - GetPatternBurstIndex() - get the index of the burst object.
            - GetNumberOfPatternBurst() - number of burst objects in setup. 
            */
            const PatternBurst GetPatternBurst( int BurstIndex ) const;

            /** @} */
            /** @addtogroup PatternSetupTiming
            @{ */
            /**
            @par Synopsis
            
            - FloatS myClock = myPatternSetup.GetMasterClockValue ();
            - FloatS myClock = myPatternSetup.GetMasterPeriodValue ();
            
            @par Description
                    
            The GetMasterClockValue and GetMasterPeriodValue methods return
            the present value of the master clock on the PatternSetup. The master clock is
            also known as the base period.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ FloatS value representing the master clock in frequency or the master 
                        period in time. The returned variable will have the proper units set 
                        into it. }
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
            FloatS base_period = setup.GetMasterPeriodValue();
            @endcode
            */
            FloatS GetMasterClockValue() const;

			/** See @ref GetMasterClockValue() */
            FloatS GetMasterPeriodValue() const;


            /**
            @par Synopsis
            
            - int myWFTRefCount = myPatternSetup.GetNumberOfWFTRefs ();
            
            @par Description
                    
            The GetNumberOfWFTRefs method returns the total number of
            WFTRefs used on the PatternSetup.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the number WFTRefs on the PatternSetup. }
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
            int num_wftrefs = setup1.GetNumberOfWFTRefs();
            @endcode
            @par See also
            - GetTimingInfo() - get the information of a WFTRef by index. 
            */
            int GetNumberOfWFTRefs() const;

            /**
            @par Synopsis
            
            - TimingInfo myTimingInfo = myPatternSetup.GetTimingInfo (WFTRefIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int WFTRefIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfWFTRefs() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetTimingInfo method returns the name and assignments of a
            WFTRef based off a specified index into the WFTRef array of the PatternSetup
            object. Each WFTRef name is scoped by a namespace in order to provide
            the mechanism for multiple pattern sets to use the same WFTRef name without
            sharing the assignments of waveform.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ WFTRefIndex }
                 @cell{ Integer index into the WFTRef array of the PatternSetup. If the value is 
                        not within the range this method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site #TimingInfo structure:          
                               - StringS WFTRefName - Name of the WFTRef.
                               - BoolS PrimaryPeriod - Is this timeset important to clocking?          
                               - StringS1D WFTables - List of waveform table assignments.          
                               - FloatS Period or Frequency - Programmed user period or frequency value.          
                               - FloatS ActualPeriod - Actual realized period with base period resolution.          
                               - FloatS PeriodError - Period error between programmed and actual. 
                 @endcell
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int num_wftrefs = setup1.GetNumberOfWFTRefs();
            for (int ii = 0; ii < num_wftrefs; ii++) {
             TimingInfo info = setup1.GetTimingInfo(ii);
             cout << "WFTRef = " << info.WFTRefName <<
            "\n";
            }
            @endcode
            @par See also
            - GetNumberOfWFTRefs() - number of WFTRefs in the object.
            */
            TimingInfo GetTimingInfo( int WFTRefIndex ) const;

            /** @} */
            /** @addtogroup PatternSetupModes
            @{ */
            /**
            @par Synopsis
            
            - int myModeRowCount = myPatternSetup.GetNumberOfPinmodes ();
            
            @par Description
                    
            The GetNumberOfPinmodes method returns the number of Pinmode
            rows defined in the PatternSetup object. This method is provided to support traversal
            of the Pinmode rows using the GetPinmodeInfo() method.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the number of Pinmode rows defined on the PatternSetup. }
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
            int num_pinmodes = setup1.GetNumberOfPinmodes();
            @endcode
            @par See also
            - GetPinmodeInfo() - get the information for a Pinmode row. 
            - GetNumberOfSubPinmodes() - number of SubPinmode rows.
            */
            int GetNumberOfPinmodes() const;

            /**
            @par Synopsis
            
            - int mySubPinmodeCount = myPatternSetup.GetNumberOfSubPinmodes ( int PinmodeIndex );
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int PinmodeIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfPinmodes() method. }
              @endrow
            @endtable

            @par Description
                      
            The GetNumberOfSubPinmodes method returns the number of Pinmode
            subrows defined in the PatternSetup object for specified row. 
            This method is provided to support traversal
            of the Pinmode rows using the GetPinmodeInfo() method.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ PinmodeIndex }
                 @cell{ Integer representing the index of the Pinmode in the PatternSetup. 
                        If the number is not within the valid range\, it will result in an error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer representing the number of Pinmode subrows defined on the PatternSetup for the specified row. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int num_subpinmodes = setup1.GetNumberOfSubPinmodes( index );
            @endcode
            @par See also
            - GetPinmodeInfo() - get the information for a Pinmode row. 
            - GetNumberOfPinmodes() - number of Pinmode rows.
            */
            int GetNumberOfSubPinmodes( int PinmodeIndex ) const;

            /**
            @par Synopsis
            
            - PinModeInfo myModeInfo = myPatternSetup.GetPinmodeInfo (PinmodeIndex, SubPinmodeIndex = -1);
            - PinModeInfo myModeInfo = myPatternSetup.GetPinmodeInfo (Pin);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int PinmodeIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfPinmodes() method. }
              @endrow
              @startrow
                 @cell{ int SubPinmodeIndex }
                 @cell{ I }
                 @cell{ Optional Integer value greater than or equal to zero and less than the value returned 
                        from the GetNumberOfSubPinmodes() method. If the value is equal to -1\, parameter is not used. }
              @endrow
              @startrow
                 @cell{ PinML Pin }
                 @cell{ I }
                 @cell{ Valid PinML object representing a Pin or PinGroup. }
              @endrow
            @endtable
            @par Description
                      
            The GetPinmodeInfo method returns the Pinmode information based
            off a specified Pinmode index with optional subindex or specified PinML object.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ PinmodeIndex }
                 @cell{ Integer value representing the index of the Pinmode row. If the value is 
                        not within range the method will error. }
              @endrow
              @startrow
                 @cell{ SubPinmodeIndex }
                 @cell{ Optional Integer value representing the subindex of the Pinmode row. If the value is 
                        not within range the method will error. If the value is equal to -1\, parameter is not used. }
              @endrow
              @startrow
                 @cell{ Pin }
                 @cell{ PinML object representing a Pin or PinGroup. If the PinML represents a 
                        PinGroup\, the first pin in the group will be returned. If the PinML is 
                        empty or invalid the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Multisite structure #PinModeInfo }
              @endrow
            @endtable
                      
            @starttable
              @startrow
                 @header{ #PinModeInfo Description }
                 @stackheaderFX1
                 @stackheaderFXHV
                 @stackheaderFX2
                 @stackheaderFXHS
                 @stackheaderDPIN963264
                 @stackheaderMP1
                 @stackheaderGX1
              @endrow
              @startrow
                 @cell{          PinML Pins - Pins of the row. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          PinmodeMuxM Mux }
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMMUX_NONE - No mux mode operation. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMMUX_DUAL - Mux two adjacent pins. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMMUX_QUAD - Mux four companion pins. }
                 @emptycell
                 @emptycell
                 @emptycell
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          PinmodeDiffM Diff }
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMDIF_NONE - Single ended drive and compare. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMDIF_BIDIRECT - Diff on both drive and compare. }
                 @emptycell
                 @emptycell
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @cell{ X }
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMDIF_IN - Diff on drive\, single on compare. }
                 @emptycell
                 @emptycell
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMDIF_OUT - Single on drive\, diff on compare. }
                 @emptycell
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @cell{ X }
                 @emptycell
              @endrow
              @startrow
                 @cell{          PinmodeDriveM Drive }
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMDRV_PATTERN - Default driver mode. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMDRV_LOW - Static drive low. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMDRV_HIGH - Static drive high. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMDRV_OFF - Static drive off. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMDRV_ON - Static drive on. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          PinmodeCompareM Compare }
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMCMP_PATTERN - Both active and float strobes }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMCMP_MASK - %Mask compare. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMCMP_SRC_SYNC - Source Synchronous compare. }
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @cell{ X }
                 @emptycell
              @endrow
              @startrow
                 @cell{          PinmodeLoadM Load }
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMLD_ACTIVE_LOAD - Normal dynamic load. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMLD_OFF - Load always off. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMLD_VTT - Load using VTT termination. }
                 @cell{ X }
                 @emptycell
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMLD_HVTT - Load using HVTT termination. }
                 @emptycell
                 @emptycell
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMLD_RLOAD Resistive termination. }
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @cell{ X }
                 @emptycell
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          PinmodeClockM Clock }
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMCLK_T0 - Pin is associated with T0 Clock. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMCLK_C0_SYNC - Pin is associated with C0 Clock; reset with each T0. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMCLK_C0_ASYNC - Pin is associated with C0 Clock; asynchronous to T0. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMCLK_C1_SYNC - Pin is associated with C1 Clock; reset with each T0. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMCLK_C1_ASYNC - Pin is associated with C1 Clock; asynchronous to T0. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMCLK_C2_SYNC - Pin is associated with C2 Clock; reset with each T0. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMCLK_C2_ASYNC - Pin is associated with C2 Clock; asynchronous to T0. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @cell{ X }
              @endrow
              @startrow
                 @cell{          - #PMCLK_C3_SYNC - Pin is associated with C3 Clock; reset with each T0. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @emptycell
              @endrow
              @startrow
                 @cell{          - #PMCLK_C3_ASYNC - Pin is associated with C3 Clock; asynchronous to T0. }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @cell{ X }
                 @emptycell
                 @emptycell
                 @cell{ X }
              @endrow
            @endtable
                         
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            PinModeInfo pminfo = setup1.GetPinmodeInfo(Pin);
            @endcode
            @par See also
            - GetNumberOfPinmodes() - number of Pinmode rows.
            - GetNumberOfSubPinmodes() - number of SubPinmode rows.
            */
            PinModeInfo GetPinmodeInfo( int PinmodeIndex, int SubPinmodeIndex = -1 ) const;

            /** See @ref GetPinmodeInfo() */
            PinModeInfo GetPinmodeInfo( const PinML& Pin ) const;

            /** @} */
            /** @addtogroup PatternSetupTiming
            @{ */
            /**
            @par Synopsis
            
            - int myRowCount = myPatternSetup.GetNumberOfInstrumentRows()
            
            @par Description
                      
            Returns the number of table rows set in the PatternSetupTool
            Mixed Signal Clocking Panel.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Returns the number of instrument rows }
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
            int numInstrRows = setup1.GetNumberOfInstrumentRows();
            @endcode
            @par See also
            - GetInstrumentRowInfo() - get the instrument info by row index.
            */
            int GetNumberOfInstrumentRows() const;
            /**
            @par Synopsis
            
            - InstrumentRowInfo rowInfo = myPatternSetup.GetInstrumentRowInfo(InstrumentRowIndex)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int InstrumentRowIndex }
                 @cell{ I }
                 @cell{ must be less than the number returned by GetNumberOfInstrumentRows() }
              @endrow
            @endtable
            @par Description
                      
            Returns the settings from the indexed table row set in the PatternSetupTool
            Mixed Signal Clocking Panel.            
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ InstrumentRowIndex }
                 @cell{ Which row number in the Mixed Signal Clocking Panel to get the info for. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ A #InstrumentRowInfo struct containing the row info. }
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
            int numInstrRows = setup1.GetNumberOfInstrumentRows();
            for (int idx = 0; idx < numInstrRows; ++idx) {
             InstrumentRowInfo InstrumentRow = setup1.GetInstrumentRowInfo(idx);
            }
           
            @endcode
            @par See also
            - GetNumberOfInstrumentRows() - get the number of rows.
            */
            InstrumentRowInfo GetInstrumentRowInfo(int InstrumentRowIndex) const;
            /** @} */
            /** @addtogroup PatternSetupTrig
            @{ */
            /**
            @par Synopsis
            
            - int mySyncCount = myPatternSetup.GetNumberOfSyncRefRows()
            
            @par Description
                      
            Returns the number of SyncRefs set in the PatternSetupTool
            SyncTable.
                      
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            No errors apply.
            @par Examples
            @code
            int SyncRefCount = setup1.GetNumberOfSyncRefRows();
            @endcode
            @par See also
            - GetSyncRefInfo() - get the SyncRef description for a given SyncTable entry.
            */
            int GetNumberOfSyncRefRows() const;
            /**
            @par Synopsis
            
            - SyncRefInfo mySyncInfo = myPatternSetup.GetSyncRefInfo(SyncRefIndex)
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int SyncRefIndex }
                 @cell{ I }
                 @cell{ must be less than the number returned by GetNumberOfSyncRefRows() }
              @endrow
            @endtable
            @par Description
                      
            Returns the SyncRef settings from the indexed table row set in the PatternSetupTool
            SyncTable.            
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ InstrumentRowIndex }
                 @cell{ Which row number in the SyncTable to get the info for. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ A #SyncRefInfo struct containing the row info. }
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
            int SyncRefCount = setup1.GetNumberOfSyncRefRows();
            for (int idx = 0; idx < SyncRefCount; ++idx) {
              SyncRefInfo SyncRefRow = setup1.GetSyncRefInfo(idx);
            }
           
            @endcode
            @par See also
            - GetNumberOfSyncRefRows() - get the number of SyncRefs defined.
            */
            SyncRefInfo GetSyncRefInfo(int SyncRefIndex) const;

            /** @} */
            /** @addtogroup PatternSetupFind
            @{ */
            /**
            @par Synopsis
            
            - PatternSetup myPatternSetup = PatternSetup::Find (Name);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ StringS Name }
                 @cell{ I }
                 @cell{ Structured variable of type StringS that the compiler will create from 
                        a string as needed. }
              @endrow
            @endtable
            @par Description
                      
            The Find static method is used to look up a Unison PatternSetup
            based on a specified name.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Name }
                 @cell{ Name of Unison PatternSetup to look up in the form of a StringS 
                        structured variable. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Variable of type PatternSetup which will be either invalid or a valid 
                        reference to the requested PatternSetup. If the Name parameter matches 
                        a Unison object of a different type than PatternSetup\, an invalid 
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
            PatternSetup setup1 = PatternSetup::Find("FuncSetup");
            @endcode
            @par See also
            - FindObject() function - Look up of an existing object by name.
            */
            static PatternSetup Find( const StringS & ); // finds an object by name
            /** See @ref Find() */
            static PatternSetup Find( const char * );    // finds an object by name

            /** @} */
            /** @addtogroup PatternSetupList
            @{ */
            /**
            @par Synopsis
            
            - int myPatIndex = myPatternSetup.FindPatternIndex (Pat);
            - int myPatIndex = myPatternSetup.FindPatternIndex (PatName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ Pattern Pat }
                 @cell{ I }
                 @cell{ Valid Pattern object. }
              @endrow
              @startrow
                 @cell{ StringS PatName }
                 @cell{ I }
                 @cell{ Valid string with the name of a pattern. }
              @endrow
            @endtable
            @par Description
                      
            The FindPatternIndex method will find a pattern within the
            pattern information array and return the index to that record. The user can
            then use the GetPatternInfo to read the record. The service provides both a
            Pattern object interface and a String interface.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Pat }
                 @cell{ Pattern object to locate in the array. If the pattern can not be 
                        found the method will return a negative one (-1). If the Pattern 
                        object is invalid the method will error. }
              @endrow
              @startrow
                 @cell{ PatName }
                 @cell{ Name of pattern to locate in the array. If the pattern can not be 
                        found the method will return a negative one (-1). If the string is 
                        invalid or empty the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value indicating the index of the record in the pattern 
                        array. Use the GetPatternInfo() method to read the record. }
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
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            int location = setup1.FindPatternIndex("Reset");
            if (location >= 0) {
            }
            @endcode
            @par See also
            - GetPatternInfo() - read a pattern array record. 
            */    
            int FindPatternIndex ( const Pattern & ) const;
            /** See @ref FindPatternIndex() */
            int FindPatternIndex ( const StringS & ) const;

            /**
            @par Synopsis
            
            - int myPatCount = myPatternSetup.GetNumberOfPatterns ();
            
            @par Description
                    
            The GetNumberOfPatterns method returns the number of pattern
            records in the pattern array. This is provided so a user can iterate through all                    
            the records.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the number of records in the pattern array. 
                        This value will represent the total number of records\, including 
                        those that were introduced through inheritance. }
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
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            int num_recs = setup1.GetNumberOfPatterns();
            @endcode
            @par See also
            - GetPatternInfo() - read a pattern array record.
            */    
            int GetNumberOfPatterns () const;

            /**
            @par Synopsis
            
            - PatternInfo myPatInfo = myPatternSetup.GetPatternInfo (PatIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int PatIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfPatterns() method. }
              @endrow
            @endtable
                      
            @par Description
                      
            The GetPatternInfo method returns a pattern info record based off
            a specified index into the array of patterns.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ PatIndex }
                 @cell{ Integer value representing pattern array record number to read. If an 
                        out of range value is used the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:          
                               - StringS Name - Pattern name.          
                               - StringS PatternNamespace - Assigned namespace of pattern.          
                               - StringS FileName - Name of source and binary files on disk.          
                               - StringS SourcePath - Path to source file.          
                               - StringS BinaryPath - Path to binary file.          
                 @endcell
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
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            int num_recs = setup1.GetNumberOfPatterns();
            for (int patn = 0; patn < num_recs; patn++) {
             PatternInfo info = setup1.GetPatternInfo(patn);
            }
            @endcode
            @par See also
            - GetNumberOfPatterns() - number of records in array.    
            */
            PatternInfo GetPatternInfo ( int ) const;

            /**
            @par Synopsis
            
            - int myVariationCount = myPatternSetup.GetNumberOfVariations (PatIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int PatIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfPatterns() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetNumberOfVariations method returns the number of pattern variation subrows
            of the pattern. This is provided so a user can iterate through all
            the variations.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ PatIndex }
                 @cell{ Integer value representing pattern variation array record number to read. If an 
                        out of range value is used the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the number of records in the pattern variation array. 
                        This value will represent the total number of records\, including 
                        those that were introduced through inheritance. }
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
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            int num_recs = setup1.GetNumberOfVariations(patn);
            @endcode
            @par See also
            - GetPatternVariationInfo() - read a pattern variation subrow array record.
            */    
            int GetNumberOfVariations (int) const;

            /**
            @par Synopsis
            
            - PatternInfo myInfo = myPatternSetup.GetPatternVariationInfo (PatIndex, VarIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int PatIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfPatterns() method. }
              @endrow
              @startrow
                 @cell{ int VarIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfVariations() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetPatternVariationInfo method returns a pattern variation subrow info record based off
            a specified pattern index and variation subrow index.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ PatIndex }
                 @cell{ Integer value representing pattern array record number to read. If an 
                        out of range value is used the method will error. }
              @endrow
              @startrow
                 @cell{ VarIndex }
                 @cell{ Integer value representing pattern variation subrow number to read. If an 
                        out of range value is used the method will error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @startcell Single site structure:          
                               - StringS Name - Pattern name.          
                               - StringS PatternNamespace - Assigned namespace of pattern.          
                               - StringS FileName - Name of source and binary files on disk.          
                               - StringS SourcePath - Path to source file.          
                               - StringS BinaryPath - Path to binary file.          
                 @endcell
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
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            int num_recs = setup1.GetNumberOfVariations(patn);
            for (int varn = 0; varn < num_recs; varn++) {
             PatternInfo info = setup1.GetPatternVariationInfo(patn, varn);
            }
            @endcode
            @par See also
            - GetNumberOfVariations() - number of pattern variation subrows.    
            */
            PatternInfo GetPatternVariationInfo ( int, int ) const;

            /** @} */
            /** @addtogroup PatternSetupInfo
            @{ */
            /**
            @par Synopsis
            
            - StringS myPatNamespace = myPatternSetup.GetNamespace()
            
            @par Description
            
			Returns the Namespace assigned
			or a blank string.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ StringS namespace assigned }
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
            PatternSetup setup1 = RunTime.GetActivePatternSetup();
            StringS namespace = setup1.GetNamespace();
            @endcode
            @par See Also
            
            */
            StringS GetNamespace() const;

             /** @deprecated Do not use this function. The mechanism for setting
                 the FormatSet was removed from the PatternSetup.
                 This method will be removed in a future release. */
            StringS GetFormatSet() const;

             /** @deprecated Do not use this function. The mechanism for setting
                 the FormatSet was removed from the PatternSetup.
                 This method will be removed in a future release. */
            StringS GetFormatSet( const PinML& Pin ) const;

            /** @} */
            /** @addtogroup PatternSetupMTD
            @{ */
            /**
            @par Synopsis
            
            - int myPatRatio = myPatternSetup.GetPeriodRatio();
            
            @par Description
                    
            The GetPeriodRatio method returns the period ratio when the PatternSetup object
            uses the MTD (Multi-Time Domain) feature.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the period ratio defined in the PatternSetup.
                        If the value is zero\, the PatternSetup is empty.
                        The value is one if the PatternSetup is not using the MTD feature. }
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
            int perRatio = setup1.GetPeriodRatio();
            @endcode
            @sa
             - GetDomainRatio() - get the DomainRatio by index
            */
            int GetPeriodRatio() const;

            /**
            @par Synopsis
            
            - int myDomainCount = myPatternSetup.GetNumberOfDomains();
            
            @par Description
                    
            The GetNumberOfDomains method returns the number of
            the MTD (Multi-Time Domain) domains specified by this PatternSetup object. 
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the number of MTD domains specified 
                        by the PatternSetup. If the value is zero\, the PatternSetup is empty.
                        The value is one if the PatternSetup is not using the MTD feature. }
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
            int numDomains = setup1.GetNumberOfDomains();
            @endcode
            @par See also
            - GetDomainName() - get domain name based off index.
            - GetDomainRatio() - get domain ratio based off index.
            - GetNumberOfDataRatios() - get the number of data ratios based off index.
            */
            int GetNumberOfDomains() const;

            /**
            @par Synopsis
            
            - StringS myDomainName = myPatternSetup.GetDomainName(DomainIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int DomainIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDomains() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetDomainName method returns the user specified name of the Domain
            specified by the domain index in a MTD (Multi-Time Domain) pattern.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ DomainIndex }
                 @cell{ Integer representing the index of the Domain in the PatternSetup. 
                        If the number is not within the valid range\, it will result in an error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Domain name.
                        An empty string if the PatternSetup is not using the MTD feature. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int numDomains = setup1.GetNumberOfDomains();
            for (int idx = 0; idx < numDomains; ++idx) {
             const StringS domain = setup1.GetDomainName(idx);
            }
            @endcode
            @par See also
            - GetNumberOfDomains() - number of domains in setup. 
            */
            const StringS GetDomainName(int DomainIndex) const;

            /**
            @par Synopsis
            
            - int myDomainRatio = myPatternSetup.GetDomainRatio(DomainIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int DomainIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDomains() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetDomainRatio method returns the user specified ratio of the Domain
            specified by the domain index.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ DomainIndex }
                 @cell{ Integer representing the index of the Domain in the PatternSetup. 
                        If the number is not within the valid range\, it will result in an error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Domain ratio.
                        The value is one if the PatternSetup is not using the MTD feature. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int numDomains = setup1.GetNumberOfDomains();
            for (int idx = 0; idx < numDomains; ++idx) {
             int ratio = setup1.GetDomainRatio(idx);
            }
            @endcode
            @par See also
            - GetNumberOfDomains() - number of domains in setup. 
            */
            int GetDomainRatio(int DomainIndex) const;

            /**
            @par Synopsis
            
            - int myDataRatioCount = myPatternSetup.GetNumberOfDataRatios(DomainIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int DomainIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDomains() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetNumberOfDataRatios method returns the number of DataRatio values
            defined on the specified domain index.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ DomainIndex }
                 @cell{ Integer representing the index of the Domain in the PatternSetup. 
                        If the number is not within the valid range\, it will result in an error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the number of DataRatio values specified 
                        by the domain index. If the value is zero\, the PatternSetup is empty.
                        The value is one if the PatternSetup is not using the MTD feature. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int numDomains = setup1.GetNumberOfDomains();
            for (int idx = 0; idx < numDomains; ++idx) {
             int numDataRatios = setup1.GetNumberOfDataRatios(idx);
            }
            @endcode
            @par See also
            - GetNumberOfDomains() - number of domains in setup. 
            */
            int GetNumberOfDataRatios(int DomainIndex) const;

            /**
            @par Synopsis
            
            - int myDataRatio = myPatternSetup.GetDataRatio(DomainIndex, DataRatioIndex);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ int DomainIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDomains() method. }
              @endrow
              @startrow
                 @cell{ int DataRatioIndex }
                 @cell{ I }
                 @cell{ Integer value greater than or equal to zero and less than the value 
                        returned from the GetNumberOfDataRatios() method. }
              @endrow
            @endtable
            @par Description
                      
            The GetDataRatio method returns the DataRatio value defined on
            the specified domain index and data ratio index.
                      
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ DomainIndex }
                 @cell{ Integer representing the index of the Domain in the PatternSetup. 
                        If the number is not within the valid range\, it will result in an error. }
              @endrow
              @startrow
                 @cell{ DataRatioIndex }
                 @cell{ Integer representing the index of the DataRatio of the Domain. 
                        If the number is not within the valid range\, it will result in an error. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Integer value representing the DataRatio value specified by
                        the domain index and data ratio index.
                        If the value is zero\, the PatternSetup is empty.
                        The value is one if the PatternSetup is not using the MTD feature. }
              @endrow
            @endtable
            @par Context
            Not context dependent.
            @par Restrictions
            No restrictions apply.
            @par Errors
            - ERR0010 - Invalid object.
            - ERR0002 - Invalid parameter.
            @par Examples
            @code
            int dataRatio = setup1.GetDataRatio(DomainIndex, DataRatioIndex);
            @endcode
            @par See also
            - GetNumberOfDomains() - number of domains in setup. 
            - GetNumberOfDataRatios() - number of data ratios in domain. 
            */
            int GetDataRatio(int DomainIndex, int DataRatioIndex) const;

            /**
            @par Synopsis
            
            - int myrefDomain = myPatternSetup.GetReferenceDomainName();
            
            @par Description
                    
            The GetReferenceDomainName method returns the reference
            Domain name of a MTD (Multi-Time Domain) pattern. The
            reference is the highest DataRatio of the first Domain
            identified in the PatternSetup.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Reference Domain name.
                        An empty string if the PatternSetup is not using the MTD feature. }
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
            const StringS domainName = setup1.GetReferenceDomainName();
            @endcode
            @par See also
            - GetReferenceDataRatio() - reference data ratio.
            */
            const StringS GetReferenceDomainName() const;


            /**
            @par Synopsis
            
            - int myRefRatio = myPatternSetup.GetReferenceDataRatio();
            
            @par Description
                    
            The GetReferenceDataRatio method returns the reference DataRatio in a MTD (Multi-Time Domain) pattern. The reference is
            the highest DataRatio of the first Domain identified in the PatternSetup.
                    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ Reference DataRatio.
                        The value one if the PatternSetup is not using the MTD feature. }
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
            int dataRatio = setup1.GetReferenceDataRatio();
            @endcode
            @par See also
            - GetReferenceDomainName() - reference domain name.
            */
            int GetReferenceDataRatio() const;


            /**
            @par Synopsis
            
            - PinML myPins = myPatternSetup.GetPatternPins(DomainName);
            
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
                 @header{ Acceptable Values }
              @endrow
              @startrow
                 @cell{ const StringS DomainName }
                 @cell{ I }
                 @cell{ Valid string with the name of a domain. }
              @endrow
            @endtable
            @par Description
                      
            The GetPatternPins method returns a PinML object
            representing the set of pins that are setup by the Domain of
            a MTD (Multi-Time Domain) pattern in the PatternSetup
            object.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ Description }
              @endrow
              @startrow
                 @cell{ DomainName }
                 @cell{ Name of domain. If the domain can not be found the method will return UTL_VOID. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ PinML object representing the set of pins setup by the Domain in PatternSetup. 
                        If the PatternSetup is empty\, an UTL_VOID will be returned.
                        All pins in PatternSetup if the PatternSetup is not using the MTD feature. }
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
            PinML pins = setup1.GetPatternPins(DomainName);
            @endcode
            @sa
            - GetDomainName() - get the Domain name from its index
            - GetNumberOfDomains() - get the number of Domains
            */
            const PinML GetPatternPins(const StringS DomainName) const;
			/** @} */

    	/** @} */
        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

