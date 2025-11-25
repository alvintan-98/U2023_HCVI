/*
 * Units used in throughout Kalos RT for representing analog
 * values (volts, amps, seconds, etc)
 */

#ifndef _RT_UNITS_H
#define _RT_UNITS_H

#include <ktypes.h>

/* 
 * handy macros used to scale analog magnitude into runtime standard
 * internal units which are:
 *              V : in uV
 *              I : in nA
 *              R : in ohM
 *              T : in pS
 *				D : in degrees C
 */

/* 
 * Convert REAL to RT value
 *
 * If the following macros are used with constants (i.e. NSEC(100.0))
 * the compiler will do the conversion and there will be no runtime
 * cost. Using variables will cause floating point math to be done
 * at runtime which is discouraged.
 */
#define VOLT(x)      ((VVAL)((x)*1.0e6))
#define MVOLT(x)     ((VVAL)((x)*1.0e3))
#define UVOLT(x)     ((VVAL)(x))

#define AMP(x)       ((IVAL)((x)*1.0e9))
#define MILLIAMP(x)  ((IVAL)((x)*1.0e6))
#define MICROAMP(x)  ((IVAL)((x)*1.0e3))
#define NANOAMP(x)   ((IVAL)(x))

#define SEC(x)       ((TVAL)((x)*1.0e12))
#define MSEC(x)      ((TVAL)((x)*1.0e9))
#define USEC(x)      ((TVAL)((x)*1.0e6))
#define NSEC(x)      ((TVAL)((x)*1.0e3))
#define PSEC(x)      ((TVAL)(x))

#define OHM(x)       ((INT)(x))
#define KOHM(x)      ((INT)((x)*1.0e3))
#define MOHM(x)      ((INT)((x)*1.0e6))

/*
 * LSB weights (and their inverse) for each type of unit
 */
#define VOLT_LSB	 (1.0E-6)
#define AMP_LSB		 (1.0E-9)
#define SEC_LSB		 (1.0E-12)
#define TEMP_LSB     (1.0)
#define OHM_LSB		 (1.0)
#define VOLTI_LSB    (1.0E+6)
#define AMPI_LSB     (1.0E+9)
#define SECI_LSB     (1.0E+12)
#define TEMPI_LSB    (1.0)
#define OHMI_LSB     (1.0)

/* 
 * Convert RT value to REAL.
 */
#define REALVOLT(x)  (x*VOLT_LSB)
#define REALAMP(x)   (x*AMP_LSB)
#define REALSEC(x)   (x*SEC_LSB)
#define REALTEMP(x)  ((double)x)

/*
 * Enumerations for each kind of unit
 */
typedef enum {
	RT_NOUNITS=0,
	RT_VOLTAGE,
	RT_CURRENT,
	RT_TIME,
	RT_TEMPERATURE,
	RT_RESISTANCE,
	RT_NUMUNITTYPES
} RtUnitType;

#endif