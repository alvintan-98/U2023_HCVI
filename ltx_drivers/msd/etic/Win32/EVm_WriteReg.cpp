//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Alexei Goriainov
// Module: EVe_FX1Test.cxx
// Created: Mar 30, 2004
// Description:
//
// History:
//    03-30-04  agoriain  Initial version

#include <limits.h>
#include <EVm_WriteReg.h>
#include <reg_arrays.h>
#include <hwp.h>

// defined in rdbu/reg_limits.cxx
reg_names ev_name_to_reg_name(const char *name);

MSD_ETIC_API MSD_STATUS msd_test_block_write( int reg_count )
{
//	struct timeval tv;
//	double startTime, endTime, sT, eT;
//
//    double startWrite,doWrite,endWrite;
//
//	clock_t start_time;
//	double t;
//	int i;
//
//	sprintf(traceBuf, "MSD_TEST_BLOCK_WRITE: %d.\n", reg_count);
//	TraceDebug(traceBuf);
//
//	
//	gettimeofday(&tv,0);
//	startTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
//
//	for (i=0;i<reg_count;i++)
//	{
//	msd_write_int(CLKSEL, 1);			
//	}
//	read_int(CLKSEL); //syncing
//	gettimeofday(&tv,0);
//	endTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
//
//    sprintf(traceBuf, "msd_write_register: nonbuffer write time: %.12f usec", endTime-startTime);
//    TraceDebug(traceBuf);
//	
//
//	gettimeofday(&tv,0);
//	startTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
//	sT=startTime;
//	
//	msd_start_block_write(reg_count+1);
//	
//	gettimeofday(&tv,0);
//	endTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;	
//    startWrite=endTime-startTime;
//
//	gettimeofday(&tv,0);
//	startTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
//    
//	for (i=0;i<reg_count;i++)
//	{
//	msd_write_int(CLKSEL, 2);	
//	}
//
//	gettimeofday(&tv,0);
//	endTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;	
//    doWrite=endTime-startTime;
//
//	gettimeofday(&tv,0);
//	startTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
//	msd_execute_block_write();			
//	read_int(CLKSEL); //syncing
//	gettimeofday(&tv,0);
//	endTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;	
//	
//    sprintf(traceBuf, "msd_write_register: startblockwrite: %.12f usec", startWrite);
//    TraceDebug(traceBuf);
//
//    sprintf(traceBuf, "msd_write_register: blockwrite time: %.12f usec", doWrite);
//	TraceDebug(traceBuf);
//
//	sprintf(traceBuf, "msd_write_register: execute blockwrite: %.12f", endTime-startTime);
//	TraceDebug(traceBuf);
//	
//	sprintf(traceBuf, "msd_write_register: FULL blockwrite: %.12f", endTime-sT);
//	TraceDebug(traceBuf);
//	
//	/*
//	
//
//	gettimeofday(&tv,0);
//	startTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
//
//	msd_start_block_write();
//	msd_write_int(CLKSEL, 1);	
//	msd_write_int(CLKSEL, 2);	
//	msd_write_int(CLKSEL, 3);	
//	msd_write_int(CLKSEL, 4);	
//	msd_write_int(CLKSEL, 5);
//	msd_execute_block_write();			
////	read_int(CLKSEL);
//
//	gettimeofday(&tv,0);
//	endTime=(((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
//	
//	sprintf(traceBuf, "msd_write_register: buffer write time done: %.12f", endTime-startTime);
//	TraceDebug(traceBuf);
//*/
	return MSD_OK;
}
//
//
MSD_ETIC_API MSD_STATUS msd_write_register( const char * reg_name, int reg_data )
{
	return MSD_OK;
}

MSD_ETIC_API int msd_read_register( const char * reg_name)
{
	return 0;
}

MSD_ETIC_API void msd_start_block_write(int n)
{

}

MSD_ETIC_API void msd_execute_block_write()
{

}

MSD_ETIC_API MSD_STATUS msd_flush_extended_block_write()
{
    return MSD_OK;
}

void msd_check_extended_block_write()
{

}


MSD_ETIC_API void msd_write_int(reg_names reg_name, const EV_Pgid& pin_def, int value)
{
	evWrite(reg_name, pin_def, value);
}

MSD_ETIC_API void msd_write_float(reg_names reg_name, const EV_Pgid& pin_def, float value)
{
	evWrite(reg_name, pin_def, value);
}

MSD_ETIC_API void msd_write_int(reg_names reg_name, int value)
{
	evWrite(reg_name, EV_Pgid(TCH_TO_PGID(0)), value);
}

MSD_ETIC_API void msd_write_float(reg_names reg_name, float value)
{
	evWrite(reg_name, EV_Pgid(TCH_TO_PGID(0)), value);
}

MSD_ETIC_API void msd_write_int(reg_names reg_name, const EV_Pgid& pin_def, ev_multi_int32& value)
{
	if (pin_def.IsTCh())
		evWrite(reg_name, pin_def, value[1]);
	else
		evWrite(reg_name, pin_def, value);
}

MSD_ETIC_API void msd_write_float(reg_names reg_name, const EV_Pgid& pin_def, ev_multi_float& value)
{
	if (pin_def.IsTCh())
		evWrite(reg_name, pin_def, value[1]);
	else
		evWrite(reg_name, pin_def, value);
}

MSD_ETIC_API void msd_write_float(reg_names reg_name, const EV_Pgid& pin_def, float value, int range)
{
	evWrite(reg_name, pin_def, value, range);
}

MSD_ETIC_API void msd_write_float(reg_names reg_name, const EV_Pgid& pin_def, ev_multi_float& value, ev_multi_int32& range)
{
	if (pin_def.IsTCh())
		evWrite(reg_name, pin_def, value[1], range[1]);
	else
		evWrite(reg_name, pin_def, value, range);
}

