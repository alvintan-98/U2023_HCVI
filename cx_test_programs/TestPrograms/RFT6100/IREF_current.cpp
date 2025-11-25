// ////////////////////////////////////////////////////////////////////////-
// TestScape test function file.
// ////////////////////////////////////////////////////////////////////////- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "RFT6100.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void IREF_current() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
 //} TestScape Parameters

// Start writing your test function here.


    double iref_current;
    float TCXO_power = -10 dBm;

    double result;
    double iq_meas1[4], iq_meas2[4], iq_imp[4], vcntli1, vcntli2,txfaq1, txfaq2;
    CString datalog_comment[4];
    
    vi->SetCBits("CBIT9",VI_RELAY_CLOSE);
   	rf16->Source("TCXO",TCXO_power ,19.2 MHz);
    Set_registers("iref_cur");       

// Measure Leakage Current
    result = Measure_Leakage_Current(vdd, "SBI_CLOCK");
    tester->DLog("SBI_CLOCK Leakage Current",result);

    result = Measure_Leakage_Current(vdd, "SBI_DATA");
    tester->DLog("SBI_DATA Leakage Current",result);

    result = Measure_Leakage_Current(vdd, "SBI_STRB");
     tester->DLog("SBI_STRB Leakage Current",result);

    result = Measure_Leakage_Current(vdd, "TX_ON");
     tester->DLog("TX_ON Leakage Current",result);

// Measure IREF Current
    vi->SetVoltage("VCNTL",0.9*vdd, 200 mA, -200 mA);
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
    vi->SetVoltage("I_REF",vdd, 500 uA, -500 uA);
    tester->WaitmSec(2);
    iref_current =vi->MeasureAverageCurrent("I_REF",10,5.05e-6);
    tester->DLog("IREF (VCNTL=Vdd, 0x1F=0x61)",iref_current);
	
    vi->SetCBits("CBIT9",VI_RELAY_OPEN);
    
// I/Q Impedance
   vi->SetCBits("DAC_CBITS",VI_RELAY_CLOSE);
  
    ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
    Set_registers("iq_imp");
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
    vi->SetVoltage("VCNTL",0.9*vdd, 200 mA, -200 mA);
    vi->SetCBits("DAC_CBITS",VI_RELAY_CLOSE);
	vi->SetCurrent("IQ_OVI_PINS",0.8 mA,vdd,0 V);
    tester->WaitmSec(2);

	ViMeasureAverageVoltage("iq_ovi_inputs",10,5.05e-6,iq_meas1);
 
 	vi->SetCurrent("IQ_OVI_PINS",1.0 mA,vdd,0 V);
    tester->WaitmSec(2);
	ViMeasureAverageVoltage("iq_ovi_inputs",10,5.05e-6,iq_meas2);
 
	for (int i = 0; i < 4 ; i++)
	{
		iq_imp[i] = (iq_meas2[i] - iq_meas1[i])/(1.0 mA - 0.8 mA);
	}
 
	PinGroupDLog("Impedance","IQ_OVI_PINS", iq_imp);
    
    vi->SetCBits("DAC_CBITS",VI_RELAY_OPEN);

// VCNTL Impedance
    vi->SetVoltage("VCNTL",2.4 V, 50 uA, 40 uA);
    tester->WaitmSec(2);
	vcntli1 = vi->MeasureAverageCurrent("VCNTL",10,5.05e-6);
    vi->SetVoltage("VCNTL",1.8 V, 50 uA, 40 uA);
    tester->WaitmSec(2);
 	vcntli2 = vi->MeasureAverageCurrent("VCNTL",10,5.05e-6);
    result = (1.8 - 2.4)/(vcntli2 - vcntli1);
    tester->DLog("Impedance VCNTL",iref_current);

// FAQ Impedance
    vi->SetCBits("CBIT2",VI_RELAY_CLOSE);
    Write_register(0x00, 0x00);
    Write_register(0x0A, 0xC0);
    Write_register(0x07, 0x0D);
    Write_register(0x08, 0x20);
    vi->SetVoltage("TX_FAQ",2.0 V, 5 mA, -5 mA);
    tester->WaitmSec(2);
 	txfaq1 = vi->MeasureAverageCurrent("TX_FAQ",10,5.05e-6);
    vi->SetVoltage("TX_FAQ",1.7 V, 5 mA, -5 mA);
    tester->WaitmSec(2);
 	txfaq2 = vi->MeasureAverageCurrent("TX_FAQ",10,5.05e-6);
    result = (2.0 - 1.7)/(txfaq1 - txfaq2);
    tester->DLog("TX FAQ Impedance",iref_current);
    vi->SetCBits("CBIT2",VI_RELAY_OPEN);

}

