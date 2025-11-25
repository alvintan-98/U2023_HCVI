//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "SsbaPropertySet.h"
#include "SbaIDriver.h"
#include "InstrumentConfig.h"
//#include "StringTranslate.h"

#define PUNITS_MEASURE_V    1
#define PUNITS_TEMPERATURE  2
#define STEXT_MASTER_CONNECTION1    1
#define STEXT_SLAVE_CONNECTION1     2
#define STEXT_MASTER_CONNECTION2    3
#define STEXT_SLAVE_CONNECTION2     4
#define STEXT_MASTER_CONNECTION3    5
#define STEXT_SLAVE_CONNECTION3     6
#define STEXT_MASTER_CONNECTION4    7
#define STEXT_SLAVE_CONNECTION4     8
#define STEXT_MASTER_CONNECTION5    9
#define STEXT_SLAVE_CONNECTION5    10
#define STEXT_MASTER_CONNECTION6   11
#define STEXT_SLAVE_CONNECTION6    12
#define STEXT_MASTER_CONNECTION7   13
#define STEXT_SLAVE_CONNECTION7    14
#define STEXT_MASTER_CONNECTION8   15
#define STEXT_SLAVE_CONNECTION8    16
#define STEXT_SYNCBUS_LINE         17

static SbaHardwareStatus* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                units          valid          range         classification      sharedResource      offset
                                                                                                                                
    "DVM High Guard",   CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (ssbaDvmRelays[SSBA_RELAY_HIGUARD_DVM])
    "DVM I Measure",    CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (ssbaDvmRelays[SSBA_RELAY_IMEASURE_DVM])
    "DVM HS",           CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (ssbaDvmRelays[SSBA_RELAY_HS_DVM])
    "DVM HF",           CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (ssbaDvmRelays[SSBA_RELAY_HF_DVM])
    "DVM LF",           CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (ssbaDvmRelays[SSBA_RELAY_LF_DVM])
    "DVM LS",           CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (ssbaDvmRelays[SSBA_RELAY_LS_DVM])

    "CAL Force H",      CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_HI_FORCE_CAL])
    "CAL Force L",      CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_LO_FORCE_CAL])
    "CAL Sense H",      CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_HI_SENSE_CAL])
    "CAL Sense L",      CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_LO_SENSE_CAL])
    "CAL Guard",        CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_GUARD_CAL])

    "Force H Analog 1", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_HI_FORCE_ANA1])
    "Force H Analog 3", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_HI_FORCE_ANA3])
    "Sense H Analog 2", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_HI_SENSE_ANA2])
    "Sense H Analog 4", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_HI_SENSE_ANA4])
    "Force L Analog 1", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_LO_FORCE_ANA1])
    "Sense L Analog 2", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_LO_SENSE_ANA2])

    "Ground Guard",     CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_GUARD_GND])
    "Ground Force L",   CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_LO_FORCE_GND])
    "Ground Sense L",   CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (calBusRelays [SBA_RELAY_LO_SENSE_GND])

    "Measure Analog 1", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogMeasureRelays [SBA_RELAY_ANALOG1_OUT])
    "Measure Analog 2", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogMeasureRelays [SBA_RELAY_ANALOG2_OUT])
    "Measure Analog 3", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogMeasureRelays [SBA_RELAY_ANALOG3_IN])
    "Measure Analog 4", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogMeasureRelays [SBA_RELAY_ANALOG4_IN])

    "Analog Out 1",     CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogBusRelays [SBA_RELAY_ANALOGOUT1])
    "Analog Out 2",     CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogBusRelays [SBA_RELAY_ANALOGOUT2])
    "Analog Out 3",     CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogBusRelays [SBA_RELAY_ANALOGOUT3])
    "Analog Out 4",     CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogBusRelays [SBA_RELAY_ANALOGOUT4])

    "DUT Analog 1",     CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogBusRelays [SBA_RELAY_DUT_ANALOGOUT1])
    "DUT Analog 2",     CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogBusRelays [SBA_RELAY_DUT_ANALOGOUT2])
    "DUT Analog 3",     CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogBusRelays [SBA_RELAY_DUT_ANALOGOUT3])
    "DUT Analog 4",     CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (analogBusRelays [SBA_RELAY_DUT_ANALOGOUT4])

    "Force H Sense H",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (kelvinRelays [SBA_KELVIN_HI])
    "Force L Sense L",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (kelvinRelays [SBA_KELVIN_LO])

    "PMU Cal 0.2 MOhm", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (pmuCalRelays [SBA_RELAY_PMU_LO])
    "PMU Cal 2.0 MOhm", CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (pmuCalRelays [SBA_RELAY_PMU_HI])

    "SyncBus Masters 1",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION1,0,        0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_1])
    "SyncBus Slaves 1" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION1,0,         0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_1])
    "SyncBus Masters 2",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION2,0,        0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_2])
    "SyncBus Slaves 2" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION2,0,         0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_2])
    "SyncBus Masters 3",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION3,0,        0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_3])
    "SyncBus Slaves 3" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION3,0,         0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_3])
    "SyncBus Masters 4",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION4,0,        0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_4])
    "SyncBus Slaves 4" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION4,0,         0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_4])
    "SyncBus Masters 5",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION5,0,        0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_5])
    "SyncBus Slaves 5" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION5,0,         0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_5])
    "SyncBus Masters 6",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION6,0,        0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_6])
    "SyncBus Slaves 6" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION6,0,         0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_6])
    "SyncBus Masters 7",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION7,0,        0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_7])
    "SyncBus Slaves 7" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION7,0,         0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_7])
    "SyncBus Masters 8",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION8,0,        0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_8])
    "SyncBus Slaves 8" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION8,0,         0,             0,            1,                        0x0,          HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_8])

    "Board Temperature",CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_TEMPERATURE, 0,        0,            1,                        0x0,          HS_STRUCT_OFFSET (boardTemperature)
    ""                                                                                                                          
};

static CXOperationInfo operationTable [] = 
{// Name                type                        Data size
    "Initialize",       CX_OPERATION_TYPE_NULL,     0,  FALSE,  
    ""
};

static const char* connectionStrings[] =
{
    "Local",
    "Remote",
    "VM",
    "Remote Hiz",
    "Disconnected",
    NULL
};

static const char* syncbusStrings[] =
{
    "Line 1",
    "Line 2",
    "Line 3",
    "Line 4",
    "Line 5",
    "Line 6",
    "Line 7",
    "Line 8",
    "Disabled",
    NULL
};

void SsbaPropertySet::CreateSyncBusConnectionString (char* text, const SyncBusConnectionState& connection)
{
    if (strlen(connection.pinName) > 0)
        strncpy (text, connection.pinName, PIN_NAME_LENGTH);
    else
        sprintf (text, "%s %d %d", StiInstrumentConfig::GetBoardTypeString(connection.channelType), connection.slot, connection.channel);
}

int SsbaPropertySet::CreateSyncBusConnectionList(const char* text, SYNCBUS_LINE line, BOOL master)
{
    if (m_channelCount == 0)
        return 0;
    char* place = const_cast<char *> (text);
    char entry[128];
    int i;
    int count = 0;
    SyncBusConnectionState* syncBusState = m_editState.syncbusStatus[line].connectionStatus;
    for (i = 0 ; i < TRACKED_SYNC_CONNECTIONS ; i++)
    {
        if ((syncBusState[i].master && master) || (syncBusState[i].slave && ! master))
        {
            CreateSyncBusConnectionString (entry, syncBusState[i]);
            strcpy (place, entry);
            place += strlen (entry);
            *place++ = '\n';
            count++;
        }
    }
    if (count == 0)
    {   // fixes problem with emply drop lists.
        *place++ = ' ';
        *place++ = '\n';
        count++;
    }
    *place = '\0';
    return count;
}

int SsbaPropertySet::CreateSyncBusConnectionText(char* text, int item, SYNCBUS_LINE line, BOOL master)
{
    if (m_channelCount == 0)
        return 0;
    *text = '\0';
    int i;
    int count = 0;
    SyncBusConnectionState* syncBusState = m_editState.syncbusStatus[line].connectionStatus;
    for (i = 0 ; i < TRACKED_SYNC_CONNECTIONS ; i++)
    {
        if ((syncBusState[i].master && master) || (syncBusState[i].slave && ! master))
        {
            if (item == count)
                CreateSyncBusConnectionString (text, syncBusState[i]);
            count++;
        }
    }
    return count;
}

int SsbaPropertySet::TranslateSyncBusConnectionText(const char* text, SYNCBUS_LINE line, BOOL master)
{
    if (m_channelCount == 0)
        return 0;
    char entry[128];
    int i;
    int count = 0;
    SyncBusConnectionState* syncBusState = m_editState.syncbusStatus[line].connectionStatus;
    for (i = 0 ; i < TRACKED_SYNC_CONNECTIONS ; i++)
    {
        if ((syncBusState[i].master && master) || (syncBusState[i].slave && ! master))
        {
            CreateSyncBusConnectionString (entry, syncBusState[i]);
            if (strcmp (text, entry) == 0)
                return count;
            count++;
        }
    }
    return count;
}

int SsbaPropertySet::CreateSpecialText(char* text, int id)
{
    int count = -1;
    switch (id)
    {
    case STEXT_MASTER_CONNECTION1:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_1, TRUE);
        break;
    case STEXT_MASTER_CONNECTION2:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_2, TRUE);
        break;
    case STEXT_MASTER_CONNECTION3:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_3, TRUE);
        break;
    case STEXT_MASTER_CONNECTION4:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_4, TRUE);
        break;
    case STEXT_MASTER_CONNECTION5:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_5, TRUE);
        break;
    case STEXT_MASTER_CONNECTION6:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_6, TRUE);
        break;
    case STEXT_MASTER_CONNECTION7:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_7, TRUE);
        break;
    case STEXT_MASTER_CONNECTION8:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_8, TRUE);
        break;
    case STEXT_SLAVE_CONNECTION1:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_1, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION2:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_2, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION3:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_3, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION4:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_4, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION5:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_5, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION6:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_6, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION7:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_7, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION8:
        count = CreateSyncBusConnectionList(text, SYNCBUS_LINE_8, FALSE);
        break;
    case STEXT_SYNCBUS_LINE:
        count = WholeList(text, syncbusStrings);
        break;
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    return count;
}

char* SsbaPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    switch (id)
    {
    case STEXT_MASTER_CONNECTION1:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_1, TRUE);
        break;
    case STEXT_MASTER_CONNECTION2:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_2, TRUE);
        break;
    case STEXT_MASTER_CONNECTION3:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_3, TRUE);
        break;
    case STEXT_MASTER_CONNECTION4:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_4, TRUE);
        break;
    case STEXT_MASTER_CONNECTION5:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_5, TRUE);
        break;
    case STEXT_MASTER_CONNECTION6:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_6, TRUE);
        break;
    case STEXT_MASTER_CONNECTION7:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_7, TRUE);
        break;
    case STEXT_MASTER_CONNECTION8:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_8, TRUE);
        break;
    case STEXT_SLAVE_CONNECTION1:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_1, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION2:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_2, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION3:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_3, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION4:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_4, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION5:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_5, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION6:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_6, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION7:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_7, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION8:
        CreateSyncBusConnectionText (text, item, SYNCBUS_LINE_8, FALSE);
        break;
    case STEXT_SYNCBUS_LINE:
        GetSpecialText(text, syncbusStrings, item);
        break;
    }
    return text;
}

int SsbaPropertySet::EvaluateSpecialText(const char* text, int id)
{
    int item = -1;
    switch (id)
    {
    case STEXT_MASTER_CONNECTION1:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_1, TRUE);
        break;
    case STEXT_MASTER_CONNECTION2:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_2, TRUE);
        break;
    case STEXT_MASTER_CONNECTION3:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_3, TRUE);
        break;
    case STEXT_MASTER_CONNECTION4:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_4, TRUE);
        break;
    case STEXT_MASTER_CONNECTION5:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_5, TRUE);
        break;
    case STEXT_MASTER_CONNECTION6:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_6, TRUE);
        break;
    case STEXT_MASTER_CONNECTION7:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_7, TRUE);
        break;
    case STEXT_MASTER_CONNECTION8:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_8, TRUE);
        break;
    case STEXT_SLAVE_CONNECTION1:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_1, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION2:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_2, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION3:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_3, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION4:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_4, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION5:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_5, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION6:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_6, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION7:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_7, FALSE);
        break;
    case STEXT_SLAVE_CONNECTION8:
        item = TranslateSyncBusConnectionText(text, SYNCBUS_LINE_8, FALSE);
        break;
    case STEXT_SYNCBUS_LINE:
        item = TranslateSpecialText(text, syncbusStrings);
        break;
    }
    return item;
}

STI_UNITS SsbaPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_TEMPERATURE:
        units = U_deg_C;
        break;
    case PUNITS_MEASURE_V:
        units = U_V;
        break;
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

BOOL SsbaPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    StiSbaBoard* board;
    ReleaseStates ();
    m_hardwareStates = new SbaHardwareStatus* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = SbaGetTestHeadBoard(slots[i]);
        if (board)
        {
            m_hardwareStates[i] = board->GetHs();
            m_slots[i] = slots[i];
            m_channels[i] = channels[i];
        }
        else
            success = FALSE;
    }
    if (m_hardwareStates[0])
        EditHardwareState();
    return success;
}

BOOL SsbaPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL SsbaPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* SsbaPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* SsbaPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* SsbaPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
{
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
            {
                char* pointer = (char*) m_hardwareStates[channelIndex] + offset;
                return pointer;
            }

    return NULL;
}

BOOL SsbaPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* SsbaPropertySet::GetPhysicalName(UINT channelIndex, char* text)
{
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
            {
                sprintf (text, "Slot %d - Channel %d", m_slots[channelIndex], m_channels[channelIndex]);
                return text;
            }
    return NULL;
}

void SsbaPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void SsbaPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void SsbaPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void SsbaPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void SsbaPropertySet::TestEditState()
{
    if (m_channelCount)
        SbaTestAndUpdateState (m_slots[0], m_editState);
}

void SsbaPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        SbaGotoStoredState (m_slots[i], m_editState);
}

void SsbaPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        SbaGotoStoredState (m_slots[i], m_storedState);
}

CXPropertyInfo* SsbaPropertySet::LookupInfo (const char* propertyName)
{
    CXPropertyInfo* info = NULL;
    int i = 0;
    while (strlen(propertyTable[i].propertyName) > 0)
    {
        if (strcmp (propertyTable[i].propertyName, propertyName) == 0)
            info = &propertyTable[i];
        i++;
    }
    return info;
}

CXProperty SsbaPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty SsbaPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL SsbaPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL SsbaPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT SsbaPropertySet::GetPropertyIndex(const char* propertyName)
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

void SsbaPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    double* doubleData = (double*) data;
    if (operationIndex == SSBA_OPER_INITIALIZE)
    {
        SbaBoardInit(m_slots[0]);
        EditHardwareState();
        return;
    }
    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
        case 0:
            break;
        }
    }
}

void SsbaPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* SsbaPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, PUNITS_MEASURE_V);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT SsbaPropertySet::GetOperationIndex(const char* operationName)
{
    int i = 0;
    while (strlen(operationTable[i].operationName) > 0)
    {
        if (strcmp (operationTable[i].operationName, operationName) == 0)
            return i;
        i++;
    }
    return 0xFFFFFFFF;
}

const char* SsbaPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* SsbaPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT SsbaPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int SsbaPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Measure Samples").GetIntValue();
    return sampleCount;
}

CX_OPERATION_TYPE SsbaPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL SsbaPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

SsbaPropertySet::SsbaPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo))  - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;
}

// Copy and assignment are not allowed.
//SsbaPropertySet::SsbaPropertySet (const SsbaPropertySet& source)
//{
//    *this = source;
//}

//SsbaPropertySet& SsbaPropertySet::operator = (const SsbaPropertySet& source)
//{
//    return *this;
//}

void SsbaPropertySet::ReleaseStates ()
{
    if (m_hardwareStates)
    {
        delete m_hardwareStates;
        delete m_slots;
        delete m_channels;
    }
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
}
SsbaPropertySet::~SsbaPropertySet ()
{
    ReleaseStates ();
}
