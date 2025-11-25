//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// VI 16 and OVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef AwgHsbPropertySet_h
#define AwgHsbPropertySet_h

#include "../CXPropertySet.h"
#include "AwgHsbBoard.h"

#ifdef __cplusplus // Required for compatibility with Solaris

typedef enum
{
    AWGHSB_PROP_TEMPERATURE_ALARM
}   AWGHSB_PROPERTY;

typedef enum
{
    AWGHSB_OPER_INITIALIZE,
    AWGHSB_OPER_INIT_SEQ_MEM,
    AWGHSB_OPER_HARDSTATE,
    AWGHSB_OPER_START,
    AWGHSB_OPER_STOP,
    AWGHSB_OPER_CLEAR_MARKER,
    AWGHSB_OPER_CLEAR_ALL_MARKERS,
    AWGHSB_OPER_GENERATE_SINEWAVE,
    AWGHSB_OPER_APPLY_DC
}AWGHSB_OPERATION;

class IDRIVERS_API AwgHsbPropertySet : public CXPropertySet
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

    BOOL    IsOperation         (const char* operation);
    UINT    GetOperationIndex   (const char* operation);
    const char* GetOperationName(UINT index);
    UINT    GetOperationDataSize(UINT index);
    int     GetOperationSampleCount(UINT index);
    CX_OPERATION_TYPE GetOperationType(UINT index);
    BOOL    IsOperationArrayData(UINT index);
    void    DoOperation         (UINT index,            void* data, int countPerChannel);
    void    DoOperation         (const char* operation, void* data, int countPerChannel);
    char*   MakeResultString    (UINT index, char* text, double data, BOOL display = TRUE, BOOL units = FALSE);

    AwgHsbPropertySet ();
    ~AwgHsbPropertySet ();
private:
    int  TranslateWaveformName (const char* text);
    int  TranslateMarkedWaveformName (const char* text);
    int  TranslateJumpPatternName (const char* text);
    int  CreateWaveformList (char* text);
    int  CreateMarkerList (char* text);
    int  CreateJumpPatternList (char* text);

    // possible base class stuff
    void ReleaseStates  (void);
    CXPropertyInfo* LookupInfo (const char* propertyName);

    AwgHsbChannelState** m_hardwareStates;
    UINT*           m_slots;
    UINT*           m_channels;
    AwgHsbChannelState  m_editState;
    AwgHsbChannelState  m_storedState;
};

#endif // __cplusplus

#endif

