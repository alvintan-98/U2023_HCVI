/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: ev_datalog_enum.cxx Broke out from TestProg.cxx as a part
		of the staged build.

	Created: Don Organ   October 21, 1993

        History:
          12-19-96  vas  Updated for Delta NT (SPR LTXtr08407)

 ***************************************************************************/

#include <tr_typedefs.h>
#include <statement_id.h>

statement_id
EV_DATALOG_ENUM_to_statement_id (EV_DATALOG_ENUM enum_value)
{
    statement_id return_value = FIRST_ID;
    switch (enum_value) {
    case EV_VOLTAGE_PMU_DLOG:
	return TEST_VOLTAGE_PMU;
    case EV_VOLTAGE_ADC_DLOG:
	return TEST_VOLTAGE_ADC;
    case EV_CURRENT_PMU_DLOG:
	return TEST_CURRENT_PMU;
    case EV_CURRENT_PS_DLOG:
	return TEST_CURRENT_PS;
    case EV_CURRENT_PS_PATTERN_DLOG:
	return TEST_CURRENT_PS_PATTERN;
    case EV_PATTERNS_DLOG:
	return TEST_PATTERNS;
    case EV_PINS_DLOG:
	return TEST_PINS;
    case EV_PINS_SEQ_DLOG:
	return TEST_PINS_SEQ;
    case EV_FLOAT_DLOG:
	return TEST_FLOAT;
    case EV_INT_DLOG:
	return TEST_INT;
    case EV_CURRENT_PPMU_DLOG:
	return TEST_CURRENT_PPMU;
    case EV_VOLTAGE_PPMU_DLOG:
	return TEST_VOLTAGE_PPMU;
    default:
	return FIRST_ID;
    }
}
