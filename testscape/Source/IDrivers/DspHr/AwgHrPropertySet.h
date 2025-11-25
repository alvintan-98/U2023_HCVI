//
// Copyright (c) 2008 LTX Corp.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// 	Awg HR GDT Property Set class
//---------------------------------------------------------------------------

#ifndef AwgHrPropertySet_h
#define AwgHrPropertySet_h

#include "TestHeadBoard.h"
#include "../CXPropertySet.h"
#include "DspHr/DspHrBoard.h"
#include "../GIDrivers.h"

#ifdef __cplusplus // Required for compatibility with Solaris

typedef enum
{
    AWGHR_OPER_INIT_HW_ONLY,
    AWGHR_OPER_INIT_HW_MEM,
    AWGHR_OPER_GENERATE_SWT,
    AWGHR_OPER_START_WFM,
    AWGHR_OPER_STOP_WFM,
    AWGHR_OPER_ENABLE_MARKER,
    AWGHR_OPER_DISABLE_MARKER,
    AWGHR_OPER_CLEAR_MARKER,
    AWGHR_OPER_APPLY_DC_OUT,
    AWGHR_NUM_OPERATIONS

}   AWGHR_OPERATION;

class IDRIVERS_API AwgHrPropertySet : public CXPropertySet
{
public:
    BOOL    CreateSet           (UINT* slots, UINT* channels, UINT count);
    BOOL    CreateSet           (const char* pinGroupName);
    BOOL    CreateSet           (PGID_HANDLE pinGroupId);
    CXProperty  GetProperty     (const char* property);
    CXProperty  GetProperty     (UINT index);
    BOOL    IsProperty          (const char* property);
    UINT    GetPropertyIndex    (const char* property);
    const char* GetPropertyName (UINT index);
    char*   GetEditPointer      (int offset);
    char*   GetStoredPointer    (int offset);
    char*   GetHardwarePointer  (UINT channelState, int offset);
    BOOL    IsHardwarePtrValid  (UINT channelState);
    char*   GetPhysicalName     (UINT channelIndex, char* text);

    void    EditHardwareState   (void); // Hardware(0) goes into edit
    void    EditStoredState     (void); // Stored goes into edit
    void    StoreEditState      (void); // Edit goes into stored
    void    StoreHardwareState  (void); // Hardware goes into stored
    void    GotoEditState       (void); // Edit goes onto hardware
    void    GotoStoredState     (void); // Stored goes into hardware
    void    TestEditState       (void); // Validates edit state

    int     CreateSpecialText   (char* text, int id);
    char*   SpecialTextForValue (char* text, int id, int item);
    int     EvaluateSpecialText (const char* text, int id);
    STI_UNITS GetUnits          (BOOL display, int id);
    BOOL    IsValidEditValue    (int id);
    double  GetFloatRange       (BOOL minimum, int id);

    BOOL    IsOperation         (const char* operation);
    UINT    GetOperationIndex   (const char* operation);
    const char* GetOperationName(UINT index);
    UINT    GetOperationDataSize(UINT index);
    int     GetOperationSampleCount(UINT index);
    double  GetOperationSampleRate (UINT index);
    CX_OPERATION_TYPE GetOperationType(UINT index);
    BOOL    IsOperationArrayData(UINT index);
    void    DoOperation         (UINT index,            void* data, int countPerChannel);
    void    DoOperation         (const char* operation, void* data, int countPerChannel);
    char*   MakeResultString    (UINT index, char* text, double data, BOOL display = TRUE, BOOL units = FALSE);

    AwgHrPropertySet ();
//    AwgHrPropertySet (const AwgHrPropertySet&);
//    AwgHrPropertySet& operator = (const AwgHrPropertySet&);
    ~AwgHrPropertySet ();
private:

    int  ConnectionList     (char* text, BOOL analog);

#if 0

    STI_UNITS TranslateDisplayUnits (HCOVI_RANGES range);

#endif

    // possible base class stuff
    void ReleaseStates  (void);
    CXPropertyInfo* LookupInfo (const char* propertyName);

    AwgHRChannelState	**m_hardwareStates;
    UINT*           	m_slots;
    UINT*           	m_channels;
    AwgHRChannelState  m_editState;
    AwgHRChannelState  m_storedState;
};

#endif // __cplusplus

#endif
