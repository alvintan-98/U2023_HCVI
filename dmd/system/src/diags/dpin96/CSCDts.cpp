/**********************************************************************
 * Module:	CSCDts.cpp
 *
 * Author:	Ovi Chitayat
 *		Copyright 2006, Credence Systems Corporation
 *
 * Purpose:	Wavecrest's handling
 *
 * Notes:
 **********************************************************************/

#include "CSCDts.h"
#include "climits"
#include <stdarg.h>
#include <string>
#include <sstream>
#include <iostream>
#include <stdio.h>
#include "CDPIN96RegDef.h"
#include "UtilImpl.h"
#include "PhxUtils.h"
#include <unistd.h>

using namespace csc;
using namespace std;
using namespace CSC::Diag;
using namespace dpin96 ;
using LTXC::Cosmos::MicroSecDelay;


static char pw_mac[] = ":SYST:MAC/PW+/%d/AUT/STAR/50 50" ;
static char pw_arm[] = ":SYST:ARM///ARM1/ARM2///POS/POS/1/2" ;


CSCDts::CSCDts(CSCKalosRT* p_rt)
{
	pRT = p_rt ;
    m_timeFilt = false;
}

CSCDts::CSCDts()
{
    m_timeFilt = false;
}

CSCDts::~CSCDts()
{
    dtsClearTimeFilter();
}


void
CSCDts::Emsg(CSCDtsErrMsg msg, const char* message, ... )
{
	int rtn ;
	char buf[500] ;
	va_list vaList;
	va_start(vaList, message);
	rtn = vsprintf(buf, message, vaList);
	va_end(vaList);
	if (rtn) cout << buf ;
}
bool
CSCDts::isSimulation()
{
	return false ;
}

DTS_STATUS
CSCDts::dtsTalk(const char* cmd)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())
	{
		status=dts2070_talk_488(cmd);
		if (status)
			Emsg(DtsError,"dts2070_talk_488 failed - %d\n",status);
	}
	return status ;
}

void
CSCDts::dtsInit(const char* args)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())
	{
		status=dts2070_init_488(args);
		if (status)
			Emsg(DtsError,"dts2070_init_488 failed - %d\n",status);
	}
}


void
CSCDts::dtsClose()
{
	if (!isSimulation())
	{
		dts2070_close_488();
	}
}


DTS_STATUS
CSCDts::dtsSetPWMode(int chan)
{
    DTS_STATUS status=DTS_OK;
    if (!isSimulation())
    {
        char buf[100];
        sprintf (buf, pw_mac, chan);
        if ( (status = dts2070_talk_488(buf)) != DTS_OK){
            Emsg(DtsError,"Failed %s command - %d\n",buf, status);
            return status ;
        }

        /*** Setup arming mode using :SYST:ARM GPIB command. ***/
        if ( (status=dts2070_talk_488(pw_arm)) != DTS_OK ) {
            Emsg(DtsError,"Failed %s command - %d\n",pw_arm, status);
            return status;
        }
    }
    return DTS_OK ;
}

DTS_STATUS
CSCDts::dtsMeasurePW(dtsMeasurements& data)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())
	{
		status=dts2070_acquire_all(FUNC_PWP,
			&data.average,
			&data.jitter,
			&data.minimum,
			&data.maximum
		 );
		if (status)
			Emsg(DtsError,"Measure PW+ failed - %d\n",status);
	}
	else
	{
		data.average = 0.0;
		data.jitter=0.0;
		data.minimum=data.maximum=data.average;
	}
	return status ;
}


DTS_STATUS
CSCDts::dtsMeasureTPDPP(dtsMeasurements& data)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())
	{
		status=dts2070_acquire_all(FUNC_TPDPP,
			&data.average,
			&data.jitter,
			&data.minimum,
			&data.maximum
		 );
		if (status)
			Emsg(DtsError,"Measure TPD++ failed - %d\n",status);
	}
	else
	{
		// Get fake data
		data.average = 0.0;
		data.jitter=0.0;
		data.minimum=data.maximum=data.average;
	}
	return status ;
}

DTS_STATUS
CSCDts::dtsMeasureTPDPM(dtsMeasurements& data)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())
	{
		status=dts2070_acquire_all(FUNC_TPDPM,
			&data.average,
			&data.jitter,
			&data.minimum,
			&data.maximum
		 );
		if (status)
			Emsg(DtsError,"Measure TPD+- failed - %d\n",status);
	}
	else
	{
		data.average = 0.0;
		data.jitter=0.0;
		data.minimum=data.maximum=data.average;
	}
	return status ;
}

DTS_STATUS
CSCDts::dtsMeasureTPDMP(dtsMeasurements& data)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())
	{
		status=dts2070_acquire_all(FUNC_TPDMP,
			&data.average,
			&data.jitter,
			&data.minimum,
			&data.maximum
		 );
		if (status)
			Emsg(DtsError,"Measure TPD-+ failed - %d\n",status);
	}
	else
	{
		data.average = 0.0;
		data.jitter=0.0;
		data.minimum=data.maximum=data.average;
	}
	return status ;
}

DTS_STATUS
CSCDts::dtsMeasureTPDMM(dtsMeasurements& data)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())
	{
		status=dts2070_acquire_all(FUNC_TPDMM,
			&data.average,
			&data.jitter,
			&data.minimum,
			&data.maximum
		 );
		if (status)
			Emsg(DtsError,"Measure TPD-- failed - %d\n",status);
	}
	else
	{
		data.average = 0.0;
		data.jitter=0.0;
		data.minimum=data.maximum=data.average;
	}
	return status ;
}

DTS_STATUS
CSCDts::dtsMeasurePrevious(dtsMeasurements& data)
{
	DTS_STATUS status=DTS_OK;
    if (!isSimulation())
    {
        status = dts2070_acquire_meas(FUNC_TPDPM, &data.average, &data.jitter);
        if (status)
			Emsg(DtsError,"Measure Previous failed - %d\n",status);
    }
	else
	{
		data.average = 0.0;
		data.jitter=0.0;
	}
    data.minimum=data.maximum=data.average;
	return status ;
}
DTS_STATUS
CSCDts::dtsSetTriggerLevels(double start, double stop)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())
	{
		if ( (status=dts2070_set_start_voltage(start) ) != DTS_OK ) {
			Emsg(DtsError,"set_start_voltage %f failed - %d\n",start,status);
			return status ;
		}
		if ( (status=dts2070_set_stop_voltage(stop) ) != DTS_OK) {
			Emsg(DtsError,"set_stop_voltage %f failed - %d\n",stop, status);
			return status ;
		}
	}
	return DTS_OK ;
}
double CSCDts::UtilThreshold(void)
{
    if (PhxUtils::isPhoenixSystem())
        return (390e-3 + 1.2) / 2;
    else
        return 3.3 / 4.0; // was DTS_UTIL_THRESHOLD KRB 9/23/2011
}
DTS_STATUS
CSCDts::dtsSetSampleCount(int count)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation()){
		if ( (status=dts2070_set_sample_size(count) ) !=  DTS_OK )
			Emsg(DtsError,"set_sample_size %d failed - %d\n",count,status);
	}
	return status ;
}
DTS_STATUS
CSCDts::dtsSetTimeout(int seconds)
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())
	{

		if ((status=dts2070_set_burst_timeout(seconds)) != DTS_OK)
			Emsg(DtsError,"set_burst_timeout %d failed - %d\n",seconds,status);
	}
	return status ;
}

DTS_STATUS CSCDts::dtsActivatePulseFinder(DtsMode mode)
{
    switch (mode)
    {
    case PWP:
    case PWN:
    case PER: // would need a valid channel to handle these
    case PREV_MEAS:
        assert(false);
    case TPDPP:
    case TPDPM:
    case TPDMP:
    case TPDMM:
        break;
    }
	if (isSimulation())
        return DTS_OK;

    const double threshold = 0;
	DTS_STATUS status;

    status = dts_setMode(mode, threshold, threshold, 0);
    if (DTS_OK == status)
    	status = dts2070_activate_pulse_finder();
    if (DTS_OK == status)
        status = dts2070_get_ch1_min(&m_pfLow[0]);
    if (DTS_OK == status)
        status = dts2070_get_ch1_max(&m_pfHigh[0]);
    if (DTS_OK == status)
        status = dts2070_get_ch2_min(&m_pfLow[1]);
    if (DTS_OK == status)
        status = dts2070_get_ch2_max(&m_pfHigh[1]);

    if (DTS_OK == status)
        return DTS_OK;
    Emsg(DtsError,"dts2070_activate_pulse_finder failed - %d\n",status);
    cout << errorText(status) << endl;
    return status;
}


DTS_STATUS
CSCDts::dts_setMode(DtsMode mode, double start, double stop, int chan)
{
	DTS_STATUS status = DTS_OK ;
	switch ( mode ) {
		default :
			return 1 ;
			break;
    case PWP :
        assert (chan);
            char buf[100];
            sprintf (buf, pw_mac, chan);
			status=dtsTalk(buf);
			if ( status ) return status ;
			status=dtsTalk(pw_arm);
			if ( status ) return status ;
			break;
           case PWN :
              assert (0 == chan);
              status=dtsTalk(":SYST:MAC/PW-/1/AUT/STAR/50 50");
              if ( status ) return status ;
              status=dtsTalk(":SYST:ARM///ARM1/ARM2///POS/POS/1/2");
              if ( status ) return status ;
              break;
           case TPDPP :
              //MACRO    <FUNC> /<CHAN> /<TRIG SOURCE> /<TRIG SEQUENCE> /<PERCENT> /<START REFV> /<STOP REFV>
              // SYST:MAC TPD++ /BOTH   /AUT           /STOP            /50 50     /na           /na");
              status=dtsTalk(":SYST:MAC/TPD++/BOTH/AUT/STOP/50 50");
              if ( status ) return status ;
              status=dtsTalk(":SYST:ARM/AUTO/STOP/ARM1/ARM2///POS/POS/1/1");
              if ( status ) return status ;
              break;
           case TPDPM :
              assert (0 == chan);
              status=dtsTalk( ":SYST:MAC/TPD+-/BOTH/AUT/STOP/50 50");
              if ( status ) return status ;
              status=dtsTalk(":SYST:ARM/AUTO/STOP/ARM1/ARM2///POS/NEG/1/1");
              if ( status ) return status ;
              break;
           case TPDMP :
              assert (0 == chan);
              status=dtsTalk(":SYST:MAC/TPD-+/BOTH/AUT/STOP/50 50");
              if ( status ) return status ;
              status=dtsTalk(":SYST:ARM/AUTO/STOP/ARM1/ARM2///NEG/POS/1/1");
              if ( status ) return status ;
              break;
           case TPDMM :
              assert (0 == chan);
              status=dtsTalk( ":SYST:MAC/TPD--/BOTH/AUT/STOP/50 50");
              if ( status ) return status ;
              status=dtsTalk( ":SYST:ARM/AUTO/STOP/ARM1/ARM2///NEG/NEG/1/1");
              if ( status ) return status ;
              break;
	}

    // char buf[50];
	// sprintf(buf,":CHANSTAR:LEV+%g",start);
	// status = dtsTalk ( buf);
	// if ( status ) return status ;
	// sprintf(buf,":CHANSTOP:LEV+%g",stop);
	// status = dtsTalk ( buf);
    status = dtsSetTriggerLevels (start, stop);
	return status ;

}
void
CSCDts::dts_find_pulse()
{
	pRT->w_rt_pg_stop() ;
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG, -1) ;
	sleep(1);
	dtsTalk(":ACQ:LEV" );
	pRT->w_rt_pg_stop() ;
}
DTS_STATUS
CSCDts::dtsSetTPDPPMode()
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation()){
	       /*** Setup measurement function using :SYST:MAC GPIB command. ***/
		if ((status=dts2070_talk_488(":SYST:MAC/TPD++/BOTH/AUT/STAR/50 50") ) != DTS_OK ){
			Emsg(DtsError,"Failed :SYST:MAC/TPD++/BOTH/AUT/STAR/50 50 command - %d\n",status);
			return status;
		}

		/*** Setup arming mode using :SYST:ARM GPIB command. ***/
		if ((status=dts2070_talk_488(":SYST:ARM/AUTO/STAR/ARM1/ARM1///POS/POS/1/1") ) != DTS_OK){
			Emsg(DtsError,"Failed :SYST:ARM///ARM1/ARM1///POS/POS/1/1 command - %d\n",status);
			return status;
		}
		if ( ( status = dts2070_talk_488 ( ":DISP:STAT ON" ) ) != DTS_OK ) {
			Emsg(DtsError,"Display On failed");
			return status;
		}
	}
	return DTS_OK ;
}

DTS_STATUS
CSCDts::dtsSetTPDPMMode()
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())      {
	       /*** Setup measurement function using :SYST:MAC GPIB command. ***/
		if ( ( status=dts2070_talk_488(":SYST:MAC/TPD+-/BOTH/AUT/STAR/50 50") ) != DTS_OK ){
			Emsg(DtsError,"Failed :SYST:MAC/TPD+-/BOTH/AUT/STAR/50 50 command - %d\n",status);
			return status ;
		}

		/*** Setup arming mode using :SYST:ARM GPIB command. ***/
		if ( ( status=dts2070_talk_488(":SYST:ARM/AUTO/STAR/ARM1/ARM1///POS/NEG/1/1") ) != DTS_OK )  {
			Emsg(DtsError,"Failed :SYST:ARM///ARM1/ARM1///POS/NEG/1/1 command - %d\n",status);
		       return status ;
		}
		if ( ( status = dts2070_talk_488 ( ":DISP:STAT ON" ) ) != DTS_OK ){
			Emsg(DtsError,"Display On failed");
			return status ;
		}
	}
	return DTS_OK ;
}

DTS_STATUS
CSCDts::dtsSetTPDMPMode()
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())      {
	       /*** Setup measurement function using :SYST:MAC GPIB command. ***/
		if ( ( status=dts2070_talk_488(":SYST:MAC/TPD-+/BOTH/AUT/STAR/50 50") ) != DTS_OK ){
			Emsg(DtsError,"Failed :SYST:MAC/TPD-+/BOTH/AUT/STAR/50 50 command - %d\n",status);
			return status ;
		}

		/*** Setup arming mode using :SYST:ARM GPIB command. ***/
		if ( ( status=dts2070_talk_488(":SYST:ARM/AUTO/STAR/ARM1/ARM1///NEG/POS/1/1") ) != DTS_OK )  {
			Emsg(DtsError,"Failed :SYST:ARM///ARM1/ARM1///NEG/POS/1/1 command - %d\n",status);
		       return status ;
		}
		if ( ( status = dts2070_talk_488 ( ":DISP:STAT ON" ) ) != DTS_OK ){
			Emsg(DtsError,"Display On failed");
			return status ;
		}
	}
	return DTS_OK ;
}

DTS_STATUS
CSCDts::dtsSetTPDMMMode()
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation())      {
	       /*** Setup measurement function using :SYST:MAC GPIB command. ***/
		if ( ( status=dts2070_talk_488(":SYST:MAC/TPD--/BOTH/AUT/STAR/50 50") ) != DTS_OK ){
			Emsg(DtsError,"Failed :SYST:MAC/TPD--/BOTH/AUT/STAR/50 50 command - %d\n",status);
			return status ;
		}

		/*** Setup arming mode using :SYST:ARM GPIB command. ***/
		if ( ( status=dts2070_talk_488(":SYST:ARM/AUTO/STAR/ARM1/ARM1///NEG/NEG/1/1") ) != DTS_OK )  {
			Emsg(DtsError,"Failed :SYST:ARM///ARM1/ARM1///NEG/NEG/1/1 command - %d\n",status);
		       return status ;
		}
		if ( ( status = dts2070_talk_488 ( ":DISP:STAT ON" ) ) != DTS_OK ){
			Emsg(DtsError,"Display On failed");
			return status ;
		}
	}
	return DTS_OK ;
}

DTS_STATUS
CSCDts::dtsSetPERMode()
{
	DTS_STATUS status=DTS_OK;
	if (!isSimulation()){
		if (( status=dts2070_talk_488(":SYST:MAC/PER/1/AUT/STAR/50 50")) != DTS_OK){
			Emsg(DtsError,"Failed :SYST:MAC/PER/1/AUT/STAR/50 50 command - %d\n",status);
			return status ;
		}

		/*** Setup arming mode using :SYST:ARM GPIB command. ***/
		if ((status=dts2070_talk_488(":SYST:ARM///ARM1/ARM2///POS/POS/1/2"))!= DTS_OK){
			Emsg(DtsError,"Failed :SYST:ARM///ARM1/ARM2///POS/POS/1/2 command - %d\n",status);
		        return status ;
		}
	}
	return DTS_OK ;
}
DTS_STATUS
CSCDts::dts_setup(DtsMode mode, U32 sampleCount, double trigLo, double trigHi)
{
	DTS_STATUS status = DTS_OK ;
	dtsTalk ( ":DISP:STAT ON" ) ;
	switch ( mode ) {
	default :
	case PWP :
		if ( (status = dtsSetPWMode(1)) != DTS_OK ){
			Emsg(DtsError,"dts_setup/PWP failed - %d\n",status);
			return status ;
		}
		break;
	case TPDPP :
		if ( (status = dtsSetTPDPPMode()) != DTS_OK ){
			Emsg(DtsError,"dts_setup/TPDPP failed - %d\n",status);
			return status ;
		}
		break;
	case TPDPM :
		if ( (status = dtsSetTPDPMMode()) != DTS_OK ){
			Emsg(DtsError,"dts_setup/TPDPM failed - %d\n",status);
			return status ;
		}
		break;
	case TPDMP :
		if ( (status = dtsSetTPDMPMode()) != DTS_OK ){
			Emsg(DtsError,"dts_setup/TPDMP failed - %d\n",status);
			return status ;
		}
		break;
	case TPDMM :
		if ( (status = dtsSetTPDMMMode()) != DTS_OK ){
			Emsg(DtsError,"dts_setup/TPDMM failed - %d\n",status);
			return status ;
		}
		break;
	case PER :
		if ( (status = dtsSetPERMode()) != DTS_OK ){
			Emsg(DtsError,"dts_setup/PER failed - %d\n",status);
			return status ;
		}
		break;
	}
	if ( ( status = dtsSetTriggerLevels( trigLo, trigHi) ) != DTS_OK ){
		Emsg(DtsError,"dts_setup/dtsSetTriggerLevels failed - %d\n",status);
		return status ;
	}
	if ( ( status = dtsSetSampleCount(sampleCount) ) != DTS_OK ){
		Emsg(DtsError,"dts_setup/dtsSetSampleCount failed - %d\n",status);
		return status ;
	}

	if ( ( status = dtsSetTimeout(5) ) != DTS_OK ){
		Emsg(DtsError,"dts_setup/dtsSetTimeout failed - %d\n",status);
		return status ;
	}
	return status  ;
}

DTS_STATUS
CSCDts::dts_start_measure_stop( DtsMode mode, struct dtsMeasurements& Mes, U32 delay)
{
       CSCUtilImpl clk;
        //unsigned long long ticks ;
	int i ;
	unsigned int rBack ;

        // clk.calibrateWait();
	DTS_STATUS dtsStatus = DTS_OK ;
	STATUS status ;
	Mes.average = 999.99 ;
	pRT->w_rt_vp_set_vp(RT_VP_NULL);
	if ( ( status = pRT->w_rt_pg_start(OMNI, 0, RT_RST_PG, -1) ) != 0 ) { /* non blocking...*/
		return DTS_ERR_PG_START ;
	}
	MicroSecDelay::wait(delay);
	switch ( mode ) {
	default :
	case PWP :
		dtsStatus = dtsMeasurePW(Mes) ;
		break;
	case PWN :
		// dtsStatus = dtsMeasurePWN(Mes) ;
		break;
	case TPDPP :
		dtsStatus = dtsMeasureTPDPP(Mes);
		break;
	case TPDPM :
		dtsStatus = dtsMeasureTPDPM(Mes);
		break;
	case TPDMP :
		dtsStatus = dtsMeasureTPDMP(Mes);
		break;
	case TPDMM :
		dtsStatus = dtsMeasureTPDMM(Mes);
		break;
	case PER :
		//dtsStatus = dtsMeasurePER(Mes) ;
		break;
    case PREV_MEAS :
        dtsStatus = dtsMeasurePrevious(Mes);
	}
	//ticks = clk.getNanoSecTime() ;
	//rt_pg_stop uses IC timer. 32M takes much longer to execute delays than a 16M
	//hence my own implementation of unconditional pg stop. OC Oct31, 2008
	pRT->w_K2write(OMNI0, R_SYS_PG_STOP, 1);
	pRT->w_K2write(OMNI1, R_SYS_PG_STOP, 1);
	i = 0 ;
	do {rBack = pRT->w_K2read(OMNI0,R_PG_BUSY)  ; i++ ; } while ( rBack && ( i < 10 )) ;
	if ( i >= 10 ) cerr <<__FILE__<<":"<<__LINE__<<" PG stop error " << endl;
	return  dtsStatus ;
}
const char *CSCDts::errorText (DTS_STATUS stat)
{
    switch (stat)
    {
    case DTS_OK                  : return "successful";
    case DTS_ERR_NOT_FOUND       : return "Could not find the DTS)";
    case DTS_ERR_BAD_POLL_STATUS : return "Poll status indicates problem";
    case DTS_ERR_COMMAND_ERROR   : return "DTS indicates a command error";
    case DTS_ERR_TIMEOUT         : return "DTS did not respond";
    case DTS_ERR_POLL_TIMEOUT    : return "DTS Poll Timeout";
    case DTS_ERR_WRITE_FAIL      : return "Failure found from ibwrt command";
    case DTS_ERR_READ_FAIL       : return "Failure found from ibrd command";
    case DTS_ERR_BAD_SCAN        : return "Bad conversion of received data";
    case DTS_ERR_BAD_DATA        : return "Bad data supplied as command argument";
    case DTS_ERR_CLEAR_FAIL      : return "ibclr clear attempt failed";
    case DTS_ERR_OPER_FAIL       : return "DTS operation failed";
    case DTS_ERR_PULSE_FAIL      : return "DTS pulse find failed";
    case DTS_ERR_EXECUTION_ERROR : return "Command execution failed in current context";
    case DTS_ERR_BAD_STROBE      : return "Failure during strobe";
    case DTS_ERR_BURST_FAIL      : return "Failure of time measurement";
    case DTS_ERR_INTERRUPTED     : return "Failure due to FP entry";
    default: return "Unknown Error";
    }
}
DTS_STATUS CSCDts::dtsSetTimeFilter (double min, double max)
{
    DTS_STATUS stat;

    stat = dts2070_set_filter_maximum (2.0);
    if (stat == DTS_OK)
        stat = dts2070_set_filter_minimum (min);
    if(stat == DTS_OK)
        stat = dts2070_set_filter_maximum (max);
    if(stat == DTS_OK)
        stat = dts2070_turn_filter_on();
    if(stat != DTS_OK)
        Emsg(DtsError,"dtsSetTimeFilter failed - %d\n",stat);
    m_timeFilt = true;
    return stat;
}
DTS_STATUS CSCDts::dtsClearTimeFilter (void)
{
    DTS_STATUS stat = DTS_OK;

    if(m_timeFilt)
        stat = dts2070_turn_filter_off ();
    if(stat != DTS_OK)
        Emsg(DtsError,"dtsClearTimeFilter failed - %d\n",stat);
    m_timeFilt = false;
    return stat;
}









