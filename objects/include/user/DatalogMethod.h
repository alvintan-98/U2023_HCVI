#ifndef DATALOG_METHOD_H
#define DATALOG_METHOD_H

#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"
#include <DatalogAttribute.h>
#include <vector>
#include "RITdbInterface.h"
#include "RITdbWriters.h"

class UTLDatalogMethod;
class utl_STDFV4Stream;
namespace  LTXC { namespace STDFv4 { class Record; } }


namespace UTL {
class STDFV4Stream;			// forward reference

    /** @file
    @brief Defines DatalogMethod APIs */

    /** @defgroup DatalogSystem Datalogger System
    @ingroup DLOGAPIs 
    The datalogger system provides built-in support for STDF and ASCII datalogging,
    and user-extensibility for other datalog formats and customizations.
            
    For more information on the datalogger, see 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=subsection_HowDatalogWorks">How Datalog Works</a>
    and 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Datalog_and_Binning&topic=section_CustomDatalog">Datalog Customization</a>.    
    */
    /** @defgroup DatalogMethods DatalogMethod Class
    @ingroup DatalogSystem
    @par DatalogMethod class

The following event names are the events that the events that are hooked up to the
Unison run-time system. The DatalogMethod designer can choose to extend this list
by registering additional events which will then be available to be called by
applications code or by customer specific Methods or functions.<br>
Execution events
   - "StartOfTest"         - called before the Flow is executed
   - "EndOfTest"           - called after Flow execution has completed
   - "ProgramLoad"         - called at end of OnLoad execution
   - "ProgramUnload"           - called just before the program is unloaded
   - "ProgramReset"            - called after program reset has finished
   - "Summary"             - called upon user Summary request
   - "EndOfWafer"          called upon end of wafer event
   - "EndOfLot"            - called upon end of lot event

Application data events (DLOG.* API calls)
   - "ParametricTest"          - user Parametric test event
   - "ParametricTestArray"     - user Array of Parametric test event
   - "FunctionalTest"          - user Functional test event
   - "Text"                - user Text event
   - "Generic"             - user Generic event
   - "ScanTest"            - user Scan test event

Lot and Wafer Events
   - "StartOfWafer"          - called upon start of wafer event
   - "EndOfWafer"            - called upon end of wafer event
   - "StartOfLot"            - called upon start of lot event
   - "EndOfLot"          - called upon end of lot event

Context events
   - "StartTestNode"           - called when a Test FlowNode is entered
   - "StartTestBlock"          - called when a Test Block is entered

*/
// Future data events that are not hooked up yet
//    "MemoryTest"		- user Memory test event

/**
 * Manages how data should be collected.
 */

/** @brief Defines @ref DatalogMethods */
class DatalogMethod
{
public:
    /** @defgroup DatalogMethodEnums DatalogMethod Support Enums
    @ingroup DatalogMethods
    @{
    */
    enum SystemEvents {
	// Execution events
	StartOfTest,
	EndOfTest,
	ProgramLoad,
	ProgramUnload,
	ProgramReset,
	Summary,
	EndOfWafer,
	EndOfLot,
	// Context events
	StartTestNode,
	StartTestBlock,
	// Application data events
	ParametricTest,
	ParametricTestArray,
	FunctionalTest,
	Text,
	Generic,
	ScanTest,
	// Future data events that are not hooked up yet
	MemoryTest,     ///< not currently supported
        // Additional events
        StartOfWafer,
        StartOfLot
    };
    enum OutputType {		// formatter's basic output type
	ASCII,           ///< ASCII output
	BINARY,          ///< Binary output
	UNKNOWN,         ///< Default/Unknown output
	RIT_DATABASE,    ///< RIT database output
	RIT_STREAM       ///< RIT stream output
    };
    enum DestinationTypes {
        INTERNAL_DEST = 0x0,    ///< Self defined destination
        FILE_DEST = 0x1,        ///< Valid for File destination
        PRINTER_DEST = 0x2,     ///< Valid for Printer destination
        TRANSCRIPT_DEST = 0x4,  ///< Valid for Dataviewer destination
        SOCKET_DEST = 0x8       ///< Valid for Socket destination
    };
    /** @} */
    /** @defgroup DatalogMethodAPIs Datalog Method APIs
    @ingroup DatalogMethods
    @{
    */
		// The following method will return an empty string upon any error
    /**
    @par Synopsis
    
    - eventName = GetSystemEventName(event);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ event}
         @cell{ I }
         @cell{ one of #SystemEvents }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ char * event name }
      @endrow
    @endtable
    @par Description
              
    Returns the name of the datalog event, or an empty string if there is an error.
              
    @par Context
              
    Only used in the setup of the datalogger.
              
              
    @par Examples
              
    @code
	RegisterEvent(GetSystemEventName(DatalogMethod::StartOfTest), &LTXC_Datalog::StartOfTest);    
    @endcode
    @par See also
    - RegisterEvent() 
    */
    static const char *GetSystemEventName(SystemEvents event);

    //! Constructor
    /**
    @par Synopsis
    
    - DatalogMethod(format);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ char * or char ** format }
         @cell{ I }
         @cell{ Name of the datalog format such as "ASCII" or "STDFV4"}
      @endrow
    @endtable
    @par Description
              
    Method Constructor      
    @par Context
              
    Only used in the setup of the datalogger.
              
    @par Examples
              
    @code
    DatalogMethod(formats)
    @endcode
    */
    DatalogMethod(const char *format);

    //! Constructor
    /** See @ref DatalogMethod() */
    DatalogMethod(const char **formats);

    //! Destructor
    /**
    @par Synopsis
    
    - ~DatalogMethod();
    
    @par Description
              
    @par Context
              
    Only used in the setup of the datalogger.
              
    */
    virtual ~DatalogMethod();

    //! Set the value of an attribute. How to handle errors ??
    /**
    @par Synopsis
    
    - status = SetAttribute(name, value);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ char * name }
         @cell{ I }
         @cell{ Name of the attribute to set. }
      @endrow
      @startrow
         @cell{ bool value }
         @cell{ I }
         @cell{ Value to set the attribute to. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ Returns true if the attribute name is found. }
      @endrow
    @endtable
    @par Description
              
    Set the true/false value of the named datalog attribute.
              
    @par Context
              
    Only used in the setup of the datalogger.
              
    @par See also
    - GetAttributeName()
    - GetAttributeValue()
    - GetNumAttributes()
    */
    bool SetAttribute(const char *name, bool value);

    //!
    /**
    @par Synopsis
    
    - SetOutput(format, destination);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ char * format }
         @cell{ I }
         @cell{ Name of the datalog format. }
      @endrow
      @startrow
         @cell{ std::ostream * destination }
         @cell{ I }
         @cell{ Destination stream }
      @endrow
    @endtable
    @par Description
    
    Sets the format name and destination stream for this datalog slot.          
    @par Context
              
    Only used in the setup of the datalogger.
              
    */
    void SetOutput(const char *format, std::ostream *destination);
    
    /**
    @par Synopsis
    
    - SetFormatMode(fail_only_mode);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool fail_only_mode }
         @cell{ I }
         @cell{ Fail-only mode setting }
      @endrow
    @endtable
    @par Description
              
    If set true, the datalogger outputs only failing test records.
              
    @par Context
              
    Only used in the setup of the datalogger.
              
    */
    void SetFormatMode(bool fail_only_mode);
    

    //! Invokes the registered event handler for this event type.
    /**
    @par Synopsis
    
    - DoAction(eventType, data = NULL);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ char * eventType }
         @cell{ I }
         @cell{ Which event name }
      @endrow
      @startrow
         @cell{ DatalogBaseUserData * data }
         @cell{ I }
         @cell{ The datalog record data }
      @endrow
    @endtable
    @par Description
              
    Invokes the registered event handler for this event type.
               
    @par Context
              
    Only used in the datalogger.
              
    @par Examples
              
    @code
	if (SummaryNeeded)		// ensure my summary has been processed
		DoAction(GetSystemEventName(DatalogMethod::Summary));
    @endcode
    @par See also
    - RegisterEvent()

    */
    void DoAction(const char *eventType, const DatalogBaseUserData *data = NULL);

    // Get the number of reported format names
    /**
    @par Synopsis
    
    - formatCount = GetNumFormats();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ int number of reported format names }
      @endrow
    @endtable
    @par Description
    
    Get the number of reported format names.
    @par Context
              
    Only used in the setup of the datalogger.
              
    */
    int GetNumFormats() const;
    // Get format name for specified index
    /**
    @par Synopsis
    
    - formatName = GetFormatName(index);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ int index }
         @cell{ I }
         @cell{ Format index number }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ char * format name }
      @endrow
    @endtable
    @par Description
    
    Get format name for the specified index.
              
    @par Context
              
    Only used in the setup of the datalogger.
              
    */
    const char *GetFormatName(int index) const;
    // Get the number of registered Attributes names
    /**
    @par Synopsis
    
    - attrCount = GetNumAttributes();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ int number of attributes }
      @endrow
    @endtable
    @par Description
              
    Get the number of registered datalog Attribute names.
       
    @par Context
              
    Only used in the setup of the datalogger.
              
    @par See also
    - GetAttributeName()
    - GetAttributeValue()
    - GetNumAttributes()
    - SetAttribute()
    */
    int GetNumAttributes() const;
    // Get Attribute name by index
    /**
    @par Synopsis
    
    - attrname = GetAttributeName(index);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{int index }
         @cell{ I }
         @cell{ Attribute name index }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ char * Attribute name }
      @endrow
    @endtable
    @par Description
    
    Get Attribute name by index.
             
    @par Context
              
    Only used in the setup of the datalogger.
              
    @par See also
    - GetAttributeValue() 
    - SetAttribute()   
    */
    const char *GetAttributeName(int index) const;
    // Get Attribute value by index
    /**
    @par Synopsis
    
    - attrIsSet = GetAttributeValue(index)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ int index }
         @cell{ I }
         @cell{ Attribute name index }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool Attribute setting }
      @endrow
    @endtable
    @par Description
    
    Get Attribute value by index.
              
    @par Context
              
    Only used in the setup of the datalogger.
              
    @par See also
    - GetAttributeName()
    - SetAttribute()   
    */
    bool GetAttributeValue(int index) const;

    // will return datalog slot associated with this instance or -1 for non active method
    /**
    @par Synopsis
    
    - slotNumber = GetDatalogSlot();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ int datalog slot }
      @endrow
    @endtable
    @par Description
    
    Returns the datalog slot associated with this instance or -1 for 
    a non-active datalog method. The "datalog slot" means which column
    in the Operator Tool Setup datalog display.
                                  
    @par Context
              
    Only used in the setup of the datalogger.
              
    */
    int GetDatalogSlot() const;

    // will get the STDFV4Stream object for this datalog slot if applicable.
    /**
    @par Synopsis
    
    - stdf4Stream = GetSTDFV4Stream(make_private = false)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool make_private }
         @cell{ I }
         @cell{ If true, the stream is set to locked. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ STDFV4Stream object for this datalog slot }
      @endrow
    @endtable
    @par Description
              
    Gets the STDFV4Stream object for this datalog slot if applicable.
                        
    @par Context
              
    Only used in the setup of the datalogger.
              
              
    @par Examples
              
    @code
	STDFV4Stream STDF = GetSTDFV4Stream(false);    
    @endcode
    @par See also
    - GetOutputType()
    */
    STDFV4Stream GetSTDFV4Stream(bool make_private = false) const;


    RITDatabaseWriter & GetRITDatabaseWriter(bool make_private = false) const;
    RITStreamWriter &   GetRITStreamWriter(bool make_private = false) const;

    // will return basic output type of specified format
    /**
    @par Synopsis
    
    - OutputType = GetOutputType(format)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ char * format }
         @cell{ I }
         @cell{ Name of the datalog format such as "ASCII" or "STDFV4" }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ One of #OutputType  }
      @endrow
    @endtable
    @par Description
              
    Returns the output type (ASCII or BINARY) for the named format.
              
    @par Context
              
    Only used in the setup of the datalogger.
              
    */
    virtual OutputType GetOutputType(const char *format) const;
    /**
    @par Synopsis
    
    - bool = ValidateSetup(format)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ char * format }
         @cell{ I }
         @cell{ Name of the datalog format such as "ASCII" or "STDFV4" }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ true or false }
      @endrow
    @endtable
    @par Description

    Returns true if the setup is correct and method is able to execute. If false
    is returned, the method will be disabled and not executed.
              
    @par Context

    Only used in the incremental setup of the datalogger.
              
    */
    virtual bool ValidateSetup(const char *format);
    /**
    @par Synopsis
    
    - DestinationTypes = GetValidDestinations(format)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ char * format }
         @cell{ I }
         @cell{ Name of the datalog format such as "ASCII" or "STDFV4" }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ Any combination of #DestinationTypes  }
      @endrow
    @endtable
    @par Description
              
    Returns the output type (ASCII or BINARY) for the named format.
              
    @par Context
              
    Used to enable or mask Destination fields in Datalog setup menu.
              
    */
    virtual DestinationTypes GetValidDestinations(const char *format) const;
 /** @cond OMIT */
    class BaseMethodCallback
    {
    public:
    /**
    @par Synopsis
    
    - dataRecord = Execute(DatalogBaseUserData *)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ DatalogBaseUserData * }
         @cell{ I }
         @cell{ arg desc }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ DatalogData * arg desc }
      @endrow
    @endtable
    @par Description
              
    @par Context
              
    Only used in the setup of the datalogger.
              
    */
	virtual DatalogData *Execute(const DatalogBaseUserData *) = 0;
	virtual ~BaseMethodCallback() {}
    };

protected:
    //--1 Original MethodCallback:-------------------------------
    template <class Class> class MethodCallback : public BaseMethodCallback
    {
    public:
        typedef DatalogData *(Class::*Method)(const DatalogBaseUserData *);

        MethodCallback(Class *_classInstance, Method _method)
        {
            classInstance = _classInstance;
            method        = _method;
        }

        DatalogData *Execute(const DatalogBaseUserData *user_data = NULL)
        {
            return (classInstance->*method)(user_data);
        }

    private:
        Class *classInstance;
        Method method;
    };

    template <class Class> bool RegisterEvent(const char *eventType, DatalogData *(Class::*method)(const DatalogBaseUserData *))
    {
        Class *instance = dynamic_cast<Class *>(this);
        if (instance)
        {
            RegisterEvent(eventType, new MethodCallback<Class>(instance, method));
            return true;
        }
        else
            return false;	// How to handle errors ??
    }
    //--1 EndOriginal MethodCallback:-------------------------------

    //--2 New DlogDataObjCreator:-------------------------------
    template <class Parent, class DlogDataObject, class UserDataType> class DlogDataObjCreator : public BaseMethodCallback {
        Parent &m_parentInstance;
        const bool m_dataRequired;
    public:
    DlogDataObjCreator(Parent &parentInstance, bool dataRequired):
        m_parentInstance(parentInstance), m_dataRequired(dataRequired) {
        }

        DatalogData *Execute(const DatalogBaseUserData *user_data = NULL) {
            const UserDataType *requiredData = dynamic_cast<const UserDataType *>(user_data);
            if (requiredData || !m_dataRequired) {
                DlogDataObject *dlgData(new DlogDataObject(m_parentInstance, requiredData));
                dlgData->SetFinishTime(); // Finish time runs after collection is complete.
                return dlgData;
            }
            return 0;
        }
    };

    template <class Parent, class DlogDataObject, class UserDataType=DatalogBaseUserData> bool RegisterEvent(const char *eventType, bool dataRequired=false) {
        Parent *parentInstance = dynamic_cast<Parent *>(this);
        if (parentInstance) {
            RegisterEvent(eventType, new DlogDataObjCreator<Parent,DlogDataObject,UserDataType>(*parentInstance, dataRequired));
            return true;
        }
        else
            return false;	// How to handle errors ??
    }
    //--2 EndNew DlogDataObjCreator:-------------------------------

    //! Register Datalog Attribute
    virtual void RegisterAttribute(DatalogAttribute &attribute, const char *name, bool value = false);

private:
    DatalogMethod(const DatalogMethod &);
    DatalogMethod &operator=(const DatalogMethod &);

    void RegisterEvent(const char *eventType, BaseMethodCallback *callback);

    //! Internal object that does the real work
    UTLDatalogMethod *utlMethod;
    friend class ::UTLDatalogMethod;
/** @endcond */
/** @} */
};

// ***************************************************************************** 
// STDFV4 classes

/** @defgroup STDFV4DatalogMethodAPIs STDFV4 Datalog Method APIs
@ingroup DatalogSystem
@{

The STDF implementation includes a class per STDF record type, and
classes for setting up the data streams. The data for each record type
must be collected at the appropriate datalog event, using the
per-event-class constructor, and then formatted using the associated
class for each record type. */

/** @defgroup STDFV4DatalogBase STDFV4 Record Base APIs
@ingroup STDFV4DatalogMethodAPIs
@{
@par STDFV4_BaseRecord
            
STDFV4_BaseRecord is the parent class for all STDFV4 records. It is used to
have a single method for writing the records. The different record types are 
listed in enum #STDFV4_BaseRecord::RecordType.
*/
/** @brief Defines STDFV4 Datalog base record APIs, see @ref STDFV4DatalogMethodAPIs */
class STDFV4_BaseRecord {
public:
    enum RecordType {
        NO_RECORD_TYPE,
        V4_FAR,                                 ///< File Attributes Record
        V4_ATR,                                 ///< Audit Trail Record
        V4_MIR,                                 ///< Master Information Record
        V4_MRR,                                 ///< Master Results Record
        V4_PCR,                                 ///< Part Count Record
        V4_HBR,                                 ///< Hardware Bin Record
        V4_SBR,                                 ///< Software Bin Record
        V4_PMR,                                 ///< Pin Map Record
        V4_PGR,                                 ///< Pin Group Record
        V4_PLR,                                 ///< Pin List Record
        V4_RDR,                                 ///< Retest Data Record
        V4_SDR,                                 ///< Site Description Record
        V4_WIR,                                 ///< Wafer Information Record
        V4_WRR,                                 ///< Wafer Results Record
        V4_WCR,                                 ///< Wafer Configuration Record
        V4_PIR,                                 ///< Part Information Record
        V4_PRR,                                 ///< Part Results Record
        V4_TSR,                                 ///< Test Synopsis Record (Summary)
        V4_PTR,                                 ///< Parametric Test Record
        V4_MPR,                                 ///< Multiple-Result Parametric Record
        V4_FTR,                                 ///< Functional Record
        V4_BPS,                                 ///< Begin Program Section Record
        V4_EPS,                                 ///< End Program Section Record
        V4_GDR,                                 ///< Generic Data Record
        V4_DTR,                                 ///< Datalog Text Record
        V4_VUR,                                 ///< Version Update Record
        V4_PSR,                                 ///< Pattern Sequence Record
        V4_STR,                                 ///< Scan Test Record
        END_RECORD_TYPE
    };
    /**
    @par Synopsis
    
    - STDFV4_BaseRecord(type);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ #RecordType type }
         @cell{ I }
         @cell{ One of the #RecordType STDF record types }
      @endrow
    @endtable
    @par Description
    
    Constructor
              
    @par Context
              
    Only used in the setup of the STDF datalogger.
              
    */
    STDFV4_BaseRecord(RecordType type);
    /**
    @par Synopsis
    
    - STDFV4_<Record>();
    - STDFV4_<Record>(const STDFV4_<Record> &);
    - STDFV4_<Record> &operator = (const STDFV4_<Record> &);
    - ~STDFV4_<Record>();    

    @par Description

    Constructors based on an object of the same type, and destructor.

    @par Context
              
    Only used in the setup of the STDF datalogger.
              
    */
    STDFV4_BaseRecord(const STDFV4_BaseRecord &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_BaseRecord();

    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_BaseRecord &operator = (const STDFV4_BaseRecord &);
    /**
    @par Synopsis
    
    - type = GetType();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ #RecordType }
      @endrow
    @endtable
    @par Description
              
    Returns the STDF #RecordType for the class.
              
    @par Context
              
    Only used in the setup of the STDF datalogger.
              
    @par Restrictions
              
    No restrictions apply.
    */
    RecordType GetType() const;
protected:
    RecordType Type;
    LTXC::STDFv4::Record *Ptr;
private:
    STDFV4_BaseRecord();
    friend class ::utl_STDFV4Stream;
    friend class STDFV4Stream;
};
/** @} */
/** @defgroup STDFV4DatalogInit STDFV4 Initialization Records
@ingroup STDFV4DatalogMethodAPIs
@{
*/
// ***************************************************************************** 
// Initialization events
// ***************************************************************************** 
    // FAR, ATR, MIR, RDR, SDR, PMR, PGR, PLR, WCR
    // STDFV4 spec states the order at the beginning must be:
            // FAR
            // optional ATR/s
            // optional VUR (manditory for V4.2007)
            // MIR
            // optional RDR
            // optional SDR/s

// ******** FAR

/** @brief Defines STDFV4 Datalog FAR record APIs */
class STDFV4_FAR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_FAR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_FAR(const STDFV4_FAR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_FAR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_FAR &operator = (const STDFV4_FAR &);
private:
};

// ******** ATR

/** @brief Defines STDFV4 Datalog ATR record APIs */
class STDFV4_ATR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_ATR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_ATR(const STDFV4_ATR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_ATR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_ATR &operator = (const STDFV4_ATR &);

    /**
    @par Synopsis
    
    - SetInfo(command, mod_time = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &command }
         @cell{ I }
         @cell{ command variable }
      @endrow
      @startrow
         @cell{ FloatS &mod_time }
         @cell{ I }
         @cell{ mod_time variable }
      @endrow
    @endtable
    @par Description
              
    Used to set the ATR record command and mod_time variables.
              
    @par Context
              
    Only used in the setup of the STDF datalogger.
              
    */
    void SetInfo(const StringS &command,                           // Use UTL_VOID to reset parameter
                 const FloatS &mod_time = UTL_VOID);               // Will set mod_tim parameter
private:
};

// ******** VUR

/** @brief Defines STDFV4 Datalog Version Update record APIs */
class STDFV4_VUR : public STDFV4_BaseRecord {
public:
    enum FileRev {
        V4_STANDARD = 0,						// original STDF V4
        V4_SCAN = 1,							// 2007.1 Scan
        V4_MEMORY = 2,							// 2010.1 Memory
        V4_SCAN_MEM = (V4_SCAN | V4_MEMORY)
    };
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_VUR(FileRev rev = V4_STANDARD);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_VUR(const STDFV4_VUR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_VUR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_VUR &operator = (const STDFV4_VUR &);
private:
};

// ******** MIR

/** @brief Defines STDFV4 Datalog MIR record APIs */
class STDFV4_MIR : public STDFV4_BaseRecord {
public:
    enum MIR_Field {
        LOT_ID,
        PART_TYPE,
        NODE_NAME,
        TESTER_TYPE,
        JOB_NAME,
        JOB_REVISION,
        SUBLOT_ID,
        OPERATOR_NAME,
        EXEC_TYPE,
        EXEC_VERSION,
        TEST_CODE,
        TEST_TEMP,
        USER_TEXT,
        AUX_FILE,
        PACKAGE_TYPE,
        FAMILY_ID,
        DATE_CODE,
        FACILITY_ID,
        FLOOR_ID,
        PROCESS_ID,
        OPERATION_FREQ,
        SPEC_NAME,
        SPEC_VERSION,
        FLOW_ID,
        SETUP_ID,
        DESIGN_REV,
        ENG_LOT_ID,
        ROM_CODE,
        TESTER_SN,
        SUPERVISOR,
	MAX_MIR_FIELDS
    };
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_MIR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_MIR(const STDFV4_MIR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_MIR();

    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_MIR &operator = (const STDFV4_MIR &);

    /**
    @par Synopsis
    
    - Reset();
    
    @par Description
    
    Put object back to the initial condition.
              
    @par Context
              
    Only used in the setup of the STDF datalogger.
              
    */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetInfo(setup_time, start_time, station_num = 1);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FloatS &setup_time }
         @cell{ I }
         @cell{ MIR setup_t value }
      @endrow
      @startrow
         @cell{ FloatS &start_time }
         @cell{ I }
         @cell{ MIR start_t value }
      @endrow
      @startrow
         @cell{ int station_num }
         @cell{ I }
         @cell{ MIR stat_num value (head number) }
      @endrow
    @endtable
    @par Description
              
    Sets information fields in the MIR record.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    MIR.SetInfo(GetDlogTime(), GetDlogTime());
    @endcode
            
    @sa
    - SetCodes()
    - SetField()
    - SetBurnInTime()
    */
    void SetInfo(const FloatS &setup_time,                         // Will set setup_t parameter, expects clock seconds
                 const FloatS &start_time,                         // Will set start_t parameter, expects clock seconds
                 int station_num = 1);                             // Will set stat_num parameter
    /**
    @par Synopsis
    
    - SetCodes(mode_code = ' ', retest_code = ' ', prot_code = ' ', com_code = ' ');
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ char mode_code }
         @cell{ I }
         @cell{ Value for MIR code mode_cod }
      @endrow
      @startrow
         @cell{ char retest_code }
         @cell{ I }
         @cell{ Value for MIR code rtst_cod }
      @endrow
      @startrow
         @cell{ char prot_code }
         @cell{ I }
         @cell{ Value for MIR code prot_cod }
      @endrow
      @startrow
         @cell{ char com_code }
         @cell{ I }
         @cell{ Value for MIR code cmod_cod }
      @endrow
    @endtable
    @par Description
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ mode_code }
         @cell{ sets mode_cod parameter }
      @endrow
      @startrow
         @cell{ retest_code }
         @cell{ sets rtst_cod parameter }
      @endrow
      @startrow
         @cell{ prot_code }
         @cell{ sets prot_cod parameter }
      @endrow
      @startrow
         @cell{ com_code }
         @cell{ sets cmod_cod parameter }
      @endrow
    @endtable
    @par Context
              
    Sets MIR record variables.
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
MIR.SetCodes(GetCode("TestMode"), GetCode("LotStatus"), GetCode("ProtectionCode"), GetCode("CommandMode"));    
    @endcode
    @par See also
    -  SetInfo()
    - SetField()
    - SetBurnInTime()
    */
    void SetCodes(char mode_code = ' ',                            // Will set mode_cod parameter
                  char retest_code = ' ',                          // Will set rtst_cod parameter
                  char prot_code = ' ',                            // Will set prot_cod parameter
                  char com_code = ' ');                            // Will set cmod_cod parameter
    /**
    @par Synopsis
    
    - SetBurnInTime(burn_in_time);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FloatS &burn_in_time }
         @cell{ I }
         @cell{ Set MIR value for burn_tim }
      @endrow
    @endtable
    @par Description
    
    Sets the MIR burn_tim burn-in time variable.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
MIR.SetBurnInTime(FloatS(atoi((const char *)TestProg.GetLotInfo("BurnInTime"))));    
    @endcode
    @par See also
    - SetCodes() 
    - SetInfo()
    - SetField()
    */
    void SetBurnInTime(const FloatS &burn_in_time);                // Will set burn_tim parameter
    /**
    @par Synopsis
    
    - SetField(which, str);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ #MIR_Field which }
         @cell{ I }
         @cell{ one of #MIR_Field }
      @endrow
      @startrow
         @cell{ StringS &str }
         @cell{ I }
         @cell{ Value to set the field to. }
      @endrow
    @endtable
    @par Description
              
    Sets the value of the specified #MIR_Field.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
MIR.SetField(STDFV4_MIR::JOB_NAME, TestProg.GetLotInfo("ProgramName"));
MIR.SetField(STDFV4_MIR::JOB_REVISION, TestProg.GetLotInfo("FileNameRev"));
MIR.SetField(STDFV4_MIR::SUBLOT_ID, TestProg.GetLotInfo("SubLotID"));
MIR.SetField(STDFV4_MIR::OPERATOR_NAME, TestProg.GetLotInfo("OperatorID"));
    @endcode
    @par See also
    - SetCodes() 
    - SetInfo()
    -  SetBurnInTime()
    */
    void SetField(MIR_Field which,                                 // See MIR_Fields enum above
                  const StringS &str);                             // Will set parameter identified by which
private:
};
// ******** RDR
/** @brief Defines STDFV4 Datalog RDR record APIs */
class STDFV4_RDR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_RDR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_RDR(const STDFV4_RDR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_RDR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_RDR &operator = (const STDFV4_RDR &);

    /**
    @par Synopsis
    
    - SetHWBins(hwbins = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ const IntS1D &hwbins }
         @cell{ I }
         @cell{ Sets the RDR retest bin array }
      @endrow
    @endtable
    @par Description
              
    Sets the RDR retest bin array with specified Hardware Bin numbers.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetHWBins(const IntS1D &bins = UTL_VOID);                // num_bins inferred from array size
    
    /**
    @par Synopsis
    
    - SetBins(bins = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ const ObjectS1D &bins }
         @cell{ I }
         @cell{ Sets the RDR retest bin array }
      @endrow
    @endtable
    @par Description
              
    Sets the RDR retest bin array with Hardware bins read from specified Bin objects.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetBins(const ObjectS1D &bins = UTL_VOID);                // num_bins inferred from array size
    
private:
};
// ******** SDR
/** @brief Defines STDFV4 Datalog SDR record APIs */
class STDFV4_SDR : public STDFV4_BaseRecord {
public:
    enum SDR_Fields {
        HANDLER,
        PROBE_CARD,
        LOAD_BOARD,
        DIB_BOARD,
        CABLE,
        CONTACTOR,
        LASER,
        EXTRA_EQUIP
    };
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_SDR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_SDR(const STDFV4_SDR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_SDR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_SDR &operator = (const STDFV4_SDR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetHeadNumber(num);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ int num }
         @cell{ I }
         @cell{ SDR head_num }
      @endrow
    @endtable
    @par Description
    
    Sets the SDR head number value.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetHeadNumber(int num);                                   // Defaults to one
    /**
    @par Synopsis
    
    - SetSiteInfo(group_num, sites);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ int group_num }
         @cell{ I }
         @cell{ sets site_grp parameter }
      @endrow
      @startrow
         @cell{ Sites &sites }
         @cell{ I }
         @cell{ sets site_cnt and site_num parameters }
      @endrow
    @endtable
    @par Description
              
    Sets site info in the SDR.
              
    @par Context
              
    Sets the SDR site information fields.
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
           
    @code
SDR.SetSiteInfo(1, LoadedSites);    
    @endcode
    @par See also
    - SetField() 
    */
    void SetSiteInfo(int group_num,                                // Will set site_grp parameter
                     const Sites &sites);                          // Will set site_cnt and site_num parameters
    /**
    @par Synopsis
    
    - SetField(which, type, id);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ #SDR_Fields which }
         @cell{ I }
         @cell{ One of #SDR_Fields to say which field }
      @endrow
      @startrow
         @cell{ StringS &type }
         @cell{ I }
         @cell{ Type for this field }
      @endrow
      @startrow
         @cell{ StringS &id }
         @cell{ I }
         @cell{ Identifier for this field }
      @endrow
    @endtable
    @par Description
              
    Sets the SDR record information for fileds which include both a type and
    an identifier.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
SDR.SetSiteInfo(1, LoadedSites);
SDR.SetField(STDFV4_SDR::HANDLER, TestProg.GetLotInfo("HandlerType"), TestProg.GetLotInfo("PHID"));
SDR.SetField(STDFV4_SDR::PROBE_CARD, TestProg.GetLotInfo("CardType"), TestProg.GetLotInfo("CardID"));
    @endcode
    */
    void SetField(SDR_Fields which,                                // See SDR_Fields enum above
                  const StringS &type,                             // Will set _typ parameter for which
                  const StringS &id);                              // Will set _id parameter for which
private:
};
// ******** PMR 
/** @brief Defines STDFV4 Datalog PMR record APIs */
class STDFV4_PMR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PMR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PMR(const STDFV4_PMR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_PMR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PMR &operator = (const STDFV4_PMR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetInfo(index, type, chan_name, physical_name, logical_name = UTL_VOID, site = SITE_1, test_head = 1);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ unsigned int index }
         @cell{ I }
         @cell{ Value for PMR pmr_indx }
      @endrow
      @startrow
         @cell{ unsigned int type }
         @cell{ I }
         @cell{ Value for PMR chan_typ }
      @endrow
      @startrow
         @cell{ StringS &chan_name }
         @cell{ I }
         @cell{ Value for PMR chan_nam }
      @endrow
      @startrow
         @cell{ StringS &physical_nam }
         @cell{ I }
         @cell{ Value for PMR phy_nam }
      @endrow
      @startrow
         @cell{ StringS &logical_name }
         @cell{ I }
         @cell{ Value for PMR log_nam }
      @endrow
      @startrow
         @cell{ SITE site }
         @cell{ I }
         @cell{ Value for site }
      @endrow
      @startrow
         @cell{ unsigned int test_head }
         @cell{ I }
         @cell{ Value for PMR head_num }
      @endrow
    @endtable
    @par Description
              
    Sets the data for the PMR records.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Restrictions
              
    No restrictions apply.
    */
    void SetInfo(unsigned int index,                               // Will set pmr_indx parameter
                 unsigned int type,                                // Tester specific channel type
                 const StringS &chan_name,                         // Will set chan_nam parameter
                 const StringS &physical_name,                     // Will set phy_nam parameter
                 const StringS &logical_name = UTL_VOID,           // Will set log_nam parameter
                 SITE site = SITE_1,                               // Default to site 1
                 unsigned int test_head = 1);                      // Default to test head 1
private:
};
// ******** PGR 

/** @brief Defines STDFV4 Datalog PGR record APIs */
class STDFV4_PGR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PGR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PGR(const STDFV4_PGR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_PGR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PGR &operator = (const STDFV4_PGR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetInfo(index, name, pins);
    - SetInfo(pins);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ int index }
         @cell{ I }
         @cell{ Value for the PGR grp_indx }
      @endrow
      @startrow
         @cell{ StringS &name }
         @cell{ I }
         @cell{ Value for the PGR grp_name }
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ Pins in this group. }
      @endrow
    @endtable
    @par Description
              
    Sets the PGR record info. The second signature gets the ID, name,
	and content from the PinML.

    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetInfo(unsigned int index,                               // Will set grp_indx parameter
                 const StringS &name,                              // Will set grp_nam parameter
                 const PinML &pins);                               // Will set indx_cnt and pmr_indx fields
    /** See @ref SetInfo() */
    void SetInfo(const PinML &pins);                               // Will get ID, name, and content from PinML
private:
    PinML Pins;
    friend class STDFV4Stream;
};
// ******** PLR 

/** @brief Defines STDFV4 Datalog PLR record APIs */
class STDFV4_PLR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PLR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PLR(const STDFV4_PLR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_PLR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PLR &operator = (const STDFV4_PLR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
private:
};
// ******** WCR 

/** @brief Defines STDFV4 Datalog WCR record APIs */
class STDFV4_WCR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_WCR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_WCR(const STDFV4_WCR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_WCR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_WCR &operator = (const STDFV4_WCR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetInfo(units, size, height, width, orientation, x_positive, y_positive, center_x = UTL_VOID, center_y = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ unsigned int units }
         @cell{ I }
         @cell{ 0\, 1\, 2\, 3\, or 4\, the value for the WCR wf_units }
      @endrow
      @startrow
         @cell{ FloatS &size }
         @cell{ I }
         @cell{ The value of the WCR wafr_siz }
      @endrow
      @startrow
         @cell{ FloatS &height }
         @cell{ I }
         @cell{ The value of the WCR die_ht }
      @endrow
      @startrow
         @cell{ FloatS &width }
         @cell{ I }
         @cell{ The value of the WCR die_wid }
      @endrow
      @startrow
         @cell{ char orientation }
         @cell{ I }
         @cell{ 'U'\, 'D'\, 'L'\, 'R'\, or ' ' (space)\, the value for the WCR wf_flat }
      @endrow
      @startrow
         @cell{ char x_positive }
         @cell{ I }
         @cell{ 'L'\, 'R'\, or ' ' (space)\, the value for the WCR pos_x }
      @endrow
      @startrow
         @cell{ char y_positive }
         @cell{ I }
         @cell{ 'U'\, 'D'\, or ' ' (space)\, the value for the WCR pos_y }
      @endrow
      @startrow
         @cell{ IntS &center_x }
         @cell{ I }
         @cell{ The value of the WCR center_x }
      @endrow
      @startrow
         @cell{ IntS &center_y }
         @cell{ I }
         @cell{ The value of the WCR center_y }
      @endrow
    @endtable
    @par Description
              
    Sets the WCR fields.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ units }
         @cell{ One of:
                - 0: unknown
                - 1: inches
                - 2: centimeters
                - 3: millimeters
                - 4: mils }
      @endrow
      @startrow
         @cell{ size }
         @cell{ set wafr_siz parameter }
      @endrow
      @startrow
         @cell{ height }
         @cell{ set die_ht parameter }
      @endrow
      @startrow
         @cell{ width }
         @cell{ set die_wid parameter }
      @endrow
      @startrow
         @cell{ orientation }
         @cell{ The value for the WCR wf_flat\, one of:
                - 'U' - up
                - 'D' - down
                - 'L' - left
                - 'R' - right
                - ' ' (space) - unknown }
      @endrow
      @startrow
         @cell{ x_positive }
         @cell{ The value for the WCR pos_x, one of: 
                - 'L' - left
                - 'R' - right
                - ' ' (space) - unknown}
      @endrow
      @startrow
         @cell{ y_positive }
         @cell{ The value for the WCR pos_y, one of:
                - 'U' - up
                - 'D' - down
                - ' ' (space) - unknown }
      @endrow
      @startrow
         @cell{ center_x }
         @cell{ set center_x parameter }
      @endrow
      @startrow
         @cell{ center_y }
         @cell{ set center_y parameter }
      @endrow
    @endtable
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
WCR.SetInfo(w_units, w_size, w_height, w_width, flat, inc_x, inc_y, center_x, center_y);
    @endcode
    */
    void SetInfo(unsigned int units,                               // 0: unknown, 1: inches, 2: centimeters, 3: millimeters, 4: mils
                 const FloatS &size,                               // Will set wafr_siz parameter
                 const FloatS &height,                             // Will set die_ht parameter
                 const FloatS &width,                              // Will set die_wid parameter
                 char orientation,                                 // 'U', 'D', 'L', 'R', or ' ' (space)
                 char x_positive,                                  // 'L', 'R', or ' ' (space)
                 char y_positive,                                  // 'U', 'D', or ' ' (space)
                 const IntS &center_x = UTL_VOID,                  // Will set center_x parameter
                 const IntS &center_y = UTL_VOID);                 // Will set center_y parameter
private:
};
/** @} */

/** @defgroup STDFV4DatalogGroup STDFV4 Grouping Records
@ingroup STDFV4DatalogMethodAPIs
@{
*/
// ***************************************************************************** 
// Grouping events
// ***************************************************************************** 
    // WIR, WRR, PIR, PRR, BPS, EPS, PSR

// ******** WIR 

/** @brief Defines STDFV4 Datalog WIR record APIs */
class STDFV4_WIR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_WIR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_WIR(const STDFV4_WIR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_WIR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_WIR &operator = (const STDFV4_WIR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetInfo(start_time, wafer_id = UTL_VOID, test_head = 1, site_group = 255);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FloatS &start_time }
         @cell{ I }
         @cell{ Sets the WIR value start_t }
      @endrow
      @startrow
         @cell{ StringS &wafer_id }
         @cell{ I }
         @cell{ Sets the WIR value wafer_id }
      @endrow
      @startrow
         @cell{ unsigned int test_head }
         @cell{ I }
         @cell{ Sets the WIR value head_num }
      @endrow
      @startrow
         @cell{ unsigned int site_group }
         @cell{ I }
         @cell{ Sets the WIR value site_grp\, 255 for all sites\, see STDFV4_SDR }
      @endrow
    @endtable
    @par Description
    
    Sets values for the WIR record
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    WIR.SetInfo(DlogTime, WaferID);
    @endcode
    */
    void SetInfo(const FloatS &start_time,                         // Will program start_t parameter
                 const StringS &wafer_id = UTL_VOID,               // Will program wafer_id parameter
                 unsigned int test_head = 1,                       // Will program head_num parameter
                 unsigned int site_group = 255);                   // Will program site_grp, 255 for all sites, see SDR
private:
};

// ******** WRR

/** @brief Defines STDFV4 Datalog WRR record APIs */
class STDFV4_WRR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_WRR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_WRR(const STDFV4_WRR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_WRR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_WRR &operator = (const STDFV4_WRR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetCounts(part_count, passing_count, funct_count = UTL_VOID, retest_count = UTL_VOID, abort_count = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ UnsignedS &part_count }
         @cell{ I }
         @cell{ Sets WRR value part_cnt }
      @endrow
      @startrow
         @cell{ UnsignedS &passing_count }
         @cell{ I }
         @cell{ Sets WRR value good_cnt }
      @endrow
      @startrow
         @cell{ UnsignedS &funct_count }
         @cell{ I }
         @cell{ Sets WRR value func_cnt }
      @endrow
      @startrow
         @cell{ UnsignedS &retest_count }
         @cell{ I }
         @cell{ Sets WRR value rtst_cnt }
      @endrow
      @startrow
         @cell{ UnsignedS &abort_count }
         @cell{ I }
         @cell{ Sets WRR value abrt_cnt }
      @endrow
    @endtable
    @par Description
              
    Sets count values for the WRR record.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
WRR.SetCounts(WaferInfo.NumTested, WaferInfo.NumPasses, UTL_VOID, WaferInfo.NumRetested);    
    @endcode
    @par See also
    - SetIDs()
    - SetInfo()
    */
    void SetCounts(const UnsignedS &part_count,                    // Will set part_cnt parameter
                   const UnsignedS &passing_count,                 // Will set good_cnt parameter
                   const UnsignedS &funct_count = UTL_VOID,        // Will set func_cnt parameter
                   const UnsignedS &retest_count = UTL_VOID,       // Will set rtst_cnt parameter
                   const UnsignedS &abort_count = UTL_VOID);       // Will set abrt_cnt parameter
    /**
    @par Synopsis
    
    - SetIDs(wafer_id, fab_id = UTL_VOID, frame_id = UTL_VOID, mask_id = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &wafer_id }
         @cell{ I }
         @cell{ Sets WRR wafer_id }
      @endrow
      @startrow
         @cell{ StringS &fab_id }
         @cell{ I }
         @cell{Sets WRR fabwf_id }
      @endrow
      @startrow
         @cell{ StringS &frame_id }
         @cell{ I }
         @cell{ Sets WRR frame_id }
      @endrow
      @startrow
         @cell{ StringS &mask_id }
         @cell{ I }
         @cell{ Sets WRR mask_id }
      @endrow
    @endtable
    @par Description
              
    Sets ID fields for the WRR record.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
WRR.SetIDs(WaferInfo.WaferID, TestProg.GetLotInfo("FabWaferID"), TestProg.GetLotInfo("FabWaferFrame"), TestProg.GetLotInfo("WaferMask"));    
    @endcode
    @par See also
    - SetCounts() 
    - SetInfo()
    */
    void SetIDs(const StringS &wafer_id,                           // Will set wafer_id parameter
                const StringS &fab_id = UTL_VOID,                  // Will set fabwf_id parameter
                const StringS &frame_id = UTL_VOID,                // Will set frame_id parameter
                const StringS &mask_id = UTL_VOID);                // Will set mask_id parameter
    /**
    @par Synopsis
    
    - SetInfo(finish_time, user_desc = UTL_VOID, exec_desc = UTL_VOID, test_head = 1, site_group = 255);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FloatS &finish_time }
         @cell{ I }
         @cell{ set finish_t parameter }
      @endrow
      @startrow
         @cell{ StringS &user_desc }
         @cell{ I }
         @cell{ set usr_desc parameter }
      @endrow
      @startrow
         @cell{ StringS &exec_desc }
         @cell{ I }
         @cell{ set exc_desc parameter }
      @endrow
      @startrow
         @cell{ unsigned int test_head }
         @cell{ I }
         @cell{ set head_num parameter }
      @endrow
      @startrow
         @cell{ unsigned int site_group }
         @cell{ I }
         @cell{ set site_grp\, 255 for all sites\, see STDFV4_SDR }
      @endrow
    @endtable
    @par Description
              
    Set fields in the WRR record
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
WRR.SetInfo(GetFinishTime(), TestProg.GetLotInfo("WaferUserDesc"), TestProg.GetLotInfo("ExecDescription"));    
    @endcode
    @par See also
    - SetCounts() 
    - SetIDs()
    */
    void SetInfo(const FloatS &finish_time,                     // Will set finish_t parameter
                 const StringS &user_desc = UTL_VOID,              // Will set usr_desc parameter
                 const StringS &exec_desc = UTL_VOID,              // Will set exc_desc parameter
                 unsigned int test_head = 1,                       // Will program head_num parameter
                 unsigned int site_group = 255);                   // Will program site_grp, 255 for all sites, see SDR
private:
};

// ******** PIR

/** @brief Defines STDFV4 Datalog PIR record APIs */
class STDFV4_PIR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PIR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PIR(const STDFV4_PIR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_PIR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PIR &operator = (const STDFV4_PIR &);

    /**
    @par Synopsis
    
    - SetInfo(site = SITE_1, test_head = 1);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SITE site }
         @cell{ I }
         @cell{ programs the site_num parameter }
      @endrow
      @startrow
         @cell{ unsigned int test_head }
         @cell{ I }
         @cell{ programs the head_num parameter }
      @endrow
    @endtable
    @par Description
              
    Sets info in the PIR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
		for (SiteIter s1 = SelSites.Begin(); !s1.End(); ++s1) {
			PIR.SetInfo(*s1);
			STDF.Write(PIR);
		}    
    @endcode
    */
    void SetInfo(SITE site = SITE_1,                               // Will program site_num parameter
                 unsigned int test_head = 1);                      // Will program head_num parameter
private:
};
// ******** PRR

/** @brief Defines STDFV4 Datalog PRR record APIs */
class STDFV4_PRR : public STDFV4_BaseRecord {
public:
    enum PRR_RetestMode {
        NEW_PART,                                                  // new part in socket or on die
        REPACE_ON_WAFER,                                           // retest of previous same site, head, and wafer coords
        REPLACE                                                    // retest of previous same site and head
    };
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PRR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PRR(const STDFV4_PRR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_PRR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PRR &operator = (const STDFV4_PRR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetResult(good_result, part_passed, retest = NEW_PART, site = SITE_1, test_head = 1);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ bool good_result }
         @cell{ I }
         @cell{ set/reset abnormal end and results valid flags }
      @endrow
      @startrow
         @cell{ bool part_passed }
         @cell{ I }
         @cell{ set/reset P/F and result valid flags }
      @endrow
      @startrow
         @cell{ PRR_RetestMode retest }
         @cell{ I }
         @cell{ set/reset retest flags }
      @endrow
      @startrow
         @cell{ SITE site }
         @cell{ I }
         @cell{ programs the site_num parameter }
      @endrow
      @startrow
         @cell{ unsigned int test_head }
         @cell{ I }
         @cell{ programs the head_num parameter }
      @endrow
    @endtable
    @par Description
              
    Sets the result values in the PRR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    PRR.SetResult(EOT.Results[*s1] == UTL_VOID ? false : true, EOT.Results[*s1], EOT.Retest ? STDFV4_PRR::REPLACE : STDFV4_PRR::NEW_PART, *s1);
    @endcode
    @par See also
    - SetInfo() 
    */
    void SetResult(bool good_result,                               // Will set/reset abnormal end and results valid flags
                   bool part_passed,                               // Will set/reset P/F and result valid flags
                   PRR_RetestMode retest = NEW_PART,               // Will set/reset retest flags
                   SITE site = SITE_1,                             // Will program site_num parameter
                   unsigned int test_head = 1);                    // Will program head_num parameter
    /**
    @par Synopsis
    
    - SetInfo(test_time, num_tested, hw_bin_num = UTL_VOID, sw_bin_num = UTL_VOID, part_id = UTL_VOID, part_text = UTL_VOID, x_coord = UTL_VOID, y_coord = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FloatS &test_time }
         @cell{ I }
         @cell{ programs the test_t parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &num_tested }
         @cell{ I }
         @cell{ programs the num_test parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &hw_bin_num }
         @cell{ I }
         @cell{ programs the hard_bin parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &sw_bin_num }
         @cell{ I }
         @cell{ programs the soft_bin parameter }
      @endrow
      @startrow
         @cell{ StringS &part_id }
         @cell{ I }
         @cell{ programs the part_id parameter }
      @endrow
      @startrow
         @cell{ StringS &part_text }
         @cell{ I }
         @cell{ programs the part_txt parameter }
      @endrow
      @startrow
         @cell{ IntS &x_coord }
         @cell{ I }
         @cell{ programs the x_coord parameter }
      @endrow
      @startrow
         @cell{ IntS &y_coord }
         @cell{ I }
         @cell{ programs the y_coord parameter }
      @endrow
    @endtable
    @par Description
              
    Programs fields in the PRR records.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
PRR.SetInfo(EOT.TestTimes[*s1], GetNumTestsExecuted(*s1), EOT.HardwareBinNumbers[*s1], EOT.SoftwareBinNumbers[*s1],
	        SNStr, EOT.PartTexts[*s1], EOT.XCoord[*s1], EOT.YCoord[*s1]);
    @endcode
    @par See also
    - SetResult()
    */
     void SetInfo(const FloatS &test_time,                         // Will program test_t parameter
                  const UnsignedS &num_tested,                     // Will program num_test parameter
                  const UnsignedS &hw_bin_num = UTL_VOID,          // Will program hard_bin parameter              
                  const UnsignedS &sw_bin_num = UTL_VOID,          // Will program soft_bin parameter              
                  const StringS &part_id = UTL_VOID,               // Will program part_id parameter              
                  const StringS &part_text = UTL_VOID,             // Will program part_txt parameter              
                  const IntS &x_coord = UTL_VOID,                  // Will program x_coord parameter              
                  const IntS &y_coord = UTL_VOID);                 // Will program y_coord parameter              
    /**
    @par Synopsis
    
    - SetPartFix(info = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{  BasicVar &info }
         @cell{ I }
         @cell{ Value for the PRR part_fix field }
      @endrow
    @endtable
    @par Description
              
    Sets the value for the PRR part_fix field.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Restrictions
              
    The info must resolve to FloatS, FloatS1D, IntS, IntS1D, UnsignedS,
    UnsignedS1D, or StringS.
              
    */
     void SetPartFix(const BasicVar &info = UTL_VOID);             // Must resolve to FloatS, FloatS1D, IntS, IntS1D, UnsignedS, UnsignedS1D, or StringS 
private:
};
// ******** BPS

/** @brief Defines STDFV4 Datalog BPS record APIs */
class STDFV4_BPS : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_BPS();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_BPS(const STDFV4_BPS &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_BPS();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_BPS &operator = (const STDFV4_BPS &);

    /**
    @par Synopsis
    
    - SetInfo(seq_name = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &seq_name }
         @cell{ I }
         @cell{ programs the BPS seq_name parameter }
      @endrow
    @endtable
    @par Description
    
    Sets the BPS seq_name parameter.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetInfo(const StringS &seq_name = UTL_VOID);              // Will program seq_name parameter
private:
};
// ******** EPS

/** @brief Defines STDFV4 Datalog EPS record APIs */
class STDFV4_EPS : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_EPS();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_EPS(const STDFV4_EPS &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_EPS();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_EPS &operator = (const STDFV4_EPS &);
private:
};
// ******** PSR

/** @brief Defines STDFV4 Datalog Pattern Sequence record APIs */
class STDFV4_PSR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
	STDFV4_PSR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
	STDFV4_PSR(const STDFV4_PSR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
	~STDFV4_PSR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PSR &operator = (const STDFV4_PSR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
	void SetTestSequence(const StringS &name);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
	void SetPatternInfo(const StringS1D &patterns, const UnsignedS1D &counts);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    static int FindTestSequence(const StringS &name);
private:
};
/** @} */

/** @defgroup STDFV4DatalogApp STDFV4 Application Level Records
@ingroup STDFV4DatalogMethodAPIs
@{
*/
// ***************************************************************************** 
// Application level events
// ***************************************************************************** 
    // PTR, MPR, FTR, STR, DTR, GDR

/** @brief Defines STDFV4 Datalog PTR record APIs */
class STDFV4_PTR : public STDFV4_BaseRecord {
public:
    enum PTR_TestFlag {
        ALARM_DETECTED    = 0x01,
        PTR_TF_BIT1       = 0x02,
        RESULT_UNRELIABLE = 0x04,
        TIMEOUT_OCCURRED  = 0x08,
        TEST_NOT_EXECUTED = 0x10,
        TEST_ABORTED      = 0x20,
        NO_PASS_FAIL      = 0x40,
        TEST_FAILED       = 0x80
    };
    enum PTR_ParmFlag {
        SCALE_ERROR       = 0x01,
        DRIFT_ERROR       = 0x02,
        OSC_DETECT        = 0x04,
        MEAS_GT_HI_LIMIT  = 0x08,
        MEAS_LT_LO_LIMIT  = 0x10,
        PASS_ALT_LIMITS   = 0x20,
        MEAS_EQ_LO_LIMIT  = 0x40,
        MEAS_EQ_HI_LIMIT  = 0x80
    };
    enum PTR_OptFlag {
        RES_SCAL_INVALID   = 0,
        PTR_OF_BIT1        = 1,
        NO_LO_SPEC_LIMIT   = 2,
        NO_HI_SPEC_LIMIT   = 3,
        LO_LIMIT_INVALID   = 4,
        HI_LIMIT_INVALID   = 5,
        NO_LO_LIMIT        = 6,
        NO_HI_LIMIT        = 7
    };
    enum PTR_Limit {
        PTR_LO_LIMIT,
        PTR_HI_LIMIT
    };
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PTR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PTR(const STDFV4_PTR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_PTR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PTR &operator = (const STDFV4_PTR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetInfo(testid, test_text, alarm = UTL_VOID); 
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ unsigned int testid }
         @cell{ I }
         @cell{ Absolute test number }
      @endrow
      @startrow
         @cell{ StringS &test_text }
         @cell{ I }
         @cell{ System software will fill this out if not supplied }
      @endrow
      @startrow
         @cell{ StringS &alarm }
         @cell{ I }
         @cell{ Will set alarm_id and update flags }
      @endrow
    @endtable
    @par Description
              
    Sets certain fields in the PTR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    PTR.SetInfo(PData.GetTestID(), tdesc);
    @endcode
    */
    void SetInfo(unsigned int testid,                              // Absolute test number
                 const StringS &test_text,                         // System software will fill this out if not supplied
                 const StringS &alarm = UTL_VOID);                 // Will set alarm_id and update flags
    /**
    @par Synopsis
    
    - SetContext(site = SITE_1, test_head = 1);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SITE site }
         @cell{ I }
         @cell{ PTR value for site_num, defaults to site 1 }
      @endrow
      @startrow
         @cell{ unsigned int test_head }
         @cell{ I }
         @cell{ PTR value for head_num, defaults to head 1 }
      @endrow
    @endtable
    @par Description
              
    Sets head and site fields in the PTR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    PTR.SetContext(site);
    @endcode
    */
    void SetContext(SITE site = SITE_1,                            // Defaults to site 1
                    unsigned int test_head = 1);                   // Defaults to head 1
    /**
    @par Synopsis
    
    - SetResult(result, value, scale = UTL_VOID, format = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ TMResultS &result }
         @cell{ I }
         @cell{ Test result }
      @endrow
      @startrow
         @cell{ BasicVar &value }
         @cell{ I }
         @cell{ result parameter: FloatS\, IntS\, or UnsignedS. Will update flag }
      @endrow
      @startrow
         @cell{ FloatS &scale }
         @cell{ I }
         @cell{ res_scal param. Will update flags }
      @endrow
      @startrow
         @cell{ StringS &format }
         @cell{ I }
         @cell{ c_resfmt param. Will update flags }
      @endrow
    @endtable
    @par Description
              
    Sets the results fields in the PTR
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    PTR.SetResult(Res[site], TV, real_scale, fmt);
    @endcode
    */
    void SetResult(const TMResultS &result,                        // Test result
                   const BasicVar &value,                          // result parameter: FloatS, IntS, or UnsignedS. Will update flags
                   const FloatS &scale = UTL_VOID,                 // res_scal param. Will update flags
                   const StringS &format = UTL_VOID);              // c_resfmt param. Will update flags
    /**
    @par Synopsis
    
    - SetLimit(which, value, scale = UTL_VOID, format = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ #PTR_Limit which }
         @cell{ I }
         @cell{ #PTR_LO_LIMIT or #PTR_HI_LIMIT }
      @endrow
      @startrow
         @cell{ BasicVar &value }
         @cell{ I }
         @cell{ lo_limit or hi_limit: FloatS\, IntS\, or UnsignedS. Will update flags }
      @endrow
      @startrow
         @cell{ FloatS &scale }
         @cell{ I }
         @cell{ llm_scal or hlm_scal. Will update flags }
      @endrow
      @startrow
         @cell{ StringS &format }
         @cell{ I }
         @cell{ c_resfmt param. Will update flags }
      @endrow
    @endtable
    @par Description
              
    Used to set the limits fields in the PTR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
PTR.SetLimit(STDFV4_PTR::PTR_LO_LIMIT, LL, real_scale, fmt);
PTR.SetLimit(STDFV4_PTR::PTR_HI_LIMIT, HL, real_scale, fmt);
    @endcode
    */
    void SetLimit(PTR_Limit which,                                 // see PTR_Limit enum above
                  const BasicVar &value,                           // lo_limit or hi_limit: FloatS, IntS, or UnsignedS. Will update flags
                  const FloatS &scale = UTL_VOID,                  // llm_scal or hlm_scal. Will update flags
                  const StringS &format = UTL_VOID);               // c_llmfmt chlmfmt. Wlil update flags
    /**
    @par Synopsis
    
    - SetUnits(units);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &units }
         @cell{ I }
         @cell{ set units and update flags }
      @endrow
    @endtable
    @par Description
              
    Sets the units field in the PTR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    PTR.SetUnits(real_units);
    @endcode
    */
    void SetUnits(const StringS &units);                                // Will set units and update flags
    /**
    @par Synopsis
    
    - SetSpecs(lo_spec = UTL_VOID, hi_spec = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BasicVar &lo_spec }
         @cell{ I }
         @cell{ FloatS\, IntS\, or UnsignedS }
      @endrow
      @startrow
         @cell{ BasicVar &hi_spec }
         @cell{ I }
         @cell{ FloatS\, IntS\, or UnsignedS }
      @endrow
    @endtable
    @par Description
              
    Sets the lo_spec and hi_spec fields in the PTR.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ lo_spec }
         @cell{ set lo_spec and update flags }
      @endrow
      @startrow
         @cell{ hi_spec }
         @cell{ sets hi_spec and update flags }
      @endrow
    @endtable
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetSpecs(const BasicVar &lo_spec = UTL_VOID,              // Will set lo_spec and update flags, FloatS, IntS, or UnsignedS
                  const BasicVar &hi_spec = UTL_VOID);             // Will set hi_spec and update flags, FloatS, IntS, or UnsignedS

        // optional direct flag control
    /**
    @par Synopsis
    
    - SetTestFlag(flag, set_to_one = true);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PTR_TestFlag flag }
         @cell{ I }
         @cell{ one of #PTR_TestFlag }
      @endrow
      @startrow
         @cell{ bool set_to_one }
         @cell{ I }
         @cell{ If true, the selected bit of the PTR test_flg is set true. }
      @endrow
    @endtable
    @par Description
    
    Used to set flag bits true in the PTR test_flg parameter.

    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetTestFlag(PTR_TestFlag flag, bool set_to_one = true);        // test_flg parameter
    /**
    @par Synopsis
    
    - SetParmFlag(flag, set_to_one = true);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PTR_ParmFlag flag }
         @cell{ I }
         @cell{ one of #PTR_ParmFlag }
      @endrow
      @startrow
         @cell{ bool set_to_one }
         @cell{ I }
         @cell{ If true, the selected bit of the PTR parm_flg is set true. }
      @endrow
    @endtable
    @par Description
              
    Used to set flag bits true in the PTR parm_flg parameter.

    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetParmFlag(PTR_ParmFlag flag, bool set_to_one = true);        // parm_flg parameter
    /**
    @par Synopsis
    
    - SetOptFlag(flag, set_to_one = true);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PTR_OptFlag flag }
         @cell{ I }
         @cell{ one of #PTR_OptFlag }
      @endrow
      @startrow
         @cell{ bool set_to_one }
         @cell{ I }
         @cell{ If true, the selected bit of the PTR opt_flag is set true. }
      @endrow
    @endtable
    @par Description
              
    Used to set flag bits true in the PTR opt_flag parameter.

    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetOptFlag(PTR_OptFlag flag, bool set_to_one = true);          // opt_flg parameter
private:
};

// ******** MPR

/** @brief Defines STDFV4 Datalog MPR record APIs */
class STDFV4_MPR : public STDFV4_BaseRecord {
public:
    enum MPR_TestFlag {
        ALARM_DETECTED    = 0x01,
        MPR_TF_BIT1       = 0x02,
        RESULT_UNRELIABLE = 0x04,
        TIMEOUT_OCCURRED  = 0x08,
        TEST_NOT_EXECUTED = 0x10,
        TEST_ABORTED      = 0x20,
        NO_PASS_FAIL      = 0x40,
        TEST_FAILED       = 0x80
    };
    enum MPR_ParmFlag {
        SCALE_ERROR       = 0x01,
        DRIFT_ERROR       = 0x02,
        OSC_DETECT        = 0x04,
        MEAS_GT_HI_LIMIT  = 0x08,
        MEAS_LT_LO_LIMIT  = 0x10,
        PASS_ALT_LIMITS   = 0x20,
        MEAS_EQ_LO_LIMIT  = 0x40,
        MEAS_EQ_HI_LIMIT  = 0x80
    };
    enum MPR_OptFlag {
        RES_SCAL_INVALID   = 0x01,
        START_IN_INVALID   = 0x02,
        NO_LO_SPEC_LIMIT   = 0x04,
        NO_HI_SPEC_LIMIT   = 0x08,
        LO_LIMIT_INVALID   = 0x10,
        HI_LIMIT_INVALID   = 0x20,
        NO_LO_LIMIT        = 0x40,
        NO_HI_LIMIT        = 0x80
    };
    enum MPR_Limit {
        MPR_LO_LIMIT,
        MPR_HI_LIMIT
    };
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_MPR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_MPR(const STDFV4_MPR &);                                // Will get the stream from the other version
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_MPR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_MPR &operator = (const STDFV4_MPR &);                   // Will copy content but keep current stream

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /** See @ref STDFV4_PTR::SetInfo() */
    void SetInfo(unsigned int testid,                              // Absolute test number
                 const StringS &test_text,                         // System software will fill this out if not supplied
                 const StringS &alarm = UTL_VOID);                 // Will set alarm_id and update flags
    /** See @ref STDFV4_PTR::SetContext() */
    void SetContext(SITE site = SITE_1,                            // Defaults to site 1
                    unsigned int test_head = 1);                   // Defaults to head 1
    /**
    @par Synopsis
    
    - SetResult(pins, result, value, process_states = false, scale = UTL_VOID, format = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ pins for results in value parameter }
      @endrow
      @startrow
         @cell{ TMResultS1D &result }
         @cell{ I }
         @cell{ Test result }
      @endrow
      @startrow
         @cell{ BasicVar &value }
         @cell{ I }
         @cell{ FloatS1D\, IntS1D\, or UnsignedS1D\, rtn_rslt param. Will update flags }
      @endrow
      @startrow
         @cell{ bool process_states }
         @cell{ I }
         @cell{ set to true to have rtn_stat processed }
      @endrow
      @startrow
         @cell{ FloatS &scale }
         @cell{ I }
         @cell{ res_scal param. Will update flags }
      @endrow
      @startrow
         @cell{ StringS &format }
         @cell{ I }
         @cell{ c_resfmt param. Will update flags }
      @endrow
    @endtable
    @par Description
              
    Sets results fields in the MPR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    MPR.SetResult(PData.GetPins(), Res1D[site], TV, true, real_scale, fmt);
    @endcode
    @par See also
    -  SetLimit()
    */
    void SetResult(const PinML &pins,                              // pins for results in value parameter
                   const TMResultS1D &result,                      // Test result
                   const BasicVar &value,                          // rtn_rslt param. FloatS1D, IntS1D, or UnsignedS1D. Will update flags
                   bool process_states = false,                    // set to true to have rtn_stat processed
                   const FloatS &scale = UTL_VOID,                 // res_scal param. Will update flags
                   const StringS &format = UTL_VOID);              // c_resfmt param. Wlil update flags
    /**
    @par Synopsis
    
    - SetLimit(which, value, scale = UTL_VOID, format = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ #MPR_Limit which }
         @cell{ I }
         @cell{ #MPR_LO_LIMIT or #MPR_HI_LIMIT. }
      @endrow
      @startrow
         @cell{ BasicVar &value }
         @cell{ I }
         @cell{ FloatS1D\, IntS1D\, or UnsignedS1D\, lo_limit or hi_limit. Will update flags. }
      @endrow
      @startrow
         @cell{ FloatS &scale }
         @cell{ I }
         @cell{ llm_scal or hlm_scal. Will update flags. }
      @endrow
      @startrow
         @cell{ StringS &format }
         @cell{ I }
         @cell{ c_llmfmt chlmfmt. Will update flags. }
      @endrow
    @endtable
    @par Description
              
    Sets the limits fields for the MPR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
MPR.SetLimit(STDFV4_MPR::MPR_LO_LIMIT, LL, real_scale, fmt);
MPR.SetLimit(STDFV4_MPR::MPR_HI_LIMIT, HL, real_scale, fmt);
    @endcode
    @par See also
    - SetUnits() 
    */
    void SetLimit(MPR_Limit which,                                 // see MPR_Limit enum above
                  const BasicVar &value,                           // lo_limit or hi_limit. FloatS1D, IntS1D, or UnsignedS1D. Will update flags
                  const FloatS &scale = UTL_VOID,                  // llm_scal or hlm_scal. Will update flags
                  const StringS &format = UTL_VOID);               // c_llmfmt chlmfmt. Wlil update flags
    /**
    @par Synopsis
    
    - SetUnits(units)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &units }
         @cell{ I }
         @cell{ set units and update flags }
      @endrow
    @endtable
    @par Description
              
    Sets the units field in the MPR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    PTR.SetUnits(real_units);
    @endcode
    @par See also
    - SetLimits()  
    */
    void SetUnits(const StringS &units);                                // Will set units and update flags
    /**
    @par Synopsis
    
    - SetInput(start, nc_value, input_units = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FloatS &start }
         @cell{ I }
         @cell{ set start_in and update flags }
      @endrow
      @startrow
         @cell{ FloatS &inc_value }
         @cell{ I }
         @cell{ set incr_in and update flags }
      @endrow
      @startrow
         @cell{ StringS &input_units }
         @cell{ I }
         @cell{ set unit_in and update flags }
      @endrow
    @endtable
    @par Description
     
    Sets fields in the MPR.         

    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetInput(const FloatS &start,                             // Will set start_in and update flags
                  const FloatS &inc_value,                         // Will set incr_in and update flags
                  const StringS &input_units = UTL_VOID);          // Will set unit_in and update flags
    /**
    @par Synopsis
    
    - SetSpecs(lo_spec = UTL_VOID, hi_spec = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ BasicVar &lo_spec }
         @cell{ I }
         @cell{ FloatS\, IntS\, or UnsignedS }
      @endrow
      @startrow
         @cell{ BasicVar &hi_spec }
         @cell{ I }
         @cell{ FloatS\, IntS\, or UnsignedS }
      @endrow
    @endtable
    @par Description
              
    Sets spec fields in the MPR.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ lo_spec }
         @cell{ set lo_spec and update flags }
      @endrow
      @startrow
         @cell{ hi_spec }
         @cell{ set hi_spec and update flags }
      @endrow
    @endtable
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetSpecs(const BasicVar &lo_spec = UTL_VOID,              // Will set lo_spec and update flags, FloatS, IntS, or UnsignedS
                  const BasicVar &hi_spec = UTL_VOID);             // Will set hi_spec and update flags, FloatS, IntS, or UnsignedS

        // optional direct flag control
    /**
    @par Synopsis
    
    - SetTestFlag(flag, set_to_one = true);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ MPR_TestFlag flag }
         @cell{ I }
         @cell{ one of #MPR_TestFlag }
      @endrow
      @startrow
         @cell{ bool set_to_one }
         @cell{ I }
         @cell{ Set the selected bit to one. }
      @endrow
    @endtable
    @par Description
              
    Used to set bits in the MPR test_flg.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par See also
    - SetParmFlag() 
    */
    void SetTestFlag(MPR_TestFlag flag, bool set_to_one = true);        // test_flg parameter
    /**
    @par Synopsis
    
    - SetParmFlag(flag, set_to_one = true);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ MPR_ParmFlag flag }
         @cell{ I }
         @cell{ one of #MPR_ParmFlag }
      @endrow
      @startrow
         @cell{ bool set_to_one }
         @cell{ I }
         @cell{ Set the selected flag bit to one. }
      @endrow
    @endtable
    @par Description
              
    Used to set bits in the MPR parm_flg.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par See also
    - SetTestFlag() 
    */
    void SetParmFlag(MPR_ParmFlag flag, bool set_to_one = true);        // parm_flg parameter
private:
    PinML Pins;
    friend class STDFV4Stream;
};
// ******** FTR

/** @brief Defines STDFV4 Datalog FTR record APIs */
class STDFV4_FTR : public STDFV4_BaseRecord {
public:
    enum FTR_OptFlag {
        CYCL_CNT_INVALID   = 0,
        REL_VADR_INVALID   = 1,
        REPT_CNT_INVALID   = 2,
        NUM_FAIL_INVALID   = 3,
        XYFAIL_AD_INVALID  = 4,
        VECT_OFF_INVALID   = 5,
        FTR_OF_BIT6        = 6,
        FTR_OF_BIT7        = 7
    };
    enum FTR_RetState {
        RET_LO             = 0,                                    // low
        RET_HI             = 1,                                    // high
        RET_MB             = 2,                                    // midband
        RET_GL             = 3,                                    // glitch
        RET_UN             = 4,                                    // undetermined
        RET_FAIL_LO        = 5,                                    // fail low
        RET_FAIL_HI        = 6,                                    // fail high
        RET_FAIL_MB        = 7,                                    // fail low
        RET_FAIL_GL        = 8,                                    // fail high
        RET_OPEN           = 9,                                    // open
        RET_SHORT          = 10,                                   // short
        NO_RET_STATE       = 16                                    // used for lookups to remove states
    };
    enum FTR_ProgState {
        DR_LO              = 0,                                    // drive low
        DR_HI              = 1,                                    // drive high
        EX_LO              = 2,                                    // expect low
        EX_HI              = 3,                                    // expect high
        EX_MB              = 4,                                    // expect midband
        EX_VL              = 5,                                    // expect valid level
        NO_CARE            = 6,                                    // X state, don't care
        CONT_WIN           = 7,                                    // continue open window
        NO_PROG_STATE      = 16                                    // used for lookups to remove states
    };

    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_FTR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_FTR(const STDFV4_FTR &);                                // Will get the stream from the other version
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_FTR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_FTR &operator = (const STDFV4_FTR &);                   // Will copy content but keep current stream

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /** See @ref STDFV4_PTR::SetInfo() */
    void SetInfo(unsigned int testid,                              // Absolute test number
                 const StringS &test_text,                         // System software will fill this out if not supplied
                 const StringS &alarm = UTL_VOID);                 // Will set alarm_id and update flags
    /** See @ref STDFV4_PTR::SetContext() */
    void SetContext(SITE site = SITE_1,                            // Defaults to site 1
                    unsigned int test_head = 1);                   // Defaults to head 1
        // SetFTRInfo will do equivalent
    /**
    @par Synopsis
    
    - SetVector(cycle, vec, rpt = UTL_VOID, vec_off = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ UnsignedS &cycle }
         @cell{ I }
         @cell{ set cycl_cnt and update flags }
      @endrow
      @startrow
         @cell{ UnsignedS &vec }
         @cell{ I }
         @cell{ set rel_vadr and update flags }
      @endrow
      @startrow
         @cell{ UnsignedS &rpt }
         @cell{ I }
         @cell{ set rept_cnt and update flags }
      @endrow
      @startrow
         @cell{ UnsignedS &vec_off }
         @cell{ I }
         @cell{ set vect_off and update flags }
      @endrow
    @endtable
    @par Description
              
    Sets fields in the FTR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetVector(const UnsignedS &cycle,                         // Will set cycl_cnt and update flags
                   const UnsignedS &vec,                           // Will set rel_vadr and update flags
                   const UnsignedS &rpt = UTL_VOID,                // Will set rept_cnt and update flags
                   const UnsignedS &vec_off = UTL_VOID);           // Will set vect_off and update flags
        // SetFTRInfo will do equivalent
    /**
    @par Synopsis
    
    - SetFailInfo(result, nfails, xaddr = UTL_VOID, yaddr = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ TMResultS &result }
         @cell{ I }
         @cell{ set test_flag }
      @endrow
      @startrow
         @cell{ UnsignedS &nfails }
         @cell{ I }
         @cell{ set num_fail and update flags }
      @endrow
      @startrow
         @cell{ IntS &xaddr }
         @cell{ I }
         @cell{ set xfail_ad and update flags }
      @endrow
      @startrow
         @cell{ IntS &yaddr }
         @cell{ I }
         @cell{ set yfail_ad and update flags }
      @endrow
    @endtable
    @par Description
              
    Sets fail info in the FTR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetFailInfo(const TMResultS &result,                      // Will set test_flag
                     const UnsignedS &nfails,                      // Will set num_fail and update flags
                     const IntS &xaddr = UTL_VOID,                 // Will set yfail_ad and update flags
                     const IntS &yaddr = UTL_VOID);                // Will set xfail_ad and update flags
        // Two alternatives. See SetFTRInfo method for integrated alternative.
        // SetReturn will set the fail_pin parameter.
    /**
    @par Synopsis
    
    - SetReturn(pins, pin_info, lookup, text = UTL_VOID, set_fails = true, set_stat = true);
    - SetReturn(pins, pin_info,         text = UTL_VOID, set_fails = true, set_stat = true);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ Pins to use }
      @endrow
      @startrow
         @cell{ StringS &pin_info }
         @cell{ I }
         @cell{ String indexed by pin\, each character is vendor specific}
      @endrow
      @startrow
         @cell{ std::vector<FTR_RetState> &lookup }
         @cell{ I }
         @cell{ Character to return state lookup indexed by character value }
      @endrow
      @startrow
         @cell{ StringS &text }
         @cell{ I }
         @cell{ set rslt_txt parameter }
      @endrow
      @startrow
         @cell{ bool set_fails }
         @cell{ I }
         @cell{ create fail_pin array if true }
      @endrow
      @startrow
         @cell{ bool set_stat }
         @cell{ I }
         @cell{ create rtn_stat and rtn_indx arrays if true }
      @endrow
    @endtable
    @par Description
              
    Used to set fields in the FTR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetReturn(const PinML &pins,                              // Pins to use
                   const StringS &pin_info,                        // String indexed by pin, each character is vendor specific
                   const std::vector<FTR_RetState> &lookup,        // Character to return state lookup indexed by character value
                   const StringS &text = UTL_VOID,                 // Will set rslt_txt parameter
                   bool set_fails = true,                          // create fail_pin array if true
                   bool set_stat = true);                          // create rtn_stat and rtn_indx arrays if true
    /** See @ref SetReturn() */
    void SetReturn(const PinML &pins,                              // Pins to use
                   const std::vector<FTR_RetState> &pin_info,      // Return state per pin
                   const StringS &text = UTL_VOID,                 // Will set rslt_txt parameter
                   bool set_fails = true,                          // create fail_pin array if true
                   bool set_stat = true);                          // create rtn_stat and rtn_indx arrays if true
        // Two alternatives. See SetFTRInfo method for integrated alternative.
        // SetStates will set the spin_map parameter.
    /**
    @par Synopsis
    
    - SetStates(pins, pin_info, lookup, text = UTL_VOID); 
    - SetStates(pins, pin_info, text = UTL_VOID); 
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ PinML &pins }
         @cell{ I }
         @cell{ Pins to use }
      @endrow
      @startrow
         @cell{ StringS &pin_info }
         @cell{ I }
         @cell{ String indexed by pin\, each character is vendor specific }
      @endrow
      @startrow
         @cell{ std::vector<FTR_ProgState> &lookup }
         @cell{ I }
         @cell{ Character to return state lookup indexed by character value }
      @endrow
      @startrow
         @cell{ StringS &text }
         @cell{ I }
         @cell{ set prog_txt parameter }
      @endrow
    @endtable
    @par Description
              
    Used to set fields in the FTR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetStates(const PinML &pins,                              // Pins to use
                   const StringS &pin_info,                        // String indexed by pin, each character is vendor specific
                   const std::vector<FTR_ProgState> &lookup,       // Character to return state lookup indexed by character value
                   const StringS &text = UTL_VOID);                // Will set prog_txt parameter
    /** See @ref SetStates() */
    void SetStates(const PinML &pins,                              // Pins to use
                   const std::vector<FTR_ProgState> &pin_info,     // Programmed state per pin
                   const StringS &text = UTL_VOID);                // Will set prog_txt parameter
        // SetFTRInfo will do equivalent
    /**
    @par Synopsis
    
    - SetPatInfo(pat, time_set = UTL_VOID, op_code = UTL_VOID, pat_gen = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ StringS &pat }
         @cell{ I }
         @cell{ set vect_nam field }
      @endrow
      @startrow
         @cell{ StringS &time_set }
         @cell{ I }
         @cell{ set tim_set field }
      @endrow
      @startrow
         @cell{ StringS &op_code }
         @cell{ I }
         @cell{ set op_code field }
      @endrow
      @startrow
         @cell{ IntS &pat_gen }
         @cell{ I }
         @cell{ set patg_num field }
      @endrow
    @endtable
    @par Description
              
    Sets pattern information in the FTR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetPatInfo(const StringS &pat,                            // Will set vect_nam field
                    const StringS &time_set = UTL_VOID,            // Will set tim_set field
                    const StringS &op_code = UTL_VOID,             // Will set op_code field
                    const IntS &pat_gen = UTL_VOID);               // Will set patg_num field
        // The SetFTRInfo method takes in the information passed back from
        // the digital driver GetPatternInfo and GetPatternPinInfo statements
        // and uses it to stuff the Vector, FailInfo, Return, State, and
        // PatInfo fields. If there is an issue it will return false.
    /**
    @par Synopsis
    
    - status = SetFTRInfo(site, index, pat_info, pin_info, ret_lu, state_lu, set_fails = true, set_return = true, set_prog = false);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ SITE site }
         @cell{ I }
         @cell{ Which site of the information }
      @endrow
      @startrow
         @cell{ int index }
         @cell{ I }
         @cell{ Which fail index of the information }
      @endrow
      @startrow
         @cell{ DigitalPatternInfoStruct &pat_info }
         @cell{ I }
         @cell{ From DIGITAL.GetPatternInfo statement }
      @endrow
      @startrow
         @cell{ DigitalPatternPinStruct &pin_info }
         @cell{ I }
         @cell{ From DIGITAL.GetPatternPinInfo statement }
      @endrow
      @startrow
         @cell{ std::vector<FTR_RetState> &ret_lu }
         @cell{ I }
         @cell{ Character to return state lookup indexed by character value }
      @endrow
      @startrow
         @cell{ std::vector<FTR_ProgState> &state_lu }
         @cell{ I }
         @cell{ Character to return state lookup indexed by character value }
      @endrow
      @startrow
         @cell{ bool set_fail }
         @cell{ I }
         @cell{ create fail_pin array if true  }
      @endrow
      @startrow
         @cell{ bool set_return }
         @cell{ I }
         @cell{ create rtn_stat and rtn_indx arrays if true }
      @endrow
      @startrow
         @cell{ bool set_prog }
         @cell{ I }
         @cell{ create pgm_stat and pgm_indx arrays if true }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool status, true if OK. }
      @endrow
    @endtable
    @par Description
              
    The SetFTRInfo method takes in the information passed back from
    the digital driver GetPatternInfo and GetPatternPinInfo statements
    and uses it to stuff the Vector, FailInfo, Return, State, and
    PatInfo fields. If there is an issue it will return false.    
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    FTR.SetFTRInfo(site, rec, PatInfo, PatPinInfo, FTRRegLU, FTRProgLU, true, ShowVerbose, false);
    @endcode
    */
     bool SetFTRInfo(SITE site,                                    // Which site of the information
                     int index,                                    // Which fail index of the information
                     const DigitalPatternInfoStruct &pat_info,     // From DIGITAL.GetPatternInfo statement
                     const DigitalPatternPinStruct &pin_info,      // From DIGITAL.GetPatternPinInfo statement
                     const std::vector<FTR_RetState> &ret_lu,      // Character to return state lookup indexed by character valu
                     const std::vector<FTR_ProgState> &state_lu,   // Character to return state lookup indexed by character value
                     bool set_fails = true,                        // create fail_pin array if true
                     bool set_return = true,                       // create rtn_stat and rtn_indx arrays if true
                     bool set_prog = false);                       // create pgm_stat and pgm_indx arrays if true
private:
    PinML RtnPins;
    PinML ProgPins;
    BoolS1D FailStat;
    friend class STDFV4Stream;
};

// ******** STR

/** @brief Defines STDFV4 Datalog Scan Test record APIs */
class STDFV4_STR : public STDFV4_BaseRecord {
public:
    enum ScanTestMode {
        CycleMode,          ///< Cycle
        PatternMode         ///< Pattern\, Chain\, Bit
    };
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_STR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_STR(const STDFV4_STR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_STR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_STR &operator = (const STDFV4_STR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    void SetContext(unsigned int testid, SITE site, const StringS &test_text, int head = 1);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    void SetSTRInfo(int psr_ref, const DigitalScanInfoStruct &info, ScanTestMode mode = CycleMode);
private:
    SITE Site;
    PinML Pins;				// This should be the care pins
    std::set<int> FailingPins;		// This should contain the failing pin indexes
    friend class STDFV4Stream;
};

// ******** DTR

/** @brief Defines STDFV4 Datalog DTR record APIs */
class STDFV4_DTR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_DTR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_DTR(const STDFV4_DTR &);                                // Will get the stream from the other version
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_DTR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_DTR &operator = (const STDFV4_DTR &);                   // Will copy content but keep current stream

    void SetText(const StringS &);                                 // User specified text
private:
};

// ******** GDR

/** @brief Defines STDFV4 Datalog GDR record APIs. 
@details The STDFV4 Datalog GDR record APIs are used to insert data into the GDR record, a generic data container designed to receive an assortment of different data types*/
class STDFV4_GDR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_GDR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_GDR(const STDFV4_GDR &);                                // Will get the stream from the other version
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_GDR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_GDR &operator = (const STDFV4_GDR &);                   // Will copy content but keep current stream

    /**   
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>       
    @par Synopsis
    
    - SetGenericData(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ ArrayOfBasicVar &data }
            @cell{ I }
            @cell{ an array of the above type }
        @endrow
    @endtable
    @par Description
              
        Replaces the content from the GDR record with an ArrayOfBasicVar value.    
              
    @par Context
              
    Clears any previous GDR data and then appends each BasicVar in the ArrayOfBasicVar argument to the GDR record. Integer, unsigned, double, and bool types are converted to their corresponding STDF types. Other types such as PinML and Object are converted to a string using the GetText method on the object. ArrayOfBasicVars will be recursively processed. Multisite types are expanded into multiple GDR records. Each per site GDR will also contain a copy of every single site value. <br>
    See @ref PushBackGenericData
             
    @par Examples
              
    @code
    int arr[2] = {5,6};
    IntS1D bv(arr);
    STDFV4_GDR gdr;
    gdr.SetGenericData(bv);
    @endcode    
    */   
    BoolM SetGenericData(const ArrayOfBasicVar &data);              // array of information, compose and then send
       
    /** 
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>   
    @par Synopsis
    
    - PushBackGenericData(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ ArrayOfBasicVar &data }
            @cell{ I }
            @cell{ an array of the above type }
        @endrow
    @endtable
    @par Description
              
        Appends an ArrayOfBasicVar value into the GDR record.     
              
    @par Context
              
    Acts like @ref SetGenericData except the value is appended without clearing the existing GDR data. <br>         
    See @ref SetGenericData
    
    @par Examples
              
    @code
    IntS intVal(5);
    STDFV4_GDR gdr;
    gdr.PushBackGenericData(intVal);
    @endcode    
    */          
    BoolM PushBackGenericData(const BasicVar &data);  
      
    /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>     
    @par Synopsis
    
    - PushBackU1(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ unsigned char data }
            @cell{ I }
            @cell{ one-byte unsigned integer in the range of 0 to 255 }
        @endrow
    @endtable
    @par Description
              
    Appends a STDF U*1 value into the GDR record.    
              
    @par Context
              
    Used to set the GDR data from an unsigned char.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData          

    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackU1(14);
    @endcode    
    */          
    BoolM PushBackU1(unsigned char data);

    /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br> 
    @par Synopsis
    
    - PushBackU2(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ unsigned short data}
            @cell{ I }
            @cell{ two-byte unsigned integer in the range of 0 to 65,535 }
        @endrow
    @endtable
    @par Description
              
    Appends a STDF U*2 value into the GDR record.  
              
    @par Context
              
    Used to set the GDR data from an unsigned short.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>            
    See @ref PushBackGenericData      
    
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackU2(216);
    @endcode    
    */       
    BoolM PushBackU2(unsigned short data);
      
    /**  
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>        
    @par Synopsis
    
    - PushBackU4(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ unsigned int data}
            @cell{ I }
            @cell{ four-byte unsigned integer in the range of 0 to 4,294,967,295 } *
        @endrow
    @endtable
    @par Description
              
    Appends a STDF U*4 value into the GDR record.  
              
    @par Context
              
    Used to set the GDR data from an unsigned int. Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                  
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackU4(227654321);
    @endcode    
    */   
    BoolM PushBackU4(unsigned int data);
    
    /** 
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>         
    @par Synopsis
    
    - PushBackI1(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ signed char data }
            @cell{ I }
            @cell{ one-byte signed integer in the range of -128 to 127 }
        @endrow
    @endtable
    @par Description
              
    Appends a STDF I*1 value into the GDR record.
              
    @par Context
              
    Used to set the GDR data from a signed char. Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                    
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackI1(-89);
    @endcode    
    */ 
    BoolM PushBackI1(signed char data);  
       
    /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>     
    @par Synopsis
    
    - PushBackI2(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ signed short data }
            @cell{ I }
            @cell{ two-byte signed integer with range of –32,768 to 32,767 }
        @endrow
    @endtable
    @par Description
              
    Appends a STDF I*2 value into the GDR record.              
    @par Context
              
    Used to set the GDR data from a signed short.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                      
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackI2(-248);
    @endcode    
    */ 
    BoolM PushBackI2(signed short data);
    
    /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>     
    @par Synopsis
    
    - PushBackI4(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ signed int data }
            @cell{ I }
            @cell{ four-byte signed integer with range of –2,147,483,648 to 2,147,483,647 }
        @endrow
    @endtable
    @par Description
    
    Appends a STDF I*4 value into the GDR record.
         
    Used to set the GDR data from a signed int.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                      
    @par Context
              
    Only used in the appending of data to the GDR record.
              
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackI4(-2500000);
    @endcode    
    */
    BoolM PushBackI4(signed int data);
       
    /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>     
    @par Synopsis
    
    - PushBackR4(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ float data}
            @cell{ I }
            @cell{ four-byte floating point number in the range of 3.4E +/- 38 (7 digits) }
        @endrow
    @endtable
    @par Description
              
    Appends a STDF R*4 value into the GDR record.
              
    @par Context
              
    Used to set the GDR data from a float.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                      
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackR4(26.3);
    @endcode    
    */
    BoolM PushBackR4(float data);
    
    /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>     
    @par Synopsis
    
    - PushBackR8(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ double data }
            @cell{ I }
            @cell{ eight-byte floating point number in the range of 1.7E +/- 308 (15 digits) }
        @endrow
    @endtable
    @par Description
              
    Appends a STDF R*8 value into the GDR record.              
    @par Context
              
    Used to set the GDR data from an double.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                    
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackR8(27);
    @endcode    
    */
    BoolM PushBackR8(double data);
    
    /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>     
    @par Synopsis
    
    - PushBackCN(data, length); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ const char* data }
            @cell{ I }
            @cell{ variable-length character string }
        @endrow
        @startrow
            @cell{ unsigned char length }
            @cell{ I }
            @cell{ First byte = unsigned count of bytes to follow (max length: 255 bytes) }
        @endrow        
    @endtable
    @par Description
              
    Appends a STDF C*N value into the GDR record.              
    
    @par Context
              
    Used to set the GDR data from a variable-length character string.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                   
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackCN("example", 7);
    @endcode    
    */
    BoolM PushBackCN(const char * data, unsigned char length);
       
    /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>     
    @par Synopsis
    
    - PushBackBN(data, length); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ const char* data }
            @cell{ I }
            @cell{ variable-length character string }
        @endrow
        @startrow
            @cell{ unsigned char length }
            @cell{ I }
            @cell{ first byte = unsigned count of bytes to follow (max length: 255 bytes)}
        @endrow 
    @endtable
    @par Description
              
    Appends a STDF B*N value into the GDR record.
              
    @par Context
              
    Used to set the GDR data from a variable-length character string.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                     
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackBN("abcde", 5);
    @endcode    
    */
    BoolM PushBackBN(const char * data, unsigned char length);
       
    /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>     
    @par Synopsis
    
    - PushBackDN(data, BitCount); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ const char* data }
            @cell{ I }
            @cell{ variable-length bit-encoded field }
        @endrow
        @startrow
            @cell{ unsigned short BitCount }
            @cell{ I }
            @cell{ First byte = unsigned count of bits to follow (max length: 255 bytes)}
        @endrow 
    @endtable
    @par Description
              
    Appends a STDF D*N value into the GDR record.    
              
    @par Context
              
    Used to set the GDR data from a variable-length bit-encoded field.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                     
    @par Examples
              
    @code
    STDFV4_GDR gdr;
    gdr.PushBackDN("teststring", 42);
    @endcode    
    */
    BoolM PushBackDN(const char * data, unsigned short BitCount);
    
     /**     
    See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) <br><br>     
    @par Synopsis
    
    - PushBackN1(data); 
    
    @starttable
        @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Description }
        @endrow
        @startrow
            @cell{ char data (unsigned integer data stored in a nibble)}
            @cell{ I }
            @cell{ First item in low 4 bits, Second item in high 4 bits}
        @endrow
    @endtable
    @par Description
              
    Appends a STDF N*1 value into the GDR record.'
        
    @par Context
              
    Used to set the GDR data from a nibble of data.  Like PushBackGenericData, it appends data to the GDR instead of replacing all data. <br>
    See @ref PushBackGenericData  
                     
    @par Examples
              
    @code
    char n1 = 4;
    STDFV4_GDR gdr;
    gdr.PushBackN1(n1);
    @endcode    
    */
    BoolM PushBackN1(char data);
private:
};
/** @} */

/** @defgroup STDFV4DatalogSum STDFV4 Summary Records
@ingroup STDFV4DatalogMethodAPIs
@{
*/
// ***************************************************************************** 
// Summary events
// ***************************************************************************** 
    // TSR, HBR, SBR, PCR, MRR
    // The closing order should be:
            // TSR/s
            // HBR/s
            // SBR/s
            // PCR/s
            // MRR

/** @brief Defines STDFV4 Datalog TSR record APIs */
class STDFV4_TSR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_TSR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_TSR(const STDFV4_TSR &);                                // Will get the stream from the other version
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_TSR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_TSR &operator = (const STDFV4_TSR &);                   // Will copy content but keep current stream

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetContext(test_head = 255, site = SITE(255));
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ unsigned int test_head }
         @cell{ I }
         @cell{ Select head 1 for specifying site\, 255 for total (all site) counts }
      @endrow
      @startrow
         @cell{ SITE site }
         @cell{ I }
         @cell{ Optional site number (needed if head is not 255) }
      @endrow
    @endtable
    @par Description
              
    Sets the TSR site context.

    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    TSR.SetContext(1, site);
    @endcode
    @par See also
    - SetInfo()
    */
    void SetContext(unsigned int test_head = 255,                  // Select head 1 for specifying site, 255 for total (all site) counts
                    SITE site = SITE(255));                        // Optional site number (needed if head is not 255)
    /**
    @par Synopsis
    
    - SetInfo(testid, test_type = ' ', test_text = UTL_VOID, test_name = UTL_VOID, seq_name = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ unsigned int testid }
         @cell{ I }
         @cell{ Absolute test number\, test_num parameter }
      @endrow
      @startrow
         @cell{ char test_type }
         @cell{ I }
         @cell{ Test type\, 'P'\, 'M'\, 'F'\, or ' ' (space) }
      @endrow
      @startrow
         @cell{ StringS &test_text }
         @cell{ I }
         @cell{ Test text\, test_lbl parameter }
      @endrow
       @startrow
         @cell{ StringS &test_name }
         @cell{ I }
         @cell{ Test name\, test_nam parameter }
      @endrow
      @startrow
         @cell{ StringS &seq_name }
         @cell{ I }
         @cell{ Test sequence name\, seq_name parameter }
      @endrow
    @endtable
    @par Description
              
    Sets TSR record fields.

    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    TSR.SetInfo(TSRInfo.TestNum[ii], TSRInfo.TestType[ii][0], UTL_VOID, test_text);
    @endcode
    @par See also
    - SetCounts() 
    - SetContext()
    */
    void SetInfo(unsigned int testid,                              // Absolute test number, test_num parameter
                 char test_type = ' ',                             // Test type, 'P', 'M', 'F', or ' ' (space)
                 const StringS &test_text = UTL_VOID,              // Test text, test_lbl parameter
                 const StringS &test_name = UTL_VOID,              // Test name, test_nam parameter
                 const StringS &seq_name = UTL_VOID);              // Test sequence name, seq_name parameter
    /**
    @par Synopsis
    
    - SetCounts(num_exec, num_fail, num_alarms = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ UnsignedS & num_exec }
         @cell{ I }
         @cell{ Number tested\, exec_cnt parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &num_fail }
         @cell{ I }
         @cell{ Number failing\, fail_cnt parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &num_alarms }
         @cell{ I }
         @cell{ Defaults to zero, alrm_cnt parameter }
      @endrow
    @endtable
    @par Description
              
    Sets count fields in the TSR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    TSR.SetCounts(TSRInfo.NumTested[site][ii], TSRInfo.NumFails[site][ii]);
    @endcode
    @par See also
    - SetContext() 
    - SetInfo() 
    */
    void SetCounts(const UnsignedS & num_exec,                     // Number tested, exec_cnt parameter
                   const UnsignedS &num_fail,                      // Number failing, fail_cnt parameter
                   const UnsignedS &num_alarms = UTL_VOID);        // Defaults to zero
    /**
    @par Synopsis
    
    - SetTestTime(seconds)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FloatS &seconds }
         @cell{ I }
         @cell{ update test_tim parameter and opt_flag parameter }
      @endrow
    @endtable
    @par Description
              
    Sets the test_tim parameter in the TSR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetTestTime(const FloatS &seconds = UTL_VOID);            // Will update test_tim parameter and opt_flag parameter
    /**
    @par Synopsis
    
    - SetStats(min = UTL_VOID, max = UTL_VOID, sums = UTL_VOID, squares = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FloatS &min }
         @cell{ I }
         @cell{ update test_min parameter and opt_flag parameter }
      @endrow
      @startrow
         @cell{ FloatS &max }
         @cell{ I }
         @cell{ update test_max parameter and opt_flag parameter }
      @endrow
      @startrow
         @cell{ FloatS &sums }
         @cell{ I }
         @cell{ update test_sums parameter and opt_flag parameter }
      @endrow
      @startrow
         @cell{ FloatS &squares }
         @cell{ I }
         @cell{ update test_sqrs parameter and opt_flag parameter }
      @endrow
    @endtable
    @par Description
              
    Sets statistical record fields in the TSR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    TSR.SetStats(min_val[ii], max_val[ii], sums[ii], squares[ii]);
    @endcode
    */
    void SetStats(const FloatS &min = UTL_VOID,                    // Will update test_min parameter and opt_flag parameter
                  const FloatS &max = UTL_VOID,                    // Will update test_max parameter and opt_flag parameter
                  const FloatS &sums = UTL_VOID,                   // Will update test_sums parameter and opt_flag parameter
                  const FloatS &squares = UTL_VOID);               // Will update test_sqrs parameter and opt_flag parameter

};
// ******** HBR 

/** @brief Defines STDFV4 Datalog HBR record APIs */
class STDFV4_HBR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_HBR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_HBR(const STDFV4_HBR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_HBR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_HBR &operator = (const STDFV4_HBR &);

   
    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetInfo(bin, site = NO_SITES);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ UTL::Bin &bin }
         @cell{ I }
         @cell{ hbin_num\, hbin_cnt\, hbin_pf\, and hbin_nam will be read from Bin object and assigned BinMap }
      @endrow
      @startrow
         @cell{ SITE site }
         @cell{ I }
         @cell{ Optional site number\, if NO_SITES then head will be set to 255 }
      @endrow
    @endtable
    @par Description
              
    Sets fields in the HBR
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    */
    void SetInfo(const UTL::Bin &bin,                              // hbin_num, hbin_cnt, hbin_pf, and hbin_nam will be read from Bin object and assigned BinMap
                 SITE site = NO_SITES);                            // Optional site number, if NO_SITES then head will be set to 255
    /**
    @par Synopsis
    
    - SetInfo(bin_num, bin_count, pass_fail, bin_name, test_head = 255, site = NO_SITES);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ UnsignedS &bin_num }
         @cell{ I }
         @cell{ Hardware Bin number\, will set sbin_num parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &bin_count }
         @cell{ I }
         @cell{ set sbin_cnt parameter }
      @endrow
      @startrow
         @cell{ char pass_fail }
         @cell{ I }
         @cell{ set sbin_pf parameter\, either 'P'\, 'F'\, or ' ' (space) }
      @endrow
      @startrow
         @cell{ StringS &bin_name }
         @cell{ I }
         @cell{ set sbin_nam parameter }
      @endrow
      @startrow
         @cell{ unsigned int test_head }
         @cell{ I }
         @cell{ Select head 1 for specifying site\, 255 for total (all site) counts }
      @endrow
      @startrow
         @cell{ SITE site }
         @cell{ I }
         @cell{ Optional site number (needed if head is not 255) }
      @endrow
    @endtable
    @par Description
              
    Sets fields in the HBR
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
    HBR.SetInfo(HWBinInfo.BinNumber[bn], HWBinInfo.FinalSiteCount[*s1][bn], HWBinInfo.Description[bn][0], HWBinInfo.BinName[bn], 1, *s1);
    @endcode
    */
    void SetInfo(const UnsignedS &bin_num,                         // Hardware Bin number, will set hbin_num parameter
                 const UnsignedS &bin_count,                       // Will set hbin_cnt parameter
                 char pass_fail,                                   // Will set hbin_pf parameter, S/B either 'P', 'F', or ' ' (space)
                 const StringS &bin_name,                          // Will set hbin_nam parameter
                 unsigned int test_head = 255,                     // Select head 1 for specifying site, 255 for total (all site) counts
                 SITE site = NO_SITES);                            // Optional site number (needed if head is not 255)
private:
};
// ******** SBR

/** @brief Defines STDFV4 Datalog SBR record APIs */
class STDFV4_SBR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_SBR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_SBR(const STDFV4_SBR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_SBR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_SBR &operator = (const STDFV4_SBR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /** See @ref STDFV4_HBR::SetInfo(const UTL::Bin &bin, SITE site = NO_SITES) */
    void SetInfo(const UTL::Bin &bin,                              // sbin_num, sbin_cnt, sbin_pf, and sbin_nam will be read from Bin object
                 SITE site = NO_SITES);                            // Optional site number, if NO_SITES then head will be set to 255
    /** See @ref STDFV4_HBR::SetInfo(const UnsignedS &bin_num,const UnsignedS &bin_count,char pass_fail,const StringS &bin_name,unsigned int test_head = 255,SITE site = NO_SITES) */
    void SetInfo(const UnsignedS &bin_num,                         // Hardware Bin number, will set sbin_num parameter
                 const UnsignedS &bin_count,                       // Will set sbin_cnt parameter
                 char pass_fail,                                   // Will set sbin_pf parameter, S/B either 'P', 'F', or ' ' (space)
                 const StringS &bin_name,                          // Will set sbin_nam parameter
                 unsigned int test_head = 255,                     // Select head 1 for specifying site, 255 for total (all site) counts
                 SITE site = NO_SITES);                            // Optional site number (needed if head is not 255)
private:
};
// ******** PCR

/** @brief Defines STDFV4 Datalog PCR record APIs */
class STDFV4_PCR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PCR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PCR(const STDFV4_PCR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_PCR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_PCR &operator = (const STDFV4_PCR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetInfo(part_count, passing_count, funct_count = UTL_VOID, retest_count = UTL_VOID, abort_count = UTL_VOID, test_head = 255, site = NO_SITES);,
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ UnsignedS &part_count }
         @cell{ I }
         @cell{ set part_cnt parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &passing_count }
         @cell{ I }
         @cell{ set good_cnt parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &funct_count }
         @cell{ I }
         @cell{ set func_cnt parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &retest_count }
         @cell{ I }
         @cell{ set rtst_cnt parameter }
      @endrow
      @startrow
         @cell{ UnsignedS &abort_count }
         @cell{ I }
         @cell{ set abrt_cnt parameter }
      @endrow
      @startrow
         @cell{ unsigned int test_head }
         @cell{ I }
         @cell{ Select head 1 for specifying site\, 255 for total (all site) counts }
      @endrow
      @startrow
         @cell{ SITE site }
         @cell{ I }
         @cell{ Optional site number (needed if head is not 255) }
      @endrow
    @endtable
    @par Description
              
    Sets counts in the PCR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
PCR.SetInfo(Passes.FinalSiteCount[*s1] + Fails.FinalSiteCount[*s1], Passes.FinalSiteCount[*s1], UTL_VOID, UTL_VOID, UTL_VOID, 1, *s1);
    @endcode
    */
    void SetInfo(const UnsignedS &part_count,                      // Will set part_cnt parameter
                 const UnsignedS &passing_count,                   // Will set good_cnt parameter
                 const UnsignedS &funct_count = UTL_VOID,          // Will set func_cnt parameter
                 const UnsignedS &retest_count = UTL_VOID,         // Will set rtst_cnt parameter
                 const UnsignedS &abort_count = UTL_VOID,          // Will set abrt_cnt parameter
                 unsigned int test_head = 255,                     // Select head 1 for specifying site, 255 for total (all site) counts
                 SITE site = NO_SITES);                            // Optional site number (needed if head is not 255)
private:
};
// ******** MRR

/** @brief Defines STDFV4 Datalog MRR record APIs */
class STDFV4_MRR : public STDFV4_BaseRecord {
public:
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_MRR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_MRR(const STDFV4_MRR &);
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    ~STDFV4_MRR();
    /** See @ref STDFV4_BaseRecord(const STDFV4_BaseRecord &) */
    STDFV4_MRR &operator = (const STDFV4_MRR &);

    /** See @ref STDFV4_MIR::Reset() */
    void Reset();                                                  // Put object back initial condition
    /**
    @par Synopsis
    
    - SetInfo(finish_time, disp_code, user_desc = UTL_VOID, exec_desc = UTL_VOID);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Description }
      @endrow
      @startrow
         @cell{ FloatS &finish_time }
         @cell{ I }
         @cell{ Finish time finish_t parameter}
      @endrow
      @startrow
         @cell{ char disp_code }
         @cell{ I }
         @cell{ Disposition code disp_cod\,user defined 'A' - 'Z' or '0' - '9' or ' ' (space) }
      @endrow
      @startrow
         @cell{ StringS &user_desc }
         @cell{ I }
         @cell{ User lot description usr_desc}
      @endrow
      @startrow
         @cell{ StringS &exec_desc }
         @cell{ I }
         @cell{ Exec lot description exc_desc}
      @endrow
    @endtable
    @par Description
              
    Sets fields in the MRR.
              
    @par Context
              
    Only used in the formatting of the STDF record data.
              
    @par Examples
              
    @code
MRR.SetInfo(GetFinishTime(), 
    (disp_code.Length() > 0) ? disp_code[0] : ' ', 
    TestProg.GetLotInfo("LotDescription"), 
    TestProg.GetLotInfo("ExecDescription"));
    @endcode
    */
    void SetInfo(const FloatS &finish_time,                     // Finish time
                 char disp_code,                                   // Disposition code, user defined 'A' - 'Z' or '0' - '9' or ' ' (space)
                 const StringS &user_desc = UTL_VOID,              // User lot description
                 const StringS &exec_desc = UTL_VOID);             // Exec lot description
private:
};
/** @} */
/** @defgroup STDFV4DatalogStream STDFV4 Stream APIs
@ingroup STDFV4DatalogMethodAPIs
@{ 
*/
// ***************************************************************************** 
/// @details
/// @par STDFV4Stream class
/// The STDFV4Stream class is created by the STDFV4 binary datalogger method and
/// is used to write content into the file. The LTXC_Datalog method is an example
/// of the usage of this class. The system software can create a STDV4Stream for
/// each slot of the datalogger (presently up to 10 slots) as long as a datalog
/// method that identifies itself as a Binary file is installed in the slot.
// ***************************************************************************** 

/** @brief Defines STDFV4 Datalog stream APIs */
class STDFV4Stream {
public:
    enum OptimizationLevel {
        STDFOptimization,                                          // anything identified in the Spec, default
        FullOptimization                                           // LTXC specific additional optimization
    };
    /**
    @par Synopsis
    
    - STDFV4Stream();
    - STDFV4Stream(const STDFV4Stream &);
    - STDFV4Stream &operator = (const STDFV4Stream &);
    - ~STDFV4Stream();

    @par Description

    Constructors based on an object of the same type, and destructor.

    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par Examples
              
    @code
    STDFV4Stream STDF = GetSTDFV4Stream(false);
    @endcode
    */
    STDFV4Stream();
    STDFV4Stream(const STDFV4Stream &);
    STDFV4Stream &operator = (const STDFV4Stream &);
    ~STDFV4Stream();

    // Stream configuration parameters
    /**
    @par Synopsis
    
    - isValid = Valid()
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool }
      @endrow
    @endtable
    @par Description
              
    Tests the stream is valid.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Will return false if stream is not valid (indicates Create was not done) }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par Examples
              
    @code
	STDFV4Stream STDF = GetSTDFV4Stream(false);
	if (STDF.Valid()) {    
    @endcode
    */
    bool Valid() const;                                            // Will return false if stream is not valid (indicates Create was not done)
    /**
    @par Synopsis
    
    - initNeeded = NeedFileSetup()
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool }
      @endrow
    @endtable
    @par Description
              
    Checks if the STDF file needs to be initialized.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ return true until FAR is written\, indicates need for initialization }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par Examples
              
    @code
if (STDF.NeedFileSetup()) {
			// Setup optimization upon open of the file
	STDF.SetOptimization(GetEnableFullOpt() ? STDFV4Stream::FullOptimization : STDFV4Stream::STDFOptimization);
	// Write FAR
	STDF.Write(STDFV4_FAR());
    @endcode
    @par See also
    - NeedWaferSetup() 
    */
    bool NeedFileSetup() const;                                    // Will return true until FAR is written, indicates need for initialization
    /**
    @par Synopsis
    
    - initNeeded = NeedWaferSetup()
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool }
      @endrow
    @endtable
    @par Description
              
    Checks if the STDF file needs to be initialized with wafer info
    on start of wafer.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Will return true until first WIR is written (WCR should proceed) }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par Examples
              
    @code
if (STDF.NeedWaferSetup()) {
	// Write WCR
    @endcode
    */
    bool NeedWaferSetup() const;                                   // Will return true until first WIR is written (WCR should proceed)
    /**
    @par Synopsis
    
    - underway = PartStarted(SITE site)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool }
      @endrow
    @endtable
    @par Description
              
    Detects whether the per-devices records have started but not finished.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Will return true once PIR is written\, will return false after PRR is written }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    */
    bool PartStarted(SITE site) const;                             // Will return true once PIR is written, will return false after PRR is written
    /**
    @par Synopsis
    
    - summaryNeeded = NeedSummary()
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool }
      @endrow
    @endtable
    @par Description
              
    Detects that the MRR needs to be written.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ Will return true once content has been added to file\, false after MRR is written }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    */
    bool NeedSummary() const;                                      // Will return true once content has been added to file, false after MRR is written

    // Stream setup
    /**
    @par Synopsis
    
    - SetOptimization(OptLevel)
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ #OptimizationLevel OptLevel }
         @cell{ I }
         @cell{ #STDFOptimization or #FullOptimization }
      @endrow
    @endtable
    @par Description
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ OptLevel }
         @cell{ Change the optimization level }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par Examples
              
    @code
STDF.SetOptimization(GetEnableFullOpt() ? STDFV4Stream::FullOptimization : STDFV4Stream::STDFOptimization);
    @endcode
    @par See also
    - GetOptimization() 
    */
    void SetOptimization(OptimizationLevel OptLevel);                       // Change the optimization level
    
    /**
    @par Synopsis
    
    - OptLevel = GetOptimization()
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ #STDFOptimization or #FullOptimization }
      @endrow
    @endtable
    @par Description
    
    Get current optimization level.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ One of #OptimizationLevel }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par See also
    - SetOptimization() 
    */
    OptimizationLevel GetOptimization() const;                     // Get current optimization level
    
    
    /**
    @par Synopsis
    
    - success = Write(rec);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ STDFV4_BaseRecord &rec }
         @cell{ I }
         @cell{ Record to be written. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool }
      @endrow
    @endtable
    @par Description
              
    Write a record to the stream.
             
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ rec }
         @cell{ Record to be written. }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ false if file is not open or any other error\, MRR will close file }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par Examples
              
    @code
    STDF.Write(STDFV4_FAR());
    @endcode
    */
    bool Write(const STDFV4_BaseRecord &rec);                      // Write a record to the stream, false if file is not open or any other error, MRR will close file
    /**
    @par Synopsis
    
    - UnisonPinMap();
    
    @par Description
            
    Write PMRs to represent the Unison pin map (will use phy_nam for pin name)
              
    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par Examples
              
    @code
	// Write PMR
	STDF.UnisonPinMap();
    @endcode
    @par See also
    - UnisonPinGroups() 
    */
    void UnisonPinMap();                                           // Write PMRs to represent the Unison pin map (will use phy_nam for pin name)
    /**
    @par Synopsis
    
    - UnisonPinGroups();
    
    @par Description
    
    Write PGRs to represent the Unison pin groups.          

    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par Examples
              
    @code
	// Write PGR
	STDF.UnisonPinGroups();
    @endcode
    @par See also
    - UnisonPinMap() 
    */
    void UnisonPinGroups();                                        // Write PGRs to represent the Unison pin groups
    /**
    @par Synopsis
    
    - SetSiteConfiguration();
    
    @par Description
    
    Write DTRs with Extended Site Configuration for greater than 255 sites.         

    @par Context
              
    Only used in the writing of the STDF record data.
              
    @par Examples
              
    @code
	// Write DTR
	STDF.ExtendSiteConfiguration(LoadedSites);
    @endcode
   */
    void SetSiteConfiguration(const Sites &);               // Write DTRs for greatere than 256 sites.

    static STDFV4Stream NullSTDFV4Stream;                          ///< What is returned on error, use Valid method or compare returned to this one
private:
    int Slot;

    friend class STDFV4Interface;
    friend class ::UTLDatalogMethod;

    // Access for instance
            // Obtain a STDFV4Stream instance for specified slot, return a reference to new instance
            // or a reference to NullSTDFV4Stream if stream is already created for this slot or if
            // slot is not assigned to a valid Binary datalog method.
    static STDFV4Stream ObtainSTDFV4Stream(int dlog_slot, bool lock_stream = false);
            // Get a STDFVRStream instance for specified slot if available. Will return a reference
            // to NullSTDFV4Stream if the stream has not been created or if the stream is private
            // or if the slot is not assigned to a valid Binary datalog method.
    static STDFV4Stream GetSTDFV4Stream(int dlog_slot);
};
/** @} */
// ***************************************************************************** 
/** @defgroup STDFV4DatalogStreamIntf STDFV4 Stream Interface
@ingroup STDFV4DatalogMethodAPIs
@{
*/
/// @details 
/// @par STDFV4Interface class
/// This class is supplied to the end user to allow additions to the open STDFV4
/// stream/s. The typical need for this class is to add direct text (DTR) or records
/// specific to the application using the GDR. But there is nothing stopping an
/// application from applying it's own STDFV4 solutions. The datalog methods that
/// create the streams have the ability to lock out this feature upon creation of
/// the stream.

/** @brief Defines STDFV4 Datalog interface APIs */
class STDFV4Interface {
public:
  
    /**
    @par Synopsis
    
    - streamCount = GetNumStreams();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ int }
      @endrow
    @endtable
    @par Description
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ return the number of available STDFV4Stream classes }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    */
     static int GetNumStreams();                                  // Will return the number of available STDFV4Stream classes
    /**
    @par Synopsis
    
    - writeableCount = GetNumWriteableStreams();
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ int }
      @endrow
    @endtable
    @par Description
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ return the number of writeable (unlocked) streams }
      @endrow
    @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    */
     static int GetNumWriteableStreams();                         // Will return the number of writeable (unlocked) streams
     
    /**
    @par Synopsis
    
    - wrote = Write(rec);
    
    @starttable
      @startrow
         @header{ Argument }
         @header{ In/Out }
         @header{ Acceptable Values }
      @endrow
      @startrow
         @cell{ STDFV4_BaseRecord &rec }
         @cell{ O }
         @cell{ Record to write }
      @endrow
      @startrow
         @cell{ Return }
         @cell{ O }
         @cell{ bool }
      @endrow
    @endtable
    @par Description
    Will iterate all writeable streams and add content.
              
    @starttable
      @startrow
         @header{ Argument }
         @header{ Description }
      @endrow
      @startrow
         @cell{ rec }
         @cell{ Record to write }
      @endrow
       @startrow
         @cell{ Return }
         @cell{ Will return false if nothing is written. }
      @endrow
   @endtable
    @par Context
              
    Only used in the writing of the STDF record data.
              
    */
     static bool Write(const STDFV4_BaseRecord &rec);             // Will iterate all writeable streams and add content. Will return false if nothing is written
private:
};
/** @} */
/** @} */

};	// namespace UTL

#endif // DATALOG_METHOD_H

