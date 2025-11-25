
#include "CXPropertySet.h"

static const char* unitChars = {"abcdefghijklmnopqustuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"};
static const char* ocStrings[] =
{
    "OPENED",
    "CLOSED",
    NULL
};

static const char* coStrings[] =
{
    "CLOSED",
    "OPENED",
    NULL
};

static const char* ftStrings[] =
{
    "FALSE",
    "TRUE",
    NULL
};


char* CXProperty::GetEditPointer(int offset) const
{
    char* ptr = m_set->GetEditPointer(offset);
    if (! m_info->setable && m_set->IsHardwarePtrValid(0))
        ptr = m_set->GetHardwarePointer(0, offset);
    return ptr;
}

double CXProperty::GetDoubleValue() const
{
    if (m_info)
    {
        if (m_info->type == CX_PROPERTY_TYPE_DOUBLE)
        {
            double* valuePtr = (double*) GetEditPointer(m_info->structureOffset);
            if (valuePtr)
                return *valuePtr;
        }
    }
    return INVALID_FLOAT;
}

float CXProperty::GetFloatValue() const
{
    if (m_info)
    {
        if (m_info->type == CX_PROPERTY_TYPE_FLOAT)
        {
            float* valuePtr = (float*) GetEditPointer(m_info->structureOffset);
            if (valuePtr)
                return *valuePtr;
        }
    }
    return (float) INVALID_FLOAT;
}

void CXProperty::MakeFloatString(char* text, double value)
{
//------------------------------------------------------------------------------
// Create a string from a floating point number.
//------------------------------------------------------------------------------
    double absValue = value;
    if (absValue < 0.0)
        absValue = - absValue;

    if (value == 9.9e37)            // DVM
        strcpy (text, "*OVER*");
    else if (value == -9.9e37)      // DVM
        strcpy (text, "*UNDER*");
    else if (value == INVALID_FLOAT)
        strcpy (text, "******");
    else if ((absValue > 1.0e-3 && absValue < 1.0e+5) || value == 0.0)
    {
        sprintf (text, "%5.3lf", value);
        if (*(text + strlen(text) - 1) == '0' && *(text + strlen(text) - 4) == '.')
        {
            *(text + strlen(text) - 1) = '\0';
            if (*(text + strlen(text) - 1) == '0' && *(text + strlen(text) - 3) == '.')
                *(text + strlen(text) - 1) = '\0';
        }
    }
    else
        sprintf (text, "%6.5le", value);
}

void CXProperty::MakeIntString(char* text, int value, STI_UNITS units) const
{
//------------------------------------------------------------------------------
// Create a string from a integer.
//------------------------------------------------------------------------------
    if (units == U_HEX32)
        sprintf(text, "0x%08X", (unsigned int)(value));
    else
        sprintf(text, "%d", value);
}

void CXProperty::MakeIntString(char* text, short value, STI_UNITS units) const
{
//------------------------------------------------------------------------------
// Create a string from an short.
//------------------------------------------------------------------------------
    if (units == U_HEX16)
        sprintf(text, "0hx%04X", (unsigned short)(value));
    else
        sprintf(text, "%hd", value);
}

void CXProperty::MakeIntString(char* text, int value) 
{
//------------------------------------------------------------------------------
// Create a string from an integer.
//------------------------------------------------------------------------------
    sprintf(text, "%d", value);
}

char* CXProperty::MakeFloatString(char* text, double value, STI_UNITS units, BOOL display, BOOL unitDisplay)
{
    if (display) 
    {
        if (unitDisplay)
            units = StiUnitConvert::FindBestMetricDisplay(value, units);
        value = StiUnitConvert::ConvertToUser (value, units);
    }
	MakeFloatString (text, value);
	if (unitDisplay)
    {
        strcat (text, " ");
        strcat (text, GetUnitsString (units));
    }
    return text;
}

char* CXProperty::GetStringValue(char* text, BOOL display, BOOL unitDisplay) const
{
    if (m_info)
    {
        if (m_info->type == CX_PROPERTY_TYPE_DOUBLE)
        {
            double value = GetDoubleValue();
            STI_UNITS units = GetUnits(display);
            return MakeFloatString(text, value, units, display, unitDisplay);
        }
       if (m_info->type == CX_PROPERTY_TYPE_FLOAT)
        {
            float value = GetFloatValue();
            STI_UNITS units = GetUnits(display);
            return MakeFloatString(text, value, units, display, unitDisplay);
        }
        if (m_info->type == CX_PROPERTY_TYPE_INT32)
        {
            int* valuePtr = (int*) GetEditPointer(m_info->structureOffset);
            int value = *valuePtr;
            STI_UNITS units = GetUnits(display);
            MakeIntString (text, value, units);
            return text;
        }
        if (m_info->type == CX_PROPERTY_TYPE_INT16)
        {
            short* valuePtr = (short*) GetEditPointer(m_info->structureOffset);
            short value = *valuePtr;
            STI_UNITS units = GetUnits(display);
            MakeIntString (text, value, units);
            return text;
        }
        if (m_info->type >= CX_PROPERTY_TYPE_ENUM && m_info->type <= CX_PROPERTY_TYPE_BOOL)
            return GetItemText(text);
        if (m_info->type >= CX_PROPERTY_TYPE_STRING)
            return strcpy (text, GetEditPointer(m_info->structureOffset));
    }
    return text;
}


int CXProperty::GetIntValue() const
{
    if (m_info)
    {
        if (m_info->type >= CX_PROPERTY_TYPE_INT32 && m_info->type <= CX_PROPERTY_TYPE_BOOL)
        {
            int* valuePtr = (int*) GetEditPointer(m_info->structureOffset);
            if (valuePtr)
                return *valuePtr;
        }
    }
    return 0;
}


void CXProperty::SetValue(const char* text, STI_UNITS units)
{
    if (m_info)
        if (m_info->setable)
        {
            if (m_info->type >= CX_PROPERTY_TYPE_ENUM && m_info->type <= CX_PROPERTY_TYPE_BOOL)
            {
                int* valuePtr = (int*) m_set->GetEditPointer(m_info->structureOffset);
                int newValue = EvaluateText(text);
                if (valuePtr && newValue >= 0)
                    *valuePtr = newValue;
            }
            else if (m_info->type == CX_PROPERTY_TYPE_DOUBLE)
            {
                double* valuePtr = (double*) m_set->GetEditPointer(m_info->structureOffset);
                if (valuePtr)
                    *valuePtr = ConvertDoubleString (text, units);
            }
            else if (m_info->type == CX_PROPERTY_TYPE_FLOAT)
            {
                float* valuePtr = (float*) m_set->GetEditPointer(m_info->structureOffset);
                if (valuePtr)
                    *valuePtr = ConvertFloatString (text, units);
            }
            else if (m_info->type == CX_PROPERTY_TYPE_INT32)
            {
                int* valuePtr = (int*) m_set->GetEditPointer(m_info->structureOffset);
                if (valuePtr)
                    *valuePtr = ConvertIntString (text, units);
            }
            else if (m_info->type == CX_PROPERTY_TYPE_INT16)
            {
                int* valuePtr = (int*) m_set->GetEditPointer(m_info->structureOffset);
                if (valuePtr)
                    *valuePtr = ConvertShortString (text, units);
            }
            else if (m_info->type == CX_PROPERTY_TYPE_STRING)
            {
                char* strPtr = (char*) m_set->GetEditPointer(m_info->structureOffset);
                if (strPtr)
                    strcpy(strPtr, text);
            }
            m_set->TestEditState ();
        }
}

STEPREG CXProperty::GetRegValue() const
{
    if (m_info)
        if (m_info->type == CX_PROPERTY_TYPE_INT16) 
        {
            STEPREG* valuePtr = (STEPREG*) GetEditPointer(m_info->structureOffset);
            if (valuePtr)
                return *valuePtr;
        }
    return 0;
}


BOOL CXProperty::ValuesAreDifferent (const char* value1, const char* value2) const
{
    if (m_info)
    {
        if (m_info->type == CX_PROPERTY_TYPE_DOUBLE)
            return *((double*) value1) != *((double*) value2);
        if (m_info->type == CX_PROPERTY_TYPE_FLOAT)
            return *((float*) value1) != *((float*) value2);
        else if (m_info->type >= CX_PROPERTY_TYPE_INT32 && m_info->type <= CX_PROPERTY_TYPE_BOOL)
            return *((int*) value1) != *((int*) value2);
        else if (m_info->type == CX_PROPERTY_TYPE_INT16)
            return *((STEPREG*) value1) != *((STEPREG*) value2);
        else if (m_info->type == CX_PROPERTY_TYPE_CHAR)
            return *value1 != *value2;
    }
    return FALSE;
}


BOOL CXProperty::IsApplied() const
{
    BOOL applied = TRUE;
    if (m_info)
        if (m_info->setable)
            if (m_set->ChannelCount())
                if (m_set->IsHardwarePtrValid(0))
                {
                    if (ValuesAreDifferent (m_set->GetHardwarePointer(0, m_info->structureOffset),
                                            m_set->GetEditPointer    (   m_info->structureOffset)))
                        applied = FALSE;
                }
    return applied;
}


BOOL CXProperty::IsEditable() const
{
    return m_info->editable;
}


int CXProperty::GetClassification() const
{
    return m_info->classification;
}


CX_PROPERTY_TYPE CXProperty::GetType() const
{
    return m_info->type;
}

int CXPropertySet::WholeList (char* text, const char* stringList[], BOOL skipEmptyStrings)
{
    char* place = text;
    int count = 0;
    int i = 0;
    while (stringList[i])
    {
        if ( !skipEmptyStrings || stringList[i][0] != '\0' )
        {
            strcpy (place, stringList[i]);
            place += strlen (stringList[i]);
            *place++ = '\n';
            count++;
        }
        ++i;
    }
    *place = '\0';
    return count;
}

int  CXProperty::GetText(char* text) const
{
    if (m_info)
    {
        if (m_info->specialTextId)
            return m_set->CreateSpecialText (text, m_info->specialTextId);
        else if (m_info->type == CX_PROPERTY_TYPE_RELAY_OC)
            return m_set->WholeList(text, ocStrings);
        else if (m_info->type == CX_PROPERTY_TYPE_RELAY_CO)
            return m_set->WholeList(text, coStrings);
        else if (m_info->type == CX_PROPERTY_TYPE_BOOL)
            return m_set->WholeList(text, ftStrings);
        strcpy (text, m_info->propertyName);
    }
    return 1;
}

const char*  CXProperty::GetName(void) const
{
    if (m_info)
    {
        return m_info->propertyName;
    }
    return NULL;
}

char*  CXProperty::GetItemText(char* text, int item) const
{
    if (m_info)
    {
        if (m_info->specialTextId)
            return m_set->SpecialTextForValue(text, m_info->specialTextId, item);
        else if (m_info->type == CX_PROPERTY_TYPE_RELAY_OC)
            return m_set->GetSpecialText(text, ocStrings, item);
        else if (m_info->type == CX_PROPERTY_TYPE_RELAY_CO)
            return m_set->GetSpecialText(text, coStrings, item);
        else if (m_info->type == CX_PROPERTY_TYPE_BOOL)
            return m_set->GetSpecialText(text, ftStrings, item);
    }
    return NULL;
}

char*  CXProperty::GetItemText(char* text) const
{
    return GetItemText (text, GetIntValue());
}

STI_UNITS CXProperty::ExtractUnitsFromString(const char* text, STI_UNITS units)
{
    char unitString[64];
    UINT unitIndex = strcspn(text, unitChars);
    if (unitIndex > 0 && unitIndex < strlen(text))
    {
        strncpy (unitString, text + unitIndex, 64);
        unitIndex = strspn(unitString, unitChars);
        if (unitIndex > 0 && unitIndex < strlen(unitString))
            unitString[unitIndex] = '\0';
        STI_UNITS unitsFromString = GetUnitsFromString (unitString);
        if (unitsFromString)
            units = unitsFromString;
    }
    return units;
}

BOOL CXProperty::IsIntInHex(const char* text)
{
    UINT unitStart = strcspn(text, "xX");
    if (unitStart > 0 && unitStart < strlen(text))
        return TRUE;
    return FALSE;
}

double CXProperty::ConvertDoubleString(const char* text, STI_UNITS units)
{
    double value = INVALID_FLOAT;
    units = ExtractUnitsFromString (text, units);
    if (sscanf(text, "%lf", &value) == 1)
        value = StiUnitConvert::ConvertToBase (value, units);
    return value;
}

float CXProperty::ConvertFloatString(const char* text, STI_UNITS units)
{
    float value = INVALID_FLOAT;
    units = ExtractUnitsFromString (text, units);
    if (sscanf(text, "%f", &value) == 1)
        value = (float) StiUnitConvert::ConvertToBase (value, units);
    return value;
}

int CXProperty::ConvertIntString(const char* text, STI_UNITS units)
{
    int value;
    if (IsIntInHex (text))
        sscanf(text, "%x", (unsigned int*)&value);  //SPR 161389
    else
        sscanf(text, "%d", &value);
    return value;
}

short CXProperty::ConvertShortString(const char* text, STI_UNITS units)
{
    short value;
    if (IsIntInHex (text))
        sscanf(text, "%hx", (unsigned short int*)&value); //SPR 161389
    else
        sscanf(text, "%hd", &value);
    return value;
}

int  CXProperty::EvaluateText(const char* text) const
{
    if (m_info)
    {
        if (m_info->specialTextId)
            return m_set->EvaluateSpecialText (text, m_info->specialTextId);
        else if (m_info->type == CX_PROPERTY_TYPE_RELAY_OC)
        {
            int value = m_set->TranslateSpecialText(text, ocStrings);
            if (value == -1)
                value = m_set->TranslateSpecialText(text, ftStrings);
            return value;
        }
        else if (m_info->type == CX_PROPERTY_TYPE_RELAY_CO)
            return m_set->TranslateSpecialText(text, coStrings);
        else if (m_info->type == CX_PROPERTY_TYPE_BOOL)
            return m_set->TranslateSpecialText(text, ftStrings);
    }
    return 0;
}

char* CXProperty::ExtractSingle (char* text, const char* allText, int item)
{
    int i;
    const char* fromPlace = allText;
    char* toPlace = text;
    for (i = 0 ; i < item ; i++)
    {
        while (*fromPlace != '\n' && *fromPlace != '\0')
            fromPlace++;
        fromPlace++;
    }

    while (*fromPlace != '\n' && *fromPlace != '\0')
        *toPlace++ = *fromPlace++;
    *toPlace = '\0';
    return text;
}

STI_UNITS CXProperty::GetUnits(BOOL display) const
{
    STI_UNITS units = U_NULL;
    if (m_info)
    {
        if (m_info->unitsId)
            units = m_set->GetUnits(display, m_info->unitsId);
        else if (m_info->type == CX_PROPERTY_TYPE_INT16 || m_info->type == CX_PROPERTY_TYPE_INT32)
            units = U_INT;
        else if (m_info->type == CX_PROPERTY_TYPE_BOOL)
            units = U_BOOL;
        else if (m_info->type == CX_PROPERTY_TYPE_RELAY_OC)
            units = U_OC;
        else if (m_info->type == CX_PROPERTY_TYPE_RELAY_CO)
            units = U_CO;
    }
    return units;
}

CXProperty::CXProperty () :
    m_set (NULL), m_info (NULL), m_extraThing (0)
{
}

CXProperty::CXProperty (CXPropertySet& set, const CXPropertyInfo& info, int offset) :
    m_set (&set), m_info (&info), m_extraThing (offset)
{
}

CXProperty::CXProperty (const CXProperty& source) :
m_set (source.m_set), m_info (source.m_info), m_extraThing (source.m_extraThing)
{
    //*this;
}

CXProperty& CXProperty::operator = (const CXProperty& source)
{
    m_set = source.m_set;
    m_info = source.m_info;
    m_extraThing = source.m_extraThing;
    return *this;
}

CXProperty::~CXProperty ()
{
}

CXPropertySet::CXPropertySet ()
{
    m_channelCount       = 0;
    m_numberOfProperties = 0;
    m_numberOfOperations = 0;
}

// Copy and assignment are not allowed.
//CXPropertySet::CXPropertySet (const CXPropertySet& source)
//{
//    *this = source;
//}

//CXPropertySet& CXPropertySet::operator = (const CXPropertySet& source)
//{
//    return *this;
//}

CXPropertySet::~CXPropertySet ()
{
}

BOOL CXPropertySet::CreateSet(const char* pinGroupName)
{
    BOOL success = FALSE;
    //Lookup name, create PGID.
    return CreateSet(0U);
}

BOOL CXPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    BOOL success = TRUE;
    // Translate PGID to list of slot/channels.
    UINT slot = 2;
    UINT channel = 1;
    return CreateSet(&slot, &channel, 1);
}

int CXPropertySet::CreateSpecialText (char* text, int id)
{
    *text = '\0';
    return 0;
}

char* CXPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    *text = '\0';
    return text;
}

int CXPropertySet::TranslateSpecialText(const char* text, const char** table)
{
    int index = -1;
    int count = 0;
    if (text)       // protect against null
    {
        while (*table)
        {
            if (strcmp(text, *table++) == 0)
                index = count;
            count++;
        }
    }
    return index;
}

int CXPropertySet::CountStringTableEntries (const char** table)
{
    int count = 0;
    while (*table++ != NULL)
        count++;
    return count;
}

char* CXPropertySet::GetSpecialText(char* text, const char** table, int item)
{
    if ((item >= 0) && (item < CountStringTableEntries (table)))
        strcpy (text, table[item]);
    else
        strcpy (text, "Invalid");
    return text;
}

UINT CXPropertySet::ChannelCount (void) const 
{
    return m_channelCount;
}

int CXPropertySet::EvaluateSpecialText (const char* text, int id)
{
    return -1;
}

STI_UNITS CXPropertySet::GetUnits (BOOL display, int id)
{
    return U_NULL;
}

BOOL CXPropertySet::IsValidEditValue (int id)
{
    return TRUE;
}

double CXPropertySet::GetFloatRange (BOOL minimum, int id)
{
    return INVALID_FLOAT;
}

char* CXPropertySet::MakeResultString(UINT index, char* text, double data, BOOL display, BOOL units)
{
    return text;
}

UINT CXPropertySet::NumProperties()
{
    return m_numberOfProperties;
}

UINT CXPropertySet::NumOperations()
{
    return m_numberOfOperations;
}
//-----------------------------------------------------------------------------------
static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable text units valid range
    "Nothing",          CX_PROPERTY_TYPE_BOOL, FALSE, FALSE,  0, 0,  0,  0, 0
};

UINT EmptyPropertySet::NumProperties()
{
    return 1;
}

UINT EmptyPropertySet::NumOperations()
{
    return 0;
}

int EmptyPropertySet::CreateSpecialText(char* text, int id)
{
    int count = CXPropertySet::CreateSpecialText(text, id);
    return count;
}

char* EmptyPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    return text;
}

int EmptyPropertySet::EvaluateSpecialText(const char* text, int id)
{
    int item = -1;
    return item;
}

STI_UNITS EmptyPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    return units;
}

BOOL EmptyPropertySet::IsValidEditValue (int id)
{
    BOOL valid = TRUE;
    return valid;
}

double EmptyPropertySet::GetFloatRange (BOOL minimum, int id)
{
    double range = INVALID_FLOAT;
    return range;
}

BOOL EmptyPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    m_channelCount = count;
    return success;
}

BOOL EmptyPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL EmptyPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* EmptyPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_nothing;
    return pointer;
}

char* EmptyPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_nothing;
    return pointer;
}

char* EmptyPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
{
    return NULL;
}

BOOL EmptyPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    return FALSE;
}

char* EmptyPropertySet::GetPhysicalName(UINT channelIndex, char* text)
{
    return NULL;
}

void EmptyPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
}

void EmptyPropertySet::EditStoredState()
{   // Stored goes into edit
}

void EmptyPropertySet::StoreEditState()
{   // Edit goes into stored
}

void EmptyPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
}

void EmptyPropertySet::TestEditState()
{
}

void EmptyPropertySet::GotoEditState()
{
}

void EmptyPropertySet::GotoStoredState()
{
}

CXProperty EmptyPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < 1)
    {
        info = &propertyTable[index];
    }
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty EmptyPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    UINT offset = 0;
    if (index < 1)
    {
        info = &propertyTable[index];
    }
    CXProperty prop (*this, *info, offset);
    return prop;
}

BOOL EmptyPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < 1;
}

BOOL EmptyPropertySet::IsOperation(const char* operation)
{
    return FALSE;
}

UINT EmptyPropertySet::GetPropertyIndex(const char* propertyName)
{
    int i = 0;
    while (strlen(propertyTable[i].propertyName) > 0)
    {
        if (strcmp (propertyTable[i].propertyName, propertyName) == 0)
            return i;
        i++;
    }
    return 0xFFFFFFFF;
}

void EmptyPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
}

void EmptyPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
}

char* EmptyPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    return text;
}

UINT EmptyPropertySet::GetOperationIndex(const char* operationName)
{
    return 0xFFFFFFFF;
}

const char* EmptyPropertySet::GetPropertyName(UINT index)
{
    return NULL;
}

const char* EmptyPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    return name;
}

UINT EmptyPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    return dataSize;
}

int EmptyPropertySet::GetOperationSampleCount(UINT index)
{
    return 0;
}

CX_OPERATION_TYPE EmptyPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    return type;
}

BOOL EmptyPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    return arrayData;
}

EmptyPropertySet::EmptyPropertySet ()
{
    m_nothing = FALSE;
}

// Copy and assignment are not allowed.
//EmptyPropertySet::EmptyPropertySet (const EmptyPropertySet& source)
//{
//    *this = source;
//}

//EmptyPropertySet& EmptyPropertySet::operator = (const EmptyPropertySet& source)
//{
//    return *this;
//}

EmptyPropertySet::~EmptyPropertySet ()
{
}

