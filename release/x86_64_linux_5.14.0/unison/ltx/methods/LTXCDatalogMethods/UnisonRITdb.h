#pragma once
// *************************************************************************************
//  Module      : UnisonRITdb.h
//  Description : Unison standard RITdb database and stream support.
//
//  Copyright (C) Xcerra Corporation 2018.  All rights reserved.
// *************************************************************************************

#include <Unison.h>
#include <DatalogMethod.h>


        /** @file
          @brief Defines @ref UnisonRITdbAPIs "UnisonRITdb" Default RITdb database and stream Datalog Method */
          /** @defgroup UnisonRITdbAPIs UnisonRITdb Default Datalog Method
          @{
          @ingroup DatalogSystem
          @anchor UnisonRITdbDescription
          @par UnisonRITdb Description
          Unison currently supports the P008 revision of RITdb which includes the datalog specification. This capability is 
          integrated into the Unison runtime and datalog subsystem. To insure no issues with intermediate vendors the Unison 
          RITdb support conforms to the P008 specification and has no custom or Unison specific Entity structures or Attribute 
          members and does not implement any Event based notifications. The Unison RITdb subsystem provides a basic capability 
          which is to output RITdb information to a SQLite file or to an MQTT broker.
          @par
          The Unison datalog method feature is provided so customers can customize the datalog output to match their process. 
          Unison provides a default set of datalog Methods with parameters that can be used to manipulate their behavior. The 
          source code for the default methods is shipped with the Unison releases and stored in the customer directory (/ltx) 
          of the build under /unison/ltx/methods/LTXCDatalogMethods. The optimized library of the default methods is shipped 
          with the Unison release. 
          @par
          The RITdb feature is provided via a default Unison datalog method called UnisonRITdb. The UnisonRITdb datalog method 
          has two defined formatters: File and Stream. Each formatter outputs the same RITdb content to separate output 
          destinations.
          @par
          The UnisonRITdb datalog method is composed of an array of Data classes each with two sections:\n
              A data collector that executes at the time it is called.
              A data formatter that is called back by the Unison runtime system (with the collected data) at a later time.
          @par
          The end user can select one of two formatting modes, Immediate or Buffered. The Immediate mode will execute the 
          formatter as soon as possible and the Buffered format will do all the formatting after the End of Test event has 
          occurred, so it is running in parallel with robot index time.
          @par
          The UnisonRITdb method and Data classes are implemented within a C++ namespace called UTL_RITdb. This was done to 
          minimize the impact of customization and minimize namespace collision within the Unison datalog library. The UnisonRITdb 
          datalog method is implemented to allow inheritance of the datalog method along with each of its Data classes. Each Data 
          class is implemented with one to multiple virtual methods that can be inherited and modified with custom code. This 
          allows a customer to inherit the majority of the UnisonRITdb method and customize just a small portion to match their 
          process. For example the customer specific datalog method could add notification Events to the existing datalog by 
          inheriting the UnisonRITdb class and one of the Data classes, defining a local Format virtual method for that Data class, 
          calling the UnisonRITdb Format method and then processing the custom notification Event using the existing data.
          @par
          The UnisonRITdb datalog method uses a set of RITdb writer classes for output of the content to each of the destinations. 
          These classes form a licensed product called RITdb. Please contact your sales and support personell to allocate license 
          entitlement if the licenses are not available on your system. These writers greatly simplify the datalog method interface. 
          There is currently two writer objects available, one for File output called {@link RITDatabaseWriter} and one for Stream 
          output called {@link RITStreamWriter}. 
          @par
          Many of the RITdb Attribute members are optional and some of the data can be customer specific, or implemented with 
          data collected from the DUT. To facilitate easy update a new RITdb specific API is available that allows the test 
          program test code to add additional RITdb Attribute members and custom Entity structures with their Attribute members
          to the output. See @ref RITRowsWriteMethodDocumentation "RITRows" for more information:

          @par UnisonRITdb Data Scope
          The Unison datalog subsystem operates with a data scope of a Lot of devices. The size and content of a Lot is determined 
          by the start Lot event and end Lot event (and Summary event). When testing a substrate such as Wafer, the Lot can be a 
          single wafer or an array of wafers. The RITdb specification defines this scope as a window. The UnisonRITdb datalog method 
          follows the same scoping as the Unison datalog subsystem and provides a window of test data for each Lot which is 
          determined by the FileFrequency setting of each datalog slot.

          @par UnisonRITdb File Format
          As per the RITdb specification, the UnisonRITdb File format stores the RITdb content to a SQLite file with the extension 
          names of ".ritdb". This database file is composed of a single table that is defined in the RITdb Overview above. The location, 
          naming, and handling of the file is implemented using the existing Unison file interface of the datalog menus but this 
          information is not output to the Dataviewer, Printer, or Socket outputs. The UnisonRITdb datalog method will flush data 
          out to the SQLite file each touchdown after the End of Test event and flush data out to the SQLite file just before closing 
          the file. While the file is open for writing it will be named "<file name>.ritdb_open" and then renamed to the final name 
          upon close of the file.

          @par UnisonRITdb Stream Format
          In the RITdb specification there must be an MQTT broker for each Test Cell and can be a MQTT broker for each physical
          location (test floor). See the RITdb specification for more details. It is assumed that the tester within the Test Cell 
          will supply the MQTT broker for the Test Cell since datalog information typically originates in the tester.
          @par
          Unison supplies the Test Cell MQTT broker using Eclipse Paho Mosquitto broker: <https://mosquitto.org> which is installed 
          as part of the Unison installation package. As per the RITdb specification the data sent to the MQTT broker is compressed 
          using CBOR (Concise Binary Object Representation). As per the RITdb specification the data sent is published to a topic 
          which typically has multiple strings that can each be used to subscribe to the data.
          @par
          The current implementation of the Stream output of UnisonRITdb is to send all data for a Lot as a single overall topic.
          That information will be sent in multiple sections, one for each touchdown (program execution) and one additional section 
          when the Lot is closed.
          @par
          The topic is implemented as a string with forward slash ("/") delimited strings with the following content: 
              Domain/Channel/API/MsgID/Type/SourceID/Lot/LotType/Touchdown
          @starttable
            @startrow
              @header{ Field }
              @header{ Description }
            @endrow
            @startrow
              @cell{ Domain }
              @cell{ The CELL_ID field which is composed of the TesterName, TestFacility, and TestFloor Lot information 
                    separated by under bar ("_") }
            @endrow
            @startrow
              @cell{ Channel }
              @cell{ The tester name from the TesterName field of Lot information }
            @endrow
            @startrow
              @cell{ API }
              @cell{ The string "datalog" to represent the RITdb datalog specification }
            @endrow
            @startrow
              @cell{ MsgID }
              @cell{ The UUID assigned to the Lot for this datalog slot concatenated with a colon, underbar, and the  
                      touchdown number. For the final message the string "final" will be in the place of the touchdown number }
            @endrow
            @startrow
              @cell{ Type }
              @cell{ The string "window" representing a window of data }
            @endrow
            @startrow
              @cell{ SourceID }
              @cell{ The tester name from the TesterName field of Lot information concatenated with a colon, the string 
                    "dlog", and the datalog slot number that generated the stream information }
            @endrow
            @startrow
              @cell{ Lot }
              @cell{ The Lot identifier string }
            @endrow
            @startrow
              @cell{ LotType }
              @cell{ The type of Lot, either "PROD" or "QUAL" }
            @endrow
            @startrow
              @cell{ Touchdown }
              @cell{ The touchdown index or the string "final" identifying the last subsection of the data window }
            @endrow
          @endtable
          @par
          The UnisonRITdb Stream format is not output to the Dataviewer, File, Printer, or Socket outputs of the Datalog Setup menu. 
          Once selected, it will automatically output to the Test Cell MQTT broker running on the tester CPU. It should be noted 
          that the Stream output of the datalog information has the least overhead of any datalog output stream due to the technology 
          used in this form of communication.

          @anchor UnisonRITdbAttributes
          @par UnisonRITdb Datalog Method Attributes
          The existing Unison datalog subsystem provides input parameters to the datalog method called "Attributes". This should not 
          be confused with the RITdb Attribute member design. The supported datalog Attributes for UnisonRITdb are:
          @starttable
            @startrow
              @header{ Attribute }
              @header{ Description }
            @endrow
            @startrow
              @cell{ AppendPinName }
              @cell{ This attribute when enabled will add the name of the DUT pin specified at the end of the RESULT_TEXT member of the RESULT_INFO Entity }
            @endrow
            @startrow
              @cell{ UnitAutoscaling }
              @cell{ This attribute when enabled will scale the data to match the values in the R member of the PART_RESULT_EVENT Entity }
            @endrow
            @startrow
              @cell{ EnableScan2007 }
              @cell{ This attribute when enabled will output Scan results in addition to Functional results on failing Scan pattern executions. 
                    The limit for the number of Scan failures output per site is defined by the ScanFails parameter on the Unison Datalog menu }
            @endrow
          @endtable

          @anchor RITDatalogEntityUsage
          @par UnisonRITdb Supported Entity Structures
          A feature of the RITdb Writer classes is a fast service for creating and looking up unique EntityID numbers from names and 
          up to two optional numbers. See the GetEntityID method of the {@link RITWriterBase} class. The optional numbers are used to 
          identify Entity structure instances based on Test numbers, sites, data indexes, and DUT pin indexes.
          @par
          In the table below the names are shown in the Entity Name identifier, and any optional numbers are identified by the testNumber 
          and index fields. The UnisonRITdb datalog method is implemented using the following table for Entity creation and lookup. This 
          same information is used by the classes in the {@link RITRows} class to lookup Entity structure instances. In the case of the 
          instances per DUT, the optional field is the site number of the current touchdown.
          @starttable
            @startrow
              @header{ Entity Name }
              @header{ testNumber field }
              @header{ index field }
              @header{ Notes }
            @endrow
            @startrow
              @cell{ RUN_INFO }
              @cell{ }
              @cell{ }
              @cell{ One instance per Lot. }
            @endrow
            @startrow
              @cell{ PROGRAM_CELL_CONFIGURATION }
              @cell{ }
              @cell{ }
              @cell{ One instance per Lot. }
            @endrow
            @startrow
              @cell{ FILE_INFO }
              @cell{ }
              @cell{ }
              @cell{ One instance per Lot. }
            @endrow
            @startrow
              @cell{ PART_INFO }
              @cell{ }
              @cell{ }
              @cell{ One instance per Lot. }
            @endrow
            @startrow
              @cell{ RESULT_LIMIT_SET }
              @cell{ }
              @cell{ }
              @cell{ One instance per Lot. }
            @endrow
            @startrow
              @cell{ MFG_PROCESS_INFO }
              @cell{ }
              @cell{ }
              @cell{ One instance per Lot. }
            @endrow
            @startrow
              @cell{ CELL_INVENTORY }
              @cell{ }
              @cell{ }
              @cell{ Multiple instances per Lot: }
            @endrow
            @startrow
              @cell{ a) TESTER_CELL_INVENTORY }
              @cell{ }
              @cell{ }
              @cell{ Instance for CELL_INVENTORY TESTER class. }
            @endrow
            @startrow
              @cell{ b) HANLDER }
              @cell{ }
              @cell{ }
              @cell{ Instance for CELL_INVENTORY HANDLER class. }
            @endrow
            @startrow
              @cell{ c) LOADBOARD }
              @cell{ }
              @cell{ }
              @cell{ Instance for CELL_INVENTORY LOADBOARD class. }
            @endrow
            @startrow
              @cell{ d) DIB }
              @cell{ }
              @cell{ }
              @cell{ Instance for CELL_INVENTORY DIB class. }
            @endrow
            @startrow
              @cell{ e) CABLE }
              @cell{ }
              @cell{ }
              @cell{ Instance for CELL_INVENTORY CABLE class. }
            @endrow
            @startrow
              @cell{ f) LASER }
              @cell{ }
              @cell{ }
              @cell{ Instance for CELL_INVENTORY LASER class. }
            @endrow
            @startrow
              @cell{ g) SOCKET }
              @cell{ }
              @cell{ }
              @cell{ Instance for CELL_INVENTORY SOCKET class. }
            @endrow
            @startrow
              @cell{ RESULT_LIMIT_SET }
              @cell{ }
              @cell{ }
              @cell{ One instance per Lot. }
            @endrow
            @startrow
              @cell{ PIN_RESULT_COND_INFO }
              @cell{ }
              @cell{ }
              @cell{ RESULT_COND_INFO for DUT Pins, one instance per Lot. }
            @endrow
            @startrow
              @cell{ SITE_INFO }
              @cell{ Site number }
              @cell{ }
              @cell{ One instance per site per Lot. }
            @endrow
            @startrow
              @cell{ PIN_CLASS }
              @cell{ -1 }
              @cell{ }
              @cell{ One instance per PinType object per Lot. }
            @endrow
            @startrow
              @cell{ PIN_INFO }
              @cell{ Site number }
              @cell{ }
              @cell{ One instance per DUT Pin per site per Lot. }
            @endrow
            @startrow
              @cell{ PIN_GROUP }
              @cell{ -1 }
              @cell{ }
              @cell{ One instance per DUT Pin per Lot. }
            @endrow
            @startrow
              @cell{ PIN_GROUP }
              @cell{ }
              @cell{ }
              @cell{ One instance per PinGroup per Lot. }
            @endrow
            @startrow
              @cell{ SUBSTRATE_INFO }
              @cell{ }
              @cell{ }
              @cell{ One instance per unique substrate. }
            @endrow
            @startrow
              @cell{ SUBSTRATE_EVENT }
              @cell{ }
              @cell{ }
              @cell{ One instance per substrate instance (Wafer, Strip). }
            @endrow
            @startrow
              @cell{ PART_RESULT_EVENT }
              @cell{ Site number}
              @cell{ }
              @cell{ One instance per selected site, per touchdown. }
            @endrow
            @startrow
              @cell{ PART_INSTANCE_IN }
              @cell{ Site number}
              @cell{ }
              @cell{ One instance per selected site, per touchdown. }
            @endrow
            @startrow
              @cell{ RESULT_INFO }
              @cell{ Test number }
              @cell{ }
              @cell{ One instance per test number for ParametricTest and FunctionalTest. }
            @endrow
            @startrow
              @cell{ RESULT_INFO }
              @cell{ Test number }
              @cell{ Array index }
              @cell{ One instance per test number and index for ParametricTestArray. Overall result index = -1. }
            @endrow
            @startrow
              @cell{ RESULT_INFO }
              @cell{ Test number }
              @cell{ Array index }
              @cell{ One instance per test number and PatternSetup pin index for ScanTest. }
            @endrow
            @startrow
              @cell{ PART_INSTANCE_OUT }
              @cell{ Site number }
              @cell{ }
              @cell{ One instance per selected site per touchdown. }
            @endrow
            @startrow
              @cell{ BIN }
              @cell{ }
              @cell{ }
              @cell{ One instance per Bin result. }
            @endrow
          @endtable
          @par
          The UnisonRITdb datalog method is implemented using the overall datalog Method to define the external configuration and to 
          store data shared by all instances of the method sub-class structures that are derived from a method specific base sub-class 
          called UnisonRITdbData which is derived from DatalogData. UnisonRITdbData supplies shared services for the sub-classes 
          and provides access to the shared storage in the UnisonRITdb parent class.

          @par Source Code Supplied
          The source code for UnisonRITdb is supplied in the operating system, in the directory 
          $LTXHOME/unison/ltx/methods/LTXCDatalogMethods<br>
          This code can be used as a starting point for datalog customizations, if needed.

          See also @ref RITdbIntro \n
          See also @ref TEMSIntro \n
          See also @ref TCIdentityIntro

          @} */

/** @defgroup UTL_RITdb UTL_RITdb
  @cond INTERNAL
  The following is the main UnisonRITdb class declaration. The class is composed of:
      - A set of DatalogAttributes that compose the optional parameters for the datalogger.
      - A set of events and datalog entries to respond to.
      - A data collection class per event and entry.
      - A data formatting class per event that is used for both File and Stream
  @endcond
 */
namespace UTL_RITdb {
    class UnisonRITdbData;                    // forward reference

    /** @brief UnisonRITdb Datalog method
      * The UnisonRITdb datalog method provides the RITdb (Rich Interactive Test Database) datalog feature for Unison.\n\n
      * See @ref UnisonRITdbAPIs "Unison RITdb Overview" for more information on RITdb.\n\n
      * UnisonRITdb is implemented as a datalog method with an array of event handlers which collect data and format 
      * the output data. Each event handler is derived from a base class called UnisonRITdbData which connects the 
      * UnisonRITdb instance to the event handlers.\n\n
      * See UnisonRITdbData for additional details on the implementation.
      */
    class UnisonRITdb : public DatalogMethod {

    public:
        UnisonRITdb();
        virtual ~UnisonRITdb();
    
        /**
          * @par Synopsis
          * - type = GetOutputType(format);
          *
          * @param format A string indicated the datalog method format selected by user.
          * @return OutputType enumerated value.
          *
          * @par Description
          * Each datalog method supplies this field to the base DatalogMethod class for the specified 
          * format string. For the UnisonRITdb datalog method, the format selections are:\n
          *     format = "File"   - Will return RIT_DATABASE\n
          *     format = "Stream" - Will return RIT_STREAM
          */
        virtual OutputType GetOutputType(const char * format) const;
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
          *     format = "FILE"  - FILE_DEST\n
          *     format = "STDFV4" - INTERNAL_DEST
          */
        virtual DestinationTypes GetValidDestinations(const char *format) const;
    
        UnisonRITdb(const UnisonRITdb &) = delete;             // disable copy
        UnisonRITdb &operator=(const UnisonRITdb &) = delete;  // disable copy
    
    private:
        bool SummaryNeeded;                                           // set to true when data is made available
        DatalogAttribute AppendPinName;                               // Append pin name for parametric results
        DatalogAttribute EnableScan2007;                              // Enabled STDF V4 2007.1 Scan support
        DatalogAttribute UnitAutoscaling;                             // Autoscale units to engineering multipliers
        time_t FinishTime;                                            // Time of last execution
        int64_t MinSerialNumber;                                      // Minimum Serial number for Lot
        int64_t MaxSerialNumber;                                      // Maximum Serial number for Lot
        int64_t TouchdownNumber;                                      // Program execution count within Lot
        int64_t SubstrateNumber;                                          // Identifies wafer number within Lot
        int64_t ResultOrderNum;                                       // Identifies PART_RESULT_EVENT number within Lot
        int64_t CommentIndexNum;                                      // Running Index number of RUN_INFO COMMENT field
        std::vector<int64_t> NumTestsExecuted;                        // Counter per site of test executions
        std::map<std::string, std::vector<int64_t> > CachedEID;       // Cache of arrays of Entity IDs such as "SITE", "PINS"
        std::map<std::string, std::string> StringCache;               // Cache of strings for sharing between events
        std::map<std::string, std::pair<bool, int> > BinInfoCache;    // Need to cache additional bin info for EndOfTest
        time_t ProgramLoadTime;                                       // Time program was loaded
        std::string ProgramLoadUUID;                                  // UUID for program load time
        std::map<DatalogLimitPair, std::set<int64_t> > LimitInfo;     // Limit Values to set of RESULT_INFO EIDs
        std::map<int, int64_t> PinGroupEIDs;                          // PinGroup identifier to PIN_GROUP EIDs
        std::map<int, std::map<int, int64_t> > PinInfoEIDs;           // PIN_INFO EIDs for every loaded site
    
        friend class UnisonRITdbData;
    };

    /** @brief Base sub-class for UnisonRITdb Datalog method
      * @details The UnisonRITdbData class is the base class used by the array of event classes that
      * implement the details for the UnisonRITdb datalog method. This class implements common 
      * services for the event classes and provides an interface to the UnisonRITdb class instance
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
      * instance and PinML instance is cached by the collector.
      *
      * For UnisonRITdb the event sub-classes, the collection is done as part of the constructor
      * of the event sub-class and to formatter is called back from the Unison datalog engine
      * via the Format virtual method. A virtual method for formatting each Entity is typically
      * provided to support custom exceptions. In a few cases, multiple Entity instances are
      * generated by a single virtual method because the data is tightly related.
      */
    class UnisonRITdbData : public DatalogData {
    public:
        UnisonRITdbData(DatalogMethod::SystemEvents event, UnisonRITdb &parent);
        virtual ~UnisonRITdbData() = 0;

        // public methods for reading the members
        /** @par Synopsis
          * - bool = GetAppendPinName();
          * @return Returns false if the AppendPinName Attribute is Disabled, true if Enabled.
          * @par Description
          * This method provides the array of event classes the current state of the AppendPinName
          * Attribute from the parent UnisonRITdb instance.
          *
          * @code
            if (GetAppendName()) {
            }
          * @endcode
          * See also @ref UnisonRITdbAttributes "UnisonRITdb Attributes"
          */ 
        bool GetAppendPinName() const;  /// Returns the state of the AppendPinName Attribute.
        /** @par Synopsis
          * - bool = GetUnitAutoscaling();
          * @return Returns false if the UnitAutoscaling Attribute is Disabled, true if Enabled.
          * @par Description
          * This method provides the array of event classes the current state of the UnitAutoscaling
          * Attribute from the parent UnisonRITdb instance.
          *
          * @code
            if (GetUnitAutoscaling()) {
            }
          * @endcode
          * See also @ref UnisonRITdbAttributes "UnisonRITdb Attributes"
          */ 
        bool GetUnitAutoscaling() const; /// Returns the state of the UnitAutoscaling Attribute.
        /** @par Synopsis
          * - bool = GetScanEnable();
          * @return Returns false if the EnableScan2007 Attribute is Disabled, true if Enabled.
          * @par Description
          * This method provides the array of event classes the current state of the EnableScan2007
          * Attribute from the parent UnisonRITdb instance.
          *
          * @code
            if (GetScanEnable()) {
            }
          * @endcode
          * See also @ref UnisonRITdbAttributes "UnisonRITdb Attributes"
          */ 
        bool GetScanEnable() const; // Returns the state of the EnableScan2007 Attribute.
        /** @par Synopsis
          * - ReportSerialNumber(serial_num);
          * @param serial_num Integer serial number.
          * @par Description
          * This method is used to report the current set of serial numbers per touchdown in order to
          * capture the minimum and maximum serial numbers needed to resolve the RITdb specification.
          *
          * @code
            const Sites &dlog_sites = GetDlogSites();
            for (SiteIter s1 = dlog_sites.Begin(); !s1.End(); ++s1)
                ReportSerialNumber(EOT.SerialNumbers[*s1]);
          * @endcode
          * See also @ref GetMinSerialNumber \n
          * See also @ref GetMaxSerialNumber
          */ 
        void ReportSerialNumber(int serial_num) const; // Reports the current serial number in order to capture the min and max serial number
        /** @par Synopsis
          * - min_serial_number = GetMinSerialNumber();
          * @return Minimum serial number for the Lot.
          * @par Description
          * This method will return the minimum serial number for the current Lot so far.
          *
          * @code
            writer.Write(eid, 0, "MIN_PART", GetMinSerialNumber());
          * @endcode
          * See also @ref ReportSerialNumber \n
          * See also @ref GetMaxSerialNumber
          */ 
        int GetMinSerialNumber() const; // Returns the minimum serial number for the Lot
        /** @par Synopsis
          * - max_serial_number = GetMaxSerialNumber();
          * @return Maximum serial number for the Lot.
          * @par Description
          * This method will return the maximum serial number for the current Lot so far.
          *
          * @code
            writer.Write(eid, 0, "MAX_PART", GetMaxSerialNumber());
          * @endcode
          * See also @ref ReportSerialNumber \n
          * See also @ref GetMinSerialNumber
          */ 
        int GetMaxSerialNumber() const; // Returns the maximum serial number for the Lot
        /** @par Synopsis
          * - IncNumTestsExecuted();
          * @par Description
          * This method will increment the number of tests executed from start of test variable
          * for the Active sites at time of collection. This is used to track the test index.
          *
          * @code
            IncNumTestsExecuted()
          * @endcode
          * See also @ref GetNumTestsExecuted
          */ 
        void IncNumTestsExecuted() const; // Increments the number of number of tests executed variable for active sites at collector time
        /** @par Synopsis
          * - test_index = GetNumTestsExecuted(site);
          * @param site Site number.
          * @par Description
          * This method will return the number of tests execute since start of test for the
          * specifid site number.
          *
          * @code
            writer.Write(eid, 0, "RESULT_ORDER", GetNumTestsExecuted(*s1));
          * @endcode
          * See also @ref IncNumTestsExecuted
          */ 
        int64_t GetNumTestsExecuted(SITE site) const; // Returns the number of tests executed for the specified site
        /** @par Synopsis
          * - ReportStartOfTest(sites_selected);
          * @param sites_selected Sites variable of Selected sites at time of collector.
          * @par Description
          * This method will report the StartOfTest event and the associated Selected sites to
          * the datalog method. This information is used to manage the touchdown number for the
          * Lot and to reset NumTestExecuted for each touchdown.
          *
          * @code
            ReportStartOfTest(SitesSelected);
          * @endcode
          * See also @ref GetTouchdownNumber \n
          * See also @ref GetNumTestsExecuted
          */ 
        void ReportStartOfTest(const Sites &sites_selected) const; // Reports the StartOfTest event and the Selected sites
        /** @par Synopsis
          * - touchdown_num = GetTouchdownNumber();
          * @return int64_t representing the touchdown index into the Lot.
          * @par Description
          * This method will return the current touchdown number into Lot. Each touchdown represents an
          * execution of the test program.
          *
          * @code
            writer.Write(eid, 0, "PART_RESULT_EVENT_GROUP", GetTouchdownNumber());
          * @endcode
          * See also @ref ReportStartOfTest
          */ 
        int64_t GetTouchdownNumber() const; // Returns the number of touchdowns for the current Lot
        /** @par Synopsis
          * - ReportStartOfWafer();
          * @par Description
          * This method will report the StartOfWafer event to the datalog method. This information is used to manage
          * the SubstrateNumber variable which is the index into a carrier of Wafers or Strips.
          *
          * @code
            ReportStartOfWafer();
          * @endcode
          * See also @ref GetSubstrateNumber
          */ 
        void ReportStartOfWafer() const; // Reports the StartOfWafer event
        /** @par Synopsis
          * - substrate_index = GetSubstrateNumber();
          * @return Integer representing the substrate index into the Lot starting at one.
          * @par Description
          * This method will return the current substrate number into Lot.
          *
          * @code
            writer.Write(eid, 0, "SUBSTRATE_NUMBER", GetSubstrateNumber());
          * @endcode
          * See also @ref ReportStartOfWafer
          */ 
        int GetSubstrateNumber() const; // Returns the index number in the carrier for the current Wafer
        /** @par Synopsis
          * - part_result_index = GetNextPartResultNumber();
          * @return Integer representing the index of part results into the Lot. 
          * @par Description
          * This method increments and returns the index of part results into the Lot. This will represent the
          * number of DUTs executed in the Lot.
          *
          * @code
            writer.Write(eid, 0, "PART_RESULT_EVENT_ORDER", GetNextPartResultNumber());
          * @endcode
          */ 
        int GetNextPartResultNumber() const;
        /** @par Synopsis
          * - comment_index = GetNextCommentIndex();
          * @return Integer representing the comment index.
          * @par Description
          * This method increments and returns the index into the comment index of the RUN_INFO COMMENT Attribute.
          *
          * @code
            writer.Write(eid, GetNextCommentIndex(), "COMMENT", LotInfo["UserText"]);
          * @endcode
          */ 
        int64_t GetNextCommentIndex() const;
        /** @par Synopsis
          * - ResetLotData(sites_loaded);
          * @param sites_loaded Sites parameter representing LoadedSites.
          * @par Description
          * This method will reset all data cached in the UnisonRITdb instance that represents
          * the Lot information. It will also initialize and size variables that are per site to
          * match the loaded sites. This method is typically called at the beggining of the
          * StartOfLot event.
          *
          * @code
            ResetLotData(SitesLoaded);
          * @endcode
          */ 
        void ResetLotData(const Sites &sites_loaded) const;
        /** @par Synopsis
          * - SetCachedEIDSize(name, array_size);
          * @param name String representing the cached information.
          * @param array_size Number of elements being cached.
          * @par Description
          * A feature of the UnisonRITdb datalog method is a cache of EntityID numbers 
          * that are looked up by name. This feature is used to cache allocated EntityID
          * numbers in a manner that they can be looked up by index such as site number.
          *
          * This method will set the size of a cached set of EntityID numbers for the
          * specified name to the specified size.
          *
          * @code
            SetCachedEIDSize("PART_RESULT_EVENT", SitesLoaded.GetLargestSite() + 1);
          * @endcode
          * See also @ref GetCachedEIDSize \n
          * See also @ref SetCachedEID \n
          * See also @ref GetCachedEID
          */ 
        void SetCachedEIDSize(const char *name, int array_size) const;
        /** @par Synopsis
          * - cache_size = GetCachedEIDSize(name);
          * @param name String representing the cached information.
          * @return Integer representing the size of the array
          * @par Description
          * A feature of the UnisonRITdb datalog method is a cache of EntityID numbers 
          * that are looked up by name. This feature is used to cache allocated EntityID
          * numbers in a manner that they can be looked up by index such as site number.
          *
          * This method will return the array size of a previously resized cache of EntityID
          * numbers specified by the name parameter.
          *
          * @code
            int size = GetCachedEIDSize("PART_RESULT_EVENT");
            for (int si = 0; si < size; ++si) {
                int64_t part_result_event_eid = GetCachedEID("PART_RESULT_EVENT", si);
                 if (part_result_event_eid > 0) {
                     SITE site = (SITE)si;
                 }
            }
          * @endcode
          * See also @ref SetCachedEIDSize \n
          * See also @ref SetCachedEID \n
          * See also @ref GetCachedEID
          */ 
        int GetCachedEIDSize(const char *name) const;
        /** @par Synopsis
          * - SetCachedEID(name, loc, eid);
          * @param name String representing the cached information.
          * @param loc Index into the array.
          * @param eid EntityID to cache at this location.
          * @par Description
          * A feature of the UnisonRITdb datalog method is a cache of EntityID numbers 
          * that are looked up by name. This feature is used to cache allocated EntityID
          * numbers in a manner that they can be looked up by index such as site number.
          *
          * This method will update the EntityID cache for the specified location of the 
          * specified name to the specified EntityID number.
          *
          * @code
            SetCachedEID("PART_RESULT_EVENT", site, eid);
          * @endcode
          * See also @ref SetCachedEIDSize \n
          * See also @ref GetCachedEIDSize \n
          * See also @ref GetCachedEID
          */ 
        void SetCachedEID(const char *name, int loc, int64_t eid) const;
        /** @par Synopsis
          * - eid = GetCachedEID(name, loc);
          * @param name String representing the cached information.
          * @param loc Index into the array.
          * @return int64_t variable representing an EntityID
          * @par Description
          * A feature of the UnisonRITdb datalog method is a cache of EntityID numbers 
          * that are looked up by name. This feature is used to cache allocated EntityID
          * numbers in a manner that they can be looked up by index such as site number.
          *
          * This method will return a previously cached EntityID representing the specified
          * location for the specified name.
          *
          * @code
            int size = GetCachedEIDSize("PART_RESULT_EVENT");
            for (int si = 0; si < size; ++si) {
                int64_t part_result_event_eid = GetCachedEID("PART_RESULT_EVENT", si);
                if (part_result_event_eid > 0) {
                    SITE site = (SITE)si;
                }
            }
          * @endcode
          * See also @ref GetCachedEIDSize \n
          * See also @ref SetCachedEID \n
          * See also @ref SetCachedEIDSize
          */ 
        int64_t GetCachedEID(const char *name, int loc) const;
        /** @par Synopsis
          * - SetCachedString(name, value);
	  * @param name String representing the cached information.
          * @param value Cached string value.
          * @par Description
          * A feature of the UnisonRITdb datalog method is a cache of strings
          * that are looked up by name. This feature is used to cache strings
          * that are shared between the event sub-classes.
          *
          * This method will cache a string value based on a specified name.
          *
          * @code
            SetCachedString("RUN_UUID", run_uuid.c_str());
          * @endcode
          * See also @ref GetCachedString
          */ 
        void SetCachedString(const char *name, const char *value) const;
        /** @par Synopsis
          * - string = GetCachedString(name);
	  * @param name String representing the cached information.
          * @return std::string previously cached for name
          * @par Description
          * A feature of the UnisonRITdb datalog method is a cache of strings
          * that are looked up by name. This feature is used to cache strings
          * that are shared between the event sub-classes.
          *
          * This method will return a previously cached string value based on a specified name.
          *
          * @code
            writer.Write(eid, 0, "RUN_UUID", GetCachedString("RUN_UUID"));
          * @endcode
          * See also @ref SetCachedString
          */ 
        const std::string & GetCachedString(const char *name) const;
        /** @par Synopsis
          * - bool = LimitNeedsWritten(limits, eid);
	  * @param limits DatalogLimitPair representing the test limits.
          * @param eid EntityID context for the limits.
          * @return Will return true if the limit needs to be updated, false if not.
          * @par Description
          * This method will return true if the specified DatalogLimitPair has not been
          * previously written representing the specified EntityID. This is used
          * to detect if limits for RESULT_INFO instances are have changed from
          * previous values or have not been added to the Lot as of yet.
          *
          * @code
            if (LimitNeedsWritten(limits, res_info_eid)) {
                int64_t result_limit_eid = writer.GetEntityID("RESULT_LIMIT_SET");
                writer.Write(result_limit_eid, res_info_eid, "UL", hi_limit);
                writer.Write(result_limit_eid, res_info_eid, "LL", lo_limit);
            } 
          * @endcode
          */ 
        bool LimitNeedsWritten(const DatalogLimitPair &limits, int64_t eid) const;
        /** @par Synopsis
          * - UpdateProgramLoadTime(row_time, writer);
	  * @param raw_time time_t variable for program load time.
          * @param writer RITWriterBase for UnisonRITdb instance.
          * @par Description
          * This method will cache the program load time returned from Unison and
          * generate a UUID representing that program load.
          *
          * @code
            UpdateProgramLoadTime(GetRawTime(ProgLoadTime), writer);
          * @endcode
          * See also @ref GetProgramLoadTime \n
          * See also @ref GetProgramLoadUUID
          */
        void UpdateProgramLoadTime(time_t raw_time, RITWriterBase &writer) const;
        /** @par Synopsis
          * - time_t = GetProgramLoadTime();
          * @return Will return time_t variable representing the program load time.
          * @par Description
          * This method will return the program load time that was computed using the
          * UpdateProgramLoadTime method. 
          *
          * @code
            time_t prog_load_time = GetProgramLoadTime(); 
          * @endcode
          * See also @ref UpdateProgramLoadTime \n
          * See also @ref GetProgramLoadUUID
          */ 
        time_t GetProgramLoadTime() const;
        /** @par Synopsis
          * - std::string = GetProgramLoadUUID();
          * @return Will return a string formated UUID representing the program load
          * time. This UUID is computed using the UpdateProgramLoadTime method.
          * @par Description
          * This method will return the program load time that was computed using the
          * UpdateProgramLoadTime method. 
          *
          * @code
            writer.Write(eid, 0, "RUN_GROUP_UUID", GetProgramLoadUUID());
          * @endcode
          * See also @ref UpdateProgramLoadTime \n
          * See also @ref GetProgramLoadTime
          */ 
        std::string GetProgramLoadUUID() const;
        /** @par Synopsis
          * - CacheBinInfo(bin_names);
	  * @param bin_names Names per site of End of Test Bin results.
          * @par Description
          * This method will cache pass / fail status and assigned max count value
          * for each unique Bin result. These values are used later for output of the
          * Bin Entity instances. This method is called at any valid End Of Test event
          * or Program Reset event.
          *
          * @code
            CacheBinInfo(EOT.BinNames);
          * @endcode
          * See also @ref StuffCachedBinInfo
          */
        void CacheBinInfo(const StringM &bin_names) const;
        /** @par Synopsis
          * - bool = StuffCachedBinInfo(bin_name, pf, max_count);
	  * @param bin_name StringS representing Bin object name.
	  * @param pf bool variable to be stuffed with the cached pass / fail status of Bin. 
	  * @param max_count int variable to be stuffed with the max count of Bin.
          * @return Will return true if specified bin_name information was found, false if not.
          * @par Description
          * This method will return the Bin pass / fail status and max count of specified bin_name
          * parameter if it was previously cached using the CachedBinInfo method. If not, the result
          * will be false.
          *
          * @code
            if (StuffCachedBinInfo(EOT.BinNames[site], pf, max_count)) {
                writer.Write(hbin_eid, 0, "BIN_PF", pf ? "PASS" : "FAIL");
                writer.Write(hbin_eid, 0, "MAX_COUNT", max_count);
            }
          * @endcode
          * See also @ref CacheBinInfo
          */ 
        bool StuffCachedBinInfo(const StringS &bin_name, bool &pf, int &max_count) const;
        /** @par Synopsis
          * - bool = GetSummaryNeeded();
          * @return Will return true if any events have been formatted since the Lot was started.
          * @par Description
          * This method will return indicating that the Lot contains formatted information and thus
          * needs to be properly closed. This is used to determine the start of Lot properly occured.
          *
          * @code
             if (GetSummaryNeeded() == false)
                 ResetLotData(SitesLoaded);
          * @endcode
          * See also @ref SetSummaryNeeded
          */ 
        bool GetSummaryNeeded() const;
        /** @par Synopsis
          * - StringS = GetTestBlockName();
          * @return Will return a formatted string representing TestGroup name and Test Block name.
          * @par Description
          * This method will return a formatted string representing the TestGroup and Test Block that
          * was active when the event was executed. If the even was called outside of a TestGroup context,
          * the returned string will be empty. The returned string will be formatted with the TestGroup name
          * separated from the Test Block name with an underbar character.
          *
          * @code
            StringS group_name = GetTestBlockName();
          * @endcode
          */ 
        const StringS GetTestBlockName() const;
        /** @par Synopsis
          * - int = GetDatalogSlot();
          * @return Will return integer representing datalog slot number.
          * @par Description
          * This method will return the datalog slot number for the parent
          * datalog method. This is typically a number between 0 and 9 and is
          * the column index on for the Datalog setups on the Datalog menu.
          *
          * @code
            std::string source_id = tester_name + ":dlog" + std::to_string(GetDatalogSlot());
          * @endcode
          */ 
        const int GetDatalogSlot() const;
        /** @par Synopsis
          * - AddPinInfoEIDs(pin_id, eids);
	  * @param pin_id Integer DUT Pin identifier
          * @param eids Array of int64_t EntityID numbers, one per site
          * @par Description
          * This method will cache and associate an array of EntityID numbers
          * to a specified DUT Pin identifer. This is used for caching the
          * per site PIN_INFO Entity instances to the DUT Pin that they belong
          * to. The cache is later used to compose PIN_GROUP Entity instances.
          *
          * @code
            for (pi = 0; pi < num_pins; ++pi) {
                int pin_id = DLPinCache.GetPinIdentifier(pi);
                if (pin_id >= 0) {
                    StringS pin_name = DLPinCache.GetPinName(pin_id);
                    if (pin_name.Length() > 0) {
                        RITWriterBase::EntityID pg_eid = writer.GetEntityID((const char *)pin_name, -1);
                        if (pg_eid.IsNew()) {
                            StringS ppid = DLPinCache.GetPinPPId(pin_id);
                            StringS pt_name = DLPinCache.GetPinPinType(pin_id);
                            std::map<int, int64_t> pin_eids;
                            int64_t pt_eid = pt_name.Length() > 0 ? writer.GetEntityID((const char *)pt_name, -1) : 0;
                            for (SiteIter s1 = SitesLoaded.Begin(); !s1.End(); ++s1) {
                                StringS ch_name = DLPinCache.GetPinChannelName(pin_id, *s1);
                                if (ch_name.Length()) {
                                    int site = *s1;
                                    int64_t eid = writer.GetEntityID((const char *)pin_name, site);
                                    pin_eids[site] = eid;
                                    writer.Write(eid, 0, "ENTITY_TYPE", "PIN_INFO");
                                    writer.Write(eid, 0, "PIN_ID", pin_name);
                                    writer.Write(eid, 0, "LOGICAL_NAME", ppid);
                                    writer.Write(eid, 0, "CHANNEL_NAME", DLPinCache.GetPinChannelName(pin_id, *s1));
                                    if (pt_eid > 0)
                                        writer.Write(eid, 0, "PIN_CLASS_EID", pt_eid);
                                    writer.Write(eid, 0, "SITE_INFO_EID", writer.GetEntityID("SITE_INFO", site));
                                }
                            }
                            AddPinInfoEIDs(pin_id, pin_eids);
                            writer.Write(pg_eid, 0, "ENTITY_TYPE", "PIN_GROUP");
                            writer.Write(pg_eid, 0, "GROUP_ID", pin_name);
                            writer.Write(pg_eid, 0, "GROUP_NAME", pin_name);
                            writer.Write(pg_eid, 0, "PIN_TYPE", pt_name);
                            int index = 1;
                            for (auto it3 = pin_eids.begin(); it3 != pin_eids.end(); ++it3)
                                writer.Write(pg_eid, index++, "PIN_INFO_EID", it3 -> second);
                        }
                    }
                }
            }
          * @endcode
          * See also @ref DatalogCachedPinInfo \n
          * See also @ref AddPinGroupEID
          */
        void AddPinInfoEIDs(int pin_id, const std::map<int, int64_t> &eids) const;
        /** @par Synopsis
          * - int64_t = GetPinGroupEID(group_id);
          * @param group_id Pin group identifier allocated by DatalogCachedPinInfo
          * @return Will return EntityID created for specified pin group identifier
          * @par Description
          * This method will return the EntityID instance created for the specified
          * pin group identifier. The EntityID is created by the AddPinGroupEID method.
          * Upon any error this method will return zero which is an invalid EntityID.
          *
          * @code
            int64_t group_eid = GetPinGroupEID(GroupId);
            if (group_eid < 1)
                group_eid = AddPinGroupEID(GroupId, PData.GetPins(), writer);
          * @endcode
          * See also @ref DatalogCachedPinInfo \n
          * See also @ref AddPinGroupEID
          */ 
        int64_t GetPinGroupEID(int group_id) const;
        /** @par Synopsis
          * - int64_t = AddPinGroupEID(group_id, pins, writer);
          * @param group_id Pin group identifier allocated by DatalogCachedPinInfo
          * @param pins PinML object to be cached.
          * @param writer RITdb output writer instance to use.
          * @return Will return EntityID created for specified pin group identifier
          * @par Description
          * This method will create and program a PIN_GROUP Entity instance for the
          * specified PinML using the specified RITdb writer instance, associate the
          * Entity instance to the specified pin group identifier, and return the
          * EntityID of the created Entity instance. If the Entity instance is already
          * created it will return the EntityID for that instance.
          *
          * @code
            int64_t group_eid = GetPinGroupEID(GroupId);
            if (group_eid < 1)
                group_eid = AddPinGroupEID(GroupId, PData.GetPins(), writer);
          * @endcode
          * See also @ref DatalogCachedPinInfo \n
          * See also @ref GetPinGroupEID
          */ 
        int64_t AddPinGroupEID(int group_id, const PinML &pins, RITWriterBase &writer) const;
        /** @par Synopsis
          * - ResyncPinGroupEIDs();
          * @par Description
          * This method will Resync the Pin Group Entity instance cache
          * with the system software. This will remove any temporary PinML
          * at the end of test after the information has been used. This should 
          * be done because temporary the DatalogCachedPinInfo service reuses pin 
          * group identifiers so a cache with data associated to the identifier does 
          * not continue to grow.
          *
          * @code
            ResyncPinGroupEIDs();
          * @endcode
          * See also @ref DatalogCachedPinInfo \n
          * See also @ref GetPinGroupEID \n
          * See also @ref AddPinGroupEID
          */
        void ResyncPinGroupEIDs() const;
#ifndef DOXYGEN_SHOULD_SKIP_THIS
        const DatalogMethod::SystemEvents GetEvent() const; // Returns the SystemEvents enum for the current event sub-class
        void SetFinishTime();
        const time_t GetFinishTime() const;
#endif // DOXYGEN_SHOULD_SKIP_THIS

    protected:
        // The members will be collected upon construction
        DatalogMethod::SystemEvents Event;      // Event type
        UnisonRITdb &Parent;                    // My parent object

        /** @par Synopsis
          * - SetSummaryNeeded();
          * @par Description
          * This method will update the parent datalog method to indicate
          * information was formated and thus the data needs to be completed.
          *
          * @code
            SetSummaryNeeded();
          * @endcode
          * See also @ref GetSummaryNeeded
          */
        void SetSummaryNeeded(bool is_needed) const;
        /** @par Synopsis
          * - RITWriterBase = GetRITWriter(format);
          * @param format Format name, File or Stream
          * @par Description
          * This method will update the parent datalog method to indicate
          * information was formated and thus the data needs to be completed.
          *
          * @code
            SetSummaryNeeded();
          * @endcode
          * See also @ref GetSummaryNeeded
          */
        RITWriterBase &GetRITWriter(const char *format) const;
    };

    /** @brief The StartOfTestRITdbData class is called upon the StartOfTest event. For UnisonRITdb,
      * this class provides the first half of the PART_RESULT_EVENT and the PART_INSTANCE_IN
      * Entity instances. The remainder of the PART_RESULT_EVENT is provided by the EndOfTestRITdbData
      * class. There is an instance of PART_RESULT_EVENT and PART_INSTANCE_IN for each device within
      * the Lot.
      */
    class StartOfTestRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "StartOfTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - StartOfTestRITdbData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * The StartOfTestRITdbData constructor caches the SelectedSites at the time of
          * the call. The selected sites represent the full set of sites for the currently
          * active touchdown.
          */
        StartOfTestRITdbData(UnisonRITdb &parent, const DatalogBaseUserData*);
        virtual ~StartOfTestRITdbData();

        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * See also @ref ExecPART_RESULT_EVENT
          */
        virtual void Format(const char *format, bool, std::ostream &);

        StartOfTestRITdbData(const StartOfTestRITdbData&) = delete; // Do not allow copies
        StartOfTestRITdbData &operator=(const StartOfTestRITdbData&) = delete; // Do not allow assignment
    protected:
        Sites SitesSelected;

        /** @par Synopsis
          * - ExecPART_RESULT_EVENT(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for half of the PART_RESULT_EVENT
          * Entity and the PART_INSTANCE_IN Entity. RITdb requires and instance of each
          * for each device in the Lot.
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            UTL::RITWriterBase &writer = GetRITWriter(format);
            ReportStartOfTest(SitesSelected);
            ExecPART_RESULT_EVENT(writer);
          * @endcode
          * See also @ref Format
          */
        virtual void ExecPART_RESULT_EVENT(UTL::RITWriterBase &writer);
    };

    /** @brief The EndOfTestRITdbData class is called upon the EndOfTest event. For UnisonRITdb,
      * this class provides the last half of the PART_RESULT_EVENT and the PART_INSTANCE_OUT
      * Entity instances. The first half of the PART_RESULT_EVENT is provided by the StartOfTestRITdbData
      * class. There is an instance of PART_RESULT_EVENT and PART_INSTANCE_OUT for each device within
      * the Lot.
      *
      * The EndOfTestRITdbData deals with the overall results for each device within the Lot, including
      * writing out the first instance of each BIN Entity that is assigned as a resulting Bin.
      */
    class EndOfTestRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "EndOfTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - EndOfTestRITdbData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * The EndOfTestRITdbData constructor caches the Selected sites at the call, the 
          * the active WaferID, the device retest status, and the End of Test record 
          * from RunTime.GetEndOfTestData().
          *
          * See also @ref RunTimeCache::GetEndOfTestData
          */
        EndOfTestRITdbData(UnisonRITdb &parent, const DatalogBaseUserData*);
        virtual ~EndOfTestRITdbData();
        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * The EndOfTest event is the end of a touchdown for the selected sites. In this RITdb
          * design, all data generated by the touchdown is flushed to either the ritdb SQLite
          * file (for File format) or the MQTT broker (for Stream format) which will send the
          * information to all listeners for this information. Flushing the information per
          * touchdown is the best trade-off we could find between performance and insuring data
          * integrity in an abnormal event. This policy is determined and implemented by this
          * datalog method and can be modified with a custom datalog method.
          *
          * See also @ref UnisonRITdbAPIs \n
          * See also @ref ExecPartResults
          */
        virtual void Format(const char *format, bool, std::ostream &);

        EndOfTestRITdbData(const EndOfTestRITdbData&) = delete; // Do not allow copies
        EndOfTestRITdbData &operator=(const EndOfTestRITdbData&) = delete; // Do not allow assignment
    protected:
        EndOfTestStruct EOT;
        StringS WaferID;
        bool Valid;
        bool IsLotRetest;
        Sites SitesSelected;

        /** @par Synopsis
          * - ExecPartResults(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for the second half of the PART_RESULT_EVENT
          * Entity, the PART_INSTANCE_OUT Entity, and the BIN Entity instances as needed.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            UTL::RITWriterBase &writer = GetRITWriter(format);
            if (Valid)
                ExecPartResults(writer);
          * @endcode
          * See also @ref Format
          */
        virtual void ExecPartResults(UTL::RITWriterBase &writer);
    };

    /** @brief The ProgramResetRITdbData class is called upon an abnormal reset of the test
      * flow. For UnisonRITdb, this class acts as the EndOfTest event and finishes the 
      * touchdown. This class provides the last half of the PART_RESULT_EVENT and the PART_INSTANCE_OUT
      * Entity instances. The first half of the PART_RESULT_EVENT is provided by the StartOfTestRITdbData
      * class. There is an instance of PART_RESULT_EVENT and PART_INSTANCE_OUT for each device within
      * the Lot.
      *
      * The ProgramResetRITdbData deals with the overall results for each device within the Lot, including
      * writing out the first instance of each BIN Entity that is assigned as a resulting Bin.
      */
    class ProgramResetRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "ProgramReset".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - ProgramResetRITdbData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a reset event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * This event is called upon an abnormal reset of the test flow. The event is implemented
          * to act the same as the EndOfTest event to insure the data integrity is followed.
          *
          * The ProgramResetRITdbData constructor caches the SelectedSites at the time of
          * the call. The selected sites represent the full set of sites for the currently
          * active touchdown.
          */
        ProgramResetRITdbData(UnisonRITdb &parent, const DatalogBaseUserData*);
        virtual ~ProgramResetRITdbData();
        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * See also @ref EndOfTestRITdbData \n
          * See also @ref ExecPartResults
          */

        virtual void Format(const char *format, bool, std::ostream &);

        ProgramResetRITdbData(const ProgramResetRITdbData&) = delete; // Do not allow copies
        ProgramResetRITdbData &operator=(const ProgramResetRITdbData&) = delete; // Do not allow assignment
    protected:
        EndOfTestStruct EOT;
        StringS WaferID;
        bool Valid;
        bool IsLotRetest;
        Sites SitesSelected;

        /** @par Synopsis
          * - ExecPartResults(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for the second half of the PART_RESULT_EVENT
          * Entity, the PART_INSTANCE_OUT Entity, and the BIN Entity instances as needed.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            UTL::RITWriterBase &writer = GetRITWriter(format);
            if (Valid)
                ExecPartResults(writer);
          * @endcode
          * See also @ref Format
          */
        virtual void ExecPartResults(UTL::RITWriterBase &writer);
    };

    /** @brief The SummaryRITdbData class is called upon the Summary event. For UnisonRITdb,
      * this class provides the second half of the RUN_INFO Entity and closes down the Lot if the
      * event is a Final summary and the file is being closed after the summary event.
      */
    class SummaryRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "Summary".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - SummaryRITdbData(parent, summary_data);
          * @param parent Parent datalog method instance.
          * @param summary_data Pointer to DatalogSummaryInfo instance.
          * @par Description
          * This constructor is called by the datalog system upon a summary datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * The SummaryRITdbData constructor caches information from the DatalogSummaryInfo,
          * some Lot information, Bin counter information, and overall pass and fail counts.
          * This method also calculates the RITdb use case based on the Substrate configuration.
          */
        SummaryRITdbData(UnisonRITdb &parent, const DatalogSummaryInfo *summary_data);
        virtual ~SummaryRITdbData();
        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * See also @ref ExecRUN_INFO
          */

        virtual void Format(const char *format, bool, std::ostream &);

        SummaryRITdbData(const SummaryRITdbData&) = delete; // Do not allow copies
        SummaryRITdbData &operator=(const SummaryRITdbData&) = delete; // Do not allow assignment
    protected:
        bool IsFinalSummary;
        bool FileClosingAfterSummary;
        bool Valid;
        std::map<std::string, StringS> LotInfo;
        StringS UseCase;
        BinCountStruct Passes;
        BinCountStruct Fails;
    
        /** @par Synopsis
          * - ExecRUN_INFO(eid, writer);
          * @param eid int64_t representing the RUN_INFO Entity instance
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for the final RUN_INFO data which
          * includes the Lot completion time, part counts, and yeild.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            if (FileClosingAfterSummary) {
                UTL::RITWriterBase &writer = GetRITWriter(format);
                RITWriterBase::EntityID run_info_eid = writer.GetEntityID("RUN_INFO");
                if (run_info_eid.IsNew() == false)
                    ExecRUN_INFO(run_info_eid, writer);
            }
          * @endcode
          * See also @ref DatalogSummaryInfo \n
          * See also @ref TestProgram::GetLotInfo \n
          * See also @ref Format
          */
        virtual void ExecRUN_INFO(int64_t eid, UTL::RITWriterBase &writer);
    };

    /** @brief The StartOfWaferRITdbData class is called upon the StartOfWafer event. For UnisonRITdb,
      * this class provides the SUBSTRATE_INFO (one per Lot)and SUBSTRATE_EVENT (one per Wafer or
      * Strip) Entity instances. This class also appends the PART_INFO Entity instance with physical
      * information as per the RITdb specification.
      */
    class StartOfWaferRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "StartOfWafer".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - StartOfWaferRITdbData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * The StartOfWaferRITdbData constructor caches the active WaferMap object and the
          * active WaferID upon the call. If both are valid, it is assumed that the Substrate
          * information is needed.
          */
        StartOfWaferRITdbData(UnisonRITdb &parent, const DatalogBaseUserData*);
        virtual ~StartOfWaferRITdbData();
        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * See also @ref ExecSUBSTRATE_INFO
          */

        virtual void Format(const char *format, bool, std::ostream &);

        StartOfWaferRITdbData(const StartOfWaferRITdbData&) = delete; // Do not allow copies
        StartOfWaferRITdbData &operator=(const StartOfWaferRITdbData&) = delete; // Do not allow assignment
    protected:
        bool Valid;
        WaferMap WMap;
        StringS WaferID;
        StringS SubstrateType;

        /** @par Synopsis
          * - ExecSUBSTRATE_INFO(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for SUBSTRATE_INFO, SUBSTRATE_EVENT,
          * and part of PART_INFO when the use case is either Wafer or Strip. A single instance
          * of SUBSTRATE_INFO is created per Lot and populated with information found in the
          * active WaferMap object. An instance of SUBSTRATE_EVENT is created each time the
          * StartOfWafer event is called (once per Wafer). If the datalog FileFrequency is
          * set to Lot, there can be multiple SUBSTRATE_EVENT instances in the Lot. Most of
          * the SUBSTRATE_EVENT Entity is programmed by this class and the remainder in the
          * EndOfWaferRITdbData class. If testing a valid Wafer or Strip, this class will update 
          * the PART_INFO instance with additional information about the substrate.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            if (Valid) {
                UTL::RITWriterBase &writer = GetRITWriter(format);
                ExecSUBSTRATE_INFO(writer);
            }
          * @endcode
          * See also @ref StartOfLotRITdbData \n
          * See also @ref EndOfWaferRITdbData \n
          * See also @ref WaferMap \n
          * See also @ref TestProgram::GetLotInfo \n
          * See also @ref Format
          */
        virtual void ExecSUBSTRATE_INFO(UTL::RITWriterBase &writer);
    };

    /** @brief The EndOfTestRITdbData class is called upon the EndOfTest event. For UnisonRITdb,
      * this class generates the Wafer finish time for the active SUBSTRATE_EVENT instance.
      */
    class EndOfWaferRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "EndOfWafer".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - EndOfWaferRITdbData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * The EndOfWaferRITdbData constructor does not cache any data as part of
          * the collection as the base UnisonRITdbData class caches the time of
          * the call.
          */
        EndOfWaferRITdbData(UnisonRITdb &parent, const DatalogBaseUserData*);
        virtual ~EndOfWaferRITdbData();
        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams. Because the data needed by this event is small, the Format method is used
          * to output that data.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          */
        virtual void Format(const char *format, bool, std::ostream &);

        EndOfWaferRITdbData(const EndOfWaferRITdbData&) = delete; // Do not allow copies
        EndOfWaferRITdbData &operator=(const EndOfWaferRITdbData&) = delete; // Do not allow assignment
    protected:
    };
    
    /** @brief The StartOfLotRITdbData class is called upon the StartOfLot event. For UnisonRITdb,
      * this class provides the first half of the RUN_INFO, the FILE_INFO, the TEST_PROGRAM_CONFIGURATION,
      * the CELL_INVENTORY, the MFG_PROCESS_INFO, the RESULT_LIMIT_SET, the SITE_INFO, the PIN_INFO, 
      * the PIN_CLASS, and PIN_GROUP Entity instances. The remainder of the RUN_INFO is provided by the 
      * SummaryRITdbData class.
      */
    class StartOfLotRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "StartOfLot".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - StartOfLotRITdbData(parent);
          * @param parent Parent datalog method instance.
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * The StartOfLotRITdbData constructor caches mulitiple Lot variables, the loaded
          * sites, the active LimitTable, and the active tester type upon the call.
          */
        StartOfLotRITdbData(UnisonRITdb &parent, const DatalogBaseUserData*);
        virtual ~StartOfLotRITdbData();
        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams. Small Entity instances such as MFG_PROCESS_INFO and RESULT_LIMIT_SET are
          * implemented in this method. All other Entity instance are created in other virtual
          * methods.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * See also @ref GenerateMarkers \n
          * See also @ref ExecRUN_INFO \n
          * See also @ref ExecCELL_INVENTORY \n
          * See also @ref ExecFILE_INFO \n
          * See also @ref ExecPROGRAM_CELL_CONFIGURATION \n
          * See also @ref ExecSITE_INFO \n
          * See also @ref ExecPIN_INFO
          */
        
        virtual void Format(const char *format, bool, std::ostream &);

        StartOfLotRITdbData(const StartOfLotRITdbData&) = delete; // Do not allow copies.
        StartOfLotRITdbData &operator=(const StartOfLotRITdbData&) = delete; // Do not allow assignment.
    protected:
        Sites SitesLoaded;
        Sites SitesSelected;
        StringS TesterType;
        StringS ProgLoadTime;
        LimitTable Limits;
        ExecutionModeS LotType;
        std::map<std::string, StringS> LotInfo;

        /** @par Synopsis
          * - GenerateMarkers(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method creates global variables for the Lot such as the Test Cell name, all
          * the topic information, the main UUID values, and the markers.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            if (run_info_eid.IsNew()) {
                UpdateProgramLoadTime(GetRawTime(ProgLoadTime), writer);   // Must be first
                GenerateMarkers(writer);                                   // Must be second
            }
          * @endcode
          * See also @ref Format
          */
        virtual void GenerateMarkers(UTL::RITWriterBase &writer);
        /** @par Synopsis
          * - ExecRUN_INFO(eid, writer);
          * @param eid int64_t representing RUN_INFO Entity
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for the first half of the RUN_INFO
          * Entity instance.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            RITWriterBase::EntityID run_info_eid = writer.GetEntityID("RUN_INFO");
                if (run_info_eid.IsNew())
                    ExecRUN_INFO(run_info_eid, writer);
          * @endcode
          * See also @ref RITWriterBase::GetEntityID \n
          * See also @ref Format
          */
        virtual void ExecRUN_INFO(int64_t eid, UTL::RITWriterBase &writer);
        /** @par Synopsis
          * - ExecFILE_INFO(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for the FILE_INFO Entity instance.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            ExecFILE_INFO(writer);
          * @endcode
          * See also @ref Format
          */
        virtual void ExecFILE_INFO(UTL::RITWriterBase &writer);
        /** @par Synopsis
          * - ExecPROGRAM_CELL_CONFIGURATION(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for the TEST_PROGRAM_CONFIGURATION
          * Entity instance.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            ExecPROGRAM_CELL_CONFIGURATION(writer);
          * @endcode
          * See also @ref Format
          */
        virtual void ExecPROGRAM_CELL_CONFIGURATION(UTL::RITWriterBase &writer);
        /** @par Synopsis
          * - ExecCELL_INVENTORY(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for the CELL_INVENTORY Entity
          * instances that are identified by the test program.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            ExecCELL_INVENTORY(writer);
          * @endcode
          * See also @ref Format
          */
        virtual void ExecCELL_INVENTORY(UTL::RITWriterBase &writer);
        /** @par Synopsis
          * - ExecSITE_INFO(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for the SITE_INFO Entity
          * instances, one for each site contained in the test program loaded
          * sites variable.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            ExecSITE_INFO(writer);
          * @endcode
          * See also @ref UTL::LoadedSites \n
          * See also @ref Format
          */
        virtual void ExecSITE_INFO(UTL::RITWriterBase &writer);
        /** @par Synopsis
          * - ExecPIN_INFO(writer);
          * @param writer RITdb output writer instance to use.
          * @par Description
          * This method contains the output formatting for PIN_CLASS (PinType objects),
          * PIN_INFO, and PIN_GROUP (PinM and PinML objects) Entity instances. The PIN_INFO
          * Entity represents a DUT_PIN and a specific site where the Unison Pin variables
          * are multisite with a PinM representing a DUT Pin and a PinML representing a group
          * of DUT Pins. The PIN_GROUP Entity refers to an array of PIN_INFO Entity instances
          * so the ExecPIN_INFO method writes out all PIN_INFO records and caches those
          * Entity instances to be used for programming the PIN_GROUP Entity instances.
          *
          * All this information is programmed using the DatalogCachedPinInfo datalog support
          * class.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            ExecPIN_INFO(writer);
          * @endcode
          * See also @ref DatalogCachedPinInfo \n
          * See also @ref Format
          */
        virtual void ExecPIN_INFO(UTL::RITWriterBase &writer);
    };

    /** @brief The ParametricRITdbData class is called upon a call to DLOG.Value, DLOG.ValueLS,
      * or DLOG.ArrayLS when the test number is not shared by multiple measurements.  For UnisonRITdb,
      * this class provides a representative RESULT_INFO Entity and adds results per test number per
      * DUT to the PART_RESULT_EVENT Entity for the represented device within the lot.
      */
    class ParametricRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "ParametricTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - ParametricRITdbData(parent);
          * @param parent Parent datalog method instance.
          * @param requiredData DatalogParametric instance representing user information
          * @par Description
          * This constructor is called by the datalog system upon a call to
          * DLOG.Value, DLOG.ValueLS, or DLOG.ArrayLS if there is a single
          * measurement value per test number per device. This call will be made
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * At the time of the call the ParametricRITdbData constructor caches the active
          * LimitTable object, the specified DatalogParametric information, and reports
          * any PinML information to the DatalogCachedPinInfo for the PinML information
          * in the DatalogParametric instance.
          *
          * See also @ref DatalogParametric \n
          * See also @ref DatalogCachedPinInfo
          */
        ParametricRITdbData(UnisonRITdb &parent, const DatalogParametric *requiredData);
        virtual ~ParametricRITdbData();
        /** @par Synopsis
          * - Format(format, fail_only_mode);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * See also UTL_DLOG::Value\n
          * See also UTL_DLOG::ValueLS\n
          * See also UTL_DLOG::ArrayLS\n
          * See also @ref ExecR
          */

        virtual void Format(const char *format, bool fail_only_mode, std::ostream &);
        
        ParametricRITdbData(const ParametricRITdbData&) = delete; // Do not allow copies
        ParametricRITdbData &operator=(const ParametricRITdbData&) = delete; // Do not allow assignment
    protected:
        DatalogParametric PData;
        LimitTable LTable;
        int GroupId;

        /** @par Synopsis
          * - ExecRESULT_INFO(writer, site, type, limit_struct_name);
          * @param writer RITdb output writer instance to use.
          * @param site Site number
          * @param type Unison variable type of measured value
          * @param limit_struct_name Name of the LimitStruct if FunctionalLS was used
          * @par Description
          * This method contains the output formatting for the RESULT_INFO Entity that is
          * specific for parametric test. The datalog method will output an instance of
          * a RESULT_INFO for each unique test number of a parametric test. The parametric
          * test measures a value as the functional and scan  tests do NOT thus the RESULT_INFO
          * content for parametric test is different. There will be a single instance of a
          * RESULT_INFO created for each unique test number that represents all sites and 
          * touchdowns of the lot.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            if (res_info_eid == 0)
                res_info_eid = ExecRESULT_INFO(writer, site, type, ls_name);
          * @endcode
          * See also @ref ExecR \n
          * See also @ref Format
          */
        virtual int64_t ExecRESULT_INFO(UTL::RITWriterBase &writer, SITE site, SV_TYPE type, const std::string &limit_struct_name);
        /** @par Synopsis
          * - ExecR(writer. fail_only_mode);
          * @param writer RITdb output writer instance to use.
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @par Description
          * This method contains the output formatting for the R Attribute of the PART_RESULT_EVENT.
          * This method will output parametric test results for the specified test number. The
          * measured value will be output into the value field and the test result will be output
          * into the value2 field. The RESULT_INFO EntityID  representing the measurement and result
          * will be output into the indexid field.
          *
          * This method also checks for any change in the specified limits and will update the
          * RESULT_LIMIT_SET for the lot with any changes at the time of the change.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
          *
          * @endcode
          * See also @ref Format
          */
        virtual void ExecR(UTL::RITWriterBase &writer, bool fail_only_mode);
    };

    /** @brief The ParametricRITdbDataArray class is called upon a call to DLOG.Value, DLOG.ValueLS,
      * or DLOG.ArrayLS when the test number represents an array of measurements. For UnisonRITdb,
      * this class provides a representative RESULT_INFO Entity and adds results per test number per
      * DUT to the PART_RESULT_EVENT Entity for the represented device within the lot.
      */
    class ParametricRITdbDataArray : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "ParametricTestArray".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - ParametricRITdbDataArray(parent);
          * @param parent Parent datalog method instance.
          * @param requiredData DatalogParametricArray instance representing user information
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * At the time of the call the ParametricRITdbDataArray constructor caches the active
          * LimitTable object, the specified DatalogParametricArray information, and reports
          * any PinML information to the DatalogCachedPinInfo for the PinML information
          * in the DatalogParametricArray instance.
          *
          * See also @ref DatalogParametricArray \n
          * See also @ref DatalogCachedPinInfo
          */
        ParametricRITdbDataArray(UnisonRITdb &parent, const DatalogParametricArray *requiredData);
        virtual ~ParametricRITdbDataArray();
        /** @par Synopsis
          * - Format(format, fail_only_mode);
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @param format Format string identifying datalog method format
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * See also UTL_DLOG::Value\n
          * See also UTL_DLOG::ValueLS\n
          * See also UTL_DLOG::ArrayLS\n
          * See also @ref ExecR
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &);

        ParametricRITdbDataArray(const ParametricRITdbDataArray&) = delete; // Do not allow copies
        ParametricRITdbDataArray &operator=(const ParametricRITdbDataArray&) = delete; // Do not allow assignment
    protected:
        DatalogParametricArray PData;
        LimitTable LTable;
        int GroupId;

        /** @par Synopsis
          * - ExecRESULT_INFO(writer, site, type, limit_struct_name, index, num_values);
          * @param writer RITdb output writer instance to use.
          * @param site Site number
          * @param type Unison variable type of measured value
          * @param limit_struct_name Name of the LimitStruct if FunctionalLS was used
          * @param index Integer array index or -1 for overall result
          * @param num_values Number of elements in the array of measurements
          *   
          * @par Description
          * This method contains the output formatting for the RESULT_INFO Entity that is
          * specific for parametric test of an array of measurements. The datalog method will 
          * output an instance of a RESULT_INFO for each unique test number and array index
          * of a parametric test as well as an addition RESULT_INFO representing the overall
          * result (identified as index negative 1).  There will be a single instance of a
          * RESULT_INFO created for each unique test number and array index that represents 
          * all sites and touchdowns of the lot.
          *
          * This method also checks for any change in the specified limits and will update the
          * RESULT_LIMIT_SET for the lot with any changes at the time of the change.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            if (overall_res_info_eid == 0)
                overall_res_info_eid = ExecRESULT_INFO(writer, site, type, ls_name, -1, num_values);
            for (int index = 0; index < num_values; ++index)
                if (res_info_eids[index] == 0)
                    res_info_eids[index] = ExecRESULT_INFO(writer, site, type, ls_name, index, num_values);
          * @endcode
          * See also @ref ExecR \n
          * See also @ref Format
          */
        virtual int64_t ExecRESULT_INFO(UTL::RITWriterBase &writer, SITE site, SV_TYPE type, const std::string &limit_struct_name, int index, int num_values);
        /** @par Synopsis
          * - ExecR(writer, fail_only_mode);
          * @param writer RITdb output writer instance to use.
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @par Description
          * This method contains the output formatting for the R Attribute of the PART_RESULT_EVENT.
          * This method will output an array of parametric test results for the specified test 
          * number. The measured values will be output into the value field and the test result 
          * will be output into the value2 field. Each index will contain a result for the measurement
          * at that index. The overall result will show a fail if any index failed and there will be
          * no measurement for this additional result. The RESULT_INFO EntityID  representing each 
          * measurement and result will be output into the indexid field.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            UTL::RITWriterBase &writer = GetRITWriter(format);
            ExecR(writer, fail_only_mode);
          * @endcode
          * See also @ref Format
          */
        virtual void ExecR(UTL::RITWriterBase &writer, bool fail_only_mode);
    };

    /** @brief The FunctionalRITdbData class is called from DLOG.Functional or DLOG.FunctionalLS
      * for all enabled datalog methods. For UnisonRITdb, this class provides a representative 
      * RESULT_INFO Entity and adds results per test number per DUT to the PART_RESULT_EVENT Entity 
      * for the represented device within the lot.
      */
    class FunctionalRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "FunctionalTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - FunctionalRITdbData(parent, requiredData);
          * @param parent Parent datalog method instance.
          * @param requiredData DatalogFunctional pointer containing user data for datalog call
          * @par Description
          * This constructor is called by the datalog system upon a call to DLOG.Functional
          * or DLOG.FunctionalLS for each installed and enabled datalog method instance. 
          * In the Unison datalog design, this constructor acts as a data collector. The 
          * constructor is called during the runtime execution when the context is fully valid
          * so information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * At the time of the call, the FunctionalRITdbData constructor caches the specified
          * DatalogFunctional parameter, the number of functional fail setting from the datalog
          * menu, the cache representation of any PinML parameter in the DatalogFunctional information,
          * and the DIGITAL driver datalog information.
          *
          * See also @ref DatalogFunctional \n
          * See also @ref UTL_DIGITAL::GetPatternInfo \n
          * See also @ref DatalogCachedPinInfo
          */
        FunctionalRITdbData(UnisonRITdb &parent, const DatalogFunctional *requiredData);
        virtual ~FunctionalRITdbData();
        /** @par Synopsis
          * - Format(format, fail_only_mode);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * See also @ref UTL_DLOG::Functional \n
          * See also @ref UTL_DLOG::FunctionalLS \n
          * See also @ref ExecR
          */
        virtual void Format(const char *format, bool fail_only_mode, std::ostream &);

        FunctionalRITdbData(const FunctionalRITdbData&) = delete; // Do not allow copies
        FunctionalRITdbData &operator=(const FunctionalRITdbData&) = delete; // Do not allow assignment
    protected:
        DatalogFunctional FData;                // data passed in from Functional BIF
        IntS MaxNumFails;                       // requested maximum number of fails, user can cause extra collection
        DigitalPatternInfoStruct PatInfo;       // data collected from DIGITAL driver
        DigitalPatternPinStruct PatPinInfo;     // data collected from DIGITAL driver
        LimitTable LTable;                      // active LimitTable object
        int GroupId;
        bool Valid;                             // needed to filter out Functional call before Scan

        /** @par Synopsis
          * - ExecRESULT_INFO(writer, site, limit_struct_name);
          * @param writer RITdb output writer instance to use.
          * @param site Site number
          * @param limit_struct_name Name of the LimitStruct if FunctionalLS was used
          * @par Description
          * This method contains the output formatting for the RESULT_INFO Entity that is
          * specific for functional test. The datalog method will output an instance of
          * a RESULT_INFO for each unique test number of a functional test. The functional
          * test does not measure a value as the parametric tests do thus the RESULT_INFO
          * content for functional test is different. There will be a single instance of a
          * RESULT_INFO created for each unique test number for all sites and touchdowns
          * of the lot.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            if (res_info_eid == 0)
                res_info_eid = ExecRESULT_INFO(writer, site, ls_name);
          * @endcode
          * See also @ref ExecR \n
          * See also @ref Format
          */
        virtual int64_t ExecRESULT_INFO(UTL::RITWriterBase &writer, SITE site, const std::string &limit_struct_name);
        /** @par Synopsis
          * - ExecR(writer, fail_only_mode);
          * @param writer RITdb output writer instance to use.
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @par Description
          * This method contains the output formatting for the R Attribute of the PART_RESULT_EVENT.
          * This method will output functional test results for the specified test number. If the
          * results are failing, there can be up to the number of functional fails specified in the
          * datalog menu of rows output per site. The failing cycle count or cycles executed for a pass
          * is output in the value field and the result is output in the value2 field.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
             UTL::RITWriterBase &writer = GetRITWriter(format);
             ExecR(writer, fail_only_mode);
          * @endcode
          *
          * See also @ref ExecRESULT_INFO \n
          * See also @ref TestProgram::GetNumberOfFunctionalFails \n
          * See also @ref DigitalPatternInfoStruct \n
          * See also @ref DatalogFunctional
          */
        virtual void ExecR(UTL::RITWriterBase &writer, bool fail_only_mode);
    };

    /** @brief The ScanRITdbData class is called from DLOG.Functional or DLOG.FunctionalLS
      * for all enabled datalog methods if any of the enabled datalog methods have the 
      * EnableScan2007 Attribute enabled. For UnisonRITdb, this class provides a representative 
      * RESULT_INFO Entity and adds fail information per test number per scan chain per DUT to 
      * the PART_RESULT_EVENT Entity for the represented device within the lot.
      */
    class ScanRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "ScanTest".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - ScanRITdbData(parent, requiredData);
          * @param parent Parent datalog method instance.
          * @param requiredData DatalogFunctional pointer containing user data for datalog call
          * @par Description
          * This constructor is called by the datalog system upon a call to DLOG.Functional
          * or DLOG.FunctionalLS for each installed and enabled datalog method instance if
          * any enabled datalog method has the EnableScan2007 Attribute enabled. This service
          * is not typically used in production but is used in the early device lifecycle to
          * collect dense scan failures for feedback to design. The feature is designed to
          * execute in addition to the FunctionalRITdbData when the EnableScan2007 Attribute
          * is enabled for this datalog method instance.
          *
          * In the Unison datalog design, this constructor acts as a data collector. The 
          * constructor is called during the runtime execution when the context is fully valid
          * so information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * At the time of the call, the ScanRITdbData constructor caches the specified
          * DatalogFunctional parameter, the number of scan fail setting from the datalog
          * menu, the cache representation of any PinML parameter in the DatalogFunctional information,
          * and the DIGITAL driver datalog information.
          *
          * See also @ref DatalogFunctional \n
          * See also @ref UTL_DIGITAL::GetScanInfo \n
          * See also @ref DatalogCachedPinInfo
          */
        ScanRITdbData(UnisonRITdb &parent, const DatalogFunctional *requiredData);
        virtual ~ScanRITdbData();
        /** @par Synopsis
          * - Format(format, fail_only_mode);
          * @param format Format string identifying datalog method format
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * See also @ref UTL_DLOG::Functional \n
          * See also @ref UTL_DLOG::FunctionalLS \n
          * See also @ref ExecR
          */

        virtual void Format(const char *format, bool fail_only_mode, std::ostream &);

        ScanRITdbData(const ScanRITdbData&) = delete; // Do not allow copies
        ScanRITdbData &operator=(const ScanRITdbData&) = delete; // Do not allow assignment
    protected:
        bool Valid;
        DatalogFunctional FData;                // data passed in from Functional BIF
        IntS MaxNumFails;                       // requested maximum number of fails, user can cause extra collection
        DigitalScanInfoStruct ScanInfo;         // data collected from DIGITAL driver
        LimitTable LTable;
        std::vector<int> GroupIds;              // Cached PinGroup identifier per index
        
        /** @par Synopsis
          * - ExecRESULT_INFO(writer, site, pin_index, limit_struct_name);
          * @param writer RITdb output writer instance to use.
          * @param site Site number
          * @param pin_index PinGroup identifier number representing scan chain
          * @param limit_struct_name Name of the LimitStruct if FunctionalLS was used
          * @par Description
          * This method contains the output formatting for the RESULT_INFO Entity that is
          * specific for scan test. The datalog method will output an instance of
          * a RESULT_INFO for each unique test number and pin index (scan chain) of a
          * functional test of a Scan Pattern. The scan test requires a unique RESULT_INFO
          * per scan chain (pin index) thus the content for scan test is different than
          * the content for functional test. There will be a single instance of a
          * RESULT_INFO created for each unique test number and pin index for all sites 
          * and touchdowns of the lot.
          *
          * @code
             if (rinfo_eids[pin_index] == 0)
                 rinfo_eids[pin_index] = ExecRESULT_INFO(writer, site, pin_index, ls_name);
          * @endcode
          * See also @ref ExecR \n
          * See also @ref Format
          */
        virtual int64_t ExecRESULT_INFO(UTL::RITWriterBase &writer, SITE site, int pin_index, const std::string &limit_struct_name);

        /** @par Synopsis
          * - ExecR(writer, fail_only_mode);
          * @param writer RITdb output writer instance to use.
          * @param fail_only_mode Will be true if Fail Only Mode is enabled
          * @par Description
          * This method contains the output formatting for the R Attribute of the PART_RESULT_EVENT.
          * This method will output scan test results for the specified test number only if the
          * results are failing. There can be up to the number of scan  fails specified in the
          * datalog menu of rows output per site. The failing cycle count is output in the value 
          * field, the result is output in the value2 field, and the EntityID of the representative
          * RESULT_INFO is output in the indexid field.
          *
          * The Entity instances can be updated with custom Attributes by the test program
          * using the RITRows class.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
             if (Valid) {
                 UTL::RITWriterBase &writer = GetRITWriter(format);
                 ExecR(writer, fail_only_mode);
             }
          * @endcode
          *
          * See also @ref ExecRESULT_INFO \n
          * See also @ref TestProgram::GetNumberOfFunctionalFails \n
          * See also @ref DigitalScanInfoStruct \n
          * See also @ref DatalogFunctional
          */
        virtual void ExecR(UTL::RITWriterBase &writer, bool fail_only_mode);
    };

    /** @brief The TextRITdbData class is called upon any test program call to the Text method of
      * UTL_DLOG class (DLOG.Text()). For RITdb, the user text data will be added to the RUN_INFO
      * Entity instance (one per Lot) COMMENT Attribute. The COMMENT Attribute is an array of Text
      * strings. The Sequence number can be used to determine where in the test flow the text was
      * output.
      */
    class TextRITdbData : public UnisonRITdbData {
    public:
        /** @par Synopsis
          * - const char * = GetEventName();
          * @return Used by datalog system to identify event type. Will return "Text".
          */
        static const char *GetEventName();
        /** @par Synopsis
          * - TextRITdbData(parent, user_data);
          * @param parent Parent datalog method instance.
          * @param user_data DatalogText structure representing information passed into DLOG.Text
          * @par Description
          * This constructor is called by the datalog system upon a datalog event
          * for each installed and enabled datalog method instance. In the Unison
          * datalog design, this constructor acts as a data collector. The constructor
          * is called during the runtime execution when the context is fully valid so 
          * information can be gathered and cached by the event class to be used later 
          * for formatting the output. The members of the class are used to cache the data.
          *
          * The TextRITdbData constructor caches the DatalogText information upon the call.
          */
        TextRITdbData(UnisonRITdb &parent, const DatalogText *user_data);
        virtual ~TextRITdbData();
        /** @par Synopsis
          * - Format(format);
          * @param format Format string identifying datalog method format
          * @par Description
          * This will be called by the Unison runtime system to tell the event class
          * to format the data collected as part of the constructor. The Unison runtime
          * system controls when the call is made to support features such as the Buffered
          * datalog mode.
          *
          * For the UnisonRITdb design, this method will allocate resources such as the
          * output writer instance as the normal output stream control is not used for RITdb
          * since neither of the two destinations (File or Stream) not are implemented as standard 
          * streams.
          *
          * The implementation of the DLOG.Text data event is implemented within the Format method.
          * For RITdb, any text entered will be added to the COMMENT Attribute of the RUN_INFO Entity
          * at the end of the existing array.
          *
          * This method is implemented as a virtual method so it can easily be inherited and
          * changed by a custom datalog method based off the UnisonRITdb datalog method.
          *
          * @code
            if (TData.GetIsDebug() == false) {
                UTL::RITWriterBase &writer = GetRITWriter(format);
                int64_t eid = writer.GetEntityID("RUN_INFO");
                writer.Write(eid, GetNextCommentIndex(), "COMMENT", TData.GetText());
            }
          * @endcode
          * See also @ref GetNextCommentIndex \n
          * See also @ref RITWriterBase::GetEntityID \n
          * See also @ref DatalogText
          */
        virtual void Format(const char *format, bool, std::ostream &);

        TextRITdbData(const TextRITdbData&) = delete; // Do not allow copies
        TextRITdbData &operator=(const TextRITdbData&) = delete; // Do not allow assignment
    protected:
        DatalogText TData;
    };
}   // UTL_RITdb namespace
/** @} */

