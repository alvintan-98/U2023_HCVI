//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "TesterPropertySet.h"
#include "SbaIDriver.h"
#include "../Gpib/GpibIDriver.h"
#include "../MeterMan/MeterManIDriver.h"
#include "InstrumentConfig.h"
//#include "StringTranslate.h"

#define PUNITS_DVM_MEASURE          1
#define PUNITS_HEX32                2
#define STEXT_DVM_MODE              1
#define STEXT_DVM_RANGE             2
#define STEXT_SYNCBUS_LINE          4
#define STEXT_DVM_CONNECT           5
#define STEXT_DVM_CAGE              6
#define STEXT_MASTER_CONNECTION1    7
#define STEXT_SLAVE_CONNECTION1     8
#define STEXT_MASTER_CONNECTION2    9
#define STEXT_SLAVE_CONNECTION2    10
#define STEXT_MASTER_CONNECTION3   11
#define STEXT_SLAVE_CONNECTION3    12
#define STEXT_MASTER_CONNECTION4   13
#define STEXT_SLAVE_CONNECTION4    14
#define STEXT_MASTER_CONNECTION5   15
#define STEXT_SLAVE_CONNECTION5    16
#define STEXT_MASTER_CONNECTION6   17
#define STEXT_SLAVE_CONNECTION6    18
#define STEXT_MASTER_CONNECTION7   19
#define STEXT_SLAVE_CONNECTION7    20
#define STEXT_MASTER_CONNECTION8   21
#define STEXT_SLAVE_CONNECTION8    22
#define STEXT_ANALOG_CONNECTION01  23
#define STEXT_ANALOG_CONNECTION02  24
#define STEXT_ANALOG_CONNECTION03  25
#define STEXT_ANALOG_CONNECTION04  26
#define STEXT_ANALOG_CONNECTION11  27
#define STEXT_ANALOG_CONNECTION12  28
#define STEXT_ANALOG_CONNECTION13  29
#define STEXT_ANALOG_CONNECTION14  30
#define STEXT_ANALOG_CONNECTION21  31
#define STEXT_ANALOG_CONNECTION22  32
#define STEXT_ANALOG_CONNECTION23  33
#define STEXT_ANALOG_CONNECTION24  34
#define STEXT_ANALOG_CONNECTION31  35
#define STEXT_ANALOG_CONNECTION32  36
#define STEXT_ANALOG_CONNECTION33  37
#define STEXT_ANALOG_CONNECTION34  38

static TesterStatus* stateProto = NULL;  // Only used for compiler prototype.
static SequencerStatus* seqStateProto = NULL;  // Only used for compiler prototype.

#define SEQ_HS_STRUCT_OFFSET(HS_OFFSET)  \
    (char*) &(seqStateProto->HS_OFFSET) - (char*) seqStateProto + SEQSLOT * SLOT_SHADOW_SIZE,  

static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                units          valid          range         classification    sharedResource   offset
                                                                                                                                
    "DVM Initialized",  CX_PROPERTY_TYPE_BOOL   ,FALSE,FALSE,   0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.initialized)
    "DVM Connection",   CX_PROPERTY_TYPE_ENUM   , TRUE, TRUE,   STEXT_DVM_CONNECT,  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.connection)
    "DVM Cage",         CX_PROPERTY_TYPE_ENUM   , TRUE, TRUE,   STEXT_DVM_CAGE,     0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.cage)
    "DVM Mode",         CX_PROPERTY_TYPE_ENUM   , TRUE, TRUE,   STEXT_DVM_MODE,     0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.mode)
    "DVM Range",        CX_PROPERTY_TYPE_ENUM   , TRUE, TRUE,   STEXT_DVM_RANGE,    0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.range)
    "DVM Remote",       CX_PROPERTY_TYPE_BOOL   , TRUE, TRUE,   0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.remote)
    "DVM Last Mode",    CX_PROPERTY_TYPE_ENUM   , TRUE, TRUE,   STEXT_DVM_MODE,     0,             0,             0,            2,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.lastMode)
    "DVM Last Measure", CX_PROPERTY_TYPE_DOUBLE ,FALSE,FALSE,   0,                  PUNITS_DVM_MEASURE, 0,        0,            1,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.lastMeasure)
    "DVM Last Range",   CX_PROPERTY_TYPE_DOUBLE ,FALSE,FALSE,   0,                  PUNITS_DVM_MEASURE, 0,        0,            1,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.lastRange)
    "DVM Last Resolution", CX_PROPERTY_TYPE_DOUBLE ,FALSE,FALSE,0,                  PUNITS_DVM_MEASURE, 0,        0,            1,                      0x0,       HS_STRUCT_OFFSET (dvmStatus.lastResolution)

    "Cage 0 Analog 1",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_0][ABUS_LINE_1])
    "Cage 0 Analog 2",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_0][ABUS_LINE_2])
    "Cage 0 Analog 3",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_0][ABUS_LINE_3])
    "Cage 0 Analog 4",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_0][ABUS_LINE_4])
    "Cage 1 Analog 1",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_1][ABUS_LINE_1])
    "Cage 1 Analog 2",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_1][ABUS_LINE_2])
    "Cage 1 Analog 3",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_1][ABUS_LINE_3])
    "Cage 1 Analog 4",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_1][ABUS_LINE_4])
    "Cage 2 Analog 1",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_2][ABUS_LINE_1])
    "Cage 2 Analog 2",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_2][ABUS_LINE_2])
    "Cage 2 Analog 3",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_2][ABUS_LINE_3])
    "Cage 2 Analog 4",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_2][ABUS_LINE_4])
    "Cage 3 Analog 1",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_3][ABUS_LINE_1])
    "Cage 3 Analog 2",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_3][ABUS_LINE_2])
    "Cage 3 Analog 3",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_3][ABUS_LINE_3])
    "Cage 3 Analog 4",  CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageABusConnection[CAGE_3][ABUS_LINE_4])

    "Cage 0 Analog 1 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION01,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_0][ABUS_LINE_1])
    "Cage 0 Analog 2 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION02,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_0][ABUS_LINE_2])
    "Cage 0 Analog 3 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION03,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_0][ABUS_LINE_3])
    "Cage 0 Analog 4 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION04,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_0][ABUS_LINE_4])
    "Cage 1 Analog 1 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION11,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_1][ABUS_LINE_1])
    "Cage 1 Analog 2 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION12,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_1][ABUS_LINE_2])
    "Cage 1 Analog 3 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION13,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_1][ABUS_LINE_3])
    "Cage 1 Analog 4 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION14,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_1][ABUS_LINE_4])
    "Cage 2 Analog 1 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION21,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_2][ABUS_LINE_1])
    "Cage 2 Analog 2 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION22,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_2][ABUS_LINE_2])
    "Cage 2 Analog 3 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION23,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_2][ABUS_LINE_3])
    "Cage 2 Analog 4 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION24,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_2][ABUS_LINE_4])
    "Cage 3 Analog 1 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION31,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_3][ABUS_LINE_1])
    "Cage 3 Analog 2 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION32,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_3][ABUS_LINE_2])
    "Cage 3 Analog 3 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION33,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_3][ABUS_LINE_3])
    "Cage 3 Analog 4 Connections",CX_PROPERTY_TYPE_ENUM , TRUE, TRUE,  STEXT_ANALOG_CONNECTION34,0, 0,             0,            1,                     0x0,       HS_STRUCT_OFFSET (analogBusSet[CAGE_3][ABUS_LINE_4])

    "Cage 0 State",     CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_DVM_CAGE,     0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageId[CAGE_0])
    "Cage 1 State",     CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_DVM_CAGE,     0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageId[CAGE_1])
    "Cage 2 State",     CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_DVM_CAGE,     0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageId[CAGE_2])
    "Cage 3 State",     CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_DVM_CAGE,     0,             0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (interCageId[CAGE_3])

    "SyncBus Masters 1",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION1,0,        0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_1])
    "SyncBus Slaves 1" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION1,0,         0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_1])
    "SyncBus Masters 2",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION2,0,        0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_2])
    "SyncBus Slaves 2" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION2,0,         0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_2])
    "SyncBus Masters 3",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION3,0,        0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_3])
    "SyncBus Slaves 3" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION3,0,         0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_3])
    "SyncBus Masters 4",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION4,0,        0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_4])
    "SyncBus Slaves 4" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION4,0,         0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_4])
    "SyncBus Masters 5",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION5,0,        0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_5])
    "SyncBus Slaves 5" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION5,0,         0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_5])
    "SyncBus Masters 6",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION6,0,        0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_6])
    "SyncBus Slaves 6" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION6,0,         0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_6])
    "SyncBus Masters 7",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION7,0,        0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_7])
    "SyncBus Slaves 7" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION7,0,         0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_7])
    "SyncBus Masters 8",CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_MASTER_CONNECTION8,0,        0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusMasterSet [SYNCBUS_LINE_8])
    "SyncBus Slaves 8" ,CX_PROPERTY_TYPE_ENUM    , TRUE, TRUE,  STEXT_SLAVE_CONNECTION8,0,         0,             0,            1,                      0x0,       HS_STRUCT_OFFSET (syncBusSlaveSet  [SYNCBUS_LINE_8])

    "Sequencer Memory Free",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE, 0,               0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequencerFreeMemory)      

    "Sequence Handle 1",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[0].m_handle)
    "Sequence Length 1",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[0].m_length)
    "Sequence Name 1",  CX_PROPERTY_TYPE_STRING,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[0].m_name)  
    "Sequence Handle 2",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[1].m_handle)
    "Sequence Length 2",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[1].m_length)
    "Sequence Name 2",  CX_PROPERTY_TYPE_STRING,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[1].m_name)  
    "Sequence Handle 3",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[2].m_handle)
    "Sequence Length 3",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[2].m_length)
    "Sequence Name 3",  CX_PROPERTY_TYPE_STRING,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[2].m_name)  
    "Sequence Handle 4",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[3].m_handle)
    "Sequence Length 4",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[3].m_length)
    "Sequence Name 4",  CX_PROPERTY_TYPE_STRING,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[3].m_name)  
    "Sequence Handle 5",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[4].m_handle)
    "Sequence Length 5",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[4].m_length)
    "Sequence Name 5",  CX_PROPERTY_TYPE_STRING,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[4].m_name)  
    "Sequence Handle 6",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[5].m_handle)
    "Sequence Length 6",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[5].m_length)
    "Sequence Name 6",  CX_PROPERTY_TYPE_STRING,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[5].m_name)  
    "Sequence Handle 7",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[6].m_handle)
    "Sequence Length 7",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[6].m_length)
    "Sequence Name 7",  CX_PROPERTY_TYPE_STRING,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[6].m_name)  
    "Sequence Handle 8",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[7].m_handle)
    "Sequence Length 8",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[7].m_length)
    "Sequence Name 8",  CX_PROPERTY_TYPE_STRING,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[7].m_name)  
    "Sequence Handle 9",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[8].m_handle)
    "Sequence Length 9",CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[8].m_length)
    "Sequence Name 9",  CX_PROPERTY_TYPE_STRING,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[8].m_name)  
    "Sequence Handle 10",CX_PROPERTY_TYPE_INT32, FALSE, FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[9].m_handle)
    "Sequence Length 10",CX_PROPERTY_TYPE_INT32, FALSE, FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[9].m_length)
    "Sequence Name 10",  CX_PROPERTY_TYPE_STRING,FALSE, FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[9].m_name)  
    "Sequence Handle 11",CX_PROPERTY_TYPE_INT32, FALSE, FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[10].m_handle)
    "Sequence Length 11",CX_PROPERTY_TYPE_INT32, FALSE, FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[10].m_length)
    "Sequence Name 11",  CX_PROPERTY_TYPE_STRING,FALSE, FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[10].m_name)  
    "Sequence Handle 12",CX_PROPERTY_TYPE_INT32, FALSE, FALSE,  0,                  PUNITS_HEX32,  0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[11].m_handle)
    "Sequence Length 12",CX_PROPERTY_TYPE_INT32, FALSE, FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[11].m_length)
    "Sequence Name 12",  CX_PROPERTY_TYPE_STRING,FALSE, FALSE,  0,                  0,             0,             0,            1,                      0x0,       SEQ_HS_STRUCT_OFFSET (sequenceState[11].m_name)  
    ""                                                                                                                          
};

static CXOperationInfo operationTable [] = 
{// Name                type                        Data size
    "DVM Initialize",   CX_OPERATION_TYPE_NULL,     0,  FALSE,  
    "DVM Measure",      CX_OPERATION_TYPE_DOUBLE,   8,  TRUE,
    ""
};

static const char* connectionStrings[] =
{
    "Voltage",
    "Current",
    "Disconnected",
    NULL
};

static const char* cageStrings[] =
{
    "None",
    "Cage 0",
    "Cage 1",
    "Cage 2",
    "Cage 3",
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

static const char* dvmModeStrings[] =
{
    "Voltage",
    "Current",
    NULL
};

static const char* voltageRangeStrings[] =
{
    "  1 Volt",
    " 10 Volts",
    "100 Volts",
    NULL
};

static const char* currentRangeStrings[] =
{
    "0.01 Amp Slow",
    "0.01 Amp",
    "0.1  Amp",
    "1.0  Amp",
    NULL
};

static const char* analogStrings[] =
{
    "N/C",
    "Analog 1",
    "Analog 2",
    "Analog 3",
    "Analog 4",
    NULL
};

int TesterPropertySet::CageList (char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, cageStrings);
    char* place = text;
    int i;
    int count = 0;
    for (i = CAGE_1 ; i <= CAGE_4 ; i++)
    {
        UINT slot = SbaSlotFromCage ((SINGLE_CAGE) i);
        if (SbaGetTestHeadBoard(slot))
        {
            strcpy (place, cageStrings[i]);
            place += strlen (cageStrings[i]);
            *place++ = '\n';
            count++;
        }
    }
    *place = '\0';
    return count;
}

int TesterPropertySet::DVMRangeList (char* text)
{
    if (m_channelCount == 0)
        return WholeList(text, voltageRangeStrings);
    if (m_editState.dvmStatus.mode == SBA_DVM_MODE_CURRENT)
        return WholeList(text, currentRangeStrings);
    else
        return WholeList(text, voltageRangeStrings);
    return 0;
}

void TesterPropertySet::CreateSyncBusConnectionString (char* text, const SyncBusConnectionState& connection, BOOL master)
{
    if (connection.interCageSource == SYNC_SOURCE_SSBI)
        strcpy  (text, "Cpu Trigger");
    else if (connection.interCageSource == SYNC_SOURCE_CAGE)
        sprintf (text, "Cage %d", CageForSlot(connection.slot) - 1);
    else if (connection.interCageSource == SYNC_SOURCE_DUT)
    {
        if (master)
            sprintf (text, "DUT from Cage %d", CageForSlot(connection.slot) - 1);
        else
            strcpy  (text, "DUT");
    }
    else if (connection.interCageSource == SYNC_SOURCE_DUT_WITH_CLOCK)
    {
        if (master)
            sprintf (text, "DUT from Cage %d with clock", CageForSlot(connection.slot) - 1);
        else
            strcpy  (text, "DUT with clock");
    }
    else if (connection.interCageSource == SYNC_SOURCE_LINE)
        sprintf (text, "Sync Line %d from Cage %d", connection.interCageSyncBusLine + 1, CageForSlot(connection.slot) - 1);
    else if (connection.interCageSource == SYNC_SOURCE_INSTRUMENT)
    {
        if (strlen(connection.pinName) > 0)
            strncpy (text, connection.pinName, PIN_NAME_LENGTH);
        else
            sprintf (text, "%s %d %d", StiInstrumentConfig::GetBoardTypeString(connection.channelType), connection.slot, connection.channel);
    }
}

int TesterPropertySet::CreateSyncBusConnectionList(char* text, SYNCBUS_LINE line, BOOL master)
{
    if (m_channelCount == 0)
        return 0;
    char* place = text;
    char entry[128];
    int i;
    int count = 0;
    SyncBusConnectionState* syncBusState = m_editState.syncbusStatus[line].connectionStatus;
    for (i = 0 ; i < TRACKED_SYNC_CONNECTIONS ; i++)
    {
        if ((syncBusState[i].master && master) || (syncBusState[i].slave && ! master))
        {
            CreateSyncBusConnectionString (entry, syncBusState[i], master);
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

int TesterPropertySet::CreateSyncBusConnectionText(char* text, int item, SYNCBUS_LINE line, BOOL master)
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
                CreateSyncBusConnectionString (text, syncBusState[i], master);
            count++;
        }
    }
    return count;
}

int TesterPropertySet::TranslateSyncBusConnectionText(const char* text, SYNCBUS_LINE line, BOOL master)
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
            CreateSyncBusConnectionString (entry, syncBusState[i], master);
            if (strcmp (text, entry) == 0)
                return count;
            count++;
        }
    }
    return count;
}

void TesterPropertySet::CreateAnalogBusConnectionString (char* text, const AnalogBusConnectionState& connection)
{
    if (strlen(connection.pinName) > 0)
        strncpy (text, connection.pinName, PIN_NAME_LENGTH);
    else
        sprintf (text, "%s %d %d", StiInstrumentConfig::GetBoardTypeString(connection.channelType), connection.slot, connection.channel);
}

int TesterPropertySet::CreateAnalogBusConnectionList(char* text, int cage, ABUS_LINE line)
{
    if (m_channelCount == 0)
        return 0;
    char* place = text;
    char entry[128];
    int i;
    int count = 0;
    AnalogBusConnectionState* analogBusState = m_editState.analogBusStatus[cage][line].connectionStatus;
    for (i = 0 ; i < TRACKED_SYNC_CONNECTIONS ; i++)
    {
        if (analogBusState[i].channelType != TH_SLOT_EMPTY)
        {
            CreateAnalogBusConnectionString (entry, analogBusState[i]);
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

int TesterPropertySet::CreateAnalogBusConnectionText(char* text, int item, int cage, ABUS_LINE line)
{
    if (m_channelCount == 0)
        return 0;
    *text = '\0';
    int i;
    int count = 0;
    AnalogBusConnectionState* analogBusState = m_editState.analogBusStatus[cage][line].connectionStatus;
    for (i = 0 ; i < TRACKED_SYNC_CONNECTIONS ; i++)
    {
        if (analogBusState[i].channelType != TH_SLOT_EMPTY)
        {
            if (item == count)
                CreateAnalogBusConnectionString (text, analogBusState[i]);
            count++;
        }
    }
    return count;
}

int TesterPropertySet::TranslateAnalogBusConnectionText(const char* text, int cage, ABUS_LINE line)
{
    if (m_channelCount == 0)
        return 0;
    char entry[128];
    int i;
    int count = 0;
    AnalogBusConnectionState* analogBusState = m_editState.analogBusStatus[cage][line].connectionStatus;
    for (i = 0 ; i < TRACKED_SYNC_CONNECTIONS ; i++)
    {
        if (analogBusState[i].channelType != TH_SLOT_EMPTY)
        {
            CreateAnalogBusConnectionString (entry, analogBusState[i]);
            if (strcmp (text, entry) == 0)
                return count;
            count++;
        }
    }
    return count;
}

int TesterPropertySet::CreateSpecialText(char* text, int id)
{
    int count = -1;
    switch (id)
    {
    case STEXT_DVM_CONNECT:
        count = WholeList(text, connectionStrings);
        break;
    case STEXT_DVM_CAGE:
        count = CageList(text);
        break;
    case STEXT_DVM_MODE:
        count = WholeList(text, dvmModeStrings);
        break;
    case STEXT_DVM_RANGE:
        count = DVMRangeList (text);
        break;
    case STEXT_SYNCBUS_LINE:
        count = WholeList(text, syncbusStrings);
        break;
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
    case STEXT_ANALOG_CONNECTION01:
        count = CreateAnalogBusConnectionList(text, 0, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION02:
        count = CreateAnalogBusConnectionList(text, 0, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION03:
        count = CreateAnalogBusConnectionList(text, 0, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION04:
        count = CreateAnalogBusConnectionList(text, 0, ABUS_LINE_4);
        break;
    case STEXT_ANALOG_CONNECTION11:
        count = CreateAnalogBusConnectionList(text, 1, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION12:
        count = CreateAnalogBusConnectionList(text, 1, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION13:
        count = CreateAnalogBusConnectionList(text, 1, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION14:
        count = CreateAnalogBusConnectionList(text, 1, ABUS_LINE_4);
        break;
    case STEXT_ANALOG_CONNECTION21:
        count = CreateAnalogBusConnectionList(text, 2, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION22:
        count = CreateAnalogBusConnectionList(text, 2, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION23:
        count = CreateAnalogBusConnectionList(text, 2, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION24:
        count = CreateAnalogBusConnectionList(text, 2, ABUS_LINE_4);
        break;
    case STEXT_ANALOG_CONNECTION31:
        count = CreateAnalogBusConnectionList(text, 3, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION32:
        count = CreateAnalogBusConnectionList(text, 3, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION33:
        count = CreateAnalogBusConnectionList(text, 3, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION34:
        count = CreateAnalogBusConnectionList(text, 3, ABUS_LINE_4);
        break;
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    return count;
}

char* TesterPropertySet::GetSpecialDVMRangeText (char* text, int item)
{
    if (m_editState.dvmStatus.mode == SBA_DVM_MODE_CURRENT)
        return GetSpecialText(text, currentRangeStrings, item);
    else
        return GetSpecialText(text, voltageRangeStrings, item);
    return 0;
}

char* TesterPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    switch (id)
    {
    case STEXT_DVM_CONNECT:
        GetSpecialText(text, connectionStrings, item);
        break;
    case STEXT_DVM_CAGE:
        GetSpecialText(text, cageStrings, item);
        break;
    case STEXT_DVM_MODE:
        GetSpecialText(text, dvmModeStrings, item);
        break;
    case STEXT_DVM_RANGE:
        GetSpecialDVMRangeText(text, item);
        break;
    case STEXT_SYNCBUS_LINE:
        GetSpecialText(text, syncbusStrings, item);
        break;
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
    case STEXT_ANALOG_CONNECTION01:
        CreateAnalogBusConnectionText(text, item, 0, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION02:
        CreateAnalogBusConnectionText(text, item, 0, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION03:
        CreateAnalogBusConnectionText(text, item, 0, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION04:
        CreateAnalogBusConnectionText(text, item, 0, ABUS_LINE_4);
        break;
    case STEXT_ANALOG_CONNECTION11:
        CreateAnalogBusConnectionText(text, item, 1, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION12:
        CreateAnalogBusConnectionText(text, item, 1, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION13:
        CreateAnalogBusConnectionText(text, item, 1, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION14:
        CreateAnalogBusConnectionText(text, item, 1, ABUS_LINE_4);
        break;
    case STEXT_ANALOG_CONNECTION21:
        CreateAnalogBusConnectionText(text, item, 2, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION22:
        CreateAnalogBusConnectionText(text, item, 2, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION23:
        CreateAnalogBusConnectionText(text, item, 2, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION24:
        CreateAnalogBusConnectionText(text, item, 2, ABUS_LINE_4);
        break;
    case STEXT_ANALOG_CONNECTION31:
        CreateAnalogBusConnectionText(text, item, 3, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION32:
        CreateAnalogBusConnectionText(text, item, 3, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION33:
        CreateAnalogBusConnectionText(text, item, 3, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION34:
        CreateAnalogBusConnectionText(text, item, 3, ABUS_LINE_4);
        break;
    }
    return text;
}

int TesterPropertySet::EvaluateSpecialDVMRangeText (const char* text)
{
    if (m_editState.dvmStatus.mode == SBA_DVM_MODE_CURRENT)
        return TranslateSpecialText(text, currentRangeStrings);
    else
        return TranslateSpecialText(text, voltageRangeStrings);
    return 0;
}

int TesterPropertySet::EvaluateSpecialText(const char* text, int id)
{
    int item = -1;
    switch (id)
    {
    case STEXT_DVM_CONNECT:
        item = TranslateSpecialText(text, connectionStrings);
        break;
    case STEXT_DVM_CAGE:
        item = TranslateSpecialText(text, cageStrings);
        break;
    case STEXT_DVM_MODE:
        item = TranslateSpecialText(text, dvmModeStrings);
        break;
    case STEXT_DVM_RANGE:
        item = EvaluateSpecialDVMRangeText(text);
        break;
    case STEXT_SYNCBUS_LINE:
        item = TranslateSpecialText(text, syncbusStrings);
        break;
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
    case STEXT_ANALOG_CONNECTION01:
        item = TranslateAnalogBusConnectionText(text, 0, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION02:
        item = TranslateAnalogBusConnectionText(text, 0, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION03:
        item = TranslateAnalogBusConnectionText(text, 0, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION04:
        item = TranslateAnalogBusConnectionText(text, 0, ABUS_LINE_4);
        break;
    case STEXT_ANALOG_CONNECTION11:
        item = TranslateAnalogBusConnectionText(text, 1, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION12:
        item = TranslateAnalogBusConnectionText(text, 1, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION13:
        item = TranslateAnalogBusConnectionText(text, 1, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION14:
        item = TranslateAnalogBusConnectionText(text, 1, ABUS_LINE_4);
        break;
    case STEXT_ANALOG_CONNECTION21:
        item = TranslateAnalogBusConnectionText(text, 2, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION22:
        item = TranslateAnalogBusConnectionText(text, 2, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION23:
        item = TranslateAnalogBusConnectionText(text, 2, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION24:
        item = TranslateAnalogBusConnectionText(text, 2, ABUS_LINE_4);
        break;
    case STEXT_ANALOG_CONNECTION31:
        item = TranslateAnalogBusConnectionText(text, 3, ABUS_LINE_1);
        break;
    case STEXT_ANALOG_CONNECTION32:
        item = TranslateAnalogBusConnectionText(text, 3, ABUS_LINE_2);
        break;
    case STEXT_ANALOG_CONNECTION33:
        item = TranslateAnalogBusConnectionText(text, 3, ABUS_LINE_3);
        break;
    case STEXT_ANALOG_CONNECTION34:
        item = TranslateAnalogBusConnectionText(text, 3, ABUS_LINE_4);
        break;
    }
    return item;
}

STI_UNITS TesterPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_DVM_MEASURE:
        if (m_editState.dvmStatus.lastMode == SBA_DVM_MODE_CURRENT)
            units = U_A;
        else
            units = U_V;
		break;
    case PUNITS_HEX32:
        units = U_HEX32;
        break;
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

BOOL TesterPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    StiTesterBoard* board;
    ReleaseStates ();
    m_hardwareStates = new TesterStatus* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = SbbGetTestHeadBoard(slots[i]);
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

BOOL TesterPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL TesterPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* TesterPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* TesterPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* TesterPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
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

BOOL TesterPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* TesterPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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

void TesterPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void TesterPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void TesterPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void TesterPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void TesterPropertySet::TestEditState()
{
    TesterTestAndUpdateState (m_editState);
}

void TesterPropertySet::GotoEditState()
{
    TesterGotoStoredState (m_editState);
}

void TesterPropertySet::GotoStoredState()
{
    TesterGotoStoredState (m_storedState);
}

CXPropertyInfo* TesterPropertySet::LookupInfo (const char* propertyName)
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

CXProperty TesterPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty TesterPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL TesterPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL TesterPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT TesterPropertySet::GetPropertyIndex(const char* propertyName)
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

#define METER_BOX 22
void TesterPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    double* doubleData = (double*) data;
    switch (operationIndex)
    {
    case 0:
        Gpib0Init();
        MeterManBoxInit(METER_BOX);
        break;
    case 1:
        const DVMState& dvmStatus = m_editState.dvmStatus;
        if (dvmStatus.mode == SBA_DVM_MODE_VOLTAGE)
            MeterManMeasureVoltage(METER_BOX, dvmStatus.range);
        else if (dvmStatus.mode == SBA_DVM_MODE_CURRENT)
            MeterManMeasureCurrent(METER_BOX, dvmStatus.range);
        if (dvmStatus.remote == FALSE)
            MeterManBoxClear (METER_BOX);
        break;
    }
}

void TesterPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* TesterPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = CXPropertySet::GetUnits(display, 0);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT TesterPropertySet::GetOperationIndex(const char* operationName)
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

const char* TesterPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* TesterPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT TesterPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int TesterPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Measure Samples").GetIntValue();
    return sampleCount;
}

CX_OPERATION_TYPE TesterPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL TesterPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

TesterPropertySet::TesterPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo))  - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;
}

// Copy and assignment are not allowed.
//TesterPropertySet::TesterPropertySet (const TesterPropertySet& source)
//{
//    *this = source;
//}

//TesterPropertySet& TesterPropertySet::operator = (const TesterPropertySet& source)
//{
//    return *this;
//}

void TesterPropertySet::ReleaseStates ()
{
    if (m_hardwareStates) delete [] m_hardwareStates;
    if ( m_slots ) 	  	  delete [] m_slots;
    if ( m_channels ) 	  delete [] m_channels;

    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
}
TesterPropertySet::~TesterPropertySet ()
{
    ReleaseStates ();
}
