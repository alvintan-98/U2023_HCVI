/* rf3g_status.h
 *
 *	- include file defining the structure used to communicate
 *              the status of the rf3g Test Module to the Status Display
 *
 *
 *  Revision history:
 *	98-03-09	pk	measured value returned in volts and dBm
 *	98-02-10	pk	any field processed in pr_rf3g_hw.c as an ENUM type field must be
 *					a 16 bit quantity, not 32 bit
 *      97-07-30   	rice    Created.
 */
#ifndef RF3G_STATUS_H
#define RF3G_STATUS_H

#ifndef RF3G_H
#include "include/rf3g.h"
#endif
#ifndef RF3G_OPCODES_H
#include "include/rf3g_opcodes.h"
#endif
/* RF3G_CONN_STATUS is a shortcut for the status page code; it's data isn't displayed; see RF3G_STATUS definition */


typedef struct
    {
    INT			port	ALIGN_WORD;
    RF3G_GEN_VALS	gen	ALIGN_WORD;
    } RF3G_CONN_STATUS;



/* RF3G_GPIB_STATUS mimics the RF3G_GPIB_PARAMS struct, containing only that info required */


typedef struct
    {
    FLOAT		freq 		ALIGN_WORD;	/* can't display a DOUBLE on status page */
    RF3G_LVL_VALS	gLevel		ALIGN_WORD;
    RF3G_LVL_VALS	gMaxLevel	ALIGN_WORD;
    RF3G_RANGE_TYPE     attenMode       ALIGN_WORD;
    DBM			attenRangeMin	ALIGN_WORD;
    DBM			attenRangeMax	ALIGN_WORD;
    WORD		gen		ALIGN_WORD;
    } RF3G_GPIB_STATUS;



/* RF3G_PORT_STATUS mimics the RF3G_PORT_PARAMS struct, containing only that info required */


typedef struct
    {
    WORD		cType		ALIGN_WORD;	/* RF3G_PORT_CONN_TYPE, but ENUMs are 16 bit thingies in the status page */
    WORD		gen		ALIGN_WORD;	/* RF3G_GEN_VALS, but ENUMs are 16 bit thingies in the status page */
    INT 		port		ALIGN_WORD;	/* obvious */
    FLOAT		freq 		ALIGN_WORD;	/* can't display a DOUBLE on status page */
    RF3G_LVL_VALS	pLevel		ALIGN_WORD;	/* syntax specified port power level (as measured at head) */
    RF3G_LVL_VALS	pMaxLevel	ALIGN_WORD;	/* syntax specified port max power level (controls ranging) */
    WORD		srcAtten	ALIGN_WORD;	/* RF3G_PORT_PARAMS.muxbits, bits 7 -> 4 */
    WORD		srcPwrAmp	ALIGN_WORD;	/* RF3G_PORT_PARAMS.muxbits, bits 7 -> 4 */
    WORD		srcCombiner	ALIGN_WORD;	/* RF3G_PORT_PARAMS.muxBits, bits 7 -> 4 */
    WORD		measAtten1	ALIGN_WORD;	/* RF3G_PORT_STATUS.calFlags.atten1 */
    WORD		measAtten2	ALIGN_WORD;	/* RF3G_PORT_STATUS.calFlags.atten2 */
    WORD		measIfGain	ALIGN_WORD;	/* RF3G_PORT_STATUS.calFlags.ifGain */
    } RF3G_PORT_STATUS;





typedef struct
    {
    WORD		measType		ALIGN_WORD;	/* CW, RATIO etc... 		*/
    WORD		bandWidth		ALIGN_WORD;	/* Resolution Bandwidth 	*/
    WORD		measRange		ALIGN_WORD;	/* RF3G_MEA_PARAMS.calMeasMode 	*/
    FLOAT		measCalFactor		ALIGN_WORD;	/* obvious 			*/
    RF3G_LVL_VALS	measuredVal		ALIGN_WORD;	/* last measured value	(volts)       	*/
    FLOAT		wbifGain		ALIGN_WORD;
    } RF3G_MODE_STATUS;




typedef struct
    {
    LWORD	lines	ALIGN_WORD;
    } RF3G_PM_STATUS;





typedef struct
    {
    FLOAT   measure_range	ALIGN_WORD;
    FLOAT   measure_cal_factor	ALIGN_WORD;
    } RF3G_INT_STATUS;





typedef struct
    {
    RF3G_GPIB_STATUS	gens[RF3G_MAX_GPIB_GENS]		ALIGN_WORD;
    RF3G_CONN_STATUS	portConnects[RF3G_MAX_GPIB_GENS]	ALIGN_WORD;
    RF3G_PORT_STATUS  	ports[RF3G_MAX_GPIB_GENS] 		ALIGN_WORD;	/* Source Port(s) status	*/
    RF3G_MODE_STATUS	mode					ALIGN_WORD;
    RF3G_PM_STATUS   	pm[4] 					ALIGN_WORD;	/* PaceMaker Line(s) status	*/
    RF3G_INT_STATUS  	internal 				ALIGN_WORD;	/* LTX Internal ) status	*/
    RF3G_CAL_VALS	whichCalsLoaded				ALIGN_WORD;	/* Nominals, or actuals		*/
    INT			lastStateLoaded				ALIGN_WORD;	/* carryover from rf02 land	*/
    } RF3G_STATUS;



#define RF3G_STATUS_SIZE sizeof (RF3G_STATUS)

#endif /* RF3G_STATUS_H */
