/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (Connect properties)               *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once

#include "UnisonDriver.h"
#include "dev/UTLDriverSupport.h"

//lint -esym(1712, VIS72_VI_CONNECT_SETUP)
//lint -esym(1712, VIS72_VI_TRIGGER_CONNECT)
//lint -esym(1712, VIS72_VI_ABUS_CONNECT_QUERY)
//lint -esym(1712, VIS72_VI_ABUS_CONNECT_SETUP)
//lint -esym(1712, VIS72_VI_CONNECT_PATH)
//lint -esym(1712, VIS72_VI_HS_CONNECT_MODE)
//lint -esym(1712, VIS72_VI_LS_CONNECT_MODE)
//lint -esym(1712, VIS72_VI_SWITCH_MODE)
//lint -esym(1712, VIS72_VI_GATE_STATE)
//lint -esym(1712, VIS72_VI_TRIGGER_STATUS)
//lint -esym(1712, VIS72_VI_TRIGGER_SYNCREF)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Connect Structured properties

//forward declaration
class VIS72_VI_ADMIN;
class VIS72_VI_CONNECT_PATH;
class VIS72_VI_HS_CONNECT_MODE;
class VIS72_VI_GATE_STATE;
class VIS73_VI_PR_FORCE_MODE;
class VIS72_VI_PR_FORCE_MODE;
class VIS72_VI_GATE_BACKUP;
class VIS72_VI_COMPENSATIONV_CLOAD;
class VIS72_VI_COMPENSATIONV_TYPE;
class VIS72_VI_MEASURE_IRANGE;
class VIS72_VI_VFORCE;
class VIS72_VI_TRIGGER_SYNCREF;

class VIS72_VI_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Disconnect (const utl_IPinML& pins, const UTL_VI_CONNECT_STRUCT st);
    void Connect (const utl_IPinML& pins, const UTL_VI_CONNECT_STRUCT st);

    // methods are public for access by PrCFM
    void ConnectInternal (UTL_SERIALIZER_PHX_ITER &iter);
    void DisconnectInternal (UTL_SERIALIZER_PHX_ITER &iter);
    bool CheckValues_Connect(const utl_IPinMLIter& pinItr, int connectMode, int connectPath, int& gate_state, int& gate_backup_state, bool& gate_changed, bool& gate_backup_changed);
    bool CheckValues_Disconnect(int instance, int& gate_state, bool& gate_changed);
    void setPropertiesAndCriteria(VIS72_VI_CONNECT_PATH* prConnectPath,
                                  VIS72_VI_HS_CONNECT_MODE* prHSConnectMode,
                                  UTL_PROPERTY* prLSConnectMode,
                                  VIS72_VI_GATE_STATE* prGateState,
                                  VIS72_VI_PR_FORCE_MODE* prForceMode,
                                  VIS72_VI_GATE_BACKUP* prGateBackup,
                                  UTL_PROPERTY* prNumSlaves,
                                  VIS72_VI_COMPENSATIONV_CLOAD* prCompensationVCLoad,
                                  VIS72_VI_COMPENSATIONV_TYPE* prCompensationVType,
                                  VIS72_VI_MEASURE_IRANGE* prMeasureIRange,
                                  VIS72_VI_VFORCE* prVForce);

private:
    void ConnectDZ (const utl_IPinML& pins, const UTL_VI_CONNECT_STRUCT st);
    void ConnectDps (UTL_SERIALIZER_PHX_ITER& iter, int numSlaves);
    void ConnectPcl (UTL_SERIALIZER_PHX_ITER& iter, int numSlaves);
    bool CheckPclShare (int instance);
    void initCriteria();

    UTL_SERIALIZE_CRITERIA CriteriaConnect;     //Criteria object
    UTL_SERIALIZE_CRITERIA CriteriaConnectDZ;   //Criteria object
    UTL_SERIALIZE_CRITERIA CriteriaDisconnect;  //Criteria object
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();

    // Criteria IDs in the scope of the connect voltage setup property class:
    enum CRITERIA_ID_CONNECT
    {
        CRITERIA_ID_CONNECT_CONNECT_PATH,     // VI_TO_DUT or VI_DISCONNECTED
        CRITERIA_ID_CONNECT_HS_CONNECT_MODE,  // High Sense connect mode
        CRITERIA_ID_CONNECT_HS_CONNECT_MODE_CACHE,
        CRITERIA_ID_CONNECT_GATE_STATE,       // Gate state
        CRITERIA_ID_CONNECT_GATE_STATE_CACHE,
        CRITERIA_ID_CONNECT_GATE_BACKUP,      // Gate backup state
        CRITERIA_ID_CONNECT_FORCE_MODE,       // The used force mode
        CRITERIA_ID_CONNECT_NUM_SLAVES,       // Number of slaves connected
    };
    
    enum CRITERIA_ID_CONNECT_DZ
    {
        CRITERIA_ID_CONNECT_DZ_LS_CONNECT_MODE,  // Low Sense connect mode
        CRITERIA_ID_CONNECT_DZ_NUM_SLAVES,       // Number of slaves connected
    };

    enum CRITERIA_ID_DISCONNECT
    {
        CRITERIA_ID_DISCONNECT_CONNECT_PATH,     // VI_TO_DUT or VI_DISCONNECTED
        CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE,  // High Sense connect mode
        CRITERIA_ID_DISCONNECT_HS_CONNECT_MODE_CACHE,
        CRITERIA_ID_DISCONNECT_LS_CONNECT_MODE,  // Low Sense connect mode
        CRITERIA_ID_DISCONNECT_FORCE_MODE,       // The used force mode
        CRITERIA_ID_DISCONNECT_NUM_SLAVES,       // Number of slaves connected
        CRITERIA_ID_DISCONNECT_GATE_STATE,        // Gate state
        CRITERIA_ID_DISCONNECT_GATE_STATE_CACHE
    };

    VIS72_VI_CONNECT_PATH* PrConnectPath;
    VIS72_VI_HS_CONNECT_MODE* PrHSConnectMode;
    UTL_PROPERTY* PrLSConnectMode;
    VIS72_VI_GATE_STATE* PrGateState;
    VIS72_VI_PR_FORCE_MODE* PrForceMode;
    VIS72_VI_GATE_BACKUP* PrGateBackup;
    UTL_PROPERTY* PrNumSlaves;
    VIS72_VI_COMPENSATIONV_CLOAD* PrCompensationVCLoad;
    VIS72_VI_COMPENSATIONV_TYPE* PrCompensationVType;
    VIS72_VI_MEASURE_IRANGE* PrMeasureIRange;
    VIS72_VI_VFORCE* PrVForce;
};

class VIS72_VI_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_TRIGGER_CONNECT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void setPropertiesAndCriteria(UTL_PROPERTY* prSourceTrigStatusStart,
                                  UTL_PROPERTY* prSourceTrigStatusStep,
                                  UTL_PROPERTY* prMeasureTrigStatusStart,
                                  UTL_PROPERTY* prMeasureTrigStatusStep,
                                  UTL_PROPERTY* prNumSlaves,
                                  VIS72_VI_TRIGGER_SYNCREF* prMeasureTrigSyncRefStart,
                                  VIS72_VI_TRIGGER_SYNCREF* prMeasureTrigSyncRefStep,
                                  VIS72_VI_TRIGGER_SYNCREF* prSourceTrigSyncRefStart,
                                  VIS72_VI_TRIGGER_SYNCREF* prSourceTrigSyncRefStep);

private:
    UTL_SERIALIZE_CRITERIA m_CriteriaTriggerConnectSource; //Criteria object source
    UTL_SERIALIZE_CRITERIA m_CriteriaTriggerDisconnectSource; //Criteria object disconnect source
    UTL_SERIALIZE_CRITERIA m_CriteriaTriggerConnectMeasure; //Criteria object measure
    UTL_SERIALIZE_CRITERIA m_CriteriaTriggerDisconnectMeasure; //Criteria object disconnect measure
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();

    void initCriteria();

    // Criteria IDs in the scope of the connect voltage setup property class:
    enum CRITERIA_ID_TRIGGER_CONNECT_MEASURE
    {
        CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START,    // Status start
        CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_START_CACHE,
        CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP,     // Status stop
        CRITERIA_ID_TRIGGER_CONNECT_MEASURE_STATUS_STEP_CACHE,
        CRITERIA_ID_TRIGGER_CONNECT_MEASURE_NUM_SLAVES,      // Number of slaves
        CRITERIA_ID_TRIGGER_CONNECT_MEASURE_EVENT_NO         // Event Number
    };
    enum CRITERIA_ID_TRIGGER_CONNECT_SOURCE
    {
        CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START,    // Status start
        CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_START_CACHE,
        CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP,     // Status stop
        CRITERIA_ID_TRIGGER_CONNECT_SOURCE_STATUS_STEP_CACHE,
        CRITERIA_ID_TRIGGER_CONNECT_SOURCE_EVENT_NO         // Event Number
    };

    UTL_PROPERTY* PrSourceTrigStatusStart;
    UTL_PROPERTY* PrSourceTrigStatusStep;
    UTL_PROPERTY* PrMeasureTrigStatusStart;
    UTL_PROPERTY* PrMeasureTrigStatusStep;
    UTL_PROPERTY* PrNumSlaves;
    VIS72_VI_TRIGGER_SYNCREF* PrMeasureTrigSyncRefStart;
    VIS72_VI_TRIGGER_SYNCREF* PrMeasureTrigSyncRefStep;
    VIS72_VI_TRIGGER_SYNCREF* PrSourceTrigSyncRefStart;
    VIS72_VI_TRIGGER_SYNCREF* PrSourceTrigSyncRefStep;
};

class VIS72_VI_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_ABUS_CONNECT_QUERY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

class VIS72_VI_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    VIS72_VI_ABUS_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void setProperties(VIS72_VI_PR_FORCE_MODE* prForceMode,
                       VIS72_VI_GATE_STATE* prGateState,
                       VIS72_VI_HS_CONNECT_MODE* prHSConnectMode,
                       VIS72_VI_CONNECT_PATH* prConnectPath);

private:
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();
    VIS72_VI_PR_FORCE_MODE* PrForceMode;
    VIS72_VI_GATE_STATE* PrGateState;
    VIS72_VI_HS_CONNECT_MODE* PrHSConnectMode;
    VIS72_VI_CONNECT_PATH* PrConnectPath;
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Connect Individual properties

class VIS72_VI_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>
{
public:
    VIS72_VI_CONNECT_PATH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

// High Sense Connect Mode
class VIS72_VI_HS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>
{
public:
    VIS72_VI_HS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

// Low Sense Connect Mode
class VIS72_VI_LS_CONNECT_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE>
{
public:
    VIS72_VI_LS_CONNECT_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

class VIS72_VI_SWITCH_MODE: public UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE>
{
public:
    VIS72_VI_SWITCH_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void SetCache(const int instance, const VI_SWITCH_MODE value);
    virtual void SetCache(const utl_IPinML& pins, const EnumM1D<VI_SWITCH_MODE>& values);
};

class VIS72_VI_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>
{
public:
    VIS72_VI_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin);
    virtual void Write( const utl_IPinML &pins, const VIGateStateM1D &gateState );

    void GateOnDpsGanged (UTL_SERIALIZER_PHX_ITER& iter, int numSlaves);
    void GateOffDpsGanged (UTL_SERIALIZER_PHX_ITER& iter, int numSlaves, int gateState);

    // methods are public for access by PrCFM
    bool WriteGateStateInternal(UTL_SERIALIZER_PHX_ITER &iter, bool isSeqRecording, bool isSim, double &settlingTime);
    void setPropertiesAndCriteria(VIS72_VI_PR_FORCE_MODE* prForceMode,
                                  UTL_PROPERTY* prNumSlaves,
                                  UTL_PROPERTY* prVForce,
                                  UTL_PROPERTY* prHSConnectMode,
                                  UTL_PROPERTY* prConnectPath,
                                  UTL_PROPERTY* prMeasureIRange,
                                  VIS72_VI_COMPENSATIONV_CLOAD* prCompensationVCLoad,
                                  VIS72_VI_COMPENSATIONV_TYPE* prCompensationVType);

private:

    UTL_SERIALIZE_CRITERIA CriteriaGate;    //Criteria object
    VIS72_VI_ADMIN*        m_pAdmin;            //pointer to admin
    VIS72_VI_ADMIN*        GetAdmin();

    void initCriteria();

    // Criteria IDs in the scope of the connect voltage setup property class:
    enum CRITERIA_ID_GATE
    {
        CRITERIA_ID_GATE_GATE_STATE,    //
        CRITERIA_ID_GATE_GATE_STATE_CACHE,
        CRITERIA_ID_GATE_FORCE_MODE,    // The used force mode
        CRITERIA_ID_GATE_NUM_SLAVES,    // Number of slaves connected
        CRITERIA_ID_GATE_FORCE_VALUE,   // The used forced value
        CRITERIA_ID_GATE_HS_CONNECT_MODE,// High Sense connect mode
        CRITERIA_ID_GATE_CONNECT_PATH,  // Connect path
        CRITERIA_ID_GATE_MEASURE_IRANGE // Measure I Range
    };

    VIS72_VI_PR_FORCE_MODE* PrForceMode;
    UTL_PROPERTY* PrNumSlaves;
    UTL_PROPERTY* PrVForce;
    UTL_PROPERTY* PrHSConnectMode;
    UTL_PROPERTY* PrConnectPath;
    UTL_PROPERTY* PrMeasureIRange;
    VIS72_VI_COMPENSATIONV_CLOAD* PrCompensationVCLoad;
    VIS72_VI_COMPENSATIONV_TYPE* PrCompensationVType;
};

class VIS72_VI_TRIGGER_STATUS: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    VIS72_VI_TRIGGER_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    virtual void Write( const utl_IPinML &pins, const ConnectStateM1D &connectState );
};

class VIS72_VI_TRIGGER_SYNCREF: public UTL_PROPERTY_STRING_PM1D
{
public:
    VIS72_VI_TRIGGER_SYNCREF (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Conect Internal properties


class VIS72_VI_GATE_BACKUP: public UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>
{
public:
    VIS72_VI_GATE_BACKUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
};
