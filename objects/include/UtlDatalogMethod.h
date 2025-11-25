#pragma once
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
 * Defines internal DatalogMethod object which is hidden from the user.
 * A pointer to this object is contained in the user UTL::DatalogMethod object.
 * 
 * The UtlDatalogMethod.cpp implementation contain both:
 *  UTL::DatalogMethod implementation with transfer methods.
 *  internal UtlDatalogMethod object and various local / private 
 *    helper objects only used / visible in the .cpp file.
 *
*/
#include <boost/function.hpp>
#include <boost/filesystem.hpp>
#include "DatalogMethod.h"
#include "include/user/DatalogData.h"
#include <map>
#include <string>
#include <queue>
#include <vector>
#include <set>
#include <pthread.h>

class UTLDatalogAttribute;
namespace UTL { class ShmooData; class DatalogData; }  				// forward declaration

/**
 * Unison Internal class for DatalogMethod
 *
 */
class UTLDatalogMethod
{
public:
    UTLDatalogMethod(const char *format);
    UTLDatalogMethod(const char **formats);
    virtual ~UTLDatalogMethod();

    //! Register Datalog Event
    void RegisterEvent(const char *eventType, UTL::DatalogMethod::BaseMethodCallback *callback);

    //! Register Datalog Attribute
    void RegisterAttribute(UTL::DatalogAttribute &attribute, const char *name, bool value);

    //!
    bool SetAttribute(const char *name, bool value);

    //!
    void SetOutput(const char *format, std::ostream *destination);

    void SetFormatMode(bool fail_only_mode);

    int GetDatalogSlot() const;

    UTL::STDFV4Stream GetSTDFV4Stream(bool make_private) const;
    UTL::RITDatabaseWriter &    GetRITDatabaseWriter(bool make_private) const;
    UTL::RITStreamWriter &      GetRITStreamWriter(bool make_private) const;

    //! Just for compatibility.
    //??void SetOutput(const char *format, FILE *fp);

    int GetNumFormats() const;
    const char *GetFormatName(int index) const;

    int GetNumAttributes() const;
    const char *GetAttributeName(int index) const;
    bool GetAttributeValue(int index) const;    

    void InvokeCallback(const char *eventType, const UTL::DatalogBaseUserData *user_data = NULL, bool doSignal = true);

    UTLDatalogMethod(const UTLDatalogMethod&) = delete;
    UTLDatalogMethod &operator=(const UTLDatalogMethod&) = delete;

    static UTLDatalogMethod *accessUserUtlMethod(UTL::DatalogMethod*);

    void setOpenFileName(const std::string&);
    void resetRITdbOutputs();

    // Internal use - does not allocate if they aren't set yet
    // These methods should not be used from multiple threads at the same time for the same datalogger slot.
    std::unique_ptr<UTL::RITDatabaseWriter> const & GetRITDatabaseWriterPtr() const
    {
        return m_RITDatabaseWriter;
    }
    std::unique_ptr<UTL::RITStreamWriter> const & GetRITStreamWriterPtr() const
    {
        return m_RITStreamWriter;
    }

private:
    struct UserRITDataHandler;
    // internal 
    void Initialize(int slot = -1);
    void Disable();
    void ClearBuffer();
    void HandleQueueData(std::unique_ptr<UTL::DatalogData> &&);
    void ProcessQueue();
    void EndCTest();

    typedef std::map<std::string, std::pair<std::unique_ptr<UTL::DatalogMethod::BaseMethodCallback>, boost::function<bool (UTLDatalogMethod const&)> > > callbacks_type;

    std::vector<std::string> m_formats;
    callbacks_type m_callbacks;
    typedef std::map<std::string, UTLDatalogAttribute*> AttributeMap;
    AttributeMap m_attributes;

    //void ThreadMethod();
    //pthread_t       threadId;
    //pthread_mutex_t mutex;
    //pthread_cond_t  wakeUp;

    std::queue<std::unique_ptr<UTL::DatalogData>> m_dataQueue;
    bool m_goAway;
    //int jobsLeftToDo;

    // for ctest
    typedef std::vector<std::unique_ptr<UTL::DatalogData>> SectionData;
    typedef std::vector<SectionData>        SectionDataArr;
    SectionDataArr m_sectionDataArr;

    std::string   m_format;
    std::ostream *m_destination;

    int m_dlogSlot;
    bool m_inFailOnly;

    std::string m_openFilename;
    mutable std::unique_ptr<UTL::RITDatabaseWriter> m_RITDatabaseWriter;
    mutable std::unique_ptr<UTL::RITStreamWriter>   m_RITStreamWriter;

    //*************************************************************************
    //*************************************************************************
    //*************************************************************************
    //};
    //class UTLDatalogManager {
 public:
    //UTLDatalogManager() = delete; // Only has global interface.
    //~UTLDatalogManager() = delete; // Only has global interface.
    //UTLDatalogManager(const UTLDatalogManager&) = delete;
    //--------------------------------------------------------------------
    // Global Public interface:
    enum CHARACTERIZATION_MODE
    {
        CHARACTERIZATION_LEARN,
        CHARACTERIZATION_EXECUTE,
        CHARACTERIZATION_OFF
    };

    static void UninstallMethods();
    static void UninstallMethod(int index);
    static void InstallDatalogMethod(int index, const char *name, UTL::DatalogMethod &method, bool immediate_mode, bool load_method, bool isILQA = false);
    static bool DatalogMethodInstalled(int index);
    static void EnableDatalogMethod(int index, bool is_enabled, bool is_fail_only);
    static void DoCollection(const char *eventType, const UTL::DatalogBaseUserData *user_data = NULL, bool hasFail = false, bool skipLocked = false);
    static void DoStartOfTest();
    static void DoEndOfTest();
    static void DoEndCTest();
    static bool DoSummary(bool is_partial, bool unload = false);
    static void FlushBuffers();
    static void DoStartOfWafer();

    static void SetupDatalogEnables();
    static void GetDatalogEnable(bool &has_dlog_on, bool &has_dlog_failonly);           // merged result of all indexes

    static bool GetTSREnable();
    static void UpdateTSREnable();

    static void SetMasterControl(bool disable);
    static bool GetMasterControl();

    static void SetStopCollection(bool disable);
    static bool GetStopCollection();

    static void SetUnloadFlag(bool unload);
    static void SetEndOfWaferFlag(bool eow);

    static int  GetEOTTransactionCount();
    static void IncEOTTransactionCount();

    // For STDF stream: Opens the STDF output stream to 'strm' for unit testing
    // For ASCII stream: Sets _outputBuff to the provided stream for unit testing
    static void SetOutputStream(int slot, std::ostream & strm);
    static void ClearOutputStream(int slot);

    // Set the characterization mode. 
    // "Learn" registers test results and reports their values. 
    // "Execute" only reports values for already registered results.
    // No Datalog stream output is generated in the "Learn" and "Execute" 
    // modes. The ShmooData argument is required in those modes.
    static void SetCharacterizationMode (UTLDatalogMethod::CHARACTERIZATION_MODE mode, UTL::ShmooData *shmoo_data = NULL);

    // Get the characterization mode:
    static UTLDatalogMethod::CHARACTERIZATION_MODE GetCharacterizationMode();

    // Used to set the characterization counter that is used as part of the result name.
    static void SetCharacterizationCounter(unsigned int counter);

    // Used to get the characterization counter that is used as part of the result name.
    static unsigned int GetCharacterizationCounter();

    static UTL::ShmooData *GetShmooData();

    static boost::filesystem::path TranslateDatalogFilename(std::string const&, bool isILQA);

    // Internal UTLDatalogMethod access.
    static void mngrClearInstalledMethods(int slot);
    static bool dfltCheckForEndOfWafer(UTLDatalogMethod const &);
    static bool dfltCheckForEndOfLot(UTLDatalogMethod const &);
};
typedef UTLDatalogMethod UTLDatalogManager;

class DatalogStopDoCollection
{
    public:
    DatalogStopDoCollection(bool disable = true) { UTLDatalogMethod::SetStopCollection(disable); }
    ~DatalogStopDoCollection() { UTLDatalogMethod::SetStopCollection(false); }
};

