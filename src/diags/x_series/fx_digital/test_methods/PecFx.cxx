////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  PecFx.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History:
//          051213 -mpb-  Rev. 1.0  Created 
//          060203 -mpb-  Rev. 1.1  Changed datalogger to global object.
//                                 Add new VCO test.
//          060419 -mpb- Rev. 1.2  SPR 107593 - Fix problems with data bus test.
//          060501 -rhall Rev 1.3 Added breakpoint loop tool code to support manufacturing
//                                debug.
//          060615 -mpb- Rev. 1.4  SPR 108716 - Add clear of DCLCR reg to data bus test.
//          060825 -htc- Rev. 1.5  SPR 109757 - Add check for busy bit of DCLCR reg to clear in data bus test.
//          070103 -mpb- Rev. 1.6  SPR 107892 - Make test pay attention to Test_pins argument.
//          070112 -mpb- Rev. 1.7  SPR 112082 - Fix problem with wrong slot in MX20C.
//          070208 -mpb- Rev. 1.8  SPR 111698 - Add code to support PECHV, PECHS and PECHD.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//          070427 -mpb-           SPR 113468 - Implement PEIC temperature for PECHS.  Also make all PEIC and
//                                              PATGEN temperature tests for every 4 pins instead of every 2
//          070507 -mpb-           SPR 113932 - Implement PEIC temperature for PECHV.
//
////////////////////////////////////////////////////////////////////////////////////

#include "PecFx.hxx"
#include "PecFx.mid"
#include <FX1_reg_diagnostic.h>  //For DiagInfoSize
#include <checker_dlog.hxx>
#include <dcvPinFilter.hxx>
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include <dcv_Funcs.hxx>
#include "PecFxVco.hxx"

static int32 LpBdNum;
static int32 LpChan;
//static int32 LpFirstPin = LpBdNum * 16;
//static int32 LpLastPin = LpFirstPin + 16;
static char tb_DlogStr [1024];
//static char clrstr [1]="";

using namespace DCV;

//-----------------Main Test-------------------------------------------------------------

static boolean PecFx_IdTest(int32 boardnum)
{
    boolean testStatus = TRUE;

    unsigned short /* *reg_ptr ,*/ reg_val, read_id;
    int32 firstPin = boardnum * 16;
    int32 lastPin = firstPin + 16;
    int32 channel(0), expID(0); //, PatgenID;
    boolean CheckPatgenId = FALSE;
    int minimumID;
    char dlogStr[256];
    char dlogStr1[256];
    int g_slot = GetSlotNum(boardnum);  //This is used for datalog only
    DiagCriteriaInt log;
    switch(ev_ts->UserConfig.FX_BoardChan_Map[firstPin])
    {
    case EVb_PECFX:
	expID = PEC_FX_BOARD_ID;
	snprintf(dlogStr, sizeof(dlogStr), "PEC FX ID Readback");
	break;
    case EVb_PECFXHV:
	expID = PEC_HV_BOARD_ID;
	snprintf(dlogStr, sizeof(dlogStr), "PEC HV ID Readback");
	break;
    case EVb_PECHS:
	expID = PEC_HS_BOARD_ID;
	snprintf(dlogStr, sizeof(dlogStr), "PEC HS ID Readback");
	break;
    case EVb_PECFX2:
	expID = PEC_HD_BOARD_ID;
	snprintf(dlogStr, sizeof(dlogStr), "PEC HD ID Readback");
	CheckPatgenId = TRUE;
	minimumID = 8;
	sprintf(dlogStr1, "PEC HD PATGEN ID Readback");
	break;
    }

    //reg_ptr = &reg_val;
    LpBdNum = boardnum;
    reg_val = readID_Reg(boardnum, PEC_FX_BOARD_ID);
    read_id = tr_sp->hwp_to_hw ? (reg_val & 0x03FFF) : expID;  //compare board ID

    if (!DLog.Equal(firstPin, read_id, expID, (char*)EV_NS(dlogStr)))
    {
	testStatus = FALSE;
	sprintf(tb_DlogStr, "Channel %d (slot %d) %s ID Readback - Halt On Error!", firstPin, g_slot, dlogStr);
	DLog.HaltOnError(tb_DlogStr);  //, LoopDefs1, sizeof(LoopDefs1)/sizeof(LoopDefs1[0]));
	tb_DlogStr[0]='\0';
      
    }
    else 
    {
	for (channel = firstPin; channel < lastPin; channel++)
	{ log.pass(channel); }

	sprintf(tb_DlogStr, "Channel %d (slot %d) Pec ID Readback - Halt On Test!\n", firstPin, g_slot);
	DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs1, sizeof(LoopDefs1)/sizeof(LoopDefs1[0]));
	tb_DlogStr[0]='\0';
    }

    if (CheckPatgenId)
    {
	for (channel = firstPin; channel < lastPin; channel = channel + 4)
	{
	    reg_val = tr_read_int(TPA_0, _PSTREV4, channel, 0);
	    read_id = tr_sp->hwp_to_hw ? (reg_val & 0x03FFF) : expID;  //compare board ID
	    if (!DLog.Above(channel, read_id, minimumID, (char*)EV_NS(dlogStr1)))
	    {
		testStatus = FALSE;
		sprintf(tb_DlogStr, "Channel %d (slot %d) %s PATGEN ID Readback - Halt On Error!", channel, g_slot, dlogStr1);
		DLog.HaltOnError(tb_DlogStr);  //, LoopDefs1, sizeof(LoopDefs1)/sizeof(LoopDefs1[0]));
		tb_DlogStr[0]='\0';
	    }
	    else 
	    {
		log.pass(channel);
		sprintf(tb_DlogStr, "Channel %d (slot %d) PATGEN ID Readback - Halt On Test!\n", channel, g_slot);
		//            strcat(tb_DlogStr, BP1);
		DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs1, sizeof(LoopDefs1)/sizeof(LoopDefs1[0]));
		tb_DlogStr[0]='\0';
	    }

	}

    }   
    return(testStatus);
} // Board_id_test


//-----------------Main Test-------------------------------------------------------------

static boolean PecFX_EepromTest(int32 boardnum) 
{
    boolean testStatus = TRUE;
    int g_slot = GetSlotNum(boardnum);  //This is used for datalog only
    int32 firstPin = boardnum * 16;
    int32 lastPin = firstPin + 16;
    int32 channel(0);
    DiagCriteriaInt log;
    char serial_number[64];
    char part_number[64];
    char version_number[64];
    char board_revision[64];
   
    LpBdNum = boardnum;
   
    if (!readEEPROM(boardnum, PEC_FX_BOARD_ID, &serial_number[0], &part_number[0], &version_number[0], &board_revision[0]))
    {
	testStatus = FALSE;
	log.fail(channel);
	printf("*** %4d  Pec ID EEprom S/N = %s Part # = %s-%s Rev. # = %s\n",
	       firstPin, serial_number, part_number, version_number, board_revision);

	sprintf(tb_DlogStr, "Channel %d (slot %d) Pec EEPROM Readback - Halt On Error!", firstPin, g_slot);
	DLog.HaltOnError(tb_DlogStr);  //, LoopDefs2, sizeof(LoopDefs2)/sizeof(LoopDefs2[0]));      
	tb_DlogStr[0]='\0';
    }
    else 
    {
	for (channel = firstPin; channel < lastPin; channel++)
	    log.pass(channel);

    sprintf(tb_DlogStr,"    %4d  Pec ID EEprom S/N = %s Part # = %s-%s Rev. # = %s\n",
 		   firstPin, serial_number, part_number, version_number, board_revision);
     log.dlog_printf(tb_DlogStr);

	sprintf(tb_DlogStr, "Channel %d (slot %d) Pec EEPROM Readback - Halt On Test!", firstPin, g_slot);
	DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs2, sizeof(LoopDefs2)/sizeof(LoopDefs2[0]));      
	tb_DlogStr[0]='\0';
    }

    return(testStatus);
} // TmbdFx_EepromTest


//-----------------Main Test-------------------------------------------------------------

static boolean PecFx_PEIC_TempTest(int32 boardnum)
{
    boolean testStatus = TRUE;  //Assume PASS
    double temperature(0.0), tvoltage(0.0);
    double target_value = 60.0;
    double min_temp_value = -10.0;
    double max_temp_value = 125.0;  // = 50.0;
    int32 firstPin = boardnum * 16;
    int32 lastPin = firstPin + 16;
    int slotnum = GetSlotNum(boardnum); 
    int32 channel, readval;
    int32 errval, *errptr = &errval;
    char pecType[128];
    char dlogStr[128];

//SPR 109979 - Set max temp limit to 70 as this is more in line with
//             what we're seeing across more testers and gives us a CP/CPk
//             of close to 2.0
//   if (ev_ts->TesterHWConfig.GetBaseline() > 1)
//      max_temp_value = 50.0;
//   else
//      max_temp_value = 90.0;

    DLog.SetParameters(target_value, min_temp_value, max_temp_value);  //Set temperature bounds for board

    //Check the Board Level Temperature
    //temperature = getTemperature(boardnum, PEC_FX_BOARD_TEMP);
    switch (ev_ts->UserConfig.FX_BoardChan_Map[firstPin])
    {
    case EVb_PECFX:
	sprintf(pecType, "PecFX");
	break;
    case EVb_PECFXHV:
	sprintf(pecType, "PecHV");
	break;
    case EVb_PECHS:
	sprintf(pecType, "PecHS");
	break;
    case EVb_PECFX2:
	sprintf(pecType, "PecHD");
	break;
    default: sprintf(pecType, "unknown!");
    }

    // --------------------------------------------------------------------------------------------
    //Check the PEIC(DCL) temperature values
    snprintf(dlogStr, sizeof(dlogStr), "%s PEIC Temp Test", pecType);
    for (channel = firstPin; channel < lastPin; channel++)
    {
	if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

	if (!EVt_CONNECTED_TO_TESTER)
	{ temperature = 30 + (channel * 0.01); }
	else
	{
	    if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS) || (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2))
	    {
		double temprd;
		char	 msgBuff[1024];
		if (((channel < 512) && ((channel % 4) == 1)) || ((channel >= 512) &&((channel % 4) == 3)))
		{
		    tr_write_int(PERLY, ~channel, 0xCF, 0);
		    EVt_delay(1.0e-3, "", __FILE__, __LINE__);  //Allow bus writes to finish
		    tr_write_int(PPMUCR, ~channel, 0x300c, 0);  //Enable measure voltage
		    EVt_delay(1.0e-3, "", __FILE__, __LINE__);  //Allow bus writes to finish
		    tr_write_int(PEDIAG2A, ~channel, 0x9B40C0, 0);
		    EVt_delay(1.0e-3, "", __FILE__, __LINE__);  //Allow bus writes to finish
		    strcat(msgBuff, "Before Write to PPBUG in PECHS or PECHD- Halt On Test!");
		    DLog.HaltOnTest(msgBuff);
		    tr_write_int(PPBUG, ~channel, 3, 0);
		    EVt_delay(1.0e-3, "", __FILE__, __LINE__);  //Allow circuit to finish measurement
		    temprd = tr_read_float(TPA_0, PEPMEM, channel);
		    temperature = ((temprd - 1.0) / 0.015) + 65;  //Temp in degrees C
		    tr_write_int(PEDIAG2A, ~channel, 0x9B4000, 0);
		    tr_write_int(PPMUCR, ~channel, 0x2008, 0);
		    EVt_delay(1.0e-3, "", __FILE__, __LINE__);  //Allow circuit to finish measurement
		    tr_write_int(PERLY, ~channel, 0x8A, 0);
		    EVt_delay(1.0e-3, "", __FILE__, __LINE__);  //Allow bus writes to finish
		}
	    }
	    else if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
	    {
		if ((channel % 2) == 1)  continue;

		int32 wrdat, rddat;
		double va_tj, vb_tj;
		int32 errval, *errptr = &errval;
		//            double meas_temp;

		wrdat = (1 << ((channel % 16) / 2));

		tr_write_int(DCLTMPEN, ~channel, wrdat, 0);
		EVt_delay (10e-3, "", __FILE__, __LINE__);
		rddat = tr_read_int(TPA_0, DCLTMP, ~channel, errptr);
		va_tj = (double)((rddat & 0xFFFF) * 470.9e-6);
		vb_tj = (double)(((rddat & 0xFFFF0000) >> 16) * 470.9e-6);
		temperature = ((va_tj - vb_tj) * 1637) - 221;
	    }
	    else if ((channel % 4) == 0)
	    {
		//Trigger conversion of temperature from DCL
		if ((channel % 16) == 0)
		{
		    tr_write_int(DCLTMPEN, ~channel, 0xFFFF, 0);

		    //Wait for bit to clear
		    int32 waitCount = 0;
		    int32 max_waitCount = 10000;
		    do
		    {
			if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

			EVt_delay(2e-3, "", __FILE__, __LINE__);  //Allow circuit to finish measurement
			readval = tr_read_int(TPA_0, DCLTMP, ~channel, 0);
			waitCount++;
		    }
		    while (((readval & 0x80000000) != 0) && waitCount < max_waitCount);

		    if (waitCount == max_waitCount);  //need to mark failure here!
		}

		// Read from DCL Temp ADC
		readval = tr_read_int(TPA_0, DCLTMP, ~channel, errptr);
		tvoltage = 5 * (double(readval) / double(0x7FFFFF));
		temperature = 70 + ((tvoltage - 3.43) * 100);
	    }  //PECFX temperature cal
	}  //If connected to hardware

	if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS)
	{
	    if ((channel % 4) != 1)
		continue;
	}
	else if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
	{
	    if ((channel % 2) == 1)
		continue;
	}
	else if( (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2) )
	{
	    if( ((channel < 512) && ((channel % 4) != 1)) || ((channel >= 512) && ((channel % 4) != 3)) )
		continue;
	}
	else if ((channel % 4) != 0)
	    continue;

	if (!DLog.TestFloat(channel, temperature, dlogStr))
	{
	    testStatus = FALSE;
	    LpChan = channel;
	    sprintf(tb_DlogStr, "Channel %d (slot %d) %s - Halt On Error!", channel, slotnum, dlogStr);
	    DLog.HaltOnError(tb_DlogStr);  //, LoopDefs3b, sizeof(LoopDefs3b)/sizeof(LoopDefs3b[0]));
	    tb_DlogStr[0]='\0';
	}
	else
	{
	    LpChan = channel;
	    sprintf(tb_DlogStr, "Channel %d (slot %d) %s - Halt On Test!", channel, slotnum, dlogStr);
	    DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs3b, sizeof(LoopDefs3b)/sizeof(LoopDefs3b[0]));
	    tb_DlogStr[0]='\0';
	}
    }
    return(testStatus);

}


static boolean PecFx_PATGEN_TempTest(int32 boardnum)
{
    boolean testStatus = TRUE;  //Assume PASS
    double temperature;
    double target_value = 30.0;
    double min_temp_value = -32.0;
    double max_PATGEN_temp_value  = 115.0;
    int32 firstPin = boardnum * 16;
    int32 lastPin = firstPin + 16;
    int slotnum = GetSlotNum(boardnum); 
    int32 channel;
    int32 errval, *errptr = &errval;
    char pecType[128];
    char dlogStr[128];

    //Check the Board Level Temperature
    //temperature = getTemperature(boardnum, PEC_FX_BOARD_TEMP);
    switch (ev_ts->UserConfig.FX_BoardChan_Map[firstPin])
    {
    case EVb_PECFX:
	sprintf(pecType, "PecFX");
	break;
    case EVb_PECFXHV:
	sprintf(pecType, "PecHV");
	break;
    case EVb_PECHS:
	sprintf(pecType, "PecHS");
	break;
    case EVb_PECFX2:
	sprintf(pecType, "PecHD");
	break;
    default: sprintf(pecType, "unknown!");
    }
    // --------------------------------------------------------------------------------------------
    //Check PATGEN temperature
    DLog.SetParameters(target_value, min_temp_value, max_PATGEN_temp_value);  //Set temperature bounds for PATGENs
    int32 local_sensor_temp, remote_patgen_temp;
    int32 local_sensor_temp_ct, remote_patgen_temp_ct;
    //   double temp = 0;
    double temp_k = 0;
    double temp_c = 0;
    double diode_ideality_factor = 1.03;
    double sensor_ideality_factor = 1.008;   

    for (channel = firstPin; channel < lastPin; channel += 4)
    {
	if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);
	//////////////////////////////////////////////////////
	// READ FROM CT PATGEN if at first pin (since fmt16)
	//////////////////////////////////////////////////////
	if ((channel % 16) == 0)
	{
	    snprintf(dlogStr, sizeof(dlogStr), "%s CT PATGEN Die Temp Test", pecType);
	    if (!EVt_CONNECTED_TO_TESTER)
		temperature = 40 + (channel * 0.01);
	    else
	    {
		// Set command to read local sensor temperature 
		tr_write_int(PCTTMPCMD, ~channel, 0x0, 0);
		EVt_delay(50e-3, "", __FILE__, __LINE__);  //Allow circuit to finish measurement

		// Read register until busy bit is not 1
		do
		{
		    if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

		    local_sensor_temp_ct = tr_read_int(TPA_0, PCTTMPDAT, ~channel, errptr);
		}
		while ((local_sensor_temp_ct & 0x80000000) != 0);
		//NOTE: There is no temperature calc in the TestScape side for this value
		//      Not sure what to do with this number.  -mpb-  2006/01/19

		// Set command to read remote sensor temperature - Patgen CT
		tr_write_int(PCTTMPCMD, ~channel, 0x1, 0);

		// Read register until busy bit is not 1
		do
		{
		    if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

		    remote_patgen_temp_ct = tr_read_int(TPA_0, PCTTMPDAT, ~channel, errptr);
		}
		while ((remote_patgen_temp_ct & 0x80000000) != 0);
		temp_k = (sensor_ideality_factor / diode_ideality_factor) * (273 + remote_patgen_temp_ct); // apply ideality factor
		temp_c = temp_k - 273; // convert to Celsius
		temperature = ((temp_c - 52.512) / 1.2386); // apply correlation equation
	    }  //If connected to hardware

	    if (!DLog.TestFloat(channel, temperature, dlogStr))
	    {
		LpChan = channel;
		testStatus = FALSE;
		sprintf(tb_DlogStr, "Channel %d (slot %d) %s - Halt On Error!", channel, slotnum, dlogStr);
		//  	    strcat(tb_DlogStr, BP3c);
		DLog.HaltOnError(tb_DlogStr);  //,LoopDefs3c, sizeof(LoopDefs3c)/sizeof(LoopDefs3c[0]));
		tb_DlogStr[0]='\0';
	    }
	    else
	    {
		LpChan = channel;
		sprintf(tb_DlogStr, "Channel %d (slot %d) %s - Halt On Test!", channel, slotnum, dlogStr);
		//	    strcat(tb_DlogStr, BP3c);
		DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs3c, sizeof(LoopDefs3c)/sizeof(LoopDefs3c[0]));
		tb_DlogStr[0]='\0';
	    }
	    
	}

	//////////////////////////////////////////////////////
	// READ FROM CH PATGENS
	//////////////////////////////////////////////////////

	snprintf(dlogStr, sizeof(dlogStr), "%s Channel PATGEN Die Temp Test", pecType);
	if (!EVt_CONNECTED_TO_TESTER)
	    temperature = 42 + (channel * 0.01);
	else
	{
	    // Set command to read local sensor temperature 
	    tr_write_int(PCHTMPCMD, ~channel, 0x0, 0); 
	    //WaitmSec(250);

	    // Read register until busy bit is not 1
	    do
	    {
		if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

		local_sensor_temp = tr_read_int(TPA_0, PCHTMPDAT, ~channel, errptr);
	    }
	    while ((local_sensor_temp & 0x80000000) != 0);
	    //NOTE: There is no temperature calc in the TestScape side for this value
	    //      Not sure what to do with this number.  -mpb-  2006/01/19

	    // Set command to read remote sensor temperature - Patgen CH
	    tr_write_int(PCHTMPCMD, ~channel, 0x1, 0);
	    //WaitmSec(250);
        
	    // Read register until busy bit is not 1
	    do
	    {
		if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

		remote_patgen_temp = tr_read_int(TPA_0, PCHTMPDAT, ~channel, errptr);
	    }
	    while ((remote_patgen_temp & 0x80000000) != 0);

	    temp_k = (sensor_ideality_factor / diode_ideality_factor) * (273 + remote_patgen_temp); // apply ideality factor
	    temp_c = temp_k - 273; // convert to Celsius
	    temperature = ((temp_c - 52.512) / 1.2386); // apply correlation equation
	}  //If connected to hardware

	if (!DLog.TestFloat(channel, temperature, dlogStr))
	{
	    testStatus = FALSE;
	    LpChan = channel;
	    sprintf(tb_DlogStr, "Channel %d (slot %d) %s - Halt On Error!", channel, slotnum, dlogStr);
	    DLog.HaltOnError(tb_DlogStr);//  ,LoopDefs3c, sizeof(LoopDefs3c)/sizeof(LoopDefs3c[0]));
	    tb_DlogStr[0]='\0';
	}
	else
	{
	    LpChan = channel;
	    sprintf(tb_DlogStr, "Channel %d (slot %d) %s - Halt On Test!", channel, slotnum, dlogStr);
	    DLog.HaltOnTest(tb_DlogStr);//,LoopDefs3c, sizeof(LoopDefs3c)/sizeof(LoopDefs3c[0]));
	    tb_DlogStr[0]='\0';
	}
    }

    return(testStatus);
}

// ===============================================================================================
// ===============================================================================================

// NOTE: Register info read from reg_diagnostic.h
// Array of registers to test using ALLPIN write on Format001 Registers ONLY
static reg_names Format001RegArray[] = 
{
   // Level Registers
   PEDVH,
   PEDVL,
   PEVTRM,
   PECVH,
   PECVL,
   PETCH,
   PETCL,
   PEISRC,
   PEISNK,
   PEVREF,
   PEPPMUFV,
   PEPPMUFI,
   PEPPCH,
   PEPPCL,
   PMUMAX,
   PMUMIN,
   // Level Gain Registers
   PEDVHGN,
   PEDVLGN,
   PEVTRMGN,
   PECVHGN,
   PECVLGN,
   PETCHGN,
   PETCLGN,
   PEISRCGN,
   PEISNKGN,
   PEVREFGN,
   PEPPMUFVGN,
//ma				PEPPMUFIGA,
//ma				PEPPMUFIGB,
//ma				PEPPMUFIGC,
//ma				PEPPMUFIGD,
//ma				PEPPMUFIGE,
   PEPPCHGN,
   PEPPCLGN,
   PMUMAXGV,
   PMUMINGV,
   // Level Offset Registers
   PEDVHOF,
   PEDVLOF,
   PEVTRMOF,
   PECVHOF,
   PECVLOF,
   PETCHOF,
   PETCLOF,
   PEISRCOF,
   PEISNKOF,
   PEVREFOF,
   PEPPMUFVOF,
//ma				PEPPMUFIOA,
//ma				PEPPMUFIOB,
//ma				PEPPMUFIOC,
//ma				PEPPMUFIOD,
//ma				PEPPMUFIOE,
   PEPPCHOF,
   PEPPCLOF,
   PMUMAXOV,
   PMUMINOV,
   // Relay Registers
   PERLY,
   // DCL Registers
   DCLCR,
   // PPMU Registers
   PPMUCR,
   PEPMEM,
   // Patgen Registers
   //	ADCDAT,
//ma				APFDAT,   
   APSCM,    
   BTSL,     
   CDPTR,    
   DCDAT,    
//ma				DPCMP,    
   FACPM,       
   FAFMTMD,  
   FAGREG,   
   FATG1,    
   FATG12EV, 
   FATG2,    
   FATG3,    
   FATG34EV, 
   FATG4,    
   FATSPTR,  
   MSFMM,    
   //		PEPPMU,   
   PFCNT,       
   PMDP,        
//				PPRNG,       
   RCOARSE,     
   RFINE,       
//ma				SETUP,       
   TGBUMPD,     
   TGBUMPR,     
   TGD1,        
   TGD12EV,     
   TGD2,        
   TGD3,        
   TGD34EV,     
   TGD4,        
//ma				TGMODE,      
   TGR1,    
   TGR12EV,    
   TGR2,       
   TGR3,       
   TGR34EV,    
   TGR4,       
   WFCP,
   LAST_REG
};


#if __NOT_CURRENTLY_USED__
// Array of group registers to test on Format001 Registers ONLY
static reg_names GroupRegArray[] = 
{
   // Level Registers
   GPEDVH,
   GPEDVL,
   GPEVTRM,
   GPECVH,
   GPECVL,
   GPETCH,
   GPETCL,
   //	GPEISRC,  //dave to add later 
   //	GPEISNK,  //dave to add later
   GPEVREF,
   GPEPPMUFV,
   GPEPPMUFI,
   GPEPPCH,
   GPEPPCL,
   GPMUMAX,
   GPMUMIN,
   // Relay Registers
   GPERLY,
   // DCL Registers
   GDCLCR,
   // PPMU Registers
   GPPMUCR,
   //	GPEPMEM,
   LAST_REG
};
#endif

#if __NOT_CURRENTLY_USED__
// Array of group registers to test with individual addresses on Format001 Registers ONLY
static reg_names IndGroupRegArray[] = 
{
   // Level Registers
   PEDVH,
   PEDVL,
   PEVTRM,
   PECVH,
   PECVL,
   PETCH,
   PETCL,
   //	PEISRC, //dave to add later 
   //	PEISNK, //dave to add later 
   PEVREF,
   PEPPMUFV,
   PEPPMUFI,
   PEPPCH,
   PEPPCL,
   PMUMAX,
   PMUMIN,
   // Relay Registers
   PERLY,
   // DCL Registers
   DCLCR,
   // PPMU Registers
   PPMUCR,
   //	PEPMEM, 
   LAST_REG
};
#endif


// Array of Format000 registers that have instance in FMT016 to test
// CAUTION ...Do Not change the order of these registers relative to array Format000RegInstFmt016ReadArray[]

static reg_names Format000RegInstFmt016Array[] = 
{
   CPAFTA,      // FMT000-046   RW E0174000 0001 Trigger On Address.
   CPAFTC,      // FMT000-047   RW E017C000 0001 Trigger On Count.
   CPAIFA,      // FMT000-044   RW E0164000 0001 Ignore Fail Address.
   CPAIFC,      // FMT000-045   RW E016C000 0001 Ignore Fail Count.
   CPASOA,      // FMT000-042   RW E0154000 0001 Stop On Address.
   CPASOC,      // FMT000-043   RW E015C000 0001 Stop On Count.
   CPATM1,      // FMT000-062   RW E01F4000 0001 CPM Mode.
   CPMPTR,      // FMT000-048   RW E0184000 0001 CPM Low Speed Address.
   DCMPSTS,     // FMT000-055   RW E01BC000 0001 Decompression Status 
   DIALGA,      // FMT000-263   RW E083C000 0001 Diagnostic log register.
   DIALGB,      // FMT000-264   RW E0844000 0001 Diagnostic log register.
   DIALGC,      // FMT000-265   RW E084C000 0001 Diagnostic log register.
   DIALGD,      // FMT000-266   RW E0854000 0001 Diagnostic log register.
   DIALMA,      // FMT000-267   RW E085C000 0001 Log mask register
   DIALMB,      // FMT000-268   RW E0864000 0001 Log mask register
   DIALMC,      // FMT000-269   RW E086C000 0001 Log mask register
   DIALMD,      // FMT000-270   RW E0874000 0001 Log mask register
   DIALRA,      // FMT000-271   RW E087C000 0001 Log diag compare result register
   DIALRB,      // FMT000-272   RW E0884000 0001 Log diag compare result register
   DIALRC,      // FMT000-273   RW E088C000 0001 Log diag compare result register
   DIALRD,      // FMT000-274   RW E0894000 0001 Log diag compare result register
   DPASTR,      // FMT000-060   RW E01E4000 0001 Global PATGEN Low Speed DPM pointer.
   DPACM,       // FMT000-056   RW E01C4000 0001 DPM Control Memory.
   //       DPAIM0,      // FMT000-057   RW E01CC000 0001 DPM Repeat Count Memory Lower Bits.
   //       DPAIM1,      // FMT000-058   RW E01D4000 0001 DPM Repeat Count Memory Upper Bits/SHD.          
   DPCAST,      // FMT000-059   RW E01DC000 0001 DPM Decompressed Data Destination Addr
   //        FLMYPTR,     // FMT000-234   RW E0754000      FLMY Mode Log Pointer Register. 
   IGCNT1,      // FMT000-063   R  E01FC000 0001 Loop Counter 1 Readback.
   IGCNT2,      // FMT000-064   R  E0204000 0001 Loop Counter 2 Readback.
   IGCNT3,      // FMT000-065   R  E020C000 0001 Loop Counter 3 Readback.
   IGCNT4,      // FMT000-066   R  E0214000 0001 Loop Counter 4 Readback.
   //        IGDAT,       // FMT000-067   RW E021C000 0001 CPM Instruction Memory - Data.
   //        IGINS,       // FMT000-069   RW E022C000 0001 CPM Instruction Memory - Instruction.
   IGJSRI,      // FMT000-070   RW E0234000 0001 JSRI Address Value.
   IGRPT,       // FMT000-071   R  E023C000 0001 CPM Repeat Counter Readback.
   IGSTART,     // FMT000-072   RW E0244000 0001 IGEN Address.
   IGSTKP,      // FMT000-073   RW E024C000 0001 Return Address Stack Pointer.
   IGSTK,       // FMT000-074   RW E0254000 0001 Return Address Stack Memory.
   //        IGTSMD,      // FMT000-075   RW E025C000 0001 Test Status and Mode.
   LGPTR,       // FMT000-083   RW E029C000 0001 Log Pointer Register.
   PMDG,        // FMT000-084   RW E02A4000 0001 PATGEN Global Mode Register.
   PSTREV,      // FMT000-276   RW E08A4000 0001 PATGEN Part Number Rev.
   PSTT,        // FMT000-052   RW E01A4000 0001 FIFO Status (DPM Instruction Generator).
   //         SEGEN,       // FMT000-086   RW E02B4000      SEGMENT ENABLE REGISTER
   //         SQCN,        // FMT000-080   RW E0284000 0001 Sequence Table Entry Control.
   SQDAT,       // FMT000-257    W E080C000 0001 Sequence Table Data
   //         SQSA,        // FMT000-078   RW E0274000 0001 Sequence Table Entry A.
   //         SQSO,        // FMT000-079   RW E027C000 0001 Sequence Table Entry O.
   SQST,        // FMT000-077   RW E026C000 0001 Sequence Start Location.
   SQSTOP,      // FMT000-121   RW E03CC000      Sequence Table Stop Address. 
   TSCLTSA,     // FMT000-049   RW E018C000 0001 CPM PTSA Memory Data.
   //         TSDLTSA,     // FMT000-061   RW E01EC000 0001 DPM PTSA Memory Data.
   TSDLY,       // FMT000-050   RW E0194000 0001 PATGEN Startup/Shutdown Delay
   TSPLTSA,     // FMT000-076   RW E0264000 0001 Period Memory Pointer.
   TSPER,       // FMT000-081   RW E028C000 0001 Period Value.
   TSSEQM,      // FMT000-082   RW E0294000 0001 Sequential Match Fails Pattern.
   //TSSMODE,     // FMT000-051   RW E019C000 0001 PATGEN Sequencer Mode
   LAST_REG
};


// Array of FMT016 Instance of Format000 registers to read 
// CAUTION ...Do Not change the order of these registers relative to array Format000RegInstFmt016Array[]
static reg_names Format000RegInstFmt016ReadArray[] =
{
   _CPAFTA16,   //  FMT016-118   RW E03B0040 0001 Trigger On Address.   
   _CPAFTC16,   //  FMT016-117   RW E03A8040 0001 Frequency trigger on Count 
   _CPAIFA16,   //  FMT016-115   RW E0398040 0001 Ignore Fail Address.
   _CPAIFC16,   //  FMT016-116   RW E03A0040 0001 Ignore Fail Count.
   _CPASOA16,   //  FMT016-119   RW E03B8040 0001 Stop On Address. 
   _CPASOC16,   //  FMT016-120   RW E03C0040 0001 Stop On Count. 
   _CPATM116,   //  FMT016-295   RW E0938040 0001 Control PATI CPM Mode.
   _CPMPTR16,   //  FMT016-049   RW E0188040 0001 CPM Low Speed Address.
   _DCMPSTS16,  //  FMT016-056   RW E01C0040 0001 Control PATI Decompression  Status           
   _DIALGA16,   //  FMT016-173   RW E0568040 0001 Log diag register
   _DIALGB16,   //  FMT016-174   RW E0570040 0001 Log diag register
   _DIALGC16,   //  FMT016-175   RW E0578040 0001 Log diag register
   _DIALGD16,   //  FMT016-176   RW E0580040 0001 Log diag register
   _DIALMA16,   //  FMT016-169   RW E0548040 0001 Log mask register
   _DIALMB16,   //  FMT016-170   RW E0550040 0001 Log mask register
   _DIALMC16,   //  FMT016-171   RW E0558040 0001 Log mask register
   _DIALMD16,   //  FMT016-172   RW E0560040 0001 Log mask register
   _DIALRA16,   //  FMT016-177   RW E0588040 0001 Log diag compare result register
   _DIALRB16,   //  FMT016-178   RW E0590040 0001 Log diag compare result register
   _DIALRC16,   //  FMT016-179   RW E0598040 0001 Log diag compare result register
   _DIALRD16,   //  FMT016-180   RW E05A0040 0001 Log diag compare result register
   _DPASTR16,   //  FMT016-098   RW E0310040 0001 Control PATI Low Speed DPM pointer.
   _DPACM16,    //  FMT016-057   RW E01C8040 0001 Control PATI DPM Control Memory.
   //        _DPAIM016,   //  FMT016-058   RW E01D0040 0001 Control PATI DPM Repeat Count Memory.
   //        _DPAIM116,   //  FMT016-059   RW E01D8040 0001 Control PATI DPM Repeat Count Memory.        
   _DPCAST16,   //  FMT016-121   RW E03C8040 0001 DPM Decompressed Data Destination Addr 
   //        _FLMYPTR16,  //  FMT016-123   RW E03D8040      FLMY Mode Log Pointer Register.  
   _IGCNT116,   //  FMT016-060   R  E01E0040 0001 Control PATI Loop Counter 1 Readback.
   _IGCNT216,   //  FMT016-061   R  E01E8040 0001 Control PATI Loop Counter 2 Readback.
   _IGCNT316,   //  FMT016-062   R  E01F0040 0001 Control PATI Loop Counter 3 Readback.
   _IGCNT416,   //  FMT016-063   R  E01F8040 0001 Control PATI Loop Counter 4 Readback.
   //         _IGDAT16,    //  FMT016-075   RW E0258040 0001 Channel PATI CPM Instr Memory - Data.
   //         _IGINS16,    //  FMT016-077   RW E0268040 0001 Control PATI CPM Instr Memory - Instr.
   _IGJSRI16,   //  FMT016-078   RW E0270040 0001 Control PATI JSRI Address Value.
   _IGRPT16,    //  FMT016-079   R  E0278040 0001 Control PATI CPM Repeat Counter Readback.
   _IGSTART16,  //  FMT016-080   RW E0280040 0001 Control PATI IGEN Address.
   _IGSTKP16,   //  FMT016-081   RW E0288040 0001 Control PATI Return Address Stack Pointer.       
   _IGSTK16,    //  FMT016-082   RW E0290040 0001 Control PATI Return Address Stack Memory.   
   //         _IGTSMD16,   //  FMT016-083   RW E0298040 0001 Control PATI Test Status and Mode.
   _LGPTR16,    //  FMT016-084   RW E02A0040 0001 Control PATI Log Pointer Register.
   _PMDG16,     //  FMT016-085   RW E02A8040 0001 Control PATI Log Mode Register.
   _PSTREV16,   //  FMT016-182   RW E05B0040 0001 PATGEN Part Number.
   _PSTT16,     //  FMT016-053   RW E01A8040 0001 Control FIFO Status (DPM Instr Generator).
   //          _PESEGN16,   //  FMT016-099   RW E0318040      PEC SEGMENT ENABLE REGISTER
   //          _SQCN16,     //  FMT016-068   RW E0220040 0001 Control PATI DPM Sequence Count
   _SQDAT16,    //  FMT016-165   RW E0528040 0001 Channel DPM Sequence Table Data
   //         _SQSA16,     //  FMT016-066   RW E0210040 0001 Control PATI DPM Pattern Start Address 
   //         _SQSO16,     //  FMT016-067   RW E0218040 0001 Control PATI DPM Pattern Stop Address.
   _SQST16,     //  FMT016-065   RW E0208040 0001 Control PATI DPM Sequence Start Location.
   _SQSTOP16,   //  FMT016-102   RW E0330040      Sequence Table Stop Address 
   _TSCLTSA16,  //  FMT016-050   RW E0190040 0001 CPM PTSA Memory Data.
   //         _TSDLTSA16,  //  FMT016-073   RW E0248040 0001 Control PATI DPM PTSA Memory Data.
   _TSDLY16,    //  FMT016-052   RW E01A0040 0001 Control PATI Startup/Shutdown Delay
   _TSPLTSA16,  //  FMT016-064   RW E0200040 0001 Control PATI Period Memory Pointer.          
   _TSPER16,    //  FMT016-069   RW E0228040 0001 Control PATI Period Value. 
   _TSSEQM16,   //  FMT016-070   RW E0230040 0001 Control PATI Seq Match Fails Pattern.
   //   _TSSMODE16,  //  FMT016-051   RW E0198040 0001 Control PATI Sequencer Mode
   LAST_REG  
};


// Array of Format000 registers that have instance in FMT004 to test
// CAUTION ...Do Not change the order of these registers relative to array Format000RegInstFmt004ReadArray[]
static reg_names Format000RegInstFmt004Array[] = 
{
   //        APGINS,      // FMT000-088   RW E02C4000 0001 APG Instruction Memory.
   CPAFTA,      // FMT000-046   RW E0174000 0001 Trigger On Address.
   CPAFTC,      // FMT000-047   RW E017C000 0001 Trigger On Count.
   CPAIFA,      // FMT000-044   RW E0164000 0001 Ignore Fail Address.
   CPAIFC,      // FMT000-045   RW E016C000 0001 Ignore Fail Count.
   CPASOA,      // FMT000-042   RW E0154000 0001 Stop On Address.
   CPASOC,      // FMT000-043   RW E015C000 0001 Stop On Count.
   CPATM1,      // FMT000-062   RW E01F4000 0001 CPM Mode.
   CPMPTR,      // FMT000-048   RW E0184000 0001 CPM Low Speed Address.
//ma            DCMPSTS,     // FMT000-055   RW E01BC000 0001 Decompression Status 
   DIALGA,      // FMT000-263   RW E083C000 0001 Diagnostic log register.
   DIALGB,      // FMT000-264   RW E0844000 0001 Diagnostic log register.
   DIALGC,      // FMT000-265   RW E084C000 0001 Diagnostic log register.
   DIALGD,      // FMT000-266   RW E0854000 0001 Diagnostic log register.
   DIALMA,      // FMT000-267   RW E085C000 0001 Log mask register
   DIALMB,      // FMT000-268   RW E0864000 0001 Log mask register
   DIALMC,      // FMT000-269   RW E086C000 0001 Log mask register
   DIALMD,      // FMT000-270   RW E0874000 0001 Log mask register
   DIALRA,      // FMT000-271   RW E087C000 0001 Log diag compare result register
   DIALRB,      // FMT000-272   RW E0884000 0001 Log diag compare result register
   DIALRC,      // FMT000-273   RW E088C000 0001 Log diag compare result register
   DIALRD,      // FMT000-274   RW E0894000 0001 Log diag compare result register
   //     DPASTR,      // FMT000-060   RW E01E4000 0001 Global PATGEN Low Speed DPM pointer.
   DPCAST,      // FMT000-059   RW E01DC000 0001 DPM Decompressed Data Destination Addr
   IGCNT1,      // FMT000-063   R  E01FC000 0001 Loop Counter 1 Readback.
   IGCNT2,      // FMT000-064   R  E0204000 0001 Loop Counter 2 Readback.
   IGCNT3,      // FMT000-065   R  E020C000 0001 Loop Counter 3 Readback.
   IGCNT4,      // FMT000-066   R  E0214000 0001 Loop Counter 4 Readback.
   //     IGDAT,       // FMT000-067   RW E021C000 0001 CPM Instruction Memory - Data.
   //     IGINS,       // FMT000-069   RW E022C000 0001 CPM Instruction Memory - Instruction.
   IGJSRI,      // FMT000-070   RW E0234000 0001 JSRI Address Value.
   IGRPT,       // FMT000-071   R  E023C000 0001 CPM Repeat Counter Readback.
   IGSTART,     // FMT000-072   RW E0244000 0001 IGEN Address.
   IGSTKP,      // FMT000-073   RW E024C000 0001 Return Address Stack Pointer.
   IGSTK,       // FMT000-074   RW E0254000 0001 Return Address Stack Memory.
   //     IGTSMD,      // FMT000-075   RW E025C000 0001 Test Status and Mode.
   LGPTR,       // FMT000-083   RW E029C000 0001 Log Pointer Register.
   PMDG,        // FMT000-084   RW E02A4000 0001 PATGEN Global Mode Register.
//ma            PSTREV,      // FMT000-276   RW E08A4000 0001 PATGEN Part Number Rev.
   PSTT,        // FMT000-052   RW E01A4000 0001 FIFO Status (DPM Instruction Generator).
   //     SQCN,        // FMT000-080   RW E0284000 0001 Sequence Table Entry Control.
   SQDAT,       // FMT000-257    W E080C000 0001 Sequence Table Data
   //     SQSA,        // FMT000-078   RW E0274000 0001 Sequence Table Entry A.
   //     SQSO,        // FMT000-079   RW E027C000 0001 Sequence Table Entry O.
   SQST,        // FMT000-077   RW E026C000 0001 Sequence Start Location.
   TSDLY,       // FMT000-050   RW E0194000 0001 PATGEN Startup/Shutdown Delay
   TSPER,       // FMT000-081   RW E028C000 0001 Period Value.
   TSPLTSA,     // FMT000-076   RW E0264000 0001 Period Memory Pointer.
   TSSEQM,      // FMT000-082   RW E0294000 0001 Sequential Match Fails Pattern.
   //      TSSMODE,     // FMT000-051   RW E019C000 0001 PATGEN Sequencer Mode
   VREGD,       // FMT000-256   RW E0804000 0001 D Addend Value.
   VREGX,       // FMT000-231   RW E073C000 0001 X Addend Value.
   VREGY,       // FMT000-232   RW E0744000 0001 Y Addend Value.
   VREGZ,       // FMT000-233   RW E074C000 0001 Z Addend Value.
   LAST_REG
};


// Array of FMT004 Instance of Format000 registers to read
// CAUTION ...Do Not change the order of these registers relative to array Format000RegInstFmt004Array[]
static reg_names Format000RegInstFmt004ReadArray[] =
{
   //      _APGINS4,    //  FMT004-014   RW E0070010 0001 APG Instruction Memory.
   _CPAFTA4,    //  FMT004-071   RW E0238010 0001 Trigger On Address. 
   _CPAFTC4,    //  FMT004-066   RW E0210010 0001 Frequency trigger on Count 
   _CPAIFA4,    //  FMT004-064   RW E0200010 0001 Ignore Fail Address.
   _CPAIFC4,    //  FMT004-065   RW E0208010 0001 Ignore Fail Count.
   _CPASOA4,    //  FMT004-072   RW E0240010 0001 Stop On Address. 
   _CPASOC4,    //  FMT004-073   RW E0248010 0001 Stop On Count. 
   _CPATM14,    //  FMT004-044   RW E0160010 0001 Channel PATI CPM Mode.
   _CPMPTR4,    //  FMT004-023   RW E00B8010 0001 CPM Low Speed Address._DCMPSTS16 FMT016-056   RW E01C0040 0001 Control PATI Decompression  Status 
//ma            _DCMPSTS4,   //  FMT004-029   RW E00E8010 0001 Channel PATI Decompression  Status 
   _DIALGA4,    //  FMT004-128   RW E0400010 0001 Log diag register
   _DIALGB4,    //  FMT004-129   RW E0408010 0001 Log diag register
   _DIALGC4,    //  FMT004-130   RW E0410010 0001 Log diag register
   _DIALGD4,    //  FMT004-131   RW E0418010 0001 Log diag register
   _DIALMA4,    //  FMT004-124   RW E03E0010 0001 Log mask register
   _DIALMB4,    //  FMT004-125   RW E03E8010 0001 Log mask register
   _DIALMC4,    //  FMT004-126   RW E03F0010 0001 Log mask register
   _DIALMD4,    //  FMT004-127   RW E03F8010 0001 Log mask register
   _DIALRA4,    //  FMT004-132   RW E0420010 0001 Log diag compare result register
   _DIALRB4,    //  FMT004-166   RW E0530010 0001 Log diag compare result register
   _DIALRC4,    //  FMT004-167   RW E0538010 0001 Log diag compare result register
   _DIALRD4,    //  FMT004-168   RW E0540010 0001 Log diag compare result register
   //       _DPASTR4,    //  FMT004-063   RW E01F8010 0001 Channel PATI Low Speed DPM pointer.
   _DPCAST4,    //  FMT004-030   RW E00F0010 0001 Channel PATI DPM Decompressed Dest Addr.
   _IGCNT14,    //  FMT004-031   R  E00F8010 0001 Channel PATI Loop Counter 1 Readback.
   _IGCNT24,    //  FMT004-032   R  E0100010 0001 Channel PATI Loop Counter 2 Readback.
   _IGCNT34,    //  FMT004-033   R  E0108010 0001 Channel PATI Loop Counter 3 Readback.
   _IGCNT44,    //  FMT004-034   R  E0110010 0001 Channel PATI Loop Counter 4 Readback.
   //        _IGDAT4,     //  FMT004-045   RW E0168010 0001 Channel PATI CPM Instr Memory - Data.
   //        _IGINS4,     //  FMT004-047   RW E0178010 0001 Channel PATI CPM Instr Memory - Instr.
   _IGJSRI4,    //  FMT004-048   RW E0180010 0001 Channel PATI JSRI Address Value.
   _IGRPT4,     //  FMT004-049   R  E0188010 0001 Channel PATI CPM Repeat Counter Readback.
   _IGSTART4,   //  FMT004-050   RW E0190010 0001 Channel PATI IGEN Address.
   _IGSTKP4,    //  FMT004-051   RW E0198010 0001 Channel PATI Return Address Stack Pointer.
   _IGSTK4,     //  FMT004-052   RW E01A0010 0001 Channel PATI Return Address Stack Memory.
   //        _IGTSMD4,    //  FMT004-053   RW E01A8010 0001 Channel PATI Test Status and Mode.
   _LGPTR4,     //  FMT004-054   RW E01B0010 0001 Channel PATI Log Pointer Register.
   _PMDG4,      //  FMT004-060   RW E01E0010 0001 Channel PATI Log Mode Register.
//ma            _PSTREV4,    //  FMT004-190   RW E05F0010 0001 PATGEN Part Number.
   _PSTT4,      //  FMT004-026   RW E00D0010 0001 Channel FIFO Status (DPM Instr Generator).
   //        _SQCN4,      //  FMT004-039   RW E0138010 0001 Channel PATI DPM Sequence Count
   _SQDAT4,     //  FMT004-093   RW E02E8010 0001 Channel DPM Sequence Table Data
   //        _SQSA4,      //  FMT004-037   RW E0128010 0001 Channel PATI DPM Pattern Start Address 
   //        _SQSO4,      //  FMT004-038   RW E0130010 0001 Channel PATI DPM Pattern Stop Address.
   _SQST4,      //  FMT004-036   RW E0120010 0001 Channel PATI DPM Sequence Start Location.
   _TSDLY4,     //  FMT004-025   RW E00C8010 0001 Channel PATI Startup/Shutdown Delay
   _TSPER4,     //  FMT004-040   RW E0140010 0001 Channel PATI Period Value.
   _TSPLTSA4,   //  FMT004-035   RW E0118010 0001 Channel PATI Period Memory Pointer.
   _TSSEQM4,    //  FMT004-041   RW E0148010 0001 Channel PATI Seq Match Fails Pattern.
   //        _TSSMODE4,   //  FMT004-024   RW E00C0010 0001 Channel PATI Sequencer Mode
   _VREGD4,     //  FMT004-092   RW E02E0010 0001 D Data Value.
   _VREGX4,     //  FMT004-068   RW E0220010 0001 X Addend Value. 
   _VREGY4,     //  FMT004-069   RW E0228010 0001 Y Addend Value. 
   _VREGZ4,     //  FMT004-070   RW E0230010 0001 Z Addend Value. 
   LAST_REG  
};

// Array of Format016 registers to test
static reg_names Format016RegArray[] = 
{
   //  ADCBCR,     // FMT016-356   RW E0B20040      ADCBCR
   //  ADCCCR,     // FMT016-355   RW E0B18040      ADCCCR
   CTCCON,     // FMT016-031   RW E00F8040 0001 CPM Ancillary Control Memory Data.
   //  DCLTMPEN,   // FMT016-013   RW E0068040      DCL Temperature Enable Register
   //  DPREC,      // FMT016-044   RW E0160040 0001 DPM Ancillary Control Memory Data. 
   FAFMTMDCTD, // FMT016-238   RW E0770040 0001 Format Mode register channel 3
   FAFPINCT,   // FMT016-202   RW E0650040 0001 Pin Fail Flag
   FAPFM,      // FMT016-032   RW E0100040 0001 Pin Fail Mask.
   FAPFMCT,    // FMT016-201   RW E0648040 0001 Pin Fail Flag
   GRPADR,     // FMT016-012   RW E0060040      GlobalTable Address Register
   GRPDAT,     // FMT016-011   RW E0058040      GlobalTable Data Register
   //  LVLCTL,     // FMT016-351   RW E0AF8040      LVLCTL
   MSFMMCTD,   // FMT016-210   RW E0690040 0001 Mixed Signal Format Marker Mask, channel 3
   PCTTMPCMD,  // FMT016-019   RW E0098040      Patgen CT Temp. Command Register  
   //  PCTTMPCON,  // FMT016-008   RW E0040040      PEC Patgen CT Temp. Configuration Register
   PCTTMPDAT,  // FMT016-020   RW E00A0040      Patgen CT Temp. Read Temperature Register.
//bojan       PCTTMPPL,   // FMT016-005   RW E0028040      PEC Patgen CT ASIC High Limit Register
//bojan       PCTTMPSL,   // FMT016-006   RW E0030040      PEC Patgen CT Sensor High Limit Register
   PCTTMPSTAT, // FMT016-007   RW E0038040      PEC Patgen CT Temp. Status Register
   //  PEBIBBMD,   // FMT016-038   RW E0130040      PEC BIBB Mode Control //don't mess with this
   PECAL,      // FMT016-009   RW E0048040      DC CAL Relay Control.
   PEMINH,     // FMT016-002   RW E0010040      PPMU Measure Inhibit
   PMUGNG,     // FMT016-010   RW E0050040      PPMU Go NoGo Register
   //  PPBUG,      // FMT016-001   RW E0008040      PECFX ADC Control.
   RCOARSECTD, // FMT016-290   RW E0910040 0001 Response coarse inc/dec register, channel 3
   REGADDCNT,  // FMT016-145   RW E0488040      Register Memory Address Counter
   //  REGADDR,    // FMT016-147   RW E0498040      Register Memory Address Register
   //  REGCNL,     // FMT016-150   RW E04B0040      Register Memory Control
   REGCURADD,  // FMT016-143   RW E0478040      Register Memory Current Address
   REGCURVEC,  // FMT016-144   RW E0480040      Register Memory Current Vector
   //  REGDATA,    // FMT016-148   RW E04A0040      Register Memory Data
   //  REGDATSIZ,  // FMT016-151   RW E04B8040      Register Memory Data Size
   //  REGNEXTADD, // FMT016-141   RW E0468040      Register Memory Next Address
   //  REGNEXTVEC, // FMT016-142   RW E0470040      Register Memory Next Vector
   REGREV,     // FMT016-140   RW E0460040      Register Memory FPGA Revision
   //  REGSERSEL,  // FMT016-153   RW E04C8040      Register Memory Serial Select
   //  REGTRGCNL,  // FMT016-149   RW E04A8040      Register Memory Trigger Control 
   RFINECTD,   // FMT016-294   RW E0930040 0001 Response fine inc/dec register, channel 3
   //ma	 SETUPCTD,   // FMT016-218   RW E06D0040 0001 Timing Generator Setup register channel 3
   TCAPTR,     // FMT016-034   RW E0110040 0001 Pointer to TCATCI ram.
   TESTREG,    // FMT016-015   RW E0078040      BI Test Register
   TGBUMPDCTD, // FMT016-282   RW E08D0040 0001 Driver Bump RAM, channel 3
   TGBUMPRCTD, // FMT016-286   RW E08F0040 0001 Response Bump RAM, channel 3
   TGD12EVCTD, // FMT016-258   RW E0810040 0001 Drive Markers 1 & 2 event register channel 
   TGD1CTD,    // FMT016-222   RW E06F0040 0001 TGD1 Marker for CT channel 3
   TGD2CTD,    // FMT016-226   RW E0710040 0001 TGD2 Marker for CT channel 3
   TGD34EVCTD, // FMT016-262   RW E0830040 0001 Drive Markers 3 & 4 event register channel 
   TGD3CTD,    // FMT016-230   RW E0730040 0001 TGD3 Marker for CT channel 3
   TGD4CTD,    // FMT016-234   RW E0750040 0001 TGD4 Marker for CT channel 3
   //ma  TGMODECTA,  // FMT016-211   RW E0698040 0001 Timing Generator Mode register, channel 0
   //ma  TGMODECTB,  // FMT016-212   RW E06A0040 0001 Timing Generator Mode register, channel 1
   //ma  TGMODECTC,  // FMT016-213   RW E06A8040 0001 Timing Generator Mode register, channel 2
   //ma  TGMODECTD,  // FMT016-214   RW E06B0040 0001 Timing Generator Mode register, channel 3
   TGR12EVCTD, // FMT016-266   RW E0850040 0001 Response Markers 1 & 2 event reg channel 3
   TGR1CTD,    // FMT016-242   RW E0790040 0001 TGR1 Marker for CT channel 3
   TGR2CTD,    // FMT016-246   RW E07B0040 0001 TGR2 Marker for CT channel 3
   TGR34EVCTD, // FMT016-270   RW E0870040 0001 Response Markers 3 & 4 event reg channel 3
   TGR3CTD,    // FMT016-250   RW E07D0040 0001 TGR3 Marker for CT channel 3
   TGR4CTD,    // FMT016-254   RW E07F0040 0001 TGR4 Marker for CT channel 3
   //ma  TMUSEL,     // FMT016-357   RW E0B28040      TMU Select Register
   //     TSPTRCTA,   // FMT016-203   RW E0658040 0001 Time Set Pointer register, channel 0
   //     TSPTRCTB,   // FMT016-204   RW E0660040 0001 Time Set Pointer register, channel 1
   //     TSPTRCTC,   // FMT016-205   RW E0668040 0001 Time Set Pointer register, channel 2
   //     TSPTRCTD,   // FMT016-206   RW E0670040 0001 Time Set Pointer register, channel 3
   VXMSBCPER,  // FMT016-106   RW E0350040 0001 Master Sync Bus Clock Period 
   _CPADPA16,  // FMT016-183   RW E05B8040 0001 DPS Trigger On Address
   _CPADPC16,  // FMT016-184   RW E05C0040 0001 DPS Trigger On Count
   _CPAFTA16,  // FMT016-118   RW E03B0040 0001 Trigger On Address. 
   _CPAFTC16,  // FMT016-117   RW E03A8040 0001 Frequency trigger on Count 
   _CPAIFA16,  // FMT016-115   RW E0398040 0001 Ignore Fail Address.
   _CPAIFC16,  // FMT016-116   RW E03A0040 0001 Ignore Fail Count.
   _CPASOA16,  // FMT016-119   RW E03B8040 0001 Stop On Address. 
   _CPASOC16,  // FMT016-120   RW E03C0040 0001 Stop On Count. 
   _CPATM116,  // FMT016-295   RW E0938040 0001 Control PATI CPM Mode.
   _CPMPTR16,  // FMT016-049   RW E0188040 0001 CPM Low Speed Address.
   _CTSOF16,   // FMT016-055   RW E01B8040 0001 Control PATI Stop On Fail Counter.
//ma              _DCMPSTS16, // FMT016-056   RW E01C0040 0001 Control PATI Decompression  Status 
   _DIALGA16,  // FMT016-173   RW E0568040 0001 Log diag register
   _DIALGB16,  // FMT016-174   RW E0570040 0001 Log diag register
   _DIALGC16,  // FMT016-175   RW E0578040 0001 Log diag register
   _DIALGD16,  // FMT016-176   RW E0580040 0001 Log diag register
   _DIALMA16,  // FMT016-169   RW E0548040 0001 Log mask register
   _DIALMB16,  // FMT016-170   RW E0550040 0001 Log mask register
   _DIALMC16,  // FMT016-171   RW E0558040 0001 Log mask register
   _DIALMD16,  // FMT016-172   RW E0560040 0001 Log mask register
   _DIALRA16,  // FMT016-177   RW E0588040 0001 Log diag compare result register
   _DIALRB16,  // FMT016-178   RW E0590040 0001 Log diag compare result register
   _DIALRC16,  // FMT016-179   RW E0598040 0001 Log diag compare result register
   _DIALRD16,  // FMT016-180   RW E05A0040 0001 Log diag compare result register
   //          _DLOGU0_16, // FMT016-021   RW E00A8040 0001 CT Data Log 0 
   //          _DLOGU1_16, // FMT016-039   RW E0138040 0001 CT Data Log 1 
   //          _DLOGU2_16, // FMT016-054   RW E01B0040 0001 CT Data Log 2 
   //          _DLOGU3_16, // FMT016-076   RW E0260040 0001 CT Data Log 3 
   //         _DPASTR16,  // FMT016-098   RW E0310040 0001 Control PATI Low Speed DPM pointer.
   _DPACM16,   // FMT016-057   RW E01C8040 0001 Control PATI DPM Control Memory.
   //        _DPAIM016,  // FMT016-058   RW E01D0040 0001 Control PATI DPM Repeat Count Memory.
   //        _DPAIM116,  // FMT016-059   RW E01D8040 0001 Control PATI DPM Repeat Count Memory. 
   _DPCAST16,  // FMT016-121   RW E03C8040 0001 DPM Decompressed Data Destination Addr 
   _FAILS16,   // FMT016-094   RW E02F0040      FAIL data Log.
   //        _FLMYPTR16, // FMT016-123   RW E03D8040      FLMY Mode Log Pointer Register. 
   //        _IGINS16,   // FMT016-077   RW E0268040 0001 Control PATI CPM Instr Memory - Instr.
   //        _IGDAT16,   // FMT016-075   RW E0258040 0001 Channel PATI CPM Instr Memory - Data.
   _IGJSRI16,  // FMT016-078   RW E0270040 0001 Control PATI JSRI Address Value.
   _IGSTART16, // FMT016-080   RW E0280040 0001 Control PATI IGEN Address.
   _IGSTKP16,  // FMT016-081   RW E0288040 0001 Control PATI Return Address Stack Pointer.
   _IGSTK16,	  // FMT016-082   RW E0290040 0001 Control PATI Return Address Stack Memory.
   //           _IGTSMD16,  // FMT016-083   RW E0298040 0001 Control PATI Test Status and Mode.
   _LGMD,      // FMT016-122   RW E03D0040 0001 Log Mode Copy from PMDG 
   _LGPTR16,   // FMT016-084   RW E02A0040 0001 Control PATI Log Pointer Register.
   _PGODT16,   // FMT016-127   RW E03F8040 0001 Patgen On Die Termination
   _PMDG16,    // FMT016-085   RW E02A8040 0001 Control PATI Log Mode Register.
//ma              _PSTREV16,  // FMT016-182   RW E05B0040 0001 PATGEN Part Number.
   _PSTT16,    // FMT016-053   RW E01A8040 0001 Control FIFO Status (DPM Instr Generator).
   _SQST16,    // FMT016-065   RW E0208040 0001 Control PATI DPM Sequence Start Location.  
   //     _SQCN16,    // FMT016-068   RW E0220040 0001 Control PATI DPM Sequence Count
   _SQDAT16,   // FMT016-165   RW E0528040 0001 Channel DPM Sequence Table Data
   //     _SQSA16,    // FMT016-066   RW E0210040 0001 Control PATI DPM Pattern Start Address 
   //     _SQSO16,    // FMT016-067   RW E0218040 0001 Control PATI DPM Pattern Stop Address.
   _SQSTOP16,  // FMT016-102   RW E0330040      Sequence Table Stop Address 
   _TSCLTSA16, // FMT016-050   RW E0190040 0001 CPM PTSA Memory Data.
   //     _TSDLTSA16, // FMT016-073   RW E0248040 0001 Control PATI DPM PTSA Memory Data.
   _TSDLY16,   // FMT016-052   RW E01A0040 0001 Control PATI Startup/Shutdown Delay
   _TSPLTSA16, // FMT016-064   RW E0200040 0001 Control PATI Period Memory Pointer.             
   _TSPER16,   // FMT016-069   RW E0228040 0001 Control PATI Period Value.
   _TSSEQM16,  // FMT016-070   RW E0230040 0001 Control PATI Seq Match Fails Pattern.
   //      _TSSMODE16, // FMT016-051   RW E0198040 0001 Control PATI Sequencer Mode
   _WFCP0_16,  // FMT016-135   RW E0438040 0001 CT WFCP Log CH0 
   _WFCP1_16,  // FMT016-129   RW E0408040 0001 CT WFCP Log CH1 			
   /*
     // With ALLPIN WRITE ON, write to either of the four channel registers (A,B,C,D)
     // causes the same write to happen on all four channel registers (A thru D)
     // Only channel 3 (D) is tested and the rest are commented out
     // This is a known bug in PATGEN.

     FAFMTMDCTA, // FMT016-235   RW E0758040 0001 Format Mode register channel 0
     FAFMTMDCTB, // FMT016-236   RW E0760040 0001 Format Mode register channel 1
     FAFMTMDCTC, // FMT016-237   RW E0768040 0001 Format Mode register channel 2
     MSFMMCTA,   // FMT016-207   RW E0678040 0001 Mixed Signal Format Marker Mask, channel 0
     MSFMMCTB,   // FMT016-208   RW E0680040 0001 Mixed Signal Format Marker Mask, channel 1
     MSFMMCTC,   // FMT016-209   RW E0688040 0001 Mixed Signal Format Marker Mask, channel 2
     RCOARSECTA, // FMT016-287   RW E08F8040 0001 Response coarse inc/dec register, channel 0
     RCOARSECTB, // FMT016-288   RW E0900040 0001 Response coarse inc/dec register, channel 1
     RCOARSECTC, // FMT016-289   RW E0908040 0001 Response coarse inc/dec register, channel 2
     RFINECTA,   // FMT016-291   RW E0918040 0001 Response fine inc/dec register, channel 0
     RFINECTB,   // FMT016-292   RW E0920040 0001 Response fine inc/dec register, channel 1
     RFINECTC,   // FMT016-293   RW E0928040 0001 Response fine inc/dec register, channel 2
//ma			  SETUPCTA,   // FMT016-215   RW E06B8040 0001 Timing Generator Setup register channel 0
//ma			  SETUPCTB,   // FMT016-216   RW E06C0040 0001 Timing Generator Setup register channel 1
//ma			  SETUPCTC,   // FMT016-217   RW E06C8040 0001 Timing Generator Setup register channel 2
TGBUMPDCTA, // FMT016-279   RW E08B8040 0001 Driver Bump RAM, channel 0
TGBUMPDCTB, // FMT016-280   RW E08C0040 0001 Driver Bump RAM, channel 1
TGBUMPDCTC, // FMT016-281   RW E08C8040 0001 Driver Bump RAM, channel 2
TGBUMPRCTA, // FMT016-283   RW E08D8040 0001 Response Bump RAM, channel 0
TGBUMPRCTB, // FMT016-284   RW E08E0040 0001 Response Bump RAM, channel 1
TGBUMPRCTC, // FMT016-285   RW E08E8040 0001 Response Bump RAM, channel 2
TGD12EVCTA, // FMT016-255   RW E07F8040 0001 Drive Markers 1 & 2 event register channel 
TGD12EVCTB, // FMT016-256   RW E0800040 0001 Drive Markers 1 & 2 event register channel 
TGD12EVCTC, // FMT016-257   RW E0808040 0001 Drive Markers 1 & 2 event register channel 
TGD1CTA,    // FMT016-219   RW E06D8040 0001 TGD1 Marker for CT channel 0
TGD1CTB,    // FMT016-220   RW E06E0040 0001 TGD1 Marker for CT channel 1
TGD1CTC,    // FMT016-221   RW E06E8040 0001 TGD1 Marker for CT channel 2
TGD2CTA,    // FMT016-223   RW E06F8040 0001 TGD2 Marker for CT channel 0
TGD2CTB,    // FMT016-224   RW E0700040 0001 TGD2 Marker for CT channel 1
TGD2CTC,    // FMT016-225   RW E0708040 0001 TGD2 Marker for CT channel 2
TGD34EVCTA, // FMT016-259   RW E0818040 0001 Drive Markers 3 & 4 event register channel 
TGD34EVCTB, // FMT016-260   RW E0820040 0001 Drive Markers 3 & 4 event register channel 
TGD34EVCTC, // FMT016-261   RW E0828040 0001 Drive Markers 3 & 4 event register channel 
TGD3CTA,    // FMT016-227   RW E0718040 0001 TGD3 Marker for CT channel 0
TGD3CTB,    // FMT016-228   RW E0720040 0001 TGD3 Marker for CT channel 1
TGD3CTC,    // FMT016-229   RW E0728040 0001 TGD3 Marker for CT channel 2
TGD4CTA,    // FMT016-231   RW E0738040 0001 TGD4 Marker for CT channel 0
TGD4CTB,    // FMT016-232   RW E0740040 0001 TGD4 Marker for CT channel 1
TGD4CTC,    // FMT016-233   RW E0748040 0001 TGD4 Marker for CT channel 2
TGR12EVCTA, // FMT016-263   RW E0838040 0001 Response Markers 1 & 2 event reg channel 0
TGR12EVCTB, // FMT016-264   RW E0840040 0001 Response Markers 1 & 2 event reg channel 1
TGR12EVCTC, // FMT016-265   RW E0848040 0001 Response Markers 1 & 2 event reg channel 2
TGR1CTA,    // FMT016-239   RW E0778040 0001 TGR1 Marker for CT channel 0
TGR1CTB,    // FMT016-240   RW E0780040 0001 TGR1 Marker for CT channel 1
TGR1CTC,    // FMT016-241   RW E0788040 0001 TGR1 Marker for CT channel 2
TGR2CTA,    // FMT016-243   RW E0798040 0001 TGR2 Marker for CT channel 0
TGR2CTB,    // FMT016-244   RW E07A0040 0001 TGR2 Marker for CT channel 1
TGR2CTC,    // FMT016-245   RW E07A8040 0001 TGR2 Marker for CT channel 2
TGR34EVCTA, // FMT016-267   RW E0858040 0001 Response Markers 3 & 4 event reg channel 0
TGR34EVCTB, // FMT016-268   RW E0860040 0001 Response Markers 3 & 4 event reg channel 1
TGR34EVCTC, // FMT016-269   RW E0868040 0001 Response Markers 3 & 4 event reg channel 2
TGR3CTA,    // FMT016-247   RW E07B8040 0001 TGR3 Marker for CT channel 0
TGR3CTB,    // FMT016-248   RW E07C0040 0001 TGR3 Marker for CT channel 1
TGR3CTC,    // FMT016-249   RW E07C8040 0001 TGR3 Marker for CT channel 2
TGR4CTA,    // FMT016-251   RW E07D8040 0001 TGR4 Marker for CT channel 0
TGR4CTB,    // FMT016-252   RW E07E0040 0001 TGR4 Marker for CT channel 1
TGR4CTC,    // FMT016-253   RW E07E8040 0001 TGR4 Marker for CT channel 2             
			*/
   LAST_REG
};


// Array of Format004 registers to test
static reg_names Format004RegArray[] =
{
   CTPFCNT,    //    FMT004-022   R  E00B0010 0001 Control PATI per 4 pin fail count    
   DPAST4,     //    FMT004-059   RW E01D8010 0001 Pin Last DPM Address.
   //  DSB_REG,    //    FMT004-098   RW E0310010      DSB Reg
   //  FAFFLGS,    //    FMT004-019   RW E0098010 0001 Fail Flag Select
   //  FASCPER,    //    FMT004-017   RW E0088010 0001 Sync Clock Period
   //  FMSCAN,     //    FMT004-191   RW E05F8010 0001 Fail Map Scan    
   GFCNT,      //    FMT004-046   R  E0170010 0001 Channel PATI global fail count read back 
   //  PCHTMPCMD,  //    FMT004-099   RW E0318010      PEC Patgen CH Temp. Command Register
   //  PCHTMPCON,  //    FMT004-102   RW E0330010      PEC Patgen CH Temp. Configuration Register.
   PCHTMPDAT,  //    FMT004-101   RW E0328010      PEC Patgen CH Temp. Command Register
   PCHTMPPL,   //    FMT004-105   RW E0348010      PEC Patgen CH ASIC High Limit Register
   PCHTMPSL,   //    FMT004-104   RW E0340010      PEC Patgen CH Sensor High Limit Register
   PCHTMPSTAT, //    FMT004-103   RW E0338010      PEC Patgen CH Temp. Status Register.
   //  PGODT,      //    FMT004-134   RW E0430010 0001 Patgen On Die Termination
   PLOGD4,     //    FMT004-062   R  E01F0010 0001 PATTERN data Log & DUMP.
   //  PSTMUX,     //    FMT004-094   RW E02F0010 0001 CTMU Control.
   TSFREQC,    //    FMT004-013   R  E0068010 0001 Channel PATI Frequency Measurement Counter
   //  TSFREQM,    //    FMT004-011   RW E0058010 0001 Channel Frequency Measurement Mode
   //  VXAMSU,     //    FMT004-090   RW E02D0010 0001 Track Mode Action register
   //  VXPXOR,     //    FMT004-086   RW E02B0010 0001 XOR Mode Vector Modification
   //  VXSCMD,     //    FMT004-015   RW E0078010 0001 Channel PATI PGEN/SCGEN Mode.
   //  VXTSCTL,    //    FMT004-087   RW E02B8010 0001 Track Mode Control Register
   //  VXTSMAP,    //    FMT004-088   RW E02C0010 0001 Track Mode Map register
   //  VXTSRAC,    //    FMT004-089   RW E02C8010 0001 Track Mode Action register
   VXTSRSLT,   //    FMT004-091   RW E02D8010      Track Mode Result
   //  _APGINS4,    //  FMT004-014   RW E0070010 0001 APG Instruction Memory. 
   //----ALLPIN write not working on all channels for following registers-----//:   
   _CPAFTA4,    //  FMT004-071   RW E0238010 0001 Trigger On Address. 
   _CPAFTC4,    //  FMT004-066   RW E0210010 0001 Frequency trigger on Count 
   _CPAIFA4,    //  FMT004-064   RW E0200010 0001 Ignore Fail Address.
   _CPAIFC4,    //  FMT004-065   RW E0208010 0001 Ignore Fail Count.
   _CPASOA4,    //  FMT004-072   RW E0240010 0001 Stop On Address. 
   _CPASOC4,    //  FMT004-073   RW E0248010 0001 Stop On Count. 
   //  _CPATM14,    //  FMT004-044   RW E0160010 0001 Channel PATI CPM Mode.
   _CPMPTR4,    //  FMT004-023   RW E00B8010 0001 CPM Low Speed Address._DCMPSTS16 FMT016-056   RW E01C0040 0001 Control PATI Decompression  Status 
   _DCMPSTS4,   //  FMT004-029   RW E00E8010 0001 Channel PATI Decompression  Status 
   _DIALGA4,    //  FMT004-128   RW E0400010 0001 Log diag register
   _DIALGB4,    //  FMT004-129   RW E0408010 0001 Log diag register
   _DIALGC4,    //  FMT004-130   RW E0410010 0001 Log diag register
   _DIALGD4,    //  FMT004-131   RW E0418010 0001 Log diag register
   _DIALMA4,    //  FMT004-124   RW E03E0010 0001 Log mask register
   _DIALMB4,    //  FMT004-125   RW E03E8010 0001 Log mask register
   _DIALMC4,    //  FMT004-126   RW E03F0010 0001 Log mask register
   _DIALMD4,    //  FMT004-127   RW E03F8010 0001 Log mask register
   _DIALRA4,    //  FMT004-132   RW E0420010 0001 Log diag compare result register
   _DIALRB4,    //  FMT004-166   RW E0530010 0001 Log diag compare result register
   _DIALRC4,    //  FMT004-167   RW E0538010 0001 Log diag compare result register
   _DIALRD4,    //  FMT004-168   RW E0540010 0001 Log diag compare result register
   //  _DPASTR4,    //  FMT004-063   RW E01F8010 0001 Channel PATI Low Speed DPM pointer.
   _DPCAST4,    //  FMT004-030   RW E00F0010 0001 Channel PATI DPM Decompressed Dest Addr.
   _IGCNT14,    //  FMT004-031   R  E00F8010 0001 Channel PATI Loop Counter 1 Readback.
   _IGCNT24,    //  FMT004-032   R  E0100010 0001 Channel PATI Loop Counter 2 Readback.
   _IGCNT34,    //  FMT004-033   R  E0108010 0001 Channel PATI Loop Counter 3 Readback.
   _IGCNT44,    //  FMT004-034   R  E0110010 0001 Channel PATI Loop Counter 4 Readback.
   //  _IGDAT4,     //  FMT004-045   RW E0168010 0001 Channel PATI CPM Instr Memory - Data.
   //  _IGINS4,     //  FMT004-047   RW E0178010 0001 Channel PATI CPM Instr Memory - Instr.
   _IGJSRI4,    //  FMT004-048   RW E0180010 0001 Channel PATI JSRI Address Value.
   _IGRPT4,     //  FMT004-049   R  E0188010 0001 Channel PATI CPM Repeat Counter Readback.
   _IGSTART4,   //  FMT004-050   RW E0190010 0001 Channel PATI IGEN Address.
   _IGSTKP4,    //  FMT004-051   RW E0198010 0001 Channel PATI Return Address Stack Pointer.
   _IGSTK4,     //  FMT004-052   RW E01A0010 0001 Channel PATI Return Address Stack Memory.
   //  _IGTSMD4,    //  FMT004-053   RW E01A8010 0001 Channel PATI Test Status and Mode.
   _LGPTR4,     //  FMT004-054   RW E01B0010 0001 Channel PATI Log Pointer Register.
   _PMDG4,      //  FMT004-060   RW E01E0010 0001 Channel PATI Log Mode Register.
   _PSTREV4,    //  FMT004-190   RW E05F0010 0001 PATGEN Part Number.
//ma            _PSTT4,      //  FMT004-026   RW E00D0010 0001 Channel FIFO Status (DPM Instr Generator).
   //  _SQCN4,      //  FMT004-039   RW E0138010 0001 Channel PATI DPM Sequence Count
   _SQDAT4,     //  FMT004-093   RW E02E8010 0001 Channel DPM Sequence Table Data
   //  _SQSA4,      //  FMT004-037   RW E0128010 0001 Channel PATI DPM Pattern Start Address 
   //  _SQSO4,      //  FMT004-038   RW E0130010 0001 Channel PATI DPM Pattern Stop Address.
   _SQST4,      //  FMT004-036   RW E0120010 0001 Channel PATI DPM Sequence Start Location.
   _TSDLY4,     //  FMT004-025   RW E00C8010 0001 Channel PATI Startup/Shutdown Delay
   //  _TSPER4,     //  FMT004-040   RW E0140010 0001 Channel PATI Period Value.
   _TSPLTSA4,   //  FMT004-035   RW E0118010 0001 Channel PATI Period Memory Pointer.
   _TSSEQM4,    //  FMT004-041   RW E0148010 0001 Channel PATI Seq Match Fails Pattern.
   // _TSSMODE4,   //  FMT004-024   RW E00C0010 0001 Channel PATI Sequencer Mode
   _VREGD4,     //  FMT004-092   RW E02E0010 0001 D Data Value.
   _VREGX4,     //  FMT004-068   RW E0220010 0001 X Addend Value. 
   _VREGY4,     //  FMT004-069   RW E0228010 0001 Y Addend Value. 
   _VREGZ4,     //  FMT004-070   RW E0230010 0001 Z Addend Value. 
   LAST_REG
};


// Array of Format002 registers to test
static reg_names Format002RegArray[] = 
{
   DCLTMP,         // FMT002-001   RW E0008008      DCL Temperature Data Register
   // PELVDIAGC,      // FMT002-004   RW E0020008      Levels DAC Diag Config Register
   // PELVDIAGD,      // FMT002-005   RW E0028008      Levels DAC Diag Data Register.A read from pelvdiagc must be done first.

   //ALLPIN write not working on all channels for following registers
   _PELVCONF,      // FMT002-002   RW E0010008      Levels DAC Config Register 
   _PELVOFF,       // FMT002-003   RW E0018008      Levels DAC Offset Register
            
   LAST_REG
};


static boolean TestPecFxRegs(int32 boardnum, reg_names *write_regs, int32 write_fmt, reg_names *read_regs = NULL, int32 read_fmt = 16)
{
   boolean testStatus = TRUE;  //Assume PASS
   int j, index;
   int AddShift = 15;
   int AddMask	= 0x000001ff;
   int32 reg_value        = 0x0;
   int32 reg_write        = 0x0;
   int32 reg_expected     = 0x0;
   int32 reg_return_mod	  = 0x0;
   int32 reg_return       = 0x0;
   int32 errval, *errptr = &errval;
   int32 pinnum;
   int32 firstPin = boardnum * 16;
   int32 lastPin = firstPin + 16;
   int32 write_incr(0), read_incr(0);
   int32 first_WR_Pin(0), last_WR_Pin(0);
   char dlogStr[128];
   DiagCriteriaInt log;

   switch (write_fmt)
   {
      case 0:
      //if writing FMT000 only write to first PEC
      write_incr = 16;
      first_WR_Pin = 0;
      last_WR_Pin = 16;
      break;
      case 1:
      case 2:
      case 4:
      case 16:
      write_incr = write_fmt;
      first_WR_Pin = firstPin;
      last_WR_Pin = lastPin;
      break;
   }

   for (j = 0; write_regs[j] != LAST_REG; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);
      //Index into DiagInfo and find register that matches the
      //one pointed to by <ArrayName>[j]
      for (index = 0; index < DiagInfoSize; index++)
         if (DiagInfo[index].index == write_regs[j])
            break;
      //At this point the var 'index' causes the DiagInfo array
      //to point the the register we want and 'index' is static
      //for the rest of the loop.

      // Check for valid register name
      if (index >= DiagInfoSize)
      {
// __DLOG_HERE__
         printf("*** Pec Register Test found incorrect register index of %d\n", index);
         testStatus = FALSE;
         continue;               
      }

      // Get the register address, appropriate channel number, and write data = address
      reg_names reg_name = (reg_names)(DiagInfo[index].index);

      // Get base address and shift to LSB's
      reg_value = (DiagInfo[index].base >> AddShift) & AddMask; 
      reg_write = (reg_value & DiagInfo[index].write_mask) | DiagInfo[index].wr_protect_bits; 

      for (pinnum = first_WR_Pin; pinnum < last_WR_Pin; pinnum += write_incr)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

        // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
        // {
            if (write_fmt == 0)
            {
            	sprintf(tb_DlogStr,"Pec FMT000 reg");
            	log.dlog_printf(tb_DlogStr);
            }
            else
            {
               	sprintf(tb_DlogStr,"Pec for channel %d", pinnum);
               	log.dlog_printf(tb_DlogStr);
            }
          	sprintf(tb_DlogStr,"        Writing %s to a value of 0x%.8X\n", DiagInfo[index].symbol, reg_write);
          	log.dlog_printf(tb_DlogStr);

         }
         sprintf(tb_DlogStr,"TmbdFx for channel %d", firstPin);
         log.dlog_printf(tb_DlogStr);
         tr_write_int(reg_name, ~pinnum, reg_write, 0);
      //}
   }  //write loop

   read_incr = read_fmt;

   // Read data = address from all XXXregisters
   for (j = 0; read_regs[j] != LAST_REG; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      for (index=0; index < DiagInfoSize;index++)
         if (DiagInfo[index].index == read_regs[j])
            break;
      // Check for valid register name  
      if (index >= DiagInfoSize)
      {
// __DLOG_HERE__
         printf("*** Pec Register Test found incorrect register index of %d\n", index);
         testStatus = FALSE;
         continue;                
      }

      // Get the register address, appropriate channel and read the register
      reg_names reg_name = (reg_names)(DiagInfo[index].index);

      if (read_regs != write_regs)
      {
         int32 read_index = 0;
         //This is a special section for when the write and read regs don't match names
         //i.e. when writing to FMT000 and reading from FMT016.  For this case we need to
         //get the expected reg_value from the write_regs array.
         for (read_index=0; read_index < DiagInfoSize;read_index++)
            if (DiagInfo[read_index].index == write_regs[j])
               break;
         reg_value = (DiagInfo[read_index].base >> AddShift) & AddMask;	
      }
      else
         reg_value = (DiagInfo[index].base >> AddShift) & AddMask;	
      reg_expected = reg_value & DiagInfo[index].read_mask & (DiagInfo[index].write_mask);		 

      for (pinnum = firstPin; pinnum < lastPin; pinnum += read_incr)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

         reg_return = tr_read_int(TPA_0, reg_name, ~pinnum, errptr);
         reg_return_mod = reg_return & (DiagInfo[index].write_mask) & (DiagInfo[index].read_mask);

         snprintf(dlogStr, sizeof(dlogStr), "Pec Register Test %s", GetnameFromRegname(reg_name)); 
         if (!DLog.Equal(pinnum, reg_return_mod, reg_expected, dlogStr))
         {
            testStatus = FALSE;
            DLog.HaltOnError("Pec RegisterTest - Halt On Error!");
         }
         else
            DLog.HaltOnTest("Pec RegisterTest - Halt On Test!");
      }  //pin loop
   }  //read loop

   return(testStatus);
}


static boolean PecFx_RegisterTest(int32 boardnum) 
{
   int32 firstPin = boardnum * 16;
   DiagCriteriaInt log;
//   int32 lastPin = firstPin + 16;
   boolean  testStatus = TRUE; 
#if __NOT_USED__
   char testNameBuff[2048];
   char cardNameBuff[1024];
   char cardNameBuff2[1024];
   char cardNameBuff3[1024];
   char cardNameBuff4[1024];
   char slotNumBuff[1024];
   int32 noMask32 = 0xFFFFFFFF;
//    char        buff[1024];
   int AddShift = 15;
   int AddMask	= 0x000001ff;
   int j;
   int index;
   unsigned short  regRead16;
   unsigned short  regWrite16;
   int tmbd_slot;
   int32 reg_value        = 0x0;
   int32 reg_write        = 0x0;
   int32 reg_expected     = 0x0;
   int32 reg_return_mod	  = 0x0;
   ev_multi_int32 reg_return = 0x0;
   bool pass = true;
   int32 errval, *errptr = &errval;
#endif
   tr_write_int(CBALL, ~0, 0x2, 0);  //Disable all-pin-write

   sprintf(tb_DlogStr,"Pec Pin %4d - %4d RegisterTest ...\n", firstPin, firstPin + 15);
   log.dlog_printf(tb_DlogStr);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Format001RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		
   sprintf(tb_DlogStr,"    Pec Format001 Register Test ...\n");
   log.dlog_printf(tb_DlogStr);
   TestPecFxRegs(boardnum, &Format001RegArray[0], 1, &Format001RegArray[0], 1);
   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Format001RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

   sprintf(tb_DlogStr,"    Pec Write Format000, Read Format016 Register Test ...\n");
   log.dlog_printf(tb_DlogStr);
   TestPecFxRegs(boardnum, &Format000RegInstFmt016Array[0], 0, &Format000RegInstFmt016ReadArray[0], 16);
   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Format001RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

   sprintf(tb_DlogStr,"    Pec Write Format000, Read Format004 Register Test ...\n");
   log.dlog_printf(tb_DlogStr);
   TestPecFxRegs(boardnum, &Format000RegInstFmt004Array[0], 0, &Format000RegInstFmt004ReadArray[0], 4);
   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Format016RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		
   sprintf(tb_DlogStr,"    Pec Format016 Register Test ...\n");
   log.dlog_printf(tb_DlogStr);
   TestPecFxRegs(boardnum, &Format016RegArray[0], 16, &Format016RegArray[0], 16);
   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Format004RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		
   sprintf(tb_DlogStr,"    Pec Format004 Register Test ...\n");
   log.dlog_printf(tb_DlogStr);
   TestPecFxRegs(boardnum, &Format004RegArray[0], 4, &Format004RegArray[0], 4);
   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Format002RegArray REGISTER TEST - Address/Data integrity test (writes address=data into select registers)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		
   sprintf(tb_DlogStr,"    Pec Format002 Register Test ...\n");
   log.dlog_printf(tb_DlogStr);
   TestPecFxRegs(boardnum, &Format002RegArray[0], 2, &Format002RegArray[0], 2);
   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

   return(testStatus);
}  //PecFx_RegisterTest


// ===============================================================================================
// ===============================================================================================


//static boolean SlidingBitTestHugeReg (reg_names regName, const EV_Pgid& pin, int32 mask32) 
static boolean EVc_SlidingBitTestHugeReg (reg_names regName, int32 pin, int32 mask32) 
{
   boolean testStatus = TRUE;
   char dlogStr[128];
   int32 regWrite32;  //, regRead32;
   int32 regWriteMask32;  //, regReadMask32;
   int32 rdval, errval, *errptr = &errval;
   int j;

   // WALKING ONES
   regWrite32 = 0x00000000;
   snprintf(dlogStr, sizeof(dlogStr), "%s Walking 1 Test", GetnameFromRegname(regName));
   for (j = 0; j < 32; j++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      regWrite32 = 1 << j;
      regWriteMask32 = regWrite32; //(regWrite32 & mask32);
      tr_write_int(regName, ~pin, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~pin, errptr) & mask32;
      if (!DLog.Equal(pin, rdval, regWriteMask32, dlogStr))
      {
         testStatus = FALSE;
      }
  }

   // WALKING ZEROS
   regWrite32 = 0xFFFFFFFF;
   snprintf(dlogStr, sizeof(dlogStr), "%s Walking 0 Test", GetnameFromRegname(regName));
   for (j = 0; j < 32; j++)
   {	
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      regWrite32 = 0xFFFFFFFF - (0x80000000 >> j);
      regWriteMask32 = regWrite32; //(regWrite32 & mask32);
      tr_write_int(regName, ~pin, regWriteMask32, 0);
      rdval = tr_read_int(TPA_0, regName, ~pin, errptr) & mask32;
      if (!DLog.Equal(pin, rdval, regWriteMask32, dlogStr))
      {
         testStatus = FALSE;
      }
   }

   tr_write_int(regName, ~pin, 0x00000000, 0); //reset register to all zeros
   return(testStatus);
}  //SlidingBitTestHugeReg


//-------------------------PecFx_DataBusTest: Huge Address To Bus Interface Debug Loop-----------------------------------------------------


//-----------------------------------Main Test----------------------------------------------------------
static boolean PecFx_DataBusTest(int32 boardnum) 
{ 
   boolean testStatus = TRUE;
   int32 noMask32     = 0xFFFFFFFF;
//   int32 reg_value    = 0x0;
   int32 reg_write    = 0x0;
   int32 reg_expected = 0x0;
   int32 firstPin = boardnum * 16;
   int32 lastPin = firstPin + 16;
   int32 rdval, errval, *errptr = &errval;
//   unsigned short  tmbdTestReg = 0x00A;
//   unsigned short  noMask16 = 0xFFFF;
   int UpperHDPins = 512;
   DiagCriteriaInt log;

   sprintf(tb_DlogStr,"Pec Pin %3d DataBusTest ...\n", firstPin);
   log.dlog_printf(tb_DlogStr);
   ////////////////////////////////////////////////////////////////////////////////
   ////////////////////////////////////////////////////////////////////////////////
   // PECVX Backplane Huge Address Bus Interface Test // WALKING Ones, WALKING Zeroes - tests for data bus integrity, writes to TESTREG on BI FPGA

   sprintf(tb_DlogStr,"    Pec Backplane DataBusTest ...\n");
   log.dlog_printf(tb_DlogStr);
   if (!EVc_SlidingBitTestHugeReg(TESTREG, firstPin%UpperHDPins, noMask32))
     {
      LpChan = firstPin;
      testStatus = FALSE;
      sprintf(tb_DlogStr, "PECVX Backplane Huge Address Bus Interface Test Board #%d - Halt On Error!",boardnum);
//      strcat(tb_DlogStr, BPTEST4a);
      DLog.HaltOnError(tb_DlogStr);  //, LoopDefs4a, sizeof(LoopDefs4a)/sizeof(LoopDefs4a[0])); 
      tb_DlogStr[0]='\0';
     }
   else
      {
      LpChan = firstPin;
      sprintf(tb_DlogStr, "PECVX Backplane Huge Address Bus Interface Test Board #%d - Halt On Test!",boardnum);
//      strcat(tb_DlogStr, BPTEST4a);
      DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs4a, sizeof(LoopDefs4a)/sizeof(LoopDefs4a[0]));      
      tb_DlogStr[0]='\0';
      }
      



   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

   ////////////////////////////////////////////////////////////////////////////////
   // RegCap Bus Interface Test // WALKING Ones, WALKING Zeroes - tests for data bus integrity, writes to REGTEST on RegCap FPGA

   sprintf(tb_DlogStr,"    Pec RegCap DataBusTest ...\n");
   log.dlog_printf(tb_DlogStr);
   if (!EVc_SlidingBitTestHugeReg(REGTEST, firstPin%UpperHDPins, noMask32))
   {
      LpChan = firstPin;
      testStatus = FALSE;
      sprintf(tb_DlogStr, "Pec RegCap DataBusTest Interface Test Board #%d - Halt On Error!",boardnum);
//      strcat(tb_DlogStr, BPTEST4b);
      DLog.HaltOnError(tb_DlogStr);  //, LoopDefs4b, sizeof(LoopDefs4b)/sizeof(LoopDefs4b[0])); 
      tb_DlogStr[0]='\0';
   }
   else
      {
      LpChan = firstPin;
      sprintf(tb_DlogStr, "Pec RegCap DataBusTest Interface Test Board #%d - Halt On Test!",boardnum);
//      strcat(tb_DlogStr, BPTEST4b);
      DLog.HaltOnTest(tb_DlogStr);  //LoopDefs4b, sizeof(LoopDefs4b)/sizeof(LoopDefs4b[0]));      
      tb_DlogStr[0]='\0';
      }

   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

   ////////////////////////////////////////////////////////////////////////////////
   // DCL Bus Interface Test // WALKING Ones, WALKING Zeroes - tests for data bus integrity, writes to ?? on DCL
   ////////////////////////////////////////////////////////////////////////////////
   //+--------------------------------------------------------------+--+--+--+--+--+-----+--+--+--+--+
   //|//////////////////////////////////////////////////////////////|w |LL|w |TM|w | SC  |w |LD|w |LC|
   //+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
   // 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

   sprintf(tb_DlogStr,"    Pec PEIC DataBusTest ...\n");
   log.dlog_printf(tb_DlogStr);
   int32 channel = 0;
   int32 dclcr_busy = 0x80000000;
   int time_out = 3;
   reg_expected = 0x00000004;
   int reg_mask = 0x00000004;
   reg_write = 0x0000076F;
  for (channel = firstPin; channel < lastPin; channel += 2)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      if (ev_ts->GetBdStatus(EVb_PECFXHV, ~0, channel/PINS_PER_PE) == INSTALLED)
         {
	    reg_expected = 0x00000004;
   	    reg_mask     = 0x00000004;
         }
      else 
         {   
            reg_expected = 0x00000225;
   	    reg_mask     = 0x00000225;
	 }
      time_out = 3;
      LpChan = channel;
      
      tr_write_int(DCLCR, ~channel, reg_write, 0);
      rdval = tr_read_int(TPA_0, DCLCR, ~channel, errptr) & reg_mask;
      while ((rdval & dclcr_busy)&&(time_out>0))         //Wait for the busy bit to go away
         {
            rdval = tr_read_int(TPA_0, DCLCR, ~channel, errptr) & reg_mask;
            time_out--;
         }
      if (!DLog.Equal(channel, rdval, reg_expected, "PEIC/DCL Databus Test - Read DCLCR"))
      {
         testStatus = FALSE;
      sprintf(tb_DlogStr, "Pec PEIC/DCL DataBusTest Channel %d - Halt On Error!",channel);
//      strcat(tb_DlogStr, BPTEST4c);
      DLog.HaltOnError(tb_DlogStr);  //, LoopDefs4c, sizeof(LoopDefs4c)/sizeof(LoopDefs4c[0])); 
      tb_DlogStr[0]='\0';
      }
      else
        {
        sprintf(tb_DlogStr, "Pec PEIC/DCL DataBusTest Channel %d - Halt On Test!",channel);
//        strcat(tb_DlogStr, BPTEST4c);
        DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs4c, sizeof(LoopDefs4c)/sizeof(LoopDefs4c[0])); 
        tb_DlogStr[0]='\0';
	}
     tr_write_int(DCLCR, ~channel, 0x54A, 0);
  }

   if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);



#if 0 
   ////////////////////////////////////////////////////////////////////////////////
   // CalDac Bus Interface Test // Alternating ONES and ZEROS - tests the serial interface, writes to PELVDIAGC on CalDac
		
   //+--------------+-----------------+--------------------------------------------+-----------------+
   //|     CMD   |       ADD       |                 WRITE_DATA                    |/////////////////|
   //+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
   // 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
   //    0x3     +    0xA          |               0xAAAA


   sprintf(tb_DlogStr,"    Pec CalDac DataBusTest ...\n");
   log.dlog_printf(tb_DlogStr);
   for (channel = firstPin; channel < lastPin; channel += 2)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      LpChan = channel;
      tr_write_int(PELVDIAGC, ~channel, 0x32AAAA80, 0);  // writing data of 0xAAAA, cm 0x3, ADD 0xA 
      tr_write_int(PELVDIAGC, ~channel, 0x42800000, 0);  //read command
      reg_expected = 0xAAAA80;
      rdval = tr_read_int(TPA_0, PELVDIAGD, ~channel, errptr);
      if (!DLog.Equal(channel, rdval, reg_expected, "Pec CalDac DatabusTest - Read PELVDIAGD"))
        {
         testStatus = FALSE;
         sprintf(tb_DlogStr, "PECVX CalDac Databus Test Channel %d - Halt On Error!",channel);
//         strcat(tb_DlogStr, BPTEST4d);
         DLog.HaltOnError(tb_DlogStr);  //, LoopDefs4d, sizeof(LoopDefs4d)/sizeof(LoopDefs4d[0])); 
         tb_DlogStr[0]='\0';
        }
      else
         {
         sprintf(tb_DlogStr, "PECVX CalDac Databus Test Channel %d - Halt On Test!",channel);
//         strcat(tb_DlogStr, BPTEST4d);
         DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs4d, sizeof(LoopDefs4d)/sizeof(LoopDefs4d[0])); 
         tb_DlogStr[0]='\0';
	 }
  }
#endif

   ////////////////////////////////////////////////////////////////////////////////
   // PPMU Bus Interface Test // WALKING Ones, WALKING Zeroes - tests for data bus integrity, writes to PPMUCR on PPMU

   //Data fields:
   //+-----------------------------------------+--+--+--+--+--+--+--+--------+--+--+--+--+--+--+--+--+
   //|/////////////////////////////////////////|w |IN|w |F |w |M |w |  RNG   |w |CL|w |ZF|w |ZM|w |D |
   //+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
   // 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
#if 0
   //NOTE: There doesn't seem to be any read done on this register in the current checker 2006/01/24 -mpb-
        // This is only for debug and no readback is expected -rhall

   sprintf(tb_DlogStr,"    Pec DEBUG PPMU DataBusTest ...\n");
   log.dlog_printf(tb_DlogStr);
   for (channel = firstPin; channel < lastPin; channel += 2)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      LpChan = channel;

      mask32 = 0x00015755;
      regWrite32 = 0x0003BAEE;
      regWriteMask32 = regWrite32 & mask32;
      tr_write_int(PPMUCR, ~channel, regWrite32);  // writing alternating ones and zeros
      tester->DLog(AUTONUM, testNameBuff, slotNumBuff, pec_slot, channel);
   }
#endif

   ////////////////////////////////////////////////////////////////////////////////
   // PatgenCT Bus Interface Test // WALKING Ones, WALKING Zeroes - tests for data bus integrity, writes to ?? on PatgenCT

   sprintf(tb_DlogStr,"    Pec Control PATGEN DataBusTest ...\n");
   log.dlog_printf(tb_DlogStr);
   if (!EVc_SlidingBitTestHugeReg(_DPCAST16, firstPin, noMask32))
   {
      LpChan = firstPin;
      testStatus = FALSE;
      sprintf(tb_DlogStr, "PECVX PatgenCT Databus Test Board #%d - Halt On Error!",boardnum);
//      strcat(tb_DlogStr, BPTEST4f);
      DLog.HaltOnError(tb_DlogStr);  //, LoopDefs4f, sizeof(LoopDefs4f)/sizeof(LoopDefs4f[0])); 
      tb_DlogStr[0]='\0';
   }
   else
      {
      LpChan = firstPin;
      DLog.HaltOnTest("Pec PatgenCT DatabusTest - Halt On Test!");  //,LoopDefs4f, sizeof(LoopDefs4f)/sizeof(LoopDefs4f[0]));
      sprintf(tb_DlogStr, "PECVX PatgenCT Databus Test Board #%d - Halt On Test!",boardnum);
//      strcat(tb_DlogStr, BPTEST4f);
      DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs4f, sizeof(LoopDefs4f)/sizeof(LoopDefs4f[0])); 
      tb_DlogStr[0]='\0';
      }

   ////////////////////////////////////////////////////////////////////////////////
   // PatgenCh Bus Interface Test // WALKING Ones, WALKING Zeroes - tests for data bus integrity, writes to _DPCAST4 on PatgenCh

   sprintf(tb_DlogStr,"    Pec Channel PATGEN DataBusTest ...\n");
   log.dlog_printf(tb_DlogStr);
   for (channel = firstPin; channel < lastPin; channel += 4)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      LpChan = channel;

      if (!EVc_SlidingBitTestHugeReg(_DPCAST4, channel, noMask32))
      {
      testStatus = FALSE;
      sprintf(tb_DlogStr, "PECVX Channel PATGEN DataBus Test Channel %d - Halt On Error!",channel);
//      strcat(tb_DlogStr, BPTEST4g);
      DLog.HaltOnError(tb_DlogStr);  //, LoopDefs4g, sizeof(LoopDefs4g)/sizeof(LoopDefs4g[0])); 
      tb_DlogStr[0]='\0';
      }
   else
      {
      sprintf(tb_DlogStr, "PECVX Channel PATGEN DataBus Test Channel %d - Halt On Test!",channel);
//      strcat(tb_DlogStr, BPTEST4g);
      DLog.HaltOnTest(tb_DlogStr);  //, LoopDefs4g, sizeof(LoopDefs4g)/sizeof(LoopDefs4g[0])); 
      tb_DlogStr[0]='\0';
      }
    }
   return(testStatus);

}  // PecFx_DataBusTest


// ===============================================================================================
// ===============================================================================================


static boolean PecFx_PatGenPllTest(int32 boardnum) 
{ 
    boolean testStatus = TRUE;
    int32 firstPin = boardnum * 16;
    int32 lastPin = firstPin + 16;
    int32 vco_val;
//   int32 errval, *errptr = &errval;
//   int32 PLL_LockBits = 0x500;
    int32 channel = 0;
    DiagCriteriaInt log;

    sprintf(tb_DlogStr,"Pec Pin %3d PLL Test ...\n", firstPin);
    log.dlog_printf(tb_DlogStr);

#if __OLDE_CHECK__
    //Check CT PATGEN
    tr_write_int(_VXAMSU16, ~firstPin, 0xC001000A, 0);
    readval = tr_read_int(TPA_0, _VXAMSU16, ~firstPin, errptr) & PLL_LockBits;
#endif

    DLog.SetParameters(0xA, 0x2, 0xE);
    vco_val = tr_sp->hwp_to_hw ? CalVCO(VCO_CT, firstPin) : 0xA;

    for (channel = firstPin; channel < lastPin; channel++)
    { log.pass(channel); }

    if (!DLog.Between(firstPin, vco_val, "CT PATGEN PLL"))
    {
	testStatus = FALSE;
	DLog.HaltOnError("CT PATGEN PLL Test - Halt On Error!");
    }
    else
	DLog.HaltOnTest("CT PATGEN PLL Test - Halt On Test!");

    for (channel = firstPin; channel < lastPin; channel += 4)
    {
	if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

#if __OLDE_CHECK__
	tr_write_int(VXAMSU, ~channel, 0xC001000A, 0); // sub reg 64
	readval = tr_read_int(TPA_0, VXAMSU, ~channel, errptr) & PLL_LockBits;
#endif

	vco_val = tr_sp->hwp_to_hw ? CalVCO(VCO_Pin, channel) : 0xA;

	if (!DLog.Between(channel, vco_val, "Channel PATGEN PLL"))
	{
	    testStatus = FALSE;
	    DLog.HaltOnError("Channel PATGEN PLL Test - Halt On Error!");
	}
	else
	{
	    DLog.HaltOnTest("Channel PATGEN PLL Test - Halt On Test!");
	}
    }

    return(testStatus);
}  //PecFx_PatGenPLL_Test


//This function first sees if the 'brdnum' is installed and next
//sees if there are any pins on the board that are selected to tested.
static boolean testThisBoard(int32 brdnum, EV_Pgid TestPins)
{
   EV_Pgid pin, test_pins;
   int32 pinTC = 0, pin_index;
   int32 st_pin = brdnum * 16;
   int32 sp_pin = st_pin + 16;
   evC_board_types_t brdtype = ev_ts->UserConfig.FX_BoardChan_Map[st_pin];

   dcv_PinFilter PinFilter;

   //Is board installed?
//    if (!((boolean)(ev_ts->GetBdStatus(brdtype, ~0, brdnum) == INSTALLED)))
//       return(FALSE);

   switch(brdtype)
   {
      case EVb_PECFX:
      test_pins = PinFilter.GetFxPins(TestPins);// all PECFX pins
      break;
      case EVb_PECFXHV:
      test_pins = PinFilter.GetHvPins(TestPins);// all HV pins
      break;
      case EVb_PECHS:
      test_pins = PinFilter.GetHsPins(TestPins);// all HS pins
      break;
      case EVb_PECFX2:
      test_pins = PinFilter.GetHdPins(TestPins);// all HD pins
      break;
      default: return(FALSE);
   }

   if (test_pins.NumPins() > 0)
   {
      for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

         pin = test_pins.GetPgid(pin_index);
         pinTC = pin.GetTCNum();

         //Is tester channel in the range of this board?
         if ((pinTC >= st_pin) && (pinTC < sp_pin)) return(TRUE);

         if (brdtype == EVb_PECFX2)
            //Check upper 16 pins on HD cards
            if ((pinTC >= (st_pin+512)) && (pinTC < (sp_pin+512))) return(TRUE);
      }
   }

   return(FALSE);
}  //testThisBoard


#if _NO_LONGER_USED_
//Melded this function into testThisBoard
static boolean isBoardInstalled(int32 pecnum)
{
   boolean retval = FALSE;
   int32 firstPin = pecnum * 16;

   return((boolean)(ev_ts->GetBdStatus(ev_ts->UserConfig.FX_BoardChan_Map[firstPin], ~0, pecnum) == INSTALLED));
}
#endif

void PecFx::setupTask(evc_Pgid testPins, int testSel, boolean debugEnable)
{
    Test_pins = testPins;
    Enable_debug = debugEnable;
    PecFx_Id_Test = PecFx_EEPROM_Test = PecFx_PEIC_Temp_Test = PecFx_PATGEN_Temp_Test = PecFx_DataBus_Test = PecFx_Register_Test = PecFx_PatGenPLL_Test = false;

    switch(testSel)
    {
    case 0:
	PecFx_Id_Test = true;
	break;
    case 1:
	 PecFx_EEPROM_Test = true;
	break;
    case 2:
	 PecFx_PEIC_Temp_Test = true;
	break;
    case 3:
	 PecFx_PATGEN_Temp_Test = true;
	break;
    case 4:
	 PecFx_DataBus_Test = true;
	break;
    case 5:
	 PecFx_Register_Test = true;
	break;
    case 6:
	 PecFx_PatGenPLL_Test = true;
	break;
    }
}

// ===============================================================================================
// ===============================================================================================


tm_rslt PecFx::Execute( void )
{
   boolean checkerStatus = TRUE;  //Assume PASS
   DiagCriteriaInt log;
   int32 pecnum = 0;
   DLog.SetFormat(HexFormat);
   DLog.SetFormat(FloatFormat);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Check for test enable 
   /////////////////////////////////////////////////////////////////////////////////////////////

   if (PecFx_Id_Test)
   {
      DLog.SetTestTitle("digital_ck:Pec ID Test");
      DLog.setTestIDIncrement(0);
      for (pecnum = 0; pecnum < 32; pecnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         //Any pins to be tested on this board?
         if (testThisBoard(pecnum, Test_pins))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
//            else
//               printf(".");
            sprintf(tb_DlogStr,"Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
            log.dlog_printf(tb_DlogStr);

            if (!PecFx_IdTest(pecnum))
               checkerStatus = FALSE;
         }
      }
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
//      printf("\n");
      DLog.setTestIDIncrement(1);
   }

   if (PecFx_EEPROM_Test)
   {
      DLog.SetTestTitle("digital_ck:Pec EEPPROM Test");
      DLog.setTestIDIncrement(0);
      for (pecnum = 0; pecnum < 32; pecnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         //Any pins to be tested on this board?
         if (testThisBoard(pecnum, Test_pins))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
//            else
//               printf(".");
            sprintf(tb_DlogStr,"Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
            log.dlog_printf(tb_DlogStr);
            if (!PecFX_EepromTest(pecnum))
               checkerStatus = FALSE;
         }
      }
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
//      printf("\n");
      DLog.setTestIDIncrement(1);
   }

   if (PecFx_PEIC_Temp_Test)
   {
      DLog.SetTestTitle("digital_ck:Pec PEIC Temp Test", CheckerDLog::dlogFltType);
      DLog.setTestIDIncrement(0);
      for (pecnum = 0; pecnum < 64; pecnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         //Any pins to be tested on this board?
         if (testThisBoard(pecnum, Test_pins))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
//            else
//               printf(".");
            sprintf(tb_DlogStr,"Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
            log.dlog_printf(tb_DlogStr);
            if (!PecFx_PEIC_TempTest(pecnum))
               checkerStatus = FALSE;
         }
      }
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
//      printf("\n");
      DLog.setTestIDIncrement(1);
   }

   if (PecFx_PATGEN_Temp_Test)
   {
      DLog.SetTestTitle("digital_ck:Pec PATGEN Temp Test", CheckerDLog::dlogFltType);
      DLog.setTestIDIncrement(0);
      for (pecnum = 0; pecnum < 64; pecnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         //Any pins to be tested on this board?
         if (testThisBoard(pecnum, Test_pins))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
//            else
//               printf(".");
            sprintf(tb_DlogStr,"Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
            log.dlog_printf(tb_DlogStr);
            if (!PecFx_PATGEN_TempTest(pecnum))
               checkerStatus = FALSE;
         }
      }
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
//      printf("\n");
      DLog.setTestIDIncrement(1);
   }

   if (PecFx_Register_Test)
   {
      DLog.SetTestTitle("digital_ck:Pec Register Test");
      DLog.setTestIDIncrement(0);
      for (pecnum = 0; pecnum < 64; pecnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         //Any pins to be tested on this board?
         if (testThisBoard(pecnum, Test_pins))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
//            else
//               printf(".");
            sprintf(tb_DlogStr,"Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
            log.dlog_printf(tb_DlogStr);
            if (!PecFx_RegisterTest(pecnum))
               checkerStatus = FALSE;
         }
      }
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
//      printf("\n");
      DLog.setTestIDIncrement(1);
   }

   if (PecFx_DataBus_Test)
   {
      DLog.SetTestTitle("digital_ck:Pec DataBus Test");
      DLog.setTestIDIncrement(0);
      for (pecnum = 0; pecnum < 64; pecnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         //Any pins to be tested on this board?
         if (testThisBoard(pecnum, Test_pins))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
//            else
//               printf(".");
            sprintf(tb_DlogStr,"Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
            log.dlog_printf(tb_DlogStr);
            if (!PecFx_DataBusTest(pecnum))
               checkerStatus = FALSE;
         }
      }
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
//      printf("\n");
      DLog.setTestIDIncrement(1);
   }

   if (PecFx_PatGenPLL_Test)
   {
      DLog.SetTestTitle("digital_ck:Pec PATGEN PLL Test");
      DLog.setTestIDIncrement(0);
      for (pecnum = 0; pecnum < 64; pecnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         //Any pins to be tested on this board?
         if (testThisBoard(pecnum, Test_pins))
         {
//            if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//               printf("Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
//            else
//               printf(".");
            sprintf(tb_DlogStr,"Testing Pec for channels %d -> %d\n", pecnum * 16, (pecnum * 16) + 15);
            log.dlog_printf(tb_DlogStr);
            if (!PecFx_PatGenPllTest(pecnum))
               checkerStatus = FALSE;
         }
      }
//      DLog.DisplayFailPins();
//      DLog.DisplayTestSummary();
//      printf("\n");
      DLog.setTestIDIncrement(1);
   }
   return((tm_rslt)checkerStatus);
} // PecFx::Execute */

//------------------------------------------------------------------------------
void PecFx::MakeReady( EVt_MethodStages  )
{
} // PecFx::MakeReady */

//------------------------------------------------------------------------------
void PecFx::StartUp( void )
{
} // PecFx::StartUp */

//------------------------------------------------------------------------------
boolean PecFx::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // PecFx::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue PecFx::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // PecFx::RTParamCheck */

//------------------------------------------------------------------------------
void PecFx::Reset( void )
{
} // PecFx::Reset */

//------------------------------------------------------------------------------
void PecFx::Release( void )
{
} // PecFx::Release */

//------------------------------------------------------------------------------
void PecFx::Help( void )
{
} // PecFx::Help */

//------------------------------------------------------------------------------
void PecFx::ProgramLoad( void )
{
} // PecFx::ProgramLoad */

//------------------------------------------------------------------------------
void PecFx::ProgramUnLoad( void )
{
} // PecFx::ProgramUnLoad */

//------------------------------------------------------------------------------
void PecFx::ProcessStart( void )
{
} // PecFx::ProcessStart */

//------------------------------------------------------------------------------
void PecFx::ProcessEnd( void )
{
} // PecFx::ProcessEnd */

//------------------------------------------------------------------------------
void PecFx::ResetRecover( void )
{
} // PecFx::ResetRecover */

//------------------------------------------------------------------------------
const char* PecFx::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // PecFx::CompileDate */

