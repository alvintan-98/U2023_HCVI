#include "StdAfx.h"
//#include "GPib32.h"
#include "..\InstrumentToGpib\InstrumentToGpib.h"
#include "hp3458a.h"

/* ========================================================================= */
/* = UTILITY ROUTINES ====================================================== */

int hp3458a_open_instr (int);
int hp3458a_close_instr (int);
int hp3458a_read_msg_file (int, char *);
int hp3458a_write_msg_file (int, char *);
int hp3458a_poll (int);
int hp3458a_invalid_real_range (double, double, double, int);
int hp3458a_invalid_integer_range (int, int, int, int);
int hp3458a_invalid_long_range (long, long, long, int);
int hp3458a_device_closed (int);
int hp3458a_set_timeout (int, int);
int hp3458a_read_error_status (int);
void hp3458a_setup_arrays (void);


/* = HP 3458A Multimeter==================================================== */
/* ========================================================================= */
/* = INSTRUMENT TABLE ====================================================== */
/*  address array: contains the GPIB addresses of opened instruments.        */
/*  bd array: contains the board descriptors returned by OpenDev.            */
/*  instr_cnt: contains the number of instruments open of this model type.   */
/* ========================================================================= */
static int  address[hp3458a_MAX_INSTR + 1];
static int  bd[hp3458a_MAX_INSTR + 1];
static int instr_cnt;
/* = INTERNAL DATA ========================================================= */
/*  cmd is a buffer for GPIB I/O strings  */
/*  status_byte array: contains the result of a serial poll  */
/*  err_word array: contains the error status word  */
static char cmd[80];
static int status_byte[8];
static int err_word[15];
int hp3458a_err = 0;
///* = INSTRUMENT-DEPENDENT COMMAND ARRAYS =================================== */
static char *preset[3];
static char *acal[4];
static char *mfunc[14];
static char *on_off[3];
static char *fsource[4];
static char *coupling[2];
static char *pos_neg[2];
static char *extout_event[7];
static char *sample_event[6];
static char *trigger_event[7];
static char *disp[2];
static char *mem[4];
static char *math_op[24];
static char *reg[16];
static char *acv[3];
static char *ssrc_sync[2];
static char *ssrc_mode[2];

/* ========================================================================= */
/*  This function reads a buffer of data from the instrument. The return     */
/*  value is equal to the global error variable.                             */
/* ========================================================================= */

bool hp3458a_read (int gpibAddr, char *buf, int cnt)
{
	BOOL status = TRUE;
    status = InstrumentReadGpib(gpibAddr, buf, cnt);
	return status;
}

/* ========================================================================= */
/*  This function writes a buffer of data to the instrument. The return      */
/*  value is equal to the global error variable.                             */
/* ========================================================================= */
bool hp3458a_write(int gpibAddr, char *buf, int cnt)
{
    BOOL status = TRUE;
	status = InstrumentWriteGpib(gpibAddr, buf, cnt);
    return status;
}
/* ========================================================================= */
/*  This function reset hp3458                        */
/* ========================================================================= */
bool hp3458a_reset(int gpibAddr,int cnt)
{
    BOOL status = TRUE;   
	char buff[128];
	int len = 0;
	sprintf(buff,"RESET");
	len = strlen(buff) ;
	status = InstrumentWriteGpib(gpibAddr, buff, strlen(buff));
    return status;
}
/* ========================================================================= */
/*  This function preset hp3458                        */
/* ========================================================================= */
bool hp3458a_preset(int gpibAddr,int cnt)
{
    BOOL status = TRUE;
	//char devStatus[64];
	char buff[128];
	sprintf(buff,"PRESET");
	status = InstrumentWriteGpib(gpibAddr,buff, strlen(buff));
	sprintf(buff,"END ALWAYS");
	status = InstrumentWriteGpib(gpibAddr,buff, strlen(buff));
	sprintf(buff,"TERM REAR");
	status = status & InstrumentWriteGpib(gpibAddr, buff , strlen(buff));
	sprintf(buff,"AZERO OFF;FIXEDZ ON");
	status = status & InstrumentWriteGpib(gpibAddr, buff, strlen(buff));
	sprintf(buff,"NPLC 1;NDIG 12");
	status = status & InstrumentWriteGpib(gpibAddr, buff, strlen(buff));
	sprintf(buff,"TARM AUTO;TRIG SYN;NRDGS 1,SYN");
	status = status & InstrumentWriteGpib(gpibAddr, buff, cnt);
    return status;
}
//-----------------------------------------------------------------------------
// HP3458a Inventory, 
//-----------------------------------------------------------------------------  
bool hp3458a_inventory(int gpibAddr, char *name)
{
//  Return TRUE is a HP3458 present on the
//  User GPIB bus, else return FALSE.
    int len = strlen(name);
	//char *readString = new char[len];
    char readString[24];
	char buff[128]				;
	BOOL status           = TRUE;
	BOOL sa_list		  = TRUE;
    int  string_pos       = 0;
	int  bytes			  = len;
    // The gpib driver must be loaded.
    sprintf(buff, "ID?");
    status = InstrumentWriteGpib(gpibAddr,buff, strlen(buff));
	status = status & (InstrumentReadGpib(gpibAddr, readString, bytes));
//comp = (!strcmp (gp)) && (!strcmp

 
	if (strcmp(name, readString) != 0)
       sa_list = FALSE;
    
	status = status & sa_list ;
	//delete readString;
    return (status) ;
}
//-----------------------------------------------------------------------------
// HP3458a setup to measure DC, 
//-----------------------------------------------------------------------------  
bool hp3458a_set_to_measure_DC(int gpibAddr)
{
//  Return TRUE is a HP3458 present on the
//  User GPIB bus, else return FALSE.
    char buff[128];
	BOOL status           = TRUE;
	sprintf(buff,"FUNC DCV, AUTO, 0.001");
	status = InstrumentWriteGpib(gpibAddr,buff, strlen(buff));
	return (status) ;
}
//-----------------------------------------------------------------------------
// HP3458a read DMV DC, 
//-----------------------------------------------------------------------------  

bool hp3458a_read_value(int gpibAddr, double *dvmValue)
{
	char readString[GPIB_LENGTH];
	char buff[128]				;
	BOOL status           = TRUE;
	int  bytes			  = 128;
	char rd = 0;
	int  resVal = 1;
    //status = InstrumentResp(gpibAddr, &rd);
	//resVal = 16;//rd&16;
	//if(resVal == 16 && status == true)
	//{
		//sprintf(buff,"TRIG SGL");
		//status = status & InstrumentWriteGpib(gpibAddr,buff, strlen(buff));
		//status = status & (InstrumentReadGpib(gpibAddr, readString, bytes));
		status = status & InstrumentWriteGpib(gpibAddr,"TRIG SGL", strlen("TRIG SGL"));
		status = status & (InstrumentReadGpib(gpibAddr, readString, bytes));
		dvmValue[0] = atof(readString); 
	//}
	return (status) ;
}

////====================================================================================
////====================================================================================
//BOOL MeterMan3458WriteGpib(UINT box, char* command)
//{
////-----------------------------------------------------------------------------
//// Gpib writes with address calcuation, tracing and shadowing.
////-----------------------------------------------------------------------------
//  	BOOL	status = TRUE;
//	char	*portString;
//	UINT	length;
//	PORT	thisPort;
//
//	if (IsHWEmulating())
//		return TRUE;
//
//	if (devicePresent[box] == DEVICE_GPIB)
//	{
//		STISTATUS stiStatus = GpibTalk(gPibAddress[box],command);
//		status = (stiStatus==STISTATUS_OK)?TRUE:FALSE;
//	}
//	else if (devicePresent[box] > DEVICE_GPIB)
//	{
//		thisPort = (PORT)(devicePresent[box]-2);
//		length = strlen(command) + 1;
//		portString = new char[128];
//		sprintf(portString,"%s\n",command);
//		status = Rs232Write(thisPort,portString,length);
//		delete [] portString;
//	}
//
//
//    return status;
//}
//
//BOOL MeterMan3458ReadGpib(UINT box, char* meterString, int maxLength)
//{
////-----------------------------------------------------------------------------
//// Gpib reads with address calcuation, tracing and shadowing.
////-----------------------------------------------------------------------------
//  	BOOL status = TRUE;
//
//	if (IsHWEmulating())
//	{
//		strcpy(meterString,"0");
//		return TRUE;
//	}
//	if (devicePresent[box] == DEVICE_GPIB)
//	{
//		STISTATUS stiStatus = GpibListen(gPibAddress[box],meterString,maxLength);
//		status = (stiStatus!=STISTATUS_ERROR)?TRUE:FALSE;
//	}
//	else if (devicePresent[box] > DEVICE_GPIB)
//	{
//		ULONG	numBytes;
//		PORT	thisPort;
//		thisPort = (PORT) (devicePresent[box]-2);
//		status = Rs232Read(thisPort,meterString,maxLength,&numBytes);
//	}
//    return status;
//}

//BOOL MeterManIsDevice(UINT box)
//{
//    if (box < GPIB_DEVICES)
//        return devicePresent[box];
//    return FALSE;
//}
//
//STISTATUS MeterManWrite (UINT box, const char* command)
//{
////---------------------------------------------------------------------------
//// Backdoor access to the GPIB device.
////---------------------------------------------------------------------------
//  	STISTATUS status = STISTATUS_ERROR;
//    if (box >= GPIB_DEVICES)
//        return status;
//    if (devicePresent[box])
//    {
//        if (MeterManWriteGpib(box,(char *) command))
//      	    status = STISTATUS_OK;
//    }
//    else
//        TraceNoDevice (box);
//    return status;
//}
//
//STISTATUS MeterManRead (UINT box, char* command, int length)
//{
////---------------------------------------------------------------------------
//// Backdoor access to the GPIB device.
////---------------------------------------------------------------------------
//  	STISTATUS status = STISTATUS_ERROR;
//    if (box >= GPIB_DEVICES)
//        return status;
//    if (devicePresent[box])
//    {
//        if (MeterManReadGpib(box, command, length))
//      	    status = STISTATUS_OK;
//    }
//    else
//        TraceNoDevice (box);
//    return status;
//}


///* ========================================================================= */
///*  This function opens the instrument, queries for ID, and initializes the  */
///*  instrument to a known state.                                             */
///* ========================================================================= */
///*
//void hp3458a_init (int addr, int reset, int *model, int *instrID)
////int addr;
////int reset;
////int *model;
////int *instrID;
//{
//    int ID;
//
//    if (hp3458a_invalid_integer_range (addr, 0, 30,  -1) != 0)
//        return;
//    if (hp3458a_invalid_integer_range (reset, 0, 1,  -2) != 0)
//        return;
//    ID = hp3458a_open_instr (addr);
//    if (ID <= 0)
//        return;
//    if (reset == 1)  {
//        if ((ibclr (bd[ID]) & (int)0x8000 != 0) != 0)  {
//            hp3458a_close_instr (ID);
//            hp3458a_err = 224;
//            return;
//        }
//        Fmt (cmd, "%s<RESET");
//        if (hp3458a_write_msg (ID, cmd, NumFmtdBytes ()) != 0)  {
//            hp3458a_close_instr (ID);
//            return;
//        }
//    }
//    Fmt (cmd, "%s<ID?");
//    if (hp3458a_write_msg (ID, cmd, NumFmtdBytes ()) != 0)  {
//        hp3458a_close_instr (ID);
//        return;
//    }
//    if (hp3458a_read_msg (ID, cmd, hp3458a_MAX_CMD) != 0)  {
//        hp3458a_close_instr (ID);
//        return;
//    }
//    if (Scan (cmd, "%s>HP%d[b4]A", model) != 1)  {
//        hp3458a_err = 236;
//        hp3458a_close_instr (ID);
//        return;
//    }
//    // terminate read on LF  
//    if (ibeos (bd[ID], 0x40a) & 0x8000)  {
//        hp3458a_err = 237;
//        return;
//    }
//    *instrID = ID;
//    hp3458a_setup_arrays ();
//}
//*/
///* ========================================================================= */
///*  This function performs the autocalibration.                              */
///* ========================================================================= */
///*
//void hp3458a_autocal (int instrID, int typ, double sec)
//{
//
//    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
//        return;
//    if (hp3458a_invalid_integer_range (typ, 0, 4,  -2) != 0)
//        return;
//    if (typ == 3)  {
//        hp3458a_err =  -2;
//        return;
//    }
//    if (hp3458a_invalid_real_range (sec, -0.0000000021, 2100000000.0,  -3) != 0)
//        return;
//    if (hp3458a_device_closed (instrID) != 0)
//        return;
//    Fmt (cmd, "%s<ACAL %s,%f[p0]", acal[typ], sec);
//    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
//        return;
//    //  check bit 4 of status byte (ready for instructions)  
//    if (hp3458a_poll (instrID) != 0)
//        return;
//    while (status_byte[4] != 1)
//        if (hp3458a_poll (instrID) != 0)
//            return;
//    hp3458a_read_error_status (instrID);
//}
//*/
///* ========================================================================= */
///*  This function performs a self-test.                                      */
///* ========================================================================= */
///*
//void hp3458a_self_test (int instrID)
//{
//
//    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
//        return;
//    if (hp3458a_device_closed (instrID) != 0)
//        return;
//    Fmt (cmd, "%s<TEST");
//    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
//        return;
//    //check bit 4 of status byte (ready for instructions) 
//    if (hp3458a_poll (instrID) != 0)
//        return;
//    while (status_byte[4] != 1)
//        if (hp3458a_poll (instrID) != 0)
//            return;
//    hp3458a_read_error_status (instrID);
//}
//*/
///* ========================================================================= */
///*  This function sets the multimeter to one of three preset states.         */
///* ========================================================================= */
////void hp3458a_set_preset (int instrID, int typ)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (typ, 0, 2,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<PRESET %s", preset[typ]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function puts the 238 into local mode.                              */
/////* ========================================================================= */
////void hp3458a_local (int instrID)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    if ((ibloc (bd[instrID]) & (int)0x8000 != 0) != 0)
////        hp3458a_err = 234;
////}
////
/////* ========================================================================= */
/////*  This function sets the AC bandwidth.                                     */
/////* ========================================================================= */
////void hp3458a_set_acband (int instrID, double low, double high)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<ACBAND %f[p0],%f[p0]", low, high);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the aperture (A/D integration time in seconds).       */
/////* ========================================================================= */
////void hp3458a_set_aper (int instrID, double aper)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_real_range (aper, 0.0000005, 1.0,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<APER %f", aper);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the number of power line cycles used as the A/D       */
/////*  converter's integration time.                                            */
/////* ========================================================================= */
////void hp3458a_set_nplc (int instrID, double plc)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_real_range (plc, 0.0, 1000.0,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<NPLC %f", plc);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the A/D converter's reference frequency.              */
/////* ========================================================================= */
////void hp3458a_set_ref_freq (int instrID, double lfreq)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_real_range (lfreq, 45.0, 65.0,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<LFREQ %f", lfreq);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function enables or disables autorange and autozero.                */
/////* ========================================================================= */
////void hp3458a_set_auto (int instrID, int autorange, int azero)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (autorange, 0, 2,  -2) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (azero, 0, 2,  -3) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<ARANGE %s;AZERO %s", on_off[autorange], on_off[azero]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function enables or disables the beeper.                            */
/////* ========================================================================= */
////void hp3458a_set_beep (int instrID, int bp)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (bp, 0, 2,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<BEEP %s", on_off[bp]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sends or clears a message to the display.                  */
/////* ========================================================================= */
////void hp3458a_set_disp (int instrID, int md, char message[])
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (md, 0, 3,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    if (md < 2)
////        Fmt (cmd, "%s<DISP %s,%s", on_off[md], message);
////    else
////        Fmt (cmd, "%s<DISP %s,%s", disp[md - 2], message);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the type of input signal for frequency/period         */
/////*  measurements.                                                            */
/////* ========================================================================= */
////void hp3458a_set_fsource (int instrID, int md)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (md, 2, 8,  -2) != 0)
////        return;
////    if (md > 3 && md < 7)  {
////        hp3458a_err =  -2;
////        return;
////    }
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    if (md <= 3)
////        Fmt (cmd, "%s<FSOURCE %s", fsource[md - 2]);
////    else
////        Fmt (cmd, "%s<FSOURCE %s", fsource[md - 5]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets up the measurement type, range, and resolution.       */
/////* ========================================================================= */
////void hp3458a_set_func (int instrID, int fn, int rn, double input_max, double res)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (fn, 1, 14,  -2) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (rn, 0, 1,  -3) != 0)
////        return;
////    if (fn >= 11 && rn == 1)  {
////        hp3458a_err = 300;
////        return;
////    }
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    if (rn == 1)
////        Fmt (cmd, "%s<FUNC %s,AUTO,%f", mfunc[fn - 1], res);
////    else
////        Fmt (cmd, "%s<FUNC %s,%f,%f", mfunc[fn - 1], input_max, res);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets up the input protection, ohms compensation, ratio,    */
/////*  fixed input resistance, filter, and rms conversion technique.            */
/////* ========================================================================= */
////void hp3458a_set_input (int instrID, int df, int cp, int rt, int z, int lp, int rm)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (df, 0, 1,  -2) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (cp, 0, 1,  -3) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (rt, 0, 1,  -4) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (z, 0, 1,  -5) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (lp, 0, 1,  -6) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (rm, 1, 3,  -7) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<DEFEAT %s;OCOMP %s;RATIO %s;FIXEDZ %s;LFILTER %s;SETACV %s", on_off[df], on_off[cp], on_off[rt],
////    on_off[z], on_off[lp], acv[rm - 1]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the level trigger voltage input coupling, and slope.  */
/////*  It also sets the sync source and mode.                                   */
/////* ========================================================================= */
////void hp3458a_set_level (int instrID, double level, int cp, int sl, int ss, int sm)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (cp, 1, 2,  -3) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (sl, 0, 1,  -4) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (ss, 0, 1,  -5) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (sm, 0, 1,  -6) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<LEVEL %f[p0],%s;SLOPE %s;SSRC %s,%s", level, coupling[cp - 1], pos_neg[sl], ssrc_sync[ss], ssrc_mode[
////    sm]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the number of digits to be displayed.                 */
/////* ========================================================================= */
////void hp3458a_set_ndig (int instrID, int digits)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (digits, 3, 8,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<NDIG %d[b4]", digits);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the measurement resolution.                           */
/////* ========================================================================= */
////void hp3458a_set_res (int instrID, double res)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<RES %f", res);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function turns the input and trigger buffers on or off.             */
/////* ========================================================================= */
////void hp3458a_set_buffer (int instrID, int ibuf, int tbuf)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (ibuf, 0, 1,  -2) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (tbuf, 0, 1,  -3) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<INBUF %s;TBUFF %s", on_off[ibuf], on_off[tbuf]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function reads the data.                                            */
/////* ========================================================================= */
////void hp3458a_read_data (int instrID, double *result)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    /*  check bit 4 of status byte (ready for instructions)  */
////    if (hp3458a_poll (instrID) != 0)
////        return;
////    while (status_byte[4] != 1)
////        if (hp3458a_poll (instrID) != 0)
////            return;
////    if (hp3458a_read_msg (instrID, cmd, hp3458a_MAX_CMD) != 0)
////        return;
////    if (Scan (cmd, "%s>%f", result) != 1)  {
////        hp3458a_err = 236;
////        return;
////    }
////}
////
/////* ========================================================================= */
/////*  This function sets the delay.                                            */
/////* ========================================================================= */
////void hp3458a_set_delay (int instrID, double tm)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_real_range (tm, 0.0, 6000.0,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<DELAY %f", tm);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the event that will generate a signal on the rear     */
/////*  panel Ext Out connector.                                                 */
/////* ========================================================================= */
////void hp3458a_set_extout (int instrID, int ev, int polarity)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (ev, 0, 6,  -2) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (polarity, 0, 1,  -3) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<EXTOUT %s,%s", extout_event[ev], pos_neg[polarity]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////}
////
/////* ========================================================================= */
/////*  This function enables real-time or post-process math operations.         */
/////* ========================================================================= */
////void hp3458a_set_math (int instrID, int md, int opa, int opb)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (md, 0, 1,  -2) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (opa, 0, 23,  -3) != 0)
////        return;
////    if (opa == 2 || opa == 7 || opa == 15)  {
////        hp3458a_err =  -3;
////        return;
////    }
////    if (hp3458a_invalid_integer_range (opb, 0, 23,  -4) != 0)
////        return;
////    if (opb == 2 || opb == 7 || opb == 15)  {
////        hp3458a_err =  -4;
////        return;
////    }
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    if (md == 1)
////        Fmt (cmd, "%s<MATH %s,%s", math_op[opa], math_op[opb]);
////    else
////        Fmt (cmd, "%s<MMATH %s,%s", math_op[opa], math_op[opb]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function stores a number in the math register.                      */
/////* ========================================================================= */
////void hp3458a_set_reg (int instrID, int rg, double num)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (rg, 1, 15,  -2) != 0)
////        return;
////    if (rg == 12)  {
////        hp3458a_err =  -2;
////        return;
////    }
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<SMATH %s,%f", reg[rg], num);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function reads a number in the math register.                       */
/////* ========================================================================= */
////void hp3458a_read_reg (int instrID, int rg, double *result)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (rg, 1, 15,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<RMATH %s", reg[rg]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    if (hp3458a_read_msg (instrID, cmd, hp3458a_MAX_CMD) != 0)
////        return;
////    if (Scan (cmd, "%s>%f", result) != 1)  {
////        hp3458a_err = 236;
////        return;
////    }
////}
////
/////* ========================================================================= */
/////*  This function reads the memory count.                                    */
/////* ========================================================================= */
////void hp3458a_read_mcount (int instrID, int *count)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    /*  check bit 4 of status byte (ready for instructions)  */
////    if (hp3458a_poll (instrID) != 0)
////        return;
////    while (status_byte[4] != 1)
////        if (hp3458a_poll (instrID) != 0)
////            return;
////    Fmt (cmd, "%s<MCOUNT?");
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    if (hp3458a_read_msg (instrID, cmd, hp3458a_MAX_CMD) != 0)
////        return;
////    if (Scan (cmd, "%s>%d[b4]", count) != 1)  {
////        hp3458a_err = 236;
////        return;
////    }
////}
////
/////* ========================================================================= */
/////*  This function enables or disables reading memory.                        */
/////* ========================================================================= */
////void hp3458a_set_mem (int instrID, int md)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (md, 0, 3,  -2) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<MEM %s", mem[md]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the number of readings taken per trigger and the      */
/////*  sample event.                                                            */
/////* ========================================================================= */
////void hp3458a_set_nrdgs (int instrID, long count, int ev)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_long_range (count, 1L, 16777215L,  -2) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (ev, 1, 8,  -3) != 0)
////        return;
////    if (ev > 2 && ev < 5)  {
////        hp3458a_err =  -3;
////        return;
////    }
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    if (ev <= 2)
////        Fmt (cmd, "%s<NRDGS %d[b4],%s", count, sample_event[ev - 1]);
////    else
////        Fmt (cmd, "%s<NRDGS %d[b4],%s", count, sample_event[ev - 3]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the sweep (interval between samples and total number  */
/////*  of samples taken per trigger event.                                      */
/////* ========================================================================= */
////void hp3458a_set_sweep (int instrID, double interval, long samples)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_long_range (samples, 1L, 16700000L,  -3) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<SWEEP %f,%d[b4]", interval, samples);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function defines the event which arms the trigger.                  */
/////* ========================================================================= */
////void hp3458a_set_tarm (int instrID, int ev, long arms)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (ev, 1, 5,  -2) != 0)
////        return;
////    if (hp3458a_invalid_long_range (arms, 0L, 2100000000L,  -3) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<TARM %s,%d[b4]", trigger_event[ev - 1], arms);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////}
////
/////* ========================================================================= */
/////*  This function reads the temperature.                                     */
/////* ========================================================================= */
////void hp3458a_read_temp (int instrID, double *temp)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    /*  check bit 4 of status byte (ready for instructions)  */
////    if (hp3458a_poll (instrID) != 0)
////        return;
////    while (status_byte[4] != 1)
////        if (hp3458a_poll (instrID) != 0)
////            return;
////    Fmt (cmd, "%s<TEMP?");
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    if (hp3458a_read_msg (instrID, cmd, hp3458a_MAX_CMD) != 0)
////        return;
////    if (Scan (cmd, "%s>%f", temp) != 1)  {
////        hp3458a_err = 236;
////        return;
////    }
////}
////
/////* ========================================================================= */
/////*  This function sets the timer.                                            */
/////* ========================================================================= */
////void hp3458a_set_timer (int instrID, double tm)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    Fmt (cmd, "%s<TIMER %f", tm);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////    hp3458a_read_error_status (instrID);
////}
////
/////* ========================================================================= */
/////*  This function sets the trigger event.                                    */
/////* ========================================================================= */
////void hp3458a_set_trig (int instrID, int ev)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_invalid_integer_range (ev, 1, 8,  -2) != 0)
////        return;
////    if (ev == 6)  {
////        hp3458a_err =  -2;
////        return;
////    }
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    if (ev <= 5)
////        Fmt (cmd, "%s<TRIG %s", trigger_event[ev - 1]);
////    else
////        Fmt (cmd, "%s<TRIG %s", trigger_event[ev - 2]);
////    if (hp3458a_write_msg (instrID, cmd, NumFmtdBytes ()) != 0)
////        return;
////}
////
/////* ========================================================================= */
/////*  This function closes the instrument.                                     */
/////* ========================================================================= */
////void hp3458a_close (int instrID)
////{
////
////    if (hp3458a_invalid_integer_range (instrID, 1, hp3458a_MAX_INSTR,  -1) != 0)
////        return;
////    if (hp3458a_device_closed (instrID) != 0)
////        return;
////    hp3458a_close_instr (instrID);
////}
////
/////* = UTILITY ROUTINES ====================================================== */
/////* ========================================================================= */
/////*  This function locates and initializes an entry in the Instrument Table   */
/////*  and the GPIB device table for the instrument.  If successful, the        */
/////*  instrument ID is returned, else a -1 is returned.  The size of the       */
/////*  Instrument Table can be changed in the include file by altering the      */
/////*  constant hp3458a_MAX_INSTR.                                               */
/////* ========================================================================= */
/////*
////int hp3458a_open_instr (int addr)
////{
////    int i;
////    int instrID;
////
////    instrID = 0;
////    /*  Check to see if the instrument is already in the Instrument Table.  */
////    for (i = 1; i <= hp3458a_MAX_INSTR; i++)
////        if (address[i] == addr)  {
////            instrID = i;
////            i = hp3458a_MAX_INSTR;
////        }
////    /*  If it is not in the instrument table, open an entry for the instrument.  */
////    if (instrID <= 0)
////        for (i = 1; i <= hp3458a_MAX_INSTR; i++)
////            if (!address[i])  {
////                instrID = i;
////                i = hp3458a_MAX_INSTR;
////            }
////    /*  If an entry could not be opened in the Instrument Table, return an error. */
////    if (instrID <= 0)  {
////        hp3458a_err = 220;
////        return  -1;
////    }
////    /*   If the device has not been opened in the GPIB device table (bd[ID] = 0), */
////    /*   then open it.                                                            */
////    if (bd[instrID] <= 0)  {
////        if (instr_cnt <= 0)
////            CloseInstrDevs ("hp3458a");
////        bd[instrID] = OpenDev ("", "hp3458a");
////        if (bd[instrID] <= 0)  {
////            hp3458a_err = 220;
////            return  -1;
////        }
////    }
////    //   Change the primary address of the device   
////    if (ibpad (bd[instrID], addr) & 0x8000)  {
////        hp3458a_err = 233;
////        return  -1;
////    }
////    address[instrID] = addr;
////    instr_cnt++;
////    return instrID;
////}
////*/
/* ========================================================================== */
/*  This function closes the instrument by removing it from the GPIB device   */
/*  table and setting the address and the bd to zero in the Instrument Table. */
/*  The return value is equal to the global error variable.                   */
/* ========================================================================== */
//int hp3458a_close_instr (int instrID)
//{
//
//    if (bd[instrID] != 0)  
//	{ 
//		//gpib->SendDeviceClear(instrID);
//        bd[instrID] = 0;
//        address[instrID] = 0;
//        instr_cnt--;
//    }
//    else
//        hp3458a_err = 221;
//    return hp3458a_err;
//}
//
///* ========================================================================= */
///*  This function reads a buffer of data from the instrument and stores it   */
///*  to the file specified by "filename".  Filename must either be a string,  */
///*  such as "C:\lw\instr\file" or a pointer to such a string.  The return    */
///*  value is equal to the global error variable.                             */
///* ========================================================================= */
//int hp3458a_read_msg_file (int instrID, char *filename)
//{
//
//    if (ibrdfA (bd[instrID], filename) & 0x8000)
//        hp3458a_err = 229;
//    else
//        hp3458a_err = 0;
//    return hp3458a_err;
//}
//
///* ========================================================================= */
///*  This function writes a buffer of data from the file specified by         */
///*  "filename" to the instrument. Filename must either be a string, such as  */
///*  "C:\lw\instr\file" or a pointer to such a string.  The return value is   */
///*  equal to the global error variable.                                      */
///* ========================================================================= */
//int hp3458a_write_msg_file (int instrID, char *filename)
//{
//
//    if (ibwrtf (bd[instrID], filename) & 0x8000)
//        hp3458a_err = 228;
//    else
//        hp3458a_err = 0;
//    return hp3458a_err;
//}
//
///* ========================================================================= */
///*  This function performs a serial poll on the instrument.  The results of  */
///*  the poll are stored in the status_byte array.                            */
///* ========================================================================= */
//int hp3458a_poll (int instrID)
//{
//    int i;
//    int n[8];
//    char response;
//
//    if (ibrsp (bd[instrID], &response) & 0x8000)
//        hp3458a_err = 226;
//    else  
//	{
//        n[0] = 1;
//        for (i = 1; i <= 7; i++)
//            n[i] = n[i - 1] * 2;
//        for (i = 0; i <= 7; i++)
//            if ((response & n[i]) != 0)
//                status_byte[i] = 1;
//            else
//                status_byte[i] = 0;
//        hp3458a_err = 0;
//    }
//    return hp3458a_err;
//}
//
///* ========================================================================= */
///*  This function checks a real number to see if it lies between a minimum   */
///*  and maximum value.                                                       */
///* ========================================================================= */
//int hp3458a_invalid_real_range (double val, double min, double max, int err_code)
//{
//
//    if (val < min || val > max)  {
//        hp3458a_err = err_code;
//        return  -1;
//    }
//    return 0;
//}
//
///* ========================================================================= */
///*  This function checks an integer to see if it lies between a minimum      */
///*  and maximum value.                                                       */
///* ========================================================================= */
//int hp3458a_invalid_integer_range (int val, int min, int max, int err_code)
//{
//
//    if (val < min || val > max)  {
//        hp3458a_err = err_code;
//        return  -1;
//    }
//    return 0;
//}
//
///* ========================================================================= */
///*  This function checks a long integer to see if it lies between a minimum  */
///*  and maximum value.                                                       */
///* ========================================================================= */
//int hp3458a_invalid_long_range (long val, long min, long max, int err_code)
//{
//
//    if (val < min || val > max)  
//	{
//        hp3458a_err = err_code;
//        return  -1;
//    }
//    return 0;
//}
//
///* ========================================================================= */
///*  This function checks to see if the module has been initialized.  If the  */
///*  device has not been opened, a 1 is returned, 0 otherwise.                */
///* ========================================================================= */
//
//int hp3458a_device_closed (int instrID)
//{
//
//    if (bd[instrID] <= 0)  
//	{
//        hp3458a_err = 232;
//        return  -1;
//    }
//    return 0;
//}
//
///* ========================================================================== */
///*  This function changes or disables the timeout of the device.  Refer to    */
///* ========================================================================== */
//
//int hp3458a_set_timeout (int gpibAddr, int tmo_code)
//{
//	int status =
//    if (ibtmo (bd[instrID], tmo_code) & 0x8000)
//        hp3458a_err = 239;
//    else
//        hp3458a_err = 0;
//    return hp3458a_err;
//}
//
///* ========================================================================== */
///*  This function obtains instrument errors. The results are placed in the    */
///*  err_word array.                                                           */
///* ========================================================================== */
//
//int hp3458a_read_error_status (int instrID)
//{
//    int i;
//    int n[15];
//    int status;
//	sprintf(cmd, "ERR?"); 
//    //Fmt (cmd, "%s<ERR?");
//    if (hp3458a_write_msg (instrID, cmd, strlen(cmd)) != 0)
//        return status;
//    if (hp3458a_read_msg (instrID, cmd, hp3458a_MAX_CMD) != 0)
//        return status;
//    if (sscanf (cmd, "%s>%d[b4]", &status) != 1)//sscanf( rd, "%f", &backstatus);
//	{
//        hp3458a_err = 236;
//        return status;
//    }
//    // decode the error register  
//    if (status != 0)  {
//        n[0] = 1;
//        for (i = 1; i <= 14; i++)
//            n[i] = n[i - 1] * 2;
//        for (i = 0; i <= 14; i++)
//            if ((status & n[i]) != 0)
//                err_word[i] = 1;
//            else
//                err_word[i] = 0;
//        hp3458a_err = 300;
//        return  -1;
//    }
//    else
//        hp3458a_err = 0;
//    return 0;
//}
//
///* ========================================================================= */
///*  This function sets up device-dependent arrays.                           */
///* ========================================================================= */
//
//void hp3458a_setup_arrays (void)
//{
//
//    //  calibration  
//    acal[0] = "ALL";
//    acal[1] = "DCV";
//    acal[2] = "AC";
//    acal[3] = "OHMS";
//    // display  
//    disp[0] = "MSG";
//    disp[1] = "CLR";
//    //  preset  
//    preset[0] = "NORM";
//    preset[1] = "FAST";
//    preset[2] = "DIG";
//    //  measurement functions 
//    mfunc[0] = "DCV";
//    mfunc[1] = "ACV";
//    mfunc[2] = "ACDCV";
//    mfunc[3] = "OHM";
//    mfunc[4] = "OHMF";
//    mfunc[5] = "DCI";
//    mfunc[6] = "ACI";
//    mfunc[7] = "ACDCI";
//    mfunc[8] = "FREQ";
//    mfunc[9] = "PER";
//    mfunc[10] = "DSAC";
//    mfunc[11] = "DSDC";
//    mfunc[12] = "SSAC";
//    mfunc[13] = "SSDC";
//    //  on_off  
//    on_off[0] = "OFF";
//    on_off[1] = "ON";
//    on_off[2] = "ONCE";
//    //  frequency source  
//    fsource[0] = "ACV";
//    fsource[1] = "ACDCV";
//    fsource[2] = "ACI";
//    fsource[3] = "ACDCI";
//    // input coupling  
//    coupling[0] = "DC";
//    coupling[1] = "AC";
//    //  slope and polarity  
//    pos_neg[0] = "NEG";
//    pos_neg[1] = "POS";
//    //  external output events 
//    extout_event[0] = "OFF";
//    extout_event[1] = "ICOMP";
//    extout_event[2] = "ONCE";
//    extout_event[3] = "APER";
//    extout_event[4] = "BCOMP";
//    extout_event[5] = "SRQ";
//    extout_event[6] = "RCOMP";
//    // sampling events 
//    sample_event[0] = "AUTO";
//    sample_event[1] = "EXT";
//    sample_event[2] = "SYN";
//    sample_event[3] = "TIMER";
//    sample_event[4] = "LEVEL";
//    sample_event[5] = "LINE";
//    // trigger events  
//    trigger_event[0] = "AUTO";
//    trigger_event[1] = "EXT";
//    trigger_event[2] = "SGL";
//    trigger_event[3] = "HOLD";
//    trigger_event[4] = "SYN";
//    trigger_event[5] = "LEVEL";
//    trigger_event[6] = "LINE";
//    //  memory  
//    mem[0] = "OFF";
//    mem[1] = "LIFO";
//    mem[2] = "FIFO";
//    mem[3] = "CONT";
//    //  math  
//    math_op[0] = "OFF";
//    math_op[1] = "CONT";
//    math_op[3] = "CTHRM";
//    math_op[4] = "DB";
//    math_op[5] = "DBM";
//    math_op[6] = "FILTER";
//    math_op[8] = "FTGRN";
//    math_op[9] = "NULL";
//    math_op[10] = "PERC";
//    math_op[11] = "PFAIL";
//    math_op[12] = "RMS";
//    math_op[13] = "SCALE";
//    math_op[14] = "STAT";
//    math_op[16] = "CTHRM2K";
//    math_op[17] = "CTHRM10K";
//    math_op[18] = "FTHRM2K";
//    math_op[19] = "FTHRM10K";
//    math_op[20] = "CRTD85";
//    math_op[21] = "CRTD92";
//    math_op[22] = "FRTD85";
//    math_op[23] = "FRTD92";
//    //  math registers  
//    reg[1] = "DEGREE";
//    reg[2] = "LOWER";
//    reg[3] = "MAX";
//    reg[4] = "MEAN";
//    reg[5] = "MIN";
//    reg[6] = "NSAMP";
//    reg[7] = "OFFSET";
//    reg[8] = "PERC";
//    reg[9] = "REF";
//    reg[10] = "RES";
//    reg[11] = "SCALE";
//    reg[12] = "SDEV";
//    reg[13] = "UPPER";
//    reg[14] = "HIRES";
//    reg[15] = "PFAILNUM";
//    //  rms conversion  
//    acv[0] = "ANA";
//    acv[1] = "RNDM";
//    acv[2] = "SYNC";
//    // ssrc  
//    ssrc_sync[0] = "EXT";
//    ssrc_sync[1] = "LEVEL";
//    ssrc_mode[0] = "AUTO";
//    ssrc_mode[1] = "HOLD";
//}
