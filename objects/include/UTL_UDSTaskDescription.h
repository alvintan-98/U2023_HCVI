//////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
//////////////////////////////////////////////////////////////////////////////////
// Author:      Denise Nguyen
// Module:      UTL_UDSTaskDescription.h
// Created:     Jan 25, 2010
//
// Description:
//
// History:
//   Date           Comments
// --------  ---  --------------------------------------------------------------//
// 01/25/10  DN   Created
//______________________________________________________________________________//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
#ifndef UTL_UDSTaskDescription_H
#define UTL_UDSTaskDescription_H

#include <Chrptr1dArray.hxx>
#include <dev/PinSupport.h>
#include <UDIAGS_ControlLayer.h>
extern bool validatePhase;

namespace UDS {
   

    /* SMC+ Support */
   #define SMC_INIT_TASK       0
   #define SMC_UPDATE_TASK     1
   #define SMC_EXECUTE_TASK    2
   #define SMC_EXECUTE_ACTION  3
   #define DEFAULT_TASK_ORDER  100000

   enum DataType {
        TYPE_NOTYPE = -1,
        TYPE_UNDEFINED = 0,
        TYPE_INT,
        TYPE_UINT,
        TYPE_STRING,
        TYPE_FLOAT,
        TYPE_DOUBLE,
        TYPE_BOOL
   };

   struct ScalarValue {
        union {
          int           intVal;
          unsigned int  uintVal;
          double        floatVal;
          bool          boolVal;
		
        };
        sm_chrptr strVal;
        template<class T> T GetValue();
        template<class T> ScalarValue & operator=(const T &);
   };

// ========================== Scalar template functions Implementation =====================
// ======= Valid type: int, unsigned int, double, bool and const char * =====================
// ========================== Scalar template functions Implementation =====================

   template<> inline int          ScalarValue::GetValue() { return intVal;    }
   template<> inline unsigned int ScalarValue::GetValue() { return uintVal;   }  
   template<> inline double       ScalarValue::GetValue() { return floatVal; }
   template<> inline bool         ScalarValue::GetValue() { return boolVal;   }
   template<> inline const char * ScalarValue::GetValue() { return strVal.dref();    }

   template<> inline ScalarValue & ScalarValue::operator =(const int & val)          { intVal   = val; return *this; }
   template<> inline ScalarValue & ScalarValue::operator =(const unsigned int & val) { uintVal  = val; return *this; }
   template<> inline ScalarValue & ScalarValue::operator =(const double & val)       { floatVal = val; return *this; }
   template<> inline ScalarValue & ScalarValue::operator =(const bool & val)         { boolVal  = val; return *this; }
   template<> inline ScalarValue & ScalarValue::operator =(const char * const & val) { strVal.strcpy(val, BASE_SHARED_SHMINFO); return *this; }

   template<class T> struct DataTypeHelper {};
   template<> struct DataTypeHelper<int>          { const static DataType TYPE = TYPE_INT;   };
   template<> struct DataTypeHelper<unsigned int> { const static DataType TYPE = TYPE_UINT;  };
   template<> struct DataTypeHelper<double>       { const static DataType TYPE = TYPE_FLOAT; };
   template<> struct DataTypeHelper<bool>         { const static DataType TYPE = TYPE_BOOL;  };
   template<> struct DataTypeHelper<const char *> { const static DataType TYPE = TYPE_STRING;};

   /* ============  GlobalOptions ============== */
   class UTL_UDSGlobalOptions : public BaseSharedObject {
   public:
        UTL_UDSGlobalOptions();
       ~UTL_UDSGlobalOptions();
        
        void SetUserRole(const DiagRoles &user);
        DiagRoles GetUserRole() const { return userRole; }

        void SetDlogLevel(const UDS::DlogLevel &logLevel) { dlogLevel = logLevel; }
        UDS::DlogLevel GetDlogLevel() const { return dlogLevel; }

        void EnableBinaryDlog() { binaryDlog = true; }
        void DisableBinaryDlog() { binaryDlog = false; }
        bool GetBinaryDlog() const { return binaryDlog; }

        void SetHaltOnFail(const bool & halt) { haltOnFail = halt; }
        bool GetHaltOnFail() const { return haltOnFail; }

        void SetBreakOnFail(const bool & brkOnFail, bool send_update = true);
        bool GetBreakOnFail() const { return (breakEnable && breakOnFail); }
        bool GetBreakOnFailValue() { return breakOnFail; }
        void SetBreakOnTestID(const char *testID);
        void SetBreakOnTestIDSet(bool flag) { breakOnTestIDSet = flag; }; 
        const char *GetBreakOnTestID() const { 
            return (breakEnable && breakOnTestIDSet) ? breakOnTestID.dref() : ""; 
        }
        bool GetBreakOnTestIDSet() const { return breakOnTestIDSet; }
        const char *GetBreakOnTestIDValue() { return breakOnTestID.dref(); }
        void SetBreakEnable(const bool & brkEnable, bool send_update = true);
        bool GetBreakEnable() const { return breakEnable; }

        void SetBreakOnPercentLimits(const double &limit);
        void SetBreakOnPercentLimitsSet(bool flag) { breakOnPercentLimitSet = flag; };
        double GetBreakOnPercentLimits() const { 
            return (breakEnable && breakOnPercentLimitSet) ? breakOnPercentLimit : 0.0; 
        }
        bool GetBreakOnPercentLimitsSet() const { return breakOnPercentLimitSet; }
        double GetBreakOnPercentLimitsValue() { return breakOnPercentLimit; };
        void SetFactoryMode(const bool &mode) { factoryMode = mode; }
        bool GetFactoryMode() const { return factoryMode; }

        void SetLoopCount(const unsigned int & count) { loopCount = count; }
        unsigned int GetLoopCount() const { return loopCount; }

        void SetConfigPin(int pgid) { configPin = pgid; }
        int GetConfigPin() const { return configPin; }

        void SetAssociatedHwPinCfg(int pgid) { associatedHwPinCfg = pgid; }
        int GetAssociatedHwPinCfg() const { return associatedHwPinCfg; }

        // Get or Set the state of the GUI controls for the saved setup file,
        // namely, the enable checkbox and the filename.
        void EnableSavedSetup(bool b) { enableLoadSavedSetup = b; }
        bool IsSavedSetupEnable() { return enableLoadSavedSetup; }
        void SetSavedSetupFile(const char * s) { savedSetupFile.strcpy(s, BASE_SHARED_SHMINFO); }
        const char *GetSavedSetupFile() { return savedSetupFile.dref(); }

        void DebugDump(FILE *fp);
        
   private:
      
        void UpdateBreakEnable(bool send_update = true);
        DiagRoles       userRole;             // User role setting
        bool            factoryMode;	      // Enable factory-only diag feature
        UDS::DlogLevel  dlogLevel;            // Datalog setting: All, Fail Only or Off
        bool            binaryDlog;           // TRUE: Log data to STDF
        bool            haltOnFail;           // stop task if fail occur
        bool            breakOnFail;          // breakpoint if fail occur
        sm_chrptr       breakOnTestID;        // breakpoint at testID
        bool            breakEnable;          // Enable/disable breakpoints
        double          breakOnPercentLimit;  // break when measurement value is > the %age.
        unsigned int    loopCount;            // number of time to loop
        int             configPin;            // config pin number; default -1
        int             associatedHwPinCfg;   // associated HW pin config id; default -1
        bool            breakOnTestIDSet;
        bool            breakOnPercentLimitSet;
        bool            enableLoadSavedSetup;
        sm_chrptr       savedSetupFile;
        
   };


// =================  UTL_UDSTaskParameter Definition =============
// Accessor functions for task parameters
// ================================================================
  
   class UTL_UDSTaskParameter : public BaseSharedObject {
   public:
       template<class T>
           UTL_UDSTaskParameter(const char *paramName, const T &value, const char *comment = 0);
      ~UTL_UDSTaskParameter();

       template<class T>
           void SetParameterValue(const T &value, const char *comment = 0);
       template<class T>
           bool GetParameterValue(const char *paramName, T &value);

	   const char *GetParameterName() const {
               return (paramNameStr.dref() == NULL) ?  "" : paramNameStr.dref(); 
           }
       const char *GetParameterComment() const {
            return (commentStr.dref() == NULL) ?  "" : commentStr.dref(); 
       }
       DataType GetDataType() const { return paramType; }

       void Dump(FILE *);

   private:
       sm_chrptr   paramNameStr;
       sm_chrptr   commentStr;
       ScalarValue paramValue;
       DataType    paramType;
   };


   typedef BaseSharedShm1D<UTL_UDSTaskParameter>        UTL_UDSTaskParameterArray;
   typedef BaseSharedShmP <UTL_UDSTaskParameter>        UTL_UDSTaskParameterPtr;
   

//=============  UTL_UDSTaskParameter Implementation =============
template<class T> 
inline UTL_UDSTaskParameter::UTL_UDSTaskParameter(const char *paramName, const T &val, const char *comment)
    :  BaseSharedObject(), 
       paramNameStr(paramName, BASE_SHARED_SHMINFO),
       commentStr(comment, BASE_SHARED_SHMINFO)
{
    paramType = DataTypeHelper<T>::TYPE;
    paramValue = val;
}

template<class T>
inline void UTL_UDSTaskParameter::SetParameterValue(const T &val, const char *comment)
{
    paramType = DataTypeHelper<T>::TYPE;
    paramValue = val;
    commentStr.strcpy(comment, BASE_SHARED_SHMINFO);
}



template<class T>
inline bool UTL_UDSTaskParameter::GetParameterValue(const char *paramName, T &value)
{
	bool status = false;
    if (paramName && (strcmp(paramName, GetParameterName()) == 0) && 
		(paramType == DataTypeHelper<T>::TYPE)) 
    {
		value = paramValue.GetValue<T>();
		status = true;
	}
	return status;
}


// ==================  UTL_UDSTaskLimits Declaration ==============
// Accessor functions for task limits
// ================================================================

   class UTL_UDSTaskLimits : public BaseSharedObject {           
   public:
       template<class T>
           UTL_UDSTaskLimits(const char *limitname, const T &exp, const T &lo, const T &hi, const T &cond, const char *comment=0);
      ~UTL_UDSTaskLimits();

       template<class T>
           void SetLimits(const T &exp, const T &lo, const T &hi, const T &cond, const char *comment = 0);
       template<class T>
           bool GetLimits(const char *name, T &exp, T &lo, T &hi, T &cond);

       const char *GetLimitName() const {
            return (limitNameStr.dref() == NULL) ?  "" : limitNameStr.dref(); 
       }
       const char *GetLimitComment() const {
            return (commentStr.dref() == NULL) ?  "" : commentStr.dref(); 
       }
       DataType GetDataType() const { return limitType; }

       void Dump(FILE *);

   private:
        sm_chrptr       limitNameStr;
        DataType        limitType;
        ScalarValue     expectedLimit;
        ScalarValue     lowerLimit;
        ScalarValue     upperLimit;
        ScalarValue     condition;
        sm_chrptr       commentStr;   
   };

   
   typedef BaseSharedShm1D<UTL_UDSTaskLimits>           UTL_UDSTaskLimitArray;
   typedef BaseSharedShmP <UTL_UDSTaskLimits>           UTL_UDSTaskLimitPtr;
   


// ==================  UTL_UDSTaskLimits Implementation ===========
template<class T>
inline UTL_UDSTaskLimits::UTL_UDSTaskLimits(const char *limitName, const T &exp,  const T &lo, 
                                     const T &hi, const T &cond, const char *comment)
    :  BaseSharedObject(), 
       limitNameStr(limitName, BASE_SHARED_SHMINFO),
	   commentStr(comment, BASE_SHARED_SHMINFO)
{
    limitType = DataTypeHelper<T>::TYPE;
    expectedLimit = exp;
    lowerLimit = lo;
    upperLimit = hi;    
    condition  = cond;
}


template<class T> 
inline void UTL_UDSTaskLimits::SetLimits(const T &exp,  const T &lo, const T &hi, const T &cond, const char *comment)
{
    limitType = DataTypeHelper<T>::TYPE;
    expectedLimit = exp;
    lowerLimit = lo;
    upperLimit = hi;
    condition  = cond;
    commentStr.strcpy(comment, BASE_SHARED_SHMINFO);
}

template<class T>
inline bool UTL_UDSTaskLimits::GetLimits(const char *name, T &exp, T &lo, T &hi, T &cond)
{
    bool status = false;   // assuming fail
    if (name && (strcmp(name, GetLimitName()) == 0) && 
	   (limitType == DataTypeHelper<T>::TYPE)) 
    {
        exp = expectedLimit.GetValue<T>();
        lo  = lowerLimit.GetValue<T>();
        hi  = upperLimit.GetValue<T>();
        cond = condition.GetValue<T>();
        status = true;
    }
    return status;
}


// ===========  UTL_UDSTaskCharacterization Definition ============
// Accessor functions for task characterization
// ================================================================


   class UTL_UDSTaskCharacterization : public BaseSharedObject {
   public:
       template<class T>
           UTL_UDSTaskCharacterization(const char *name, const T &defaultVal, const char *desc = 0);
      ~UTL_UDSTaskCharacterization();

       template<class T>
           void SetTaskCharacterization(const T &val);
       // Set (override) the data type for a char param.
       template<class T>
           void SetTaskCharacterizationDataType(const T &val);
       template<class T>
           bool GetTaskCharacterization(const char *name, T &val);
       template<class T> bool GetDefaultTaskCharacterization(T& defaultValue);

       void ResetTaskCharacterization();

       const char *GetCharName() const {
            return (charNameStr.dref() == NULL) ?  "" : charNameStr.dref(); 
       }
       const char *GetCharDescription() const {
            return (descriptionStr.dref() == NULL) ?  "" : descriptionStr.dref(); 
       }
       void SetCharDescription(const char *desc) {
            descriptionStr.strcpy(desc, BASE_SHARED_SHMINFO); 
       }
       // Set, clear, or get the data type "pending" flag for a char param.
       // Pending means the data type is subject to change when
       // GetCharParameter is called.
       inline bool getPending() {return typePending.boolVal; }
       inline void setPending(bool b) {typePending.boolVal = b; }

       DataType GetDataType() { return charType; }

       void Dump(FILE *);
      
   private:
       sm_chrptr       charNameStr;
       sm_chrptr       descriptionStr;
       DataType        charType;
       ScalarValue     charValue;
       ScalarValue     defaultCharValue;
       ScalarValue     typePending;  // true if charType is subject to change
   };

   
   typedef BaseSharedShm1D<UTL_UDSTaskCharacterization> UTL_UDSTaskCharacterizationArray;
   typedef BaseSharedShmP <UTL_UDSTaskCharacterization> UTL_UDSTaskCharacterizationPtr;
   

// ===========  UTL_UDSTaskCharacterization Implementattion =======
template<class T>
inline UTL_UDSTaskCharacterization::UTL_UDSTaskCharacterization(const char *name, const T &defaultVal, const char *desc)
    :  BaseSharedObject(), 
       charNameStr(name, BASE_SHARED_SHMINFO),
       descriptionStr(desc, BASE_SHARED_SHMINFO)
{
    charType = DataTypeHelper<T>::TYPE;
    charValue = defaultVal;
    defaultCharValue = defaultVal;
}

template<class T>
inline void UTL_UDSTaskCharacterization::SetTaskCharacterization(const T &val)
{
    charValue = val;
}

template<class T>
inline void UTL_UDSTaskCharacterization::SetTaskCharacterizationDataType(const T &val)
{
    // Ignore the value of "val", we are only interested in its data type.
    charType = DataTypeHelper<T>::TYPE;
}

template<class T>
inline bool UTL_UDSTaskCharacterization::GetTaskCharacterization(const char *name, T &value)
{
    bool status = false;   // assume that invalid name or type
    if ((name != 0) && (strcmp(name, GetCharName()) == 0) &&
        (charType == DataTypeHelper<T>::TYPE)) 
    {
		value = charValue.GetValue<T>();
        status = true;
    } else 
        value = defaultCharValue.GetValue<T>();
    return status;
}

template<class T>
inline bool UTL_UDSTaskCharacterization::GetDefaultTaskCharacterization(T& defaultValue)
{
    defaultValue = defaultCharValue.GetValue<T>();
    return true;
}


// =======================  UTL_UDSTaskDesc Definition ================
// Accessor functions for a task description 
// ====================================================================

   class UTL_UDSTaskDesc : public BaseSharedObject {  
   
   public:
        UTL_UDSTaskDesc(bool isGrp, const char *intName, const char *parent);       
       ~UTL_UDSTaskDesc();

        bool CopyTaskParameter(UTL_UDSTaskDesc *srcDesc, bool overwritten=true);
        bool CopyTaskLimits(UTL_UDSTaskDesc *srcDesc, bool overwritten=true);

        void SetTaskDescIndex(int index) { taskIndex = index; }
        int GetTaskDescIndex() const { return taskIndex; }

        void EnableTask() { taskEnable = true; }
        void DisableTask() { taskEnable = false; }
        bool IsTaskEnable() { return taskEnable; }
        const char *GetInternalName() const {
            return (internalNameStr.dref() == NULL) ?  "" : internalNameStr.dref(); 
        }

        void SetExternalName(const char *extName);
        const char *GetExternalName() const {
            return (externalNameStr.dref() == NULL) ?  "" : externalNameStr.dref(); 
        }

        void SetDescription(const char *desc);
        const char *GetDescription() const {
            return (descriptionStr.dref() == NULL) ?  "" : descriptionStr.dref(); 
        }
 
        void SetParent(const char *parent);
        const char *GetParent() const {
            return (parentStr.dref() == NULL) ?  "" : parentStr.dref(); 
        }

        void SetSourceLibrary(const char *srcLib);
        const char *GetSourceLibrary() const {
            return (srcLibraryStr.dref() == NULL) ?  "" : srcLibraryStr.dref(); 
        }

        void SetClassName(const char *clsName);
        const char *GetClassName() const {
            return (classNameStr.dref() == NULL) ?  "" : classNameStr.dref(); 
        }

        void SetOrder(int order) { orderNumber = order; }
        int GetOrder() const { return orderNumber; }

        void SetInstrumentName(const char *instrumentName);
        const char *GetInstrumentName() const { 
            return (instrumentNameStr.dref() == NULL) ? "" : instrumentNameStr.dref(); }

        void SetHardwareTypeStr(const char *hwStr);
        const char *GetHardwareTypeStr() const {
            return (hwTypeStr.dref() == NULL) ?  "" : hwTypeStr.dref(); 
        }

        void SetAssociatedHwTypeStr(const char *hwStr);
        const char *GetAssociatedHwTypeStr() const {
            return (assocHwTypeStr.dref() == NULL) ?  "" : assocHwTypeStr.dref(); 
        }

        void SetStdfName(const char *stdfname);
        const char *GetStdfName() const { 
            return (stdfNameStr.dref() == NULL) ?  "" : stdfNameStr.dref(); 
        }
        void EnableBreakpoint()   { taskBreakpoint = true; }
        void DisableBreakpoint()  { taskBreakpoint = false; }
        bool IsBreakpointEnable() { return taskBreakpoint; }

        void SetDiagStatus(const UDS::DiagStatus& stat) { taskStatus = stat; }
        UDS::DiagStatus GetDiagStatus() const { return taskStatus; }

        void SetAttributes( const char *attr);
        const char *GetAttributes() const { 
            return (taskAttributesStr.dref() == NULL) ?  "" : taskAttributesStr.dref(); 
        }
   
        void SetTesterType( const char *tt);
        const char *GetTesterType() const {
            return (testerTypeStr.dref() == NULL) ?  "" : testerTypeStr.dref(); 
        }

        void SetLoadboards( const char *lb);
        const char *GetLoadboards() const {
            return (loadboardsStr.dref() == NULL) ?  "" : loadboardsStr.dref(); 
        }

        void IncTaskExecution() { numExecs++; }
        int GetTaskNumExecution() const { return numExecs; }
        
        bool IsTaskGroup() const { return isGroup; }
        void SetTaskGroup(bool isGrp) { isGroup = isGrp; }

        // Add a new set of task parameter to the task list: 
        // if same name already exists, the new one will override???
       
        template<class T> bool AddTaskParameter(const char *paramName, const T &value, const char *comment=0, bool overwritten=true);
        template<class T> bool GetTaskParameter(const char *paramName, T &value);
        template<class T> bool GetTaskParameter(const int &index, const char *&paramName, T &value);
        const char *GetTaskParameterComment(const char *paramName);

        template<class T> bool AddTaskLimits(const char *limitName, const T &exp, const T &lo, const T &hi, const T &cond, const char *comment = 0, bool overwritten=true);
        template<class T> bool GetTaskLimits(const char *limitName, T &exp, T &lo, T &hi, T &cond);
        template<class T> bool GetTaskLimits(const int &index, const char *&limitName, T &exp, T &lo, T &hi, T &cond);
        // Section for TaskCharacterization
        // if needed:  not sure since I couldn't find these info in XML file 

        template<class T> bool AddTaskCharacterization(const char *charName, const T &defaultVal, const char *desc = 0);
        // Add a new char param and set the typePending flag.
        template<class T> bool AddTaskCharacterization(const char *charName, const T &defaultVal,
                const char *desc, const bool pending);
        template<class T> bool SetTaskCharacterization(const char *charName, const T &value);
        // Change the value and data type for an existing char param.
        template<class T> bool SetTaskCharacterization(const char *charName, const T &value, bool );
        template<class T> bool GetTaskCharacterization(const char *charName, T &value);
        template<class T> bool GetTaskCharacterization(int index, const char *&charName, T &value);
        // take the index into the list of characterization parameters. Return the parameter name and the data type.
        bool GetTaskCharacterization(int index, const char *&charName, DataType &type);

        // Update the description string for the given char param.
        bool SetTaskCharDescription(const char *charName, const char *desc);
        // Given a char param name, return the description string for that
        // char param (if defined).  The description is returned in 'desc'.
        bool GetTaskCharDescription(const char *charName, const char *desc);

        // take the parameter name, return the default value and the description
        template<class T> bool GetTaskCharacterization(const char *charName, T &defaultVal, const char *&desc);
        bool ResetTaskCharacterization(const char *charName);

        int GetNumberOfTaskParams() const { return taskParamsArr.LargestDefined() + 1; }
        int GetNumberOfTaskLimits() const { return taskLimitsArr.LargestDefined() + 1; }
        int GetNumberOfTaskChars()  const { return taskCharsArr.LargestDefined() + 1;  }

        void DumpAll(FILE *);
        void DumpParams(FILE *);
        void DumpLimits(FILE *);
        void DumpChars(FILE *);

        UTL_UDSTaskParameter *GetTaskParameterByIndex(const int &index) const;
        UTL_UDSTaskLimits *GetTaskLimitsByIndex(const int &index) const;
        // Look up a char param by integer index (task relative) or by name.
        UTL_UDSTaskCharacterization *GetTaskCharacterizationByIndex(const int &index) const;
        UTL_UDSTaskCharacterization *GetTaskCharacterizationByName(const char *) const;

        bool foundParameterSet(const char *paramName, int& index);
        bool foundLimitSet(const char *limitName, int &index);
        bool foundCharSet(const char *charName, int &index);
        bool ValidTaskParameterIndex(int which) const;
        bool ValidTaskLimitIndex(int which) const;
        bool ValidTaskCharIndex(int which) const;

        // Call to validate a task that inherit parent from different file
        bool doNeedLoad() { return needLoad; }
        bool doNeedUpdate() { return needUpdate; }
        void SetNeedLoad(bool flag) { needLoad = flag; }
        void SetNeedUpdate(bool flag) { needUpdate = flag; }
        void SetHasChildren(bool flag) { hasChild = true; }
        bool hasChildren()  { return hasChild; }
        
   private:
        bool            isGroup;           // flag to indicate whether it is taskGroup or task
        sm_chrptr       internalNameStr;   // required
        sm_chrptr       externalNameStr;   // optional
        sm_chrptr       descriptionStr;    // optional
        sm_chrptr       parentStr;         // required, top should name "root"
        sm_chrptr       srcLibraryStr;     // required, if not then inherit from parent task/group
        sm_chrptr       classNameStr;      // required, if not then inherit from parent task/group
        unsigned int    orderNumber;       // optional, DEfault 10e5
        sm_chrptr       instrumentNameStr; // optional, specifies full instrument name sting, e.g. TH_TMBDFX_DIR_TMP_REFCLK
        sm_chrptr       hwTypeStr;         // optional
        sm_chrptr       assocHwTypeStr;    // optional
        sm_chrptr       stdfNameStr;       // optional
        int             taskIndex;         // task index in the list
        int             numExecs;          // number of time the task has been executed
        bool            taskEnable;        // is task enable
        bool            taskBreakpoint;
        UDS::DiagStatus taskStatus;        // status of the task
        sm_chrptr       taskAttributesStr; // list of task attributes
        sm_chrptr       testerTypeStr;     // tester type
        sm_chrptr       loadboardsStr;     // list of seperated loadboards
        UTL_UDSTaskParameterArray        taskParamsArr;   
        UTL_UDSTaskLimitArray            taskLimitsArr;
        UTL_UDSTaskCharacterizationArray taskCharsArr;
        bool            needLoad;
        bool            needUpdate;
        bool            hasChild;
        
        char *MergeString(const char *src1, const char *src2);
   };

   typedef BaseSharedShm1D<UTL_UDSTaskDesc>        UTL_UDSTaskDescArray;
   typedef BaseSharedShmP <UTL_UDSTaskDesc>        UTL_UDSTaskDescPtr;


// ==================== UTL_UDSTaskDesc Implementation ==================
template<class T>
inline bool UTL_UDSTaskDesc::AddTaskParameter(const char *paramName, const T &value, const char *comment, bool overwritten)
{
    UTL_UDSTaskParameter *param = NULL;
    int index = -1;
    bool status = true;

    // Check if the parameter set is already exist and overwritten is allowed, then just update
    if (foundParameterSet(paramName, index)) {
        if (overwritten) {
            param = taskParamsArr[index].dref();
            param->SetParameterValue(value, comment);
        }
    } else {
        param = new(BASE_SHARED_SHMINFO) UTL_UDSTaskParameter(paramName, value, comment);
        if (param != NULL)
        {
            index = GetNumberOfTaskParams();
            taskParamsArr[index] = param;
        } else status = false;
    }

    return status;
}

template<class T>
inline bool UTL_UDSTaskDesc::GetTaskParameter(const char *paramName, T &value)
{
    int index = -1;
    bool status = false;
    if (foundParameterSet(paramName, index) == true) {
        UTL_UDSTaskParameter *param = taskParamsArr[index].dref();
        if (param) 
            status = param->GetParameterValue(paramName, value);
    }
    return status;
}


template<class T>
inline bool UTL_UDSTaskDesc::GetTaskParameter(const int &index, const char *&paramName, T &value)
{
    bool status = false;
    if (ValidTaskParameterIndex(index)) {
        UTL_UDSTaskParameter *param = taskParamsArr[index].dref();
        if (param) 
        {
            paramName = param->GetParameterName();
            if (paramName) 
                status = param->GetParameterValue(paramName, value);
        }
    }
    return status;
}




template<class T>
inline bool UTL_UDSTaskDesc::AddTaskLimits(const char *limName, const T &exp, const T &lo, const T &hi, const T &cond, const char *comment, bool overwritten)
{
    UTL_UDSTaskLimits *limit = NULL;
    int index = -1;
    bool status = true;

    // Check if the Limit set is already exist and overwritten is allowed, then just update
    if (foundLimitSet(limName, index)) {
        if (overwritten) {
            limit = taskLimitsArr[index].dref();
            limit->SetLimits(exp, lo, hi, cond, comment);
        }
    } else {
        limit = new(BASE_SHARED_SHMINFO) UTL_UDSTaskLimits(limName, exp, lo, hi, cond, comment);
        if (limit != NULL)
        {
            index = GetNumberOfTaskLimits();
            taskLimitsArr[index] = limit;
        } else status = false;
    }
    return status;
}


template<class T>
inline bool UTL_UDSTaskDesc::GetTaskLimits(const char *limitName, T &exp, T &lo, T &hi, T &cond)
{
    int index = -1;
    bool status = false;
    if (foundLimitSet(limitName, index) == true) {
        UTL_UDSTaskLimits *limit = taskLimitsArr[index].dref();
        if (limit) 
            status = limit->GetLimits(limitName, exp, lo, hi, cond);
    }
    return status;
}


template<class T>
inline bool UTL_UDSTaskDesc::GetTaskLimits(const int &index, const char *&limitName, T &exp, T &lo, T &hi, T &cond)
{
    bool status = false;
    if (ValidTaskLimitIndex(index)) {
        UTL_UDSTaskLimits *limit = taskLimitsArr[index].dref();
        if (limit) 
        {
            limitName = limit->GetLimitName();
            if (limitName) 
                status = limit->GetLimits(limitName, exp, lo, hi, cond);
        }
    }
    return status;
}


template<class T>
inline bool UTL_UDSTaskDesc::AddTaskCharacterization(const char *charName, const T &defaultVal, const char *desc)
{
    int index = -1;
    bool status = true;

    UTL_UDSTaskCharacterization *taskChar = new(BASE_SHARED_SHMINFO) UTL_UDSTaskCharacterization(charName, defaultVal, desc);
    if (taskChar != NULL)
    {
        taskChar->setPending(false);
        index = GetNumberOfTaskChars();
        taskCharsArr[index] = taskChar;
    }
    else {
        status = false;
    }

    return status;
}

// Add a new char param for the current task.  This overload has a bool flag
// indicating that the data type is pending, i.e. subject to change later at
// runtime.
template<class T>
inline bool UTL_UDSTaskDesc::AddTaskCharacterization(const char *charName, const T &defaultVal,
        const char *desc, const bool pending)
{
    int index = -1;
    bool status = true;

    UTL_UDSTaskCharacterization *taskChar = new(BASE_SHARED_SHMINFO) UTL_UDSTaskCharacterization(charName, defaultVal, desc);
    if (taskChar != NULL)
    {
        taskChar->setPending(pending);
        index = GetNumberOfTaskChars();
        taskCharsArr[index] = taskChar;
    }
    else {
        status = false;
    }

    return status;
}


template<class T>
inline bool UTL_UDSTaskDesc::SetTaskCharacterization(const char *charName, const T &Val)
{
    UTL_UDSTaskCharacterization *taskChar = NULL;
    int index = -1;
    bool status = true;

    // Check if the CharParameter set is already exist, then just update
    if (foundCharSet(charName, index)) {
        taskChar = taskCharsArr[index].dref();
        taskChar->SetTaskCharacterization(Val);
    } else  status = false;

    return status;
}

// This overload changes the data type of an existing char param.  The bool
// flag is ignored, it serves to differentiate this from the previous
// overload.
template<class T>
inline bool UTL_UDSTaskDesc::SetTaskCharacterization(const char *charName, const T &Val, bool)
{
    UTL_UDSTaskCharacterization *taskChar = NULL;
    int index = -1;
    bool status = true;

    // Check if the CharParameter set is already exist, then just update
    if (foundCharSet(charName, index)) {
        taskChar = taskCharsArr[index].dref();
        taskChar->SetTaskCharacterization(Val);
        taskChar->SetTaskCharacterizationDataType(Val);
    } else  status = false;

    return status;
}




template<class T>
inline bool UTL_UDSTaskDesc::GetTaskCharacterization(const char *charName, T &value)
{
    int index = -1;
    bool status = false;
    if (foundCharSet(charName, index) == true) {
        UTL_UDSTaskCharacterization *taskChar = taskCharsArr[index].dref();
        if (taskChar) 
            status = taskChar->GetTaskCharacterization(charName, value);
    }
    return status;
}


template<class T>
inline bool UTL_UDSTaskDesc::GetTaskCharacterization(int index, const char *&charName, T &value)
{
    bool status = false;
    if (ValidTaskCharIndex(index)) {
        UTL_UDSTaskCharacterization *taskChar = taskCharsArr[index].dref();
        if (taskChar) 
        {
            charName = taskChar->GetCharName();
            if (charName) 
                status = taskChar->GetTaskCharacterization(charName, value);
        }
    }
    return status;
}



// take the parameter name, return the default value and the description
template<class T> 
inline bool UTL_UDSTaskDesc::GetTaskCharacterization(const char *charName, T &defaultVal, const char *&desc)
{
    int index = -1;
    bool status = false;
    if (foundCharSet(charName, index) == true) {
        UTL_UDSTaskCharacterization *taskChar = taskCharsArr[index].dref();
        if (taskChar) {
            desc = taskChar->GetCharDescription();
            status = taskChar->GetDefaultTaskCharacterization(defaultVal);
        }
    }
    return status;
}



// ============================ CustomAction  =============================== 
// List of customAction based on userRole
// ==========================================================================
   typedef void  (*CustomActionFunc) ();
   class UTL_UDSCustomAction : public BaseSharedObject {
   public:
       UTL_UDSCustomAction(const char *action, const char *lib, const char *func);
       ~UTL_UDSCustomAction();
       const char *GetCustomActionName() const  { return actionName.dref(); }
       const char *GetLibraryName() const   { return library.dref(); }
       const char *GetFunctionName() const  { return function.dref(); }
       void SetFunction(CustomActionFunc fn) { MyFunc = fn; }
       CustomActionFunc GetFunction() const { return MyFunc; }

       void DebugDump(FILE *the_file);
   private:
       sm_chrptr actionName;
       sm_chrptr library;
       sm_chrptr function;
       CustomActionFunc MyFunc;
   };

   typedef BaseSharedShm1D<UTL_UDSCustomAction>      UTL_UDSCustomActionArray;
   typedef BaseSharedShmP <UTL_UDSCustomAction>      UTL_UDSCustomActionPtr;


// ============================ RoleAttribute =============================== 
// RoleAttribute based on userRole
// ==========================================================================
   class UTL_UDSRoleAttribute : public BaseSharedObject {
   public:
       UTL_UDSRoleAttribute(const char *attr, const char *setupListName=NULL);
       ~UTL_UDSRoleAttribute();
       const char *GetRoleAttribute() const  { return attribute.dref(); }
       const char *GetSetupListFileName() const   { return setupList.dref(); }
       void DebugDump(FILE *the_file);
       void Save(const char *fileName);
   private:
       sm_chrptr attribute;
       sm_chrptr setupList;
   };

   typedef BaseSharedShm1D<UTL_UDSRoleAttribute>      UTL_UDSRoleAttributeArray;
   typedef BaseSharedShmP <UTL_UDSRoleAttribute>      UTL_UDSRoleAttributePtr;


// =============================    SetupList =============================== 
// List of setup task
// ==========================================================================
   class UTL_UDSTaskSetup : public BaseSharedObject {
   public:
       UTL_UDSTaskSetup(const char *intName, bool enable = true);
       ~UTL_UDSTaskSetup();

       bool IsTaskEnable() { return taskEnable; }
       const char *GetTaskName() const {
            return (intTaskNameStr.dref() == NULL) ?  "" : intTaskNameStr.dref(); 
       }
       void DebugDump(FILE *fp);
       void Save(FILE *fp);
      
   private:
       sm_chrptr     intTaskNameStr;
       bool          taskEnable;
   };

   typedef BaseSharedShm1D<UTL_UDSTaskSetup>      UTL_UDSTaskSetupArray;
   typedef BaseSharedShmP <UTL_UDSTaskSetup>      UTL_UDSTaskSetupPtr;


// =================  Global Task List Definition =====================
// ====================================================================
 
   class UTL_UDSGlobalTaskList : public BaseSharedObject { 
   public:
        UTL_UDSGlobalTaskList();
       ~UTL_UDSGlobalTaskList();
        
        // SMC+ Support
        bool ExecuteTask(int taskIndex);
        bool Initialize(int taskIndex);
        bool Update(int taskIndex);
        bool ExecuteAction(int actionIndex);
        int GetExecutionIndex() const { return executionIndex; }
        void SetSetupListFileName(const char *fileNameWithPath);
        const char *GetSetupListFileName() const {
            return (setupListStr.dref() == NULL) ?  "" : setupListStr.dref(); 
        }
        bool SetRoleAttribute(const char *attr, const char *setupList=NULL);
        const char *GetRoleAttribute() const;
        void CleanupRoleAttribute();
       
        // API to support taskDescriptions
        bool AddTaskDesc(bool isGrp, const char *taskName, const char *parent, const char *library=NULL, const char *className=NULL);        
        bool UpdateTaskDesc(UTL_UDSTaskDesc *taskDesc, UTL_UDSTaskDesc *parentTask);
        UTL_UDSTaskDesc* GetTaskDesc(const char *taskName) const;
        UTL_UDSTaskDesc* GetTaskDesc(int taskIndex) const;
        int GetTaskDescIndex(const char *taskName) const;
        int GetNumberOfTaskDescs() const { return taskList.LargestDefined() + 1; }
        bool ValidTaskIndex(int which) const;
        bool EnableTask(const char *taskName);  // Enable the task
        bool DisableTask(const char *taskName); // Disable the task 
        void CleanupTaskDesc();

        int GetNumTasksPassed() const { return numPasses; }
        int GetNumTasksFailed() const { return numFails; }
        int GetNumTasksDone() const   { return numDone;   }
        int GetNumTasksReset() const  { return numReset; }
        int GetNumTasksIncompleted() const { return numIncompletes; }
        int GetNumTasksError() const  { return numErrors; }
        bool IsInternalTester() const { return internalTester; } 
        void SetInternalTester(bool intTestFlag) { internalTester = intTestFlag; }

        // API to support customAction for SMC+
        bool AddCustomAction(const char *action, const char *lib, const char *func);
        UTL_UDSCustomAction *GetCustomAction(int actionIndex) const;
        const char *GetCustomActionName(int actionIndex) const;
        int GetCustomActionIndex(const char *action) const;
        void CleanupCustomActions();
        bool ValidCustomActionIndex(int actionIndex) const;
        int GetNumberOfCustomActions() const { return customActionList.LargestDefined() + 1; } 
        void DumpCustomActions(FILE *);

        // API to support setup List for SMC+
        bool AddSetupTask(const char *intName, const bool& enable = true);
        int GetTaskSetupIndex(const char *intName) const;
        int GetNumberOfTasksInSetupList() const { return setupList.LargestDefined() + 1; } 
        void DumpSetupList(FILE *);
        void CleanupSetupList();
        bool SaveSetupList(const char *fileName=NULL, const char *versionStr="1.0");
        bool LoadSetupList(const char *fileName);
                                                                           
        void DebugDump(FILE *, const char *taskName=NULL);    // either dump a task or dump all
        void EnableValidateTasks() { needValidate = true; }
        void DisableValidateTasks() { needValidate = false; }
        bool NeedValidate() { return needValidate; }
        void UpdateChildren(UTL_UDSTaskDesc *taskDesc);
   private:
        UTL_UDSTaskDescArray     taskList;        // List of task description
        UTL_UDSCustomActionArray customActionList;// List of customAction objects for current userRole
        UTL_UDSTaskSetupArray    setupList;       // List of setup task
        UTL_UDSRoleAttributePtr  roleAttrPtr;     // pointer to roleAttr

        sm_chrptr                setupListStr;   // name and path to the setup list, is "" if filter is used
        int                      executionIndex; // current running task desc index or action index
        int                      numTaskExec;
        bool                     internalTester;
        // Counters concept????
        int                      numPasses;
        int                      numFails;
        int                      numDone;
        int                      numReset;
        int                      numIncompletes;
        int                      numErrors;           
        bool                     needValidate;
   };

        
}                // End namespace UDS



    
#endif
