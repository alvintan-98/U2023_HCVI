/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// OVI api level for StepTech OEM system.
//
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "MeterMan.h"
#include "MeterManIDriver.h"


// Required base class overrides.
STISTATUS StiMeterMan::Write(UINT box, const char* gpibCommand) {
    STISTATUS status = ::MeterManWrite(box, gpibCommand);
    return status;
}

STISTATUS StiMeterMan::Read(UINT box, char* gpibCommand, int length) {
    STISTATUS status = ::MeterManRead(box, gpibCommand, length);
    return status;
}

STISTATUS StiMeterMan::FindDevice(UINT box) {
    STISTATUS status = MeterManFindDevice(box);
    return status;
}

STISTATUS StiMeterMan::BoxInit(UINT box) {
    STISTATUS status = MeterManBoxInit(box);
    return status;
}

STISTATUS StiMeterMan::BoxClear(UINT slot) {
    STISTATUS status = MeterManBoxClear(slot);
    return status;
}

BOOL StiMeterMan::IsDevice(UINT box) {
    return MeterManIsDevice(box);
}

BOOL StiMeterMan::IsThis(UINT box) {
    return IsDevice(box);
}


double StiMeterMan::MeasureCurrentDC34401A(UINT box, double range, double resolution) {
    return MeterManMeasureCurrentDC34401A(box, range, resolution);
}

double StiMeterMan::MeasureVoltageDC34401A(UINT box, double range, double resolution) {
    return MeterManMeasureVoltageDC34401A(box, range, resolution);
}


STISTATUS  StiMeterMan::ZeroPowerMeter( UINT box,  const char* sn){
    return MeterManZeroPowerMeter(box, sn);
}

double  StiMeterMan::MeasureDbm( UINT box, double freq, double level){
    return MeterManMeasureDbm(box, freq, level);
}


void  StiMeterMan::InitiateMeasureDbm( UINT box, const char* sn, double freq, double level){
    MeterManInitiateMeasureDbm2(box, sn, freq, level);
}

double  StiMeterMan::ReadMeasureDbm( UINT box, const char* sn){
    return MeterManReadMeasureDbm2(box, sn);
}

double StiMeterMan::MeasureDbmURV5(UINT box, double freq, double level) {
    return MeterManMeasureDbmURV5(box, freq, level);
}

BOOL StiMeterMan::RearTerminalsConnected34401A(UINT box) {
    return MeterManRearTerminalsConnected34401A(box);
}

BOOL StiMeterMan::IsDC34401A(UINT box) {
     return MeterManIsDC34401A(box);
}

BOOL StiMeterMan::Is3458A(UINT box) {
    return MeterManIs3458A(box);
}

BOOL StiMeterMan::Configure3458AVoltageDC(UINT box, double rngV,BOOL doReset, double nplc, int displayDigits) {
    return MeterManConfigure3458AVoltageDC( box,  rngV, doReset, nplc, displayDigits);
}


double StiMeterMan::Measure3458A(UINT box) {
    return MeterManMeasure3458A(box);
}

BOOL StiMeterMan::SetCalibrationStr3458A(UINT box, const char* calStr) {
    return MeterManSetCalibrationStr3458A(box, calStr);
}


double StiMeterMan::GetInternalTemperature3458A(UINT box) {
    return MeterManGetInternalTemperature3458A(box);
}

BOOL StiMeterMan::RearTerminalsConnected3458A(UINT box) {
    return MeterManRearTerminalsConnected3458A(box);
}

BOOL StiMeterMan::RearTerminalsConnected(UINT box) {
    return MeterManRearTerminalsConnected(box);
}

