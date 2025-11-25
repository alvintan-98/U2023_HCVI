/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      PatternErrorHandler.cxx

   Created:
      8/5/93

   Purpose:
      Definition of the PatternErrorHandler object . 

   History:
      12/9/93     GLT   Created

 ***************************************************************************/


 
#include <memory.h>

#if (defined(STAND_ALONE) == FALSE)
#endif

#include <tr_error_handler.h>
#include <filestuff.h>

#ifndef PATTERNLV_HXX
#include <PatternLV.hxx>
#endif



// ------------------------------------------- PatternErrorHandler class ---------------------------------------

     /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
PatternErrorObject::PatternErrorObject(int save_errors, int num_errors)
  : BaseSharedObject(),
    SaveErrors(save_errors),
    MaxErrors(num_errors),
    ErrorCount(0),
    LimitCheckEnabled(TRUE),
    PathName(),
    FileName(),
    ObjectName(),
    ErrorType(BASE_SHARED_SHMINFO, -1, 1, 1), 
    ErrorLocation (BASE_SHARED_SHMINFO, -1, 1, 1),
    ErrorDataNum(BASE_SHARED_SHMINFO, -1, 1, 1),
    PinInfoType(BASE_SHARED_SHMINFO, -1, 1, 1),
    PinInfo(),
    ErrorData(),
    ErrorIndex(0)
{
	// initialize the data for the first error

    ErrorLocation[0] = -1;
    ErrorDataNum[0] = -1;
    PinInfoType[0] = -1;
    PinInfo.Rename(0, "", BASE_SHARED_SHMINFO);
    ErrorData.Rename(0, "", BASE_SHARED_SHMINFO);
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
PatternErrorObject::
~PatternErrorObject()

{
  PathName.free();
  FileName.free();
  ObjectName.free();
  NPinInfo.free();
  NErrorData.free();
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
void PatternErrorObject::
DisableLimitCheck()

{
    LimitCheckEnabled = FALSE;
}


    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
void PatternErrorObject::
Clear()

{
    if (ErrorCount <= 0) return;

    if (SaveErrors)
        {
        int num_errors = MaxErrors;
        if (ErrorCount < MaxErrors)
            num_errors = ErrorCount;
        for (int count = 0; count < num_errors; count++)
            {
            PinInfo.SqueezeName(0);
            ErrorData.SqueezeName(0);
            }
        }
    else
        {
        PinInfo.SqueezeName(0);
        ErrorData.SqueezeName(0);
        }

    ErrorType.Zap();
    ErrorLocation.Zap();
    ErrorDataNum.Zap();
    PinInfoType.Zap();
    ErrorCount = 0; 
    ErrorIndex = 0;
}

    /*##########################################################################*/
    /*                                                                            */    
     /*##########################################################################*/
void PatternErrorObject::
SetPathName(const char* path)

{
    PathName.strcpy(path, BASE_SHARED_SHMINFO);
}

    /*##########################################################################*/
    /*                                                                            */    
     /*##########################################################################*/
void PatternErrorObject::
SetFileName(const char* file)

{
    FileName.strcpy(file, BASE_SHARED_SHMINFO);
}

    /*##########################################################################*/
    /*                                                                            */    
     /*##########################################################################*/
void PatternErrorObject::
SetObjectName(const char* obj_name)

{
    ObjectName.strcpy(obj_name, BASE_SHARED_SHMINFO);
}

    /*##########################################################################*/
    /*                                                                            */    
     /*##########################################################################*/
void PatternErrorObject::
SetPatternType (EV_PatternType pattern_type)

{
    PatternType = pattern_type;
}

    /*##########################################################################*/
    /*                                                                            */    
     /*##########################################################################*/
void PatternErrorObject::
SetErrorType(int error_type)

{
    if ((ErrorCount >= MaxErrors) && LimitCheckEnabled) 
        {
        ErrorCount++;
        return;
        }

    if (SaveErrors)
        ErrorType[ErrorIndex] = error_type;
    else
        NErrorType = error_type;

    ErrorCount++;

    if (SaveErrors)
        {
	    // initialize the next location in the array of errors
        ErrorIndex++;
        ErrorLocation[ErrorIndex] = -1;
        ErrorDataNum[ErrorIndex] = -1;
        PinInfoType[ErrorIndex] = -1;
        PinInfo.Rename(ErrorIndex, "", BASE_SHARED_SHMINFO);
        ErrorData.Rename(ErrorIndex, "", BASE_SHARED_SHMINFO);
        }
}

    /*##########################################################################*/
    /*                                                                            */    
     /*##########################################################################*/
void PatternErrorObject::
SetPinInfo (ERROR_PinInfoType pin_info_type, const char* pin_info_name)

{
    if ((ErrorCount >= MaxErrors) && LimitCheckEnabled)  return;
    if (SaveErrors)
        {
        PinInfoType[ErrorIndex] = pin_info_type;
        PinInfo.Rename(ErrorIndex, pin_info_name, BASE_SHARED_SHMINFO);
        }
    else
        {
        NPinInfoType = pin_info_type;
        NPinInfo.strcpy(pin_info_name, BASE_SHARED_SHMINFO);
        }
}

    /*##########################################################################*/
    /*                                                                            */    
     /*##########################################################################*/
void PatternErrorObject::
SetErrorData (const char* error_data_string)

{
    if ((ErrorCount >= MaxErrors) && LimitCheckEnabled)  return;
    if (SaveErrors)
        ErrorData.Rename(ErrorIndex, error_data_string, BASE_SHARED_SHMINFO);
    else
        NErrorData.strcpy(error_data_string, BASE_SHARED_SHMINFO);
}
        
    /*##########################################################################*/
    /*                                                                            */    
     /*##########################################################################*/
void PatternErrorObject::
SetErrorLocation (int error_loc)

{
    if ((ErrorCount >= MaxErrors) && LimitCheckEnabled)  return;
    if (SaveErrors)
        ErrorLocation[ErrorIndex] = error_loc;
    else
        NErrorLocation = error_loc;
}

    /*##########################################################################*/
    /*                                                                            */    
     /*##########################################################################*/
void PatternErrorObject::
SetErrorDataNum (int display_index)

{
    if ((ErrorCount >= MaxErrors) && LimitCheckEnabled)  return;
    if (SaveErrors)
        ErrorDataNum[ErrorIndex] = display_index;
    else
        NErrorDataNum = display_index;
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
const char* PatternErrorObject::
GetPathName() const

{
    return PathName.dref();
}
        
    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
const char* PatternErrorObject::
GetFileName() const

{
    return FileName.dref();
}
        
    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
const char* PatternErrorObject::
GetObjName() const

{
    return ObjectName.dref();
}

EV_PatternType PatternErrorObject::
GetPatternType() const
    
{
    return PatternType;
}

#if !defined(STAND_ALONE)
    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
int PatternErrorObject::
GetNumErrors() const

{
    return ErrorCount;
}

#endif // !defined(STAND_ALONE)

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
int PatternErrorObject::
GetErrorType() const

{
    if (ErrorCount == -1 || ((ErrorCount > MaxErrors) && LimitCheckEnabled)) return -1;

    if (SaveErrors)
        return  GetErrorType(ErrorIndex);
    else
        return  GetErrorType(0);
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
int PatternErrorObject::
GetErrorType(int error_num) const

{
    if ((error_num >= MaxErrors) && LimitCheckEnabled)  return -1;
    if (!SaveErrors && error_num != 0) return -1;
    if (SaveErrors)
        return  ErrorType[error_num];
    else
        return NErrorType;
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
const char* PatternErrorObject::
GetPinInfo (ERROR_PinInfoType& pin_info_type) const

{
    pin_info_type = EVP_PinNameUnused;
    if (ErrorCount == -1 || ((ErrorCount > MaxErrors) && LimitCheckEnabled)) return NULL;

    char* pin_info = NULL;
    if (SaveErrors)
        return GetPinInfo(pin_info_type, ErrorIndex);
    else
        return GetPinInfo(pin_info_type, 0);
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
const char* PatternErrorObject::
GetPinInfo (ERROR_PinInfoType& pin_info_type, int error_num) const

{
    pin_info_type = EVP_PinNameUnused;
    if (ErrorCount == -1 || ((error_num >= MaxErrors) && LimitCheckEnabled)) return NULL;
    if (!SaveErrors && error_num != 0) return NULL;

    const char* pin_info = NULL;
    if (SaveErrors)
        {
        pin_info_type = (ERROR_PinInfoType) PinInfoType[error_num];
        pin_info = PinInfo.GetName(error_num);
        }
    else
        {
        pin_info_type = (ERROR_PinInfoType) NPinInfoType;
        pin_info = NPinInfo.dref();
        }
    return  pin_info;
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
const char* PatternErrorObject::
GetErrorData () const

{
    if (ErrorCount == -1 || ((ErrorCount > MaxErrors) && LimitCheckEnabled)) return NULL;

    if (SaveErrors)
        return GetErrorData(ErrorIndex);
    else
        return GetErrorData(0);
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
const char* PatternErrorObject::
GetErrorData (int error_num) const

{
    if (ErrorCount == -1 || ((error_num >= MaxErrors) && LimitCheckEnabled)) return NULL;
    if (!SaveErrors && error_num != 0) return NULL;

    if (SaveErrors)
        return ErrorData.GetName(error_num);
    else
        return NErrorData.dref();
}


    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
int PatternErrorObject::
GetErrorLocation (int error_num) const

{
    if (ErrorCount == -1 || ((error_num >= MaxErrors) && LimitCheckEnabled)) return -1;
    if (!SaveErrors && error_num != 0) return -1;

    if (SaveErrors)
        return  ErrorLocation[error_num];
    else
        return NErrorLocation;
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
int PatternErrorObject::
GetErrorDataNum () const

{
    if (ErrorCount == -1 || ((ErrorCount > MaxErrors) && LimitCheckEnabled)) return -1;

    if (SaveErrors)
        return  GetErrorDataNum(ErrorIndex);
    else
        return GetErrorDataNum(0);
}
        
    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
int PatternErrorObject::
GetErrorDataNum (int error_num) const

{
    if (ErrorCount == -1 || ((error_num >= MaxErrors) && LimitCheckEnabled)) return -1;
    if (!SaveErrors && error_num != 0) return -1;

    if (SaveErrors)
        return  ErrorDataNum[error_num];
    else
        return NErrorDataNum;
}
        
    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
char* PatternErrorObject::
CreatePointerString(int index)

{
    char* str = new char[index+2];
    memset(str, ' ', index+1);
    str[index +1] = 0;
    str[index] = '^';
    return str;
}

static char* FormatVectorString (const char *str, int index)
{
    int len = 0;
    if (str != NULL)
      len = strlen(str);
    if (str != NULL && len < 1024) {
	char *ret = new char[len + sizeof(" --> %c <-- ") +1];
	if (ret != NULL) {
	    if (index < len) {
		if (index > 1) {
		    strncpy (ret, str, index);
		    ret[index] = '\0';
		}
		else
		    ret[0] = '\0';
	 	char buff[32];
	  	sprintf (buff, " --> %c <-- ", str[index]);
		strcat (ret, buff);
		strcat (ret, &str[index + 1]);
	    }
	    else
		strcpy (ret, str);
	    return ret;
	}
    }

    return NULL;
}
    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
void PatternErrorObject::
RemovePointerString(char* str)

{
    if (str) delete[] str;
}

    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
int PatternErrorObject::
CreateErrorMsg (int error_num, int for_tool, int line_number)

{
    char* pointer_str = NULL;
    ERROR_PinInfoType pin_info_type;
    int result = TRUE;

    const char* path = EV_NS(GetPathName());          // get path
    int path_len = strlen(path);
    char* pathnameBuffer  = new char [path_len+1];
    strcpy(pathnameBuffer, path);                   // copy path into modifiable buffer
    clean_path(pathnameBuffer);                     // process path buffer
    std::string pathnameStr = EV_NS(pathnameBuffer);// copy modified buffer into a string (that we don't have to worry about freeing)
    delete [] pathnameBuffer;                       // delete the buffer
    const char *pathname = pathnameStr.c_str();     // get cstr pointer to string that we can use to call legacy functions


    switch (GetErrorType(error_num)) {
        case EVP_Error_ReadFileRights:
            result = tr_error_handler ( ERR_SEVERE, PATTERN_LV, ERR_TR, "PATLV_READ_FILE_ACCESS", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
            break;
        case EVP_Error_WriteFileRights:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_WRITE_FILE_ACCESS", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
            break;
        case EVP_Error_FileLockExists:
            result = tr_error_handler ( ERR_SEVERE, PATTERN_LV, ERR_TR, "PATLV_LOCK_FILE_EXISTS", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
            break;
        case EVP_Error_FileDoesNotExist:
            result = tr_error_handler ( ERR_SEVERE, PATTERN_LV, ERR_TR, "PATLV_FILE_DOES_NOT_EXIST", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
            break;
        case EVP_Error_InvalidPath:
            result = tr_error_handler ( ERR_SEVERE, PATTERN_LV, ERR_TR, "PATLV_INNVALID_PATH", 0, __FILE__, __LINE__,
					EV_NS(GetFileName()), EV_NS(pathname));
            break;

        case EVP_Error_FileError:
            result = tr_error_handler ( ERR_SEVERE, PATTERN_LV, ERR_TR, "PATLV_FILE_ERROR", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
            break;

        case EVP_Error_InvalidLoadVariation:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INNVALID_LV", 0, __FILE__, __LINE__,
					EV_NS(GetObjName()));
            break;

        case EVP_Error_PatternNeedsRecompile:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NEEDS_RECOMPILE", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
	    break;

        case EVP_Error_PatternInvalidMicros:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_RECOMPILE_INVALID_MICRO", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
	    break;

        case EVP_Error_InvalidMTDRptInstruction: 

	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_MTD_MICRO", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()), GetErrorDataNum(error_num), EV_NS(GetErrorData(error_num)));

	    break;
        case EVP_Error_CorruptEpfFile:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_CORRUPT_EPF_FILE", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
	    break;


        case EVP_Error_CorruptEpfFileKill:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_CORRUPT_EPF_FILE_KILL", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
	    break;

        case EVP_Error_InvalidTrigEpfFile:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_TRIG_EPF_FILE", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()));
	    break;

        case EVP_Error_MicroInstInternalMicroTable:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_MICRO_INT_MT", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_MICRO_INT_MTB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_MicroInstInternalRefTable:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_MICRO_INT_RT", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_MICRO_INT_RTB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_SetVectorDataNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"SetVectorData");
            break;

        case EVP_Error_EndVectorDataNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"EndVectorData");
            break;

        case EVP_Error_SetSignalHeadersNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"SetSignalHeaders");
            break;
	    
        case EVP_Error_ChangeSignalHeaderNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"ChangeSignalHeaders");
            break;

        case EVP_Error_ShiftPinDataNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"ShiftPinData");
            break;

        case EVP_Error_InvalidTriggerInst:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_TRIG_INST", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()), GetErrorLocation(error_num), EV_NS(GetErrorData(error_num)));
	    break;

        case EVP_Error_SetVectorDataIntWFTable:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_INT_WF", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_INT_WFB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_SetVectorDataSH_NameInvalid:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SH_NAME", 0, __FILE__, 
					    __LINE__, EV_NS(GetErrorData(error_num)));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SH_NAMEB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
            break;


        case EVP_Error_SetVectorDataSH_UseqNameInvalid:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SH_USEQ_NAME", 0, __FILE__, 
					    __LINE__, EV_NS(GetErrorData(error_num)));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SH_USEQ_NAMEB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_SetVectorDataSH_IDInvalid:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SH_ID", 0, __FILE__, __LINE__);
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SH_IDB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_ParseErrorIntEndOfVector:
            if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_EOV", 0, __FILE__, __LINE__);
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_EOVB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
            break;


        case EVP_Error_ParseNotEnoughData:
            if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_MISSING_DATA", 0, __FILE__, __LINE__,
					    EV_NS(GetPinInfo(pin_info_type, error_num)));
            else {
		pointer_str = FormatVectorString (GetErrorData (error_num), GetErrorDataNum(error_num));
		if (pointer_str != NULL)
		  {

		  result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_MISSING_DATAB", 0, __FILE__, 
					      __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
					      EV_NS(GetPinInfo(pin_info_type,error_num)), EV_NS(pointer_str));
		  RemovePointerString(pointer_str);
		  }
		else
		  result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_MISSING_DATAC", 0, __FILE__, 
					      __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
					      EV_NS(GetPinInfo(pin_info_type,error_num)));
	    }
            break;

        case EVP_Error_ParseExtraData:
            if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_EXTRA_DATA", 0, __FILE__, __LINE__);
            else {
		pointer_str = FormatVectorString (GetErrorData (error_num), GetErrorDataNum(error_num));
		if (pointer_str != NULL)
		  {
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_EXTRA_DATAB", 0, __FILE__, 
						__LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(pointer_str));
		    RemovePointerString(pointer_str);
		  }
		else
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_EXTRA_DATAC", 0, __FILE__, 
						__LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number);
		  
	    }
            break;
	    
        case EVP_Error_ParseInValidScan:
	    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_INVALID_SCAN", 0, __FILE__,
					    __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number);
	    break;

        case EVP_Error_ParseInValidGenericScan:
	    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_INVALID_FILL_SCAN", 0, __FILE__,
					    __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
	    break;

        case EVP_Error_ParseBusSigNum:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_SIZE", 0, __FILE__, 
					    __LINE__, EV_NS(GetPinInfo(pin_info_type, error_num)));
            else {
		pointer_str = FormatVectorString (GetErrorData (error_num), GetErrorDataNum(error_num));
		if (pointer_str != NULL)
		  {
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_SIZEB", 0, __FILE__, 
						__LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
						EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(pointer_str));
		    RemovePointerString(pointer_str);
		  }
		else
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_SIZEC", 0, __FILE__, 
						__LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
						EV_NS(GetPinInfo(pin_info_type, error_num)));
		  
	    }
            break;


    case EVP_Error_ParseBusInvalidDataRatioRadix:

            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_INVALID_DATA_RATIO", 0, __FILE__, 
					    __LINE__, EV_NS(GetPinInfo(pin_info_type,error_num)));
            else {
		  result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_INVALID_DATA_RATIOB", 0, __FILE__, 
					      __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
					      EV_NS(GetPinInfo(pin_info_type, error_num)));
	    }
            break;


        case EVP_Error_ParseBusDataRatioCellSize:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_DATA_RATIO_SIZEV", 0, __FILE__, 
					    __LINE__, EV_NS(GetPinInfo(pin_info_type,error_num)));
            else {
		pointer_str = FormatVectorString (GetErrorData (error_num), GetErrorDataNum(error_num));
		if (pointer_str != NULL)
		  {
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_DATA_RATIO_SIZEB", 0, __FILE__, 
						__LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
						EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(pointer_str));
		    RemovePointerString(pointer_str);
		  }
		else
		  result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_DATA_RATIO_SIZEC", 0, __FILE__, 
					      __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
					      EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(pointer_str));
		  
	    }
            break;

 

        case EVP_Error_ParseBusSigNumEOV:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_SIZE_EOV", 0, __FILE__, 
					    __LINE__, EV_NS(GetPinInfo(pin_info_type,error_num)));
            else {
		pointer_str = FormatVectorString (GetErrorData (error_num), GetErrorDataNum(error_num));
		if (pointer_str != NULL)
		  {
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_SIZE_EOVB", 0, __FILE__, 
						__LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
						EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(pointer_str));
		    RemovePointerString(pointer_str);
		  }
		else
		  result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_SIZE_EOVC", 0, __FILE__, 
					      __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
					      EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(pointer_str));
		  
	    }
            break;

        case EVP_Error_ParseScanSize:
            if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SCANCHAIN_SIZE", 0, __FILE__, __LINE__);
            else
	      {
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SCANCHAIN_SIZEB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetPinInfo(pin_info_type,error_num)));
		result = 0;                    // do not contiue processing
	      }
            break;

        case EVP_Error_ParseScanChainToSmall:
            if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SCAN_CHAIN_TO_SMALL", 0, __FILE__, __LINE__,
                                            EV_NS(GetPinInfo(pin_info_type,error_num)));
            else
	      {
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SCAN_CHAIN_TO_SMALLB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetPinInfo(pin_info_type,error_num)));
		result = 0;                    // do not contiue processing
	      }
            break;

        case EVP_Warning_ParseScanSize:
            if (for_tool)
		result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SCANCHIAN_SIZE_WARNING", 0, __FILE__, __LINE__,
					    EV_NS(GetPinInfo(pin_info_type,error_num)));
            else
	      {
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_SCANCHAIN_SIZEB_WARNING", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetPinInfo(pin_info_type,error_num)));
	      }
            break;
            
        case EVP_Error_ParseBusData:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_DATA", 0, __FILE__, 
					    __LINE__, EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(GetErrorData(error_num)),
					    GetErrorDataNum(error_num));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_BUS_DATAB", 0, __FILE__, 
					    __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number,
					    EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(GetErrorData(error_num)),
					    GetErrorDataNum(error_num));
            break;

        case EVP_Error_DefaultVecDriveOnly:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SETVEC_DEFAULT_DR_ONLY", 0, __FILE__, 
					    __LINE__, EV_NS(GetPinInfo(pin_info_type, error_num)), (char)GetErrorDataNum(error_num),
					    EV_NS(GetErrorData(error_num)));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SETVEC_DEFAULT_DR_ONLYB", 0, __FILE__, 
					    __LINE__, EV_NS(pathname), EV_NS(GetFileName()),
					    EV_NS(GetPinInfo(pin_info_type, error_num)), (char)GetErrorDataNum(error_num), 
					    EV_NS(GetErrorData(error_num)));
            break;



        case EVP_Error_IncomaptibleBusAlias:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INCOMPATIBLE_BUS_DATA", 0, __FILE__, 
					    __LINE__, EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(GetErrorData(error_num)),
					    GetErrorDataNum(error_num));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INCOMPATIBLE_BUS_DATAB", 0, __FILE__, 
					    __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number,
					    EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(GetErrorData(error_num)),
					    GetErrorDataNum(error_num));
            break;

	case EVP_Error_ParseNoWFCell:
	  {
	    char alias_char = GetErrorLocation(error_num); /* used for alias char */
	    if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WFCELL", 0, __FILE__,
					    __LINE__, alias_char, EV_NS(GetPinInfo (pin_info_type, error_num)));
	    else {
		pointer_str = FormatVectorString (GetErrorData (error_num), GetErrorDataNum(error_num));
		if (pointer_str != NULL)
		  {
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_NO_WFCELLB", 0, __FILE__,
						__LINE__, EV_NS(GetPathName ()), EV_NS(GetFileName ()), line_number, alias_char,
						EV_NS(GetPinInfo (pin_info_type, error_num)), EV_NS(pointer_str));
		    RemovePointerString(pointer_str);
		  }
		else
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_NO_WFCELLC", 0, __FILE__,
						__LINE__, EV_NS(GetPathName ()), EV_NS(GetFileName ()), line_number, alias_char,
						EV_NS(GetPinInfo (pin_info_type, error_num)));
		  
	    }
	  }
	  break;

	case EVP_Error_ParseBadWFCell:
	    if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_BAD_WFCELL", 0, __FILE__,
					    __LINE__, EV_NS(GetPinInfo (pin_info_type, error_num)));
	    else {
		pointer_str = FormatVectorString (GetErrorData (error_num), GetErrorDataNum(error_num));
		if (pointer_str != NULL)
		  {
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_BAD_WFCELLB", 0, __FILE__,
						__LINE__, EV_NS(GetPathName ()), EV_NS(GetFileName ()), line_number,
						EV_NS(GetPinInfo (pin_info_type, error_num)), EV_NS(pointer_str));
		    RemovePointerString(pointer_str);
		  }
		else
		  result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_BAD_WFCELLC", 0, __FILE__,
					      __LINE__, EV_NS(GetPathName ()), EV_NS(GetFileName ()), line_number,
					      EV_NS(GetPinInfo (pin_info_type, error_num)));
		  
	    }
	    break;

	case EVP_Error_InvalidAlias:
            {
	      int delete_string = TRUE;
	      char alias_char = GetErrorLocation(error_num); /* used for alias char */
	      if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_ALIAS", 0, __FILE__,
					    __LINE__, alias_char,
					    EV_NS(GetPinInfo (pin_info_type, error_num)));
	      else {
		int vec_index = GetErrorDataNum(error_num);
		if (vec_index != -1)
		  pointer_str = FormatVectorString (GetErrorData (error_num), vec_index);
		else
		  {
		    // if vector index is 0, just display the error message with the lines where
		    // the error occurrs.
		    pointer_str = (NC_CHAR)GetErrorData (error_num);
		    delete_string = FALSE;
		  }
		
		if (pointer_str != NULL)
		  {
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INVALID_ALIASB", 0, __FILE__,
						__LINE__, EV_NS(pathname), EV_NS(GetFileName ()), alias_char,
						EV_NS(GetPinInfo (pin_info_type, error_num)), EV_NS(pointer_str));
		    if (delete_string)
		      RemovePointerString(pointer_str);
		  }
		else
		  result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INVALID_ALIASC", 0, __FILE__,
					      __LINE__, EV_NS(pathname), EV_NS(GetFileName ()), alias_char,
					      EV_NS(GetPinInfo (pin_info_type, error_num)));
		  
	      }
	    }
	    break;


	case EVP_Error_InvalidScanAlias:
            {
	      int delete_string = TRUE;
	      char alias_char = GetErrorLocation(error_num); /* used for alias char */
	      if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_SCAN_ALIAS", 0, __FILE__,
					    __LINE__, alias_char,
					    EV_NS(GetPinInfo (pin_info_type, error_num)));
	      else {
		int vec_index = GetErrorDataNum(error_num);
		if (vec_index != -1)
		  pointer_str = FormatVectorString (GetErrorData (error_num), vec_index);
		else
		  {
		    // if vector index is 0, just display the error message with the lines where
		    // the error occurrs.
		    pointer_str = (NC_CHAR)GetErrorData (error_num);
		    delete_string = FALSE;
		  }
		
		if (pointer_str != NULL)
		  {
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INVALID_SCAN_ALIASB", 0, __FILE__,
						__LINE__, EV_NS(GetPathName ()), EV_NS(GetFileName ()), alias_char,
						EV_NS(GetPinInfo (pin_info_type, error_num)), EV_NS(pointer_str));
		    if (delete_string)
		      RemovePointerString(pointer_str);
		  }
		else
		  result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INVALID_SCAN_ALIASC", 0, __FILE__,
					      __LINE__, EV_NS(GetPathName ()), EV_NS(GetFileName ()), alias_char,
					      EV_NS(GetPinInfo (pin_info_type, error_num)));
		  
	      }
	    }
	    break;


        case EVP_Error_InvalidMsdiKapAlias:
        case EVP_Error_InvalidMsdiKapPair:
            {

	      const char* error_id1 = "PATLV_INVALID_DMSD_ALIAS";
	      const char* error_id2 = "PATLV_INVALID_MSDI_KAP_ALIAS";
	      const char* error_id3 = "PATLV_INVALID_MSDI_KAP_ALIAS_PAIR";
	      int typeloc = -1;
	      char error_id[80];
	      memset(error_id, 0, 80);
	      switch (GetErrorType(error_num)) {
	      case EVP_Error_InvalidMsdiKapAlias:
		  strcpy(error_id, error_id2);
		  typeloc = strlen(error_id2);
		  break;

	      case EVP_Error_InvalidMsdiKapPair:
		  strcpy(error_id, error_id3);
		  typeloc = strlen(error_id3);
		  break;
	      }

	      if (for_tool == FALSE)
		error_id[typeloc] = 'B';

	      int delete_string = TRUE;
	      char alias_char = GetErrorLocation(error_num); /* used for alias char */
	      if (for_tool)
		result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, error_id, 0, __FILE__,
					    __LINE__, alias_char,  EV_NS(GetPinInfo (pin_info_type, error_num)));
	      else {
		int vec_index = GetErrorDataNum(error_num);
		if (vec_index != -1)
		  pointer_str = FormatVectorString (GetErrorData (error_num), vec_index);
		else
		  {
		    // if vector index is 0, just display the error message with the lines where
		    // the error occurrs.
		    pointer_str = (NC_CHAR)GetErrorData (error_num);
		    delete_string = FALSE;
		  }
		
		if (pointer_str != NULL)
		  {
		    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, error_id, 0, __FILE__,
						__LINE__, EV_NS(pathname), EV_NS(GetFileName ()), alias_char,
						EV_NS(GetPinInfo (pin_info_type, error_num)), EV_NS(pointer_str));
		    if (delete_string)
		      RemovePointerString(pointer_str);
		  }
		else
		  {
		     error_id[typeloc] = 'C';
		     result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, error_id, 0, __FILE__,
						 __LINE__, EV_NS(pathname), EV_NS(GetFileName ()), alias_char,
						 EV_NS(GetPinInfo (pin_info_type, error_num)));
		  }
		  
	      }
	    }
	    break;

        case EVP_Error_ParseFixedFormat2Size:
        case EVP_Error_ParseFixedFormat3Size:
        case EVP_Error_ParseFixedFormat2SizeEOV:
        case EVP_Error_ParseFixedFormat3SizeEOV:
            {
            char err_type_str[64];
            int format_size = 0;
            switch (GetErrorType(error_num)) {
                case EVP_Error_ParseFixedFormat2Size:
                    if (for_tool)
                        strcpy (err_type_str, "PATLV_SETVEC_SIG_SIZE");
                    else
                        strcpy (err_type_str, "PATLV_SETVEC_SIG_SIZEB");
                    format_size = 2;
                    break;
                case EVP_Error_ParseFixedFormat3Size:
                    if (for_tool)
                        strcpy (err_type_str, "PATLV_SETVEC_SIG_SIZE");
                    else
                        strcpy (err_type_str, "PATLV_SETVEC_SIG_SIZEB");
                    format_size = 3;
                    break;
                case EVP_Error_ParseFixedFormat2SizeEOV:
                    if (for_tool)
                        strcpy (err_type_str, "PATLV_SETVEC_SIG_SIZE_EOV");
                    else
                        strcpy (err_type_str, "PATLV_SETVEC_SIG_SIZE_EOVB");
                    format_size = 2;
                    break;
                case EVP_Error_ParseFixedFormat3SizeEOV:
                    if (for_tool)
                        strcpy (err_type_str, "PATLV_SETVEC_SIG_SIZE_EOV");
                    else
                        strcpy (err_type_str, "PATLV_SETVEC_SIG_SIZE_EOVB");
                    format_size = 3;
                    break;
	    }
            pointer_str = CreatePointerString(GetErrorDataNum(error_num));
            if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, err_type_str, 0, __FILE__, __LINE__,
					    EV_NS(GetPinInfo(pin_info_type,error_num)), format_size);  
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, err_type_str, 0, __FILE__, 
					    __LINE__, EV_NS(pathname), EV_NS(GetFileName()), line_number, 
					    EV_NS(GetPinInfo(pin_info_type, error_num)), format_size,  
					    EV_NS(GetErrorData(error_num)), EV_NS(pointer_str));
            RemovePointerString(pointer_str);
            }
            break;


        case EVP_Error_InvalidMicroInst:
            {
            char err_type_str[64];
            if (for_tool)
                {
                switch (PatternType.GetPatternContent()) {
		    case UTL_KAP_PAT:
                        strcpy (err_type_str, "PATLV_KAP_MICROT");
                        break;
                    default:
                        strcpy (err_type_str, "PATLV_GENERIC_MICROT");
                        break;
		}

                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, err_type_str, 0, __FILE__, __LINE__,
					    GetErrorData(error_num));
                }
            else
                {
                switch (PatternType.GetPatternContent()) {
                    case UTL_KAP_PAT:
                        strcpy (err_type_str, "PATLV_KAP_MICROB");
                        break;
                    default:
                        strcpy (err_type_str, "PATLV_GENERIC_MICROB");
                        break;
		}

                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, err_type_str, 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, GetErrorData(error_num));
                }
            }
            break;

    case EVP_Error_InvalidMicroInstLastVec:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_MICRO_LAST_VECT", 0, __FILE__, __LINE__,
					    GetErrorData(error_num));
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_MICRO_LAST_VECB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), GetErrorDataNum(error_num), GetErrorData(error_num));
            break;


    case EVP_Error_InvalidStartMicro:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_START_MICROT", 0, __FILE__, __LINE__,
					    GetErrorData(error_num));
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_START_MICROB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, GetErrorData(error_num));
            break;


    case EVP_Error_InvalidBeginMicro:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_BEGIN_MICROT", 0, __FILE__, __LINE__,
					    GetErrorData(error_num));
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_BEGIN_MICROB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, GetErrorData(error_num));
            break;


    case EVP_Error_InvalidParameter:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_PARAMETERT", 0, __FILE__, __LINE__,
					    GetErrorData(error_num), GetErrorDataNum(error_num));
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_PARAMETERB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, GetErrorData(error_num), 
		                            GetErrorDataNum(error_num));
            break;


    case EVP_Error_InvalidNumParameters:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_NUM_PARAMETERST", 0, __FILE__, __LINE__,
					    GetErrorData(error_num)); 
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_NUM_PARAMETERSB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), GetErrorDataNum(error_num), GetErrorData(error_num));
            break;


    case EVP_Error_MicroOnLastVecOfSubr:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_LAST_VEC_SUBR_MICROT", 0, __FILE__, __LINE__,
					    GetErrorData(error_num)); 
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_LAST_VEC_SUBR_MICROB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, GetErrorData(error_num));
            break;

    case EVP_Error_TooManySubrParametersDef:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_TOO_MANY_SUBR_PARAMS_DEFT", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num)); 
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_TOO_MANY_SUBR_PARAMS_DEFB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number,  EV_NS(GetErrorData(error_num)), 
					    GetErrorDataNum(error_num)); 
            break;

    case EVP_Error_TooManySubrParametersRef:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_TOO_MANY_SUBR_PARAMS_REFT", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num)); 
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_TOO_MANY_SUBR_PARAMS_REFB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number,  EV_NS(GetErrorData(error_num)), 
					    GetErrorDataNum(error_num)); 
            break;

    case EVP_Error_UnSupportedSubroutine:
            if (for_tool)
	        result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_UNSUPPORTED_SUBRT", 0, __FILE__, __LINE__);
            else 
	        result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_UNSUPPORTED_SUBRB", 0, __FILE__, __LINE__,
                                            EV_NS(pathname), EV_NS(GetFileName()), GetErrorDataNum(error_num));
            break;


    case EVP_Error_InvalidNumParametersInc:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_NUM_PARAMETERS_INCT", 0, __FILE__, __LINE__,
					    GetErrorData(error_num));
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_NUM_PARAMETERS_INCB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, GetErrorData(error_num));
            break;


    case EVP_Error_InvalidEndMicro:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_END_MICROT", 0, __FILE__, __LINE__,
					    GetErrorData(error_num));
            else
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_END_MICROB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, GetErrorData(error_num));
            break;



        case EVP_Error_DuplicateLabel:
            if (for_tool)
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_DUP_LABELT", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_DUP_LABELB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)), 
					    GetErrorDataNum(error_num));
            break;

        case EVP_Error_CreateNoWS:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, 
                                        __LINE__, "CreateVector");
            break;

        case EVP_Error_CreateWSError:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_CREATE_WS_ERROR", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_InsertNoWS:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, 
                                        __LINE__, "InsertVector");
            break;

        case EVP_Error_InsertWSError:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INSERT_WS_ERROR", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_DeleteWSError:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_DELETE_WS_ERROR", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_DeleteInvalidVector:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_DELETE_INVALID_VECTOR", 0, 
                                        __FILE__, __LINE__, GetErrorLocation(error_num));
            break;

        case EVP_Error_DeleteNoWS:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, 
                                        __LINE__, "DeleteVector");
            break;

        case EVP_Error_RemoveHeader:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_REMOVE_HEADER", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_InternalInvalidGwid:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INTERNAL_INVALID_GWID", 0, __FILE__,
					__LINE__, GetErrorDataNum(error_num));
            break;


        case EVP_Error_InvalidBackgroundGwid:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_BACK_BAD_GWID", 0, __FILE__,
					__LINE__, GetErrorData(error_num), EV_NS(GetObjName()));
            break;

        case EVP_Error_InvalidBackgroundPSelId:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_BACK_BAD_PSELID", 0, __FILE__,
					__LINE__, GetErrorData(error_num), EV_NS(GetObjName()));
            break;

        case EVP_Error_GwidFileRead:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INTERNAL_GWID_READ", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)));
	    break;

        case EVP_Error_InvalidDirectionId:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INTERNAL_DIRECTION_ID_READ", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)));
	    break;

        case EVP_Error_InternalWSGetLevels:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INTERNAL_WS_GET_LEVELS", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_InternalWSGetLevels_1:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INTERNAL_WS_GET_LEVELS_1", 0, 
                                        __FILE__, __LINE__);
            break;

        case EVP_Error_InternalWSGetLevels_2:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INTERNAL_WS_GET_LEVELS_2", 0, 
                                        __FILE__, __LINE__);
            break;

        case EVP_Error_InternalWSAddBlock:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INTERNAL_WS_ADD_BLOCK", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_InternalLabelCount:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INTERNAL_LABEL_COUNT", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_InternalSetComment:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INTERNAL_SET_COMMENT", 0, __FILE__, 
                                        __LINE__);
            break;
	    
        case EVP_Error_AddLabelNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"AddLabel");
            break;
	    
        case EVP_Error_AddLabelInKAP:
	    if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_LABELS_IN_KAP", 0, __FILE__, __LINE__,
					    "AddLabel", EV_NS(GetErrorData(error_num)), GetErrorLocation(error_num));
	    else
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_LABELS_IN_KAPB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), "AddLabel", EV_NS(GetErrorData(error_num)), GetErrorLocation(error_num));
            break;

        case EVP_Error_MinimumDPMLimits:
           if (for_tool)
	      {
		ERROR_PinInfoType minsize;
		const char* st = GetPinInfo(minsize, error_num);
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_DPM_PATTERN_LIMIT", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num),  EV_NS(GetErrorData(error_num)), minsize);
	      }
	   else
	     {
	       ERROR_PinInfoType minsize;
	       const char* st = GetPinInfo(minsize);
	       result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_DPM_PATTERN_LIMITB", 0, __FILE__, __LINE__,
					   EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num), 
					   EV_NS(GetErrorData(error_num)), minsize);
	     }
	   break;
	    
	case EVP_Error_ExceeededKapWftids:
	    if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_KAP_WFTIDS", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num), EV_NS(GetErrorData(error_num)));
	    else
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_KAP_WFTIDSB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num), EV_NS(GetErrorData(error_num)));
	    break;

	case EVP_Error_ExceeededKapVectors:
	{
	    ERROR_PinInfoType maxsize;
	    const char* st = GetPinInfo(maxsize, error_num);
	    if (for_tool)
		{
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_KAP_VECTORS", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num), maxsize, EV_NS(GetErrorData(error_num)));
		}
	    else
		{
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_KAP_VECTORSB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num), maxsize, EV_NS(GetErrorData(error_num)));
		}
	}
	    break;


	case EVP_Error_IncompleteVectorGroup:
	    if (GetErrorDataNum(error_num) == 1)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INCOMPLETE_VECTOR_GROUP_1V", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)));
	    else
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INCOMPLETE_VECTOR_GROUP", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num));
	    break;

	case EVP_Error_IncompleteTranslation:
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INCOMPLETE_TRANSLATION", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetObjName()), EV_NS(GetErrorData(error_num)));
	    break;		
	    
        case EVP_Error_ExceeededCpmVectors:
	  if (for_tool)
	    {
	      ERROR_PinInfoType maxsize;
	      const char* st = GetPinInfo(maxsize, error_num);
	      result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_CPM_VECTORS", 0, __FILE__, __LINE__,
					  EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num), maxsize, 
					  EV_NS(GetErrorData(error_num)));
	    }
	  else
	    {
	      ERROR_PinInfoType maxsize;
	      const char* st = GetPinInfo(maxsize);
	      result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_CPM_VECTORSB", 0, __FILE__, __LINE__,
					  EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num), 
					  maxsize, EV_NS(GetErrorData(error_num)));
	    }
	  break;
	  
	case EVP_Error_ExceeededKapGCellIds:
	    if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_KAP_GCELLIDS", 0, __FILE__, __LINE__,
					    EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num), EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(GetErrorData(error_num)));
	    else
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_KAP_GCELLIDSB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num), EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(GetErrorData(error_num)));
	    break;
	    
        case EVP_Error_ExceeededKapAliases:
	    result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_KAP_ALIASES", 0, __FILE__, __LINE__,
					EV_NS(GetErrorData(error_num)), EV_NS(GetObjName()), GetErrorDataNum(error_num), EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(GetErrorData(error_num)));
	    break;
	    
	case EVP_Error_ExceeededScanGCellIds:
	    if (for_tool)
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_SCAN_GCELLIDS", 0, __FILE__, __LINE__,
					    GetErrorDataNum(error_num), EV_NS(GetErrorData(error_num)),EV_NS(GetPinInfo(pin_info_type, error_num)));
	    else
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCESSIVE_SCAN_GCELLIDSB", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), GetErrorDataNum(error_num),EV_NS(GetErrorData(error_num)), EV_NS(GetPinInfo(pin_info_type, error_num)));
	    break;

        case EVP_Error_INIT_MicroInst:
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_INIT_MICROINST", 0, __FILE__, __LINE__,
				       EV_NS(pathname), EV_NS(GetFileName()), GetErrorLocation(error_num));
	    break;
	    
        case EVP_Error_RemoveLabelNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"RemoveLabel");
            break;

        case EVP_Error_SetMicroInstNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"SetMicroInst");
            break;
	    
        case EVP_Error_SetCommentNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"SetComment");
            break;

        case EVP_Error_RemoveCommentNoWS:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_NO_WS", 0, __FILE__, __LINE__,
					"RemoveComment");
            break;

        case EVP_Error_RemoveLabelInvalid:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_REMOVE_LABEL_INVALID", 0, __FILE__, 
					__LINE__, EV_NS(GetErrorData(error_num))); 
            break;

        case EVP_Error_RemoveLabelGet:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_REMOVE_LABEL_GET", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_RemoveComment:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_REMOVE_COMMENT", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_SetCommentOccur:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SET_COMMENT_OCCUR", 0, __FILE__, 
                                        __LINE__);
            break;


        case EVP_Error_ChangeHeaderInvalid:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_CHANGE_HEADER_INVALID", 0, __FILE__, 
                                        __LINE__);
            break;

        case EVP_Error_ChangeHeaderBadHeaderName:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_CHANGE_HEADER_BAD_NAME", 0, __FILE__,
					__LINE__, EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_SaveAccessLV:
            result = tr_error_handler ( ERR_YES_NO, PATTERN_LV, ERR_TR, "PATLV_SAVE_ACCESS_LV", 0, __FILE__,
					__LINE__, EV_NS(GetObjName()),EV_NS(GetErrorData(error_num)));
            if (result == 2)
                result = 0;                    // warning level set to prevent the message, do not save the changes
            break;

        case EVP_Error_SaveAccessTransLV:
            result = tr_error_handler ( ERR_YES_NO, PATTERN_LV, ERR_TR, "PATLV_TRANS_ACCESS_LV", 0, __FILE__,
					__LINE__, EV_NS(GetObjName()),EV_NS(GetErrorData(error_num)));
            if (result == 2)
                result = 0;                    // warning level set to prevent the message, do not save the changes
            break;

        case EVP_Error_SaveFileInvalid:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_SAVE_FILE_INVALID", 0, __FILE__,
					__LINE__, EV_NS(GetObjName()), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_TransFileInvalid:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_TRANS_FILE_INVALID", 0, __FILE__,
					__LINE__, EV_NS(GetObjName()), EV_NS(GetFileName()), EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_SaveLV:
            result = tr_error_handler ( ERR_YES_NO, PATTERN_LV, ERR_TR, "PATLV_SAVE_LV", 0, __FILE__,
					__LINE__, EV_NS(GetObjName()), EV_NS(GetFileName()));
            if (result == 2)
                result = 0;                    // warning level set to prevent the message, do not save the changes
            break;
        case EVP_Error_WriteProtect:
            result = tr_error_handler ( ERR_SEVERE, PATTERN_LV, ERR_TR, "PATLV_WRITE_PROTECT", 0, __FILE__,
                                        __LINE__, EV_NS(GetFileName()), EV_NS(GetFileName()));
            break;
        case EVP_Error_RemoveReadOnly:
            result = tr_error_handler ( ERR_SEVERE, PATTERN_LV, ERR_TR, "PATLV_REMOVE_READ_ONLY", 0, __FILE__,
                                        __LINE__, EV_NS(GetFileName()));
            break;
        case EVP_Error_UpdateReadOnly:
            result = tr_error_handler ( ERR_SEVERE, PATTERN_LV, ERR_TR, "PATLV_UPDATE_READ_ONLY", 0, __FILE__,
                                        __LINE__, EV_NS(GetFileName()));
            break;

        case EVP_Error_DefaultVectorSHWFT:
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_DEFAULT_VEC_SHWFT", 0, __FILE__, __LINE__,
                                            EV_NS(pathname), EV_NS(GetFileName()), line_number);
            break;


        case EVP_Error_VectorNoSignalHeader:
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_VECTOR_NO_SH", 0, __FILE__, __LINE__,
                                            EV_NS(pathname), EV_NS(GetFileName()), line_number);
            break;

        case EVP_Error_VectorInvalidSignalHeaderScan:
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_VECTOR_INVALID_SH_SCAN", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number);
            break;

        case EVP_Error_IncompatibleScanHeader:
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INCOMPATIBLE_SCAN_SH", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), line_number,EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_VectorNoWFTRef:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_VECTOR_NO_WFT", 0, __FILE__, __LINE__,
                                        EV_NS(pathname), EV_NS(GetFileName()), line_number);  // only two strings
            break;
                
        case EVP_AliasMapEntryMissing:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_ALIAS_MAP_MISSING", 0, __FILE__, __LINE__,
                                        GetObjName(), GetErrorData(error_num), pathname, pathname);
            break;

        case EVP_AliasMapEntryMismatch:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_ALIAS_MAP_MISMATCH", 0, __FILE__, __LINE__,
                                        GetObjName(), GetErrorData(error_num), pathname, pathname);
            break;

        case EVP_AliasMapError:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, __FILE__,
					__LINE__, EV_NS(GetErrorData(error_num)));
            if (result == 2)
                result = 0;                    // warning level set to prevent the message, do not save the changes
            break;

    
	    // Note: the pathname data member is being used to store the pattern group object
	    // name, since the path name is not required for this error message.
        case EVP_Error_SignalHeaderInvalid:
	    result = tr_error_handler ( ERR_FATAL, PATTERN_LV, ERR_TR, "PATLV_SH_INVALID", 0, __FILE__, __LINE__,
					EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)),EV_NS(GetPinInfo(pin_info_type ,error_num)) );
            break;
	    

        case EVP_Error_LabelNotFirstVecOfGroup:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INVALID_LABEL_VECTORGROUP_LOC", 0, __FILE__, __LINE__,
                                        EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num));
            break;

        case EVP_Error_MicroInstNotFirstVecOfGroup:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_INVALID_MIRCOINST_VECTORGROUP_LOC", 0, __FILE__, __LINE__,
                                        EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)), GetErrorDataNum(error_num));
            break;

        case EVP_Error_InvalidHfmInstr:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_HFM_INSTR", 0, __FILE__, __LINE__,
                                        EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)),
					EV_NS(GetPinInfo(pin_info_type, error_num)));
            break;

        case EVP_Error_PatPinsInvalidInGroup:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_PAT_PINS_INVALID_GRP", 0, __FILE__, __LINE__,
                                        EV_NS(GetObjName()), EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_PatPinsInvalidInSegment:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_PAT_PINS_INVALID_SEG", 0, __FILE__, __LINE__,
                                        EV_NS(GetObjName()), EV_NS(GetErrorData(error_num)));
            break;


        case EVP_Error_InvalidPins:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_PINS", 0, __FILE__, __LINE__,
                                        EV_NS(GetObjName()), EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_InvalidPinTypes:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_PIN_TYPES", 0, __FILE__, __LINE__,
                                        EV_NS(GetObjName()), EV_NS(GetErrorData(error_num)));
            break;


        case EVP_Error_ActionTrig_MicroInst:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_ACTION_TRIGGER_USED", 0, __FILE__, __LINE__,
		                        line_number);
            break;


        case EVP_Error_ActionTrig_TrigAdded:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_ACTION_TRIGGER_TRIGADDED", 0, __FILE__, 
					__LINE__, EV_NS(GetObjName()));
            break;
					

        case EVP_Error_MixedSegmentModeUser:
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_MIXED_SEGMENT_MODE_USER", 0, __FILE__, __LINE__,
                                        EV_NS(GetObjName()), EV_NS(GetErrorData(error_num)));
            break;


        case EVP_Error_PGSegmentsOverlap:
	  // using pin info to store the PatternGroup name
	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_PG_SEGMENTS_OVERLAP", 0, __FILE__, __LINE__,
                                        EV_NS(GetObjName()),  EV_NS(GetPinInfo(pin_info_type, error_num)), EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_MSTranslateTooManyAliases:
	  {

	    result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_MS_TRANS_ERROR", 0, __FILE__, __LINE__,
                                        EV_NS(pathname), EV_NS(GetFileName()), line_number,
					EV_NS(GetErrorData(error_num)), EV_NS(GetPinInfo(pin_info_type, error_num)));
	    // abort the compile/translation
	    result = FALSE;
            break;
	  }

	case EVP_Error_InvalidFlexFile:
	    result = tr_error_handler( ERR_CONTINUE, PATTERN_LV, ERR_TR, "PATLV_INVALID_FLEX_FILE", 0, __FILE__, __LINE__,
				       EV_NS(GetObjName()), EV_NS(GetErrorData()), EV_NS(GetPatternType().GetDigitalTypeName()), EV_NS(GetFileName ()));
	    break;

	    // JAD
        case EVP_Error_TrigRefNotAllowedInDPM:
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV,ERR_TR, "PATLV_TRIG_REF_NOT_ALLOWED_IN_DPMB", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()),GetErrorLocation(error_num));
	    break;

        case EVP_Error_InvalidSendRef: 
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV,ERR_TR, "PATLV_INVALID_SEND_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_InvalidRegSendRef:
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV,ERR_TR, "PATLV_INVALID_REG_SEND_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_InvalidCaptureRef:
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV,ERR_TR, "PATLV_INVALID_CAPTURE_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_InvalidDigrf3gRef:
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV,ERR_TR, "PATLV_INVALID_DIGRF3G_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_InvalidAlignRef:
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV,ERR_TR, "PATLV_INVALID_ALIGN_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_InvalidPatternType:
            result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_INVALID_PATTERN_TYPE", 0, 
                            __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
            break;

        case EVP_Error_PinRefPinCollision: 
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_DSP_PIN_COLLISION", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_PinRefTypeCollision: 
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_DSP_REF_TYPE_COLLISION", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_DspDeleteRef: 
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_DSP_DELETE_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_PinRefInvalidRef: 
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_DSP_INVALID_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_DspIncompleteRef: 
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_DSP_INCOMPLETE_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_DspRedefined: 
	    result = tr_error_handler (ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_DSP_REDEFINED_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_SyncInvalidRef: 
	    result = tr_error_handler (ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_SYNC_INVALID_REF", 0,
				       __FILE__, __LINE__, EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num));
	    break;

        case EVP_Error_PreInstNoMicro:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_PRE_INST_NO_MICRO", 0, __FILE__, __LINE__,
                                        EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_PostInstNoMicro:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_POST_INST_NO_MICRO", 0, __FILE__, __LINE__,
                                        EV_NS(pathname), EV_NS(GetFileName()), line_number, EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_DefaultVecSendAliases:
            if (for_tool)
                result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_DEFAULT_INVALID_SEND_ALIAS", 0, __FILE__, 
					    __LINE__, EV_NS(GetPinInfo(pin_info_type, error_num)), (char)GetErrorDataNum(error_num),
					    EV_NS(GetErrorData(error_num)));
            else
                result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_DEFAULT_INVALID_SEND_ALIASB", 0, __FILE__, 
					    __LINE__, EV_NS(pathname), EV_NS(GetFileName()),
					    EV_NS(GetPinInfo(pin_info_type, error_num)), (char)GetErrorDataNum(error_num), 
					    EV_NS(GetErrorData(error_num)));
            break;

        case EVP_Error_PerVecUSeqPins:
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_PER_VEC_USEQPINS", 0, __FILE__, __LINE__,
                                        EV_NS(pathname), EV_NS(GetFileName()), line_number, (char)GetErrorDataNum(error_num));
            break;

        case EVP_Error_LoopNesting:
            if (for_tool)
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_LOOP_NESTINGT", 0, __FILE__, 
                                        __LINE__,  GetErrorData(error_num), GetErrorLocation(error_num), 
				 	 GetErrorData(error_num), GetErrorDataNum(error_num));
	    else
            result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_LOOP_NESTING", 0, __FILE__, 
                                        __LINE__,  EV_NS(pathname), EV_NS(GetFileName()), line_number, 
					GetErrorData(error_num),GetErrorData(error_num), GetErrorDataNum(error_num));
            break;


        case EVP_Error_MissingEndLoop:
            if (for_tool)
		result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_MISSING_ENDLOOPT", 0, __FILE__, 
					    __LINE__,  GetErrorData(error_num), GetErrorLocation(error_num));
	    else
		result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_MISSING_ENDLOOP", 0, __FILE__, 
					    __LINE__,  EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num), line_number);
            break;


        case EVP_Error_LoopMismatch:
            if (for_tool)
		result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_LOOP_MISMATCHT", 0, __FILE__, 
					    __LINE__,  GetErrorData(error_num), GetErrorLocation(error_num), EV_NS(GetPinInfo(pin_info_type, error_num)), GetErrorDataNum(error_num));
	    else
		result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_LOOP_MISMATCH", 0, __FILE__, 
					    __LINE__,  EV_NS(pathname), EV_NS(GetFileName()), line_number, 
					    GetErrorData(error_num), EV_NS(GetPinInfo(pin_info_type, error_num)), GetErrorDataNum(error_num));
            break;

        case EVP_Error_LoopMissingLoopStart:
            if (for_tool)
		result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_MISSING_LOOP_STARTT", 0, __FILE__, 
					    __LINE__,  GetErrorData(error_num), GetErrorLocation(error_num));
	    else
		result = tr_error_handler ( ERR_ADVISORY, PATTERN_LV, ERR_TR, "PATLV_MISSING_LOOP_START", 0, __FILE__, 
					    __LINE__,  EV_NS(pathname), EV_NS(GetFileName()), GetErrorData(error_num), line_number);
            break;

        case EVP_Error_ExceeededSegLookupSize:
		result = tr_error_handler ( ERR_EVERROR, PATTERN_LV, ERR_TR, "PATLV_EXCEEDED_SEGLOOKUP_SIZE", 0, __FILE__, __LINE__,
					    EV_NS(pathname), EV_NS(GetFileName()), GetErrorDataNum(error_num));

            break;

    }
    return result;
}


    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
int PatternErrorObject::
DisplayErrorMsg(int line_number)

{
    if (ErrorCount == -1 || ((ErrorCount > MaxErrors) && LimitCheckEnabled)) return TRUE;

    int procede = TRUE;
    int error_num = 0;
    if (SaveErrors)
        error_num = ErrorIndex;
    procede = CreateErrorMsg(error_num, FALSE, line_number);
    return (procede == 0);
}


    /****************************************************************************/
    /*                                                                            */    
     /****************************************************************************/
void PatternErrorObject::
DebugDump (FILE *file, int indent) const

{
    char* path = PathName.dref();
    char* file_name = FileName.dref();
    char* obj  = ObjectName.dref();

    fprintf (file, "%sDebugDump of PatternErrorObject \n", EV_NS(Indent(indent)));
    fprintf (file,"%sFileName = '%s/%s', object = %s \n", EV_NS(Indent(indent)), EV_NS(path), EV_NS(file_name), EV_NS(obj));
    fprintf (file, "%sSaveErrors = %d \n", EV_NS(Indent(indent)), SaveErrors);
    fprintf (file, "%sMaxErrors = %d, ErrorCount = %d, LimitCheckEnabled = %d \n", EV_NS(Indent(indent)), 
	     MaxErrors, ErrorCount, LimitCheckEnabled);
    if (ErrorCount == -1) return;

    int num_errors = ErrorCount;
    if (ErrorCount > MaxErrors)
        num_errors = MaxErrors;
    int loop_count = 1;
    if (SaveErrors)
        loop_count = num_errors;

    for (int count = 0; count < loop_count; count++)
        {
        ERROR_PinInfoType pin_info_type;
        const char* pin_info = GetPinInfo(pin_info_type, count);
        fprintf (file, "%s[%d] ErrorType = %d, ErrorLocation = %d, ErrorDataNum = %d, PinInfoType = %d \n", 
		 EV_NS(Indent(indent+1)), count, GetErrorType(count), GetErrorLocation(count), GetErrorDataNum(count), 
		 pin_info_type);
        fprintf (file, "%s[%d] PinInfo = %s, ErrorData = %s \n", EV_NS(Indent(indent+1)), count, EV_NS(pin_info),
		 EV_NS(GetErrorData(count)));
        }
    fprintf (file, "\n");
}


// Local Variables:
// mode: c++
// c-file-style: "GaryStyle"
// End:
