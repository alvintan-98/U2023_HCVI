//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// VI 16 and OVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef HcoviPropertySet_h
#define HcoviPropertySet_h

#include "TestHeadBoard.h"
#include "../CXPropertySet.h"
#include "HcoviBoard.h"
#include "../GIDrivers.h"

#ifdef __cplusplus // Required for compatibility with Solaris

typedef enum
{
    HCOVI_OPER_INITIALIZE,
    HCOVI_OPER_ALARMS,     
    HCOVI_OPER_MEASURE,
    HCOVI_OPER_MEASURE_AVERAGE,
    HCOVI_OPER_READ,
    HCOVI_OPER_READ_AVERAGE 
}   HCOVI_OPERATION;

class IDRIVERS_API HcoviPropertySet : public CXPropertySet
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

    HcoviPropertySet ();
//    HcoviPropertySet (const HcoviPropertySet&);
//    HcoviPropertySet& operator = (const HcoviPropertySet&);
    ~HcoviPropertySet ();
private:
    int  ForceRangeList     (char* text);
    int  ClampRangeList     (char* text);
    int  MeasureRangeList   (char* text, HCOVI_CHANNEL_MODE mode);
    int  ForceModeList      (char* text);
    int  ConnectionList     (char* text, BOOL analog);
    int  ParallelList       (char* text);
    STI_UNITS TranslateDisplayUnits (HCOVI_RANGES range);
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

    HcoviChannelState** m_hardwareStates;
    UINT*           m_slots;
    UINT*           m_channels;
    HcoviChannelState  m_editState;
    HcoviChannelState  m_storedState;
};

#endif // __cplusplus

#endif
