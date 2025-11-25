//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// VI 16 and OVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef PpviPropertySet_h
#define PpviPropertySet_h

#include "TestHeadBoard.h"
#include "../CXPropertySet.h"
#include "PpviBoard.h"
#include "../GIDrivers.h"

#ifdef __cplusplus // Required for compatibility with Solaris

typedef enum
{
    PPVI_OPER_INITIALIZE,
    PPVI_OPER_ALARMS,     
    PPVI_OPER_MEASURE,
    PPVI_OPER_MEASURE_AVERAGE,
    PPVI_OPER_READ,
    PPVI_OPER_READ_AVERAGE,
    PPVI_OPER_PULSE_READY,
    PPVI_OPER_CREATE_PULSE 
}   PPVI_OPERATION;

class IDRIVERS_API PpviPropertySet : public CXPropertySet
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

    PpviPropertySet ();
//    PpviPropertySet (const PpviPropertySet&);
//    PpviPropertySet& operator = (const PpviPropertySet&);
    ~PpviPropertySet ();
private:
    int  ForceRangeList     (char* text);
    int  ClampRangeList     (char* text);
    int  MeasureRangeList   (char* text, PPVI_CHANNEL_MODE mode);
    int  ForceModeList      (char* text);
    STI_UNITS TranslateDisplayUnits (PPVI_RANGES range);
    STI_UNITS ForceUnits    (BOOL display);
    STI_UNITS ClampUnits    (BOOL display);
    STI_UNITS LastMeasureUnits (BOOL display);
    STI_UNITS LastVoltageMeasureUnits (BOOL display);
    STI_UNITS LastCurrentMeasureUnits (BOOL display);
    BOOL ForceValue         (void);
    BOOL ClampValue         (void);

    // possible base class stuff
    void ReleaseStates  (void);
    CXPropertyInfo* LookupInfo (const char* propertyName);

    PpviChannelState** m_hardwareStates;
    UINT*           m_slots;
    UINT*           m_channels;
    PpviChannelState  m_editState;
    PpviChannelState  m_storedState;
};

#endif // __cplusplus

#endif
