///////////////////////////////////////////////////////////////////
// Name:          ModDemodTrigger.cpp
// Purpose:       Rf Trigger Control Interface
// Author:        James Kondel
// Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 6, 2014   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodTrigger.h"
#include "stdio.h"

namespace UTL {
    namespace APPS {

RfTriggerSource NO_RF_TRIGGER_SOURCE;

RfTriggerSource::RfTriggerSource() { SetTriggerType(RF_TRIGGER_SOURCE_NONE); }

void RfTriggerSource::ExecAfterPrepare()
{
    // nothing to connect;
}
void RfTriggerSource::ExecBeforeMeasurePrepare(const PinM &pin)
{

    // Nothing to dooo
}
void RfTriggerSource::ExecBeforeSourcePrepare(const PinM &pin)
{

    // Nothing to dooo....except for this?
    RF.DisconnectTrigger(pin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
}
void RfTriggerSource::ExecAfterMeasurePrepare(const PinM &pin)
{

    // Nothing to dooo
}
void RfTriggerSource::ExecAfterSourcePrepare(const PinM &pin)
{

    // Nothing to dooo
}
RfTriggerSourceType RfTriggerSource::GetTriggerType() { return (m_type); }
void                RfTriggerSource::SetTriggerType(const RfTriggerSourceType &type) { m_type = type; }
void                RfTriggerSource::Disconnect(const PinM &rfPin) {}
///////////////////////////////
// Digital Pin Trigger
///////////////////////////////

DigitalPinTriggerSource::DigitalPinTriggerSource(const PinM &digitalTriggerPin, const StringS &syncReference)
{
    SetTriggerType(RF_TRIGGER_SOURCE_DIGITAL_PIN);
    m_comparatorPath = DIGITAL_CMP_VOH;
    m_edge           = EDGE_RISING;
    m_triggerMode    = DIGITAL_TRIGGER_EDGE;

    m_digitalTriggerPin = digitalTriggerPin;
    m_syncRefString     = syncReference;

    m_SyncRefConnected = false;
}

void DigitalPinTriggerSource::SetComparatorPath(const DigitalCmpPathS &path) { m_comparatorPath = path; }
void DigitalPinTriggerSource::SetTriggerMode(const EdgeTypeS &edge, const DigitalTriggerModeS &triggerMode)
{
    m_edge        = edge;
    m_triggerMode = triggerMode;
}

void DigitalPinTriggerSource::ExecAfterPrepare()
{

    SitesContext cxt(SELECTED_SITES_TYPE);
    // if(!m_SyncRefConnected)
    // {
    //  printf("Cpnnecting\n");
    DIGITAL.ConnectSyncRefTrigger(m_syncRefString, m_digitalTriggerPin, m_comparatorPath, m_edge,
                                  m_triggerMode); // needed for pin based trigger
                                                  //  m_SyncRefConnected = true;
                                                  //  }
}
void DigitalPinTriggerSource::ExecBeforeMeasurePrepare(const PinM &pin)
{
    SitesContext cxt(SELECTED_SITES_TYPE);
    DIGITAL.Disconnect(m_digitalTriggerPin, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetVihVil(m_digitalTriggerPin, 1.7, 0.0);
    DIGITAL.SetDriveMode(m_digitalTriggerPin, DIGITAL_DRV_MODE_LOW);
    DIGITAL.SetDriveMode(m_digitalTriggerPin, DIGITAL_DRV_MODE_PATTERN);
    // DIGITAL.DisconnectSyncRefs();

    RF.ConnectTrigger(pin, DSP_TRIGGER_START, m_syncRefString, DSP_TRIGGER_RISING);
}
void DigitalPinTriggerSource::ExecBeforeSourcePrepare(const PinM &rfPin)
{
    DIGITAL.Disconnect(m_digitalTriggerPin, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetVihVil(m_digitalTriggerPin, 1.7, 0.0);
    DIGITAL.SetDriveMode(m_digitalTriggerPin, DIGITAL_DRV_MODE_LOW);
    DIGITAL.SetDriveMode(m_digitalTriggerPin, DIGITAL_DRV_MODE_PATTERN);
    // DIGITAL.DisconnectSyncRefs();

    // RF.ConnectTrigger	(rfPin, DSP_TRIGGER_START, m_syncRefString,
    // DSP_TRIGGER_ANY_EDGE, RF_TONE_1);
    RF.ConnectTrigger(rfPin, DSP_TRIGGER_START, m_syncRefString, RF_MODULATION_I_Q, RF_TONE_1);
}

//////////////////////////////
// CPU Trigger
//////////////////////////////
CpuTriggerSource::CpuTriggerSource(const PinM &syncTriggerPin, const StringS &syncReference)
{

    m_syncTriggerPin = syncTriggerPin;
    m_syncRefString  = syncReference;

    SetTriggerType(RF_TRIGGER_SOURCE_CPU);
}
void CpuTriggerSource::ExecAfterPrepare()
{
    SYS.ConnectSyncRef(m_syncTriggerPin, m_syncRefString, SYNC_REF_SOURCE_CPU);
}

void CpuTriggerSource::SetSyncReference(const StringS &syncReference) { m_syncRefString = syncReference; }
void CpuTriggerSource::SetTriggerPin(const PinM &syncTriggerPin) { m_syncTriggerPin = syncTriggerPin; }
void CpuTriggerSource::Generate() { SYS.GenerateTrigger(m_syncTriggerPin); }
void CpuTriggerSource::ExecBeforeMeasurePrepare(const PinM &rfPin)
{
    RF.ConnectTrigger(rfPin, DSP_TRIGGER_START, m_syncRefString);
}
void CpuTriggerSource::ExecBeforeSourcePrepare(const PinM &rfPin)
{
    RF.ConnectTrigger(rfPin, DSP_TRIGGER_START, m_syncRefString, DSP_TRIGGER_ANY_EDGE, RF_TONE_1);
}
void CpuTriggerSource::Disconnect(const PinM &rfPin)
{
    //  RF.DisconnectTrigger( rfPin , DSP_TRIGGER_START, RF_MODULATION_I_Q,
    //  RF_TONE_1);  //Not sure if I want this here??
    // RF.DisconnectTrigger(rfPin, DSP_TRIGGER_START);
}

//////////////////////////////
// Generic System Trigger
//////////////////////////////
SystemTriggerSource::SystemTriggerSource(const PinM &syncTriggerPin, const StringS &syncReference,
                                         const SyncRefSourceTypeS &syncRefSourceType)
{

    m_syncTriggerPin = syncTriggerPin;
    m_syncRefString  = syncReference;
    SetSyncRefSourceType(syncRefSourceType);
}
void SystemTriggerSource::ExecAfterPrepare()
{
    if (m_syncTriggerPin != UTL_VOID && m_syncRefString != "")
        SYS.ConnectSyncRef(m_syncTriggerPin, m_syncRefString, m_syncRefSourceType);
}

void SystemTriggerSource::SetSyncReference(const StringS &syncReference) { m_syncRefString = syncReference; }
void SystemTriggerSource::SetTriggerPin(const PinM &syncTriggerPin) { m_syncTriggerPin = syncTriggerPin; }
void SystemTriggerSource::SetSyncRefSourceType(const SyncRefSourceTypeS &syncRefSourceType)
{
    m_syncRefSourceType = syncRefSourceType;

    if (m_syncRefSourceType == SYNC_REF_SOURCE_SEQUENCE)
        SetTriggerType(RF_TRIGGER_SEQ);
    else
        SetTriggerType(RF_TRIGGER_SOURCE_CPU);
}
void SystemTriggerSource::Generate()
{
    if (m_syncTriggerPin != UTL_VOID && m_syncRefString != "")
        SYS.GenerateTrigger(m_syncTriggerPin);
}
void SystemTriggerSource::ExecBeforeMeasurePrepare(const PinM &rfPin)
{
    if (m_syncTriggerPin != UTL_VOID && m_syncRefString != "")
        RF.ConnectTrigger(rfPin, DSP_TRIGGER_START, m_syncRefString);
}
void SystemTriggerSource::ExecBeforeSourcePrepare(const PinM &rfPin)
{
    if (m_syncTriggerPin != UTL_VOID && m_syncRefString != "")
        RF.ConnectTrigger(rfPin, DSP_TRIGGER_START, m_syncRefString, DSP_TRIGGER_ANY_EDGE, RF_TONE_1);
}
void SystemTriggerSource::DisconnectMeasureTrigger(const PinM &msrPin)
{
    if (m_syncTriggerPin != UTL_VOID && m_syncRefString != "")
    {
        RF.DisconnectTrigger(msrPin, DSP_TRIGGER_START);
    }
}
void SystemTriggerSource::DisconnectSourceTrigger(const PinM &srcPin)
{
    if (m_syncTriggerPin != UTL_VOID && m_syncRefString != "")
    {
        RF.DisconnectTrigger(srcPin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
    }
}

///////////////////////
// Envelope Trigger
///////////////////////
EnvelopeTriggerSource::EnvelopeTriggerSource(const FloatM &rfTriggerLevel, const FloatS &filterPeriod,
                                             const FloatM &triggerDelay, const RfTriggerEdgeMode &triggerEdge)
{
    m_rfTriggerLevel = rfTriggerLevel;
    m_filterPeriod   = filterPeriod;
    m_triggerDelay   = triggerDelay;
    m_triggerEdge    = triggerEdge;
    m_pin            = UTL_VOID;

    SetTriggerType(RF_TRIGGER_SOURCE_ENVELOPE);
}
void EnvelopeTriggerSource::ExecBeforeMeasurePrepare(const PinM &pin)
{
    m_pin = pin;

    RF.ConnectTrigger(pin, DSP_TRIGGER_ENVELOPE_DETECTOR);

    DSPTriggerEventS trig = DSP_TRIGGER_RISING;
    if (m_triggerEdge == RF_FALLING_EDGE)
        trig = DSP_TRIGGER_FALLING;

    RF.SetEnvelopeTriggerLevel(pin, m_rfTriggerLevel, m_filterPeriod, trig, false);
    RF.SetTriggerDelay(pin, DSP_TRIGGER_ENVELOPE_DETECTOR, m_triggerDelay);
}
EnvelopeTriggerSource::~EnvelopeTriggerSource()
{

    Disconnect(); // Disconnect when out of scope
}

void EnvelopeTriggerSource::Disconnect()
{
    if (m_pin != UTL_VOID)
    {

        RF.DisconnectTrigger(m_pin, DSP_TRIGGER_ENVELOPE_DETECTOR);
    }
}

    }; // namespace APPS
};     // namespace UTL         
