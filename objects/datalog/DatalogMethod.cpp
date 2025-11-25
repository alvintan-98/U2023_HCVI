/****************************************************************************\
* (c) Copyright 2002-2018, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/

/*! @file
 *
 * ***********************
 * *** DatalogMethod.cpp split into 3 seperate files:
 *   StdfServer.cpp     - All STDF related objects.
 *   DatalogManager.cpp - The static manager functions of the DatalogMethod.
 *   DatalogMethod.cpp  - UtlDatalogMethod object interface.
 *
 * ***********************
 * DatalogMethod.cpp - Implementation contains:
 *
 *  UTL::DatalogMethod implementation with transfer methods.
 *  internal UtlDatalogMethod object and various local / private 
 *    helper objects only used / visible in the .cpp file.
 *
*/

#include "UtlDatalogMethod.h" // First include to assure can compile standalone.

#include "UtlDatalogAttribute.h"
#include "RunTimeData.hxx"
#include "thread_exception.hxx"

#include "StdfServer.h"

using UTL::DatalogMethod; // Provides UTL::DatalogMethod implementation.
using namespace UTL;
using namespace LTXC;

namespace {
    unsigned int *lcl_resetFlag = NULL;
    unsigned int lcl_resetFlagCompare = 0;

// The following must be kept in the order of the DatalogMethod::SystemEvents enum
    const char *lcl_SystemDatalogEvents[] = {
    "StartOfTest",                      // called before the Flow is executed
    "EndOfTest",                        // called after Flow execution has completed
    "ProgramLoad",                      // called at end of OnLoad execution
    "ProgramUnload",                    // called just before the program is unloaded
    "ProgramReset",                     // called after program reset has finished
    "Summary",                          // called upon user Summary request
    "EndOfWafer",                       // called upon end of wafer event
    "EndOfLot",                         // called upon end of lot event
    "StartTestNode",                    // called when a Test FlowNode is entered
    "StartTestBlock",                   // called when a Test Block is entered
    "ParametricTest",                   // user Parametric test event
    "ParametricTestArray",              // user Parametric test array event
    "FunctionalTest",                   // user Functional test event
    "Text",                             // user Text event
    "Generic",                          // user Generic event
    "ScanTest",                         // user Scan event
    "MemoryTest",                       // user Memory event
    "StartOfWafer",                     // called upon start of wafter event
    "StartOfLot",                       // called upon start of lot event
};
}

//====================================================================
//== UTL::DatalogMethod == USER SECTION 
//====================================================================

const char *DatalogMethod::GetSystemEventName(SystemEvents event)
{
    if ((event >= 0) && (event < (sizeof(lcl_SystemDatalogEvents)/sizeof(lcl_SystemDatalogEvents[0]))))
        return lcl_SystemDatalogEvents[event];
    return "";
}

DatalogMethod::DatalogMethod(const char *format)
{
    utlMethod = new UTLDatalogMethod(format); 
}

DatalogMethod::DatalogMethod(const char **formats)
{
    utlMethod = new UTLDatalogMethod(formats); 
}

DatalogMethod::~DatalogMethod()
{
    delete utlMethod;
}

bool DatalogMethod::SetAttribute(const char *name, bool value)
{
    return utlMethod->SetAttribute(name, value);
}

void DatalogMethod::SetOutput(const char *uFormat, std::ostream *osDest)
{
    return utlMethod->SetOutput(uFormat, osDest);
}

void DatalogMethod::SetFormatMode(bool fail_only_mode)
{
    utlMethod->SetFormatMode(fail_only_mode);
}

void DatalogMethod::DoAction(const char *eventType, const DatalogBaseUserData *user_data)
{
    utlMethod->InvokeCallback(eventType, user_data);
}

int DatalogMethod::GetNumFormats() const
{
    return utlMethod->GetNumFormats();
}

const char *DatalogMethod::GetFormatName(int index) const
{
    return utlMethod->GetFormatName(index);
}

int DatalogMethod::GetNumAttributes() const
{
    return utlMethod->GetNumAttributes();
}

const char *DatalogMethod::GetAttributeName(int index) const
{
    return utlMethod->GetAttributeName(index);
}

bool DatalogMethod::GetAttributeValue(int index) const
{
    return utlMethod->GetAttributeValue(index);
}

int DatalogMethod::GetDatalogSlot() const
{
    return utlMethod->GetDatalogSlot();
}

STDFV4Stream DatalogMethod::GetSTDFV4Stream(bool make_private) const
{
    return utlMethod->GetSTDFV4Stream(make_private);
}

RITDatabaseWriter & DatalogMethod::GetRITDatabaseWriter(bool make_private) const
{
    return utlMethod->GetRITDatabaseWriter(make_private);
}

RITStreamWriter & DatalogMethod::GetRITStreamWriter(bool make_private) const
{
    return utlMethod->GetRITStreamWriter(make_private);
}

DatalogMethod::OutputType DatalogMethod::
GetOutputType(const char *format) const
{
    if (format != NULL) {
	if (strcmp(format, "ASCII") == 0)
	    return ASCII;
	if (strncmp(format, "STDF", 4) == 0)
	    return BINARY;
    }
    return UNKNOWN;
}

bool DatalogMethod::
ValidateSetup(const char *format)
{
    return true;
}

DatalogMethod::DestinationTypes DatalogMethod::
GetValidDestinations(const char *format) const
{
    OutputType type = GetOutputType(format);
    switch(type) {
        case BINARY:       return DatalogMethod::DestinationTypes(FILE_DEST | SOCKET_DEST);
        case RIT_DATABASE: return FILE_DEST;
        case RIT_STREAM:   return INTERNAL_DEST;
        default:           return DatalogMethod::DestinationTypes(TRANSCRIPT_DEST | FILE_DEST | PRINTER_DEST | SOCKET_DEST);
    }
}

// Register Datalog Event

void DatalogMethod::RegisterEvent(const char *type, DatalogMethod::BaseMethodCallback *callback)
{
    utlMethod->RegisterEvent(type, callback);
}

// Register Datalog Attribute

void DatalogMethod::RegisterAttribute(DatalogAttribute &attribute, const char *name, bool value)
{
    utlMethod->RegisterAttribute(attribute, name, value);
}

//====================================================================
//=======================   INTERNAL SECTION   =======================
//====================================================================

struct UTLDatalogMethod::UserRITDataHandler final : UTL::DatalogMethod::BaseMethodCallback
{
    UserRITDataHandler(UTLDatalogMethod & method)
        : m_method(method)
    {

    }
    ~UserRITDataHandler() {}

    struct Data final : DatalogData
    {
        Data(UTLDatalogMethod & method, UTL::RITRows const & rows)
            : m_method(method)
            , m_rows(rows)
        {

        }
        void Format(const char *format, bool fail_only_mode, std::ostream &output)
        {
            auto & dbPtr = m_method.GetRITDatabaseWriterPtr();
            auto & strmPtr = m_method.GetRITStreamWriterPtr();
            if (dbPtr)
                dbPtr->Write(m_rows);
            if (strmPtr)
                strmPtr->Write(m_rows);
        }

        UTLDatalogMethod & m_method;
        UTL::RITRows m_rows;
    };

    DatalogData *Execute(const DatalogBaseUserData * data)
    {
        UTL::RITRows const * rows = dynamic_cast<const UTL::RITRows *>(data);
        if (rows)
            return new Data(m_method, *rows);
        return nullptr;
    }

    UTLDatalogMethod & m_method;
};

UTLDatalogMethod::UTLDatalogMethod(const char *pFormat)
    : m_goAway(true)
    , m_dlogSlot(-1)
    , m_destination(&std::cout) // Crash protection
    , m_inFailOnly(false)
{
    m_formats.push_back(pFormat);
    m_callbacks["EndOfWafer"].second = &UTLDatalogManager::dfltCheckForEndOfWafer;
    m_callbacks["EndOfLot"].second = &UTLDatalogManager::dfltCheckForEndOfLot;

    // We will by default handle UserRITData, but provide a way to override it:
    m_callbacks["UserRITData"].first.reset(new UserRITDataHandler(*this));
}

UTLDatalogMethod::UTLDatalogMethod(const char **pFormats)
    : m_goAway(true)
    , m_dlogSlot(-1)
    , m_destination(&std::cout) // Crash protection
    , m_inFailOnly(false)
{
    for (int i = 0; pFormats[i]; ++i)
        m_formats.push_back(pFormats[i]);
    m_callbacks["EndOfWafer"].second = &UTLDatalogManager::dfltCheckForEndOfWafer;
    m_callbacks["EndOfLot"].second = &UTLDatalogManager::dfltCheckForEndOfLot;

    // We will by default handle UserRITData, but provide a way to override it:
    m_callbacks["UserRITData"].first.reset(new UserRITDataHandler(*this));
}

void UTLDatalogMethod::Initialize(int slot)
{
    // Initialize some defaults.
    m_dlogSlot = slot;

    if (m_goAway) {
        m_destination = &std::cout;
        m_goAway = false;

    // Start the formatting thread.
        //mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
        //pthread_cond_init(&wakeUp, 0);
        //pthread_create(&threadId, 0, ThreadFunc, this);
    }
}

void UTLDatalogMethod::
Disable()
{
    if (!m_goAway) {
	ClearBuffer();
    // Tell the formatting thread to go away.
    {
            //MutexLock mtx(mutex);
            m_goAway = true;
            //pthread_cond_signal(&wakeUp);
    }

    // Wait for it to actually happen.
        //pthread_join(threadId, 0);
    }
    
    // Make sure to close any RIT outputs
    m_RITDatabaseWriter.reset();
    m_RITStreamWriter.reset();

    m_dlogSlot = -1;
}

UTLDatalogMethod::~UTLDatalogMethod()
{
    int slot = m_dlogSlot;
    Disable();
    // SPR148615 - uninstall this method from the array of datalogs when destructing
    if (slot != -1)
        UTLDatalogManager::mngrClearInstalledMethods(slot);

    // We don't own the attribute pointers so don't delete them directly.
    for(AttributeMap::iterator ait(m_attributes.begin()), etr(m_attributes.end()); ait != etr; ++ait)
	ait->second->DecRefCount();
}

/*
void *UTLDatalogMethod::ThreadFunc(void *arg)
{
// Reduce (nice) the priority of the thread??

    UTLDatalogMethod *method = static_cast<UTLDatalogMethod *>(arg);
    method->ThreadMethod();
    return 0;
}

static pthread_cond_t FmtDone = PTHREAD_COND_INITIALIZER;
static pthread_mutex_t FmtExecMutex = PTHREAD_MUTEX_INITIALIZER;

void UTLDatalogMethod::ThreadMethod()
{
    while (1)
    {
        CondSignal cond(FmtDone); // temporary serialization of formatter - causes pthread_cond_signal(&FmtDone); at end of loop

        // Wait for something to arrive in the format queue.
        // We have to lock before using the m_dataQueue variable.

        // Mutex locked block
        {
            MutexLock mtx(mutex);

            // We need a while loop just in case the wait has a spurrious
            // return (which may occur according to the manual).

            while (m_dataQueue.empty())
            {
                // Are we done yet?

                if (m_goAway)
                    return;

                // Wait for something to happen.

                pthread_cond_wait(&wakeUp, &mutex);
            }
            ProcessQueue();
        }
    }
}
*/
void UTLDatalogMethod::ProcessQueue()
{
    // There is now something in the queue (and we own the lock).
    // Note - the below statement is not currently accurate.
    // The lock is not being given up. Further, the code that handles
    // executing the datalog code grabs the FmtExecMutex mutex which would
    // also need to be solved to prevent this from executing serially.

    // Quickly get the data out of the queue and give up the lock
    // so that the producer won't be delayed. It can then put
    // more data into the queue.

    // MutexLock mtx(mutex);
    while (!m_dataQueue.empty())
    {
        std::unique_ptr<DatalogData> data = std::move(m_dataQueue.front());
        m_dataQueue.pop();
        // Process the data at our own leasure.
        HandleQueueData(std::move(data));
    }
}

void UTLDatalogMethod::HandleQueueData(std::unique_ptr<DatalogData> && data)
{
    //MutexLock mtx(FmtExecMutex); // Serialize SV access
    // Catch internal STDF errors
    try
    {
        try
        {
            if ((lcl_resetFlag == NULL) || (*lcl_resetFlag == lcl_resetFlagCompare)) // not a user reset condition
               data->Format(m_format.c_str(), m_inFailOnly, *m_destination);
            data.reset();
        }
        // STDF Object was too big
        catch(std::overflow_error & ex)
        {
            UTL_ReportError(UTL_ERR_INVALID_OBJECT, ex.what());
        }
        catch(std::out_of_range & ex)
        {
            UTL_ReportError(UTL_ERR_INSUFFICIENT_DATA, ex.what());
        }
        // Ignore ResetExecution - thrown from a reported error, no need to re-report it
            catch(Exception::ResetExecution & ex)
        {
        }
        // Other errors
        catch(std::exception & ex)
        {
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, ex.what());
        }
    }
    catch (std::exception & ex)
    {
        // Ignore exception as if it didn't happen, UTL_ReportError above should have reported it
        // continue execution as normal
    }
        Exception::ResetExecution::clearException();
        }

bool UTLDatalogMethod::SetAttribute(const char *name, bool value)
{
    AttributeMap::iterator it(m_attributes.find(name));
    if (it == m_attributes.end())
	return false;

    it->second->SetValue(value);

    return true;
}

void UTLDatalogMethod::SetOutput(const char *uFormat, std::ostream *uDest)
{
    m_format      = uFormat;
    m_destination = uDest;
}

void UTLDatalogMethod::SetFormatMode(bool fail_only_mode)
{
    m_inFailOnly = fail_only_mode;
}

void UTLDatalogMethod::InvokeCallback(const char *eventType, const DatalogBaseUserData *user_data, bool doSignal)
{
    // Has this method registered a callback for the event type?
    callbacks_type::iterator cb(m_callbacks.find(eventType));
    if (cb == m_callbacks.end())
	return;

    // SPR144324
    if (cb->second.second && !cb->second.second(*this))
        return;

    if (!cb->second.first)
        return;

    // Invoke the callback and store any data it returns for later formating.

    std::unique_ptr<DatalogData> data { cb->second.first->Execute(user_data) };
    if (data && m_goAway == false) {
        int section = ev_RunTime.GetActiveSection();
        if (section >= 0) { // add to the section queue
            if (section >= m_sectionDataArr.size())
                m_sectionDataArr.resize(section + 1);
            m_sectionDataArr[section].push_back(std::move(data));
        }
        else {
            //MutexLock mtx(mutex);
            m_dataQueue.push(std::move(data));       // Must add to queue before signalling.

            // CHAR: a runtime mutex was added to all object accessors
            // Because of this mutex, and the fact the DatalogData is
            // deleted from within the datalog thread, there was a deadlock.
            // The DLOG BIF code grabbed the mutex, then the destructor of an
            // object accessor in a DatalogData child class tried to grab the
            // mutex and deadlocked.

            // doSignal is true for immediate mode
            // If true, we need to process the queue in order immediately
            // Do this in the current thread to avoid mutex deadlocks
            if (doSignal)
                ProcessQueue();
        }
    }
}

void UTLDatalogMethod::ClearBuffer()
{
    //MutexLock mtx(mutex);
    m_dataQueue = {};
}

void UTLDatalogMethod::EndCTest()
{
    if (m_goAway)
        return;

    // add all section data to the main queue
    for (SectionDataArr::iterator itr = m_sectionDataArr.begin(); itr != m_sectionDataArr.end(); ++itr) {
        //MutexLock mtx(mutex);
        for(SectionData::iterator sItr((*itr).begin()), etr((*itr).end()); sItr != etr; ++sItr)
            m_dataQueue.push(std::move(*sItr));
    }

    // clear the array
    m_sectionDataArr.clear();
}

// Register Datalog Event
void UTLDatalogMethod::RegisterEvent(const char *type, DatalogMethod::BaseMethodCallback *callback)
{
    m_callbacks[type].first.reset(callback);   // Only one of each type.
}

// Register Datalog Attribute
void UTLDatalogMethod::RegisterAttribute(DatalogAttribute &attribute, const char *name, bool value)
{
    // Has this name already been registered?
    AttributeMap::iterator it(m_attributes.find(name));
    if (it != m_attributes.end()) {
	// Yes, so let's use the existing registered UTLDatalogAttribute.

	UTLDatalogAttribute *prev = attribute.utlAttribute;

	attribute.utlAttribute = it->second;
	attribute.utlAttribute->IncRefCount();

	prev->DecRefCount();
    }
    else
    {
	// Has the attribute been registered before?

	if (attribute.utlAttribute)
	    attribute.utlAttribute->DecRefCount();

	attribute.utlAttribute = new UTLDatalogAttribute;
	attribute.utlAttribute->IncRefCount();
        m_attributes[name] = attribute.utlAttribute;
        m_attributes[name]->IncRefCount();
    }

    attribute.utlAttribute->SetValue(value);
}

int UTLDatalogMethod::GetNumFormats() const
{
    return m_formats.size();
}

const char *UTLDatalogMethod::GetFormatName(int index) const
{
    if ((index >= 0) && (index < m_formats.size()))
        return m_formats[index].c_str();
    return NULL;
}

int UTLDatalogMethod::GetNumAttributes() const
{
    return m_attributes.size();
}

const char *UTLDatalogMethod::GetAttributeName(int index) const
{
    if ((index >= 0) && (index < m_attributes.size())) {
        int cnt = 0;
        for(AttributeMap::const_iterator itr(m_attributes.begin()), etr(m_attributes.end()); itr != etr; ++itr) {
	    if (cnt == index)
                return itr -> first.c_str();
	    cnt++;
	}
    }
    return NULL;
}

bool UTLDatalogMethod::GetAttributeValue(int index) const
{
    if ((index >= 0) && (index < m_attributes.size())) {
        int cnt = 0;
        for(AttributeMap::const_iterator itr(m_attributes.begin()), etr(m_attributes.end()); itr != etr; ++itr) {
            if ((cnt == index) && (itr -> first.c_str() != NULL)) {
                UTLDatalogAttribute *attr(itr -> second);
		if (attr != NULL) 
		    return attr -> GetValue();
		return false;
	    }
	    cnt++;
	}
    }
    return false;
}

int UTLDatalogMethod::GetDatalogSlot() const
{
    return m_dlogSlot;
}

STDFV4Stream UTLDatalogMethod::GetSTDFV4Stream(bool make_private) const
{
    return STDFV4Stream::ObtainSTDFV4Stream(m_dlogSlot, make_private);
}

RITDatabaseWriter & UTLDatalogMethod::GetRITDatabaseWriter(bool make_private) const
{
    // This method should not be used from multiple threads at the same time for the same datalogger slot.
    if (!m_RITDatabaseWriter) {
        m_RITDatabaseWriter.reset(new UTL::RITDatabaseWriter(m_openFilename.c_str()));
        std::cerr << "Opened datalog file " << m_openFilename << '\n';
        LTXC::Datalog::SetDatalogFlags(m_dlogSlot, make_private, LTXC::Datalog::BinaryType::RITdb);
    }
    return *m_RITDatabaseWriter;
}

RITStreamWriter & UTLDatalogMethod::GetRITStreamWriter(bool make_private) const
{
    // This method should not be used from multiple threads at the same time for the same datalogger slot.
    if (!m_RITStreamWriter) {
        m_RITStreamWriter.reset(new UTL::RITStreamWriter("tcp://localhost:1883"));
        if (m_RITStreamWriter->Valid()) {
            std::cerr << "Opened datalog stream to tcp://localhost:1883\n";
            LTXC::Datalog::SetDatalogFlags(m_dlogSlot, make_private, LTXC::Datalog::BinaryType::RITdb);
        }
    }
    return *m_RITStreamWriter;
}

UTLDatalogMethod *UTLDatalogMethod::accessUserUtlMethod(UTL::DatalogMethod *ptr)
{
    if (!ptr) return 0;
    return ptr->utlMethod;
}

void UTLDatalogMethod::setOpenFileName(const std::string &fName)
{
    m_openFilename = fName;
}

void UTLDatalogMethod::resetRITdbOutputs()
{
    m_RITDatabaseWriter.reset();
    m_RITStreamWriter.reset();
}
