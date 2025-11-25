/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include <map>
#include "HvviChecker.h"
#include "Sba/SbaIDriver.h"
#include "Hvvi/HvviIDriver.h"
#include "LbSupport.h"
#include "DcvPmu.h"
#include "DcvSync.h"
#include "PhxXAdapterUtils.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
using namespace LTXC;

#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool g_passFlag = TRUE;
int Force_V_OK = FALSE;
typedef std::map<int, CCV_STATE> CalibrationStateMap;
static CalibrationStateMap g_calibrationStateMap;
bool tasktrace = false;
UINT g_pmuChan1 = VI_CHAN1;
UINT g_pmuChan2 = VI_CHAN2;
extern bool g_sysPhx;

// Clamps Offsets
//================
namespace {

const double vclamp_offset_by_value    = 0.016; // (voltage clamp offset in percents of value) / 100
const double vclamp_offset_by_range    = 0.007; // (voltage clamp offset in percents of range) / 100
const double iclamp_offset_by_value    = 0.080; // (current clamp offset in percents of value) / 100
const double iclamp_offset_by_range    = 0.015; // (current clamp offset in percents of range) / 100
const double iclamp_max_value_range    = 1.06 ; // (current clamp max value in percents of range) / 100
const double iclamp_max_value_range500 = 1.04 ; // (current clamp max value in percents of range for 500 ma range) / 100

inline double VClamp_Offset (double value)
{
	return (value * vclamp_offset_by_value + 100.0 * vclamp_offset_by_range);
}

double IClamp_Offset (double value, double range)
{
	double result = (value * iclamp_offset_by_value + range * iclamp_offset_by_range);
	double max_value = range * ((range == 0.5) ? iclamp_max_value_range500 : iclamp_max_value_range);
	if ((result + value) > max_value)
		result = max_value - value;
	return result;
}

} // end of namespace

bool TestEEProm (UINT slot)
{
	StiFlashHeader eeprom;
    if (!g_sysPhx) //x-series
    {
    	if (hvvi->ReadEEPromHeader(slot,eeprom) == STISTATUS_ERROR) {
    		tester->DLogTestTitle("hvvi_ck: EEProm Test");
    		tester->DLogFailMessage(slot, 0, 0,
    			"hvvi_ck", "Could not read EEProm");
    		return false;
    	}
    }
    else //phx system
    {
 		const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		const Core::InstrumentId &instrId(instr->getId());

		eeprom.SetPartNumber   (instrId.partNum().c_str());
		eeprom.SetBoardVersion (instrId.variationId().c_str());
		eeprom.SetBoardRevision(instrId.revisionId().c_str());
		eeprom.SetSerialNumber (instrId.serialNum().c_str());
    }
    if (hvvi->IsHvvi(slot))
	{
		LbLogHeader(slot, (g_sysPhx ? "HVVIx" : "HVVI"), eeprom);
	}
	return true;
}

bool TestThermometer (UINT slot)
{
	bool testPassed = true;
	tester->DLogTestTitle("hvvi_ck: Thermometer");

    if (!g_sysPhx) //x-series
    {
	    double temp = hvvi->ReadTemperature(slot);
	    testPassed &= tester->DLog(HVVICK_AUTONUM, "HVVI Thermometer", temp, 10.0, 70.0, U_deg_C, 0, slot, 0);

	    temp = hvvi->ReadTemperature(slot,2);
	    testPassed &= tester->DLog( HVVICK_AUTONUM,"HS Top Temperature", temp, 10.0, 70.0, U_deg_C, 0, slot, 0);
	    temp = hvvi->ReadTemperature(slot,3);
	    testPassed &= tester->DLog( HVVICK_AUTONUM,"HS Bottom Temperature", temp, 10.0, 70.0, U_deg_C, 0, slot, 0);
    }
    else //phx system
    {
    	double temperature = 999.0;
    	double temperature1 = 999.0;

		LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
		std::ostringstream slotName;
		// Compose slot # as a string, to identify the resource (board) we want to talk to via the TesterBus library.
		slotName << "Slot" << slot ;
		const LTXC::Core::Resource  rsrc(slotName.str());
		LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);
		LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
		if (!iBase) {
			std::cerr << "Can't get InstrumentBase, file " <<
						__FILE__ << ", line " << __LINE__ << std::endl;
			testPassed = false;
		}

		LTXC::Core::Instrument &instr(iBase->getInstrument());

		bool sensor = false;   // true = sensor 1 (hot), false = sensor 0 (cold)
		LTXC::Core::InstrumentBusSM &bus = instr.getBus();
		temperature = bus.getTemp(hwc, sensor);
		sensor = true; // sensor 1
		temperature1 = bus.getTemp(hwc, sensor);

	    testPassed &= tester->DLog(HVVICK_AUTONUM,"HVVI Board input sensor temperature", temperature, 10.0, 70.0, U_deg_C, 0, slot, 0);
	    testPassed &= tester->DLog(HVVICK_AUTONUM,"HVVI Board output sensor temperature", temperature1, 10.0, 70.0, U_deg_C, 0, slot, 0);
    }
    g_passFlag &= testPassed;
    return testPassed ? CCV_PASSED : CCV_FAILED;
}

bool TestFPGA (UINT slot)
{
	tester->DLogTestTitle("hvvi_ck: FPGA");

	STEPREG fpgaRev = hvvi->ReadInterfaceFpgaRev(slot);
    bool testPassed = tester->DLog(HVVICK_AUTONUM, "FPGA Rev", fpgaRev, 2, 99, U_INT, 0, slot, 0);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

bool TestDiagRegisters( UINT slot)
{
USHORT data1;
USHORT data[4096], rdata[4096];
int i, passFlag;

    tester->DLogTestTitle("hvvi_ck: Diag Registers");

	data1= 1;
	passFlag = TRUE;

	hvvi->BoardInit( slot);

	/* disable adc enable diag reg */
	hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x0140);

	data1 = 0x0;
	for (i = 0 ; i < 16 ; i++)
    {
		hvvi->WriteRegister ( slot, HV_ADC_DIAGNOSTICS, data1);	
		hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x01C0); /* clock fifo */
		hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x0140);
		data1 += 0x1111;
	}

	hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x0040); /* disable diag reg */
	
	/* First Piped read throw away  */
    hvvi->ClearPipeLine(slot, HV_DATAFIFO);
	for (i = 0 ; i < 16 ; i++)
		hvvi->ReadRegister( slot, HV_DATAFIFO, &rdata[i], FALSE);

	/* board reset */
	hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x8000);

    /* reset FIFO */
	hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x1000);   
	hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x0000);

	/* disable adc enable diag reg */
	hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x0140);

	data1 = 0;
	for (i = 0 ; i < 4096 ; i++)
    {
		data[i] = data1;
		hvvi->WriteRegister ( slot, HV_ADC_DIAGNOSTICS, data[i]);	
		hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x01C0); /* clock fifo */
		hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x0140);
		data1 += 1;
	}

	hvvi->WriteRegister ( slot, HVVI_CONTROL_STATUS, 0x0040); /* disable diag reg */
	
	/* First Piped read throw away  */
    hvvi->ClearPipeLine(slot, HV_DATAFIFO);
    int traceCount = 0;

	for (i = 0 ; i < 4096 ; i++)
    {
		hvvi->ReadRegister( slot, HV_DATAFIFO, &rdata[i], FALSE);
		if (rdata[i] != data[i])
        {
			passFlag= FALSE;
            traceCount++;
            if (traceCount < 20)
            {
				char comment[512];
				sprintf(comment,"FIFO Fail %d", i);
				tester->DLog(abs(HVVICK_AUTONUM), "Diagnostic Register Test FAILED", rdata[i], data[i], data[i], U_HEX16, comment, slot, 0);
            }
		}
	}

#if 0
    if (g_sysPhx)	//	 phx system
    {
		USHORT	regValue;
		USHORT	extCpldResults[ 7 ][ 24 ] = 
		  {	{	0x0, 	0x0, 	0x0, 	0x0,  	0x0, 	0x0,  	0x0, 	0x0, 		//	range = 8
		  		0x0000,	0x1000, 0x3000, 0x7000, 0x0000, 0x1000, 0x3000, 0x7000, 
				0xf000, 0xe000, 0xc000, 0x8000, 0xf000, 0xe000, 0xc000, 0x8000 },
		   	{	0x0, 	0x0, 	0x0, 	0x0,  	0x0, 	0x0,  	0x0, 	0x0, 		//	range = 9
		  		0x0000,	0x1001, 0x3005, 0x7015, 0x0000, 0x1001, 0x3005, 0x7015, 
				0xf055, 0xe054, 0xc050, 0x8040, 0xf055, 0xe054, 0xc050, 0x8040 },
		   	{	0x0, 	0x0, 	0x0, 	0x0,  	0x0, 	0x0,  	0x0, 	0x0, 		//	range = A
		  		0x0000,	0x1002, 0x300a, 0x702a, 0x0000, 0x1002, 0x300a, 0x702a, 
				0xf0aa, 0xe0a8, 0xc0a0, 0x8080, 0xf0aa, 0xe0a8, 0xc0a0, 0x8080 },

		   	{	0x0, 	0x0, 	0x0, 	0x0,  	0x0, 	0x0,  	0x0, 	0x0, 		//	range = C
		  		0x0000,	0x1100, 0x3300, 0x7700, 0x0000, 0x1100, 0x3300, 0x7700, 
				0xff00, 0xee00, 0xcc00, 0x8800, 0xff00, 0xee00, 0xcc00, 0x8800 },
		   	{	0x0, 	0x0, 	0x0, 	0x0,  	0x0, 	0x0,  	0x0, 	0x0, 		//	range = D
		  		0x0000,	0x1101, 0x3305, 0x7715, 0x0000, 0x1101, 0x3305, 0x7715, 
				0xff55, 0xee54, 0xcc50, 0x8840, 0xff55, 0xee54, 0xcc50, 0x8840 },
		   	{	0x0, 	0x0, 	0x0, 	0x0,  	0x0, 	0x0,  	0x0, 	0x0, 		//	range = E
		  		0x0000,	0x1102, 0x330a, 0x772a, 0x0000, 0x1102, 0x330a, 0x772a, 
				0xffaa, 0xeea8, 0xcca0, 0x8880, 0xffaa, 0xeea8, 0xcca0, 0x8880 } };




		//	next two loops serve to clear out previous values - state was unknown previously
		//
		for ( int chan = 0 ; chan < 8 ; chan++)
		{
			USHORT	regOut = 0x0B98;
			hvvi->WriteRegister( slot, PAR_MEAS_ACQ_CTRL + chan, regOut );
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			hvvi->ReadRegister( slot, PAR_EXT_CPLD_RDBACK, &regValue );
		}
		for ( int chan = 0 ; chan < 16 ; chan++)
		{
			USHORT	regOut = 0x0B08;
			hvvi->WriteRegister( slot, PAR_MEAS_ACQ_CTRL + (chan % 8), regOut );
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			hvvi->ReadRegister( slot, PAR_EXT_CPLD_RDBACK, &regValue );
		}
		//
		//	the real CPLD test begins here
		//
		USHORT	targetValue 	= 0;
		for ( int range = 0x08, resultRow = 0; range < 0x0F; range++, resultRow++ )
		{
			if ( range == 0x0B )
			{
				range++;
			}
			char 	msgBuff[ 128 ];
			switch ( range )
			{
				case	0x08 :	strcpy( msgBuff, "  Set Voltage Range +10V" );	break;
				case	0x09 :	strcpy( msgBuff, "  Set Voltage Range +5V" );	break;
				case	0x0A :	strcpy( msgBuff, "  Set Voltage Range +2.5V" );	break;
				case	0x0C :	strcpy( msgBuff, "  Set Voltage Range +100V" );	break;
				case	0x0D :	strcpy( msgBuff, "  Set Voltage Range +50V" );	break;
				case	0x0E :	strcpy( msgBuff, "  Set Voltage Range +25V" );	break;
			}

			int	val = 0; 

			for ( int chan = 0 ; chan < 8 ; chan++, val++ )
			{
				USHORT	regOut = 0x0B08;
				hvvi->WriteRegister( slot, PAR_MEAS_ACQ_CTRL + chan, regOut );
				hvvi->WaitWithSlotWrite(1000 * 1, slot);
				hvvi->ReadRegister( slot, PAR_EXT_CPLD_RDBACK, &regValue );
				targetValue = extCpldResults[ resultRow ][ val ];
				passFlag &= tester->DLog(abs(HVVICK_AUTONUM),"  Ext CPLD ReadBack", regValue, targetValue, targetValue, U_HEX16, "  Set Current Range", slot, chan); 
			}
			for ( int chan = 0 ; chan < 8 ; chan++, val++ )
			{
				USHORT	regOut = 0x0B08 | (range << 4);
				hvvi->WriteRegister( slot, PAR_MEAS_ACQ_CTRL + chan, regOut );
				hvvi->WaitWithSlotWrite(1000 * 1, slot);
				hvvi->ReadRegister( slot, PAR_EXT_CPLD_RDBACK, &regValue );
				targetValue = extCpldResults[ resultRow ][ val ];
				passFlag &= tester->DLog(abs(HVVICK_AUTONUM),"  Ext CPLD ReadBack", regValue, targetValue, targetValue, U_HEX16, msgBuff, slot, chan); 
			}
			for ( int chan = 0 ; chan < 8 ; chan++, val++ )
			{
				USHORT	regOut = 0x0B08;
				hvvi->WriteRegister( slot, PAR_MEAS_ACQ_CTRL + chan, regOut );
				hvvi->WaitWithSlotWrite(1000 * 1, slot);
				hvvi->ReadRegister( slot, PAR_EXT_CPLD_RDBACK, &regValue );
				targetValue = extCpldResults[ resultRow ][ val ];
				passFlag &= tester->DLog(abs(HVVICK_AUTONUM),"  Ext CPLD ReadBack", regValue, targetValue, targetValue, U_HEX16, "  Set Current Range", slot, chan); 
			}
		}
	}
#endif

	if (passFlag)
    {
		tester->DLog(abs(HVVICK_AUTONUM),"Diagnostic Register Test PASSED", TRUE, TRUE, TRUE, U_BOOL, 0, slot, 0);
	} 
    else 
    {
		tester->DLog(abs(HVVICK_AUTONUM),"Diagnostic Register Test FAILED", FALSE, TRUE, TRUE, U_BOOL, 0, slot, 0);
	}
	g_passFlag &= passFlag;
	return passFlag;
}


bool Test_ForceV_MeasV( UINT slot)
{
    char comment[512];
    double measured1;
    int m_time = 3;
	// int p_wait = 3;
	int channels = 8;
	BOOL passFlag = TRUE;

	tester->DLogTestTitle("hvvi_ck: ForceV MeasV");

    if (!g_sysPhx)
    {
        if(tasktrace) std::cout<<"x-series tester"<<endl;
        if (sba->IsDutSiteOff()) 
        {
    		tester->DLogFailMessage(slot, 0, 0,	"hvvi_ck", "Dut Site does not have Power");
    		return FALSE;
        }
    }

    //either x-series or phx
    hvvi->BoardInit( slot);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);
    for (int i = 1 ; i <= channels ; i++)
    {
        sprintf(comment,"10V Range");

        hvvi->GateOn( slot, i);  

        hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_500UA);
        hvvi->SetVClamps  (slot, i, 10.0, -10.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_10V);

		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
        passFlag &= tester->DLog(abs(HVVICK_AUTONUM), comment, measured1, -0.2, 0.2, U_V, 0, slot, i);

        // hvvi->SetVoltage( slot, i, 4.0, HVVI_RANGE_10V, 5200);
                                // 10300 20800 41000 83000  OK
                                // 169000 338000 678000  ???
        //the Measurevoltage Gain is 5% low so adjusting the expected value and high and low limits to center distributions during Cpk analysis
        //the Calibration limits alread have this correction. MCollins 1/21/2013
        double gainAdjustment = 1.0;
		if (!g_sysPhx)//x-series
		{
			gainAdjustment = 0.95;
		}

        double testVoltage = 10.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_10V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -1.5), (testVoltage*gainAdjustment +1.5), U_V, 0, slot, i);

        testVoltage = -10.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_10V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -1.5), (testVoltage*gainAdjustment +1.5), U_V, 0, slot, i);

        testVoltage = 5.0;
        hvvi->SetVoltage( slot, i,testVoltage, HVVI_RANGE_10V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -0.4), (testVoltage*gainAdjustment +0.4), U_V, 0, slot, i);

        testVoltage = -5.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_10V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -0.4), (testVoltage*gainAdjustment +0.4), U_V, 0, slot, i);



        testVoltage = 5.0;
        sprintf(comment,"5V Range");
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_5V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -0.4), (testVoltage*gainAdjustment +0.4), U_V, 0, slot, i);

        testVoltage = -5.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_5V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -0.4), (testVoltage*gainAdjustment +0.4), U_V, 0, slot, i);


        testVoltage = 2.5;
        sprintf(comment,"2.5V Range");
        hvvi->SetVoltage( slot, i,testVoltage, HVVI_RANGE_2P5V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -0.2), (testVoltage*gainAdjustment +0.2), U_V, 0, slot, i);

        testVoltage = -2.5;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_2P5V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -0.2), (testVoltage*gainAdjustment +0.2), U_V, 0, slot, i);


        sprintf(comment,"25V Range");
        hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_5MA);

        testVoltage = -25.0;
        hvvi->SetVoltage( slot, i,testVoltage, HVVI_RANGE_25V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_25V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -2.0), (testVoltage*gainAdjustment +2.0), U_V, 0, slot, i);

        testVoltage = 25.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_25V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_25V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -2.0), (testVoltage*gainAdjustment +2.0), U_V, 0, slot, i);

        sprintf(comment,"50V Range");
        testVoltage = -40.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_50V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_50V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1,(testVoltage*gainAdjustment -3.0), (testVoltage*gainAdjustment +3.0), U_V, 0, slot, i);

        testVoltage = -25.0;
        hvvi->SetVoltage( slot, i,testVoltage, HVVI_RANGE_50V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_50V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -3.0), (testVoltage*gainAdjustment +3.0), U_V, 0, slot, i);

        testVoltage = 25.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_50V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_50V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -2.0), (testVoltage*gainAdjustment +2.0), U_V, 0, slot, i);

        sprintf(comment,"100V Range");

        testVoltage = -40.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_100V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_100V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -3.0), (testVoltage*gainAdjustment +3.0), U_V, 0, slot, i);

        testVoltage = 30.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_100V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_100V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -3.0), (testVoltage*gainAdjustment +3.0), U_V, 0, slot, i);

        testVoltage = 50.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_100V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_100V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -4.0), (testVoltage*gainAdjustment +4.0), U_V, 0, slot, i);

        testVoltage = 100.0;
        hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_100V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_100V, 1, 10e-6);
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, (testVoltage*gainAdjustment -5.0), (testVoltage*gainAdjustment +5.0), U_V, 0, slot ,i);

        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_100V, 80000);
		hvvi->WaitWithSlotWrite(1000 * 3, slot);
        hvvi->GateOff( slot, i);
    }

	hvvi->BoardInit( slot);
	if (passFlag) {
		Force_V_OK = TRUE;
	}
	g_passFlag &= passFlag;
	return passFlag;
}


bool Test_Differential_MeasV( UINT slot)
{
char comment[512];
double measured1;
int channels = 8;
int HI;
int LO;
double bandWidth = 20.9 KHz;
BOOL passFlag = TRUE;

	tester->DLogTestTitle("hvvi_ck: Differential Meas V");

    if (!g_sysPhx)//x-series
    {
        if(tasktrace) std::cout<<"x-series tester"<<endl;
        if (sba->IsDutSiteOff()) 
        {
            tester->DLogFailMessage(slot, 0, 0,	"hvvi_ck", "Dut Site does not have Power");
            return false;  //exit 
        } 
    }

    //xseries or phx
    hvvi->BoardInit( slot);
    for (HI = 1 ; HI <= channels ; HI++)
    {
        for ( LO = 1 ; LO <= channels ; LO++)
        {
            hvvi->SetIClamps  (slot, HI, 50.0, -50.0, HVVI_RANGE_5MA);
            hvvi->SetVClamps  (slot, HI, 100.0, -40.0, HVVI_RANGE_100V);
            hvvi->SetVoltage (slot, HI, 2.0, HVVI_RANGE_5V, bandWidth);
            hvvi->GateOn(slot, HI);
            hvvi->SetIClamps  (slot, LO, 50.0, -50.0, HVVI_RANGE_5MA);
            hvvi->SetVClamps  (slot, LO, 100.0, -40.0, HVVI_RANGE_100V);
            hvvi->SetVoltage (slot, LO, 1.0, HVVI_RANGE_5V, bandWidth);
            hvvi->GateOn(slot, LO);

            sprintf(comment,"HI %d  LO %d  10V Range", HI, LO);
			hvvi->WaitWithSlotWrite(1000 * 2, slot);
            hvvi->MeasureDifferential(slot, HI, LO, &measured1, HVVI_RANGE_10V, 1, 1);
            // measured1 = hvvi->MeasureAverageDifferential(slot, HI, LO, HVVI_RANGE_10V, 5, 10e-6);
            if (HI==LO) {
                passFlag &= tester->DLog(abs(HVVICK_AUTONUM), comment, measured1, -0.2, 0.2, U_V, 0, slot, HI);
            } else {
                passFlag &= tester->DLog(abs(HVVICK_AUTONUM*2)+LO, comment, measured1, 0.7, 1.3, U_V, 0, slot, HI);
            }

            hvvi->SetVoltage (slot, HI, 95.0, HVVI_RANGE_100V, bandWidth);
            hvvi->SetVoltage (slot, LO, 90.0, HVVI_RANGE_100V, bandWidth);
			hvvi->WaitWithSlotWrite(1000 * 3, slot);
            hvvi->MeasureDifferential(slot, HI, LO, &measured1, HVVI_RANGE_10V, 1, 1);
            if (HI==LO) {
                passFlag &= tester->DLog(abs(HVVICK_AUTONUM*3), comment, measured1, -0.4, 0.4, U_V, 0, slot, HI);
            } else {
                passFlag &= tester->DLog(abs(HVVICK_AUTONUM*4)+LO, comment, measured1, 4.0, 6.0, U_V, 0, slot, HI);
            }

            sprintf(comment,"HI %d  LO %d 100V Range", HI, LO);
            hvvi->MeasureDifferential(slot, HI, LO, &measured1, HVVI_RANGE_100V, 1, 1);
            if (HI==LO) {
                passFlag &= tester->DLog(abs(HVVICK_AUTONUM*5), comment, measured1, -0.4, 0.4, U_V, 0, slot, HI);
            } else {
                passFlag &= tester->DLog(abs(HVVICK_AUTONUM*6)+LO, comment, measured1, 4.0, 6.0, U_V, 0, slot, HI);
            }

            hvvi->SetVoltage (slot, HI, 0.0, HVVI_RANGE_5V, bandWidth);
            hvvi->SetVoltage (slot, LO, 0.0, HVVI_RANGE_5V, bandWidth);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
            hvvi->GateOff(slot, HI);
            hvvi->GateOff(slot, LO);
        } // LO loop
    } // HI loop
    hvvi->BoardInit( slot);
    if (passFlag)
    {
        Force_V_OK = TRUE;
    }
	g_passFlag &= passFlag;
	return passFlag;
}


bool Test_ForceV_Meas_ZeroI( UINT slot)
{
    double measured1, measured2, AmCmp_Diff;
    char comment[512];
	    
	tester->DLogTestTitle("hvvi_ck: ForceV Meas Zero I");

	BOOL passFlag = TRUE;

    int channels = 8;
	// int cmr_val;			
	int cmr_val2;
	double cmr_0, cmr_2048, cmr_2048Z, cmr_4095, cmr_gain;

    if (!g_sysPhx)//x-series
    {
        if(tasktrace) std::cout<<"x-series tester"<<endl;
        if (sba->IsDutSiteOff())
        {
    		tester->DLogFailMessage(slot, 0, 0,"hvvi_ck", "Dut Site does not have Power");
    		return false;
        }
    }

    //either a phx  or xseries
    hvvi->BoardInit( slot);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);
    for (int i = 1 ; i <= channels ; i++)
    {
        hvvi->GateOn( slot, i);
        // fix GateOn ( addr 26 )

        hvvi->SetIClamps  (slot, i,  100.0, -100.0, HVVI_RANGE_5MA);
        hvvi->SetVClamps  (slot, i,  52.0, -40.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_100V, 40000);

        hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, 32768); 
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        cmr_2048Z = hvvi->MeasureAverageCurrent( slot, i, 100, 10e-6);
        hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, 32768); 
        hvvi->SetVoltage( slot, i, 48.0, HVVI_RANGE_100V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        cmr_2048 = hvvi->MeasureAverageCurrent( slot, i, 100, 10e-6);
        
        hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, 0);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        cmr_0 = hvvi->MeasureAverageCurrent( slot, i, 100, 10e-6);
        sprintf(comment,"5MA Rng CMR DAC=0000");
        passFlag &= tester->DLog(abs(HVVICK_AUTONUM), comment, cmr_0, -400e-6, -10e-6, U_uA, 0, slot, i);

        hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, 65535);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        cmr_4095 = hvvi->MeasureAverageCurrent( slot, i, 100, 10e-6);
        sprintf(comment,"5MA Rng CMR DAC=4095");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, cmr_4095, 10e-6, 400e-6, U_uA, 0, slot, i);

        // cmr_diff = cmr_4095 - cmr_0;
        cmr_gain = (cmr_4095 - cmr_0)/65536.0;
        cmr_val2 = 32768 - ( (int) ((cmr_2048 - cmr_2048Z)/ cmr_gain) ); 

        hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, cmr_val2);
        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_100V, 40000);



        hvvi->SetIClamps  (slot, i, 8.0, -8.0, HVVI_RANGE_500MA);
        hvvi->SetVClamps  (slot, i, 10.0, -40.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 8.0, HVVI_RANGE_10V);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
        hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        sprintf(comment,"500MA Rng @ 8V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -12500e-6, 12500e-6, U_mA, 0, slot, i);
        hvvi->SetVoltage( slot, i, -40.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
        hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        sprintf(comment,"500MA Rng @ -40V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -12500e-6, 12500e-6, U_mA, 0, slot, i);

        hvvi->SetIClamps  (slot, i, 20.0, -20.0, HVVI_RANGE_50MA);
        hvvi->SetVClamps  (slot, i, 10.0, -40.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 8.0, HVVI_RANGE_10V);
		hvvi->WaitWithSlotWrite(1000 * 5, slot);
        hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        sprintf(comment,"50MA Rng @ 8V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -1250e-6, 1250e-6, U_uA, 0, slot, i);
        hvvi->SetVoltage( slot, i, -40.0, HVVI_RANGE_100V, 5200);
		hvvi->WaitWithSlotWrite(1000 * 5, slot);
        hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        sprintf(comment,"50MA Rng @ -40V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -1250e-6, 1250e-6, U_uA, 0, slot, i);

        hvvi->SetVoltage( slot, i, 2.0, HVVI_RANGE_10V, 20000);

        hvvi->GateOn( slot, i);
        hvvi->SetIClamps  (slot, i, 6.0, -6.0, HVVI_RANGE_500MA);
        hvvi->SetVClamps  (slot, i, 9.0, -5.0, HVVI_RANGE_100V);

        hvvi->SetVoltage( slot, i, 8.0, HVVI_RANGE_10V);
		hvvi->WaitWithSlotWrite(1000 * 45, slot);

		hvvi->WaitWithSlotWrite(1000 * 5, slot);
        hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        sprintf(comment,"500mA Rng @ 8V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -70e-3, 70e-3, U_mA, 0, slot, i);
        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_10V);
        hvvi->SetIClamps  (slot, i, 10.0, -10.0, HVVI_RANGE_500MA);
        hvvi->SetVClamps  (slot, i, 10.0, -10.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * 45, slot);

		hvvi->WaitWithSlotWrite(1000 * 5, slot);
        hvvi->ClearClampAlarms( slot);
        hvvi->ClearGateAlarms( slot);

        hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_5MA);
        hvvi->SetVClamps  (slot, i, 10.0, -40.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 8.0, HVVI_RANGE_10V, 40000);

        hvvi->ClearClampAlarms( slot);
        hvvi->ClearGateAlarms( slot);

		hvvi->WaitWithSlotWrite(1000 * 5, slot);
        // hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        measured1 = hvvi->MeasureAverageCurrent( slot, i, 5, 10e-6);
        sprintf(comment,"5MA Rng @ 8V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -125e-6, 125e-6, U_uA, 0, slot, i);

        hvvi->SetVoltage( slot, i, -40.0, HVVI_RANGE_100V, 40000);

    /*	hvvi->SetVoltage( slot, i, -40.0, HVVI_RANGE_100V, 5200);
                     10000 20000 40000 80000 160000 330000 660000  */

		hvvi->WaitWithSlotWrite(1000 * 1, slot);
        hvvi->SetVoltage( slot, i, -40.0, HVVI_RANGE_100V, 40000);

		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        measured1 = hvvi->MeasureAverageCurrent( slot, i, 5, 10e-6);
        sprintf(comment,"5MA Rng @ -40V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -125e-6, 125e-6, U_uA, 0, slot, i);

        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_10V);

        hvvi->SetIClamps  (slot, i,  100.0, -100.0, HVVI_RANGE_5MA);
        hvvi->SetVClamps  (slot, i,  52.0, -10.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, -8.0, HVVI_RANGE_100V);
        
		hvvi->WaitWithSlotWrite(1000 * 5, slot);
        measured1 = hvvi->MeasureAverageCurrent( slot, i, 5, 10e-6);
        sprintf(comment,"5MA Rng @ -8V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -125e-6, 125e-6, U_uA, 0, slot, i);

        hvvi->SetVoltage( slot, i, 40.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * 5, slot);
        measured1 = hvvi->MeasureAverageCurrent( slot, i, 5, 10e-6);			
        sprintf(comment,"5MA Rng @ 40V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -125e-6, 125e-6, U_uA, 0, slot, i);


		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_5MA);
        hvvi->SetVClamps  (slot, i, 100.0, -10.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 95.0, HVVI_RANGE_100V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        measured1 = hvvi->MeasureAverageCurrent( slot, i, 5, 10e-6);
        sprintf(comment,"5mA Rng @ 95V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -125e-6, 125e-6, U_uA, 0, slot, i);
        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_10V, 40000);

        hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_500UA);
        hvvi->SetVClamps  (slot, i, 10.0, -40.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 8.0, HVVI_RANGE_10V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 5, slot);
        hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        sprintf(comment,"500uA Rng @ 8V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -12.5e-6, 12.5e-6, U_uA, 0, slot, i);


        hvvi->SetVoltage( slot, i, -40.0, HVVI_RANGE_100V, 40000);

		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        sprintf(comment,"500uA Rng @ -40V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -12.5e-6, 12.5e-6, U_uA, 0, slot, i);
        
        hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_50UA);
        hvvi->SetVClamps  (slot, i, 10.0, -40.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 8.0, HVVI_RANGE_10V, 40000);                     //  was 10
		hvvi->WaitWithSlotWrite(1000 * 20, slot);
        hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        sprintf(comment,"50uA Rng @ 8V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -1.25e-6, 1.25e-6, U_uA, 0, slot, i);

        hvvi->SetVoltage( slot, i, -8.0, HVVI_RANGE_100V, 40000);
        hvvi->SetVoltage( slot, i, -25.0, HVVI_RANGE_100V, 40000);
        hvvi->SetVoltage( slot, i, -40.0, HVVI_RANGE_100V, 40000);

		hvvi->WaitWithSlotWrite(1000 * 40, slot);
        hvvi->MeasureCurrent (slot, i, &measured1, 1, 1);
        sprintf(comment,"50uA Rng @ -40V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -1.25e-6, 1.25e-6, U_uA, 0, slot, i);

        hvvi->SetVoltage( slot, i, 8.0, HVVI_RANGE_10V);
        
        hvvi->SetIClamps  (slot, i, 80.0, -80.0, HVVI_RANGE_5UA);
        hvvi->SetVClamps  (slot, i, 10.0, -40.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 8.0, HVVI_RANGE_10V, 40000, TRUE);
		hvvi->WaitWithSlotWrite(1000 * 30, slot);
        measured1 = hvvi->MeasureAverageCurrent( slot, i, 200, 10e-6);
        sprintf(comment,"5uA Rng @ 8V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -0.125e-6, 0.125e-6, U_nA, 0, slot, i);

        hvvi->SetVoltage( slot, i, 8.0, HVVI_RANGE_10V, 40000, FALSE);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        measured2 = hvvi->MeasureAverageCurrent( slot, i, 200, 10e-6);
        AmCmp_Diff = measured2 - measured1;
        sprintf(comment,"Ammeter Comp Diff");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, AmCmp_Diff, -10e-9, 10e-9, U_nA, 0, slot, i); 

        hvvi->SetVoltage( slot, i, -40.0, HVVI_RANGE_100V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 40, slot);
        measured1 = hvvi->MeasureAverageCurrent( slot, i, 5, 10e-6);
        sprintf(comment,"5uA Rng @ -40V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -0.125e-6, 0.125e-6, U_nA, 0, slot, i);
        

        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_100V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        hvvi->SetIClamps  (slot, i, 80.0, -80.0, HVVI_RANGE_5UA);
        hvvi->SetVClamps  (slot, i, 100.0, -10.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 95.0, HVVI_RANGE_100V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 40, slot);
        measured1 = hvvi->MeasureAverageCurrent( slot, i, 5, 10e-6);
        sprintf(comment,"5uA Rng @ 95V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -0.125e-6, 0.125e-6, U_nA, 0, slot, i);

        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_100V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 20, slot);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
        
        hvvi->SetIClamps  (slot, i, 80.0, -80.0, HVVI_RANGE_5UA);
        hvvi->SetVClamps  (slot, i, 52.0, -10.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 45.0, HVVI_RANGE_100V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 40, slot);
        measured1 = hvvi->MeasureAverageCurrent( slot, i, 5, 10e-6);
        sprintf(comment,"5uA Rng @ 45V");
        passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -0.125e-6, 0.125e-6, U_nA, 0, slot, i);			

        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_10V);
        hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_500UA);
        hvvi->SetVClamps  (slot, i, 10.0, -10.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
        hvvi->GateOff( slot, i);
    }  // for i loop
		
	hvvi->BoardInit( slot);
	g_passFlag &= passFlag;
	return passFlag;
}

bool Test_ForceI_MeasClampV( UINT slot)
{
    double measured1;
    int m_time;
    char dlogName[512];

	tester->DLogTestTitle("hvvi_ck: ForceI Meas Clamp V");

	
    int channels = 8;
	m_time = 7;
	BOOL passFlag = TRUE;

    if (!g_sysPhx)//x-series
    {
       if(tasktrace) std::cout<<"x-series tester"<<endl;
       if (sba->IsDutSiteOff())
        {
    		tester->DLogFailMessage(slot, 0, 0,	"hvvi_ck", "Dut Site does not have Power");
    		return FALSE;
        }
    }


    //eiter x-series of phx system
    hvvi->BoardInit( slot);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);
    for (int i = 1 ; i <= channels ; i++)
    {
        sprintf(dlogName,"Clamp   5V 500uA Rng");

        hvvi->GateOn( slot, i);
        hvvi->ClearClampAlarms( slot);
        hvvi->ClearGateAlarms( slot);

        hvvi->SetIClamps  (slot, i, 90.0, -90.0, HVVI_RANGE_500UA);
        hvvi->SetVClamps  (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
        hvvi->SetCurrent( slot, i, 100e-6, HVVI_RANGE_500UA);

        hvvi->ClearClampAlarms( slot);
        hvvi->ClearGateAlarms( slot);

        double targetValue;
        double gainAdjustment = 1.0;
		if (!g_sysPhx)//x-series
		{
	        //Measurevoltage is 5% low uncalibrated. Limits are set based on this.
			gainAdjustment = 0.95;
	        targetValue = 5.0 * gainAdjustment;
		}
		else //phx system
	        targetValue = 5.0 * gainAdjustment + VClamp_Offset(5.0); // take into account the voltage clamp offset

		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 1);
        passFlag &= tester->DLog(abs(HVVICK_AUTONUM), dlogName, measured1, targetValue-2.0, targetValue+2.0, U_V, 0, slot, i);

        sprintf(dlogName,"Clamp  -5V 500uA Rng");
		if (!g_sysPhx) //x-series
	        targetValue = -5.0 * gainAdjustment;
		else //phx system
	        targetValue = -5.0 * gainAdjustment - VClamp_Offset(5.0); // take into account the voltage clamp offset
        hvvi->SetCurrent( slot, i, -100e-6, HVVI_RANGE_500UA);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1, targetValue-2.0, targetValue+2.0, U_V, 0, slot, i);
	
        sprintf(dlogName,"Clamp   5V 5mA Rng");
        hvvi->SetIClamps  (slot, i, 90.0, -90.0, HVVI_RANGE_5MA);
        hvvi->SetVClamps  (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
        hvvi->SetCurrent( slot, i, 1e-3, HVVI_RANGE_5MA);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
		if (!g_sysPhx) //x-series
	        targetValue = 5.0 * gainAdjustment;
		else //phx system
	        targetValue = 5.0 * gainAdjustment + VClamp_Offset(5.0); // take into account the voltage clamp offset
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1, targetValue-2.0, targetValue+2.0, U_V, 0, slot, i);
	
        sprintf(dlogName,"Clamp  -5V 5mA Rng");
		if (!g_sysPhx) //x-series
	        targetValue = -5.0 * gainAdjustment;
		else //phx system
	        targetValue = -5.0 * gainAdjustment - VClamp_Offset(5.0); // take into account the voltage clamp offset
        hvvi->SetCurrent( slot, i, -1e-3, HVVI_RANGE_5MA);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1, targetValue-2.0, targetValue+2.0, U_V, 0, slot, i);

        sprintf(dlogName,"Clamp  50V 5mA Rng");
        hvvi->SetVClamps  (slot, i, 50.0, -5.0, HVVI_RANGE_100V);
        hvvi->SetCurrent( slot, i, 1e-3, HVVI_RANGE_5MA, 40000);
        hvvi->SetMeasure( slot, i, HVVI_MODE_VOLTAGE, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);

		if (!g_sysPhx) //x-series
	        targetValue = 50.0 * gainAdjustment;
		else //phx system
	        targetValue = 50.0 * gainAdjustment + VClamp_Offset(50.0); // take into account the voltage clamp offset
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_100V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1, targetValue-3.0, targetValue+3.0, U_V, 0, slot, i);

        sprintf(dlogName,"Clamp -40V 5mA Rng");
        hvvi->SetVClamps  (slot, i, 5.0, -40.0, HVVI_RANGE_100V);
        hvvi->SetCurrent( slot, i, -1e-3, HVVI_RANGE_5MA, 40000);
        hvvi->SetMeasure( slot, i, HVVI_MODE_VOLTAGE, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
		if (!g_sysPhx) //x-series
	        targetValue = -40.0 * gainAdjustment;
		else //phx system
	        targetValue = -40.0 * gainAdjustment - VClamp_Offset(40.0); // take into account the voltage clamp offset
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_100V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1, targetValue -3.0, targetValue + 3.0, U_V, 0, slot, i);

        sprintf(dlogName,"Clamp 100V 5mA Rng");
        hvvi->SetVClamps  (slot, i, 100.0, -5.0, HVVI_RANGE_100V);
        hvvi->SetCurrent( slot, i, 1e-3, HVVI_RANGE_5MA, 40000);
        hvvi->SetMeasure( slot, i, HVVI_MODE_VOLTAGE, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
		if (!g_sysPhx) //x-series
	        targetValue = 100.0 * gainAdjustment;
		else //phx system
	        targetValue = 100.0 * gainAdjustment + VClamp_Offset(100.0); // take into account the voltage clamp offset
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_100V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1, targetValue -4.0, targetValue + 4.0, U_V, 0, slot, i);

        hvvi->SetVClamps  (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);

        sprintf(dlogName,"Clamp   5V 50mA Rng");
        hvvi->SetIClamps  (slot, i, 40.0, -40.0, HVVI_RANGE_50MA);
        hvvi->SetVClamps  (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
        hvvi->SetCurrent( slot, i, 6e-3, HVVI_RANGE_50MA);
        hvvi->SetMeasure( slot, i, HVVI_MODE_VOLTAGE, HVVI_RANGE_10V);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
		if (!g_sysPhx) //x-series
	        targetValue = 5.0 * gainAdjustment;
		else //phx system
	        targetValue = 5.0 * gainAdjustment + VClamp_Offset(5.0); // take into account the voltage clamp offset
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1, targetValue -2.0, targetValue + 2.0, U_V, 0, slot, i);
	
        sprintf(dlogName,"Clamp  -5V 50mA Rng");
        hvvi->SetCurrent( slot, i, -6e-3, HVVI_RANGE_50MA);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
		if (!g_sysPhx) //x-series
	        targetValue = -5.0 * gainAdjustment;
		else //phx system
	        targetValue = -5.0 * gainAdjustment - VClamp_Offset(5.0); // take into account the voltage clamp offset
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1, targetValue -2.0, targetValue + 2.0, U_V, 0, slot, i);
    
        sprintf(dlogName,"Clamp   5V 500mA Rng");
        hvvi->SetIClamps  (slot, i, 8.0, -8.0, HVVI_RANGE_500MA);
        hvvi->SetVClamps  (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
        hvvi->SetCurrent( slot, i, 40e-3, HVVI_RANGE_500MA);
        hvvi->SetMeasure( slot, i, HVVI_MODE_VOLTAGE, HVVI_RANGE_10V);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
		if (!g_sysPhx) //x-series
	        targetValue = 5.0 * gainAdjustment;
		else //phx system
	        targetValue = 5.0 * gainAdjustment + VClamp_Offset(5.0); // take into account the voltage clamp offset
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1, targetValue -2.0, targetValue + 2.0, U_V, 0, slot, i);
	
        sprintf(dlogName,"Clamp  -5V 500mA Rng");
        hvvi->SetCurrent( slot, i, -40e-3, HVVI_RANGE_500MA);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
		if (!g_sysPhx) //x-series
	        targetValue = -5.0 * gainAdjustment;
		else //phx system
	        targetValue = -5.0 * gainAdjustment - VClamp_Offset(5.0); // take into account the voltage clamp offset
        hvvi->MeasureVoltage (slot, i, &measured1, HVVI_RANGE_10V, 1, 1);
        passFlag &= tester->DLog(HVVICK_AUTONUM, dlogName, measured1,  targetValue -2.0, targetValue + 2.0, U_V, 0, slot, i);

        hvvi->SetCurrent( slot, i, 0.0, HVVI_RANGE_5MA);
		hvvi->WaitWithSlotWrite(1000 * 5, slot);
    }   // for i loop

	hvvi->BoardInit( slot);
	g_passFlag &= passFlag;
	return passFlag;
}

bool Test_Modulation(UINT slot)
{
int fv_chan = 1;   // mod (ripple) signal
int fi_chan = 2;   // modulatated chan
double measured1, measured2, diff;
int channels = 8;
bool passFlag = TRUE;
UINT sbaSlot;
char comment[512];

    tester->DLogTestTitle("hvvi_ck: Modulation");

    if (!g_sysPhx)    //if xseries
    {    
        if(tasktrace) std::cout<<"x-series tester"<<endl;
        sbaSlot = SbaSlotForCageSlot(slot);
        if (sba->IsDutSiteOff()) 
        {
            tester->DLogFailMessage(slot, 0, 0,	"hvvi_ck", "Dut Site does not have Power");
            g_passFlag = FALSE;
            return false;
        }
    }

	double gainAdjustment = 1.05;		// adjust for the ADC gain design
	if (!g_sysPhx)//x-series
	{
		gainAdjustment = 1.0;
	}

	if (!Force_V_OK)
    {
		tester->DLogFailMessage(slot, 0, 0, "Modulation Test", "Skipped due to Force V fail");
		g_passFlag = FALSE;
		return false;
	}

	g_pmu->init(slot);
	hvvi->BoardInit( slot);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);
	HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);

	for (int i = 1 ; i <= channels ; i++)
	{
		fv_chan = i;
		if ( fv_chan == 8 ) { fi_chan = 1; } else { fi_chan = fv_chan + 1; }

		hvvi->SetIClamps  (slot, fv_chan, 60.0, -60.0, HVVI_RANGE_500UA);
		hvvi->SetVClamps  (slot, fv_chan, 5.0, -5.0, HVVI_RANGE_100V);
		hvvi->SetVoltage  (slot, fv_chan, 0.0, HVVI_RANGE_10V, 40000);
		hvvi->SetIClamps  (slot, fi_chan, 40.0, -40.0, HVVI_RANGE_500UA);
		hvvi->SetVClamps  (slot, fi_chan, 5.0, -5.0, HVVI_RANGE_100V);
		hvvi->SetVoltage  (slot, fi_chan, 0.0, HVVI_RANGE_10V, 40000);

		hvvi->GateOn( slot, fv_chan);
		hvvi->GateOn( slot, fi_chan);
        hvvi->SetRelays( slot, fv_chan, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);

		// connect CalFH to Analog4
		if (g_sysPhx) //if phoenix
		{
			g_pmu->open_relay_cal_bus(slot, g_pmuChan1);					// open cal bus (THCTL)
			g_pmu->force(slot, g_pmuChan1, 0, 0, 0, 0, DcvPmu::ForceNone);	// set force mode: ForceNone (THCTL)
			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x10000);	// close K22: BHS_BHF (THCTL)
			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 4);			// close K37: BHS_BAB4 (THCTL)
			g_pmu->open_relay_cal_bus(slot, g_pmuChan1);					// open cal bus: K47: MLF_BLF, K5: MHF_BHF (THCTL)
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			PhxXAdapterUtils::controlXAdapterCalRelays(slot, true, false, false, false, false); // close KB3: BHF (HVVIx: CPIxp)
			PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, false, true); // close KB8: BAB4 (HVVIx: CPIxp)
		}
		else //x-series
		{
        //  SetBusRelays(sbaSlot, 0xD3EF); // CalFH, Analog1, 2, 4
            sba->ConnectAnalogToCal       (sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);                //K4, K10
            sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_CLOSE);   //K11
            sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_CLOSE);   //K13
        //  sba->ConnectAnalogToCal       (sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);
            sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG1_OUT, SBA_RELAY_CLOSE);     //K30
            sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG2_OUT, SBA_RELAY_CLOSE);     //K29
            sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG4_IN,  SBA_RELAY_CLOSE);     //K27
        //	sba->WriteRegister (sbaSlot, 0x0024, 0x00F4);
        	sba->WriteRegister (sbaSlot, 0x0009, 0x0006); // SBA Meas Analog Bus In
    	}

		hvvi->WaitWithSlotWrite(1000 * 2, slot);
		hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
		// analog4 single ended 20K
		sprintf(comment,"ForceCH:%d ModCH:%d, A4 input current, Force 0.0V", fv_chan, fi_chan);
		bool a4_pass = tester->DLog(10002, comment, measured1, -70e-6, 70e-6, U_A, 0, slot, i);
		passFlag &= a4_pass;

		if (a4_pass)
		{
			hvvi->ConnectModulationIncomplete( slot, fi_chan, HVVI_MOD_ABUS4, HVVI_MOD_10V_NORMAL); 
		}

		hvvi->SetVoltage( slot, fv_chan, 1.8, HVVI_RANGE_10V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
		hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
		sprintf(comment,"ForceCH:%d ModCH:%d, A4 input current, Force 1.8V; A4 resistance = 1.8V/current = %.1f KOhm",
				fv_chan, fi_chan, 1.8e-3 / measured1);
		a4_pass &= tester->DLog(10003, comment, measured1, 20e-6, 250e-6, U_A, 0, slot, i);
		passFlag &= a4_pass;

		if ( !a4_pass)
		{
			tester->DLogFailMessage(slot, i, 10004,"A4 resistance not 20K", "Skipping Analog4 Modulation test");
		}
		else
		{
			hvvi->WaitWithSlotWrite(1000 * 2, slot);
			hvvi->MeasureVoltage (slot, fi_chan, &measured1, HVVI_RANGE_10V, 1, 10e-6);
			sprintf(comment,"ForceCH:%d ModCH:%d, A4 Normal X5", fv_chan, fi_chan);
			passFlag &= tester->DLog(10000, comment, measured1, 8.0 * gainAdjustment, 9.1 * gainAdjustment, U_V, 0, slot, i);
			hvvi->SetVoltage( slot, fv_chan, -1.8, HVVI_RANGE_10V, 40000);
			hvvi->WaitWithSlotWrite(1000 * 2, slot);
			hvvi->MeasureVoltage (slot, fi_chan, &measured1, HVVI_RANGE_10V, 1, 10e-6);
			passFlag &= tester->DLog(20000, comment, measured1, -9.1 * gainAdjustment, -8.0 * gainAdjustment, U_V, 0, slot, i);

			hvvi->ConnectModulationIncomplete( slot, fi_chan, HVVI_MOD_ABUS4, HVVI_MOD_10V_INVERTED); 
			hvvi->WaitWithSlotWrite(1000 * 2, slot);
			hvvi->MeasureVoltage (slot, fi_chan, &measured1, HVVI_RANGE_10V, 1, 10e-6);
			sprintf(comment,"ForceCH:%d ModCH:%d, A4 Inverted X5", fv_chan, fi_chan);
			passFlag &= tester->DLog(30000, comment, measured1, 8.0 * gainAdjustment, 9.1 * gainAdjustment, U_V, 0, slot, i);

			hvvi->SetVoltage( slot, fv_chan, 1.8, HVVI_RANGE_10V, 40000);
			hvvi->DisconnectModulation( slot, fi_chan);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			hvvi->ConnectModulationIncomplete( slot, fi_chan, HVVI_MOD_ABUS4, HVVI_MOD_100V_NORMAL);

			hvvi->WaitWithSlotWrite(1000 * 2, slot);
			hvvi->MeasureVoltage (slot, fi_chan, &measured1, HVVI_RANGE_100V, 1, 10e-6);
			sprintf(comment,"ForceCH:%d ModCH:%d, A4 Normal X50", fv_chan, fi_chan);
			passFlag &= tester->DLog(40000, comment, measured1, 82.0 * gainAdjustment, 91.0 * gainAdjustment, U_V, 0, slot, i);
			hvvi->SetVoltage( slot, fv_chan, -0.7, HVVI_RANGE_10V, 40000);
			hvvi->WaitWithSlotWrite(1000 * 3, slot);
			hvvi->MeasureVoltage (slot, fi_chan, &measured1, HVVI_RANGE_100V, 1, 10e-6);
			passFlag &= tester->DLog(50000, comment, measured1, -40.0, -30.0, U_V, 0, slot, i);

			hvvi->ConnectModulationIncomplete( slot, fi_chan, HVVI_MOD_ABUS4, HVVI_MOD_100V_INVERTED); 
			hvvi->WaitWithSlotWrite(1000 * 2, slot);
			hvvi->MeasureVoltage (slot, fi_chan, &measured1, HVVI_RANGE_100V, 1, 10e-6);
			sprintf(comment,"ForceCH:%d ModCH:%d, A4 Inverted X50", fv_chan, fi_chan);
			passFlag &= tester->DLog(60000, comment, measured1, 30.0, 40.0, U_V, 0, slot, i);

			hvvi->SetVoltage( slot, fv_chan, 0.0, HVVI_RANGE_10V, 40000);
		}

		hvvi->SetVoltage( slot, fv_chan, 0.0, HVVI_RANGE_10V, 40000);
		hvvi->DisconnectModulation( slot, fi_chan);

        // connect CalFH to Analog3
        if (g_sysPhx) //if phoenix
        {
            g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x10000);	// open K22: BHS_BHF (THCTL)
            g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 4);		// open K37: BHS_BAB4 (THCTL)
            g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 3);		// close K36: BHF_BAB3 (THCTL)
            g_pmu->open_relay_cal_bus(slot, g_pmuChan1);				// open cal bus: K47: MLF_BLF, K5: MHF_BHF (THCTL)
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
        }
        else //x-series
        {
            sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG1_OUT, SBA_RELAY_OPEN);   //open K30
            sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG2_OUT, SBA_RELAY_OPEN);   //open K29
            sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG4_IN,  SBA_RELAY_OPEN);   //open K27
            //sba->WriteRegister (sbaSlot, 0x0024, 0x00FF); // Open SBA Measure relays
            sba->DisconnectAnalogToCal    (sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);             //open K4, K10
            sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_OPEN); //open K11
            sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_OPEN); //open K13
    //		SetBusRelays(sbaSlot, 0xEFEF); // Analog3
            sba->ConnectAnalogToCal       (sbaSlot, ABUS_LINE_3, CAL_FORCE_HIGH);             //close K4, K12
        }
		hvvi->WaitWithSlotWrite(1000 * 1, slot);

		hvvi->ConnectModulationIncomplete( slot, fi_chan, HVVI_MOD_ABUS3, HVVI_MOD_10V_NORMAL); // close KB9: BAB3 (HVVIx: CPIxp) for HVVIx

		hvvi->WaitWithSlotWrite(1000 * 2, slot);
		hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
		// analog3 120K
		double zero_tolerance = 30e-6;
		sprintf(comment,"ForceCH:%d ModCH:%d, A3 input current, Force 0.0V", fv_chan, fi_chan);
		bool a3_pass = tester->DLog(70001, comment, measured1,
			-zero_tolerance, zero_tolerance, U_A, 0, slot, i);
		passFlag &= a3_pass;

		if ( !a3_pass)
		{
			tester->DLogFailMessage(slot, i, 70011, "Excessive input current when force 0.0V", "Skipping A3 Modulation test");
		}
		else
		{
			hvvi->SetVoltage( slot, fv_chan, 4.0, HVVI_RANGE_10V, 40000);
			hvvi->WaitWithSlotWrite(1000 * 2, slot);
			hvvi->MeasureCurrent (slot, fv_chan, &measured2, 1, 1);
			double expected_val = 33e-6; // 33uA Nom 4V/120K
			double diff_tolerance = 20e-6;
			sprintf(comment,"ForceCH:%d ModCH:%d, A3 input current, Force 4.0V", fv_chan, fi_chan);
			a3_pass &= tester->DLog(70002, comment, measured2,
				expected_val - (zero_tolerance + diff_tolerance),
				expected_val + (zero_tolerance + diff_tolerance), U_A, 0, slot, i);
			passFlag &= a3_pass;

			hvvi->SetVoltage( slot, fv_chan, 0.0, HVVI_RANGE_10V, 40000);
			diff = measured2 - measured1;
			sprintf(comment,"ForceCH:%d ModCH:%d, A3 deltaI; A3 impedance = 4.0V/deltaI = %.1f KOhm",
					fv_chan, fi_chan, 4.0e-3 / diff);
			a3_pass &= tester->DLog(70003, comment, diff, expected_val - diff_tolerance, expected_val + diff_tolerance, U_A, 0, slot, i);
			passFlag &= a3_pass;

			if ( !a3_pass) {
				tester->DLogFailMessage(slot, i, 70013, "Analog 3 impedance not 20K", "Skipping A3 Modulation test");
			}
			else
			{
                // connect CalFH to Analog3 and GND to Analog4
                if (g_sysPhx) //if phoenix
                {
                    g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 4);			// close K37: BHS_BAB4 (THCTL)
                    g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 2);			// close K35: BHS_BAB2 (THCTL)
                    g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 2);			// close K38: BLS_BAB2 (THCTL)
                    g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 0x40000);	// close K28: BLS_GND (THCTL)
                    g_pmu->open_relay_cal_bus(slot, g_pmuChan1);					// open cal bus: K47: MLF_BLF, K5: MHF_BHF (THCTL)
                }
                else //x-series
                {
                    sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //K8
                    sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_CLOSE); //K11
                    sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_CLOSE); //K13
                    sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_LO_FORCE_GND , SBA_RELAY_CLOSE); //K14
                    sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG1_OUT, SBA_RELAY_CLOSE);   //K30
                    sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG2_OUT, SBA_RELAY_CLOSE);   //K29
                    sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG4_IN,  SBA_RELAY_CLOSE);   //K27
                }
                hvvi->ConnectModulationIncomplete( slot, fi_chan, HVVI_MOD_ABUS4, HVVI_MOD_10V_NORMAL);
                if (g_sysPhx) //if phoenix
                	PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, true, true); // close KB9: BAB3, KB8: BAB4 (HVVIx: CPIxp)

				hvvi->SetVoltage( slot, fv_chan, 1.8, HVVI_RANGE_10V, 40000);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				hvvi->MeasureVoltage (slot, fi_chan, &measured1, HVVI_RANGE_10V, 1, 10e-6);
				sprintf(comment,"ForceCH:%d ModCH:%d, A3 Normal X5", fv_chan, fi_chan);
				tester->DLog(70000, comment, measured1, -9.1 * gainAdjustment, -8.0 * gainAdjustment, U_V, 0, slot, i);
				hvvi->SetVoltage( slot, fv_chan, -1.8, HVVI_RANGE_10V, 40000);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				hvvi->MeasureVoltage (slot, fi_chan, &measured1, HVVI_RANGE_10V, 1, 10e-6);
				tester->DLog(80000, comment, measured1, 8.0 * gainAdjustment, 9.0 * gainAdjustment, U_V, 0, slot, i);
				hvvi->SetVoltage( slot, fv_chan, 0.0, HVVI_RANGE_10V, 40000);
			}
		}
		hvvi->DisconnectModulation( slot, fi_chan);
		// disconnect CalFH, Analog3, Analog4
        if (g_sysPhx) //if phoenix
        {
    		PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, false, false); // open KB9: BAB3, KB8: BAB4 (HVVIx: CPIxp)
    		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);		// open KB3: BHF (HVVIx: CPIxp)
            g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 0x40000);		// open K28: BLS_GND (THCTL)
            g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 2);		    // open K38: BLS_BAB2 (THCTL)
            g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 2);		    // open K35: BHS_BAB2 (THCTL)
            g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 3);			// open K36: BHF_BAB3 (THCTL)
            g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 4);			// open K37: BHS_BAB4 (THCTL)
            g_pmu->open_relay_cal_bus(slot, g_pmuChan1);					// open cal bus: K47: MLF_BLF, K5: MHF_BHF (THCTL)
            g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x200000);	// open K8: MLF_GND (THCTL)
        }
        else //x-series
        {
    		sba->WriteRegister (sbaSlot, 0x0009, 0x0006); // SBA Meas
            sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //open K8
            sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_OPEN); //open K11
            sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_OPEN); //open K13
            sba->SetCalBusRelay           (sbaSlot, SBA_RELAY_LO_FORCE_GND , SBA_RELAY_OPEN); //open K14
            sba->DisconnectAnalogToCal    (sbaSlot, ABUS_LINE_3, CAL_FORCE_HIGH);			  //open K4, K12
            sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG1_OUT, SBA_RELAY_OPEN);	  //open K30
            sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG2_OUT, SBA_RELAY_OPEN);   //open K29
            sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG4_IN,  SBA_RELAY_OPEN);   //open K27
        }
        //		sba->WriteRegister (sbaSlot, 0x0024, 0x00FF); // Open SBA Measure relays
		hvvi->SetRelays( slot, fv_chan, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
	
		hvvi->GateOff( slot, fv_chan);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		hvvi->Disconnect( slot, fv_chan);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		// hvvi->BoardInit( slot);
	} // for i
	hvvi->BoardInit( slot);
//    SetBusRelays(sbaSlot, 0xFFFF);
	g_passFlag &= passFlag;
    return passFlag;
}

bool Test_Chan_to_Chan(UINT slot)  // Channel to Channel
{
int fv_chan = 1;
int fi_chan = 2;
char comment[512];
BOOL passFlag = TRUE;
BOOL Chan_passFlag = TRUE;
BOOL OK_for_50mA  = TRUE;
BOOL OK_for_500mA = TRUE;
int channels = 8;
double measured1;

    tester->DLogTestTitle("hvvi_ck: Channel to Channel");

    if (!g_sysPhx)
    {
        if(tasktrace) std::cout<<"x-series tester"<<endl;
        if (sba->IsDutSiteOff()) 
        {
    		tester->DLogFailMessage(slot, 0, 0,"hvvi_ck", "Dut Site does not have Power");
    		return FALSE;
        } 
    }
        //either a phx or x-series
  	    hvvi->BoardInit( slot);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
       	for (int i = 1 ; i <= channels ; i++)
        {
			Chan_passFlag = TRUE;
			fv_chan= i;
			if ( fv_chan == 8 )
			{ 
				fi_chan = 1;
			} else {
				fi_chan = fv_chan + 1;
			}

			hvvi->SetIClamps  (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_5MA);
			hvvi->SetVClamps  (slot, fv_chan, 5.0, -5.0, HVVI_RANGE_100V);
			// hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V);
			hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V, 5300);  // SPR 118643
			hvvi->SetMeasure( slot, fv_chan, HVVI_MODE_CURRENT, HVVI_RANGE_5MA);

			hvvi->SetIClamps  (slot, fi_chan , 100.0, -100.0, HVVI_RANGE_5MA);
			hvvi->SetVClamps  (slot, fi_chan , 3.0, -3.0, HVVI_RANGE_100V);
			// hvvi->SetCurrent( slot, fi_chan, 0.2e-3, HVVI_RANGE_5MA);
			hvvi->SetCurrent( slot, fi_chan, 0.2e-3, HVVI_RANGE_5MA, 5300);  // SPR 118643
			hvvi->SetMeasure( slot, fi_chan, HVVI_MODE_VOLTAGE, HVVI_RANGE_10V);

			hvvi->GateOn( slot, fi_chan);
			hvvi->GateOn( slot, fv_chan);

			hvvi->SetRelays( slot, fv_chan, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
			hvvi->SetRelays( slot, fi_chan, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_5MA);
			hvvi->WaitWithSlotWrite(1000 * 2, slot);

			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			sprintf(comment,"VF_CH:%d IF_CH:%d, Meas Current 5mA Rng", fv_chan, fi_chan);
			passFlag &= tester->DLog(abs(HVVICK_AUTONUM), comment, measured1, -250e-6, 250e-6, U_uA, 0, slot, fv_chan);

            //the hardware design forces current 6% high when uncalibrated. Adjusting limits to reflect this
			hvvi->SetCurrent( slot, fi_chan, 4.5e-3, HVVI_RANGE_5MA);
            double gainAdjustment;
			if (!g_sysPhx) //x-series
				gainAdjustment = 1.06;
			else //phx system
				gainAdjustment = 1.0;
            double realTarget = -4.5e-3 * gainAdjustment;
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -0.5e-3, realTarget +0.5e-3, U_mA, 0, slot, fv_chan);
			if ( (measured1 < -5.0e-3) ||  (measured1 > -4.0e-3))
				Chan_passFlag = FALSE;

			sprintf(comment,"VF_CH:%d IF_CH:%d, Clamp 50pct 5mA Rng", fv_chan, fi_chan);
			hvvi->SetIClamps  (slot, fv_chan, 100.0, -50.0, HVVI_RANGE_5MA);			
			// hvvi->WaitWithSlotWrite(2500, slot);
			hvvi->WaitWithSlotWrite(3200, slot);  // SPR 118643
			if (!g_sysPhx) //x-series
				realTarget = -2.5e-3 * gainAdjustment;
			else //phx system
				realTarget = -2.5e-3 * gainAdjustment - IClamp_Offset(2.5e-3, 5e-3); // take into account the current clamp offset
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -0.5e-3, realTarget + 0.5e-3, U_mA, 0, slot, fv_chan);

			sprintf(comment,"VF_CH:%d IF_CH:%d, Meas Current 5mA Rng", fv_chan, fi_chan);
			hvvi->SetIClamps  (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_5MA);
			hvvi->SetCurrent( slot, fi_chan, -4.5e-3, HVVI_RANGE_5MA);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
	        realTarget = 4.5e-3 * gainAdjustment;
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -0.5e-3, realTarget + 0.5e-3, U_mA, 0, slot, fv_chan);
			if ( (measured1 < 4.0e-3) ||  (measured1 > 5.0e-3))
				Chan_passFlag = FALSE;

			sprintf(comment,"VF_CH:%d IF_CH:%d, Clamp 50pct 5mA Rng", fv_chan, fi_chan);
			hvvi->SetIClamps  (slot, fv_chan, 50.0, -100.0, HVVI_RANGE_5MA);			
			// hvvi->WaitWithSlotWrite(3500, slot);
			hvvi->WaitWithSlotWrite(4800, slot);  // SPR 118643
			if (!g_sysPhx) //x-series
				realTarget = 2.5e-3 * gainAdjustment;
			else //phx system
				realTarget = 2.5e-3 * gainAdjustment + IClamp_Offset(2.5e-3, 5e-3); // take into account the current clamp offset
            hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -0.5e-3, realTarget + 0.5e-3, U_mA, 0, slot, fv_chan);

			hvvi->SetIClamps  (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_5MA);
			hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_5MA);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);

			hvvi->SetIClamps  (slot, fi_chan , 100.0, -100.0, HVVI_RANGE_500UA);
			hvvi->SetVClamps  (slot, fi_chan , 3.0, -3.0, HVVI_RANGE_100V);
			hvvi->SetCurrent( slot, fi_chan, 0.0e-6, HVVI_RANGE_500UA);
			hvvi->SetIClamps  (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_500UA);
			hvvi->SetVClamps  (slot, fv_chan, 5.0, -5.0, HVVI_RANGE_100V);
			hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V);

			hvvi->WaitWithSlotWrite(1000 * 3, slot);
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			sprintf(comment,"VF_CH:%d IF_CH:%d, Meas Current 500uA Rng", fv_chan, fi_chan);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -25e-6, 25e-6, U_uA, 0, slot, fv_chan);
			hvvi->SetCurrent( slot, fi_chan, 450e-6, HVVI_RANGE_500UA);
			hvvi->WaitWithSlotWrite(1000 * 3, slot);

            realTarget = -450e-6 * gainAdjustment;
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -50e-6, realTarget + 50e-6, U_uA, 0, slot, fv_chan);
			if ( (measured1 < -500e-6) ||  (measured1 > -400e-6))
				Chan_passFlag = FALSE;
			hvvi->SetCurrent( slot, fi_chan, -450e-6, HVVI_RANGE_500UA);
			hvvi->WaitWithSlotWrite(1000 * 3, slot);
            realTarget = 450e-6 * gainAdjustment;
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1,realTarget -50e-6, realTarget + 50e-6, U_uA, 0, slot, fv_chan);
			if ( (measured1 < 400e-6) ||  (measured1 > 500e-6))
				Chan_passFlag = FALSE;

			hvvi->SetCurrent( slot, fi_chan, 0.0e-6, HVVI_RANGE_500UA);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);

			hvvi->SetIClamps  (slot, fi_chan , 100.0, -100.0, HVVI_RANGE_50UA);
			hvvi->SetVClamps  (slot, fi_chan , 3.0, -3.0, HVVI_RANGE_100V);
			hvvi->SetCurrent( slot, fi_chan, 0.0e-6, HVVI_RANGE_50UA);
			hvvi->SetIClamps  (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_50UA);
			hvvi->SetVClamps  (slot, fv_chan, 5.0, -5.0, HVVI_RANGE_100V);
			hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V);

			hvvi->WaitWithSlotWrite(1000 * 3, slot);
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			sprintf(comment,"VF_CH:%d IF_CH:%d, Meas Current 50uA Rng", fv_chan, fi_chan);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -2.5e-6, 2.5e-6, U_uA, 0, slot, fv_chan);
			hvvi->SetCurrent( slot, fi_chan, 45e-6, HVVI_RANGE_50UA);
			hvvi->WaitWithSlotWrite(1000 * 3, slot);

            realTarget = -45e-6 * gainAdjustment;
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -5e-6, realTarget + 5e-6, U_uA, 0, slot, fv_chan);
			hvvi->SetCurrent( slot, fi_chan, -45e-6, HVVI_RANGE_50UA);
			hvvi->WaitWithSlotWrite(1000 * 3, slot);
            realTarget = 45e-6 * gainAdjustment;
            hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -5e-6, realTarget + 5e-6, U_uA, 0, slot, fv_chan);

			hvvi->SetCurrent( slot, fi_chan, 0.0e-6, HVVI_RANGE_50UA);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);

			hvvi->SetIClamps  (slot, fi_chan , 100.0, -100.0, HVVI_RANGE_5UA);
			hvvi->SetVClamps  (slot, fi_chan , 3.0, -3.0, HVVI_RANGE_100V);
			hvvi->SetCurrent( slot, fi_chan, 0.0e-6, HVVI_RANGE_5UA);
			hvvi->SetIClamps  (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_5UA);
			hvvi->SetVClamps  (slot, fv_chan, 5.0, -5.0, HVVI_RANGE_100V);
			hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V);

			hvvi->WaitWithSlotWrite(1000 * 5, slot);
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			sprintf(comment,"VF_CH:%d IF_CH:%d, Meas Current 5uA Rng", fv_chan, fi_chan);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -0.25e-6, 0.25e-6, U_uA, 0, slot, fv_chan);
			hvvi->SetCurrent( slot, fi_chan, 4.5e-6, HVVI_RANGE_5UA);
			hvvi->WaitWithSlotWrite(1000 * 5, slot);
            realTarget = -4.5e-6 * gainAdjustment;
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -0.5e-6, realTarget + 0.5e-6, U_uA, 0, slot, fv_chan);
			hvvi->SetCurrent( slot, fi_chan, -4.5e-6, HVVI_RANGE_5UA);
			hvvi->WaitWithSlotWrite(1000 * 5, slot);
            realTarget = 4.5e-6 * gainAdjustment;
			hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
			passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -0.5e-6, realTarget + 0.5e-6, U_uA, 0, slot, fv_chan);

			hvvi->SetCurrent( slot, fi_chan, 0.0e-6, HVVI_RANGE_5UA);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);

			hvvi->SetCurrent( slot, fi_chan, 0.0e-6, HVVI_RANGE_5MA);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);

			if ( Chan_passFlag && OK_for_50mA)
			{
				hvvi->SetIClamps  (slot, fi_chan , 100.0, -100.0, HVVI_RANGE_50MA);
				hvvi->SetVClamps  (slot, fi_chan , 3.0, -3.0, HVVI_RANGE_100V);
				hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_50MA);
				hvvi->SetIClamps  (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_50MA);
				hvvi->SetVClamps  (slot, fv_chan, 5.0, -5.0, HVVI_RANGE_100V);
				hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V);

				hvvi->WaitWithSlotWrite(1000 * 1, slot);
				hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
				sprintf(comment,"VF_CH:%d IF_CH:%d, Meas Current 50mA Rng", fv_chan, fi_chan);
				passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -2.5e-3, 2.5e-3, U_uA, 0, slot, fv_chan);
				hvvi->SetCurrent( slot, fi_chan, 45e-3, HVVI_RANGE_50MA);
				hvvi->WaitWithSlotWrite(1000 * 1, slot);
                realTarget = -45e-3 * gainAdjustment;
				hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
				passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -5e-3, realTarget + 5e-3, U_mA, 0, slot, fv_chan);
				hvvi->SetCurrent( slot, fi_chan, -45e-3, HVVI_RANGE_50MA);
				hvvi->WaitWithSlotWrite(1000 * 1, slot);
                realTarget = 45e-3 * gainAdjustment;
				hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
				passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1,  realTarget -5e-3, realTarget + 5e-3, U_mA, 0, slot, fv_chan);

				hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_50MA);
				hvvi->WaitWithSlotWrite(1000 * 1, slot);

				if (OK_for_500mA)
				{
					hvvi->SetIClamps  (slot, fi_chan , 8.0, -8.0, HVVI_RANGE_500MA);
					hvvi->SetVClamps  (slot, fi_chan , 3.0, -3.0, HVVI_RANGE_100V);
					hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_500MA);
					hvvi->SetIClamps  (slot, fv_chan, 8.0, -8.0, HVVI_RANGE_500MA);
					hvvi->SetVClamps  (slot, fv_chan, 5.0, -5.0, HVVI_RANGE_100V);
					hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V);

					hvvi->WaitWithSlotWrite(1000 * 1, slot);
					hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
					sprintf(comment,"VF_CH:%d IF_CH:%d, Meas Current 500mA Rng", fv_chan, fi_chan);
					passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, -25.0e-3, 25.0e-3, U_uA, 0, slot, fv_chan);
					hvvi->SetCurrent( slot, fi_chan, 50e-3, HVVI_RANGE_500MA);
					hvvi->WaitWithSlotWrite(1000 * 1, slot);
                    realTarget = -50e-3 * gainAdjustment;
					hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
					passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -20e-3, realTarget + 20e-3, U_mA, 0, slot, fv_chan);
					hvvi->SetCurrent( slot, fi_chan, -50e-3, HVVI_RANGE_500MA);
					hvvi->WaitWithSlotWrite(1000 * 1, slot);
                    realTarget = 50e-3 * gainAdjustment;
					hvvi->MeasureCurrent (slot, fv_chan, &measured1, 1, 1);
					passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1,realTarget -20e-3, realTarget + 20e-3, U_mA, 0, slot, fv_chan);

					hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_500MA);
					hvvi->WaitWithSlotWrite(1000 * 1, slot);

					hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_500MA, 20000);
					sprintf(comment,"VF_CH:%d IF_CH:%d, Meas Current 500mA Rng Pulse", fv_chan, fi_chan);

					hvvi->SetMeasure( slot, fv_chan, HVVI_MODE_CURRENT, HVVI_RANGE_500MA);

					tester->ClearSequencer();
					tester->StartSequenceRecording("xyz2");

					hvvi->SetIClamps (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_500MA);
					hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V, 40000);

					hvvi->SetCurrent( slot, fi_chan, 400.0e-3, HVVI_RANGE_500MA, 20000);
					tester->SequenceWait(500.0e-6);
					hvvi->MeasureSetup( slot, fv_chan,HVVI_INTERNAL, 1, 10e-6,SYNCBUS_LINE_1);
					if (g_sysPhx) // phoenix tester
					{
						hvvi->PinMeasureIntoFifo( slot );		//	cause a CPU trigger
					}

					hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_500MA, 20000);
					hvvi->SetIClamps  (slot, fv_chan, 8.0, -8.0, HVVI_RANGE_500MA);
					tester->EndSequenceRecording();

					tester->StartSequence("xyz2");
					tester->WaitForSequencer( 1.0);

                    realTarget = -400.0e-3 * gainAdjustment;
					if (!g_sysPhx) //x-series
					{
						hvvi->ReadMeasured( slot, &measured1, 1);
					}
					else
					{
						hvvi->PinMeasureIntoFifo( slot );		//	cause a CPU trigger
						int	samples = 1;
						hvvi->ReadMeasured( slot, fv_chan, &measured1, samples);
					}

					passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1,realTarget -50e-3, realTarget + 50e-3, U_mA, 0, slot, fv_chan);

					hvvi->WaitWithSlotWrite(1000 * 6, slot);
					hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_500MA, 20000);

					hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_500MA, 20000);
					sprintf(comment,"VF_CH:%d IF_CH:%d, Meas Current 500MA Rng Pulse", fv_chan, fi_chan);

					hvvi->SetMeasure( slot, fv_chan, HVVI_MODE_CURRENT, HVVI_RANGE_500MA);

					tester->ClearSequencer();
					tester->StartSequenceRecording("xyz2");

					hvvi->SetIClamps (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_500MA);
					hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V, 40000);

					hvvi->SetCurrent( slot, fi_chan, -400.0e-3, HVVI_RANGE_500MA, 20000);
					tester->SequenceWait(500.0e-6);
					hvvi->MeasureSetup( slot, fv_chan,HVVI_INTERNAL, 1, 10e-6,SYNCBUS_LINE_1);
					if (g_sysPhx) // phoenix tester
					{
						hvvi->PinMeasureIntoFifo( slot );		//	cause a CPU trigger
					}

					hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_500MA, 20000);
					hvvi->SetIClamps  (slot, fv_chan, 8.0, -8.0, HVVI_RANGE_500MA);
					tester->EndSequenceRecording();

					tester->StartSequence("xyz2");
					tester->WaitForSequencer( 1.0);

                    realTarget = 400.0e-3 * gainAdjustment;
					if (!g_sysPhx) //x-series
					{
						hvvi->ReadMeasured( slot, &measured1, 1);
					}
					else
					{
						int	samples = 1;
						hvvi->ReadMeasured( slot, fv_chan, &measured1, samples);
					}

					passFlag &= tester->DLog(HVVICK_AUTONUM, comment, measured1, realTarget -50e-3, realTarget + 50e-3, U_mA, 0, slot, fv_chan);

					hvvi->WaitWithSlotWrite(1000 * 6, slot);
					hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_500MA, 20000);

				} // if (OK_for_500mA)


				hvvi->SetIClamps  (slot, fv_chan, 100.0, -100.0, HVVI_RANGE_5MA);
				hvvi->SetVClamps  (slot, fv_chan, 5.0, -5.0, HVVI_RANGE_100V);
				hvvi->SetVoltage( slot, fv_chan, 1.0, HVVI_RANGE_10V);
				hvvi->SetIClamps  (slot, fi_chan , 100.0, -100.0, HVVI_RANGE_5MA);
				hvvi->SetVClamps  (slot, fi_chan , 3.0, -3.0, HVVI_RANGE_100V);
				hvvi->SetCurrent( slot, fi_chan, 0.2e-3, HVVI_RANGE_5MA);
			}
            else 
            {
				tester->DLogFailMessage(slot, i, 0, "50mA & 500mA Chan to Chan", "Skipped due fails at lower current");
			}

			hvvi->SetCurrent( slot, fi_chan, 0.0e-3, HVVI_RANGE_5MA);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			hvvi->SetRelays( slot, fi_chan, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
			hvvi->SetRelays( slot, fv_chan, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			hvvi->GateOff( slot, fi_chan);
			hvvi->GateOff( slot, fv_chan);			
		} // for i loop
	hvvi->BoardInit( slot);
	g_passFlag &= passFlag;
	return passFlag;
}

bool TestClampAlarms( UINT slot)
{
    char comment[512];
	BOOL passFlag = TRUE;
	int channels = 8;
	BOOL Clamped;
	STEPREG A_state;

	tester->DLogTestTitle("hvvi_ck: Clamp Alarms");

    if (!g_sysPhx)//x-series
    {
        if(tasktrace) std::cout<<"x-series tester"<<endl;
        if (sba->IsDutSiteOff()) 
        {
    		tester->DLogFailMessage(slot, 0, 0,	"hvvi_ck", "Dut Site does not have Power");
    		return FALSE;
        }
    }
    //either phx or x-series    
    hvvi->BoardInit( slot);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);
    sprintf(comment,"Channels 1 & 2");  //  ???????

    hvvi->GateOn( slot, 1);
    hvvi->GateOn( slot, 2);

    hvvi->SetIClamps  (slot, 1 , 100.0, -100.0, HVVI_RANGE_5MA);
    hvvi->SetVClamps  (slot, 1 , 5.0, -5.0, HVVI_RANGE_100V);
    hvvi->SetVoltage( slot, 1, 0.0, HVVI_RANGE_10V, 20000);
    hvvi->SetIClamps  (slot, 2 , 100.0, -100.0, HVVI_RANGE_5MA);
    hvvi->SetVClamps  (slot, 2 , 10.0, -10.0, HVVI_RANGE_100V);
    hvvi->SetVoltage( slot, 2, 0.0, HVVI_RANGE_10V, 20000);
	hvvi->WaitWithSlotWrite(1000 * 5, slot);
    hvvi->ClearClampAlarms( slot);
	hvvi->WaitWithSlotWrite(1000 * 5, slot);
    Clamped = hvvi->ClampAlarms( slot);
    if ( Clamped)
    {
        // fail
    }
    for (int i = 1 ; i <= channels ; i++)
    {
        hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_5MA);
        hvvi->SetVClamps  (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
        hvvi->SetCurrent( slot, i, 1e-3, HVVI_RANGE_5MA, 20000);
        hvvi->GateOn( slot, i);
        hvvi->ClearClampAlarms( slot);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
        A_state = hvvi->ClampAlarms( slot, i);
        passFlag &= tester->DLog(abs(HVVICK_AUTONUM),"Clamp Alarm", A_state, 1, 1, U_INT, "Plus Clamp", slot, i); 

        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_10V);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
        hvvi->ClearClampAlarms( slot);
        Clamped = hvvi->ClampAlarms( slot);
        passFlag &= tester->DLog(HVVICK_AUTONUM,"ClearClampAlarms", Clamped, FALSE, FALSE , U_INT, 0, slot, i); 

        hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_5MA);
        hvvi->SetVClamps  (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
        hvvi->SetCurrent( slot, i, -1e-3, HVVI_RANGE_5MA, 20000);
        hvvi->ClearClampAlarms( slot);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
        A_state = hvvi->ClampAlarms( slot, i);
        passFlag &= tester->DLog(HVVICK_AUTONUM,"Clamp Alarm", A_state, 2, 2, U_INT, "Minus Clamp", slot, i); 

        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_10V);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
        hvvi->ClearClampAlarms( slot);
        Clamped = hvvi->ClampAlarms( slot);
        passFlag &= tester->DLog(HVVICK_AUTONUM,"ClearClampAlarms", Clamped, FALSE, FALSE, U_INT, 0, slot, i);
        hvvi->GateOff( slot, i);
    } // i loop
	hvvi->BoardInit( slot);
	g_passFlag &= passFlag;
	return passFlag;
}

bool TestGateAlarms( UINT slot)
{
BOOL passFlag = TRUE;
int channels = 8;
BOOL G_state = 0;
// STEPREG WD_state;

	tester->DLogTestTitle("hvvi_ck: Gate Alarms");

	hvvi->BoardInit( slot);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);

    if (!g_sysPhx)//x-series
    {
        if(tasktrace) std::cout<<"x-series tester"<<endl;
        if (sba->IsDutSiteOff()) 
        {
    		tester->DLogFailMessage(slot, 0, 0,
    			"hvvi_ck", "Dut Site does not have Power");
    		return FALSE;
        }
    }
    //either x-series or phx
    for (int i = 1 ; i <= channels ; i++)
    {
        hvvi->ClearGateAlarms( slot);
        hvvi->SetIClamps  (slot, i , 9.0, -9.0, HVVI_RANGE_500MA);
        hvvi->SetVClamps  (slot, i , 5.0, -5.0, HVVI_RANGE_100V);
        hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_10V, 40000);
        hvvi->GateOn( slot, i);
		hvvi->WaitWithSlotWrite(1000 * 12, slot);
        G_state = hvvi->GateAlarms( slot, i);
        passFlag &= tester->DLog(abs(HVVICK_AUTONUM), "GateAlarms", G_state, FALSE, FALSE, U_INT, 0, slot, i);

		tester->ClearSequencer();
        tester->StartSequenceRecording("trip");
            hvvi->SetIClamps  (slot, i , 20.0, -20.0, HVVI_RANGE_500MA);
			tester->SequenceWait(10500.0e-6);
        tester->EndSequenceRecording();

        tester->StartSequence("trip");
        tester->WaitForSequencer( 1.0);
        hvvi->SetIClamps  (slot, i , 9.0, -9.0, HVVI_RANGE_500MA);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);

        G_state = hvvi->GateAlarms( slot, i);
        passFlag &= tester->DLog(HVVICK_AUTONUM, "GateAlarms", G_state, TRUE, TRUE, U_INT, 0, slot, i);
        hvvi->ClearGateAlarms( slot);
        G_state = hvvi->GateAlarms( slot, i);
        passFlag &= tester->DLog(HVVICK_AUTONUM, "ClearGateAlarms", G_state, FALSE, FALSE, U_INT, 0, slot, i);
        hvvi->GateOff( slot, i);
    }

	hvvi->BoardInit( slot);
	g_passFlag &= passFlag;
	return passFlag;
}

bool TestSyncBus(UINT slot)
{
char message[512];
BOOL passFlag = TRUE;
double measured1;
int i, j = 0;
// USHORT s_count1, s_count2, s_count3;
// USHORT full_flag, empty_flag;
// USHORT int_result[16];
// short signed_result;
double f_val, exp_val;
double bw = 20e3;
int fv_chan = 1;
int samples;
double results[64];
UINT sbaSlot;

	tester->DLogTestTitle("hvvi_ck: Sync Bus");

    if (!g_sysPhx)//x-series
    {
        if(tasktrace) std::cout<<"x-series tester"<<endl;
    	sbaSlot = SbaSlotForCageSlot(slot);
        if (sba->IsDutSiteOff())
        {
    		tester->DLogFailMessage(slot, 0, 0,
    			"hvvi_ck", "Dut Site does not have Power");
    		return FALSE;
        }
    }

    if (!g_sysPhx) //x-series or phx
 		sba->BoardInit(sbaSlot);
    else //phx system
	{
        g_sync->syncBusInit(slot);
		PhxXAdapterUtils::PhxWriteReg(0x204, slot, 0, 0x3000000); // CPIxp:ETX_CSR: for all SYNC: loop TX data on to RX data
		PhxXAdapterUtils::PhxWriteReg(0x130, slot, 1, 0xaaaaaaaa); // CPIxp:XSYNCEN: for all SYNC: trigger to x-instrument is enabled (RX) normal mode
	}

    hvvi->BoardInit( slot);

    hvvi->SetIClamps  (slot, fv_chan, 50.0, -50.0, HVVI_RANGE_5MA);
    hvvi->SetVClamps  (slot, fv_chan, 10.0, -4.0, HVVI_RANGE_100V);

    hvvi->SetVoltage (slot, fv_chan, 0.0, HVVI_RANGE_10V, bw);
    hvvi->GateOn(slot, fv_chan);
    hvvi->SetMeasure( slot, fv_chan, HVVI_MODE_VOLTAGE, HVVI_RANGE_10V);

// SPR 87306 ----------
	if (!g_sysPhx) //x-series
	{
    hvvi->MeasureSetup(slot,fv_chan,HVVI_ASYNC_TRIGGER,1,5.04e-6,(SYNCBUS_LINE)(0),TRUE);
    
    if (!g_sysPhx) //x-series
		{
        //tester->TriggerSyncBus(sbaSlot,(SYNCBUS_LINE) (0));
        g_sync->syncBusMasterEnable(sbaSlot, (SYNCBUS_LINE) (0));// by default the source is SBA_SS_CPU
		}
		else //phx system
		{
        PhxXAdapterUtils::generateEvant(slot, 0x1); // CPIxp:EVGEN: generate SYNC1 signal as pulse
		}
	}

	hvvi->WaitWithSlotWrite(10, slot);
// --------------------

		for (i = 1 ; i <= 8 ; i++)
		{
			f_val = i * 1.0;
			hvvi->SetVoltage( slot, fv_chan, f_val, HVVI_RANGE_10V, bw);
			hvvi->WaitWithSlotWrite(900, slot);

			hvvi->MeasureSetup(slot,fv_chan,HVVI_ASYNC_TRIGGER,1,5.04e-6,(SYNCBUS_LINE)(i-1),TRUE);
			// Pulse appropriate CPU Trigger Register Bit
		    if (!g_sysPhx) //x-series
			{
                //tester->TriggerSyncBus(sbaSlot,(SYNCBUS_LINE) (i-1));
                g_sync->syncBusCPUTrigger(sbaSlot,(SYNCBUS_LINE) (i-1));
			}
		    else //phx system
			{
		        PhxXAdapterUtils::generateEvant(slot,(0x1 << (i-1))); // CPIxp:EVGEN: generate SYNCi signal as pulse
			}

			hvvi->WaitWithSlotWrite(10, slot);
			if (!g_sysPhx) //x-series
			{
				hvvi->ReadMeasured( slot, &measured1, 1);
			}
			else
			{
				samples = 1;
				hvvi->ReadMeasured( slot, fv_chan, &measured1, samples);
			}

            //The measure Gain is  biased 5% low. the limits in calibration take this into account.
			exp_val = f_val;
            double hiLimit = exp_val + 0.4;
            double loLimit = exp_val - 0.4;
			if (!g_sysPhx) //x-series
			{
				hiLimit = (exp_val * 0.95) + 0.4;
				loLimit = (exp_val * 0.95) - 0.4;
			}

            sprintf(message,"SyncBus Line %d", i);
			passFlag &= tester->DLog( HVVICK_AUTONUM,"SyncBus Mode 2",measured1,loLimit,hiLimit,U_V,message,slot,fv_chan);
		}

		for (i = 1 ; i <= 8 ; i++)
		{
			f_val = i * (-1.0);
			hvvi->SetVoltage( slot, fv_chan, f_val, HVVI_RANGE_10V, bw);
			hvvi->WaitWithSlotWrite(900, slot);

			samples = 5;
			hvvi->MeasureSetup(slot,fv_chan,HVVI_SYNC,samples,5.04e-6,(SYNCBUS_LINE)(i-1),TRUE);

			// Pulse appropriate CPU Trigger Register Bit
			for (j = 1 ; j <= samples ; j++) 
            {
			    if (!g_sysPhx) //x-series
                    //tester->TriggerSyncBus(sbaSlot,(SYNCBUS_LINE) (i-1));
                    g_sync->syncBusCPUTrigger(sbaSlot,(SYNCBUS_LINE) (i-1));
			    else //phx system
					PhxXAdapterUtils::generateEvant(slot,(0x1 << (i-1))); // CPIxp:EVGEN: generate SYNCi signal as pulse
			    hvvi->WaitWithSlotWrite(100, slot);
			}
			if (!g_sysPhx) //x-series
			{
			hvvi->ReadMeasured( slot, results, samples);
			}
			else
			{
				hvvi->ReadMeasured( slot, fv_chan, results, samples);
			}

            //The measure Gain is  biased 5% low. the limits in calibration take this into account.
			exp_val = f_val;
            double hiLimit = exp_val + 0.4;
            double loLimit = exp_val - 0.4;
			if (!g_sysPhx) //x-series
			{
				hiLimit = (exp_val * 0.95) + 0.4;
				loLimit = (exp_val * 0.95) - 0.4;
			}

			sprintf(message,"SyncBus Line %d", i);
			passFlag &= tester->DLog( HVVICK_AUTONUM,"SyncBus Mode 3",results[0],loLimit,hiLimit,U_V,message,slot,fv_chan);
		}		

		// finish
		hvvi->SetVoltage( slot, fv_chan, 0.0, HVVI_RANGE_10V, 40000);
		hvvi->BoardInit( slot);
		if(g_sysPhx) //phx system
		{
			PhxXAdapterUtils::PhxWriteReg(0x204, slot, 0, 0x2000000); // CPIxp:ETX_CSR: for all SYNC: disable loop TX data on to RX data
			PhxXAdapterUtils::PhxWriteReg(0x130, slot, 1, 0x88888888); // CPIxp:XSYNCEN: for all SYNC: both directions TX and RX is off
		}

	g_passFlag &= passFlag;
	return passFlag;
}

#define SHORT_THRESHOLD 8.0
static BOOL AmplifierShort(UINT slot) 
{
    BOOL passFlag = TRUE;
	hvvi->WaitWithSlotWrite(1000 * 100, slot);
    for (UINT i = 1 ; i <= HVVI_PINS ; i++)
    {
        double volts = hvvi->MeasureVoltage(slot, i, HVVI_RANGE_100V);
		passFlag &= tester->DLog (abs(HVVICK_AUTONUM), "Voltage After Init", volts, -SHORT_THRESHOLD, SHORT_THRESHOLD, U_V, 0, slot, i);

		hvvi->WaitWithSlotWrite(1000 * 1, slot);
    }
    return ! passFlag;
}

CCV_STATE InitializeHvviChecker (UINT slot, SYS_TYPE system)
{
	g_passFlag = TRUE;
    tester->DLogTestTitle("hvvi_ck: Initialization");

    if (!g_sysPhx) //x-series
    {
        if (sba->IsDutSiteOff())
        {
		    tester->DLogFailMessage(slot, 0, 0,	"Dut Site Power Off: Checker requires Dut Power","Please turn on Dut Power and restart checker.");
            return CCV_ABORTED;
        }
    }

    hvvi->BoardInit (slot);

	// Check high voltage
    if (! hvvi->IsHighPowerOn(slot))
    {
		tester->DLogFailMessage(slot, 0, 0, "HVVI High Voltage Supply is Off", "Checker requires High Power");
        return CCV_ABORTED;
    }

	StiHvviBoard* hvviBoard = (StiHvviBoard*) hvvi->GetBoard(slot);
	if (hvviBoard)
	{
		g_calibrationStateMap[slot] = hvviBoard->GetCalibrated();
		hvviBoard->SetCalibrated(CCV_NOT_RUN);
	}
    if (AmplifierShort(slot))
    {
		tester->DLogFailMessage(slot, 0, 0,	"HVVI Amplifier Short detected", "Aborting to avoid system damage");
        return CCV_FAILED;
    }
    return CCV_PASSED;
}

//static BOOL RelayStatus(UINT slot)
bool RelayStatus(UINT slot)
{
    BOOL passFlag = TRUE;

    tester->DLogTestTitle("hvvi_ck: Relay Status");

    if (!g_sysPhx) //x-series
    {
    	UINT sbaSlot = SbaSlotForCageSlot(slot);
        STEPREG reg;

        if(tasktrace) std::cout<<"x-series tester"<<endl;
        sba->ReadRegister (sbaSlot, BUS_RELAY_CONTROL, &reg);
        passFlag &= tester->DLog (HVVICK_AUTONUM, "Sba DVM Relays Status",     reg, 0xFFFF, 0xFFFF, U_HEX16, 0, slot, 0);
        sba->ReadRegister (sbaSlot, MEASURE_RELAY_CONTROL, &reg);
        passFlag &= tester->DLog (HVVICK_AUTONUM, "Sba Measure Relays Status", reg, 0x000F, 0xFFFF, U_HEX16, 0, slot, 0);
    }
    else //phx system
    {
    	UINT thctlSlot = (slot < 32) ? 30 : 62;
    	UINT reg;

        if(tasktrace) std::cout<<"Phoenix tester"<<endl;
        reg = PhxXAdapterUtils::PhxReadReg(0x40c, thctlSlot, 2) & 0x55555; // TH_DC_DMM: K46,K45,K3,K2,K42,K43,K4,K1,K41,K44
        passFlag &= tester->DLog (HVVICK_AUTONUM, "THCTL DVM Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x410, thctlSlot, 2) & 0x15555; // TH_DC_GLBL: K27,K28,K29,K23,K19,K22,K26,K24,K25
        passFlag &= tester->DLog (HVVICK_AUTONUM, "THCTL Cal Bus Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x414, thctlSlot, 2) & 0x55555; // TH_DC_ABUS: K39,K34,K35,K38,K36,K37,K30,K31,K32
        passFlag &= tester->DLog (HVVICK_AUTONUM, "THCTL Analog Bus Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x418, thctlSlot, 2) & 0x1444; // TH_DC_VSRC: K48,K14,K12,K15
        passFlag &= tester->DLog (HVVICK_AUTONUM, "THCTL Voltage Source Relays 1 Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x464, thctlSlot, 2) & 0x6000000; // TH_DC_S4CSR: K9,K11
        passFlag &= tester->DLog (HVVICK_AUTONUM, "THCTL Voltage Source Relays 2 Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x41C, thctlSlot, 2) & 0x4; // TH_DC_ISRC: K16
        passFlag &= tester->DLog (HVVICK_AUTONUM, "THCTL Current Source Relays 1 Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x434, thctlSlot, 2) & 0x1c000000; // TH_DC_S1CSR: K17,VHS_I,VHF_I
        passFlag &= tester->DLog (HVVICK_AUTONUM, "THCTL Current Source Relays 2 Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x420, thctlSlot, 2) & 0x155; // TH_DC_REFR: K18,K51,K20,K21,K50
        passFlag &= tester->DLog (HVVICK_AUTONUM, "THCTL Reference Resistors Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x424, thctlSlot, 2) & 0x155; // TH_DC_VMTR: K5,K47,K6,K8,K7
        passFlag &= tester->DLog (HVVICK_AUTONUM, "THCTL Voltmeter Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x104, slot, 1) & 0xf155; // CPIxp: XCAL_CSR: KB3,KB4,KB5,KB2,KB1,KB6,KB7,KB9,KB8
        passFlag &= tester->DLog (HVVICK_AUTONUM, "HVVIx (CPIxp) Cal and Analog Bus Relays Status", reg, 0, 0, U_HEX16, 0, slot, 0);
    }
    return passFlag;
}


bool CleanupHvviChecker(UINT slot)
{
//	hvvi->BoardInit( slot);
	bool testPassed = TRUE;  // RelayStatus(slot);
	
    StiHvviBoard* hvviBoard = (StiHvviBoard*) hvvi->GetBoard(slot);
	CCV_STATE calState(CCV_NONE);
	CalibrationStateMap::iterator calStateItr(g_calibrationStateMap.find(slot));
	if (calStateItr != g_calibrationStateMap.end())
		calState = calStateItr->second;
	if (hvviBoard && calState != CCV_NONE)
	{
		hvviBoard->SetCalibrated(calState);
	}
	g_passFlag &= testPassed;
	return testPassed;
}

///////////////////////////////////////////////////////////////////////////////
// Power Rails section
///////////////////////////////////////////////////////////////////////////////

static const char * g_railsStrings[] =
{
"Power Rails: +120V,-60V",
"Power Rails: +60V,-120V",
"Power Rails: +60V,-60V",
"Power Rails: +120V,-120V"
};

static const char* GetRailsString (HVVI_POWER_RAIL rail)
{
    if (rail < HVVI_RAIL_MAX)
        return g_railsStrings[rail];
    return NULL;
}

//=============================================================================
// Test Power Rails Switches
//=============================================================================
bool TestPowerRails (UINT slot)
{
	char comment[512];
	double measured;
	int m_time = 20;
	int channels = 8;
	double maxValue, minValue, testVoltage;
    double gainAdjustment = 1.0;
	if (!g_sysPhx)//x-series
	{
		gainAdjustment = 0.95;
	}

	bool passFlag = true;

	tester->DLogTestTitle("hvvi_ck: Power Rail Switches");

	hvvi->BoardInit(slot);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);

	for (int i = 1 ; i <= channels ; i++)
	{
		int testINum = abs(HVVICK_AUTONUM);

		hvvi->GateOn(slot, i);
		hvvi->SetIClamps(slot, i, 100.0, -100.0, HVVI_RANGE_500UA);
		hvvi->SetVClamps(slot, i, 10.0, -10.0, HVVI_RANGE_100V);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V);

		for (int k = HVVI_RAIL_POSITIVE ; k < HVVI_RAIL_MAX ; k++)
		{
			sprintf(comment, "100V Range, %s", GetRailsString((HVVI_POWER_RAIL) k));

			hvvi->SetPowerRails(slot, i, (HVVI_POWER_RAIL) k);
			hvvi->RailsMaxMin((HVVI_POWER_RAIL) k, maxValue, minValue);
			hvvi->WaitWithSlotWrite(1000 * m_time, slot);

			testVoltage = 100.0;
			hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_100V, 80000);
			hvvi->WaitWithSlotWrite(1000 * m_time, slot);
			hvvi->MeasureVoltage (slot, i, &measured, HVVI_RANGE_100V, 1, 10e-6);
			if (maxValue < 100)
				testVoltage = 55.0;
			passFlag &= tester->DLog(testINum, comment, measured, (testVoltage*gainAdjustment - 5.0), (testVoltage*gainAdjustment + 5.0), U_V, 0, slot ,i);
			testINum = HVVICK_AUTONUM;

			testVoltage = -100.0;
			hvvi->SetVoltage( slot, i, testVoltage, HVVI_RANGE_100V, 80000);
			hvvi->WaitWithSlotWrite(1000 * m_time, slot);
			hvvi->MeasureVoltage (slot, i, &measured, HVVI_RANGE_100V, 1, 10e-6);
			if (minValue > -100)
				testVoltage = -55.0;
			passFlag &= tester->DLog(testINum, comment, measured, (testVoltage*gainAdjustment - 5.0), (testVoltage*gainAdjustment + 5.0), U_V, 0, slot ,i);
			hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V);
			hvvi->WaitWithSlotWrite(1000 * m_time, slot);
		}

		hvvi->SetVoltage (slot, i, 0.0, HVVI_RANGE_100V, 80000);
		hvvi->WaitWithSlotWrite(1000 * m_time, slot);
		hvvi->GateOff (slot, i);
		hvvi->SetPowerRails(slot, i, (HVVI_POWER_RAIL) HVVI_RAIL_POSITIVE);
	}

	hvvi->BoardInit(slot);
	g_passFlag &= passFlag;
	return passFlag;
}

///////////////////////////////////////////////////////////////////////////////
// Intelligent Power Metering Section
///////////////////////////////////////////////////////////////////////////////

// Constants
//============================================
#define IPM_CONT_MODE					1
#define IPM_START_METERING				2
#define IPM_TIME_CODE					0x1933*4
#define IPM_READ_STATUS					8
#define IPM_ADC_DIRECT					0x10
#define IPM_OVERHEAT					0x4000
#define IPM_FIFO_RESET					0x8000
#define IPM_FIFO_EMPTY_CODE				0x0E0D

#define IPM_POWER_THRESHOLD_DEFAULT		0x623
#define IPM_VOLTAGE_ZERO_CODE_DEFAULT	0x7FF
#define IPM_CURRENT_ZERO_CODE_DEFAULT	0x7FF
#define IPM_COOLING_CONSTANT_DEFAULT	0x400

#define IPM_V_MAX_ADC					125.0 		// V
#define IPM_I_MAX_ADC					0.8333333	// A

#define IPM_POWER_UNIT					0.006364042 // W  = IPM_V_MAX_ADC * IPM_I_MAX_ADC * 256 / 4190209
#define IPM_P_TOLERANCE					0.3 		// W
#define IPM_V_TOLERANCE					10.0 		// V, 10% of 100 V
#define IPM_I_TOLERANCE1				0.01		// A,
#define IPM_I_TOLERANCE2				0.08		// A, 16% of 0.5 A

#define IPM_ENA_POWER_CODE_TEST     	0			// enable power code test (when 1)

// Macros
//=====================================================================
// Voltage ADC Code = 4095 * (IPM_V_MAX_ADC - V) / (2 * IPM_V_MAX_ADC)
// Current ADC Code = 4095 * (IPM_I_MAX_ADC + I) / (2 * IPM_I_MAX_ADC)
// IPM Power Code Unit = IPM_POWER_UNIT Watt
//=====================================================================
#define IPM_V_ADC_CODE(a)	(STEPREG)(4095 * (IPM_V_MAX_ADC - (a)) / (2 * IPM_V_MAX_ADC) + 0.5)	// a unit: V
#define IPM_I_ADC_CODE(a)	(STEPREG)(4095 * (IPM_I_MAX_ADC + (a)) / (2 * IPM_I_MAX_ADC) + 0.5)	// a unit: A
#define IPM_POWER_CODE(a)	(STEPREG)((a) / IPM_POWER_UNIT + 0.5)								// a unit: W

// Read Power Metering ADC code
//=============================================================================
static void Read_IPM_ADC_Code (UINT slot, UINT pin, STEPREG &code, bool is_current_code)
{
	if (is_current_code)
		hvvi->WriteRegister(slot, IPM_ADC_CONTROL_DATA, 0x800 * (pin-1) + 0x8710); // choose ADC current channel for conversion
	else
		hvvi->WriteRegister(slot, IPM_ADC_CONTROL_DATA, 0x800 * (pin-1) + 0x8310); // choose ADC voltage channel for conversion
	hvvi->WaitWithSlotWrite(4, slot);
	hvvi->WriteRegister(slot, IPM_ADC_CONTROL_DATA, 0); // make ADC conversion
	hvvi->WaitWithSlotWrite(4, slot);
	hvvi->ReadRegister(slot, IPM_ADC_CONTROL_DATA, &code); // read ADC code
	hvvi->WaitWithSlotWrite(4, slot);
}

// Calculate voltage from ADC code
//=============================================================================
static inline double IPM_ADC_Voltage(STEPREG &code)
{
	return (IPM_V_MAX_ADC - (double)(code & 0xfff) * 2 * IPM_V_MAX_ADC / 4095.0);
}

// Calculate current from ADC code
//=============================================================================
static inline double IPM_ADC_Current(STEPREG &code)
{
	return ((double)(code & 0xfff) * 2 * IPM_I_MAX_ADC / 4095.0 - IPM_I_MAX_ADC);
}

#if IPM_ENA_POWER_CODE_TEST != 0
// Calculate power code from ADC voltage and current codes
//=============================================================================
static STEPREG IPM_Power_Code(STEPREG &code_v, STEPREG &code_i)
{
	STEPREG code_v_, code_i_;

	if (code_v <= IPM_VOLTAGE_ZERO_CODE_DEFAULT)
		code_v_ = IPM_VOLTAGE_ZERO_CODE_DEFAULT - code_v;
	else
		code_v_ = code_v - IPM_VOLTAGE_ZERO_CODE_DEFAULT;

	if (code_i >= IPM_CURRENT_ZERO_CODE_DEFAULT)
		code_i_ = code_i - IPM_VOLTAGE_ZERO_CODE_DEFAULT;
	else
		code_i_ = IPM_VOLTAGE_ZERO_CODE_DEFAULT - code_i;

	return ((unsigned)code_v_ * (unsigned)code_i_) / 256;
}
#endif // IPM_ENA_POWER_CODE_TEST

//=============================================================================
// Test Intelligent Power Metering (IPM)
//=============================================================================
bool TestPowerMetering (UINT slot)
{
	#define IPM_VALUE_SIZE 9

	// Force Voltages
	const double V_Value[IPM_VALUE_SIZE] = {-60.0, -40.0, -30.0, -20.0, 0.0, 20.0, 30.0, 40.0, 60.0}; // unit: V
	// Force Voltages for check voltage ADC codes
	const double V_ADC_Check[3] = {0, 100, -100}; // unit: V
	// Force Currents for check current ADC codes
	const double I_ADC_Check[3] = {0, 0.5, -0.5}; // unit: A

	// Minimum Powers
	const STEPREG P_Min[IPM_VALUE_SIZE] = {
		IPM_POWER_CODE(3600.0/20000 - IPM_P_TOLERANCE), IPM_POWER_CODE(1600.0/20000 - IPM_P_TOLERANCE), IPM_POWER_CODE( 900.0/20000 - IPM_P_TOLERANCE),
		IPM_POWER_CODE( 400.0/20000 - IPM_P_TOLERANCE), IPM_POWER_CODE(   0.0       - IPM_P_TOLERANCE), IPM_POWER_CODE( 400.0/20000 - IPM_P_TOLERANCE),
		IPM_POWER_CODE( 900.0/20000 - IPM_P_TOLERANCE), IPM_POWER_CODE(1600.0/20000 - IPM_P_TOLERANCE), IPM_POWER_CODE(3600.0/20000 - IPM_P_TOLERANCE)};
	// Maximum Powers
	const STEPREG P_Max[IPM_VALUE_SIZE] = {
		IPM_POWER_CODE(3600.0/20000 + IPM_P_TOLERANCE), IPM_POWER_CODE(1600.0/20000 + IPM_P_TOLERANCE), IPM_POWER_CODE( 900.0/20000 + IPM_P_TOLERANCE),
		IPM_POWER_CODE( 400.0/20000 + IPM_P_TOLERANCE), IPM_POWER_CODE(   0.0       + IPM_P_TOLERANCE), IPM_POWER_CODE( 400.0/20000 + IPM_P_TOLERANCE),
		IPM_POWER_CODE( 900.0/20000 + IPM_P_TOLERANCE), IPM_POWER_CODE(1600.0/20000 + IPM_P_TOLERANCE), IPM_POWER_CODE(3600.0/20000 + IPM_P_TOLERANCE)};
	// Minimum ADC codes for voltages
	const STEPREG V_ADC_CODE_Min[IPM_VALUE_SIZE] = {
		IPM_V_ADC_CODE(-60.0 + IPM_V_TOLERANCE), IPM_V_ADC_CODE(-40.0 + IPM_V_TOLERANCE), IPM_V_ADC_CODE(-30.0 + IPM_V_TOLERANCE),
		IPM_V_ADC_CODE(-20.0 + IPM_V_TOLERANCE), IPM_V_ADC_CODE(  0.0 + IPM_V_TOLERANCE), IPM_V_ADC_CODE( 20.0 + IPM_V_TOLERANCE),
		IPM_V_ADC_CODE( 30.0 + IPM_V_TOLERANCE), IPM_V_ADC_CODE( 40.0 + IPM_V_TOLERANCE), IPM_V_ADC_CODE( 60.0 + IPM_V_TOLERANCE)};
	// Maximum ADC codes for voltages
	const STEPREG V_ADC_CODE_Max[IPM_VALUE_SIZE] = {
		IPM_V_ADC_CODE(-60.0 - IPM_V_TOLERANCE), IPM_V_ADC_CODE(-40.0 - IPM_V_TOLERANCE), IPM_V_ADC_CODE(-30.0 - IPM_V_TOLERANCE),
		IPM_V_ADC_CODE(-20.0 - IPM_V_TOLERANCE), IPM_V_ADC_CODE(  0.0 - IPM_V_TOLERANCE), IPM_V_ADC_CODE( 20.0 - IPM_V_TOLERANCE),
		IPM_V_ADC_CODE( 30.0 - IPM_V_TOLERANCE), IPM_V_ADC_CODE( 40.0 - IPM_V_TOLERANCE), IPM_V_ADC_CODE( 60.0 - IPM_V_TOLERANCE)};
	// Minimum ADC codes for currents
	const STEPREG I_ADC_CODE_Min[IPM_VALUE_SIZE] = {
		IPM_I_ADC_CODE(-60.0/20000 - IPM_I_TOLERANCE1), IPM_I_ADC_CODE(-40.0/20000 - IPM_I_TOLERANCE1), IPM_I_ADC_CODE(-30.0/20000 - IPM_I_TOLERANCE1),
		IPM_I_ADC_CODE(-20.0/20000 - IPM_I_TOLERANCE1), IPM_I_ADC_CODE(  0.0       - IPM_I_TOLERANCE1), IPM_I_ADC_CODE( 20.0/20000 - IPM_I_TOLERANCE1),
		IPM_I_ADC_CODE( 30.0/20000 - IPM_I_TOLERANCE1), IPM_I_ADC_CODE( 40.0/20000 - IPM_I_TOLERANCE1), IPM_I_ADC_CODE( 60.0/20000 - IPM_I_TOLERANCE1)};
	// Maximum ADC codes for currents
	const STEPREG I_ADC_CODE_Max[IPM_VALUE_SIZE] = {
		IPM_I_ADC_CODE(-60.0/20000 + IPM_I_TOLERANCE1), IPM_I_ADC_CODE(-40.0/20000 + IPM_I_TOLERANCE1), IPM_I_ADC_CODE(-30.0/20000 + IPM_I_TOLERANCE1),
		IPM_I_ADC_CODE(-20.0/20000 + IPM_I_TOLERANCE1), IPM_I_ADC_CODE(  0.0       + IPM_I_TOLERANCE1), IPM_I_ADC_CODE( 20.0/20000 + IPM_I_TOLERANCE1),
		IPM_I_ADC_CODE( 30.0/20000 + IPM_I_TOLERANCE1), IPM_I_ADC_CODE( 40.0/20000 + IPM_I_TOLERANCE1), IPM_I_ADC_CODE( 60.0/20000 + IPM_I_TOLERANCE1)};
	// Minimum ADC codes for check voltage ADC codes
	const STEPREG V_ADC_CODE_Min_Check[3] =
		{IPM_V_ADC_CODE(0 + IPM_V_TOLERANCE), IPM_V_ADC_CODE(100 + IPM_V_TOLERANCE), IPM_V_ADC_CODE(-100 + IPM_V_TOLERANCE)}; // unit: V
	// Maximum ADC codes for check voltage ADC codes
	const STEPREG V_ADC_CODE_Max_Check[3] =
		{IPM_V_ADC_CODE(0 - IPM_V_TOLERANCE), IPM_V_ADC_CODE(100 - IPM_V_TOLERANCE), IPM_V_ADC_CODE(-100 - IPM_V_TOLERANCE)}; // unit: V
	// Minimum ADC codes for check current ADC codes
	const STEPREG I_ADC_CODE_Min_Check[3] =
		{IPM_I_ADC_CODE(0 - IPM_I_TOLERANCE2), IPM_I_ADC_CODE(0.5 - IPM_I_TOLERANCE2), IPM_I_ADC_CODE(-0.5 - IPM_I_TOLERANCE2)}; // unit: A
	// Maximum ADC codes for check current ADC codes
	const STEPREG I_ADC_CODE_Max_Check[3] =
		{IPM_I_ADC_CODE(0 + IPM_I_TOLERANCE2), IPM_I_ADC_CODE(0.5 + IPM_I_TOLERANCE2), IPM_I_ADC_CODE(-0.5 + IPM_I_TOLERANCE2)}; // unit: A

	// Variables
	char comment[512];
	STEPREG code, code_v, code_i, code_pw, code_ipm;
	int m_time = 4;
	int channels = 8;
	int testINum, text_size, i, j;
	bool passFlag = true;
	double bandWidth = 20.9 KHz;
    double ADC_voltage, ADC_current;
    double measured_v, measured_i;

	tester->DLogTestTitle("hvvi_ck: Intelligent Power Metering");

	// Init board
	hvvi->BoardInit(slot);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);

	//=============== Test init values and state ===============

		//----- Check mode and time code -----
	hvvi->ReadRegister(slot, IPM_MODE_TIME, &code);
	passFlag &= tester->DLog(abs(HVVICK_AUTONUM), "Check Power Metering Mode Code", code & (IPM_CONT_MODE | IPM_START_METERING),
							  IPM_CONT_MODE, IPM_CONT_MODE, U_HEX16, 0, slot, 0);
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Power Metering Time Code", code/4, IPM_TIME_CODE/4, IPM_TIME_CODE/4, U_HEX16, 0, slot, 0);
	hvvi->WriteRegister(slot, IPM_MODE_TIME, IPM_TIME_CODE); // reset continuous mode
	hvvi->WaitWithSlotWrite(1000 * m_time, slot);

		//----- Check overheat flag -----
	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_READ_STATUS | IPM_OVERHEAT); // choose status register and reset overheat flag
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
	hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, 0); // choose FIFO register
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Power Metering Overheat Flag", code & IPM_OVERHEAT, 0, 0, U_HEX16, 0, slot, 0);
	hvvi->WaitWithSlotWrite(1000 * 1, slot);

		//----- Check FIFO reset and power metering value when FIFO is empty -----
	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_FIFO_RESET); // reset all FIFO
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
	hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Power Metering Value when FIFO is empty (reset)", code, IPM_FIFO_EMPTY_CODE, IPM_FIFO_EMPTY_CODE,
							 U_HEX16, 0, slot, 0);

		//----- Check start metering flag -----
	hvvi->WriteRegister(slot, IPM_MODE_TIME, IPM_TIME_CODE + IPM_START_METERING); // start metering
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
	hvvi->ReadRegister(slot, IPM_MODE_TIME, &code);
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Start Metering Flag Set", code & IPM_START_METERING,
							 IPM_START_METERING, IPM_START_METERING, U_HEX16, 0, slot, 0);
	hvvi->WaitWithSlotWrite(1000 * m_time, slot);
	hvvi->WaitWithSlotWrite(1000 * 7000, slot);
	hvvi->ReadRegister(slot, IPM_MODE_TIME, &code);
    passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Start Metering Flag Reset at the end of metering", code & IPM_START_METERING,
							 0, 0, U_HEX16, 0, slot, 0);

		//----- Check power threshold default value -----
	hvvi->ReadRegister(slot, IPM_POWER_THRESHOLD, &code);
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Power Threshold Default Value", code,
							 IPM_POWER_THRESHOLD_DEFAULT, IPM_POWER_THRESHOLD_DEFAULT, U_HEX16, 0, slot, 0);

		//----- Check zero voltage default value -----
	hvvi->ReadRegister(slot, IPM_VOLTAGE_ZERO_CODE, &code);
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Power Meterring Zero Voltage Default Value", code,
							 IPM_VOLTAGE_ZERO_CODE_DEFAULT, IPM_VOLTAGE_ZERO_CODE_DEFAULT, U_HEX16, 0, slot, 0);

		//----- Check zero current default value -----
	hvvi->ReadRegister(slot, IPM_CURRENT_ZERO_CODE, &code);
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Power Metering Zero Current Default Value", code,
							 IPM_CURRENT_ZERO_CODE_DEFAULT, IPM_CURRENT_ZERO_CODE_DEFAULT, U_HEX16, 0, slot, 0);

		//----- Check cooling constant default value -----
	hvvi->ReadRegister(slot, IPM_COOLING_CONSTANT, &code);
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Power Metering Cooling Constant Default Value", code,
							 IPM_COOLING_CONSTANT_DEFAULT, IPM_COOLING_CONSTANT_DEFAULT, U_HEX16, 0, slot, 0);

	//=============== Test power metering voltage measurement ADC codes by channels ===============

	hvvi->WriteRegister(slot, IPM_MODE_TIME, IPM_TIME_CODE); // reset power metering start flag
	hvvi->WaitWithSlotWrite(4, slot);
	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_ADC_DIRECT); // enable ADC direct control
	hvvi->WaitWithSlotWrite(4, slot);
	text_size = sprintf(comment, "Check Voltage ADC Codes, 100 V  Range, ");

	// set power rails: +120V,-120V by all channels
	for (i = 1; i <= channels; i++)
		hvvi->SetPowerRails(slot, i, HVVI_RAIL_FULL);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);

	for (i = 1; i <= channels; i++)
	{
    	// set clamps, 0 voltage, gate on
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVClamps(slot, i, 100.0, -100.0, HVVI_RANGE_100V);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		testINum = abs(HVVICK_AUTONUM) * 20;

		for (j = 0; j < 3; j++)
		{
			hvvi->SetVoltage(slot, i, V_ADC_Check[j], HVVI_RANGE_100V, bandWidth);
			hvvi->WaitWithSlotWrite(1000 * 40, slot);

			// check voltage ADC code
			Read_IPM_ADC_Code(slot, i, code, false); // read voltage ADC code
		    hvvi->MeasureVoltage(slot, i, &measured_v, HVVI_RANGE_100V, 1, 10e-6);
			sprintf(comment + text_size,"ADC channel number");
			passFlag &= tester->DLog(testINum, comment, (code >> 12), 2 * (i-1), 2 * (i-1), U_HEX16, 0, slot, i);
			sprintf(comment + text_size, "ADC code , Voltage: % -6.1lf V,  < V actual = % -6.1lf V (ADC) % -6.1lf V (measured)",
					V_ADC_Check[j], IPM_ADC_Voltage(code), measured_v);
			passFlag &= tester->DLog(-1, comment, code & 0xfff, V_ADC_CODE_Min_Check[j], V_ADC_CODE_Max_Check[j], U_HEX16, 0, slot, i);
			testINum += abs(HVVICK_AUTONUM);

			// check current ADC code
			Read_IPM_ADC_Code(slot, i, code, true); // read current ADC code
	        hvvi->MeasureCurrent(slot, i, &measured_i, 1, 1);
			sprintf(comment + text_size, "ADC channel number");
			passFlag &= tester->DLog(testINum, comment, (code >> 12), 2 * (i-1) + 1, 2 * (i-1) + 1, U_HEX16, 0, slot, i);
			sprintf(comment + text_size, "ADC code , Current: % -6.3lf A,  < I actual = % -6.3lf A (ADC) % -6.3lf A (measured)",
					0.0, IPM_ADC_Current(code), measured_i);
			passFlag &= tester->DLog(-1, comment, code & 0xfff, I_ADC_CODE_Min_Check[0], I_ADC_CODE_Max_Check[0], U_HEX16, 0, slot, i);
			testINum += abs(HVVICK_AUTONUM);
		}
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 20, slot);
		hvvi->GateOff(slot, i);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
	}

	//=============== Test power metering current measurement ADC codes by channels ===============

	// set power rails: +60V,-60V by all channels
	for (i = 1; i <= channels; i++)
		hvvi->SetPowerRails(slot, i, HVVI_RAIL_BALANCED);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);
	int fi_chan;

	text_size = sprintf(comment, "Check Current ADC Codes, 500 mA Range, ");
	for (i = 1; i <= channels; i++)
	{
		fi_chan = ((i - 1) ^ 1) + 1 ; // find partner channel for testing

		hvvi->GateOff(slot, i);
		hvvi->GateOff(slot, fi_chan);

    	// set clamps
		hvvi->SetIClamps(slot, i, 8.0, -8.0, HVVI_RANGE_500MA);
		hvvi->SetVClamps(slot, i, 5.0, -5.0, HVVI_RANGE_100V);
		hvvi->SetMeasure(slot, i, HVVI_MODE_CURRENT, HVVI_RANGE_500MA);
		hvvi->SetIClamps(slot, fi_chan , 8.0, -8.0, HVVI_RANGE_500MA);
		hvvi->SetVClamps(slot, fi_chan , 3.0, -3.0, HVVI_RANGE_100V);

		// connect two channels
		hvvi->SetRelays(slot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
		hvvi->SetRelays(slot, fi_chan, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);

		// force 0 voltage and 0 current
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V);
		hvvi->SetCurrent(slot, fi_chan, 0.0, HVVI_RANGE_50MA);

		// gate on
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitForPulseReady(slot, fi_chan);
		hvvi->GateOn(slot, fi_chan);
		hvvi->WaitWithSlotWrite(1000 * 5, slot);
		testINum = abs(HVVICK_AUTONUM) * 30;

		for (j = 0; j < 3; j++)
		{
			tester->ClearSequencer();
			tester->StartSequenceRecording("xyz2");

			// force current and make ADC conversion through the sequencer
			hvvi->SetIClamps(slot, i, 100.0, -100.0, HVVI_RANGE_500MA);
			hvvi->SetVoltage(slot, i, 1.0, HVVI_RANGE_10V, 40000);
			hvvi->SetCurrent(slot, fi_chan, -I_ADC_Check[j], HVVI_RANGE_500MA, bandWidth);
			tester->SequenceWait(5.0e-3);
			hvvi->WriteRegister(slot, IPM_ADC_CONTROL_DATA, 0x800 * (i-1) + 0x8710); // choose ADC current channel for conversion
			tester->SequenceWait(4.0e-6);
			hvvi->WriteRegister(slot, IPM_ADC_CONTROL_DATA, 0); // make ADC conversion
			tester->SequenceWait(4.0e-6);
			hvvi->MeasureSetup(slot, i, HVVI_INTERNAL, 1, 10e-6, SYNCBUS_LINE_1);

			hvvi->SetCurrent(slot, fi_chan, 0.0, HVVI_RANGE_500MA, bandWidth);
			hvvi->SetIClamps(slot, i, 8.0, -8.0, HVVI_RANGE_500MA);
			if (g_sysPhx) // phoenix tester
			{
				hvvi->PinMeasureIntoFifo( slot );		//	cause a CPU trigger
			}

			tester->EndSequenceRecording();
			tester->StartSequence("xyz2");
			tester->WaitForSequencer(1.0);
			hvvi->WaitWithSlotWrite(1000 * 60, slot);

			// check current ADC code
			hvvi->ReadRegister(slot, IPM_ADC_CONTROL_DATA, &code); // read ADC code
			if (!g_sysPhx) //x-series
			{
			hvvi->ReadMeasured(slot, &measured_i, 1);
			}
			else
			{
				int	samples = 1;
				hvvi->ReadMeasured( slot, i, &measured_i, samples);
			}
			sprintf(comment + text_size, "ADC channel number");
			passFlag &= tester->DLog(testINum, comment, (code >> 12), 2 * (i-1) + 1, 2 * (i-1) + 1, U_HEX16, 0, slot, i);
			sprintf(comment + text_size, "ADC code , Current: % -6.3lf A,  < I actual = % -6.3lf A (ADC) % -6.3lf A (measured)",
					I_ADC_Check[j], IPM_ADC_Current(code), measured_i);
			passFlag &= tester->DLog(-1, comment, code & 0xfff, I_ADC_CODE_Min_Check[j], I_ADC_CODE_Max_Check[j], U_HEX16, 0, slot, i);
			testINum += abs(HVVICK_AUTONUM);
		}

		// gate off
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, bandWidth);
		hvvi->SetIClamps(slot, fi_chan , 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		hvvi->GateOff(slot, i);
		hvvi->GateOff(slot, fi_chan);

		// disconnect two channels
		hvvi->SetRelays(slot, i, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
		hvvi->SetRelays(slot, fi_chan, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
		hvvi->SetVoltage(slot, fi_chan, 0.0, HVVI_RANGE_10V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 5, slot);
	}
	hvvi->WriteRegister(slot, IPM_ADC_CONTROL_DATA, 0xff90); // restore ADC mode for power metering
	hvvi->WaitWithSlotWrite(4, slot);
	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_FIFO_RESET); // reset all FIFO and disable ADC direct control
	hvvi->WaitWithSlotWrite(4, slot);
	hvvi->WaitWithSlotWrite(1000 * 5, slot);

	//=============== Test power metering by channels ===============

	HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
	g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x70000 ); // connect 20 kOhm load to calbus between BHF and BLF (THCTL)
    PhxXAdapterUtils::controlXAdapterCalRelays(slot, true, false, true, false, false); // connect CalBus BHF and BLF (CPIxp FPGA)
	hvvi->WaitWithSlotWrite(1000 * 5, slot);

#if IPM_ENA_POWER_CODE_TEST != 0    // if enabled power code test
	{
	  for (i = 1 ; i <= channels ; i++)
	  {
		// Connect the load 20 kOhm to the channel
        hvvi->SetRelays(slot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION); // connect HF to calbus BHF
		hvvi->WaitWithSlotWrite(1000 * 5, slot);

    	// set power rails: +120V,-120V, set 0 voltage, gate on
		hvvi->SetIClamps(slot, i, 100.0, -100.0, HVVI_RANGE_5MA);
		hvvi->SetVClamps(slot, i, 10.0, -10.0, HVVI_RANGE_100V);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
		hvvi->SetPowerRails(slot, i, HVVI_RAIL_FULL);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);

		hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, i-1); // choose FIFO channel
		testINum = abs(HVVICK_AUTONUM) * 40;

		//----- Check power metering code for different voltages -----
		for (j= 0 ; j < IPM_VALUE_SIZE ; j++)
		{
			hvvi->SetVoltage(slot, i, V_Value[j], HVVI_RANGE_100V, bandWidth);

			// check power code
			hvvi->WaitWithSlotWrite(1000 * 30, slot);
			hvvi->WriteRegister(slot, IPM_MODE_TIME, IPM_TIME_CODE + IPM_START_METERING); // start metering
			hvvi->WaitWithSlotWrite(1000 * 3 * m_time, slot);
			hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
			hvvi->WaitWithSlotWrite(8, slot);
			hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
			hvvi->WaitWithSlotWrite(8, slot);
			hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
			code_ipm = code;
			hvvi->MeasureVoltage(slot, i, &measured_v, HVVI_RANGE_100V, 1, 10e-6);
			hvvi->MeasureCurrent(slot, i, &measured_i, 1, 1);
			sprintf(comment, "Check Power Code, 100 V Range, Resistance 20 kOhm, Voltage: % -5.1lf V, Power: %5.3lf W < P actual = %5.3lf W (IPM) %5.3lf W (measured)",
					V_Value[j], V_Value[j] * V_Value[j] / 20000.0, (double)code * IPM_POWER_UNIT, measured_v * measured_i);
			passFlag &= tester->DLog(testINum, comment, code, P_Min[j], P_Max[j], U_HEX16, 0, slot, i);

			// check voltage ADC code
			hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_ADC_DIRECT + (i-1)); // enable ADC direct control
			hvvi->WaitWithSlotWrite(4, slot);
			Read_IPM_ADC_Code (slot, i, code, false); // read voltage ADC code
			passFlag &= tester->DLog(-1, "____Check voltage ADC channel number", (code >> 12), 2 * (i-1), 2 * (i-1), U_HEX16, 0, slot, i);
			ADC_voltage = IPM_ADC_Voltage(code);
			code_v = code & 0xfff;
			sprintf(comment, "____Check voltage ADC code , Voltage: % -6.1lf V,  < V actual = % -6.1lf V (ADC) % -6.1lf V (measured)",
					V_Value[j], ADC_voltage, measured_v);
			passFlag &= tester->DLog(-1, comment, code & 0xfff, V_ADC_CODE_Min[j], V_ADC_CODE_Max[j], U_HEX16, 0, slot, i);

			// check current ADC code
			Read_IPM_ADC_Code (slot, i, code, true); // read current ADC code
			passFlag &= tester->DLog(-1, "____Check current ADC channel number", (code >> 12), 2 * (i-1) + 1, 2 * (i-1) + 1, U_HEX16, 0, slot, i);
			ADC_current = IPM_ADC_Current(code);
			code_i = code & 0xfff;
			code_pw = IPM_Power_Code(code_v, code_i);
			sprintf(comment, "____Check current ADC code , Current: % -6.3lf A,  < I actual = % -6.3lf A (ADC) % -6.3lf A (measured) < P code = %#06x | %#06x (IPM)",
					V_Value[j] / 20000.0, ADC_current, measured_i, code_pw, code_ipm);
			passFlag &= tester->DLog(-1, comment, code & 0xfff, I_ADC_CODE_Min[j], I_ADC_CODE_Max[j], U_HEX16, 0, slot, i);
			hvvi->WriteRegister(slot, IPM_ADC_CONTROL_DATA, 0xff90); // restore ADC mode for power metering
			hvvi->WaitWithSlotWrite(4, slot);
			hvvi->WriteRegister(slot, IPM_MODE_TIME, IPM_TIME_CODE); // reset power metering start flag
			hvvi->WaitWithSlotWrite(4, slot);
			hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_FIFO_RESET + (i-1)); // reset all FIFO and disable ADC direct control
			testINum += abs(HVVICK_AUTONUM);
		}
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 4, slot);

		//----- Check disconnect power metering code -----
		hvvi->GateOff(slot, i);
		hvvi->SetPowerRails(slot, i, (HVVI_POWER_RAIL) HVVI_RAIL_POSITIVE);
		hvvi->WaitWithSlotWrite(1000 * 4, slot);
		hvvi->WriteRegister(slot, IPM_MODE_TIME, IPM_TIME_CODE + IPM_START_METERING); // start metering
		hvvi->WaitWithSlotWrite(1000 * 3 * m_time, slot);
		hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
		hvvi->WaitWithSlotWrite(8, slot);
		hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
		hvvi->WaitWithSlotWrite(8, slot);
		hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
		code_ipm = code;
		hvvi->MeasureVoltage(slot, i, &measured_v, HVVI_RANGE_100V, 1, 10e-6);
		hvvi->MeasureCurrent(slot, i, &measured_i, 1, 1);
		sprintf(comment, "Check Disconnect Power Code, Power: %5.3lf W < P actual = %5.3lf W (IPM) %5.3lf W (measured)",
				0.0, (double)code * IPM_POWER_UNIT, measured_v * measured_i);
		passFlag &= tester->DLog(testINum, comment, code, P_Min[4], P_Max[4], U_HEX16, 0, slot, i);

		// check voltage ADC code
		hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_ADC_DIRECT + (i-1)); // enable ADC direct control
		hvvi->WaitWithSlotWrite(4, slot);
		Read_IPM_ADC_Code (slot, i, code, false); // read voltage ADC code
		ADC_voltage = IPM_ADC_Voltage(code);
		code_v = code & 0xfff;
		passFlag &= tester->DLog(-1, "____Check voltage ADC channel number", (code >> 12), 2 * (i-1), 2 * (i-1), U_HEX16, 0, slot, i);
		sprintf(comment, "____Check voltage ADC code , Voltage: % -6.1lf V,  < V actual = % -6.1lf V (ADC) % -6.1lf V (measured)",
				0.0, ADC_voltage, measured_v);
		passFlag &= tester->DLog(-1, comment, code & 0xfff, V_ADC_CODE_Min[4], V_ADC_CODE_Max[4], U_HEX16, 0, slot, i);

		// check current ADC code
		Read_IPM_ADC_Code (slot, i, code, true); // read current ADC code
		passFlag &= tester->DLog(-1, "____Check current ADC channel number", (code >> 12), 2 * (i-1) + 1, 2 * (i-1) + 1, U_HEX16, 0, slot, i);
		ADC_current = IPM_ADC_Current(code);
		code_i = code & 0xfff;
		code_pw = IPM_Power_Code(code_v, code_i);
		sprintf(comment, "____Check current ADC code , Current: % -6.3lf A,  < I actual = % -6.3lf A (ADC) % -6.3lf A (measured) < P code = %#06x | %#06x (IPM)",
				0.0, ADC_current, measured_i, code_pw, code_ipm);
		passFlag &= tester->DLog(-1, comment, code & 0xfff, I_ADC_CODE_Min[4], I_ADC_CODE_Max[4], U_HEX16, 0, slot, i);
		hvvi->WriteRegister(slot, IPM_ADC_CONTROL_DATA, 0xff90); // restore ADC mode for power metering
		hvvi->WaitWithSlotWrite(4, slot);
		hvvi->WriteRegister(slot, IPM_MODE_TIME, IPM_TIME_CODE); // reset power metering start flag
		hvvi->WaitWithSlotWrite(4, slot);
		hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_FIFO_RESET + (i-1)); // reset all FIFO and disable ADC direct control

		// Disconnect the load 20 kOhm from the channel
        hvvi->SetRelays(slot, i, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION); // disconnect HF from calbus BHF
		hvvi->WaitWithSlotWrite(1000 * 5, slot);
	  }
	}
	else
#endif
	  cout << "      *** Skipping Power Code Checking Test ***" << endl;

	//=============== Test overheat ===============

	// Connect the load 20 kOhm to the channel 1
    hvvi->SetRelays(slot, 1, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION); // connect HF to calbus BHF
	hvvi->WaitWithSlotWrite(1000 * 5, slot);

	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_READ_STATUS); // choose status register
	hvvi->WriteRegister(slot, IPM_POWER_THRESHOLD, 0x10); // set low value of the power threshold
	hvvi->WriteRegister(slot, IPM_COOLING_CONSTANT, 0x20); // set low value of the cooling constant
	hvvi->GateOn(slot, 1);
	hvvi->SetIClamps(slot, 1, 100.0, -100.0, HVVI_RANGE_5MA);
	hvvi->SetVClamps(slot, 1, 10.0, -10.0, HVVI_RANGE_100V);
	hvvi->SetVoltage(slot, 1, 50.0, HVVI_RANGE_100V, bandWidth); // force 50V
	hvvi->WaitWithSlotWrite(1000 * 4, slot);
	hvvi->WriteRegister(slot, IPM_MODE_TIME, IPM_TIME_CODE + IPM_CONT_MODE); // set continuous mode
	hvvi->WaitWithSlotWrite(1000 * 5, slot);

		//----- Check overheat flag set -----
	hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, 0); // choose FIFO register
	passFlag &= tester->DLog(abs(HVVICK_AUTONUM) * 11, "Check Overheat Flag Set", code & IPM_OVERHEAT,
							 IPM_OVERHEAT, IPM_OVERHEAT, U_HEX16, 0, slot, 0);

		//----- Check continuous mode reset after overheat -----
	hvvi->WaitWithSlotWrite(1000 * 7000, slot);
	hvvi->ReadRegister(slot, IPM_MODE_TIME, &code);
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Continuous Mode Reset after Overheat",
							 code & (IPM_CONT_MODE | IPM_START_METERING), 0, 0, U_HEX16, 0, slot, 0);

	hvvi->WriteRegister(slot, IPM_MODE_TIME, IPM_TIME_CODE); // reset continuous mode
	hvvi->WaitWithSlotWrite(1000 * 4, slot);
	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_FIFO_RESET); // reset all FIFO
	hvvi->WriteRegister(slot, IPM_POWER_THRESHOLD, IPM_POWER_THRESHOLD_DEFAULT); // set default value of the power threshold
	hvvi->WriteRegister(slot, IPM_COOLING_CONSTANT, IPM_COOLING_CONSTANT_DEFAULT); // set default value of the cooling constant
	hvvi->SetVoltage(slot, 1, 0.0, HVVI_RANGE_100V, bandWidth);
	hvvi->WaitWithSlotWrite(1000 * 2, slot);
	hvvi->GateOff(slot, 1);

	//----- Check overheat flag reset -----
	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, IPM_READ_STATUS | IPM_OVERHEAT); // choose status register and reset overheat flag
	hvvi->WaitWithSlotWrite(20, slot);
	hvvi->ReadRegister(slot, IPM_FIFO_CONTROL_DATA, &code);
	hvvi->WriteRegister(slot, IPM_FIFO_CONTROL_DATA, 0); // choose FIFO register
	passFlag &= tester->DLog(HVVICK_AUTONUM, "Check Overheat Flag Reset", code & IPM_OVERHEAT,
						 0, 0, U_HEX16, 0, slot, 0);

	// Disconnect the load 20 kOhm from the channel 1
    hvvi->SetRelays(slot, 1, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION); // disconnect HF from calbus BHF
    g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x70000 ); // disconnect 20 kOhm load (THCTL)
    PhxXAdapterUtils::controlXAdapterCalRelays(slot, false); // disconnect CalBus (CPIxp FPGA)
	hvvi->WaitWithSlotWrite(1000 * 5, slot);

	hvvi->BoardInit(slot);
	g_passFlag &= passFlag;
	return passFlag;
}

///////////////////////////////////////////////////////////////////////////////
// Transient Detect section
///////////////////////////////////////////////////////////////////////////////

const int stime1 = 7;	// ms
const int stime2 = 3;	// ms
const int stime3 = 1;	// ms
const int stime4 = 40;  // ms
const int stime5 = 300;	// ms
const int wtime = 10;	// ms
const double check_value_gain_v	= 0.8;
const double over_value_gain_v	= 0.9;
const double under_value_gain_v = 0.7;
const double check_value_gain_i = 0.75;
const double over_value_gain_i	= 0.9;
const double under_value_gain_i	= 0.4;
const double check_value_irange_5ua = 2.8e-6; // A
const double over_value_irange_5ua  = 5.0e-6; // A
const double under_value_irange_5ua = 1.4e-6; // A
const double band_width = 20.9 KHz;

// Force current in different ranges
//===================================
static void ForceCurrent(UINT slot, UINT pin, double iforce, HVVI_RANGES irange)
{
	if (irange == HVVI_RANGE_500MA)
	{
		hvvi->SetCurrent(slot, pin, 0.0e-3, irange, band_width);
		hvvi->WaitWithSlotWrite(1000 * stime2, slot);
		tester->ClearSequencer();
		tester->StartSequenceRecording("xyz2");
		tester->SequenceWait(100.0e-6);
		hvvi->SetCurrent(slot, pin, iforce, irange, band_width);
		tester->SequenceWait(100.0e-6);
		hvvi->ClearTransientDetectAlarms(slot, pin);
		tester->SequenceWait(300.0e-6);
		hvvi->SetCurrent(slot, pin, 0.0e-3, irange, band_width);

		tester->EndSequenceRecording();
		tester->StartSequence("xyz2");
		tester->WaitForSequencer(1.0);
		hvvi->WaitWithSlotWrite(1000 * stime4, slot);
	}
	else
	{
		hvvi-> SetCurrent(slot, pin, iforce, irange, band_width);
	}
}

// Get Range String
static const char* rangeStrings[] =
{
"100V",
"X50 Pos Modulation",
"X50 Neg Modulation",
"X5  Pos Modulation",
"X5  Neg Modulation",
"50V ",
"25V ",
"10V ",
"5V  ",
"2.5V",
"500 mA",
"50 mA ",
"5 ma  ",
"500 uA",
"50 uA ",
"5 uA  "
};

static const char* GetRangeString (HVVI_RANGES range)
{
    if (range < HVVI_RANGE_AUTO)
        return rangeStrings[range];
    return NULL;
}

//=============================================================================
// Test Transient Detect
//=============================================================================
bool TestTransientDetect(UINT slot)
{
    char comment[512];
	int channels = 8;
	bool passFlag = true;
	int alarmState, i, j, k;
	double maxRange, max_boundary, min_boundary, check_value;

	tester->DLogTestTitle("hvvi_ck: Transient Detect Tests");

	// Init board
    hvvi->BoardInit(slot);
	HvviConnectLocalGroundSense(slot, HVVI_RELAY_CLOSE);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);

	// Transient Detect Voltage Test
    //===============================
    for (i = 1 ; i <= channels ; i++)
    {
    	// set power rails: +120V,-120V, set 0 voltage
		hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V, band_width);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		hvvi->SetPowerRails(slot, i, HVVI_RAIL_FULL);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);

		// Test balanced range
		maxRange = hvvi->RangeMaximum(HVVI_RANGE_100V);
		max_boundary = maxRange * check_value_gain_v;
		min_boundary = -max_boundary;
		hvvi->SetTransientDetect(slot, i, HVVI_MODE_VOLTAGE, HVVI_TRANSIENT_TRIP_BOTH, max_boundary, min_boundary);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		alarmState = hvvi->TransientDetectAlarms(slot, i);
		snprintf(comment, sizeof(comment), "TD range: %fV .. %fV, Force voltage: 0V, Alarm cleared", min_boundary, max_boundary);
		passFlag &= tester->DLog(abs(HVVICK_AUTONUM), comment, alarmState, 0, 0, U_INT, 0, slot, i);

		check_value = maxRange * over_value_gain_v;
		hvvi->SetVoltage(slot, i, check_value, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime4, slot);
		hvvi->ClearTransientDetectAlarms(slot, i);
		hvvi->WaitWithSlotWrite(1000 * wtime, slot);
		alarmState = hvvi->TransientDetectAlarms(slot, i);
		snprintf(comment, sizeof(comment), "TD range: %fV .. %fV, Force voltage: %fV, High limit alarm",
				 min_boundary, max_boundary, check_value);
		passFlag &= tester->DLog(-1, comment, alarmState, 1, 1, U_INT, 0, slot, i);

		check_value = maxRange * under_value_gain_v;
		hvvi->SetVoltage(slot, i, check_value, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime4, slot);
		hvvi->ClearTransientDetectAlarms(slot, i);
		hvvi->WaitWithSlotWrite(1000 * wtime, slot);
		alarmState = hvvi->TransientDetectAlarms(slot, i);
		snprintf(comment, sizeof(comment), "TD range: %fV .. %fV, Force voltage: %fV, Alarm cleared",
				 min_boundary, max_boundary, check_value);
		passFlag &= tester->DLog(-1, comment, alarmState, 0, 0, U_INT, 0, slot, i);

		check_value = -maxRange * over_value_gain_v;
		hvvi->SetVoltage(slot, i, check_value, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime5, slot);
		hvvi->ClearTransientDetectAlarms(slot, i);
		hvvi->WaitWithSlotWrite(1000 * wtime, slot);
		alarmState = hvvi->TransientDetectAlarms(slot, i);
		snprintf(comment, sizeof(comment), "TD range: %fV .. %fV, Force voltage: %fV, Low limit alarm",
				 min_boundary, max_boundary, check_value);
		passFlag &= tester->DLog(-1, comment, alarmState, 2, 2, U_INT, 0, slot, i);

		check_value = -maxRange * under_value_gain_v;
		hvvi->SetVoltage(slot, i, check_value, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime4, slot);
		hvvi->ClearTransientDetectAlarms(slot, i);
		hvvi->WaitWithSlotWrite(1000 * wtime, slot);
		alarmState = hvvi->TransientDetectAlarms(slot, i);
		snprintf(comment, sizeof(comment), "TD range: %fV .. %fV, Force voltage: %fV, Alarm cleared",
				 min_boundary, max_boundary, check_value);
		passFlag &= tester->DLog(-1, comment, alarmState, 0, 0, U_INT, 0, slot, i);

		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		hvvi->GateOff(slot, i);
		hvvi->DisableTransientDetect(slot, i);
	}

    // Transient Detect Current Test
    //===============================
    g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000 ); // connect short calbus BHF and BLF (THCTL: K23)
    PhxXAdapterUtils::controlXAdapterCalRelays(slot, true, false, true, false, false); // connect CalBus BHF and BLF (CPIxp FPGA)
	hvvi->WaitWithSlotWrite(1000 * 5, slot);

    for (i = 1 ; i <= channels ; i++)
    {
		hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, band_width);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
        hvvi->SetRelays(slot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION); // connect HF to calbus BHF
		hvvi->SetPowerRails(slot, i, HVVI_RAIL_POSITIVE);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);

		for (j = HVVI_RANGE_5UA, k = 0; j >= HVVI_RANGE_500MA; j--, k++)
		{
			HVVI_RANGES irange = (HVVI_RANGES) j;
			maxRange = hvvi->RangeMaximum(irange);
			if (j == HVVI_RANGE_5UA)
				max_boundary = check_value_irange_5ua;
			else
				max_boundary = maxRange * check_value_gain_i;
			min_boundary = -max_boundary;

			hvvi->SetMeasure(slot, i, HVVI_MODE_CURRENT, irange);
			if (irange == HVVI_RANGE_500MA)
			{
				hvvi->SetVClamps(slot, i, 1.0, -1.0, HVVI_RANGE_100V);
				hvvi->SetIClamps(slot, i, 8.0, -8.0, irange);
			}
			else
			{
				hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
				hvvi->SetIClamps(slot, i, 100.0, -100.0, irange);
			}
			hvvi->SetCurrent(slot, i, 0.0, irange, band_width);
			hvvi->WaitWithSlotWrite(1000 * stime4, slot);

			// Test balanced range
			hvvi->SetTransientDetect(slot, i, HVVI_MODE_CURRENT, HVVI_TRANSIENT_TRIP_BOTH, max_boundary, min_boundary);
			hvvi->WaitWithSlotWrite(1000 * stime2, slot);
			alarmState = hvvi->TransientDetectAlarms(slot, i);
			snprintf(comment, sizeof(comment), "Current range: %s, TD range: %.7fA .. %.7fA, Force current: 0A, Alarm cleared",
					GetRangeString(irange), min_boundary, max_boundary);
			passFlag &= tester->DLog(abs(HVVICK_AUTONUM) * (2 + k), comment, alarmState, 0, 0, U_INT, 0, slot, i);

			if (j == HVVI_RANGE_5UA)
				check_value = over_value_irange_5ua;
			else
				check_value = maxRange * over_value_gain_i;
			ForceCurrent(slot, i, check_value, irange);
			if (irange != HVVI_RANGE_500MA)
			{
				hvvi->WaitWithSlotWrite(1000 * stime4, slot);
				hvvi->ClearTransientDetectAlarms(slot, i);
				hvvi->WaitWithSlotWrite(1000 * wtime, slot);
			}
			alarmState = hvvi->TransientDetectAlarms(slot, i);
			snprintf(comment, sizeof(comment), "Current range: %s, TD range: %.7fA .. %.7fA, Force current: %.7fA, High limit alarm",
					GetRangeString(irange), min_boundary, max_boundary, check_value);
			passFlag &= tester->DLog(-1, comment, alarmState, 1, 1, U_INT, 0, slot, i);

			if (j == HVVI_RANGE_5UA)
			{
				check_value = under_value_irange_5ua;
			}
			else
			{
				check_value = maxRange * under_value_gain_i;
			}
			ForceCurrent(slot, i, check_value, irange);
			if (irange != HVVI_RANGE_500MA)
			{
				hvvi->WaitWithSlotWrite(1000 * stime4, slot);
				hvvi->ClearTransientDetectAlarms(slot, i);
				hvvi->WaitWithSlotWrite(1000 * wtime, slot);
			}
			alarmState = hvvi->TransientDetectAlarms(slot, i);
			snprintf(comment, sizeof(comment), "Current range: %s, TD range: %.7fA .. %.7fA, Force current: %.7fA, Alarm cleared",
					GetRangeString(irange), min_boundary, max_boundary, check_value);
			passFlag &= tester->DLog(-1, comment, alarmState, 0, 0, U_INT, 0, slot, i);

			if (j == HVVI_RANGE_5UA)
				check_value = -over_value_irange_5ua;
			else
				check_value = -maxRange * over_value_gain_i;
			ForceCurrent(slot, i, check_value, irange);
			if (irange != HVVI_RANGE_500MA)
			{
				hvvi->WaitWithSlotWrite(1000 * stime5, slot);
				hvvi->ClearTransientDetectAlarms(slot, i);
				hvvi->WaitWithSlotWrite(1000 * wtime, slot);
			}
			alarmState = hvvi->TransientDetectAlarms(slot, i);
			snprintf(comment, sizeof(comment), "Current range: %s, TD range: %.7fA .. %.7fA, Force current: %.7fA, Low limit alarm",
					GetRangeString(irange), min_boundary, max_boundary, check_value);
			passFlag &= tester->DLog(-1, comment, alarmState, 2, 2, U_INT, 0, slot, i);

			if (j == HVVI_RANGE_5UA)
			{
				check_value = -under_value_irange_5ua;
			}
			else
			{
				check_value = -maxRange * under_value_gain_i;
			}
			ForceCurrent(slot, i, check_value, irange);
			if (irange != HVVI_RANGE_500MA)
			{
				hvvi->WaitWithSlotWrite(1000 * stime4, slot);
				hvvi->ClearTransientDetectAlarms(slot, i);
				hvvi->WaitWithSlotWrite(1000 * wtime, slot);
			}
			alarmState = hvvi->TransientDetectAlarms(slot, i);
			snprintf(comment, sizeof(comment), "Current range: %s, TD range: %.7fA .. %.7fA, Force current: %.7fA, Alarm cleared",
					GetRangeString(irange), min_boundary, max_boundary, check_value);
			passFlag &= tester->DLog(-1, comment, alarmState, 0, 0, U_INT, 0, slot, i);

			hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V);
			hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		}
		hvvi->GateOff(slot, i);
        hvvi->SetRelays(slot, i, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION); // disconnect HF from calbus BHF
		hvvi->DisableTransientDetect(slot, i);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
    }

	// finish
    g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000 ); // disconnect short calbus BHF and BLF (THCTL: K23)
    PhxXAdapterUtils::controlXAdapterCalRelays(slot, false); // disconnect CalBus (CPIxp FPGA)
	hvvi->WaitWithSlotWrite(1000 * 5, slot);

	hvvi->BoardInit(slot);
	g_passFlag &= passFlag;
	return passFlag;
}
