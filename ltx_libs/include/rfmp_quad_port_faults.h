/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfmp_quad_port_faults.h  --  
 * 
 *******************************************************************************
 */

#ifndef RFMP_QUAD_PORT_FAULTS_H
#define RFMP_QUAD_PORT_FAULTS_H

RFMP_QUAD_PORT_RFMP_NOT_PRESENT    
RFMP_QUAD_PORT_RFMP_NOT_PRESENT_M  "RFMP_QUAD_PORT is required to execute this instruction (ltx/rfmp_quad_port)"

RFMP_QUAD_PORT_SW_INTERNAL_ERROR 
RFMP_QUAD_PORT_SW_INTERNAL_ERROR_M "Internal Software Error, Notify LTX (ltx/rfmp_quad_port)"

RFMP_QUAD_PORT_BAD_MODULE_VALUE
RFMP_QUAD_PORT_BAD_MODULE_VALUE_M  "Bad Value Input for test module (ltx/rfmp_quad_port)"

RFMP_QUAD_PORT_BAD_SITE_VALUE
RFMP_QUAD_PORT_BAD_SITE_VALUE_M    "Bad Value Input for site (ltx/rfmp_quad_port)"

RFMP_QUAD_PORT_BAD_OFFSET_VALUE
RFMP_QUAD_PORT_BAD_OFFSET_VALUE_M  "Bad Value Input for voltage offset (ltx/rfmp_quad_port)"

RFMP_QUAD_PORT_BAD_CHAN_NUMBER
RFMP_QUAD_PORT_BAD_CHAN_NUMBER_M   "Bad channel number (ltx/rfmp_quad_port)"

RFMP_QUAD_PORT_BAD_GAIN_VAL
RFMP_QUAD_PORT_BAD_GAIN_VAL_M      "Gain can not be <= 0.0 (ltx/rfmp_quad_port)"

RFMP_QUAD_PORT_BAD_FREQ_GAIN_VAL
RFMP_QUAD_PORT_BAD_FREQ_GAIN_VAL_M "Can not attain this gain at this freq (ltx/rfmp_quad_port)"

#endif
