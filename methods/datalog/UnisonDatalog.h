#pragma once
// *************************************************************************************
//  Module      : UnisonDatalog.h
//  Description : Unison standard ASCII and STDFV4 Datalog methods
//
//  Copyright (C) LTX-Credence Corporation 2009.  All rights reserved.
// *************************************************************************************

#include <Unison.h>
#include <DatalogMethod.h>


        /** @file
        @brief Defines @ref UnisonDatalogAPIs "UnisonDatalog" Default Datalog Method */
        /** @defgroup UnisonDatalogAPIs UnisonDatalog Default Datalog Method
        @{
        @ingroup DatalogSystem
        Unison supplies default Datalog methods as part of the release including source code. These
        methods can be used directly in device programs, replaced with customer specific methods, or
        both. A Datalog method is made available to a test program by placing a library file into
        one of the directories specified in the search path defined in the TestProg clause of the una 
        file.

        Currently Unison supplies the following formatted Datalog outputs:
        @starttable
          @startrow
            @header{ Datalog Format }
            @header{ Datalog Method }
            @header{ Description }
          @endrow
          @startrow
            @cell{ ASCII }
            @cell{ UnisonDatalog }
            @cell{ ASCII formatted output that is typically sent to a DataViewer or to a text file. }
          @endrow
          @startrow
            @cell{ STDFV4 }
            @cell{ UnisonDatalog }
            @cell{ STDFv4 formatted output that is typically sent to a binary file. }
          @endrow
          @startrow
            @cell{ File }
            @cell{ UnisonRITdb }
            @cell{ RITdb formatted output that is sent to a SQLite database file. }
          @endrow
          @startrow
            @cell{ Stream }
            @cell{ UnisonRITdb }
            @cell{ RITdb formatted output that is sent to an MQTT broker (IoT). }
          @endrow
        @endtable
        See @ref UnisonRITdbAPIs "Unison RITdb" and UnisonRITdb for more information on RITdb.\n


        Datalog methods are used to define a standard datalog interface. The system software 
        contributes a set of events to the Datalog methods. The @ref DLOG_BIFS contribute the 
        application data events that are reported by the test program execution.
    
        Unison supports STDFv4 with the option to support the Scan 2007.1 extensions. This
        is accomplishd using a default datalog method called UnisonDatalog, a STDFv4 interface
        library to minimize the impact of STDFv4 to the method writer, and an STDFv4 record
        structure that deals with compression and input / output of the STDFv4 standard.
        The following table includes the STDFv4 record types of the specifications, which records 
        are used by the UnisonDatalog implementation, and the API support that is available for each
        record type.
        @starttable
          @startrow
            @header{ Record }
            @header{ Used }
            @header{ Supported By }
            @header{ Description }
          @endrow
          @startrow
            @cell{ FAR }
            @cell{ Yes }
            @cell{ STDFV4_FAR }
            @cell{ File Attributes Record. }
          @endrow
          @startrow
            @cell{ ATR }
            @cell{ No }
            @cell{ STDFV4_ATR }
            @cell{ Audit Trail Record. }
          @endrow
          @startrow
            @cell{ VUR }
            @cell{ Yes }
            @cell{ STDFV4_VUR }
            @cell{ Version Update Record (Scan 2007.1). }
          @endrow
          @startrow
            @cell{ MIR }
            @cell{ Yes }
            @cell{ STDFV4_MIR }
            @cell{ Master Information Record. }
          @endrow
          @startrow
            @cell{ MRR }
            @cell{ Yes }
            @cell{ STDFV4_MRR }
            @cell{ Master Results Record. }
          @endrow
          @startrow
            @cell{ PCR }
            @cell{ Yes }
            @cell{ STDFV4_PCR  }
            @cell{ Part Count Record. }
          @endrow
          @startrow
            @cell{ HBR }
            @cell{ Yes }
            @cell{ STDFV4_HBR  }
            @cell{ Hardware Bin Record. }
          @endrow
          @startrow
            @cell{ SBR }
            @cell{ Yes }
            @cell{ STDFV4_SBR  }
            @cell{ Software Bin Record. }
          @endrow
          @startrow
            @cell{ PMR }
            @cell{ Yes }
            @cell{ STDFV4_PMR  }
            @cell{ Pin Map Record. }
          @endrow
          @startrow
            @cell{ PGR }
            @cell{ Yes }
            @cell{ STDFV4_PGR  }
            @cell{ Pin Group Record. }
          @endrow
          @startrow
            @cell{ PLR }
            @cell{ No }
            @cell{ STDFV4_PLR  }
            @cell{ Pin List Record. }
          @endrow
          @startrow
            @cell{ RDR }
            @cell{ Yes }
            @cell{ STDFV4_RDR  }
            @cell{ Retest Data Record. }
          @endrow
          @startrow
            @cell{ SDR }
            @cell{ Yes }
            @cell{ STDFV4_SDR  }
            @cell{ Site Description Record. }
          @endrow
          @startrow
            @cell{ PSR }
            @cell{ Yes }
            @cell{ STDFV4_PSR  }
            @cell{ Pattern Sequence Record (Scan 2007.1). }
          @endrow
          @startrow
            @cell{ WIR }
            @cell{ Yes }
            @cell{ STDFV4_WIR  }
            @cell{ Wafer Information Record. }
          @endrow
          @startrow
            @cell{ WRR }
            @cell{ Yes }
            @cell{ STDFV4_WRR  }
            @cell{ Wafer Results Record. }
          @endrow
          @startrow
            @cell{ WCR }
            @cell{ Yes }
            @cell{ STDFV4_WCR  }
            @cell{ Wafer Configuration Record. }
          @endrow
          @startrow
            @cell{ PIR }
            @cell{ Yes }
            @cell{ STDFV4_PIR  }
            @cell{ Part Information Record. }
          @endrow
          @startrow
            @cell{ PRR }
            @cell{ Yes }
            @cell{ STDFV4_PRR  }
            @cell{ Part Results Record. }
          @endrow
          @startrow
            @cell{ TSR }
            @cell{ Yes }
            @cell{ STDFV4_TSR  }
            @cell{ Test Synopsis Record. }
          @endrow
          @startrow
            @cell{ PTR }
            @cell{ Yes }
            @cell{ STDFV4_PTR  }
            @cell{ Parametric Test Record. }
          @endrow
          @startrow
            @cell{ MPR }
            @cell{ Yes }
            @cell{ STDFV4_MPR  }
            @cell{ Multiple-Result Parameteric Record. }
          @endrow
          @startrow
            @cell{ FTR }
            @cell{ Yes }
            @cell{ STDFV4_FTR  }
            @cell{ Functional Test Record. }
          @endrow
          @startrow
            @cell{ STR }
            @cell{ Yes }
            @cell{ STDFV4_STR  }
            @cell{ Scan Test Record (Scan 2007.1). }
          @endrow
          @startrow
            @cell{ DTR }
            @cell{ Yes }
            @cell{ STDFV4_DTR  }
            @cell{ Datalog Test Record. }
          @endrow
          @startrow
            @cell{ GDR }
            @cell{ Yes }
            @cell{ STDFV4_GDR  }
            @cell{ Generic Data Record. }
          @endrow
          @startrow
            @cell{ BPS }
            @cell{ No }
            @cell{ STDFV4_BPS  }
            @cell{ Begin Program Section Record. }
          @endrow
          @startrow
            @cell{ EPS }
            @cell{ No }
            @cell{ STDFV4_EPS  }
            @cell{ End Program Section Record. }
          @endrow
        @endtable
 
        @anchor UnisonDatalogDescription
        @par UnisonDatalog Description
        The UnisonDatalog method collects, formats, and outputs both ASCII and STDFv4 datalog 
        information. UnisonDatalog has multiple Attribute selections to control overall data
        processed and specific formatting for each of the format capabilities.\n\n
        The following table identifies the Attribute selections available to the user:
        @starttable
          @startrow
            @header{ Attribute }
            @header{ Default }
            @header{ Formats Affected }
            @header{ Description }
          @endrow
          @startrow
            @cell{ AppendPinName }
            @header{ true }
            @cell{ ASCII, STDFV4 }
            @cell{ If enabled, any single Pin name passed in through the DLOG BIFS will be appended to the Test Text field. }
          @endrow
          @startrow
            @cell{ ASCIIDatalogInColumns }
            @header{ false }
            @cell{ ASCII }
            @cell{ If enabled, the ASCII display for measured values will show each site in its own column which can make the display smaller and make it much easier to compare measurement values per site. Enable of this Attribute is not recommended when using a large amount of sites. It should be noted that a single set of test limits from the first site will be displayed so, this feature is not recommended when using per site limits. }
          @endrow
          @startrow
            @cell{ ASCIIOptimizeForUnscaledValues }
            @header{ false }
            @cell{ ASCII }
            @cell{ If enabled, a larger width is used for the integer part of floating point values in ASCII display.  This wider representation is intended for cases where the user wants to use unscaled values. }
          @endrow
          @startrow
            @cell{ ASCIIShortSummary }
            @header{ false }
            @cell{ ASCII }
            @cell{ If enabled, the ASCII display for Summary will be very terse and small. }
          @endrow
          @startrow
            @cell{ ASCIISummaryOnly }
            @header{ false }
            @cell{ ASCII }
            @cell{ If enabled, only Summary information will be displayed. }
          @endrow
          @startrow
            @cell{ ASCIIWaferSublotSummary }
            @header{ true }
            @cell{ ASCII }
            @cell{ If enabled, an automatic ASCII Sublot Summary will be displayed at End of Wafer. }
          @endrow
          @startrow
            @cell{ EnableDebugText }
            @header{ false }
            @cell{ ASCII }
            @cell{ If enabled, any string sent to DLOG.DebugText() will be displayed in the ASCII output. }
          @endrow
          @startrow
            @cell{ EnableScan2007 }
            @header{ false }
            @cell{ ASCII, STDFV4 }
            @cell{ If enabled, any Functional tests will additionally create Scan test records. }
          @endrow
          @startrow
            @cell{ EnableVerbose }
            @header{ false }
            @cell{ ASCII, STDFV4 }
            @cell{ If enabled, any Functional tests will output per Pin status information. Enable of this feature can add additional overhead to the datalog. }
          @endrow
          @startrow
            @cell{ EnhancedFunctionalChars }
            @header{ false }
            @cell{ ASCII }
            @cell{ If enabled and EnableVerbose is enabled, any predefined Pin status characters will be used in the ASCII Pin status display. The default characters if this Attribute is disabled are F for a failing Pin and a period (dot) for a passing Pin. The default characters if this Attribute is enabled are L for low failure, H for high failure, M for midband failure, V for valid failure, and period (dot) for a passing Pin. The failing pin alias characters can be customized using the enhanced_char_set datalog control in options.cfg. }
          @endrow
          @startrow
            @cell{ PerSiteSummary }
            @header{ true }
            @cell{ ASCII, STDFV4 }
            @cell{ If enabled, per site Summary information will be output in addition to the all sites information. }
          @endrow
          @startrow
            @cell{ UnitAutoscaling }
            @header{ false }
            @cell{ ASCII }
            @cell{ If enabled, the ASCII display of Engineering Units will be autoscaled. }
          @endrow
        @endtable
  
        @par Summary Data Collection
        The user can enable or disable collection of TSR results using the Datalog menu in
        the operator panel. If collection of TSR results is enabled the DLOG BIFs will collect
        the data and upon the Summary event, the information will be read by the Datalog method
        and processed.
    
        @par STDF Data Compression
        The STDF content is automatically compressed using the techniques specified in the STDFv4
        specification. That compression is applied to PTR, MPR, and FTR record types. Valid PMR
        records are put in for all sites so that the resource names are available but all records
        that refer to the PMR  refer to the first loaded site.
    
        @par Source Code Supplied
        The source code for UnisonDatalog is supplied in the operating system,
        in the directory $LTXHOME/unison/ltx/methods/LTXCDatalogMethods<br>
        This code can be used as a starting point for datalog customizations, if needed.

        @} */
    
// The following is the main Unison Datalog class declaration. The class is composed of:
//     A set of DatalogAttributes that compose the optional parameters for the datalogger.
//     A set of events and datalog entries to respond to.
//     A data collection class per event and entry.
//     A data formatting class per event and entry per supported format (ASCII and STDFV4).

/** @defgroup UTL_Datalog UTL_Datalog
 * @{
 */
namespace UTL_Datalog {
    class UnisonDatalogData;                    // forward reference

    /** @brief UnisonDatalog Datalog method
      * The UnisonDatalog datalog method provides the ASCII and STDFv4 datalog features for Unison.\n\n
      * See @ref UnisonDatalogAPIs "Unison Datalog Overview" for more information on STDFv4.\n
      * See @ref UnisonDatalogDescription "UnisonDatalog Description" for more information on the method capabilities.\n\n
      * UnisonDatalog is implemented as a datalog method with an array of event handlers which collect data and format 
      * the output data. Each event handler is derived from a base class called UnisonDatalogData which connects the 
      * UnisonDatalog instance to the event handlers.\n\n
      * See UnisonDatalogData for additional details on the implementation.
      */
    class UnisonDatalog : public DatalogMethod {
    public:
        UnisonDatalog();
        virtual ~UnisonDatalog();
    
         /** @par Synopsis
           * - bool = GetSummaryNeeded();
           * @return Will return true if any events have been formatted since the Lot was started.
           * @par Description
           * This method will true if data has been submitted by the event classes indicating that a
           * Summary will have valid data within it.
           *
           * @code
             bool summary_needed = GetSummaryNeeded();
           * @endcode
           * See also @ref UnisonDatalogData::SetSummaryNeeded
           */
        bool GetSummaryNeeded() const;
    
        /**
          * @par Synopsis
          * - type = GetOutputType(format);
          *
          * @param format A string indicated the datalog method format selected by user.
          * @return OutputType enumerated value.
          *
          * @par Description
          * Each datalog method supplies this field to the base DatalogMethod class for the specified 
          * format string. For the UnisonDatalog datalog method, the format selections are:\n
          *     format = "ASCII"  - Will return ASCII\n
          *     format = "STDFV4" - Will return BINARY
          */
        virtual OutputType GetOutputType(const char *format) const;
        /**
          * @par Synopsis
          * - bool = ValidateSetup(format);
          *
          * @param format A string indicated the datalog method format selected by user.
          * @return bool value, false or true.
          *
          * @par Description
          * Gives the Datalog Method designer a chance to validate the Attribute setup
          * versus the assigned Format string. For the UnisonDatalog method, this is
          * used to capture the assigned Format string and will use it to control
          * collection of data when the SummaryOnly Attribute is enabled. This method 
          * will always return true.
          */
        virtual bool ValidateSetup(const char *format);
        /**
          * @par Synopsis
          * - type = ValidateSetup(format);
          *
          * @param format A string indicated the datalog method format selected by user.
          * @return DestinationTypes enumerated value
          *
          * @par Description
          * Gives the Datalog Method designer the ability to disable the available
          * destination fields in the Datalog menu of the operator panel. The
          * DestinationTypes enumeration is a bit field enumeration. For the
          * UnisonDatalog method, the following will be returned:\n
          *     format = "ASCII"  - DestinationTypes(FILE_DEST | PRINTER_DEST | TRANSCRIPT_DEST | SOCKET_DEST)\n
          *     format = "STDFV4" - DestinationTypes(FILE_DEST | SOCKET_DEST)
          */
        virtual DestinationTypes GetValidDestinations(const char *format) const;
    
        UnisonDatalog(const UnisonDatalog&) = delete;             // disable copy
        UnisonDatalog &operator=(const UnisonDatalog&) = delete;  // disable copy
    
    protected:
        bool SummaryNeeded;                             // set to true when data is made available
        FlowNode CurrentFN;                             // Active FlowNode name
        StringS CurrentBlock;                           // Active TestBlock
        DatalogMethod::SystemEvents LastFormatEvent;    // Last formatted event type
        DatalogAttribute ASCIISummaryOnly;              // Display Summary only if ASCII
        DatalogAttribute PerSiteSummary;                // Display per site summary information or not
        DatalogAttribute EnableVerbose;                 // Display verbose information or not
        DatalogAttribute EnableDebug;                   // Display DebugText information or not
        DatalogAttribute UnitAutoscaling;               // Autoscale units to engineering multipliers
        DatalogAttribute ASCIIDatalogInColumns;         // Autoscale units to engineering multipliers
        DatalogAttribute AppendPinName;                 // Append pin name for parametric results
        DatalogAttribute EnhancedFuncChars;             // Complex functional datalog characters
        DatalogAttribute EnableScan2007;                // Enabled STDF V4 2007.1 Scan support
        DatalogAttribute ASCIIOptimizeForUnscaledValues;// Use larger width for integer part
        DatalogAttribute ASCIIShortSummary;             // Show short summary if ASCII
        DatalogAttribute ASCIIWaferSublotSummary;       // Show Wafer Sublot Summary if ASCII
        PinML VerbosePins;                              // Cache for functional verbose pin header
        UnsignedM NumTestsExecuted;                     // Number of PTR, MPR, and FTRs executed in last run
        FloatS FinishTime;                              // Time of last execution, updated at EOT
        int FieldWidth;                                 // this one is set by the UnisonDatalog_FieldWidth OpVar if present.
                                                        // Checked and changed in StartOfTest event
        StringS PassString;                             // Stores pass string value
        bool IsASCIIFormat;                             // Will be true if the assigned format is ASCII
    
        friend class UnisonDatalogData;
    };

    /** @brief Base sub-class for UnisonDatalog Datalog method
      * @details The UnisonDatalogData class is the base class used by the array of event classes that
      * implement the details for the UnisonDatalog datalog method. This class implements common 
      * services for the event classes and provides an interface to the UnisonDatalog class instance
      * that they are created by.
      *
      * The event classes are composed of two main functions, a collector and a formatter.
      *
      * The collector gathers data needed to format and output the datalog information and is
      * synchronous with the Unison runtime. The collector can gather data anywhere from the
      * Unison APIs or even data that is provided through the test program. In the Unison
      * datalog design, the formatters can be executed at a later time (including during index
      * time) so it is important that the collector cache all data needed for the formatter.
      *
      * The formatter is used to format and output the datalog information using data collected.
      * The formatter may not work correctly if information from the Unison APIs or the test
      * program are accessed directly. Site and PinML iterators do work as long as the Sites
      * instance and PinML instances are cached by the collector.
      *
      * For UnisonDatalog the event sub-classes, the collection is done as part of the constructor
      * of the event sub-class and to formatter is called back from the Unison datalog engine
      * via the Format virtual method. A separate virtual method for formatting ASCII and STDFv4
      * are provided and called by the Format virtual method.
      */
    class UnisonDatalogData : public DatalogData {
    public:
        UnisonDatalogData(DatalogMethod::SystemEvents event, UnisonDatalog &parent);
        virtual ~UnisonDatalogData() = 0;

        // public methods for reading the members
        /** @par Synopsis
          * - bool = GetASCIISummaryOnly();
          * @return Returns false if the ASCIISummaryOnly Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the ASCIISummaryOnly Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetASCIISummaryOnly()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetASCIISummaryOnly() const;
        /** @par Synopsis
          * - bool = GetSummaryBySite();
          * @return Returns false if the PerSiteSummary Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the PerSiteSummary Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetSummaryBySite()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetSummaryBySite() const;
        /** @par Synopsis
          * - bool = GetVerboseEnable();
          * @return Returns false if the EnableVerbose Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the EnableVerbose Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetVerboseEnable()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetVerboseEnable() const;
        /** @par Synopsis
          * - bool = GetDebugEnable();
          * @return Returns false if the EnableDebugText Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the EnableDebugText Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetDebugEnable()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetDebugEnable() const;
        /** @par Synopsis
          * - bool = GetAppendPinName();
          * @return Returns false if the AppendPinName Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the AppendPinName Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetAppendPinName()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetAppendPinName() const;
        /** @par Synopsis
          * - bool = GetUnitAutoscaling();
          * @return Returns false if the UnitAutoscaling Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the UnitAutoscaling Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetUnitAutoscaling()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetUnitAutoscaling() const;
        /** @par Synopsis
          * - bool = GetASCIIDatalogInColumns();
          * @return Returns false if the ASCIIDatalogInColumns Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the ASCIIDatalogInColumns Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetASCIIDatalogInColumns()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetASCIIDatalogInColumns() const;
        /** @par Synopsis
          * - bool = GetEnhancedChars();
          * @return Returns false if the EnhancedFunctionalChars Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the EnhancedFunctionalChars Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetEnhancedChars()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetEnhancedChars() const;
        /** @par Synopsis
          * - bool = GetScanEnable();
          * @return Returns false if the EnableScan2007 Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the EnableScan2007 Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetScanEnable()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetScanEnable() const;
        /** @par Synopsis
          * - bool = GetASCIIOptimizeForUnscaledValues();
          * @return Returns false if the ASCIIOptimizeForUnscaledValues Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the ASCIIOptimizeForUnscaledValues Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetASCIIOptimizeForUnscaledValues()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetASCIIOptimizeForUnscaledValues() const;
        /** @par Synopsis
          * - bool = GetASCIIShortSummary();
          * @return Returns false if the ASCIIShortSummary Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the ASCIIShortSummary Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetASCIIShortSummary()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetASCIIShortSummary() const;
        /** @par Synopsis
          * - bool = GetASCIIWaferSublotSummary();
          * @return Returns false if the ASCIIWaferSublotSummary Attribute is Disabled, true if Enabled.
          * @par Description
          * The method provides the state of the ASCIIWaferSublotSummary Attribute of the parent UnisonDatalog
          * instance to the event class that is derived from UnisonDatalogData.
          *
          * @code
            if (GetASCIIWaferSublotSummary()) {
            }
          * @endcode
          * See also @ref UnisonDatalogDescription "UnisonDatalog Attributes"
          */
        bool GetASCIIWaferSublotSummary() const;
        /** @par Synopsis
          * - FloatS = GetDlogTime();
          * @return Returns floating point UTC epoch time of start of collection time of event.
          * @par Description
          * This method provides the UTC time at when the derived event class was constructed
          * as a floating point number. The event class construction is the time of data collection.
          *
          * @code
            MIR.SetInfo(GetDlogTime(), GetDlogTime());
          * @endcode
          */
        const FloatS &GetDlogTime() const;
        /** @par Synopsis
          * - SystemEvents = GetEvent();
          * @return Returns SystemEvents enumeration applicable to the derived event class.
          * @par Description
          * This method provides the event type of the derived event class which is passed
          * into the UnisonDatalogData class through the constructor.
          *
          * See also @ref GetLastFormatEvent
          */
        const DatalogMethod::SystemEvents GetEvent() const;
        /** @par Synopsis
          * - SystemEvents = GetLastFormatEvent();
          * @return Returns SystemEvents enum of last output format.
          * @par Description
          * This method returns the last formatted record type used. This is used for the ASCII
          * format to determine when to output a new header for the information.
          *
          * @code
            if ((GetLastFormatEvent() != DatalogMethod::ParametricTest) && (GetLastFormatEvent() != DatalogMethod::ParametricTestArray))
                OutputParametricHeader(output, field_width, GetASCIIDatalogInColumns(), false);
          * @endcode
          * See also @ref GetEvent
          */
        const DatalogMethod::SystemEvents GetLastFormatEvent() const;
        /** @par Synopsis
          * - SetLastFormatEvent();
          * @par Description
          * This method will update the LastFormatEvent member with the current Event member value.
          *
          * @code
            SetLastFormatEvent();
          * @endcode
          * See also @ref GetLastFormatEvent
          */
        void SetLastFormatEvent();
        /** @par Synopsis
          * - PinML& = GetVerbosePins();
          * @return Returns a C++ reference to the Parent method VerbosePins member.
          * @par Description
          * This method provides a reference to a PinML member in the parent datalog method that is
          * used to identify the last pin header used in the ASCII Functional format display. This
          * group is used to tell when a new Functional Test Pin header should be output.
          *
          * @code
            PinML &VerbosePins = GetVerbosePins();
            bool ShowHeaderOnce = false;
            if (GetLastFormatEvent() != DatalogMethod::FunctionalTest) {
                VerbosePins = UTL_VOID;                 // make sure a new header is output
                ShowHeaderOnce = true;
            }
          * @endcode
          * See also @ref GetLastFormatEvent
          */
        PinML &GetVerbosePins();
        /** @par Synopsis
          * - ResetNumTestsExecuted();
          * @par Description
          * This method will reset all sites of the  NumTestsExecuted member of the parent datalog method 
          * to zero. The NumTestsExecuted member is used to track the number of tests executed during the
          * test program execution.
          *
          * @code
            ResetNumTestsExecuted();
          * @endcode
          * See also @ref GetNumTestsExecuted \n
          * See also @ref IncNumTestsExecuted
          */
        void ResetNumTestsExecuted();
        /** @par Synopsis
          * - IncNumTestsExecuted();
          * @par Description
          * This method will increment the NumTestsExecuted member of the parent datalog method by
          * one for the DlogSites (Active sites at the time of the call) of the event. This will be 
          * called by each test event to identify a test was executed.
          *
          * @code
            IncNumTestsExecuted();
          * @endcode
          * See also @ref GetNumTestsExecuted \n
          * See also @ref ResetNumTestsExecuted
          */
        void IncNumTestsExecuted();
        /** @par Synopsis
          * - unsigned int = GetNumTestsExecuted(site);
          * @param site SITE enumeration value.
          * @return Returns the current number of tests executed.
          * @par Description
          * This method returns the current value of the NumTestsExecuted member of the parent datalog
          * method for the specified site.
          *
          * @code
            output << fixed << setw(10) << right << GetNumTestsExecuted(*s1) << "  ";
          * @endcode
          * See also @ref IncNumTestsExecuted \n
          * See also @ref ResetNumTestsExecuted
          */
        unsigned int GetNumTestsExecuted(SITE site) const;
#ifndef DOXYGEN_SHOULD_SKIP_THIS
        void SetFinishTime();
        const FloatS &GetFinishTime() const;
#endif
        /** @par Synopsis
          * - IntS = GetFieldWidth();
          * @return Returns integer representing a configured ASCII field width.
          * @par Description
          * This method returns the FieldWidth member of the parent datalog method. The field
          * width is the configured width of the ASCII format output for mesurements and specification
          * values. The default method uses the defaulted field width of 13. This feature is provided
          * so the field width can be dynamically configured.
          *
          * @code
            int field_width = GetFieldWidth();
            int int_part_width = GetIntegerPartWidth();
          * @endcode
          * See also @ref GetIntegerPartWidth \n
          * See also @ref SetFieldWidth
          */
        IntS GetFieldWidth();
        /** @par Synopsis
          * - SetFieldWidth(width);
          * @param width IntS reprenting field width used by ASCII format display.
          * @par Description
          * This method updates the FieldWidth member of the parent datalog method to the specified
          * width value. The field width is the configured width of the ASCII format output for 
          * mesurements and specification values. 
          *
          * @code
            SetFieldWidth(15);
          * @endcode
          * See also @ref GetFieldWidth
          */
        void SetFieldWidth(IntS width);
        /** @par Synopsis
          * - StringS = GetPassString();
          * @return Returns string representing a configured ASCII passing condition.
          * @par Description
          * This method returns the PassString member of the parent datalog method. The passing
          * string is the configured output of the ASCII passing result. The default method uses 
          * the defaulted passing string of " P ". This feature is provided so the passing status
          * can be dynamically configured.
          *
          * @code
            StringS PF = (Res[site] == TM_PASS) ? GetPassString() : (Res[site] == TM_FAIL) ? "*F*" : "   ";
          * @endcode
          * See also @ref SetPassString
          */
        StringS GetPassString();
        /** @par Synopsis
          * - SetPassString(pass);
          * @param pass StringS representing an updated passing status.
          * @par Description
          * This method updates the PassString member of the parent datalog method to the specified
          * pass value. The passing string is the configured output of the ASCII passing result.
          *
          * @code
            SetPassString(" PM");
          * @endcode
          * See also @ref GetPassString
          */
        void SetPassString(StringS pass);
        /** @par Synopsis
          * - int = GetIntegerPartWidth();
          * @return Returns integer representing resolution of ASCII displayed values.
          * @par Description
          * This method provides the selected resolution for measurements and limits based on the 
          * ASCIIOptimizeForUnscaledValues * Attribute setting.
          *
          * @code
            int field_width = GetFieldWidth();
            int int_part_width = GetIntegerPartWidth();
          * @endcode
          * See also @ref GetFieldWidth()
          */
        int  GetIntegerPartWidth() const;

        UnisonDatalogData() = delete;              // disable default constructor
        UnisonDatalogData(const UnisonDatalogData&) = delete; // disable copy
        UnisonDatalogData &operator=(const UnisonDatalogData&) = delete;  // disable copy

    protected:
        // The members will be collected upon construction
        FloatS DlogTime;                // Time a collection
        DatalogMethod::SystemEvents Event;      // Event type
        UnisonDatalog &Parent;             // My parent object

        /** @par Synopsis
          * - SetSummaryNeeded();
          * @par Description
          * This method will update the parent datalog method to indicate
          * information was formated and thus any Summary execution has
          * content to format.
          *
          * @code
          SetSummaryNeeded();
          * @endcode
          * See also @ref UnisonDatalog::GetSummaryNeeded
          */
        void SetSummaryNeeded(bool is_needed);
        /** @par Synopsis
          * - FormatTestDescription(str, user_desc);
          * @param str StringS to return result through.
          * @param user_desc StringS containing user supplied test description.
          * @par Description
          * This method will format the specified user_desc parameter with the
          * additional context of Test object name and Test Block name into the
          * specified str parameter if * applicable.
          *
          * @code
          FormatTestDescription(tdesc, testText);
          * @endcode
          */
        void FormatTestDescription(StringS &str, const StringS &user_desc) const;
        /** @par Synopsis
          * STDFV4Stream - GetSTDFV4Stream(make_private);
          * @param make_private Will make the stream exclusive if set to true.
          * @return Returns the stream format used by the STDFV4Interface classes.
          * @par Description
          * This method will return an instance of a STDFV4Stream representing the
          * datalog slot (0 - 9) that the datalog method is installed into. The STDFV4Stream
          * is used for writing information through the STDFV4Interface classes that are
          * used for STDFv4 output by the UnisonDatalog method.
          *
          * @code
            STDFV4Stream STDF = GetSTDFV4Stream(false);
            if (STDF.Valid()) {     // Valid STDF output is setup
            }
          * @endcode
          * See also @ref STDFV4Interface \n
          * See also @ref STDFV4Stream
          */
        STDFV4Stream GetSTDFV4Stream(bool make_private) const;
    };

    /** @brief The StartOfTestData class is called upon the StartOfTest event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  If SummaryOnly is false, outputs a couple of carraige returns to separate the touchdowns.\n
      * STDFV4: Outputs an STDFv4 PIR for each Selected site of the touchdown.
      */
    class StartOfTestData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "StartOfTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - StartOfTestData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * If the SummaryOnly Attribute is set to false, the StartOfTestData constructor caches the SelectedSites 
          * at the time of the call. The selected sites represent the full set of sites for the currently
          * active touchdown.
          */
        StartOfTestData(UnisonDatalog &parent, const DatalogBaseUserData*);
        virtual ~StartOfTestData();
          
        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        StartOfTestData(const StartOfTestData&) = delete; // Do not allow copies
        StartOfTestData &operator=(const StartOfTestData&) = delete; // Do not allow assignment
    protected:
        Sites SelSites;
        StringS TesterType;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref STDFV4_PIR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The EndOfTestData class is called upon the EndOfTest event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  If SummaryOnly is false, outputs all part results for the selected sites of the touchdown including 
      * serial number, pass / fail result, software bin, hardware bin, wafer coordinates if applicable, test time, 
      * number of tests executed, and device description.\n
      * STDFV4: Outputs an STDFv4 PRR for each Selected site of the touchdown.
      */
    class EndOfTestData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "EndOfTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - EndOfTestData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * If the SummaryOnly Attribute is set to false, the EndOfTestData constructor caches 
          * the SelectedSites, LoadedSites, and EndOfTestStruct information from the RunTimeCache
          * object at the time of the call. 
          *
          * See also @ref RunTimeCache::GetEndOfTestData
          */
        EndOfTestData(UnisonDatalog &parent, const DatalogBaseUserData*);
        virtual ~EndOfTestData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        EndOfTestData(const EndOfTestData&) = delete; // Do not allow copies
        EndOfTestData &operator=(const EndOfTestData&) = delete; // Do not allow assignment
    protected:
        EndOfTestStruct EOT;
        bool Valid;
        Sites SelSites;
        Sites LoadSites;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII(bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref STDFV4_PRR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The ProgramUnloadData class is called upon the unload of a program event. For UnisonDatalog,
      * this class checks for any data output since the last Summary event and if information has been
      * output, will trigger a Summary event to the datalog subsystem.
      */
    class ProgramUnloadData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "ProgramUnload".
          */
        static const char *GetEventName();
        ProgramUnloadData(UnisonDatalog &parent, const DatalogBaseUserData*);
        virtual ~ProgramUnloadData();

        /** @par Synopsis
          * - Format();
          * @par Description
          * This method does nothing at this time.
          */
        virtual void Format(const char *, bool, std::ostream &);

        ProgramUnloadData(const ProgramUnloadData&) = delete; // Do not allow copies
        ProgramUnloadData &operator=(const ProgramUnloadData&) = delete; // Do not allow assignment
        // ProgramUnload has no format, it triggers summaryOutput when needed.
    };

    /** @brief The ProgramResetData class is called upon the StartOfTest ProgramReset. For UnisonDatalog,
      * this class does the same operation as the EndOfTestData to insure proper completion of the data
      * for the touchdown is entered into the record. 
      * ASCII:  If SummaryOnly is false in addition to the data output in EndOfTestData, will output a warning
      * indicated that test program reset was executed.\n
      * STDFV4: Outputs an STDFv4 PRR for each Selected site of the touchdown.
      */
    class ProgramResetData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "ProgramReset".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - ProgramResetData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * If the SummaryOnly Attribute is set to false, the EndOfTestData constructor caches 
          * the SelectedSites and EndOfTestStruct information from the RunTimeCache
          * object at the time of the call. 
          *
          * See also @ref RunTimeCache::GetEndOfTestData
          */
        ProgramResetData(UnisonDatalog &parent, const DatalogBaseUserData*);
        virtual ~ProgramResetData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        ProgramResetData(const ProgramResetData&) = delete; // Do not allow copies
        ProgramResetData &operator=(const ProgramResetData&) = delete; // Do not allow assignment
    protected:
        EndOfTestStruct EOT;
        bool Valid;
        Sites SelSites;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref STDFV4_PRR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The SummaryData class is called upon the Summary event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  Outputs a Summary header that includes the Summary type, the test program
      * name, and many of the Lot information variables. If the ASCIIShortSummary Attribute
      * is set to false, outputs TSR summary if TSR collection is enabled in the Datalog
      * menu, outputs Bin summary, and output Part summary.\n
      * The TSR summary outputs overall statistics per test number tested and if the
      * PerSiteSummary Attribute is true, outputs per site statistics per test number.\n
      * The Bin summary outputs overall statistics per Bin object and if the PerSiteSummary
      * Attribute is true, outputs per site statistics per Bin object.\n
      * The Part summary outputs overall pass / fail statistics and if the PerSiteSummary
      * Attribute is true, outputs pass / fails statistics per site.\n
      * It should be noted that if the ASCIIWaferSublotSummary Attribute is false any
      * SubLot summary request made as part of the EndOfWafer event will be suppressed
      * from the ASCII output.\n
      * STDFV4: Outputs an overall STDFv4 TSR (if enabled), HBR, SBR, PCR, and MRR. If
      * the PerSiteSummary Attribute is enabled, outputs STDFv4 TSR (if enabled),
      * HBR, SBR, and PSR per site.
      */
    class SummaryData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "Summary".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - SummaryData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * The SummaryData constructor caches the LoadedSites, multiple Lot variables, the TSR validity
          * and statistics from the RunTimeCache object, the Bin pass / fail statistics from the RunTimeCache
          * object, and the Bin information and statistics from the RunTimeCache object at the time of the call. 
          */
        SummaryData(UnisonDatalog &parent, const DatalogSummaryInfo*);
        virtual ~SummaryData();

        static void RegisterToParent(UnisonDatalog &parent);

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        SummaryData(const SummaryData&) = delete; // Do not allow copies
        SummaryData &operator=(const SummaryData&) = delete; // Do not allow assignment
    protected:
        bool IsFinalSummary;
        bool FileClosingAfterSummary;
        bool DuringEndOfWafer;
        bool Valid;
        bool TSRValid;
        Sites LoadSites;
        // Lot Info
        StringS FileName;
        StringS ProgName;
        StringS UserName;
        StringS DUTName;
        StringS LotID;
        StringS SublotID;
        StringS LotStat;
        StringS LotType;
        StringS LotDesc;
        StringS ProdID;
        StringS WaferID;
        StringS FabID;
        StringS LotStart;
        StringS Shift;
        StringS Operator;
        StringS TesterName;
        StringS FlowName;
        StringS DIBName;
        StringS LimitTableName;
        StringS CurLocalTime;
        StringS CurGMTime;
        StringS PHName;
        StringS SumHdr;
        StringS TestMode;
        // Bin Info
        BinInfoArrayStruct BinInfo;
        HWBinInfoArrayStruct HWBinInfo;
        // Pass/Fail totals
        BinCountStruct Passes;
        BinCountStruct Fails;
        TSRInfoStruct TSRInfo;
    
        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * The FormatASCII method determines the behavior of the ASCIIShortSummary Attribute
          * with the default showing the Header information only (supressing the TSR, Bin, and
          * Part summaries). This method also suppresses the SubLot summary that is automatically
          * called as part of the EndOfWafer event if the ASCIIWaferSublotSummary is set to false.
          *
          * See also @ref FormatASCIIHeader \n
          * See also @ref FormatASCIITSR \n
          * See also @ref FormatASCIIBin \n
          * See also @ref FormatASCIIPart \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * If the Summary is not called when the file is being closed, the STDFV4 method will
          * not output anything into the STDF stream.\n
          * The FormatSTDFV4 method will create an overall TSR record for each unique test number
          * reported within the lot and if the PerSiteSummary Attribute is enabled, will create a 
          * per site TSR record for each unique test number reported within the lot.\n
          * The FormatSTDFV4 method will create an overall HBR record for each Bin object within
          * the test program and if the PerSiteSummary Attribute is enabled, will create a
          * per site HBR for each Bin object within the test progra for each loaded sitem.\n
          * The FormatSTDFV4 method will create an overall SBR record for each Bin object within
          * the test program and if the PerSiteSummary Attribute is enabled, will create a
          * per site SBR for each Bin object within the test program for each loaded site.\n
          * The FormatSTDFV4 method will create an overall PCR record and if the PerSiteSummary 
          * Attribute is enabled, will create a per site PCR for each loaded site.\n
          * The Format STDFV4 method will create an instance of an MRR. 
          * 
          * See also @ref STDFV4_TSR \n
          * See also @ref STDFV4_SBR \n
          * See also @ref STDFV4_HBR \n
          * See also @ref STDFV4_PCR \n
          * See also @ref STDFV4_MRR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatASCIIHeader(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats ASCII based header information for the Summary which includes
          * the program name, user name, LotID, WaferID (if applicable), and a set of lot
          * variables representing the setup.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII
          */
        virtual void FormatASCIIHeader(bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatASCIITSR(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats ASCII based TSR information if TSR collection has been
          * enabled in the Datalog menu. The TSR will contain statistics for each unique
          * test number used in the test program.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII
          */
        virtual void FormatASCIITSR(bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatASCIIBin(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats ASCII based Bin object statistics and setup for the lot.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII
          */
        virtual void FormatASCIIBin(bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatASCIIPart(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats ASCII based Part count and statistics for the lot.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII
          */
        virtual void FormatASCIIPart(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The StartOfWaferData class is called upon the StartOfWafer event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  Outputs a string containing the event and the WaferID for the event.\n
      * STDFV4: Outputs an STDFv4 WCR if this is the first Wafer in the lot and outputs a an STDFv4 WIR.
      */
    class StartOfWaferData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "StartOfWafer".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - StartOfWaferData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * The StartOfWaferData constructor caches the Active WaferMap object and the
          * active WaferID name.
          */
        StartOfWaferData(UnisonDatalog &parent, const DatalogBaseUserData*);
        virtual ~StartOfWaferData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        StartOfWaferData(const StartOfWaferData&) = delete; // Do not allow copies
        StartOfWaferData &operator=(const StartOfWaferData&) = delete; // Do not allow assignment
    protected:
        bool Valid;
        WaferMap WMap;
        StringS WaferID;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref STDFV4_WCR \n
          * See also @ref STDFV4_WIR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The EndOfWaferData class is called upon the EndOfWafer event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  Outputs Wafer finish time, a set of Wafer specific lot variables, the WaferID, and
      * the pass / fail statistics of the Wafer.\n
      * STDFV4: Outputs an STDFv4 WRR.
      */
    class EndOfWaferData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "EndOfWafer".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - EndOfWaferData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * The EndOfWaferData constructor caches the status and a WaferInfoStruct from the
          * RunTimeCache object and caches a set of Wafer specific lot variables.
          *
          * See also @ref RunTimeCache::GetWaferInfo \n
          * See also @ref TestProgram::GetLotInfo
          */
        EndOfWaferData(UnisonDatalog &parent, const DatalogBaseUserData*);
        virtual ~EndOfWaferData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        EndOfWaferData(const EndOfWaferData&) = delete; // Do not allow copies
        EndOfWaferData &operator=(const EndOfWaferData&) = delete; // Do not allow assignment
    protected:
        bool Valid;
        WaferInfoStruct WaferInfo;
        std::map<std::string, StringS> LotInfo;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref STDFV4_WRR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };
    
    /** @brief The StartOfLotData class is called upon the StartOfLot event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  Outputs the event, the LotID, and the Device Name.\n
      * STDFV4: If the file needs initialization, outputs an STDFv4 FAR, VUR (if applicable), MIR,
      * RDR (if applicable), SDR, a set of DTR identifying site groups above 255 (if applicable), 
      * a set of PMR per site, and a set of PGR for PinGroup objects found in the program.
      */
    class StartOfLotData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "StartOfLot".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - StartOfLotData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * The StartOfLotData constructor caches loaded sites, lot type, and an array of
          * lot variables representing the setup.
          *
          * See also @ref TestProgram::GetLotInfo
          */
        StartOfLotData(UnisonDatalog &parent, const DatalogBaseUserData*);
        virtual ~StartOfLotData();
        
        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        StartOfLotData(const StartOfLotData&) = delete; // Do not allow copies.
        StartOfLotData &operator=(const StartOfLotData&) = delete; // Do not allow assignment.
    protected:
        Sites SelSites;
        Sites LoadSites;
        StringS TesterType;
        ExecutionModeS LotType;
        std::map<std::string, StringS> LotInfo;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref STDFV4_FAR \n
          * See also @ref STDFV4_VUR \n
          * See also @ref STDFV4_MIR \n
          * See also @ref STDFV4_SDR \n
          * See also @ref STDFV4_DTR \n
          * See also @ref STDFV4_PMR \n
          * See also @ref STDFV4_PGR \n
          * See also @ref STDFV4Stream::SetSiteConfiguration \n
          * See also @ref STDFV4Stream::UnisonPinMap \n
          * See also @ref STDFV4Stream::UnisonPinGroups \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The EndOfLotData class is called upon the EndOfLot event. For UnisonDatalog,
      * this class does nothing but is left as a placeholder for any customization that may
      * be needed. UnisonDatalog uses the Summary event to output Lot ending information.
      */
    class EndOfLotData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "EndOfLot".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - EndOfLotData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          */
        EndOfLotData(UnisonDatalog &parent, const DatalogBaseUserData*);
        virtual ~EndOfLotData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        EndOfLotData(const EndOfLotData&) = delete; // Do not allow copies
        EndOfLotData &operator=(const EndOfLotData&) = delete; // Do not allow assignment

        // Endof Lot is noop by default.
    };
    
    /** @brief The StartTestNodeData class is called upon the StartTestNode event. For UnisonDatalog,
      * this class provides:\n
      * ASCII: Used to insure a new ASCII header is output if needed.\n
      * STDFV4: Not used.
      */
    class StartTestNodeData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "StartTestNode".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - StartTestNodeData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          */
        StartTestNodeData(UnisonDatalog &parent, const DatalogBaseUserData*);
        virtual ~StartTestNodeData();


        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref SetLastFormatEvent
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        StartTestNodeData(const StartTestNodeData&) = delete; // Do not allow copies
        StartTestNodeData &operator=(const StartTestNodeData&) = delete; // Do not allow assignment
    };

    /** @brief The ParametricTestData class is called upon the ParametricTest event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  If SummaryOnly is false, outputs a test result per site with pass / fail status and description.\n
      * STDFV4: Outputs an STDFv4 PTR for each Active site of the test.
      */
    class ParametricTestData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "ParametricTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - ParametricTestData(parent, requiredData);
          * @param parent Parent datalog method instance.
          * @param requiredData Pointer to a valid DatalogParametric instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * If the SummaryOnly Attribute is set to false, the ParametricTestData constructor caches
          * data passed in the requiredData parameter which represents the information provided
          * to the DLOG.Value(), DLOG.ValueLS(), or DLOG.ArrayLS() for this test.
          *
          * See also @ref UTL_DLOG::Value \n
          * See also @ref UTL_DLOG::ValueLS \n
          * See also @ref UTL_DLOG::ArrayLS \n
          * See also @ref DatalogParametric
          */
        ParametricTestData(UnisonDatalog &parent, const DatalogParametric *requiredData);
        virtual ~ParametricTestData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);
        
        ParametricTestData(const ParametricTestData&) = delete; // Do not allow copies
        ParametricTestData &operator=(const ParametricTestData&) = delete; // Do not allow assignment
    protected:
        DatalogParametric PData;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * FormatASCII uses a set of static functions within the UnisonDatalog method and
          * a set of services supplied in the DatalogParametric class to iterate and format
          * the output. If the GetASCIIDatalogInColumns Attribute is true, each line will represent
          * the loaded sites with a single minimum and maximum limit value that comes from the
          * first valid site. If the GetASCIIDatalogInColumns Attributes is false, each line
          * will represent a single site of the active sites at the time of the test. This data
          * can represent a floating point number, an integer number, or an unsigned integer number.
          *
          * See also @ref DatalogParametric \n
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * FormatSTDFv4 uses a set of services supplied in the DatalogParametric class to iterate 
          * and format the output. This data can represent a floating point number, an integer number, 
          * or an unsigned integer number. An STDFv4 PTR will be output for each valid measurement
          * within the active sites at the time of the test.
          *
          * See also @ref DatalogParametric \n
          * See also @ref STDFV4_PTR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The ParametricTestDataArray class is called upon the ParametricTestArray event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  If SummaryOnly is false, outputs a test result per data index, per site with pass / fail status and description.\n
      * STDFV4: Outputs an STDFv4 MPR for each Active site of the test.
      */
    class ParametricTestDataArray : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "ParametricTestArray".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - ParametricTestDataArray(parent, requiredData);
          * @param parent Parent datalog method instance.
          * @param requiredData Pointer to a valid DatalogParametricArray instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * If the SummaryOnly Attribute is set to false, the ParametricTestDataArray constructor caches
          * data passed in the requiredData parameter which represents the information provided
          * to the DLOG.Value(), DLOG.ValueLS(), or DLOG.ArrayLS() for this test.
          *
          * See also @ref UTL_DLOG::Value \n
          * See also @ref UTL_DLOG::ValueLS \n
          * See also @ref UTL_DLOG::ArrayLS \n
          * See also @ref DatalogParametricArray
          */
        ParametricTestDataArray(UnisonDatalog &parent, const DatalogParametricArray *requiredData);
        virtual ~ParametricTestDataArray();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        ParametricTestDataArray(const ParametricTestDataArray&) = delete; // Do not allow copies
        ParametricTestDataArray &operator=(const ParametricTestDataArray&) = delete; // Do not allow assignment
    protected:
        DatalogParametricArray PData;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * FormatASCII uses a set of static functions within the UnisonDatalog method and
          * a set of services supplied in the DatalogParametricArray class to iterate and format
          * the output. If the GetASCIIDatalogInColumns Attribute is true, each line will represent
          * the loaded sites of a single index of the data  with a single minimum and maximum limit 
          * value that comes from the first valid site. If the GetASCIIDatalogInColumns Attributes 
          * is false, each line will represent a single site and single index of the data of the 
          * active sites at the time of the test. This data can represent a floating point number, 
          * an integer number, or an unsigned integer number.
          *
          * See also @ref DatalogParametricArray \n
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * If it is determined that the array of data represents the specified PinML (same
          * number of indexes) and that the limits are specified per Pin, the method will
          * output an array of PTR records per site, one per pin index (data index).
          *
          * See also @ref STDFV4_MPR \n
          * See also @ref STDFV4_PTR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The FunctionalTestData class is called upon the FunctionalTest event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  If SummaryOnly is false, outputs a line for each active site and each failing failing 
      * pattern cycle (if failing) up to the number of Functional failures setting in the datalog menu.
      * If pattern is passing, a single line will be output per active site.\n
      * STDFV4: Outputs an STDFv4 FTR for each active site and each failing pattern cycle (if failing) 
      * up to the number of Functional failures setting in the datalog menu. If pattern is passing, a
      * single FTR will be output per active site.
      */
    class FunctionalTestData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "FunctionalTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - FunctionalTestData(parent, requiredData);
          * @param parent Parent datalog method instance.
          * @param requiredData Pointer to a valid DatalogFunctional instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * If the SummaryOnly Attribute is set to false, the FunctionalTestData constructor caches 
          * data passed in the requiredData parameter which represents the information provided
          * to the DLOG.Functional() or DLOG.FunctionalLS() for this test. The constructor also
          * caches the number of Functional fails from the Datalog menu and the Pattern datalog
          * information from the DIGITAL driver.
          *
          * See also @ref UTL_DLOG::Functional \n
          * See also @ref UTL_DLOG::FunctionalLS \n
          * See also @ref UTL_DIGITAL::GetPatternInfo \n
          * See also @ref DigitalPatternInfoStruct \n
          * See also @ref UTL_DIGITAL::GetPatternPinInfo \n
          * See also @ref DigitalPatternPinStruct \n
          * See also @ref TestProgram::GetNumberOfFunctionalFails \n
          * See also @ref DatalogFunctional
          */
        FunctionalTestData(UnisonDatalog &parent, const DatalogFunctional *requiredData);
        virtual ~FunctionalTestData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        FunctionalTestData(const FunctionalTestData&) = delete; // Do not allow copies
        FunctionalTestData &operator=(const FunctionalTestData&) = delete; // Do not allow assignment
    protected:
        DatalogFunctional FData;            // data passed in from Functional BIF
        IntS MaxNumFails;               // requested maximum number of fails, user can cause extra collection
        DigitalPatternInfoStruct PatInfo;       // data collected from DIGITAL driver
        DigitalPatternPinStruct PatPinInfo;     // data collected from DIGITAL driver

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * If the test for a site passes, a single line ill be output. If the test for a site fails,
          * up to the number of functional fails specified in the Datalog menu of lines will be output 
          * for that site.\n
          * FormatASCII uses a set of static functions within the datalog method to format
          * the output data.\n If the EnableVerbose Attribute is true, a per pin header will
          * be added to the right of the header and per pin status characters will be added
          * to the right of each row, aligned to the appropriate Pin in the header.\n
          * If the EnhancedFunctionalChars Attribute is true, the per pin status characters
          * will be:\n
          * L = low compare fail.\n
          * H = high compare fail.\n
          * M = midband compare fail.\n
          * V = valid compare fail.\n
          * . = pass.\n
          * The fail characters can be changed using the enhanced_char_set datalog control in options.cfg\n
          * If the EnhancedFunctionalChars Attribute is false, a pin failure will show an F character and
          * a pass will show a period (dot) character.
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * If the test for a site passes, a single FTR record will be output. If the test for a site fails,
          * up to the number of functional fails specified in the Datalog menu of FTR records will be 
          * output for that site.\n
          * If the EnableVerbose Attribute is true, the optional pin status information will be added
          * to the FTR record, expanding its size and detail.
          *
          * See also @ref STDFV4_FTR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The ScanTestData class is called upon a FunctionalTest event when the active
      * PatternBurst is executing Scan patterns and when the EnableScan2007 Attribute is enabled
      * for this datalog method instance. This feature adds additional information over the
      * FunctionalTest information that is used to collect dense Scan failures. This information
      * is typically used for feedback to design and not for regular production.\n
      * For UnisonDatalog, this class provides:\n
      * ASCII:  If SummaryOnly is false, outputs a line for each active site and each failing Scan
      * chain bit cell (if failing) up to the number of Scan failures setting in the datalog menu.
      * If pattern is passing, a single line will be output per active site.\n
      * STDFV4: Outputs one to multiple STDFv4 STR for each active site. An STR is limited to the STDFv4
      * record size of 65536 bytes to which multiple STR records may be needed to store a dense number
      * of failures. Per site, each failing scan chain bit cell will be stored up to the number of Scan 
      * failures setting in the datalog menu. If pattern is passing, a single STR will be output per active 
      * site. A PSR record will also be output for each unique Scan PatternBurst execution recorded.
      */
    class ScanTestData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "ScanTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - ScanTestData(parent, requiredData);
          * @param parent Parent datalog method instance.
          * @param requiredData Pointer to a valid DatalogFunctional instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * If the SummaryOnly Attribute is set to false, the ScanTestData constructor caches 
          * data passed in the requiredData parameter which represents the information provided
          * to the DLOG.Functional() or DLOG.FunctionalLS() for this test. The constructor also
          * caches the number of Scan fails from the Datalog menu and the Scan datalog
          * information from the DIGITAL driver.
          *
          * See also @ref UTL_DLOG::Functional \n
          * See also @ref UTL_DLOG::FunctionalLS \n
          * See also @ref UTL_DIGITAL::GetScanInfo \n
          * See also @ref DigitalScanInfoStruct \n
          * See also @ref TestProgram::GetNumberOfScanFails \n
          * See also @ref DatalogFunctional
          */
        ScanTestData(UnisonDatalog &parent, const DatalogFunctional *requiredData);
        virtual ~ScanTestData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        ScanTestData(const ScanTestData&) = delete; // Do not allow copies
        ScanTestData &operator=(const ScanTestData&) = delete; // Do not allow assignment
    protected:
        bool Valid;
        DatalogFunctional FData;            // data passed in from Functional BIF
        IntS MaxNumFails;               // requested maximum number of fails, user can cause extra collection
        DigitalScanInfoStruct ScanInfo;         // data collected from DIGITAL driver
        
        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * FormatASCII will output a line per site, per bitcell,  per scan chain in the order of 
          * execution of the Scan PatternBurst up to the number of Scan failures specified in the 
          * datalog menu. Each line will contain the test number, the pass / fail status, the site
          * number, the cycle count of the burst, the Scan output pin (Scan Chain), the Scan
          * Pattern name, the Scan register number (Scan vector number), the Scan bitcell number,
          * and any Test Description specified.
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * FormatSTDFV4 will output one to multiple (continued) STR records in the Cycle mode
          * without flop configuration information. The DigitalScanInfoStruct provided by the 
          * DIGITAL driver supplies sufficient data for Pattern mode output and the STDFV4_STR
          * class support output of the Pattern mode.
          *
          *
          * See also @ref STDFV4_STR \n
          * See also @ref STDFV4_PSR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The TextData class is called upon the Text event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  If SummaryOnly is false, outputs the string specified in DLOG.Text() or
      * DLOG.DebugText().\n
      * STDFV4: Outputs an STDFv4 DTR for each string specified in DLOG.Text().
      */
    class TextData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "Text".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - StartOfTestData(parent, requiredData);
          * @param parent Parent datalog method instance.
          * @param requiredData Pointer to a valid DatalogText instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * If the SummaryOnly Attribute is set to false, the TextData constructor caches the 
          * data passed in the requiredData parameter which represents the information provided
          * to the DLOG.Text() or DLOG.DebugText().
          *
          * See also @ref UTL_DLOG::Text \n
          * See also @ref UTL_DLOG::DebugText \n
          * See also @ref DatalogText
          */
        TextData(UnisonDatalog &parent, const DatalogText *requiredData);
        virtual ~TextData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        TextData(const TextData&) = delete; // Do not allow copies
        TextData &operator=(const TextData&) = delete; // Do not allow assignment
    protected:
        DatalogText TData;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * FormatASCII will output the specified string in the DatalogText object and if
          * the data came from DLOG.DebugText, will prepend the string: "DEBUG TEXT: "
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * FormatSTDFV4 will output an STDFv4 DTR record if the specified string in the data
          * is valid and if the data did not come from DLOG.DebugText().
          *
          * See also @ref STDFV4_DTR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };

    /** @brief The GenericData class is called upon the Generic event. For UnisonDatalog,
      * this class provides:\n
      * ASCII:  If SummaryOnly is false, outputs a value for every value specified in
      * DLOG.Generic().\n
      * STDFV4: Outputs an STDFv4 GDR for the data specified in DLOG.Generic().
      */
    class GenericData : public UnisonDatalogData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "StartOfTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - StartOfTestData(parent, requiredData);
          * @param parent Parent datalog method instance.
          * @param requiredData Pointer to a valid DatalogGeneric instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The contructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.\n
          * If the SummaryOnly Attribute is set to false, the GenericData constructor caches the 
          * data passed in the requiredData parameter which represents the information provided
          * to the DLOG.Generic().
          *
          * See also @ref UTL_DLOG::Generic \n
          * See also @ref DatalogGeneric
          */
        GenericData(UnisonDatalog &parent, const DatalogGeneric *requiredData);
        virtual ~GenericData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.\n
          * For the UnisonDatalog design, this method will call the applicable ASCII or STDFV4
          * formatting method based off the specified format string.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.
          *
          * See also @ref FormatASCII \n
          * See also @ref FormatSTDFV4
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &output);

        GenericData(const GenericData&) = delete; // Do not allow copies
        GenericData &operator=(const GenericData&) = delete; // Do not allow assignment
    protected:
        DatalogGeneric GData;

        /** @par Synopsis
          * - FormatASCII(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the string based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * FormatASCII will walk the specifed data and output each valid data value. The data
          * can contain numbers, strings, enumeration values, DUT Pins, and bool values. The
          * data can be multisite values or single values of scalar, array, or ArrayOf 
          * configurations of any of these variable types as long as they are specified 
          * separately in an ArrayOfBasicVar.
          *
          * See also @ref Format \n
          * See also @ref FormatSTDFV4
          */
        virtual void FormatASCII (bool fail_only_mode, std::ostream &output);
        /** @par Synopsis
          * - FormatSTDFV4(fail_only_mode, output);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param output Output stream to send formatted information to.
          * @par Description
          * This method formats the STDFv4 based output for the datalog event class.\n
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonDatalog datalog method.\n
          * FormatSTDFV4 will walk the specifed data and output each valid data value. The data
          * can contain numbers, strings, enumeration values, DUT Pins, and bool values. The
          * data can be multisite values or single values of scalar, array, or ArrayOf 
          * configurations of any of these variable types as long as they are specified 
          * separately in an ArrayOfBasicVar.\n
          * All values specified must fit within a single STDFv4 GDR record which is limited
          * to 65536 bytes including overhead and padding. If the information does not fit,
          * an advisory will be output. If some of the site specific data does fit along with
          * the siteless data, that information will be output and an advisory will be output.
          *
          * See also @ref STDFV4_GDR \n
          * See also @ref Format \n
          * See also @ref FormatASCII
          */
        virtual void FormatSTDFV4(bool fail_only_mode, std::ostream &output);
    };
}   // namespace UTL_Datalog
/** @} */
