#ifndef DIAG_ETICS_STU_HXX
#define DIAG_ETICS_STU_HXX

//#include <tm_globals.h>
#include <tester_struct.h>
//#include <tr_error_codes.h>
//#include <tr_error_handler.h>
//#include <evIterator.hxx>
//#include <sys/types.h>
//#include <sys/time.h>
//#include <TMMid.hxx>
//#include <std_cal.h>
//#include <TimeCal.hxx>
#include <rtls_stubs.h>
#include <rtts_stubs.h>
#include <EVO_CalId.hxx>

#define EVt_CONNECTED_TO_TESTER tr_sp->hwp_to_hw

int32 Expand_Pattern (int32 pin, int16 data);

void Write_Pattern_Data (int32 pin, int CPM_address, int16 HR_address, int HR_data, int comp_data,
			 int igins_data, int igdat_data);

void Load_Force_Pattern (int32 base_pin, int32 data, boolean use_DAC0, int time_set);

void Load_Measure_Pattern (int32 base_pin, int16 n, int time_set);

void Load_Timing (int32 base_pin, float Fs, int time_set);

void Execute_Pattern (void);

static boolean GetRlog(unsigned int *ArrayPointer, int32 testerch, int32
                       StartAddress, int32 StopAddress, int print_stuff, int16 array_size);

void Source_ASPU_DC (int32 base_pin, int32 binary_value, boolean use_DAC0);

void Measure_ASPU_DC (int32 base_pin, unsigned int *binary_array, int16 n_meas, float Fs);

#endif //#ifndef DIAG_ETICS_STU_HXX
