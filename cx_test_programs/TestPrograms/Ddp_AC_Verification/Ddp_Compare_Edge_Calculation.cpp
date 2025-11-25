// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2001 StepTech Inc.
// |
// | Test Program Name:			Ddp AC Verification Program for Dynamic Digital Subsystem
// |							Pin Card (956-0193-00) and Sequencer Card (956-0194-00)
// |
// | Software Module Name :		Ddp_Compare_Edge_Calculation.cpp
// |	Called by:				OTA_Tests.cpp
// |
// | Software Modules Used:		
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		John Gilday
// |
// | Description:	This module derives the Compare Edge Placement Accuracy from Drive
// |				Edge Placement Accuracy measurements and Drive To Compare Edge
// |				Placement Accuracy measurements.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | xx_July 2003    JG  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"

int Ddp_Compare_Edge_Calculation(int dlogNumber, CHANNEL* edge_Measure_drv, CHANNEL* edge_Measure_drvtocmp, CHANNEL* edge_Measure_cmp)
{
	char			test_name_buff[128],
					comment_buff[128];
	int				skip_compare_edge_calculation_test = 0;
	unsigned int	format_edge_mask,
					voltage_swing,
					format,
					test_cycle,
					drvTocmp_test_cycle,
					channel,
					mod4_channel,
					jumper_channel;
	double			divider,
					cmp_system_mean,
					cmp_system_min,
					cmp_system_max;
	AMPLITUDE		amplitude;
	TRANSITION		* drv_edge_ptr;
	TRANSITION		* drvTocmp_edge_ptr;
	TRANSITION		* cmp_edge_ptr;


	// See if test should be skipped
	skip_compare_edge_calculation_test = tester->GetModeVarBool (SKIP_COMPARE_EDGE_CALCULATION_TEST);
	// create test name, comment, and dlog
	sprintf (test_name_buff, "Ddp Compare Edge Calculation Test");
	sprintf (comment_buff, "Error +/- 1 nS");
	TraceMessage (strcat(test_name_buff,"..."), MESSAGE_TYPE_INFO);
	tester->DLog(0, test_name_buff, comment_buff);
	if (skip_compare_edge_calculation_test) {
		sprintf (comment_buff,"TEST SKIPPED");
		TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
		tester->DLog(0, test_name_buff, comment_buff);
		return TEST_SKIPPED;
	} // if GetModeVarBool 

	//************** COMPARATOR START EDGES **********************

	divider = 0;
	cmp_system_mean = 0;
	for (channel = 0; channel < 4; channel++) {
//	for (channel = 0; channel < g_max_channel; channel++) {
		mod4_channel = channel % 4;
		if (mod4_channel <= 1)
			jumper_channel = channel + 2;
		else
			jumper_channel = channel - 2;
		for (voltage_swing = _3V;voltage_swing <= _3V;voltage_swing++) {
			switch (voltage_swing)
			{
				case _1V:
					amplitude = _1V;
					break;
				case _3V:
					amplitude = _3V;
					break;
				case _5V:
					amplitude = _5V;
					break;
			}
			for (test_cycle = 0;test_cycle < 4;test_cycle++) {
				switch (test_cycle)
				{
					case 0:
						drvTocmp_test_cycle = 0;
						break;
					case 1:
						drvTocmp_test_cycle = 3;
						break;
					case 2:
						drvTocmp_test_cycle = 6;
						break;
					case 3:
						drvTocmp_test_cycle = 27;
						break;
				}
				for (format = rtz_format;format <= rto_format;format++) {
					//	rtz_format  = 0
					//	rto_format  = 1
					switch (format)
					{
						case rtz_format:
							format_edge_mask = (STARTRISE);
							break;
						case rto_format:
							format_edge_mask = (STARTFALL);
							break;
					}

					drv_edge_ptr = &(edge_Measure_drv->channel[channel].voltage_swing[voltage_swing].testCycle[test_cycle].format[format]);
					drvTocmp_edge_ptr = &(edge_Measure_drvtocmp->channel[jumper_channel].voltage_swing[voltage_swing].testCycle[drvTocmp_test_cycle].format[format]);
					cmp_edge_ptr = &(edge_Measure_cmp->channel[jumper_channel].voltage_swing[voltage_swing].testCycle[test_cycle].format[format]);

					if (format_edge_mask & STARTRISE) {
						(*cmp_edge_ptr).transition[startRise] = (*drvTocmp_edge_ptr).transition[startRise] + (*drv_edge_ptr).transition[startRise];
						cmp_system_mean = cmp_system_mean + (*cmp_edge_ptr).transition[startRise];
						divider++;
					}

					if (format_edge_mask & STARTFALL) {
						(*cmp_edge_ptr).transition[startFall] = (*drvTocmp_edge_ptr).transition[startFall] + (*drv_edge_ptr).transition[startFall];
						cmp_system_mean = cmp_system_mean + (*cmp_edge_ptr).transition[startFall];
						divider++;
					}

				} // for format
			} // for test_cycle
		} // for voltage_swing
	} // for channel

	cmp_system_mean = cmp_system_mean / divider;
	cmp_system_min = edge_Measure_cmp->channel[0].voltage_swing[1].testCycle[0].format[0].transition[startRise] - cmp_system_mean;
	cmp_system_max = cmp_system_min;

	for (channel = 0; channel < 4; channel++) {
//	for (channel = 0; channel < g_max_channel; channel++) {
		for (voltage_swing = _3V;voltage_swing <= _3V;voltage_swing++) {
			switch (voltage_swing)
			{
				case _1V:
					amplitude = _1V;
					break;
				case _3V:
					amplitude = _3V;
					break;
				case _5V:
					amplitude = _5V;
					break;
			}
			for (test_cycle = 0;test_cycle < 4;test_cycle++) {

				for (format = rtz_format;format <= rto_format;format++) {
					//	rtz_format  = 0
					//	rto_format  = 1
					switch (format)
					{
						case rtz_format:
							format_edge_mask = (STARTRISE);
							break;
						case rto_format:
							format_edge_mask = (STARTFALL);
							break;
					}

					cmp_edge_ptr = &(edge_Measure_cmp->channel[channel].voltage_swing[voltage_swing].testCycle[test_cycle].format[format]);

					if (format_edge_mask & STARTRISE) {
						(*cmp_edge_ptr).transition[startRise] = (*cmp_edge_ptr).transition[startRise] - cmp_system_mean;
						if ((*cmp_edge_ptr).transition[startRise] < cmp_system_min)
							cmp_system_min = (*cmp_edge_ptr).transition[startRise];
						if ((*cmp_edge_ptr).transition[startRise] > cmp_system_max)
							cmp_system_max = (*cmp_edge_ptr).transition[startRise];
						if (dlog_edge(channel, dlogNumber, (*cmp_edge_ptr).transition[startRise], "CmpStartRise", Cmp_REF) == TEST_ABORTED)
							return TEST_ABORTED;
					}

					if (format_edge_mask & STARTFALL) {
						(*cmp_edge_ptr).transition[startFall] = (*cmp_edge_ptr).transition[startFall] - cmp_system_mean;
						if ((*cmp_edge_ptr).transition[startFall] < cmp_system_min)
							cmp_system_min = (*cmp_edge_ptr).transition[startFall];
						if ((*cmp_edge_ptr).transition[startFall] > cmp_system_max)
							cmp_system_max = (*cmp_edge_ptr).transition[startFall];
						if (dlog_edge(channel, dlogNumber, (*cmp_edge_ptr).transition[startFall], "CmpStartFall", Cmp_REF) == TEST_ABORTED)
							return TEST_ABORTED;
					}

				} // for format
			} // for test_cycle
		} // for voltage_swing
	} // for channel

	channel = -1;
	if (dlog_edge(channel, (1), cmp_system_mean - cmp_system_mean, "System Mean Compare Edge", Cmp_REF) == TEST_ABORTED)
		return TEST_ABORTED;
	if (dlog_edge(channel, (1), cmp_system_min - cmp_system_mean, "System Min Compare Edge", Cmp_REF) == TEST_ABORTED)
		return TEST_ABORTED;
	if (dlog_edge(channel, (1), cmp_system_max - cmp_system_mean, "System Max Compare Edge", Cmp_REF) == TEST_ABORTED)
		return TEST_ABORTED;
	if (dlog_edge(channel, (1), (cmp_system_max - cmp_system_min), "System AC Compare Skew", Cmp_SKEW) == TEST_ABORTED)
		return TEST_ABORTED;

	return TEST_PASSED;

} // Ddp_Compare_Edge_Calculation