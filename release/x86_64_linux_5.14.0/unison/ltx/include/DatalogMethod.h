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





// Future data events that are not hooked up yet
//    "MemoryTest"		- user Memory test event



class DatalogMethod
{
public:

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
	MemoryTest,     // not currently supported
        // Additional events
        StartOfWafer,
        StartOfLot
    };
    enum OutputType {		// formatter's basic output type
	ASCII,           // ASCII output
	BINARY,          // Binary output
	UNKNOWN,         // Default/Unknown output
	RIT_DATABASE,    // RIT database output
	RIT_STREAM       // RIT stream output
    };
    enum DestinationTypes {
        INTERNAL_DEST = 0x0,    // Self defined destination
        FILE_DEST = 0x1,        // Valid for File destination
        PRINTER_DEST = 0x2,     // Valid for Printer destination
        TRANSCRIPT_DEST = 0x4,  // Valid for Dataviewer destination
        SOCKET_DEST = 0x8       // Valid for Socket destination
    };

		// The following method will return an empty string upon any error

    static const char *GetSystemEventName(SystemEvents event);

    //! Constructor

    DatalogMethod(const char *format);

    //! Constructor
    DatalogMethod(const char **formats);

    //! Destructor

    virtual ~DatalogMethod();

    //! Set the value of an attribute. How to handle errors ??

    bool SetAttribute(const char *name, bool value);

    //!

    void SetOutput(const char *format, std::ostream *destination);
    

    void SetFormatMode(bool fail_only_mode);
    

    //! Invokes the registered event handler for this event type.

    void DoAction(const char *eventType, const DatalogBaseUserData *data = NULL);

    // Get the number of reported format names

    int GetNumFormats() const;
    // Get format name for specified index

    const char *GetFormatName(int index) const;
    // Get the number of registered Attributes names

    int GetNumAttributes() const;
    // Get Attribute name by index

    const char *GetAttributeName(int index) const;
    // Get Attribute value by index

    bool GetAttributeValue(int index) const;

    // will return datalog slot associated with this instance or -1 for non active method

    int GetDatalogSlot() const;

    // will get the STDFV4Stream object for this datalog slot if applicable.

    STDFV4Stream GetSTDFV4Stream(bool make_private = false) const;


    RITDatabaseWriter & GetRITDatabaseWriter(bool make_private = false) const;
    RITStreamWriter &   GetRITStreamWriter(bool make_private = false) const;

    // will return basic output type of specified format

    virtual OutputType GetOutputType(const char *format) const;

    virtual bool ValidateSetup(const char *format);

    virtual DestinationTypes GetValidDestinations(const char *format) const;
    class BaseMethodCallback
    {
    public:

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
};

// ***************************************************************************** 
// STDFV4 classes




class STDFV4_BaseRecord {
public:
    enum RecordType {
        NO_RECORD_TYPE,
        V4_FAR,                                 // File Attributes Record
        V4_ATR,                                 // Audit Trail Record
        V4_MIR,                                 // Master Information Record
        V4_MRR,                                 // Master Results Record
        V4_PCR,                                 // Part Count Record
        V4_HBR,                                 // Hardware Bin Record
        V4_SBR,                                 // Software Bin Record
        V4_PMR,                                 // Pin Map Record
        V4_PGR,                                 // Pin Group Record
        V4_PLR,                                 // Pin List Record
        V4_RDR,                                 // Retest Data Record
        V4_SDR,                                 // Site Description Record
        V4_WIR,                                 // Wafer Information Record
        V4_WRR,                                 // Wafer Results Record
        V4_WCR,                                 // Wafer Configuration Record
        V4_PIR,                                 // Part Information Record
        V4_PRR,                                 // Part Results Record
        V4_TSR,                                 // Test Synopsis Record (Summary)
        V4_PTR,                                 // Parametric Test Record
        V4_MPR,                                 // Multiple-Result Parametric Record
        V4_FTR,                                 // Functional Record
        V4_BPS,                                 // Begin Program Section Record
        V4_EPS,                                 // End Program Section Record
        V4_GDR,                                 // Generic Data Record
        V4_DTR,                                 // Datalog Text Record
        V4_VUR,                                 // Version Update Record
        V4_PSR,                                 // Pattern Sequence Record
        V4_STR,                                 // Scan Test Record
        END_RECORD_TYPE
    };

    STDFV4_BaseRecord(RecordType type);

    STDFV4_BaseRecord(const STDFV4_BaseRecord &);
    ~STDFV4_BaseRecord();

    STDFV4_BaseRecord &operator = (const STDFV4_BaseRecord &);

    RecordType GetType() const;
protected:
    RecordType Type;
    LTXC::STDFv4::Record *Ptr;
private:
    STDFV4_BaseRecord();
    friend class ::utl_STDFV4Stream;
    friend class STDFV4Stream;
};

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

class STDFV4_FAR : public STDFV4_BaseRecord {
public:
    STDFV4_FAR();
    STDFV4_FAR(const STDFV4_FAR &);
    ~STDFV4_FAR();
    STDFV4_FAR &operator = (const STDFV4_FAR &);
private:
};

// ******** ATR

class STDFV4_ATR : public STDFV4_BaseRecord {
public:
    STDFV4_ATR();
    STDFV4_ATR(const STDFV4_ATR &);
    ~STDFV4_ATR();
    STDFV4_ATR &operator = (const STDFV4_ATR &);


    void SetInfo(const StringS &command,                           // Use UTL_VOID to reset parameter
                 const FloatS &mod_time = UTL_VOID);               // Will set mod_tim parameter
private:
};

// ******** VUR

class STDFV4_VUR : public STDFV4_BaseRecord {
public:
    enum FileRev {
        V4_STANDARD = 0,						// original STDF V4
        V4_SCAN = 1,							// 2007.1 Scan
        V4_MEMORY = 2,							// 2010.1 Memory
        V4_SCAN_MEM = (V4_SCAN | V4_MEMORY)
    };
    STDFV4_VUR(FileRev rev = V4_STANDARD);
    STDFV4_VUR(const STDFV4_VUR &);
    ~STDFV4_VUR();
    STDFV4_VUR &operator = (const STDFV4_VUR &);
private:
};

// ******** MIR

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
    STDFV4_MIR();
    STDFV4_MIR(const STDFV4_MIR &);
    ~STDFV4_MIR();

    STDFV4_MIR &operator = (const STDFV4_MIR &);


    void Reset();                                                  // Put object back initial condition

    void SetInfo(const FloatS &setup_time,                         // Will set setup_t parameter, expects clock seconds
                 const FloatS &start_time,                         // Will set start_t parameter, expects clock seconds
                 int station_num = 1);                             // Will set stat_num parameter

    void SetCodes(char mode_code = ' ',                            // Will set mode_cod parameter
                  char retest_code = ' ',                          // Will set rtst_cod parameter
                  char prot_code = ' ',                            // Will set prot_cod parameter
                  char com_code = ' ');                            // Will set cmod_cod parameter

    void SetBurnInTime(const FloatS &burn_in_time);                // Will set burn_tim parameter

    void SetField(MIR_Field which,                                 // See MIR_Fields enum above
                  const StringS &str);                             // Will set parameter identified by which
private:
};
// ******** RDR
class STDFV4_RDR : public STDFV4_BaseRecord {
public:
    STDFV4_RDR();
    STDFV4_RDR(const STDFV4_RDR &);
    ~STDFV4_RDR();
    STDFV4_RDR &operator = (const STDFV4_RDR &);


    void SetHWBins(const IntS1D &bins = UTL_VOID);                // num_bins inferred from array size
    

    void SetBins(const ObjectS1D &bins = UTL_VOID);                // num_bins inferred from array size
    
private:
};
// ******** SDR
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
    STDFV4_SDR();
    STDFV4_SDR(const STDFV4_SDR &);
    ~STDFV4_SDR();
    STDFV4_SDR &operator = (const STDFV4_SDR &);

    void Reset();                                                  // Put object back initial condition

    void SetHeadNumber(int num);                                   // Defaults to one

    void SetSiteInfo(int group_num,                                // Will set site_grp parameter
                     const Sites &sites);                          // Will set site_cnt and site_num parameters

    void SetField(SDR_Fields which,                                // See SDR_Fields enum above
                  const StringS &type,                             // Will set _typ parameter for which
                  const StringS &id);                              // Will set _id parameter for which
private:
};
// ******** PMR 
class STDFV4_PMR : public STDFV4_BaseRecord {
public:
    STDFV4_PMR();
    STDFV4_PMR(const STDFV4_PMR &);
    ~STDFV4_PMR();
    STDFV4_PMR &operator = (const STDFV4_PMR &);

    void Reset();                                                  // Put object back initial condition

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

class STDFV4_PGR : public STDFV4_BaseRecord {
public:
    STDFV4_PGR();
    STDFV4_PGR(const STDFV4_PGR &);
    ~STDFV4_PGR();
    STDFV4_PGR &operator = (const STDFV4_PGR &);

    void Reset();                                                  // Put object back initial condition

    void SetInfo(unsigned int index,                               // Will set grp_indx parameter
                 const StringS &name,                              // Will set grp_nam parameter
                 const PinML &pins);                               // Will set indx_cnt and pmr_indx fields
    void SetInfo(const PinML &pins);                               // Will get ID, name, and content from PinML
private:
    PinML Pins;
    friend class STDFV4Stream;
};
// ******** PLR 

class STDFV4_PLR : public STDFV4_BaseRecord {
public:
    STDFV4_PLR();
    STDFV4_PLR(const STDFV4_PLR &);
    ~STDFV4_PLR();
    STDFV4_PLR &operator = (const STDFV4_PLR &);

    void Reset();                                                  // Put object back initial condition
private:
};
// ******** WCR 

class STDFV4_WCR : public STDFV4_BaseRecord {
public:
    STDFV4_WCR();
    STDFV4_WCR(const STDFV4_WCR &);
    ~STDFV4_WCR();
    STDFV4_WCR &operator = (const STDFV4_WCR &);

    void Reset();                                                  // Put object back initial condition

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


// ***************************************************************************** 
// Grouping events
// ***************************************************************************** 
    // WIR, WRR, PIR, PRR, BPS, EPS, PSR

// ******** WIR 

class STDFV4_WIR : public STDFV4_BaseRecord {
public:
    STDFV4_WIR();
    STDFV4_WIR(const STDFV4_WIR &);
    ~STDFV4_WIR();
    STDFV4_WIR &operator = (const STDFV4_WIR &);

    void Reset();                                                  // Put object back initial condition

    void SetInfo(const FloatS &start_time,                         // Will program start_t parameter
                 const StringS &wafer_id = UTL_VOID,               // Will program wafer_id parameter
                 unsigned int test_head = 1,                       // Will program head_num parameter
                 unsigned int site_group = 255);                   // Will program site_grp, 255 for all sites, see SDR
private:
};

// ******** WRR

class STDFV4_WRR : public STDFV4_BaseRecord {
public:
    STDFV4_WRR();
    STDFV4_WRR(const STDFV4_WRR &);
    ~STDFV4_WRR();
    STDFV4_WRR &operator = (const STDFV4_WRR &);

    void Reset();                                                  // Put object back initial condition

    void SetCounts(const UnsignedS &part_count,                    // Will set part_cnt parameter
                   const UnsignedS &passing_count,                 // Will set good_cnt parameter
                   const UnsignedS &funct_count = UTL_VOID,        // Will set func_cnt parameter
                   const UnsignedS &retest_count = UTL_VOID,       // Will set rtst_cnt parameter
                   const UnsignedS &abort_count = UTL_VOID);       // Will set abrt_cnt parameter

    void SetIDs(const StringS &wafer_id,                           // Will set wafer_id parameter
                const StringS &fab_id = UTL_VOID,                  // Will set fabwf_id parameter
                const StringS &frame_id = UTL_VOID,                // Will set frame_id parameter
                const StringS &mask_id = UTL_VOID);                // Will set mask_id parameter

    void SetInfo(const FloatS &finish_time,                     // Will set finish_t parameter
                 const StringS &user_desc = UTL_VOID,              // Will set usr_desc parameter
                 const StringS &exec_desc = UTL_VOID,              // Will set exc_desc parameter
                 unsigned int test_head = 1,                       // Will program head_num parameter
                 unsigned int site_group = 255);                   // Will program site_grp, 255 for all sites, see SDR
private:
};

// ******** PIR

class STDFV4_PIR : public STDFV4_BaseRecord {
public:
    STDFV4_PIR();
    STDFV4_PIR(const STDFV4_PIR &);
    ~STDFV4_PIR();
    STDFV4_PIR &operator = (const STDFV4_PIR &);


    void SetInfo(SITE site = SITE_1,                               // Will program site_num parameter
                 unsigned int test_head = 1);                      // Will program head_num parameter
private:
};
// ******** PRR

class STDFV4_PRR : public STDFV4_BaseRecord {
public:
    enum PRR_RetestMode {
        NEW_PART,                                                  // new part in socket or on die
        REPACE_ON_WAFER,                                           // retest of previous same site, head, and wafer coords
        REPLACE                                                    // retest of previous same site and head
    };
    STDFV4_PRR();
    STDFV4_PRR(const STDFV4_PRR &);
    ~STDFV4_PRR();
    STDFV4_PRR &operator = (const STDFV4_PRR &);

    void Reset();                                                  // Put object back initial condition

    void SetResult(bool good_result,                               // Will set/reset abnormal end and results valid flags
                   bool part_passed,                               // Will set/reset P/F and result valid flags
                   PRR_RetestMode retest = NEW_PART,               // Will set/reset retest flags
                   SITE site = SITE_1,                             // Will program site_num parameter
                   unsigned int test_head = 1);                    // Will program head_num parameter

     void SetInfo(const FloatS &test_time,                         // Will program test_t parameter
                  const UnsignedS &num_tested,                     // Will program num_test parameter
                  const UnsignedS &hw_bin_num = UTL_VOID,          // Will program hard_bin parameter              
                  const UnsignedS &sw_bin_num = UTL_VOID,          // Will program soft_bin parameter              
                  const StringS &part_id = UTL_VOID,               // Will program part_id parameter              
                  const StringS &part_text = UTL_VOID,             // Will program part_txt parameter              
                  const IntS &x_coord = UTL_VOID,                  // Will program x_coord parameter              
                  const IntS &y_coord = UTL_VOID);                 // Will program y_coord parameter              

     void SetPartFix(const BasicVar &info = UTL_VOID);             // Must resolve to FloatS, FloatS1D, IntS, IntS1D, UnsignedS, UnsignedS1D, or StringS 
private:
};
// ******** BPS

class STDFV4_BPS : public STDFV4_BaseRecord {
public:
    STDFV4_BPS();
    STDFV4_BPS(const STDFV4_BPS &);
    ~STDFV4_BPS();
    STDFV4_BPS &operator = (const STDFV4_BPS &);


    void SetInfo(const StringS &seq_name = UTL_VOID);              // Will program seq_name parameter
private:
};
// ******** EPS

class STDFV4_EPS : public STDFV4_BaseRecord {
public:
    STDFV4_EPS();
    STDFV4_EPS(const STDFV4_EPS &);
    ~STDFV4_EPS();
    STDFV4_EPS &operator = (const STDFV4_EPS &);
private:
};
// ******** PSR

class STDFV4_PSR : public STDFV4_BaseRecord {
public:
	STDFV4_PSR();
	STDFV4_PSR(const STDFV4_PSR &);
	~STDFV4_PSR();
    STDFV4_PSR &operator = (const STDFV4_PSR &);
	void SetTestSequence(const StringS &name);
	void SetPatternInfo(const StringS1D &patterns, const UnsignedS1D &counts);
    static int FindTestSequence(const StringS &name);
private:
};


// ***************************************************************************** 
// Application level events
// ***************************************************************************** 
    // PTR, MPR, FTR, STR, DTR, GDR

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
    STDFV4_PTR();
    STDFV4_PTR(const STDFV4_PTR &);
    ~STDFV4_PTR();
    STDFV4_PTR &operator = (const STDFV4_PTR &);

    void Reset();                                                  // Put object back initial condition

    void SetInfo(unsigned int testid,                              // Absolute test number
                 const StringS &test_text,                         // System software will fill this out if not supplied
                 const StringS &alarm = UTL_VOID);                 // Will set alarm_id and update flags

    void SetContext(SITE site = SITE_1,                            // Defaults to site 1
                    unsigned int test_head = 1);                   // Defaults to head 1

    void SetResult(const TMResultS &result,                        // Test result
                   const BasicVar &value,                          // result parameter: FloatS, IntS, or UnsignedS. Will update flags
                   const FloatS &scale = UTL_VOID,                 // res_scal param. Will update flags
                   const StringS &format = UTL_VOID);              // c_resfmt param. Will update flags

    void SetLimit(PTR_Limit which,                                 // see PTR_Limit enum above
                  const BasicVar &value,                           // lo_limit or hi_limit: FloatS, IntS, or UnsignedS. Will update flags
                  const FloatS &scale = UTL_VOID,                  // llm_scal or hlm_scal. Will update flags
                  const StringS &format = UTL_VOID);               // c_llmfmt chlmfmt. Wlil update flags

    void SetUnits(const StringS &units);                                // Will set units and update flags

    void SetSpecs(const BasicVar &lo_spec = UTL_VOID,              // Will set lo_spec and update flags, FloatS, IntS, or UnsignedS
                  const BasicVar &hi_spec = UTL_VOID);             // Will set hi_spec and update flags, FloatS, IntS, or UnsignedS

        // optional direct flag control

    void SetTestFlag(PTR_TestFlag flag, bool set_to_one = true);        // test_flg parameter

    void SetParmFlag(PTR_ParmFlag flag, bool set_to_one = true);        // parm_flg parameter

    void SetOptFlag(PTR_OptFlag flag, bool set_to_one = true);          // opt_flg parameter
private:
};

// ******** MPR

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
    STDFV4_MPR();
    STDFV4_MPR(const STDFV4_MPR &);                                // Will get the stream from the other version
    ~STDFV4_MPR();
    STDFV4_MPR &operator = (const STDFV4_MPR &);                   // Will copy content but keep current stream

    void Reset();                                                  // Put object back initial condition
    void SetInfo(unsigned int testid,                              // Absolute test number
                 const StringS &test_text,                         // System software will fill this out if not supplied
                 const StringS &alarm = UTL_VOID);                 // Will set alarm_id and update flags
    void SetContext(SITE site = SITE_1,                            // Defaults to site 1
                    unsigned int test_head = 1);                   // Defaults to head 1

    void SetResult(const PinML &pins,                              // pins for results in value parameter
                   const TMResultS1D &result,                      // Test result
                   const BasicVar &value,                          // rtn_rslt param. FloatS1D, IntS1D, or UnsignedS1D. Will update flags
                   bool process_states = false,                    // set to true to have rtn_stat processed
                   const FloatS &scale = UTL_VOID,                 // res_scal param. Will update flags
                   const StringS &format = UTL_VOID);              // c_resfmt param. Wlil update flags

    void SetLimit(MPR_Limit which,                                 // see MPR_Limit enum above
                  const BasicVar &value,                           // lo_limit or hi_limit. FloatS1D, IntS1D, or UnsignedS1D. Will update flags
                  const FloatS &scale = UTL_VOID,                  // llm_scal or hlm_scal. Will update flags
                  const StringS &format = UTL_VOID);               // c_llmfmt chlmfmt. Wlil update flags

    void SetUnits(const StringS &units);                                // Will set units and update flags

    void SetInput(const FloatS &start,                             // Will set start_in and update flags
                  const FloatS &inc_value,                         // Will set incr_in and update flags
                  const StringS &input_units = UTL_VOID);          // Will set unit_in and update flags

    void SetSpecs(const BasicVar &lo_spec = UTL_VOID,              // Will set lo_spec and update flags, FloatS, IntS, or UnsignedS
                  const BasicVar &hi_spec = UTL_VOID);             // Will set hi_spec and update flags, FloatS, IntS, or UnsignedS

        // optional direct flag control

    void SetTestFlag(MPR_TestFlag flag, bool set_to_one = true);        // test_flg parameter

    void SetParmFlag(MPR_ParmFlag flag, bool set_to_one = true);        // parm_flg parameter
private:
    PinML Pins;
    friend class STDFV4Stream;
};
// ******** FTR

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

    STDFV4_FTR();
    STDFV4_FTR(const STDFV4_FTR &);                                // Will get the stream from the other version
    ~STDFV4_FTR();
    STDFV4_FTR &operator = (const STDFV4_FTR &);                   // Will copy content but keep current stream

    void Reset();                                                  // Put object back initial condition
    void SetInfo(unsigned int testid,                              // Absolute test number
                 const StringS &test_text,                         // System software will fill this out if not supplied
                 const StringS &alarm = UTL_VOID);                 // Will set alarm_id and update flags
    void SetContext(SITE site = SITE_1,                            // Defaults to site 1
                    unsigned int test_head = 1);                   // Defaults to head 1
        // SetFTRInfo will do equivalent

    void SetVector(const UnsignedS &cycle,                         // Will set cycl_cnt and update flags
                   const UnsignedS &vec,                           // Will set rel_vadr and update flags
                   const UnsignedS &rpt = UTL_VOID,                // Will set rept_cnt and update flags
                   const UnsignedS &vec_off = UTL_VOID);           // Will set vect_off and update flags
        // SetFTRInfo will do equivalent

    void SetFailInfo(const TMResultS &result,                      // Will set test_flag
                     const UnsignedS &nfails,                      // Will set num_fail and update flags
                     const IntS &xaddr = UTL_VOID,                 // Will set yfail_ad and update flags
                     const IntS &yaddr = UTL_VOID);                // Will set xfail_ad and update flags
        // Two alternatives. See SetFTRInfo method for integrated alternative.
        // SetReturn will set the fail_pin parameter.

    void SetReturn(const PinML &pins,                              // Pins to use
                   const StringS &pin_info,                        // String indexed by pin, each character is vendor specific
                   const std::vector<FTR_RetState> &lookup,        // Character to return state lookup indexed by character value
                   const StringS &text = UTL_VOID,                 // Will set rslt_txt parameter
                   bool set_fails = true,                          // create fail_pin array if true
                   bool set_stat = true);                          // create rtn_stat and rtn_indx arrays if true
    void SetReturn(const PinML &pins,                              // Pins to use
                   const std::vector<FTR_RetState> &pin_info,      // Return state per pin
                   const StringS &text = UTL_VOID,                 // Will set rslt_txt parameter
                   bool set_fails = true,                          // create fail_pin array if true
                   bool set_stat = true);                          // create rtn_stat and rtn_indx arrays if true
        // Two alternatives. See SetFTRInfo method for integrated alternative.
        // SetStates will set the spin_map parameter.

    void SetStates(const PinML &pins,                              // Pins to use
                   const StringS &pin_info,                        // String indexed by pin, each character is vendor specific
                   const std::vector<FTR_ProgState> &lookup,       // Character to return state lookup indexed by character value
                   const StringS &text = UTL_VOID);                // Will set prog_txt parameter
    void SetStates(const PinML &pins,                              // Pins to use
                   const std::vector<FTR_ProgState> &pin_info,     // Programmed state per pin
                   const StringS &text = UTL_VOID);                // Will set prog_txt parameter
        // SetFTRInfo will do equivalent

    void SetPatInfo(const StringS &pat,                            // Will set vect_nam field
                    const StringS &time_set = UTL_VOID,            // Will set tim_set field
                    const StringS &op_code = UTL_VOID,             // Will set op_code field
                    const IntS &pat_gen = UTL_VOID);               // Will set patg_num field
        // The SetFTRInfo method takes in the information passed back from
        // the digital driver GetPatternInfo and GetPatternPinInfo statements
        // and uses it to stuff the Vector, FailInfo, Return, State, and
        // PatInfo fields. If there is an issue it will return false.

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

class STDFV4_STR : public STDFV4_BaseRecord {
public:
    enum ScanTestMode {
        CycleMode,          // Cycle
        PatternMode         // Pattern\, Chain\, Bit
    };
    STDFV4_STR();
    STDFV4_STR(const STDFV4_STR &);
    ~STDFV4_STR();
    STDFV4_STR &operator = (const STDFV4_STR &);
    void SetContext(unsigned int testid, SITE site, const StringS &test_text, int head = 1);
    void SetSTRInfo(int psr_ref, const DigitalScanInfoStruct &info, ScanTestMode mode = CycleMode);
private:
    SITE Site;
    PinML Pins;				// This should be the care pins
    std::set<int> FailingPins;		// This should contain the failing pin indexes
    friend class STDFV4Stream;
};

// ******** DTR

class STDFV4_DTR : public STDFV4_BaseRecord {
public:
    STDFV4_DTR();
    STDFV4_DTR(const STDFV4_DTR &);                                // Will get the stream from the other version
    ~STDFV4_DTR();
    STDFV4_DTR &operator = (const STDFV4_DTR &);                   // Will copy content but keep current stream

    void SetText(const StringS &);                                 // User specified text
private:
};

// ******** GDR


class STDFV4_GDR : public STDFV4_BaseRecord {
public:
    STDFV4_GDR();
    STDFV4_GDR(const STDFV4_GDR &);                                // Will get the stream from the other version
    ~STDFV4_GDR();
    STDFV4_GDR &operator = (const STDFV4_GDR &);                   // Will copy content but keep current stream

   
    BoolM SetGenericData(const ArrayOfBasicVar &data);              // array of information, compose and then send
       
          
    BoolM PushBackGenericData(const BasicVar &data);  
      
          
    BoolM PushBackU1(unsigned char data);

       
    BoolM PushBackU2(unsigned short data);
      
   
    BoolM PushBackU4(unsigned int data);
    
 
    BoolM PushBackI1(signed char data);  
       
 
    BoolM PushBackI2(signed short data);
    

    BoolM PushBackI4(signed int data);
       

    BoolM PushBackR4(float data);
    

    BoolM PushBackR8(double data);
    

    BoolM PushBackCN(const char * data, unsigned char length);
       

    BoolM PushBackBN(const char * data, unsigned char length);
       

    BoolM PushBackDN(const char * data, unsigned short BitCount);
    

    BoolM PushBackN1(char data);
private:
};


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

class STDFV4_TSR : public STDFV4_BaseRecord {
public:
    STDFV4_TSR();
    STDFV4_TSR(const STDFV4_TSR &);                                // Will get the stream from the other version
    ~STDFV4_TSR();
    STDFV4_TSR &operator = (const STDFV4_TSR &);                   // Will copy content but keep current stream

    void Reset();                                                  // Put object back initial condition

    void SetContext(unsigned int test_head = 255,                  // Select head 1 for specifying site, 255 for total (all site) counts
                    SITE site = SITE(255));                        // Optional site number (needed if head is not 255)

    void SetInfo(unsigned int testid,                              // Absolute test number, test_num parameter
                 char test_type = ' ',                             // Test type, 'P', 'M', 'F', or ' ' (space)
                 const StringS &test_text = UTL_VOID,              // Test text, test_lbl parameter
                 const StringS &test_name = UTL_VOID,              // Test name, test_nam parameter
                 const StringS &seq_name = UTL_VOID);              // Test sequence name, seq_name parameter

    void SetCounts(const UnsignedS & num_exec,                     // Number tested, exec_cnt parameter
                   const UnsignedS &num_fail,                      // Number failing, fail_cnt parameter
                   const UnsignedS &num_alarms = UTL_VOID);        // Defaults to zero

    void SetTestTime(const FloatS &seconds = UTL_VOID);            // Will update test_tim parameter and opt_flag parameter

    void SetStats(const FloatS &min = UTL_VOID,                    // Will update test_min parameter and opt_flag parameter
                  const FloatS &max = UTL_VOID,                    // Will update test_max parameter and opt_flag parameter
                  const FloatS &sums = UTL_VOID,                   // Will update test_sums parameter and opt_flag parameter
                  const FloatS &squares = UTL_VOID);               // Will update test_sqrs parameter and opt_flag parameter

};
// ******** HBR 

class STDFV4_HBR : public STDFV4_BaseRecord {
public:
    STDFV4_HBR();
    STDFV4_HBR(const STDFV4_HBR &);
    ~STDFV4_HBR();
    STDFV4_HBR &operator = (const STDFV4_HBR &);

   
    void Reset();                                                  // Put object back initial condition

    void SetInfo(const UTL::Bin &bin,                              // hbin_num, hbin_cnt, hbin_pf, and hbin_nam will be read from Bin object and assigned BinMap
                 SITE site = NO_SITES);                            // Optional site number, if NO_SITES then head will be set to 255

    void SetInfo(const UnsignedS &bin_num,                         // Hardware Bin number, will set hbin_num parameter
                 const UnsignedS &bin_count,                       // Will set hbin_cnt parameter
                 char pass_fail,                                   // Will set hbin_pf parameter, S/B either 'P', 'F', or ' ' (space)
                 const StringS &bin_name,                          // Will set hbin_nam parameter
                 unsigned int test_head = 255,                     // Select head 1 for specifying site, 255 for total (all site) counts
                 SITE site = NO_SITES);                            // Optional site number (needed if head is not 255)
private:
};
// ******** SBR

class STDFV4_SBR : public STDFV4_BaseRecord {
public:
    STDFV4_SBR();
    STDFV4_SBR(const STDFV4_SBR &);
    ~STDFV4_SBR();
    STDFV4_SBR &operator = (const STDFV4_SBR &);

    void Reset();                                                  // Put object back initial condition
    void SetInfo(const UTL::Bin &bin,                              // sbin_num, sbin_cnt, sbin_pf, and sbin_nam will be read from Bin object
                 SITE site = NO_SITES);                            // Optional site number, if NO_SITES then head will be set to 255
    void SetInfo(const UnsignedS &bin_num,                         // Hardware Bin number, will set sbin_num parameter
                 const UnsignedS &bin_count,                       // Will set sbin_cnt parameter
                 char pass_fail,                                   // Will set sbin_pf parameter, S/B either 'P', 'F', or ' ' (space)
                 const StringS &bin_name,                          // Will set sbin_nam parameter
                 unsigned int test_head = 255,                     // Select head 1 for specifying site, 255 for total (all site) counts
                 SITE site = NO_SITES);                            // Optional site number (needed if head is not 255)
private:
};
// ******** PCR

class STDFV4_PCR : public STDFV4_BaseRecord {
public:
    STDFV4_PCR();
    STDFV4_PCR(const STDFV4_PCR &);
    ~STDFV4_PCR();
    STDFV4_PCR &operator = (const STDFV4_PCR &);

    void Reset();                                                  // Put object back initial condition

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

class STDFV4_MRR : public STDFV4_BaseRecord {
public:
    STDFV4_MRR();
    STDFV4_MRR(const STDFV4_MRR &);
    ~STDFV4_MRR();
    STDFV4_MRR &operator = (const STDFV4_MRR &);

    void Reset();                                                  // Put object back initial condition

    void SetInfo(const FloatS &finish_time,                     // Finish time
                 char disp_code,                                   // Disposition code, user defined 'A' - 'Z' or '0' - '9' or ' ' (space)
                 const StringS &user_desc = UTL_VOID,              // User lot description
                 const StringS &exec_desc = UTL_VOID);             // Exec lot description
private:
};

// ***************************************************************************** 
// // @par STDFV4Stream class
// The STDFV4Stream class is created by the STDFV4 binary datalogger method and
// is used to write content into the file. The LTXC_Datalog method is an example
// of the usage of this class. The system software can create a STDV4Stream for
// each slot of the datalogger (presently up to 10 slots) as long as a datalog
// method that identifies itself as a Binary file is installed in the slot.
// ***************************************************************************** 

class STDFV4Stream {
public:
    enum OptimizationLevel {
        STDFOptimization,                                          // anything identified in the Spec, default
        FullOptimization                                           // LTXC specific additional optimization
    };

    STDFV4Stream();
    STDFV4Stream(const STDFV4Stream &);
    STDFV4Stream &operator = (const STDFV4Stream &);
    ~STDFV4Stream();

    // Stream configuration parameters

    bool Valid() const;                                            // Will return false if stream is not valid (indicates Create was not done)

    bool NeedFileSetup() const;                                    // Will return true until FAR is written, indicates need for initialization

    bool NeedWaferSetup() const;                                   // Will return true until first WIR is written (WCR should proceed)

    bool PartStarted(SITE site) const;                             // Will return true once PIR is written, will return false after PRR is written

    bool NeedSummary() const;                                      // Will return true once content has been added to file, false after MRR is written

    // Stream setup

    void SetOptimization(OptimizationLevel OptLevel);                       // Change the optimization level
    

    OptimizationLevel GetOptimization() const;                     // Get current optimization level
    
    

    bool Write(const STDFV4_BaseRecord &rec);                      // Write a record to the stream, false if file is not open or any other error, MRR will close file

    void UnisonPinMap();                                           // Write PMRs to represent the Unison pin map (will use phy_nam for pin name)

    void UnisonPinGroups();                                        // Write PGRs to represent the Unison pin groups

    void SetSiteConfiguration(const Sites &);               // Write DTRs for greatere than 256 sites.

    static STDFV4Stream NullSTDFV4Stream;                          // What is returned on error, use Valid method or compare returned to this one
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
// ***************************************************************************** 

// 
// @par STDFV4Interface class
// This class is supplied to the end user to allow additions to the open STDFV4
// stream/s. The typical need for this class is to add direct text (DTR) or records
// specific to the application using the GDR. But there is nothing stopping an
// application from applying it's own STDFV4 solutions. The datalog methods that
// create the streams have the ability to lock out this feature upon creation of
// the stream.

class STDFV4Interface {
public:
  

     static int GetNumStreams();                                  // Will return the number of available STDFV4Stream classes

     static int GetNumWriteableStreams();                         // Will return the number of writeable (unlocked) streams
     

     static bool Write(const STDFV4_BaseRecord &rec);             // Will iterate all writeable streams and add content. Will return false if nothing is written
private:
};

};	// namespace UTL

#endif // DATALOG_METHOD_H

