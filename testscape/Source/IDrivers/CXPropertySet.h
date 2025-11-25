
#ifndef CXPropertySet_H
#define CXPropertySet_H

#include "IDriversEntry.h"
#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"
#include "FlashHeader.h"

#include "UnitConvert.h"
#include "MSVSDefs.h"
#include "include/memory.h"
#include <time.h>

#ifdef __cplusplus	// For Solaris compatibility

#define PGID_HANDLE UINT

extern const char* GetUnitsString (int units);
extern STI_UNITS   GetUnitsFromString (const char* text);

enum CX_PROPERTY_TYPE
{
    CX_PROPERTY_TYPE_CHAR,
    CX_PROPERTY_TYPE_INT16,
    CX_PROPERTY_TYPE_INT32,
    CX_PROPERTY_TYPE_ENUM,
    CX_PROPERTY_TYPE_RELAY_OC,
    CX_PROPERTY_TYPE_RELAY_CO,
    CX_PROPERTY_TYPE_BOOL,
    CX_PROPERTY_TYPE_DOUBLE,
    CX_PROPERTY_TYPE_FLOAT,
    CX_PROPERTY_TYPE_STRING
};

enum CX_OPERATION_TYPE
{
    CX_OPERATION_TYPE_NULL,
    CX_OPERATION_TYPE_CHAR,
    CX_OPERATION_TYPE_INT16,
    CX_OPERATION_TYPE_INT32,
    CX_OPERATION_TYPE_ENUM,
    CX_OPERATION_TYPE_BOOL,
    CX_OPERATION_TYPE_DOUBLE,
    CX_OPERATION_TYPE_FLOAT,
    CX_OPERATION_TYPE_STRING
};

#define HS_STRUCT_OFFSET(HS_OFFSET)  \
    (char*) &(stateProto->HS_OFFSET) - (char*) stateProto,  
// 32_to_64_porting
#define HS_STRUCT_OFFSET2(type, elem)  \
    ((unsigned int)reinterpret_cast<uintptr_t> (&((struct type *)0)->elem)), 


struct CXPropertyInfo
{
    const char* propertyName;
    CX_PROPERTY_TYPE type;
    BOOL  editable;
    BOOL  setable;
    int   specialTextId;
    int   unitsId;
    int   validId;
    int   rangeId;
    int   classification;
    UINT  sharedResource;
    UINT structureOffset;
};

struct CXOperationInfo
{
    const char* operationName;
    CX_OPERATION_TYPE type;
    UINT  dataSize;
    BOOL  arrayData;
};

class CXPropertySet;
class IDRIVERS_API CXProperty : public CObject
{
public:
    // Values
    double  GetDoubleValue  (void) const;
    float   GetFloatValue   (void) const;
    int     GetIntValue     (void) const;
    int     GetChoiceValue  (void) const {return GetIntValue();}
    char*   GetStringValue  (char* value, BOOL display = TRUE, BOOL units = FALSE) const;
    STEPREG GetRegValue     (void) const;
    void    SetValue        (const char* text, STI_UNITS = U_NULL);
    const char* GetName     (void) const;
    // Units for display purposes 
    STI_UNITS GetUnits      (BOOL display = FALSE) const;
    // State comparision   
    BOOL    IsApplied       (void) const;
    BOOL    IsEditable      (void) const;
    // Special support to choice lists.
    int     GetText         (char*    text) const;
    char*   GetItemText     (char*    text, int item) const;
    char*   GetItemText     (char*    text) const;
    int     EvaluateText    (const char* text) const;
    static STI_UNITS ExtractUnitsFromString (const char* text, STI_UNITS units);
    static double   ConvertDoubleString (const char* text, STI_UNITS units = U_NULL);
    static float    ConvertFloatString  (const char* text, STI_UNITS units = U_NULL);
    static int      ConvertIntString    (const char* text, STI_UNITS units);
    static short    ConvertShortString  (const char* text, STI_UNITS units);
    static char*    ExtractSingle (char* text, const char* allText, int item);
    static BOOL     IsIntInHex(const char* text);
    CX_PROPERTY_TYPE GetType(void) const;
    int     GetClassification (void) const;
    
    CXProperty ();
    CXProperty (CXPropertySet& set, const CXPropertyInfo& info, int offset);
    CXProperty (const CXProperty&);
    CXProperty& operator = (const CXProperty&);
    ~CXProperty ();
    static void MakeFloatString(char* text, double value);
    static char* MakeFloatString(char* outBuffer, double value, STI_UNITS units, BOOL display, BOOL unitDisplay);
    static void MakeIntString(char* text, int value );
private:
    char*   GetEditPointer (int offset) const;    // Applies setable.
    BOOL    ValuesAreDifferent  (const char* value1, const char* value2) const;
    void    MakeIntString(char* text, int   value, STI_UNITS units) const;
    void    MakeIntString(char* text, short value, STI_UNITS units) const;
        
    CXPropertySet* m_set;
    const CXPropertyInfo* m_info;
    UINT    m_extraThing;
};

class IDRIVERS_API CXPropertySet : public CObject
{
public:
    virtual BOOL    CreateSet           (UINT* slots, UINT* channels, UINT count) = 0;
    virtual BOOL    CreateSet           (const char* pinGroupName);
    virtual BOOL    CreateSet           (PGID_HANDLE pinGroupId);
    virtual CXProperty GetProperty      (UINT index) = 0;
    virtual CXProperty GetProperty      (const char* property) = 0;
    
    virtual BOOL    IsProperty          (const char* property) = 0;
    virtual UINT    GetPropertyIndex    (const char* property) = 0;
    virtual const char* GetPropertyName (UINT index) = 0;
    virtual UINT    NumProperties       (void);

    virtual BOOL    IsOperation         (const char* operation) = 0;
    virtual UINT    GetOperationIndex   (const char* operation) = 0;
    virtual const char* GetOperationName(UINT index) = 0;
    virtual UINT    NumOperations       (void);
    virtual UINT    GetOperationDataSize(UINT index) = 0;
    virtual int     GetOperationSampleCount(UINT index) = 0;
    virtual double  GetOperationSampleRate (UINT /*index*/) {return 1.0;}
    virtual CX_OPERATION_TYPE GetOperationType(UINT index) = 0;
    virtual BOOL    IsOperationArrayData(UINT index) = 0;
    virtual void    DoOperation         (UINT index,           void* data, int countPerChannel) = 0;
    virtual void    DoOperation         (const char* property, void* data, int countPerChannel) = 0;
    virtual char*   MakeResultString    (UINT index, char* text, double data, BOOL display = TRUE, BOOL units = FALSE);

    virtual void    EditHardwareState   (void) = 0; // Hardware(0) goes into edit
    virtual void    EditStoredState     (void) = 0; // Stored goes into edit
    virtual void    StoreEditState      (void) = 0; // Edit goes into stored
    virtual void    StoreHardwareState  (void) = 0; // Hardware goes into stored
    virtual void    GotoEditState       (void) = 0; // Edit goes onto hardware
    virtual void    GotoStoredState     (void) = 0; // Stored goes into hardware
    virtual void    TestEditState       (void) = 0; // Validates edit state
            UINT    ChannelCount        (void) const;

    virtual char*   GetPhysicalName     (UINT channelIndex, char* text) = 0;
    virtual BOOL    IsHardwarePtrValid  (UINT channelIndex) = 0;
    virtual char*   GetEditPointer      (int offset) = 0;
    virtual char*   GetStoredPointer    (int offset) = 0;
    virtual char*   GetHardwarePointer  (UINT channelIndex, int offset) = 0;
    virtual int     CreateSpecialText   (char* text, int id);
    virtual char*   SpecialTextForValue (char* text, int id, int item);
    virtual int     EvaluateSpecialText (const char* text, int id);
    virtual STI_UNITS GetUnits          (BOOL display, int id);
    virtual BOOL    IsValidEditValue    (int id);
    virtual double  GetFloatRange       (BOOL minimum, int id);
    virtual CXPropertyInfo* LookupInfo  (const char* propertyName){return NULL;}; //need to override in the derived class if plan to use
    virtual int     WholeList           (char* text, const char* stringList[], BOOL skipEmptyStrings=FALSE);

            char*   GetSpecialText      (char* text, const char** table, int item);
            int     TranslateSpecialText(const char* text, const char** table);
            int     CountStringTableEntries (const char** table);

    CXPropertySet ();
//    CXPropertySet (const CXPropertySet&);
//    virtual CXPropertySet& operator = (const CXPropertySet&);
    virtual ~CXPropertySet ();
protected:
    UINT    m_channelCount;
    UINT    m_numberOfProperties;
    UINT    m_numberOfOperations;
};

class IDRIVERS_API EmptyPropertySet : public CXPropertySet
{
public:
    BOOL    CreateSet           (UINT* slots, UINT* channels, UINT count);
    BOOL    CreateSet           (const char* pinGroupName);
    BOOL    CreateSet           (PGID_HANDLE pinGroupId);
    CXProperty GetProperty      (UINT index);
    CXProperty GetProperty      (const char* property);
    
    BOOL    IsProperty          (const char* property);
    UINT    GetPropertyIndex    (const char* property);
    const char* GetPropertyName (UINT index);
    UINT    NumProperties       (void);

    BOOL    IsOperation         (const char* operation);
    UINT    GetOperationIndex   (const char* operation);
    const char* GetOperationName(UINT index);
    UINT    NumOperations       (void);
    UINT    GetOperationDataSize(UINT index);
    int     GetOperationSampleCount(UINT index);
    CX_OPERATION_TYPE GetOperationType(UINT index);
    BOOL    IsOperationArrayData(UINT index);
    void    DoOperation         (UINT index,           void* data, int countPerChannel);
    void    DoOperation         (const char* property, void* data, int countPerChannel);
    char*   MakeResultString    (UINT index, char* text, double data, BOOL display = TRUE, BOOL units = FALSE);

    void    EditHardwareState   (void); // Hardware(0) goes into edit
    void    EditStoredState     (void); // Stored goes into edit
    void    StoreEditState      (void); // Edit goes into stored
    void    StoreHardwareState  (void); // Hardware goes into stored
    void    GotoEditState       (void); // Edit goes onto hardware
    void    GotoStoredState     (void); // Stored goes into hardware
    void    TestEditState       (void); // Validates edit state

    char*   GetPhysicalName     (UINT channelIndex, char* text);
    BOOL    IsHardwarePtrValid  (UINT channelIndex);
    char*   GetEditPointer      (int offset);
    char*   GetStoredPointer    (int offset);
    char*   GetHardwarePointer  (UINT channelIndex, int offset);
    int     CreateSpecialText   (char* text, int id);
    char*   SpecialTextForValue (char* text, int id, int item);
    int     EvaluateSpecialText (const char* text, int id);
    STI_UNITS GetUnits          (BOOL display, int id);
    BOOL    IsValidEditValue    (int id);
    double  GetFloatRange       (BOOL minimum, int id);

    EmptyPropertySet ();
//    EmptyPropertySet (const EmptyPropertySet&);
//    virtual EmptyPropertySet& operator = (const EmptyPropertySet&);
    ~EmptyPropertySet ();
private:
    BOOL  m_nothing;
};

#endif // __cplusplus

#endif
