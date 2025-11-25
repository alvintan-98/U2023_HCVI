/* units.h -- units definitions
 *  Copyright (c) 1991 Credence Systems Corp.
 */

/*
#define IGNORECASE
*/

#define POWERUNITS	/* enables code to compute roots of units */

#define U_SAME	1		/* combine units which must be the same
				 * (check for units conflict)
				 */
#define U_MULT	2		/* combine units using multiplication rules */
#define U_DIV	3		/* combine units using division rules */
#define U_LOG   4		/* produce log(units) (usually empty string) */
#define U_EXP   5		/* produce exp(units) (usually empty string) */
#define U_SQR   6		/* produce sqr(units) (usually empty string) */
#define U_PWR   7		/* produce power(units) (usually empty str) */
#define U_RECT  8		/* produce rectangular-polar(units) */
#define U_POLAR 9		/* produce polar-rectangular(units) */
#define U_CONV 10
#define U_CORR 11
#define U_TIME_FREQ 12		/* change units from time to frequency domain */
#define U_FREQ_TIME 13		/* change units from frequency to time domain */
#define U_DECIMATE  14		/* decimation */
#define U_INTERP    15		/* interpolation */
#define U_DIFFERENTIATE  16	/* differentiation */
#define U_INTEGRATE      17	/* integration */
#define U_CPX_SAME       18	/* complex addition and subtraction */
#define U_CPX_MULT       19	/* complex multiplication */
#define U_CPX_DIV        20	/* complex division */
#define U_TAPER          21	/* taper */

/* it is assumed that each unit is of the form "[a-zA-Z]* "
 * (note the trailing space char).
 * Units strings look like: "Volts Seconds / Watt ?"
 *
 * the formal specification for a unit string is:
 *
 *  <unitstr > [<unitstr >..]  ["/ " <unitstr > ] [<unitstr >..]  ['?'] '\0'
 * or:
 *  '\0'
 *
 * where,
 *
 *	<unitstr > = "[a-zA-Z_]* " || "[1%$#'"] "
 */

#define validunitchar(x) (isalpha(x) || (x)=='_')
#define sunchar(x) ((x)=='%' || (x)=='$' || (x)=='#' || (x)== '\'' || (x)=='"')
#define questionable(x) (str_match(x,QUEST_STR,1) != (char *) NULL)

#define EPSILON		0.0005	/* closest a number has to be to integer in
				 * order for it to be "nearly-an-integer"
				 * see nearly_int().
				 */
#define MAXUNITSIZE      15	/* size of the maximum unit */
#define MAXROOT	         10	/* max # of groups to attempt to group
				 * units into.  this is the maximum
				 * root of power units will understand.
				 * see group_units().
				 */

#define HERTZ_STR	"Hz "
#define SECONDS_STR	"Sec "
#define GRAD_STR	"Grad "
#define DEG_STR		"Deg "
#define RAD_STR		""

#define QUEST_STR 	 "?"	/* indicates units that should match didn't */
#define DIV_STR          "/ "	/* divides units numerator from denominator */
#define NULLU_STR	 "1 "	/* numerator used if not defined and
				 * denominator is defined.
				 */
#define UNITS_SEP_CHR    ' '	/* separates units from eachother */
#define DIV_CHR          '/'	/* first char in DIV_STR */
#define QUEST_CHR 	 '?'	/* first char in QUEST_STR */
#define NULLU_CHR        '1'	/* first char in NULLU_STR */

