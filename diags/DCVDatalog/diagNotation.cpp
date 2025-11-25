// The DiagNotation class is used to print the genericDlog datalog columns.
//
// DiagNotation is a subset of Engineering notation,
// but restricted to the most common multipliers, m, u, n, p and K, M, G
//
// Smaller (f,a = fempto, atto) and larger (T,P = Tera,Peta) units
// are not commonly used, and should not be added arbitrarily to this code
// unless a diag limit can someday be meaningfully be stated in those units.
//
// Values smaller than "pico" (e.g. 1.3 fV)
// will display in "pico" (e.g. 0.001300 pV)
// Values larger than "Giga" (e.g. 2.5004 GV)
// will display in "Giga" (e.g. 2500.4 GV)
// Extremely large values will display
// in scientific notation, (e.g. 3.7e+39)
// Extremely small non-zero values will display as zero,
// within the scaling, width, and precision constraints, e.g. 0.000000 mV
//
// The DiagNotation class computes the ascii representation in 2 parts,
// The first part is all numbers, e.g.  "  -2.500012" or "   -3.7E+33".
// The second part is the scale character(e.g. "m" or "")
//
// Note that the scale factor is an enumerated input,
// but auto-scaling is an option.
//
// Unitless values are not scaled, to avoid ambiguous output
// such as 2.503 m (is that 2.503 meters? or 0.002503 apples?)
//
// There are 2 "width" controls available for the numeric part of the output.
// "width" sets the overall width,
// and "precision" sets the number of digits after the decimal place.
//
// Example: for a total width of 15,
// and 4 digits or precision (= digits after the decimal place),
// value -109876543210.123456789 Volts will display differently
// based on the scale factor, as follows:
//
//   Scale
//   DLOG_SCALE_GIGA   "      -109.8765" "GV"
//   DLOG_SCALE_MEGA   "   -109876.5432" "MV"
//   DLOG_SCALE_KILO   "-109876543.2101" "KV"
//   DLOG_SCALE_NONE   "  -109.8765e+09" "V"
//   DLOG_SCALE_MILLI  "  -109.8765e+12" "mV"
//   DLOG_SCALE_MICRO  "  -109.8765e+15" "uV"
//   DLOG_SCALE_NANO   "  -109.8765e+18" "nV"
//   DLOG_SCALE_PICO   "  -109.8765e+21" "pV"
//
// You would not ask to scale 109 GV as nano-Volts, so if
// you see that output, (-109.8765e+18 nV) there is an error.
//
// Autoscaling will select a scale which puts 1 to 3 digits
// in front of the decimal place, e.g.
//   DLOG_SCALE_AUTO   "      -109.8765" "GV"
//
// It is critical for DCV::GenericDlog,
// that a scale input (other than "AUTO") must never be ignored,
// so that the scale and Units are identical for all values.
//
// It is the goal for all datalog values to be scaled identically,
// within the line,
//    Actual=0.000020 mV Target=0.000000 mV Lower=-2.225000 mV Upper=2.225000 mV
// Or even to omit the redundant scale and units,
//    Actual=0.000020    Target=0.000000    Lower=-2.225000    Upper=2.225000 mV
// Instead of
//    Actual=20.00000 nV Target=0.000000 V  Lower=-2.225000 mV Upper=2.225000 mV
//
//
// Absolute values that are small relative to the scale, will have leading zeros.
// Here are some examples, when the limits are in "mV" (using default precision=6)
//  0.000020 mV   represents 19500 to 20499 pV
//  0.000001 mV   represents   500 to  1499 pV
//  0.000000 mV   represents  -499 to   499 pV
//
// Large (absolute) values that do not fit within the space constraints,
// after using all of the available width,
// will be truncated by reducing the precision.
// Given the default width (11) and precision (6),
// the worst case truncation for negative numbers is 4 significant digits:
//    "-109.8e+312" (precision reduced from 6 to 1)
// or "-1.098e+315" (precision reduced from 6 to 3)
// and the worst case truncation for positive numbers is 5 significant digits:
//    "109.81e+312" (precision reduced from 6 to 2)
// or "1.0981e+315" (precision reduced from 6 to 4)

#include "diagNotation.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>             // for INT_MAX
#include <math.h>               // for fabs(), pow(), and signbit()
#include <float.h>              // for DBL_EPSILON
#include <ctype.h>              // for isdigit()

#ifdef    WIN32
#define isnan         _isnan
#define snprintf      _snprintf
#define isfinite(x) ( _finite(x) && !isnan(x) )
#endif /* WIN32 */

using namespace DCV;

struct scale_lookup {
	DLOG_SCALE_ENUM       scal;
	const char           *prefix;
	double                multiplier;
};

static scale_lookup scaling_table[] =
{
	// This lookup table must be in order of the multiplier.
	// There must be no entry for "AUTO"
	//     scal         prefix   multiplier
	//----------------  ------   ----------
	{ DLOG_SCALE_PICO,   "p",     1e-12 },
	{ DLOG_SCALE_NANO,   "n",     1e-09 },
	{ DLOG_SCALE_MICRO,  "u",     1e-06 },
	{ DLOG_SCALE_MILLI,  "m",     1e-03 },
	{ DLOG_SCALE_NONE,   "",        1.0 },
	{ DLOG_SCALE_KILO,   "K",     1e+03 },
	{ DLOG_SCALE_MEGA,   "M",     1e+06 },
	{ DLOG_SCALE_GIGA,   "G",     1e+09 }
};

// Concatenates strings, where one or both may be NULL or empty("").
// Never returns NULL.
//
// For convenience, s1 is allowed to be a pointer to the output buffer,
// in which case s2 is simply appended to it.
//
// Algorithm:
// * If one is NULL or empty:
//     Returns a pointer to the other one (not copied to the buffer).
//     (saves heap space by not making a redundant copy)
// * If both are NULL:
//     Returns a pointer to an empty string "" (in the buffer)
// * If both are non-empty:
//    * And s1 is a pointer to the output buffer:
//      Concatenates the delimiter and s2 onto the buffer,
//      Returns a pointer to the buffer "s1:s2".
//    * Otherwise:
//      Copies the 2 strings s1 and s2 into the buffer,
//      separated by a delimiter (default ":");
//      Returns a pointer to the buffer "s1:s2".
//
const char *DiagNotation::concatenateStrings(
	char       *buf,
	size_t      bufLen,
	const char *s1,
	const char *s2,
	const char *delimiter)
{
	if (s1 && s2 && *s1 && *s2)
	{
		// Both are non-empty
		delimiter = (delimiter) ? delimiter : ":";
		if (s1 == buf) {
			size_t s1_len = strlen(s1);
			// Got enough room?
			if (s1_len < (bufLen-1)) {
				// Append s2 onto the buffer
				char   *bufEnd  = buf + s1_len; // Point to null terminator
				size_t  bufLeft = bufLen - s1_len;
				snprintf(bufEnd, bufLeft, "%s%s", delimiter, s2);
			}
		}
		else {
			// Copy s1 : s2 into the buffer
			snprintf(buf, bufLen, "%s%s%s", s1, delimiter, s2);
		}
		return buf;
	}
	if (s1 && *s1) {
		// s2 is NULL or empty ""; s1 is a non-empty "string"
		// s1 could be a pointer to the (unchanged) buffer
		return s1;
	}
	if (s2) {
		// s1 is NULL or ""; s2 is either (empty "" or non-empty "string")
		return s2;
	}
	// Both are NULL
	buf[0] = '\0';
	return buf;

} // end concatenateStrings()


////////////////////////////////////////////////////////////
// roundDoubleToLL()
//   Rounds to the nearest long long
//   e.g. -0.50001 returns -1 == 0xffffffffffffffff
//        -0.50000 returns -1
//        -0.49999 returns  0
//         0.49999 returns  0
//         0.50000 returns  1
//         0.50001 returns  1
//
//   This will be required for integers with more than 32 bits, eg. HEX64.
//   Used when converting DLog(double, U_INT) to Dlog(int, U_INT),
//   likewise for HEX16, HEX32
//   Algorithm:
//     Call llround()
//   Special case: TR_NO_FLOAT returns TR_NO_INT
//
long long DiagNotation::roundDoubleToLL(double val, DLOG_UNIT_ENUM unitEnum)
{
	// (2) Convert TR_NO_FLOAT to TR_NO_INT for SPR 119613
	if ((val == TR_NO_FLOAT) || !isfinite(val) || isnan(val)) {
		return TR_NO_INT;
	}

	return llround(val);

} // end roundDoubleToLL()


////////////////////////////////////////////////////////////
// roundDoubleToULL()
//   Rounds to the nearest unsigned long long, then masks to fit the unitEnum
//   e.g. -0.50001 returns -1 == 0xffffffff (HEX32) or 0x0000ffff (HEX16)
//        -0.50000 returns -1
//        -0.49999 returns  0
//         0.49999 returns  0
//         0.50000 returns  1
//         0.50001 returns  1
//
//   This is used when logging DLog(double) as HEX16 or HEX32.
//   Algorithm:
//     Call llround()
//     Strip off the extended sign bits
//   Special case: TR_NO_FLOAT returns TR_NO_INT
//
unsigned long long DiagNotation::roundDoubleToULL(double val, DLOG_UNIT_ENUM unitEnum)
{
	// (2) Convert TR_NO_FLOAT to TR_NO_INT for SPR 119613
	if ((val == TR_NO_FLOAT) || !isfinite(val) || isnan(val)) {
		return TR_NO_INT;
	}

	unsigned long long ll_val = llround(val);
	if (unitEnum == DLOG_UNIT_HEX16) {
		unsigned long long ll_mask(0xffffffffffff0000ll);
		if ((ll_val & ll_mask) == ll_mask) {
			ll_val &= ~ll_mask;
		}
	}

	unsigned long long ll_mask(0xffffffff00000000ll);
	if ((ll_val & ll_mask) == ll_mask) {
		ll_val &= ~ll_mask;
	}

	return ll_val;

} // end roundDoubleToULL()


////////////////////////////////////////////////////////////
// roundDoubleToInt()
//   Rounds to the nearest integer
//   e.g. -0.50001 returns -1,
//        -0.49999 returns  0
//         0.49999 returns  0
//         0.50001 returns  1
//
//   Used when converting DLog(double, U_INT) to Dlog(int, U_INT)
//   Algorithm:
//     Call llround()
//     Limit the value to fit into a 32-bit int.
//   Special case: TR_NO_FLOAT returns TR_NO_INT
//
long long DiagNotation::roundDoubleToInt(double val, DLOG_UNIT_ENUM unitEnum)
{
	// (2) Convert TR_NO_FLOAT to TR_NO_INT for SPR 119613
	if ((val == TR_NO_FLOAT) || !isfinite(val)) {
		return TR_NO_INT;
	}

	// Restrict the value to fit within 32-bits
	if ((unitEnum == DLOG_UNIT_HEX16) ||
		(unitEnum == DLOG_UNIT_HEX32))
	{
		unsigned long long ull_val = roundDoubleToULL(val, unitEnum);
		if (ull_val > UINT_MAX) {
			return UINT_MAX;
		}
		return ull_val;
	}

	// Must be DLOG_UNIT_INT
	long long ll_val = llround(val);
	if (ll_val < INT_MIN) {
		return INT_MIN;
	}
	if (ll_val > INT_MAX) {
		return INT_MAX;
	}

	return ll_val;

} // end roundDoubleToInt()


// StiUnit_to_DlogUnit()
//   Converts the STI_UNITS enum into the DCV::DLOG_UNIT_ENUM
// See comments in /vobs/diags/include/DcvTypedefs.h for behavior.

DLOG_UNIT_ENUM DiagNotation::StiUnit_to_DlogUnit(STI_UNITS u)
{
   switch (u)
   {
      // Volts, Amps, Watts, Farads, Henrys, Ohms
      case U_V:     case U_TV:    case U_GV:    case U_MV:    case U_kV:
      case U_mV:    case U_uV:    case U_nV:    case U_pV:    case U_fV:    return DLOG_UNIT_VOLT;

      case U_A:     case U_TA:    case U_GA:    case U_MA:    case U_kA:
      case U_mA:    case U_uA:    case U_nA:    case U_pA:    case U_fA:    return DLOG_UNIT_AMP;

      case U_W:     case U_TW:    case U_GW:    case U_MW:    case U_kW:
      case U_mW:    case U_uW:    case U_nW:    case U_pW:    case U_fW:    return DLOG_UNIT_WATT;

      case U_F:     case U_TF:    case U_GF:    case U_MF:    case U_kF:
      case U_mF:    case U_uF:    case U_nF:    case U_pF:    case U_fF:    return DLOG_UNIT_FARAD;

      case U_H:     case U_TH:    case U_GH:    case U_MH:    case U_kH:
      case U_mH:    case U_uH:    case U_nH:    case U_pH:    case U_fH:    return DLOG_UNIT_HENRY;

      case U_Ohms:  case U_TOhms: case U_GOhms: case U_MOhms: case U_kOhms:
      case U_mOhms: case U_uOhms: case U_nOhms: case U_pOhms: case U_fOhms: return DLOG_UNIT_OHM;

      case U_Hz:    case U_THz:   case U_GHz:   case U_MHz:   case U_kHz:
      case U_mHz:   case U_uHz:   case U_nHz:   case U_pHz:   case U_fHz:   return DLOG_UNIT_HZ;

      // minutes, seconds
      case U_min:
      case U_s:
      case U_ms:    case U_us:    case U_ns:    case U_ps:    case U_fs:    return DLOG_UNIT_SEC;

      // meters (no conversion; just drop the units)
      case U_m: case U_mm: case U_cm:
                        return DLOG_UNIT_NONE;

      case U_Siemens:   return DLOG_UNIT_SIEMENS;
      case U_PERCENT:   return DLOG_UNIT_PERCENT;

      // SPR 131372 - Added comment to document the intentional non-support of these enum's.
      // These enum conversions have never been needed and should not be added,
      // because we are phasing out StiUnits in favor of DLOG_UNIT_ENUM.
      // Use the replacement method genericDlog->Dlog() which accepts DLOG_UNIT_ENUM.
	  // Uncommenting out units below for support of Rf16 legacy port to Unison which uses the StiUnits as will other legacy ports to Unison
      case U_ppm:    return DLOG_UNIT_PPM;
      case U_dB:     return DLOG_UNIT_DB;
      case U_dBm:    return DLOG_UNIT_DBM;
      case U_dBc:    return DLOG_UNIT_DBC;

      case U_deg_C:     return DLOG_UNIT_DEGREE;
      case U_deg_F:     return DLOG_UNIT_DEGREE; // Not distinguishing F vs. C
      case U_NULL:      return DLOG_UNIT_NONE;
      case U_INT:       return DLOG_UNIT_INT;
      case U_BOOL:      return DLOG_UNIT_BOOL;
      case U_HEX16:     return DLOG_UNIT_HEX16;
      case U_HEX32:     return DLOG_UNIT_HEX32;
   }

   // SPR 131372
   // The other StiUnits enum's are not used by diagnostics;
   // and new diags should use the new Dlog(), which accepts DLOG_UNIT_ENUM.
   // This message catches any obsolete StiUnits that might have slipped by.
   fprintf(stderr, "Diagnostic error: unsupported StiUnit enum (%d)\n", u);
   return DLOG_UNIT_NONE;

} // end StiUnit_to_DlogUnit()


// Compute the lowest Engineering scale (p,n,u,m, ,K,M,G) to represent
// the value with 1 to 3 digits before the decimal place, e.g.
//   0.100123456 returns MILLI ( 100.123456 mV)
//   0.010012345 returns MILLI (  10.012345 mV)
//   0.001001234 returns MILLI (   1.001234 mV)
//   0.000100123 returns MICRO ( 100.123000 uV)

DLOG_SCALE_ENUM DiagNotation::Autoscale(double value)
{
	// maxPrint avoids printing 4 digits before the decimal place (1000.000)
	// for values that are approximately 999.999999999999
	// The value is chosen empirically, change it as needed.
	double maxPrint = 1000.0 - 1e-12;
	int numScales = (sizeof(scaling_table) / sizeof(scaling_table[0]));
	scale_lookup *lookup = scaling_table;
	// Start at i=1 to end the loop one element early
	if (value < 1e-24) {
		// Print zero as "0.0", not as "0.0 pV"
		return DLOG_SCALE_NONE;
	}
	for (int i = 1; i < numScales; i++, lookup++)
	{
		double mult = lookup->multiplier;
		double testVal = fabs(value) / mult;
		if (testVal < maxPrint) {
			break;
		}
	}
	return lookup->scal;
}

// Get the multiplier for the specified scale (e.g. for MILLI it returns 1e-3)
double DiagNotation::getMultiplier(DLOG_SCALE_ENUM scal)
{
	int numScales = (sizeof(scaling_table) / sizeof(scaling_table[0]));
	scale_lookup *lookup = scaling_table;
	for (int i = 0; i < numScales; i++, lookup++)
	{
		if (scal == lookup->scal) {
			return lookup->multiplier;
		}
	}
	return 1.0; // can't get here
}

// Get the string represention of the units field (e.g. "V", "mV", "Krpm")
const char *DiagNotation::getScaledUnits(DLOG_SCALE_ENUM scal, DLOG_UNIT_ENUM unitEnum)
{
	int numScales = (sizeof(scaling_table) / sizeof(scaling_table[0]));
	scale_lookup *lookup = scaling_table;
	const char *prefix = ""; // for AUTO (which is not and does not belong in the table)
	for (int i = 0; i < numScales; i++, lookup++)
	{
		if (scal == lookup->scal) {
			prefix = lookup->prefix;
			break;
		}
	}

	const char *units = getDlogUnitString(unitEnum);

	static char buf[80];
	snprintf(buf, sizeof(buf), "%s%s", prefix, units ? units : "");

	return buf;
}

// Returns the String to be used as the units field ("A", "V", etc.)
const char *DiagNotation::getDlogUnitString(DLOG_UNIT_ENUM unitEnum)
{
	switch (unitEnum) {
		case DLOG_UNIT_NONE:     return("");
		case DLOG_UNIT_AMP:      return("A");
		case DLOG_UNIT_VOLT:     return("V");
		case DLOG_UNIT_WATT:     return("W");
		case DLOG_UNIT_SEC:      return("Sec");
		case DLOG_UNIT_SIEMENS:  return("Sie");
		case DLOG_UNIT_HZ:       return("Hz");
		case DLOG_UNIT_DBM:      return("dBm");
		case DLOG_UNIT_DB:       return("dB");
		case DLOG_UNIT_DBC:      return("dBc");
		case DLOG_UNIT_DBV:      return("dBv");
		case DLOG_UNIT_OHM:      return("Ohm");
		case DLOG_UNIT_FARAD:    return("F");
		case DLOG_UNIT_HENRY:    return("H");
		case DLOG_UNIT_DEGREE:   return("Deg");
		case DLOG_UNIT_RPM:      return("rpm");
		case DLOG_UNIT_PPM:      return("ppm");
		case DLOG_UNIT_PERCENT:  return("%");
		case DLOG_UNIT_HEX16:    return("");
		case DLOG_UNIT_HEX32:    return("");
		case DLOG_UNIT_INT:      return("");
		case DLOG_UNIT_BOOL:     return("");
		case DLOG_UNIT_VP:       return("Vp");
		case DLOG_UNIT_VPP:      return("Vpp");
		case DLOG_UNIT_VRMS:     return("Vrms");
		case DLOG_UNIT_VPV:      return("V/V");
		case DLOG_UNIT_VPUS:     return("V/uS");
		case DLOG_UNIT_VPR:      return("V/r");
		case DLOG_UNIT_VPRHZ:    return("V/rhz");
		case DLOG_UNIT_RAD:      return("rad");
		case DLOG_UNIT_GAIN:     return("Gain");
		case DLOG_UNIT_PPMC:     return("ppmC");
	}
	static char enumError[40];
	snprintf(enumError, sizeof(enumError), "<bad DLOG_UNIT_ENUM:%d>", unitEnum);
	return enumError;

} // end DiagNotation::getDlogUnitString()


// formatDouble prepares the numeric part of the datalog representation.
// For example, the diag would pass a value of 0.0000011,
// scale DLOG_SCALE_MICRO, and unit DLOG_UNIT_SEC to genericDlog::DLog()
//
// genericDlog would multiply the value * 1e6, and pass it into
// this method as a double(-1.1), width 11, and precision 6.
// This function will return "  -1.100000"
//
// genericDlog should call getScaledUnits() for the "uSec" part of the output.

const char *DiagNotation::formatDouble(char *buf, size_t bufLen, double val, int width, int precision)
{
	char theSign = signbit(val) ? '-' : ' ';
	if (isnan(val)) {
		snprintf(buf, bufLen, "%c%s", theSign, "nan"); // nan or -nan
		return buf;
	}

	if (!finite(val)) {
		snprintf(buf, bufLen, "%c%s", theSign, "inf"); // inf or -inf
		return buf;
	}

	if (val == TR_NO_FLOAT) {
		snprintf(buf, bufLen, "%*s", width, (width < 4) ? "" : "none");
		return buf;
	}

	// Put the format into a temporary string for the debugger
	char fmt[22];
	snprintf(fmt, sizeof(fmt), "%%%u.%df", width, precision);
//	printf("fmt=%s ", fmt);

	// Limiting the string length using "width" truncates the string,
	// which is incorrect for values with more than "width" digits
	// before the decimal point.  For example,
	// the output of the following is '12345678901', which is way wrong
	//   snprintf(buf, 12, "%12.6f", 1234567890123.123456780);
	//   printf("bad='%s'", buf);

	// The caller should use an extra-wide string, to check for overflow
	snprintf(buf, bufLen, fmt, val);
	size_t t = strlen(buf);
//	printf("1st='%*.*s|%s' (t=%d/%d)", width, width, buf, buf+width, t, width+precision);

	// The snprintf() output may be wider than desired.
	// Check if there is enough room to fit the decimal plus one digit
	// e.g. 1234567890.1
	char *dot_loc = strchr(buf, '.');
	size_t len_to_dot = dot_loc ? (dot_loc - buf) : bufLen;

	if (len_to_dot < width)
	{
		if ((len_to_dot+1u) == width)
		{
			// Special case; remove a trailing "."
			// Prepend a leading space to keep it aligned.
			memmove(buf+1, buf, width-1);
			buf[0] = ' ';
		}
		buf[width] = '\0';
//		printf(" 3rd='%s'", buf);
		return buf;
	}

	if (!dot_loc || (len_to_dot > width))
	{
		// No dot? string is too long? Use exponential notation.
		// Decrease the digits after the decimal until it fits.
		for (int prec = width; (t > width) && prec; prec--)
		{
			snprintf(buf, bufLen, "%.*e", prec, val);
			t = strlen(buf);
		}
//		printf(" 4th='%s'", buf);
		return buf;
	}

	// Truncate the LSB's, for values similar to these,
	// which are within "precision" powers of magniture higher than 999.9 G.
	// For these values, exponential notation is not needed.
	// Specifically, it cuts off at the | marker. (these values are all in GV)
	//   -1111.11111|1
	//   -11111.1111|11
	//   -111111.111|111
	//   -1111111.11|1111
	//   -11111111.1|11111
	buf[width] = '\0';
	return buf;

} // end DiagNotation::formatDouble()


// formatInteger()
//   Prepares the numeric part of the datalog representation, for integers
//
// Parameters:
//   buf, bufLen : a place to store the output.
//                 The caller should provide extra space,
//                 in case the output will not fit within the requested width.
//
//   dbl_val     : the value to be represented.
//
//   unitEnum    : DLOG_UNIT_INT, DLOG_UNIT_HEX16, or DLOG_UNIT_HEX32
//
//   width       : the suggested output width.
//                 the actual width can be anywhere from 1 to 20 characters (-2^63)
//                 depending on the input value and unitEnum.
//
// In case the actual width is shorter than requested, the caller should pad the output
// to fill the column width.
//
#ifdef    FUTURE_CONSIDERATIONS
// Future considerations (to support more than 32 bit integers):
// ------------------------------------------------------------
// Double values that would fit (after rounding) into a 32-bit integer
// will always fit into the standard, 11-bit datalog field,
// but larger values may not.
//
// In case it is longer, the caller should provide a long-enough buffer (at least 20 chars),
// and should not truncate it, to prevent loss of information.
// This will occur for values which are:
//   - UNIT_INT       > 99999999999 (11 digits) or < -9999999999 (10 digits with sign)
//   - HEX16 or HEX32 > 0xFFFFFFFFF (9 digits)
//
// Ridiculously large values will also cause the genericDlog column widths to be exceeded,
// messing up the nice straight columns. (if it happens, write an SPR).
#endif /* FUTURE_CONSIDERATIONS */
//
// Theoretically, DLOG_UNIT_BOOL is also an integer,
// but it does not use this function, because it doesn't print any values.

const char *DiagNotation::formatInteger(
	char                 *buf,
	size_t                bufLen,
	double                dbl_val,
	DLOG_UNIT_ENUM        unitEnum,
	int                   width)
{
	// First create the string representation in its minimum width,
	// then add spaces on the left as padding, to fit the width.
	//
	// The passed-in width should be at least:
	// 11 to represent DLOG_UNIT_INT   (-2147483648)
	//  6 to represent DLOG_UNIT_HEX16 (0xffff)
	// 10 to represent DLOG_UNIT_HEX32 (0xffffffff)
#ifdef    FUTURE_CONSIDERATIONS
	// 11 to represent DLOG_UNIT_HEX44 (fffffffffff)
	// 18 to represent DLOG_UNIT_HEX64 (0xffffffffffffffff) - (not implemented)
#endif /* FUTURE_CONSIDERATIONS */
	//

	char theSign = signbit(dbl_val) ? '-' : ' ';
	if (isnan(dbl_val)) {
		snprintf(buf, bufLen, "%c%s", theSign, "nan"); // nan or -nan
		return buf;
	}

	if (!finite(dbl_val)) {
		snprintf(buf, bufLen, "%c%s", theSign, "inf"); // inf or -inf
		return buf;
	}

	if (dbl_val == TR_NO_FLOAT) {
		snprintf(buf, bufLen, "%*s", width, (width < 4) ? "" : "none");
		return buf;
	}

	if (dbl_val == TR_NO_INT) {
		snprintf(buf, bufLen, "%*s", width, (width < 4) ? "" : "none");
		return buf;
	}

	long long ll_val = roundDoubleToLL(dbl_val, unitEnum);

	// Zero always prints as 0 (not 0x0000, 0x00000000, or 0x000000000)
	if ((unitEnum == DLOG_UNIT_INT) || (ll_val == 0))
	{
		if ((dbl_val > INT_MAX) || (dbl_val < INT_MIN)) {
			return formatDouble(buf, bufLen, dbl_val, width, 1);
		}
		snprintf(buf, bufLen, "%*lli", width, ll_val);
		return buf;
	}

	if ((ll_val > (static_cast<long long>( UINT_MAX)+1)) ||
		(ll_val < (static_cast<long long>(-UINT_MAX)-1)))
	{
		// too large to print as an 8-digit hex value; print as a double
		return formatDouble(buf, bufLen, dbl_val, width, 1);
	}

	if (unitEnum == DLOG_UNIT_HEX16) {
		snprintf(buf, bufLen, "0x%04llx", ll_val);
		return buf;
	}

	// else it must be HEX32
	// if (unitEnum == DLOG_UNIT_HEX32)
	{
		snprintf(buf, bufLen, "0x%08llx", ll_val);
		return buf;
	}

} // end DiagNotation::formatInteger()

