//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// VI 16 and OVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef DigHsPropertySet_h
#define DigHsPropertySet_h

#include "TestHeadBoard.h"
#include "../CXPropertySet.h"
#include "DspHsBoard.h"
#include "../GIDrivers.h"

#ifdef __cplusplus // Required for compatibility with Solaris

typedef enum  // corresponds to CXOperationInfo operationTable[]
{
    DIGHS_OPER_INITIALIZE_HW,
    DIGHS_OPER_INITIALIZE_HW_MEM,
    DIGHS_OPER_MEASURE,
    DIGHS_OPER_STOP,
    DIGHS_OPER_SW_TRIGGER,
    DIGHS_OPER_ALARMS    
}   DIGHS_OPERATION;

class IDRIVERS_API DigHsPropertySet : public CXPropertySet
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

    DigHsPropertySet ();
//    DigHsPropertySet (const DigHsPropertySet&);
//    DigHsPropertySet& operator = (const DigHsPropertySet&);
    ~DigHsPropertySet ();
private:
    int RangeList (char* text);
    int FilterList (char* text);
    int TriggerList (char* text);
    int ConnectionList (char* text);
    int CommonReferenceList (char* text);
    int ClockSelectList (char* text);
    int ReferenceSelectList (char* text);
    int MarkerList (char* text); 
    int MasterList (char* text); 
    int StatusList (char* text);

    // possible base class stuff
    void ReleaseStates  (void);
    CXPropertyInfo* LookupInfo (const char* propertyName);

    DspHsChannelState** m_hardwareStates;
    UINT*           m_slots;
    UINT*           m_channels;
    DspHsChannelState  m_editState;
    DspHsChannelState  m_storedState;
};

#endif // __cplusplus

#endif
