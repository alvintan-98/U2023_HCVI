/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////
// Author:      Denise Nguyen
// Module:      UTL_UDSTaskDescription.cpp
// Created:     Jan 25, 2010
//
// Description:
//
// History:
//   Date           Comments
// --------  ---  --------------------------------------------------------------//
// 01/25/10  DN   Created
//______________________________________________________________________________//
//
////////////////////////////////////////////////////////////////////////////////

#include <UTLErrorHandlerSA.hxx>
#include <GhostExec.hxx>
#include "TestProg.hxx"
#include "UTL_UDSTaskDescription.h"
#include "include/Breakpoint.h"
#include <string.h>
#include <algorithm>

using namespace UDS;
using namespace std;

// The "l_" here is to distinguish this var from the "global" one declared
// in UTL_UDSTaskDescription.h
static bool l_validatePhase = false;

namespace {
  bool isRoot(const char *cstr) {
    std::string str(cstr);
    std::transform(str.begin(), str.end(), str.begin(), std::ptr_fun<int, int>(std::tolower));
    return "root" == str;
  }
}

static const char *DiagRolesStr[] = {  // should match DiagRoles Enumeration
	"PmUser",            // Preventative Maintenance user
	"SysUser",           // System Repair user
	"ExtSysUser",        // Extended System Repair user
	"BoardUser",         // Board Repair user
	"EngDev",            // Engineering Developer
	"Undefined"          // Not define role yet
};


 // ===============   UTL_UDSGlobalOptions ========================
UTL_UDSGlobalOptions::UTL_UDSGlobalOptions()
    : BaseSharedObject(),
    userRole(ROLE_UNDEFINED), factoryMode(false), dlogLevel(DLOG_OFF), binaryDlog(true),
    haltOnFail(false), breakOnFail(false),  breakOnTestID(),  
    breakEnable(false), breakOnPercentLimit(0),  loopCount(1), configPin(-1), associatedHwPinCfg(-1),
    breakOnTestIDSet(false), breakOnPercentLimitSet(false)
{
    
}


UTL_UDSGlobalOptions::~UTL_UDSGlobalOptions()
{
    breakOnTestID.free();
}


void UTL_UDSGlobalOptions::SetUserRole(const DiagRoles& user)
{
    if ((user != ROLE_UNDEFINED) && (userRole != user)) {
        userRole = user;
        // Cleanup old userRole customActions list
        UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
        // Load new customActions list    
        BaseSharedString *ur = new(BASE_SHMINFO) BaseSharedString(DiagRolesStr[user]);
#if defined(DEBUG)
        printf("UserRole from BaseSharedString = %s\n", ur->GetString());
#endif
        EV_Command(LOAD_UDS_SETUP_XMLFILES, ur, 0, 0, 0, 0, TRUE);
    }
}


void UTL_UDSGlobalOptions::UpdateBreakEnable(bool send_update)
{
    UTL_BreakpointMode mode;
    if (breakEnable) {
        if (breakOnFail) 
            mode = UTL_BPM_OnFail;
        else
            mode = UTL_BPM_On;
    }
    else 
        mode = UTL_BPM_Off;

    EV_CURTP->GetBreakpointCore()->UpdateMode(mode, send_update);
}

// if true, enable itself and leave individual alone, if off, off all
void UTL_UDSGlobalOptions::SetBreakEnable(const bool &flag, bool send_update)
{
    breakEnable = flag;
    if (!breakEnable)         // The core break point class has the states on/off/onFail
        breakOnFail = false;  //   Since there is no offFail, turn off breakOnFail when 
    UpdateBreakEnable(send_update); // breakEnable is off.
}

void UTL_UDSGlobalOptions::SetBreakOnFail(const bool &flag, bool send_update)
{
    breakOnFail = (breakEnable && flag); // breakOnFail can only be set when breakEnable is on
    UpdateBreakEnable(send_update);
}

void UTL_UDSGlobalOptions::SetBreakOnTestID(const char *testID)
{
    breakOnTestID.strcpy(testID, BASE_SHARED_SHMINFO);
    breakOnTestIDSet = (testID && (*testID != '\0')) ? true : false;
    UpdateBreakEnable();
}

void UTL_UDSGlobalOptions::SetBreakOnPercentLimits(const double &limit)
{
    breakOnPercentLimit = limit;
    breakOnPercentLimitSet = (limit > 0.0) ? true : false;
    UpdateBreakEnable();
}

void UTL_UDSGlobalOptions::DebugDump(FILE *fp)
{
    fprintf(fp, "UserRole                %s\n", DiagRolesStr[userRole]); 
    fprintf(fp, "DlogLevel               %s\n", ((dlogLevel == DLOG_OFF) ? "Off" : ((dlogLevel == DLOG_ON) ? "On" : "OnFail")));
    fprintf(fp, "FactoryMode             %s\n", factoryMode ? "True" : "False");
    fprintf(fp, "BinaryDlog              %s\n", binaryDlog ? "True" : "False");
    fprintf(fp, "breakEnable             %s\n", breakEnable ? "True" : "False");
    fprintf(fp, "haltOnFail              %s\n", haltOnFail ? "True" : "False");
    fprintf(fp, "breakOnFail             %s\n", breakOnFail ? "True" : "False");
    fprintf(fp, "breakOnTestID           %s\n", breakOnTestID.dref());
    fprintf(fp, "breakOnPercentLimit     %f\n", breakOnPercentLimit);
    fprintf(fp, "config_pin_pgid         %d\n", configPin);
    fprintf(fp, "config_pin_name         %s\n", EV_Pgid::PgidToName((EV_Pgid)(configPin)));
    fprintf(fp, "assocHwPinCfg_pgid      %d\n", associatedHwPinCfg);
    fprintf(fp, "assocHwPinCfg_name      %s\n", EV_Pgid::PgidToName((EV_Pgid)(associatedHwPinCfg)));
    fprintf(fp, "enableLoadSavedSetup    %s\n", enableLoadSavedSetup ? "True" : "False");
    fprintf(fp, "savedSetupFile          %s\n", savedSetupFile.dref());
}


//=============  UTL_UDSTaskParameter Implementation =============


UTL_UDSTaskParameter::~UTL_UDSTaskParameter()
{
    paramNameStr.free();
    commentStr.free();
    paramValue.strVal.free();
}

void UTL_UDSTaskParameter::Dump(FILE *the_file)
{
    const char *name = GetParameterName();
    if (name) {  // Shmptr.hxx:164
        fprintf(the_file, "    Name = %s  Value = ", name);
        switch (paramType) {
        case TYPE_INT:
            int ivalue;
            GetParameterValue(name, ivalue);
            fprintf(the_file, "%d\n", ivalue); break;
        case TYPE_UINT:
            unsigned int uivalue;
            GetParameterValue(name, uivalue);
            fprintf(the_file, "%u\n", uivalue); break; // 32_to_64_porting
        case TYPE_FLOAT: 
            double fvalue;
            GetParameterValue(name, fvalue);
            fprintf(the_file, "%8.4g\n", fvalue); break;
        case TYPE_BOOL: 
            bool bvalue;
            GetParameterValue(name, bvalue);
            fprintf(the_file, "%s\n", (bvalue == true) ? "TRUE" : "FALSE"); break;
        case TYPE_STRING:
            const char* svalue = NULL;
            GetParameterValue(name, svalue);
            fprintf(the_file, "%s\n", svalue); break;
        }
    } else {
        fprintf(the_file, "    Name = <undefined>");
    }
}


// ==================  UTL_UDSTaskLimits Implementation ===========
 
UTL_UDSTaskLimits::~UTL_UDSTaskLimits()
{
    limitNameStr.free();
    commentStr.free();
    expectedLimit.strVal.free();
    lowerLimit.strVal.free();
    upperLimit.strVal.free();
    condition.strVal.free();
}

void UTL_UDSTaskLimits::Dump(FILE *the_file)
{
    const char *name = GetLimitName();
    if (name) {
        fprintf(the_file, "    Name = %s ", name);
        switch (limitType) {
        case TYPE_INT:
            int iexp, ilo, ihi, icond;
            GetLimits(name, iexp, ilo, ihi, icond);
            fprintf(the_file, "Exp = %d Lo = %d  Hi = %d Cond = %d\n", iexp, ilo, ihi, icond); break;
        case TYPE_UINT:
            unsigned int uexp, ulo, uhi, ucond;
            GetLimits(name, uexp, ulo, uhi, ucond);
            fprintf(the_file, "Exp = %u Lo = %u  Hi = %u Cond = %u\n", uexp, ulo, uhi, ucond); break; // 32_to_64_porting
        case TYPE_FLOAT: 
            double fexp, flo, fhi, fcond;
            GetLimits(name, fexp, flo, fhi, fcond);
            fprintf(the_file, "Exp = %8.4g Lo = %8.4g  Hi = %8.4g Cond = %8.4g\n", fexp, flo, fhi, fcond); break;
        case TYPE_STRING:
            const char* exp = NULL;
            const char* lo = NULL;
            const char* hi = NULL;
            const char* cond = NULL;
            GetLimits(name, exp, lo, hi, cond);
            fprintf(the_file, "Exp = %s Lo = %s Hi = %s Cond = %s\n", exp, lo, hi, cond ); break;
        }
    } else {
        fprintf(the_file, "    Name = <undefined>");
    }
}


// ===========  UTL_UDSTaskCharacterization Implementattion =======

UTL_UDSTaskCharacterization::~UTL_UDSTaskCharacterization()
{
    charNameStr.free();
    descriptionStr.free();
    charValue.strVal.free();
    defaultCharValue.strVal.free();
}



void UTL_UDSTaskCharacterization::ResetTaskCharacterization()
{
    charValue = defaultCharValue;
}


void UTL_UDSTaskCharacterization::Dump(FILE *the_file)
{
    const char *name = GetCharName();
    if (name) {
        fprintf(the_file, "    Name = %s  Value = ", name);
        switch (charType) {
        case TYPE_INT:
            int value;
            GetTaskCharacterization(name, value);
            fprintf(the_file, "%d", value); break;
        case TYPE_UINT:
            unsigned int uvalue;
            GetTaskCharacterization(name, uvalue);
            fprintf(the_file, "%u", uvalue); break; // 32_to_64_porting
        case TYPE_FLOAT: 
            double fvalue;
            GetTaskCharacterization(name, fvalue);
            fprintf(the_file, "%8.4g", fvalue); break;
        case TYPE_BOOL: 
            bool bvalue;
            GetTaskCharacterization(name, bvalue);
            fprintf(the_file, "%s", (bvalue == true) ? "TRUE" : "FALSE"); break;
        case TYPE_STRING:
            const char* svalue = NULL;
            GetTaskCharacterization(name, svalue);
            fprintf(the_file, "%s", svalue); break;
        }
        fprintf(the_file, "    Descrip: %s \n", GetCharDescription());
    } else {
        fprintf(the_file, "    Name = <undefined>");
    }
}


// ========================  UTL_UDSTaskDesc ==========================
// Accessor functions to create a task or a group
// ====================================================================

UTL_UDSTaskDesc::UTL_UDSTaskDesc(bool isGrp, const char *intName, const char *parent)
    : BaseSharedObject(),
      isGroup(isGrp), 
      internalNameStr(intName, BASE_SHARED_SHMINFO),
      externalNameStr(),
      descriptionStr(),
      parentStr(parent, BASE_SHARED_SHMINFO),
      srcLibraryStr(),
      classNameStr(),
      orderNumber(DEFAULT_TASK_ORDER),
      instrumentNameStr(),
      hwTypeStr(),
      assocHwTypeStr(),
      stdfNameStr(),
      taskIndex(-1),
      numExecs(0),
      taskEnable(false),
      taskBreakpoint(false),
      taskStatus(DIAGSTATUS_NO_STATUS),
      taskAttributesStr(),
      testerTypeStr(),
      loadboardsStr(),
      needLoad(true),
      needUpdate(true),
      hasChild(false),
      taskParamsArr(BASE_SHARED_SHMINFO),
      taskLimitsArr(BASE_SHARED_SHMINFO),
      taskCharsArr(BASE_SHARED_SHMINFO)
{
}

 
UTL_UDSTaskDesc::~UTL_UDSTaskDesc()
{
    internalNameStr.free();
    externalNameStr.free();
    parentStr.free();
    srcLibraryStr.free();
    classNameStr.free();
    descriptionStr.free();
    stdfNameStr.free();
    instrumentNameStr.free(),
    hwTypeStr.free();
    assocHwTypeStr.free();
    taskAttributesStr.free();
    testerTypeStr.free();
    loadboardsStr.free();
    for (int i = 0; i < GetNumberOfTaskParams(); i++)
    {
        delete taskParamsArr[i].dref();
        taskParamsArr[i].SetNull();
    }
    taskParamsArr.Zap();

    for (int i = 0; i < GetNumberOfTaskLimits(); i++)
    {
        delete taskLimitsArr[i].dref();
        taskLimitsArr[i].SetNull();
    }
    taskLimitsArr.Zap();

    for (int i = 0; i < GetNumberOfTaskChars(); i++)
    {
        delete taskCharsArr[i].dref();
        taskCharsArr[i].SetNull();
    }
    taskCharsArr.Zap();

}

void UTL_UDSTaskDesc::SetExternalName(const char *extName)
{
    externalNameStr.strcpy(extName, BASE_SHARED_SHMINFO);
}

void UTL_UDSTaskDesc::SetParent(const char *parent)
{
    parentStr.strcpy(parent, BASE_SHARED_SHMINFO);
}

void UTL_UDSTaskDesc::SetDescription(const char *desc)
{
    descriptionStr.strcpy(desc, BASE_SHARED_SHMINFO);
}

void UTL_UDSTaskDesc::SetSourceLibrary(const char *srcLib)
{
    srcLibraryStr.strcpy(srcLib, BASE_SHARED_SHMINFO);
}

void UTL_UDSTaskDesc::SetClassName(const char *className)
{
    classNameStr.strcpy(className, BASE_SHARED_SHMINFO);
}


void UTL_UDSTaskDesc::SetStdfName(const char *stdf)
{
    stdfNameStr.strcpy(stdf, BASE_SHARED_SHMINFO);
}

void UTL_UDSTaskDesc::SetInstrumentName(const char *instrumentName)
{
	instrumentNameStr.strcpy(instrumentName, BASE_SHARED_SHMINFO);
}

void UTL_UDSTaskDesc::SetHardwareTypeStr(const char *hwType)
{
    hwTypeStr.strcpy(hwType, BASE_SHARED_SHMINFO);
}

void UTL_UDSTaskDesc::SetAssociatedHwTypeStr(const char *hwType)
{
    assocHwTypeStr.strcpy(hwType, BASE_SHARED_SHMINFO);
}

void UTL_UDSTaskDesc::SetTesterType(const char *tt)
{
    testerTypeStr.strcpy(tt, BASE_SHARED_SHMINFO);
}

// -----------------------------------------------------------------------------------------
// Exception: SPR137607, SPR138695: Different from other string fields defined in UTL_UDSTaskDescription
// object, the attribute, and loadboards will be a concatinated string of its parent
// -----------------------------------------------------------------------------------------

// scan throught commas delimiter string src2 to find any non duplicate data
// with src1, then merge that substring to src1, continue to do for all substring
// in src2, then return the final retStr
char *UTL_UDSTaskDesc::MergeString(const char *src1, const char *src2)
{
    char *retStr = NULL;
    if ((src1 && src1[0] != '\0') && (src2 && src2[0] != '\0'))
    {
        retStr = new char[strlen(src1) + strlen(src2) + 2]; // +1 for extra ",", +1 for null termination
        if (retStr) {
            strcpy(retStr, src1);
            std::string delimiters = ",";
            std::string src2Str = src2;
            std::string::size_type lastPos = src2Str.find_first_not_of(delimiters, 0); // skip delimiters at beginning.
            std::string::size_type pos = src2Str.find_first_of(delimiters, lastPos); // find first "non-delimiter".

            while (std::string::npos != pos || std::string::npos != lastPos)
            {
                std::string tokenStr = src2Str.substr(lastPos, pos - lastPos);
                lastPos = src2Str.find_first_not_of(delimiters, pos);// skip delimiters.  Note the "not_of"
                pos = src2Str.find_first_of(delimiters, lastPos);// find next "non-delimiter"
                if (strstr(retStr, tokenStr.c_str()) == NULL) {
                    strcat(retStr, ",");
                    strcat(retStr, tokenStr.c_str());
                }
            }
        }
    }
    return retStr;
}


void UTL_UDSTaskDesc::SetAttributes(const char *attr)
{
    if (attr && attr[0] != '\0')
    {
        if (taskAttributesStr.dref() != NULL) {
            char *retAttr = MergeString(taskAttributesStr.dref(), attr);
            if (retAttr) {
                taskAttributesStr.strcpy(retAttr,  BASE_SHARED_SHMINFO);
                delete []retAttr;
            }
        } else {
            taskAttributesStr.strcpy(attr, BASE_SHARED_SHMINFO);
        }
    }
}


void UTL_UDSTaskDesc::SetLoadboards(const char *lb)
{
    loadboardsStr.strcpy(lb, BASE_SHARED_SHMINFO);
}

const char *UTL_UDSTaskDesc::GetTaskParameterComment(const char *paramName) 
{
    int index = -1;
    const char *retVal = NULL;
    if (foundParameterSet(paramName, index)) {
        UTL_UDSTaskParameter *param = taskParamsArr[index].dref();
        retVal = param->GetParameterComment();
    } 
    return retVal;
}

// take the index into the list of characterization parameters. Return the parameter name and the data type.
bool UTL_UDSTaskDesc::GetTaskCharacterization(int index, const char *&charName, DataType &type)
{
    bool status = false;

    if (ValidTaskCharIndex(index)) {
        UTL_UDSTaskCharacterization *taskChar = taskCharsArr[index].dref();
        charName = taskChar->GetCharName();
        type = taskChar->GetDataType();
        status = true;
    }

    return status;
}

// Update the description string for the given char param.
// Returns false if the char param does not exist.
bool UTL_UDSTaskDesc::SetTaskCharDescription(const char *charName, const char *desc)
{
    for (int i=0; i <= taskCharsArr.LargestDefined(); ++i) {
        UTL_UDSTaskCharacterization *taskChar = taskCharsArr[i].dref();
        if (strcmp(taskChar->GetCharName(), charName) == 0) {
            taskChar->SetCharDescription(desc);
            return true;
        }
    }
    return false;
}

// Given a char param name, return the description string for that
// char param (if defined).  The description is returned in 'desc'.
// Returns false if the char param does not exist, a missing description is
// not an error.
bool UTL_UDSTaskDesc::GetTaskCharDescription(const char *charName, const char *desc)
{
    for (int i=0; i <= taskCharsArr.LargestDefined(); ++i) {
        UTL_UDSTaskCharacterization *taskChar = taskCharsArr[i].dref();
        if (strcmp(taskChar->GetCharName(), charName) == 0) {
            desc = (taskChar->GetCharDescription() == NULL) ?  "" : taskChar->GetCharDescription(); 
            return true;
        }
    }
    return false;
}

bool UTL_UDSTaskDesc::ResetTaskCharacterization(const char *charName)
{
    int index = -1;
    bool status = false;
    if (foundCharSet(charName, index)) {
        UTL_UDSTaskCharacterization *taskChar = taskCharsArr[index].dref();
        taskChar->ResetTaskCharacterization();
        status = true;
    }
    return status;

}

bool UTL_UDSTaskDesc::ValidTaskParameterIndex(int which) const
{
  return (which >= 0  &&  which <= taskParamsArr.LargestDefined());
}

bool UTL_UDSTaskDesc::ValidTaskLimitIndex(int which) const
{
  return (which >= 0  &&  which <= taskLimitsArr.LargestDefined());
}


bool UTL_UDSTaskDesc::ValidTaskCharIndex(int which) const
{
  return (which >= 0  &&  which <= taskCharsArr.LargestDefined());
}

UTL_UDSTaskParameter *UTL_UDSTaskDesc::GetTaskParameterByIndex(const int &index) const
{
    if (ValidTaskParameterIndex(index)) {
        return taskParamsArr[index].dref();
    }
    return NULL;
}

UTL_UDSTaskLimits *UTL_UDSTaskDesc::GetTaskLimitsByIndex(const int &index) const
{
    if (ValidTaskLimitIndex(index)) {
        return taskLimitsArr[index].dref();
    }
    return NULL;
}


UTL_UDSTaskCharacterization *UTL_UDSTaskDesc::GetTaskCharacterizationByIndex(const int &index) const
{

    if (ValidTaskCharIndex(index)) {
        return taskCharsArr[index].dref();
    }
    return NULL;
}

// Look up a char parameter by name, and return the complete struct.
UTL_UDSTaskCharacterization *UTL_UDSTaskDesc::GetTaskCharacterizationByName(const char *name) const
{
    for (int i=0; i <= taskCharsArr.LargestDefined(); ++i) {
        UTL_UDSTaskCharacterization *taskChar = taskCharsArr[i].dref();
        if (strcmp(taskChar->GetCharName(), name) == 0)
            return taskChar;
    }
    return NULL;
}

bool UTL_UDSTaskDesc::foundParameterSet(const char *paramName, int &index)
{
    // Assuming not found
    bool found = false;
    index = -1;
    for (int i = 0; i <  GetNumberOfTaskParams() && !found; i++) {
        UTL_UDSTaskParameter *param = taskParamsArr[i].dref();
        if (strcmp(param->GetParameterName(), paramName) == 0) {
            index = i;
            found = true;
        }
    }
    return found;
}



bool UTL_UDSTaskDesc::foundLimitSet(const char *limitName, int &index)
{
    // Assuming not found
    bool found = false;
    index = -1;
    for (int i = 0; i < GetNumberOfTaskLimits() && !found; i++) {
        UTL_UDSTaskLimits *limit = taskLimitsArr[i].dref();
        if (strcmp(limit->GetLimitName(), limitName) == 0) {
            index = i;
            found = true;
        }
    }
    return found;
}



bool UTL_UDSTaskDesc::foundCharSet(const char *charName, int &index)
{
    // Assuming not found
    bool found = false;
    index = -1;
    for (int i = 0; i < GetNumberOfTaskChars() && !found; i++) {
        UTL_UDSTaskCharacterization *taskChar = taskCharsArr[i].dref();
        if (strcmp(taskChar->GetCharName(), charName) == 0) {
            index = i;
            found = true;
        }
    }
    return found;
}


bool UTL_UDSTaskDesc::CopyTaskParameter(UTL_UDSTaskDesc *srcTask, bool overwritten)
{
    bool status = true;
    // Inherit task params from srcTask
    for (int i = 0; i < srcTask->GetNumberOfTaskParams() && (status == true); i++) {
        UTL_UDSTaskParameter *param = srcTask->GetTaskParameterByIndex(i);
        const char *Name = param->GetParameterName();
        const char *Desc = param->GetParameterComment();
        DataType type = param->GetDataType();
        status = false;
        switch (type) {
        case TYPE_INT: 
        {
            int ivalue = 0;
            if (param->GetParameterValue(Name, ivalue) == true)
                status = AddTaskParameter(Name, ivalue, Desc, overwritten);
        }
        break;
        case TYPE_UINT:
        {
            unsigned int uivalue = 0;
            if (param->GetParameterValue(Name, uivalue) == true)
                status = AddTaskParameter(Name, uivalue, Desc, overwritten);
        }
        break;
        case TYPE_FLOAT:
        {
            double fvalue = 0.0;
            if (param->GetParameterValue(Name, fvalue) == true)
                status = AddTaskParameter (Name, fvalue, Desc, overwritten);
        }
        break;
        case TYPE_BOOL:
        {
            bool bvalue;
            if (param->GetParameterValue(Name, bvalue) == true)
                status = AddTaskParameter(Name, bvalue, Desc, overwritten);
        }
        break;
        case TYPE_STRING:
        {
            const char *svalue = NULL;
            if (param->GetParameterValue(Name, svalue) == true)
                status = AddTaskParameter(Name, svalue, Desc, overwritten);
        }
        break;
        }
    }
    return status;
}


bool UTL_UDSTaskDesc::CopyTaskLimits(UTL_UDSTaskDesc *srcTask, bool overwritten)
{
    bool status = true;
    // Inherit task limits from srcTask
    for (int i = 0; i < srcTask->GetNumberOfTaskLimits() && (status == true); i++) {
        UTL_UDSTaskLimits *limits = srcTask->GetTaskLimitsByIndex(i);
        const char *Name = limits->GetLimitName();
        const char *Desc = limits->GetLimitComment();
        DataType type = limits->GetDataType();
        status = false;
        switch (type) {
        case TYPE_INT: 
        {
            int exp, lo, hi, cond;
            if (limits->GetLimits(Name, exp, lo, hi, cond) == true)
                status = AddTaskLimits(Name, exp, lo, hi, cond, Desc, overwritten);
        }
        break;
        case TYPE_UINT:
        {
            unsigned int uexp, ulo, uhi, ucond;
            if (limits->GetLimits(Name, uexp, ulo, uhi, ucond) == true)
                status = AddTaskLimits(Name, uexp, ulo, uhi, ucond, Desc, overwritten);
        }
        break;
        case TYPE_FLOAT:
        {
            double fexp, flo, fhi, fcond;
            if (limits->GetLimits(Name, fexp, flo, fhi, fcond) == true)
                status = AddTaskLimits(Name, fexp, flo, fhi, fcond,  Desc, overwritten);
        }
        break;
        case TYPE_STRING:
        {
            const char *sexp, *slo, *shi, *scond;
            sexp = slo = shi = scond = NULL;
            if (limits->GetLimits(Name, sexp, slo, shi, scond) == true)
                status = AddTaskLimits(Name, sexp, slo, shi, scond, Desc, overwritten);
        }
        break;
        }
    }
    return status;
}

void UTL_UDSTaskDesc::DumpParams(FILE *the_file)
{
    fprintf(the_file, "TaskParameters     :\n");
    for (int i = 0; i <  GetNumberOfTaskParams(); i++) {
         UTL_UDSTaskParameter *param = taskParamsArr[i].dref();
         param->Dump(the_file);
    }
}


void UTL_UDSTaskDesc::DumpLimits(FILE *the_file)
{
    fprintf(the_file, "TaskLimits         :\n");
    for (int i = 0; i <  GetNumberOfTaskLimits(); i++) {
         UTL_UDSTaskLimits *limit = taskLimitsArr[i].dref();
         limit->Dump(the_file);
    }
}

void UTL_UDSTaskDesc::DumpChars(FILE *the_file)
{
    fprintf(the_file, "Task Characterization :\n");
    for (int i = 0; i <  GetNumberOfTaskChars(); i++) {
         UTL_UDSTaskCharacterization *chars = taskCharsArr[i].dref();
         chars->Dump(the_file);
    }
}


void UTL_UDSTaskDesc::DumpAll(FILE *the_file)
{
    const char *text = NULL;
    fprintf(the_file, "IsGroup            = %s\n", IsTaskGroup() ? "TRUE" : "FALSE");
    fprintf(the_file, "Internal Name      = %s\n", GetInternalName());
    fprintf(the_file, "External Name      = %s\n", GetExternalName());
    fprintf(the_file, "Parent Name        = %s\n", GetParent());
    fprintf(the_file, "Description        = %s\n", ((text = GetDescription()) == NULL) ? "" : text);
    fprintf(the_file, "Order              = %d\n", GetOrder());
    fprintf(the_file, "Library            = %s\n", GetSourceLibrary());
    fprintf(the_file, "Class Name         = %s\n", GetClassName());
    fprintf(the_file, "Stdf Datalog       = %s\n", GetStdfName());
    fprintf(the_file, "Instrument Name    = %s\n", GetInstrumentName());
    fprintf(the_file, "Hardware Type      = %s\n", GetHardwareTypeStr());
    fprintf(the_file, "Associated HW Type = %s\n", GetAssociatedHwTypeStr());
    fprintf(the_file, "Attributes         = %s\n", GetAttributes());
    fprintf(the_file, "TesterType         = %s\n", GetTesterType());
    fprintf(the_file, "Loadboards         = %s\n", GetLoadboards());
    fprintf(the_file, "Enable             = %s\n", IsTaskEnable() ? "True" : "False");
    DumpParams(the_file);
    DumpLimits(the_file);
    DumpChars(the_file);
}



// =======================  UTL_UDSCustomAction  =======================
// Accessor functions for custom actions
// =====================================================================

// ===============  UTL_UDSCustomAction ==================

UTL_UDSCustomAction::UTL_UDSCustomAction(const char *action, const char *lib, const char *func) 
  : BaseSharedObject(),
    actionName(action, BASE_SHARED_SHMINFO),
    library(lib, BASE_SHARED_SHMINFO),  
    function(func, BASE_SHARED_SHMINFO)
{
    MyFunc = NULL;
}


UTL_UDSCustomAction::~UTL_UDSCustomAction()
{
    actionName.free();
    library.free();
    function.free();
    if (MyFunc)
        MyFunc = NULL;
}


void UTL_UDSCustomAction::DebugDump(FILE *fp)
{
    fprintf(fp, "CustomAction = %s\n", GetCustomActionName());
    fprintf(fp, "   Library   = %s\n", GetLibraryName());
    fprintf(fp, "   Function  = %s\n", GetFunctionName());
}


// =====================  UTL_UDSRoleAttribute   =======================
// Accessor functions for role attribute
// =====================================================================


UTL_UDSRoleAttribute::UTL_UDSRoleAttribute(const char *attr, const char *setupListName) 
  : BaseSharedObject(),
    attribute(attr, BASE_SHARED_SHMINFO),
    setupList(setupListName, BASE_SHARED_SHMINFO)
{
}


UTL_UDSRoleAttribute::~UTL_UDSRoleAttribute()
{
    attribute.free();
    setupList.free();
}

                                                                              
void UTL_UDSRoleAttribute::DebugDump(FILE *fp)
{
    fprintf(fp, "   Attributes   = %s\n", GetRoleAttribute());
    fprintf(fp, "   SetupList    = %s\n", GetSetupListFileName());
}



// ========================  UTL_UDSSetupTask =========================
// Accessor functions for setup task
// ====================================================================

UTL_UDSTaskSetup::UTL_UDSTaskSetup(const char *taskName, bool enable)
   : BaseSharedObject(),
     intTaskNameStr(taskName, BASE_SHARED_SHMINFO),
     taskEnable(enable)
{
}


UTL_UDSTaskSetup::~UTL_UDSTaskSetup()
{
    intTaskNameStr.free();
}



void UTL_UDSTaskSetup::DebugDump(FILE *fp)
{
    fprintf(fp, "Task Name = %s\n", GetTaskName());
    fprintf(fp, "   Enable = %s\n", IsTaskEnable() ? "True" : "False");
}

                                                             
void UTL_UDSTaskSetup::Save(FILE *fp)
{
    const char doubleQuote = '"';

    fprintf(fp, "   <Task Name=%c%s%c>", doubleQuote, GetTaskName(), doubleQuote);
    if (IsTaskEnable() == false)  {
        fprintf(fp, "\n       <Enable>false</Enable>\n");
        fprintf(fp, "   ");
    }
    fprintf(fp, "</Task>\n");
}


// =====================  UTL_UDSGlobalTaskList =======================
// Accessor functions to create a global task list
// ====================================================================



UTL_UDSGlobalTaskList::UTL_UDSGlobalTaskList()
    : BaseSharedObject(),
      taskList(BASE_SHARED_SHMINFO),
      customActionList(BASE_SHARED_SHMINFO),
      setupList(BASE_SHARED_SHMINFO),
      setupListStr(),
      internalTester(true),
      roleAttrPtr(),
      needValidate(false)
{                         
}


UTL_UDSGlobalTaskList::~UTL_UDSGlobalTaskList()
{
    setupListStr.free();
    CleanupTaskDesc();
    CleanupCustomActions();
    CleanupSetupList();
    CleanupRoleAttribute();
}


void UTL_UDSGlobalTaskList::CleanupTaskDesc()
{
    for (int i = 0; i < GetNumberOfTaskDescs(); i++) {
        delete taskList[i].dref();
        taskList[i].SetNull();
    }
    taskList.Zap();
}

void UTL_UDSGlobalTaskList::CleanupCustomActions()
{
    for (int i = 0; i < GetNumberOfCustomActions(); i++) {
        delete customActionList[i].dref();
        customActionList[i].SetNull();
    }
    customActionList.Zap();

}

void UTL_UDSGlobalTaskList::CleanupRoleAttribute()
{
    if (!roleAttrPtr.IsNull())
        delete roleAttrPtr.dref();
}


void UTL_UDSGlobalTaskList::CleanupSetupList()
{

    for (int i = 0; i < GetNumberOfTasksInSetupList(); i++) {
        delete setupList[i].dref();
        setupList[i].SetNull();
    }
    setupList.Zap();
}


UTL_UDSTaskDesc* UTL_UDSGlobalTaskList::GetTaskDesc(const char *name) const
{
    for (int i = 0; i < GetNumberOfTaskDescs(); i++) {
        UTL_UDSTaskDesc *taskDesc = taskList[i].dref();
        if (strcmp(taskDesc->GetInternalName(), name) == 0) {
            return taskDesc;
        }
    }
    return NULL;
}


bool UTL_UDSGlobalTaskList::ValidTaskIndex(int which) const
{
  return (which >= 0  &&  which <= taskList.LargestDefined());
}


UTL_UDSTaskDesc *UTL_UDSGlobalTaskList::GetTaskDesc(int index) const
{

    if (ValidTaskIndex(index)) {
        return taskList[index].dref();
    } 
    return NULL;
}


int UTL_UDSGlobalTaskList::GetTaskDescIndex(const char *name) const
{
    for (int i = 0; i < GetNumberOfTaskDescs(); i++) {
        UTL_UDSTaskDesc *taskDesc = taskList[i].dref();
        if (strcmp(taskDesc->GetInternalName(), name) == 0) {
            return i;
        }
    }
    return -1;
}

bool UTL_UDSGlobalTaskList::UpdateTaskDesc(UTL_UDSTaskDesc *taskDesc, UTL_UDSTaskDesc *parentTask)
{
    char buff[BUFSIZ];
    bool status = true;
    bool isGrp = taskDesc->IsTaskGroup();
    if  (parentTask != NULL)  {

        const char *inhStr = parentTask->GetClassName();
        if (inhStr && (strcmp(taskDesc->GetClassName(), "") == 0))
            taskDesc->SetClassName(inhStr);
        // if it is a fully loaded task, with fully loaded parent but no parent className, error
        if ( l_validatePhase && (!isGrp) && !parentTask->doNeedUpdate() && !parentTask->doNeedLoad() && (strcmp(taskDesc->GetClassName(), "") == 0)  ) {
            sprintf(buff, "Error !!! AddTaskDesc(): Missing Task ClassName for Task %s", taskDesc->GetInternalName());
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
            return false;
        }
        inhStr = parentTask->GetSourceLibrary();
        if (inhStr && (strcmp(taskDesc->GetSourceLibrary(), "") == 0))
            taskDesc->SetSourceLibrary(inhStr);

        // if it is a fully loaded task, with fully loaded parent but no class lib, error
        if ( l_validatePhase && (!isGrp) && !parentTask->doNeedUpdate() && !parentTask->doNeedLoad() && (strcmp(taskDesc->GetSourceLibrary(), "") == 0) )
        {
            sprintf(buff, "Error!!! AddTaskDesc(): Missing Task Source Library for Task %s", taskDesc->GetInternalName());
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
            return false;
        }
        inhStr = parentTask->GetHardwareTypeStr();
        if (inhStr && (strcmp(taskDesc->GetHardwareTypeStr(), "") == 0))
            taskDesc->SetHardwareTypeStr(inhStr); 
        inhStr = parentTask->GetInstrumentName();
        if (inhStr && (strcmp(taskDesc->GetInstrumentName(), "") == 0)) 
            taskDesc->SetInstrumentName(inhStr); 
        inhStr = parentTask->GetStdfName();
        if (inhStr && (strcmp(taskDesc->GetStdfName(), "") == 0))
            taskDesc->SetStdfName(inhStr);
        inhStr = parentTask->GetAttributes();
        if (inhStr) 
            taskDesc->SetAttributes(inhStr);
        inhStr = parentTask->GetTesterType();
        if (inhStr && (strcmp(taskDesc->GetTesterType(), "") == 0)) 
            taskDesc->SetTesterType(inhStr);
        inhStr = parentTask->GetLoadboards();
        if (inhStr && (strcmp(taskDesc->GetLoadboards(), "") == 0)) 
            taskDesc->SetLoadboards(inhStr);
        status = taskDesc->CopyTaskParameter(parentTask, false);
        if (status == true) status = taskDesc->CopyTaskLimits(parentTask, false);
    } 
    return status;
}


void UTL_UDSGlobalTaskList::UpdateChildren(UTL_UDSTaskDesc *taskDesc)
{
    if (taskDesc->hasChildren()) {
        // check all children and see if need to update then updated
        UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
        for (int i = 0; i < pGlobalTask->GetNumberOfTaskDescs(); i++) {
            UTL_UDSTaskDesc *childTask = pGlobalTask->GetTaskDesc(i);
            const char *parentName = childTask->GetParent();
            if (strcmp(taskDesc->GetInternalName(), parentName) == 0) {
                UpdateTaskDesc(childTask, taskDesc);
                childTask->SetNeedUpdate(false);
                if (childTask->hasChildren())
                    UpdateChildren(childTask);
            }
        }
    }
}

bool UTL_UDSGlobalTaskList::AddTaskDesc(bool isGrp, const char *taskName, const char *parent, const char *library, const char *className)
{                                                                                
    bool status = true;
    char buff[BUFSIZ];
    bool taskExist = true;   // Assume task already exist in the globalTaskList

    if ((taskName && *taskName != '\0') && (parent && *parent != '\0')) {
        // Check if task already exists and see it is fully loaded then return
        UTL_UDSTaskDesc *taskDesc = GetTaskDesc(taskName);
        // if task exist but not need update or load then return
        if (taskDesc && !taskDesc->doNeedUpdate() && !taskDesc->doNeedLoad())
            return status;
        // if not exist, then create it
        if (!taskDesc) {
            taskExist = false;
            taskDesc = new(BASE_SHARED_SHMINFO) UTL_UDSTaskDesc(isGrp, taskName, parent);
            if (!taskDesc) {
                sprintf(buff, "Warning !!! AddTaskDesc(): Unable to create task %s\n", taskName);
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);  
                return false;
            }
            if (isRoot(parent)) {  // first generation child, load now
                taskDesc->SetNeedLoad(false);
                taskDesc->SetNeedUpdate(false);
            }
        } else if (taskDesc->doNeedLoad()) {  // task is now loaded
            taskDesc->SetNeedLoad(false); 
            taskDesc->SetTaskGroup(isGrp);
            taskDesc->SetParent(parent);
        }
        if (taskDesc) {
            // Trace back the parent to inherit other features
            UTL_UDSTaskDesc *parentTask = GetTaskDesc(parent); 
            if (!parentTask && !isRoot(parent) ) {// if parent not found, create a bogus one, then reload later and validate its children
                parentTask = new(BASE_SHARED_SHMINFO) UTL_UDSTaskDesc(false, parent, "");
                if (!parentTask) {
                    sprintf(buff, "Warning !!! AddTaskDesc(): Unable to create task %s\n", parent);
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);  
                    delete taskDesc; taskDesc = NULL;
                    return false;
                }             
            } 
            if (parentTask) {
                parentTask->SetHasChildren(true);
                if (!parentTask->doNeedLoad()) 
                    taskDesc->SetNeedUpdate(false);

                // if parent need reload, or update, child must be reupdate
                if (parentTask->doNeedLoad() || parentTask->doNeedUpdate()) {
                    EnableValidateTasks();
                }
            }
            if (library && library[0] != '\0')
                taskDesc->SetSourceLibrary(library);

            if (className && className[0] != '\0') 
                taskDesc->SetClassName(className);

            // Inherit HWType, STDFName, taskAttributes, testerType, loadboards & taskParameters, taskLimits if they are there
            status = UpdateTaskDesc(taskDesc, parentTask);
            // at 2nd round of parsing, if task need update but parent not loaded then error
            if (status == true) {
                if (l_validatePhase && taskDesc->doNeedUpdate()) {
                    if (parentTask->doNeedLoad())
                    {
                        sprintf(buff, "Error!!! AddTaskDesc(): Missing parent task %s for task %s", parent, taskName);
                        UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                        delete taskDesc; taskDesc = NULL;
                        delete parentTask, parentTask = NULL;
                        return false;
                    }
                }
                int index = GetNumberOfTaskDescs();
                // if parenttask is not in the globaltasklist, store it
                if (parentTask && (GetTaskDescIndex(parent) == -1)) {
                    parentTask->SetTaskDescIndex(index);
                    taskList[index++] = parentTask;
                }
                // task is not in the globaltasklist, then store it
                if (!taskExist) {
                    taskDesc->SetTaskDescIndex(index);
                    taskList[index] = taskDesc;
                }
                if (!taskDesc->doNeedLoad() && taskDesc->hasChildren()) {
                    // check all children and see if need to update then updated
                    UpdateChildren(taskDesc);
                }
            }
            else
            {
                delete taskDesc;
                taskDesc = NULL;
            }
        }
    }
    return status;
}


bool UTL_UDSGlobalTaskList::EnableTask(const char *taskName)
{
    bool found = false;
    UTL_UDSTaskDesc *taskDesc = GetTaskDesc(taskName);
    if (taskDesc) {
        taskDesc->EnableTask();
        found = true;
    }
    return found;
}


bool UTL_UDSGlobalTaskList::DisableTask(const char *taskName)
{
    bool found = false;
    UTL_UDSTaskDesc *taskDesc = GetTaskDesc(taskName);
    if (taskDesc) {
        taskDesc->DisableTask();
        found = true;
    }
    return found;
}


bool UTL_UDSGlobalTaskList::AddCustomAction(const char *customAction, const char *libraryName, const char *functionName)
{
    if ((customAction && *customAction != '\0') && (libraryName && *libraryName != '\0') && (functionName && *functionName != '\0')) 
    {
        if (GetCustomActionIndex(customAction) != -1) {
            char buff[BUFSIZ];
            sprintf(buff, "Warning !!! AddCustomAction(): Custom Action %s already existed\n", customAction);
            UTL_ReportError (UTL_ERR_INVALID_OBJECT, buff, NULL, __FILE__, __LINE__);  
            return false;
        }
        UTL_UDSCustomAction *action = new(BASE_SHARED_SHMINFO) UTL_UDSCustomAction(customAction, libraryName, functionName);
        if (action) {
            int index = GetNumberOfCustomActions();
            customActionList[index] = action;
            return true;
        }
    }
    return false;
}


bool UTL_UDSGlobalTaskList::ValidCustomActionIndex(int which) const
{
  return (which >= 0  &&  which <= customActionList.LargestDefined());
}



UTL_UDSCustomAction *UTL_UDSGlobalTaskList::GetCustomAction(int actionIndex) const
{
    if (ValidCustomActionIndex(actionIndex)) {
        return customActionList[actionIndex].dref();
    } 
    return NULL;
}


const char *UTL_UDSGlobalTaskList::GetCustomActionName(int actionIndex) const
{
    if (ValidCustomActionIndex(actionIndex)) 
        return customActionList[actionIndex].dref()->GetCustomActionName();
    return NULL;
}


int UTL_UDSGlobalTaskList::GetCustomActionIndex(const char *actionName) const
{
    for (int i = 0; i < GetNumberOfCustomActions(); i++) {
        UTL_UDSCustomAction *custAction = customActionList[i].dref();
        if (strcmp(custAction->GetCustomActionName(), actionName) == 0) {
            return i;
        }
    }
    return -1;
}


void UTL_UDSGlobalTaskList::DumpCustomActions(FILE *the_file)
{
    for (int i = 0; i < GetNumberOfCustomActions(); i++) {
        UTL_UDSCustomAction *custAction = customActionList[i].dref();
        if (custAction != NULL) 
            custAction->DebugDump(the_file);
    }
}




void UTL_UDSGlobalTaskList::DebugDump(FILE *the_file, const char *taskName)
{
    if (!the_file) return;

    UTL_UDSTaskDesc *taskDesc = NULL;
    if (taskName && (*taskName != '\0')) {
        taskDesc = GetTaskDesc(taskName);
        if (taskDesc != NULL) 
            taskDesc->DumpAll(the_file);
        else 
            fprintf(the_file, "TaskName doesn't exist\n");
    } else {
        for (int i = 0; i < GetNumberOfTaskDescs(); i++) {
            taskDesc = taskList[i].dref();
            if (taskDesc != NULL) {
               fprintf(the_file, "=========== Task Description %d ============\n", i+1);
               taskDesc->DumpAll(the_file);
            }
        }
        DumpCustomActions(the_file);
        DumpSetupList(the_file);
    }
}


// ================= SMC+ Support =====================================

bool UTL_UDSGlobalTaskList::ExecuteTask(int taskIndex)
{
    bool sent = false;
    executionIndex = taskIndex;
    sent = EV_Command(EXEC_SMC_COMMAND, BaseSharedObjectPtr::SHMNULL(), (int16)SMC_EXECUTE_TASK);
    return sent;
}


bool UTL_UDSGlobalTaskList::Initialize(int taskIndex)
{
    bool sent = false;
    executionIndex = taskIndex;
    sent = EV_Command(EXEC_SMC_COMMAND, BaseSharedObjectPtr::SHMNULL(), (int16)SMC_INIT_TASK);
    return sent;
}


bool UTL_UDSGlobalTaskList::Update(int taskIndex)
{
    bool sent = false;
    executionIndex = taskIndex;
    sent = EV_Command(EXEC_SMC_COMMAND, BaseSharedObjectPtr::SHMNULL(), (int16)SMC_UPDATE_TASK);
    return sent;
}

bool UTL_UDSGlobalTaskList::ExecuteAction(int actionIndex)
{
    bool sent = false;
    executionIndex = actionIndex;
    sent = EV_Command(EXEC_SMC_COMMAND, BaseSharedObjectPtr::SHMNULL(), (int16)SMC_EXECUTE_ACTION);
    return sent;
}


int UTL_UDSGlobalTaskList::GetTaskSetupIndex(const char *intName) const
{
    for (int i = 0; i < GetNumberOfTasksInSetupList(); i++) {
        UTL_UDSTaskSetup *taskSetup = setupList[i].dref();
        if (strcmp(taskSetup->GetTaskName(), intName) == 0) {
            return i;
        }
    }
    return -1;
}

bool UTL_UDSGlobalTaskList::AddSetupTask(const char *intName, const bool &enable)
{
    int index = -1;
    if (intName && *intName != '\0') {
        if ((index = GetTaskSetupIndex(intName)) == -1)
        {
            UTL_UDSTaskSetup *taskSetup = new(BASE_SHARED_SHMINFO) UTL_UDSTaskSetup(intName, enable);
            if (taskSetup) {
                index = GetNumberOfTasksInSetupList();
                setupList[index] = taskSetup;
            }
        }
        // if task is enable, then enable it
        if (enable == true)
            EnableTask(intName);
        else
            DisableTask(intName);
        return true;
    }
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Error!!! AddSetupTask(): Invalid Task Name", NULL, __FILE__, __LINE__);
    return false;

}



void UTL_UDSGlobalTaskList::SetSetupListFileName(const char *fileNameWithPath)
{
    if (fileNameWithPath && (*fileNameWithPath != '\0'))
    {
        // CLeanup first if there were something there 
        setupListStr.free();
        setupListStr.strcpy(fileNameWithPath, BASE_SHARED_SHMINFO);
    }
}



bool UTL_UDSGlobalTaskList::SetRoleAttribute(const char *attr, const char *setup)
{
    bool status = false;
    CleanupRoleAttribute();
    if (attr && *attr != '\0') {
        roleAttrPtr = new (BASE_SHARED_SHMINFO) UTL_UDSRoleAttribute(attr, setup);
        status = true;
    }
    SetSetupListFileName(setup);
    return status;
}

const char *UTL_UDSGlobalTaskList::GetRoleAttribute() const
{
    const char *roleAttr = NULL;
    if (!roleAttrPtr.IsNull())
        roleAttr = roleAttrPtr.dref()->GetRoleAttribute();
    return roleAttr;
}


void UTL_UDSGlobalTaskList::DumpSetupList(FILE *fp)
{
    if (!fp) return;
    fprintf(fp, "Setup List :\n");
    for (int i = 0; i <  GetNumberOfTasksInSetupList(); i++) {
         UTL_UDSTaskSetup *setup = setupList[i].dref();
         setup->DebugDump(fp);
    }

}



bool UTL_UDSGlobalTaskList::SaveSetupList(const char *fileName, const char *versionStr)
{
    const char doubleQuote = '"';
    const char *fName = fileName;
    if (!fName || (*fName == '\0')) 
        fName = GetSetupListFileName();
    FILE *fp = fopen(fName, "w+");
    if (fp) {
        fprintf(fp, "<?xml version=%c%s%c?>\n", doubleQuote, versionStr, doubleQuote);
        fprintf(fp, "<SetupList>\n");
        
        for (int i = 0; i < GetNumberOfTasksInSetupList(); i++) {
            UTL_UDSTaskSetup *setup = setupList[i].dref();
            setup->Save(fp);
        }
        fprintf(fp, "</SetupList>\n");
        fclose(fp);
        return true;
    }
    char buff[BUFSIZ];
    sprintf(buff, "Error !!! SaveSetupList(): Unable to open file %s", fName);
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
    return false;

}  



bool UTL_UDSGlobalTaskList::LoadSetupList(const char *fileName)
{
    if (fileName && *fileName != '\0')   {
        CleanupSetupList();
        SetSetupListFileName(fileName);
        BaseSharedString *fName = new(BASE_SHMINFO) BaseSharedString(fileName);
        EV_Command(LOAD_UDS_SETUPLIST, fName, 0, 0, 0, 0, TRUE);
        return true;
    }
    return false;
}  



 
