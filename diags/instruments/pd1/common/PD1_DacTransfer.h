#pragma once

/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// File:        PD1_DacTransfer.h
//
// History:     10/27/2014 Anthony Thongkham  Rev. 1.0  Created
//
// Description:  
// This file contains some of the common functions between check,cal and verify
// 
#include "dev/DcvTaskBase.h"
#include "genericDlog.h"
//#include "common/MPTDiagUtil.h"
//class TornadoDcvUtil;
class utl_IPinML;
class DcvMeter;

double const METER_RANGE_100MV (0.100);
double const METER_RANGE_10V (10.0);

/*********************************************************************
 * DacTransferBase is a base class for transfer measurement for DAC, 
 * checker, calibration and verify. Some of these
 * methods have implementation in the base class  and others are 
 * implemented in the derived classes
 * *******************************************************************/
class DacTransferBase : public LTXC::DCVAPI::DcvTaskBase
{
public:
		
    // served as a base for the Execute methods implemented 
    // in derived classes for the diags
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
 
    // DMM related methods 
    void SetupMeter();
    void ConfigMeterVolt(double vrange, double resolution);
    void ConnectMeter(int slot);
    void DisconnectMeter(int slot);
    double MeasureMeterVolt (double expectValue);

    //Save Calibration Data methods
    virtual void SaveCalDataToFile(int slot,int channel, double value);

    bool sim_mode;
    bool g_meterInitialized;     // flag for meter initialization 
    bool status;                 // status returned true or false 
    DCV::GenericDlog *dlog;      // Data log pointer
    //TornadoDcvUtil *dcvUtil;     // pointer to DiagUtils
    //constructor
    DacTransferBase();          // construnctor for Base class
    //virtual destructor
    virtual	~DacTransferBase();  // virtual destructor
    virtual void TaskSetup(const utl_IPinML&);
    virtual void TaskCleanup(const utl_IPinML&);
};

