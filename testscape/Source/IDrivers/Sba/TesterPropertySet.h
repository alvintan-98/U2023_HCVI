//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// VI 16 and OVI board status and calibration information.
//---------------------------------------------------------------------------

#ifndef TesterPropertySet_h
#define TesterPropertySet_h

#include "TestHeadBoard.h"
#include "../CXPropertySet.h"
#include "SbaBoard.h"
#include "../GIDrivers.h"

#ifdef __cplusplus // Required for compatibility with Solaris

typedef enum
{
    TESTER_OPER_INITIALIZE
}   TESTER_OPERATION;

class IDRIVERS_API TesterPropertySet : public CXPropertySet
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

    int     CageList            (char* text);
    int     CreateSpecialText   (char* text, int id);
    char*   SpecialTextForValue (char* text, int id, int item);
    int     EvaluateSpecialText (const char* text, int id);
    STI_UNITS GetUnits          (BOOL display, int id);
//    BOOL    IsValidEditValue    (int id);
//    double  GetFloatRange       (BOOL minimum, int id);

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

    TesterPropertySet ();
//    TesterPropertySet (const TesterPropertySet&);
//    TesterPropertySet& operator = (const TesterPropertySet&);
    ~TesterPropertySet ();
private:
    int  DVMRangeList                   (char* text);
    char* GetSpecialDVMRangeText        (char* text, int item);
    int  EvaluateSpecialDVMRangeText    (const char* text);
    int  CreateSyncBusConnectionList    (char* text, SYNCBUS_LINE line, BOOL masterSlave);
    int  CreateSyncBusConnectionText    (char* text, int item, SYNCBUS_LINE line, BOOL masterSlave);
    int  TranslateSyncBusConnectionText (const char* text, SYNCBUS_LINE line, BOOL masterSlave);
    void CreateSyncBusConnectionString  (char* text, const SyncBusConnectionState& connection, BOOL masterSlave);
    int  CreateAnalogBusConnectionList    (char* text, int cage, ABUS_LINE line);
    int  CreateAnalogBusConnectionText    (char* text, int item, int cage, ABUS_LINE line);
    int  TranslateAnalogBusConnectionText (const char* text, int cage, ABUS_LINE line);
    void CreateAnalogBusConnectionString  (char* text, const AnalogBusConnectionState& connection);
    // possible base class stuff
    void ReleaseStates  (void);
    CXPropertyInfo* LookupInfo (const char* propertyName);

    TesterStatus**  m_hardwareStates;
    UINT*           m_slots;
    UINT*           m_channels;
    TesterStatus    m_editState;
    TesterStatus    m_storedState;
};

#endif // __cplusplus

#endif
