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


    // CONSTANT DECLARATION ****************************************************

    // ENUM DECLARATIONS *******************************************************









    enum PINMODE_MUX
    {
      PMMUX_NONE,               /* No mux mode operation.*/
      PMMUX_DUAL,               /* Mux two adjacent pins.*/
      PMMUX_QUAD,               /* Quad mux HS feature.*/
      PMMUX_NOT_DEFINED         /* Not defined.*/
    };

    enum PINMODE_DIFF
    {
      PMDIF_NONE,               /* Single ended drive and compare.*/
      PMDIF_BIDIRECT,               /* Diff on both drive and compare.*/
      PMDIF_IN,                 /* Diff on drive, single on compare.*/
      PMDIF_OUT,                /* Single on drive, diff on compare.*/
      PMDIF_NOT_DEFINED         /* Not defined.*/ 
    };

    enum PINMODE_DRIVE
    {
      PMDRV_PATTERN,            /* Default driver mode.*/
      PMDRV_LOW,                /* Static drive low.*/
      PMDRV_HIGH,               /* Static drive high.*/
      PMDRV_OFF,                /* Static drive off.*/
      PMDRV_ON,                 /* Static drive on.*/
      PMDRV_NOT_DEFINED         /* Not defined.*/
    };

    enum PINMODE_COMPARE
    {
      PMCMP_PATTERN,            /* Both active and float strobes.*/
      PMCMP_MASK,               /* %Mask compare.*/
      PMCMP_SRC_SYNC,           /* Source Synchronous compare.*/
      PMCMP_NOT_DEFINED         /* Not defined.*/
    };

    enum PINMODE_LOAD
    {
      PMLD_ACTIVE_LOAD,             /* Normal dynamic load.*/
      PMLD_OFF,                 /* Load always off.*/
      PMLD_VTT,                 /* Load using VTT termination.*/
      PMLD_HVTT,                /* Load using HVTT termination.*/
      PMLD_RLOAD,               /* Resistive Load. */
      PMLD_NOT_DEFINED          /* Not defined.*/
    };

    enum PINMODE_CLOCK
    {
        PMCLK_T0,                  /* Pin is associated with T0 Clock.*/
        PMCLK_C0_SYNC,             /* Pin is associated with C0 Clock; reset with each T0.*/
        PMCLK_C0_ASYNC,            /* Pin is associated with C0 Clock; asynchronous to T0.*/
        PMCLK_C1_SYNC,             /* Pin is associated with C1 Clock; reset with each T0.*/
        PMCLK_C1_ASYNC,            /* Pin is associated with C1 Clock; asynchronous to T0.*/
        PMCLK_C2_SYNC,             /* Pin is associated with C2 Clock; reset with each T0.*/
        PMCLK_C2_ASYNC,            /* Pin is associated with C2 Clock; asynchronous to T0.*/
        PMCLK_C3_SYNC,             /* Pin is associated with C3 Clock; reset with each T0.*/
        PMCLK_C3_ASYNC,            /* Pin is associated with C3 Clock; asynchronous to T0.*/
        PMCLK_NOT_DEFINED          /* Not defined.*/
    };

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
    struct TimingInfo
    {
      StringS       WFTRefName;     /* Name of the WFTRef.*/
      BoolS         PrimaryPeriod;  /* Is this timeset important to clocking?*/
      StringS1D     WFTables;       /* List of waveform table assignments.*/
      FloatS        Period;         /* Programmed user period value.*/
      FloatS        ActualPeriod;   /* Actual realized period with base period resolution.*/
      FloatS        PeriodError;    /* Period error between programmed and actual.*/
    };
    
    //--------------------------------------------------------------------------
    struct PatternInfo
    {
        StringS      Name;          /* Pattern name.*/
        StringS      PatternNamespace; /* Assigned namespace of pattern.*/
        StringS      FileName;      /* Name of source and binary files on disk.*/
        StringS      SourcePath;    /* Path to source file.*/
        StringS      BinaryPath;    /* Path to binary file.*/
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
    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    class PatternSetup : public Object
    {
        public:




            PatternSetup();
            PatternSetup( const Object & );
            PatternSetup( const PatternSetup & );
            explicit PatternSetup( const MagicVar & );
            PatternSetup( const StringS & );
            PatternSetup( const char * );
            ~PatternSetup();

            PatternSetup & operator= ( const Object & );
            PatternSetup & operator= ( const PatternSetup & );
            OA_INHERIT_ASSIGN(Object);



            int GetIdentifier() const;



            const PinML GetPatternPins() const;


            void  SetActivePins( const PinML& Pins );


            void  ReloadPinmodes();


            void  Restore();



            int GetNumberOfPatternBurst() const;



            int GetPatternBurstIndex(const PatternBurst &burst) const;


            const StringS GetLastPatternBurst() const;


            const PatternBurst GetPatternBurst( int BurstIndex ) const;



            FloatS GetMasterClockValue() const;

            FloatS GetMasterPeriodValue() const;



            int GetNumberOfWFTRefs() const;


            TimingInfo GetTimingInfo( int WFTRefIndex ) const;



            int GetNumberOfPinmodes() const;


            int GetNumberOfSubPinmodes( int PinmodeIndex ) const;


            PinModeInfo GetPinmodeInfo( int PinmodeIndex, int SubPinmodeIndex = -1 ) const;

            PinModeInfo GetPinmodeInfo( const PinML& Pin ) const;



            int GetNumberOfInstrumentRows() const;

            InstrumentRowInfo GetInstrumentRowInfo(int InstrumentRowIndex) const;


            int GetNumberOfSyncRefRows() const;

            SyncRefInfo GetSyncRefInfo(int SyncRefIndex) const;



            static PatternSetup Find( const StringS & ); // finds an object by name
            static PatternSetup Find( const char * );    // finds an object by name


    
            int FindPatternIndex ( const Pattern & ) const;
            int FindPatternIndex ( const StringS & ) const;

    
            int GetNumberOfPatterns () const;


            PatternInfo GetPatternInfo ( int ) const;

    
            int GetNumberOfVariations (int) const;


            PatternInfo GetPatternVariationInfo ( int, int ) const;



            StringS GetNamespace() const;


            StringS GetFormatSet() const;


            StringS GetFormatSet( const PinML& Pin ) const;



            int GetPeriodRatio() const;


            int GetNumberOfDomains() const;


            const StringS GetDomainName(int DomainIndex) const;


            int GetDomainRatio(int DomainIndex) const;


            int GetNumberOfDataRatios(int DomainIndex) const;


            int GetDataRatio(int DomainIndex, int DataRatioIndex) const;


            const StringS GetReferenceDomainName() const;



            int GetReferenceDataRatio() const;



            const PinML GetPatternPins(const StringS DomainName) const;

        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

