//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_config.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2018-10-29 xzhou
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "raven_config.h" // First include to assure can compile standalone
#include "support_lib/rf/rf_properties.h"
#include "raven_data.h"
#include "raven_driver.h"
#include "raven_mux_module.h"
#include "raven_lo_mux_module.h"
#include "raven_port_module.h"
#include "raven_brick.h"
#include "raven_hardware.h"
#include "raven_cal_object.h"

using namespace RAVEN;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_CONFIG::GetDIGIndex()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns digitizer index (1-16, 0 if invalid) based on brick # (RF_BRICK_1..RF_BRICK_2), module # (RF_MODULE_1..RF_MODULE_4) and option # (1-8)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//unsigned short RAVEN_CONFIG::GetDIGIndex(const RF_BRICK brick, const RF_MODULE module, const unsigned short option)
//{
//	// digitizer index
//	//the number represents two coaxes
//	unsigned short index[RAVEN_SYSTEM_BRICKS][RAVEN_PORT_MODULES][RAVEN_DIG_OPTIONS+1] = 
//	{ 
//		//   MODULE 1        MODULE 2        MODULE 3        MODULE 4
//		//1 2  3  4 5 6 7 8     1 2 3  4  5  6 7 8     1 2 3 4 5 6 7 8    1 2 3 4 5 6 7 8     // OPTION
//		{{1,5,11,15,0,0,0,0,0},{1,4,5,11,14,15,0,0,0},{1,4,5,8,10,11,14,15,0},{1,4,8,10,14,15,0,0,0}}, // BRICK 1
//		{{3,7,9,13,0,0,0,0,0},{3,2,7,9,13,16,0,0,0},{3,2,6,7,9,12,13,16,0},{3,2,6,12,13,16,0,0,0}}	 // BRICK 2
//	};

//	// return index (1 based)
//	return index[brick-RF_BRICK_1][module-RF_MODULE_1][option-1];
//}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_CONFIG::GetDIGIndex()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// digitizer channel index per brick, port module
// When there is only one digitizer board
unsigned short RAVEN_CONFIG::GetDIGIndexOneDIG(const RF_BRICK brick, const RF_MODULE module,const unsigned short option)
{
    unsigned short index[RAVEN_SYSTEM_BRICKS][RAVEN_PORT_MODULES][RAVEN_DIG_OPTIONS + 1] = 
    { 
           // MODULE 1          MODULE 2           MODULE 3          MODULE 4
           {{1,0,0,0,0,0,0,0},  {3,0,0,0,0,0,0,0}, {5,0,0,0,0,0,0,0},{7,0,0,0,0,0,0,0}}, // BRICK 1
           {{2,0,0,0,0,0,0,0},  {4,0,0,0,0,0,0,0}, {6,0,0,0,0,0,0,0},{8,0,0,0,0,0,0,0}}  // BRICK 2
    };
    return index[brick-RF_BRICK_1][module-RF_MODULE_1][option - 1];
}
            
// digitizer channel index per brick, port module 
// when there are two digitizer boards
unsigned short RAVEN_CONFIG::GetDIGIndexTwoDIG(const RF_BRICK brick, const RF_MODULE module, const unsigned short option)
{
    unsigned short index[RAVEN_SYSTEM_BRICKS][RAVEN_PORT_MODULES][RAVEN_DIG_OPTIONS + 1] = 
    { 
            // MODULE 1          MODULE 2           MODULE 3          MODULE 4
           {{1,0,0,0,0,0,0,0},  {3,0,0,0,0,0,0,0}, {5,0,0,0,0,0,0,0},{7,0,0,0,0,0,0,0}}, // BRICK 1
           {{10,0,0,0,0,0,0,0},  {12,0,0,0,0,0,0,0}, {14,0,0,0,0,0,0,0},{16,0,0,0,0,0,0,0}}  // BRICK 2
    };
    return index[brick-RF_BRICK_1][module-RF_MODULE_1][option - 1];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// IF matrix ouput # (RF_MODULE_1..RF_MODULE_4) based on dig index (1..16) and brick # (RF_BRICK_1..RF_BRICK_2)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_MODULE RAVEN::RAVEN_MATRIX_OUT_MOD(const unsigned short dig_index, const RF_BRICK brick){
    unsigned short MATRIX_OUT[RAVEN_SYSTEM_BRICKS][2 * RAVEN_DIG_OPTIONS] = 
    {
        {1, 0, 0, 3, 2, 0, 0, 4, 0, 4, 2, 0, 0, 3, 1, 0}, {0, 3, 1, 0, 0, 4, 2, 0, 2, 0, 0, 4, 1, 0, 0, 3}
    };
    return (RF_MODULE)MATRIX_OUT[brick - RF_BRICK_1][dig_index - 1];
}
