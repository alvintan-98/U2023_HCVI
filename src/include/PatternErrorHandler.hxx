#ifndef PATTERN_ERROR_HANDLER_HXX
#define PATTERN_ERROR_HANDLER_HXX
/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

    Module:
        PatternErrorHandler.hxx

    Created:
        12/9/93

   Purpose:
        Definition of the 4gl PatternErrorHandler Object.  This object is used
        is a centeralized error handling mechanism. It allows all the pertinent
        error information to be stored, and then it will create an error message
        or allow the error information to be requested from other objects. It
        has a feature which allows a user defined number of error messages (data)
        to be stored. This can be used in the future to allow tools to scope to
        the next error.

    History:
        12/9/93     GLT   Created

 ***************************************************************************/



#ifndef  SHMPTRNAMEPOOL_HXX
#include <ShmptrNamePool.hxx>
#endif


#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif


#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#else
// The object is to be build for use in shared memory

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#include <PrimitiveArrays.hxx>

#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#endif //  defined(STAND_ALONE)

const int MAX_SAVED_ERRORS = 15;

enum ERROR_PinInfoType
 {
     EVP_PinNameUnused,
     EVP_PinNameData,
     EVP_PinGroupData
 };



enum PatternObjErrors {
	EVP_Error_ReadFileRights,
	EVP_Error_WriteFileRights,
	EVP_Error_FileLockExists,
	EVP_Error_FileDoesNotExist,
	EVP_Error_InvalidPath,
	EVP_Error_FileError,
	EVP_Error_InvalidLoadVariation,
	EVP_Error_InvalidMicroInst,
	EVP_Error_InvalidMicroInstLastVec,
	EVP_Error_InvalidMicroInstFirstVec,
	EVP_Error_MicroInstInternalMicroTable,
	EVP_Error_MicroInstInternalRefTable,
	EVP_Error_SetVectorDataNoWS,
	EVP_Error_EndVectorDataNoWS,
	EVP_Error_SetSignalHeadersNoWS,
	EVP_Error_ChangeSignalHeaderNoWS,
	EVP_Error_ShiftPinDataNoWS,
	EVP_Error_SetVectorDataIntWFTable,
	EVP_Error_SetVectorDataSH_NameInvalid,
        EVP_Error_SetVectorDataSH_UseqNameInvalid,
	EVP_Error_SetVectorDataSH_IDInvalid,
	EVP_Error_ParseErrorIntEndOfVector,
	EVP_Error_ParseFixedFormat2Size,
	EVP_Error_ParseFixedFormat3Size,
	EVP_Error_ParseFixedFormat2SizeEOV,
	EVP_Error_ParseFixedFormat3SizeEOV,
	EVP_Error_ParseBusSigNumEOV,
	EVP_Error_ParseBusSigNum,
	EVP_Error_ParseBusData,
	EVP_Error_ParseUnexpecedData,
	EVP_Error_ParseNotEnoughData,
	EVP_Error_ParseExtraData,
	EVP_Error_ParseInValidScan,
	EVP_Error_ParseInValidGenericScan,
	EVP_Error_ParseScanSize,
	EVP_Error_ParseScanChainToSmall,
	EVP_Error_DuplicateLabel,
	EVP_Error_CreateNoWS,
	EVP_Error_CreateWSError,
	EVP_Error_InsertNoWS,
	EVP_Error_InsertWSError,
	EVP_Error_DeleteWSError,
	EVP_Error_DeleteInvalidVector,
	EVP_Error_DeleteNoWS,
	EVP_Error_RemoveHeader,
	EVP_Error_SetSignalHeadersInvalid,
	EVP_Error_InternalInvalidGwid,
	EVP_Error_InternalWSGetLevels,
	EVP_Error_InternalWSGetLevels_1,
	EVP_Error_InternalWSGetLevels_2,
	EVP_Error_InternalWSAddBlock,
	EVP_Error_InternalLabelCount,
	EVP_Error_InternalSetComment,
	EVP_Error_AddLabelNoWS,
	EVP_Error_AddLabelInKAP,
	EVP_Error_MinimumDPMLimits,
	EVP_Error_ExceeededKapWftids,
	EVP_Error_ExceeededKapVectors,
	EVP_Error_ExceeededKapGCellIds,
	EVP_Error_ExceeededKapAliases,
	EVP_Error_ExceeededScanGCellIds,
	EVP_Error_INIT_MicroInst,
	EVP_Error_RemoveLabelNoWS,
	EVP_Error_SetMicroInstNoWS,
	EVP_Error_SetCommentNoWS,
	EVP_Error_RemoveCommentNoWS,
	EVP_Error_RemoveLabelInvalid,
	EVP_Error_RemoveLabelGet,
	EVP_Error_GetNumComments,
	EVP_Error_RemoveComment,
	EVP_Error_SetCommentOccur,
	EVP_Error_SetSignalHeadersDiffWFT,
	EVP_Error_ChangeHeaderInvalid,
	EVP_Error_ChangeHeaderBadHeaderName,
	EVP_Error_SaveFileInvalid,
	EVP_Error_TransFileInvalid,
	EVP_Error_SaveAccessLV,
	EVP_Error_SaveAccessTransLV,
	EVP_Error_SaveLV,
/* cwlee */
        EVP_Error_WriteProtect,
        EVP_Error_RemoveReadOnly,
        EVP_Error_UpdateReadOnly,
/* cwlee */
        EVP_Error_DefaultVectorSHWFT,
        EVP_Error_VectorNoSignalHeader,
        EVP_Error_VectorNoWFTRef,
        EVP_Error_ParseNoWFCell,
        EVP_Error_VectorInvalidSignalHeaderScan,
	EVP_Error_IncompatibleScanHeader,
	EVP_Warning_ParseScanSize,
	EVP_Error_ParseBadWFCell,
	EVP_Error_InvalidAlias,
	EVP_Error_InvalidScanAlias,
	EVP_Error_SignalHeaderInvalid,
	EVP_Error_LabelNotFirstVecOfGroup,
	EVP_Error_MicroInstNotFirstVecOfGroup,
	EVP_Error_PatPinsInvalidInGroup,
	EVP_Error_PatPinsInvalidInSegment,
	EVP_Error_MixedSegmentsPattern,
	EVP_Error_MixedSegmentModeUser,
	EVP_Error_MixedSegmentModeDefault,
	EVP_Error_PGSegmentsOverlap,
	EVP_Error_MSTranslateTooManyAliases,
	EVP_Error_ExceeededCpmVectors,
	EVP_Error_InvalidFlexFile,
	EVP_Error_OldFractionalBusPattern,
	EVP_Error_CorruptEpfFile,
	EVP_Error_CorruptEpfFileKill,
	EVP_Error_InvalidPins,
	EVP_Error_InvalidPinTypes,
	EVP_Error_InvalidTrigEpfFile,
	EVP_Error_InvalidTriggerInst,
	EVP_Error_ActionTrig_MicroInstComp,
	EVP_Error_ActionTrig_MicroInst,
	EVP_Error_ActionTrig_SHAdded,
	EVP_Error_ActionTrig_SHAddedComp,
	EVP_Error_ActionTrig_TrigAdded,
	// JAD
	EVP_Error_TrigRefNotAllowedInDPM,
	EVP_AliasMapEntryMissing,
	EVP_AliasMapError,
	EVP_AliasMapEntryMismatch,
	EVP_Error_InvalidStartMicro,
	EVP_Error_InvalidBeginMicro,
	EVP_Error_InvalidEndMicro,
	EVP_Error_InvalidSendRef,
	EVP_Error_InvalidRegSendRef,
	EVP_Error_InvalidCaptureRef,
	EVP_Error_InvalidDigrf3gRef,
	EVP_Error_IncompleteVectorGroup,
	EVP_Error_InvalidMsdiKapAlias,
	EVP_Error_InvalidMsdiKapPair,
	EVP_Error_InvalidParameter,
	EVP_Error_InvalidNumParameters,
	EVP_Error_InvalidNumParametersInc,
	EVP_Error_MicroOnLastVecOfSubr,
	EVP_Error_TooManySubrParametersDef,
	EVP_Error_TooManySubrParametersRef,
	EVP_Error_InvalidPatternType,
	EVP_Error_UnSupportedSubroutine,
	EVP_Error_InvalidHfmInstr,
        EVP_Error_GwidFileRead,
	EVP_Error_PinRefPinCollision,
	EVP_Error_PinRefTypeCollision,
	EVP_Error_DspDeleteRef,
	EVP_Error_PinRefInvalidRef,
	EVP_Error_SyncInvalidRef,
        EVP_Error_PatternNeedsRecompile,
        EVP_Error_DspIncompleteRef,
        EVP_Error_DspRedefined,
	EVP_Error_PatternInvalidMicros,
	EVP_Error_InvalidBackgroundGwid,
	EVP_Error_PreInstNoMicro,
	EVP_Error_PostInstNoMicro,
	EVP_Error_InvalidBackgroundPSelId,
	EVP_Error_InvalidPSELId,
        EVP_Error_InvalidDirectionId,
	EVP_Error_ParseBusInvalidDataRatioRadix,
	EVP_Error_ParseBusDataRatioCellSize,
	EVP_Error_IncomaptibleBusAlias,
	EVP_Error_UnsupportedDataRatio,
        EVP_Error_InvalidAlignRef,
	EVP_Error_IncompleteTranslation,
	EVP_Error_InvalidMTDRptInstruction,
	EVP_Error_DefaultVecDriveOnly,
	EVP_Error_DefaultVecSendAliases,
	EVP_Error_PerVecUSeqPins,
	EVP_Error_LoopMismatch,
	EVP_Error_LoopNesting,
	EVP_Error_MissingEndLoop,
	EVP_Error_LoopMissingLoopStart,
        EVP_Error_ExceeededSegLookupSize

	
};


class PatternLV;
class EVO_SignalHeader;
class EVO_TIPattern;
class EVA_PatternVec;
class PatternErrorObject : public BaseSharedObject {
	private:
		int			SaveErrors;
		int			MaxErrors;
		int			ErrorCount;
		int			LimitCheckEnabled;
		EV_PatternType		PatternType;
		sm_chrptr		PathName;
		sm_chrptr		FileName;
		sm_chrptr		ObjectName;
		
		IntArray 		ErrorType;
		IntArray 		ErrorLocation;
		IntArray 		ErrorDataNum;
		IntArray 		PinInfoType;
		ShmptrNamePool		PinInfo;
		ShmptrNamePool		ErrorData;

		int			NErrorType;		// error type for errors when SaveErrors is false
		int			NErrorLocation;		// error Location for errors when SaveErrors is false
		int			NErrorDataNum;		// error DataNum for errors when SaveErrors is false
		int			NPinInfoType;		// error PinInfoType for errors when SaveErrors is false
		sm_chrptr		NPinInfo;		// pin info data when SaveErrors is false
		sm_chrptr		NErrorData;		// ErrorData info data when SaveErrors is false
                int                     ErrorIndex;             // keeps track of location of next buffered error message
		
	public:
            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void SetPathName(const char* path);

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void SetFileName(const char* file);

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void SetObjectName(const char* obj_name);

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void SetPatternType (EV_PatternType pattern_type);

            //-------------------------------------------------------------------------------------------------------
            //------------------------------------------------------------------------------------------------------/
		void SetErrorType(int error_type);

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void SetPinInfo (ERROR_PinInfoType pin_info_type, const char* pin_info_name);

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void SetErrorData (const char* error_data_string);
		
            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void SetErrorLocation (int error_loc);

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void SetErrorDataNum (int display_index);

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		char* CreatePointerString(int index);

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void RemovePointerString(char* str);

		friend class PatternLV;
		friend class EVO_SignalHeader;
		friend class EVO_TIPattern;
		friend class EVA_PatternVec;

	public:

            //-------------------------------------------------------------------------------------------------------
			// Constructor for the PatternErrorObject  
            //-------------------------------------------------------------------------------------------------------
		PatternErrorObject(int save_errors = FALSE, int num_errors = MAX_SAVED_ERRORS);

            //-------------------------------------------------------------------------------------------------------
			// Destructor for the PatternErrorObject
            //-------------------------------------------------------------------------------------------------------
		~PatternErrorObject();

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		int GetErrorLimit ();

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void DisableLimitCheck();

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void EnableLimitCheck();

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		void Clear();

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		const char* GetPathName() const;
		
            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		const char* GetFileName() const;
		
            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		const char* GetObjName() const;

#if !defined(STAND_ALONE)
            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		int GetNumErrors() const;
#endif // !defined(STAND_ALONE)

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		EV_PatternType GetPatternType () const;

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		int GetErrorType(int error_num) const;
		int GetErrorType() const;

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		const char* GetPinInfo (ERROR_PinInfoType& pin_info_type, int error_num) const;
		const char* GetPinInfo (ERROR_PinInfoType& pin_info_type) const;

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		const char* GetErrorData (int error_num) const;
		const char* GetErrorData () const;

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		int GetErrorLocation (int error_num) const;


            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		int GetErrorDataNum (int error_num) const;
		int GetErrorDataNum () const;
		
            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		int CreateErrorMsg(int error_num, int for_tool, int line_number = -1);


            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
		int DisplayErrorMsg(int line_number);

		void DebugDump (FILE *file = stderr, int indent = 0) const;

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
            int GetErrorCount() { return ErrorCount; }

            //-------------------------------------------------------------------------------------------------------
            //-------------------------------------------------------------------------------------------------------
            void SetErrorCount(int ec) { ErrorCount = ec; }
  
	};


#endif /* PATTERN_ERROR_OBJECT_HXX */
