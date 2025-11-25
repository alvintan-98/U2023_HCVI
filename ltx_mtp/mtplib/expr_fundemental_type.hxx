/*
**             Copyright 1998, LTX Corporation, Westwood, MA
**
** Author: Mike Carney
** expr_fundemental_type.hxx  --  
** 
*/
#ifndef EXPR_FUNDEMENTAL_TYPE_HXX
#define EXPR_FUNDEMENTAL_TYPE_HXX

enum ExprFundementalType
{
   EXPR_REAL = 100,
   /* The physical values (i.e. Volts, seconds, etc. including scalar) */
   EXPR_ANY_REAL,
   /* Intended for TestMethods arguments - indicates that any type of EXPR_REAL
   ** is legal (i.e. EXPR_REAL with a don't care on the units).
   */
   EXPR_RATIO,
   /* percentage, ppm
   ** all ratios are stored normalized to a factor of 1
   ** which one we have is only a display issue and can be determined from
   ** DisplayPref 
   */
   EXPR_EXP_RATIO,
   /* Octave, Decade: these are the exponential ratios
   ** all ratios are stored normalized to a factor of 1
   ** which one we have is only a display issue and can be determined from
   ** DisplayPref
   */
   EXPR_FS_RATIO,
   /* this is %FS*/
   EXPR_DB,
   EXPR_DB_UNKNOWN_REFERENCE,
   /* dBm0, dBm0C, dBm0p, dBrnC0, dBc, dBC
   ** Note that dBm, dBV, dBmV, dBuV (i.e. dB to a known reference) are stored as
   ** Watts and Volts and can be determined from DisplayPref
   */
   EXPR_BOOLEAN,
   EXPR_STRING,
   EXPR_PIN,
   EXPR_ENUM,
   EXPR_INTEGER,
   /* This can be used in FixType(), but will never be the resultant type of an
   ** expr. If the expected type (via FixType() or Change()) is EXPR_INTEGER,
   ** then the resultant type must be an EXPR_REAL and the units must be NULL
   ** (i.e. a scalar). There will then be a RUN-TIME check to ensure the value
   ** has no fractional component.
   */
   EXPR_UNSIGNED,
   /* This also will never be a type that results from parse. It can be used in 
    * FixType(), typically when specified as method argument types, or as the 
    * result of a function in the function table.
    */
   EXPR_PAT_LABEL,
   EXPR_ARRAY,
   EXPR_SHMPTR,
   /* To be used only by WACO - not to be used by the device engineer.  */

   EXPR_OBJECT_REF,
   /* This type is a reference to a BaseSymbol by name */
   
   EXPR_ANY_OBJECT_REF,
   /* This type is also reference to a BaseSymbol that like EXPR_ANY_REAL is allowed
      to change its ev_type */
   
   EXPR_NONE,
   EXPR_ANY,
   /* Indicates any type is legal */

   EXPR_OUTPUT_REF,
   EXPR_ANY_OUTPUT_REF,
   /* These are used to indicate an SV stored in a Cache in the SV library which is
    * substituted in the ExprToBasicVar and BasicVarToOutputExpr functions */

   /* this is the basic type of the hidden.  Not part of the real expression.
    * If the type is this, it will not be evaluated at all.
    */
   EXPR_BASIC_CPLUSPLUS,
   /* these 2 types are structure type for testing the parametric and functional
   ** test.  Not part of the real expression.  If the type is these, it will not
   ** be evaluated at all.  Created so that EV_MidParam can be used with
   ** structure parameter and not just regular parameter. */
   EXPR_PARAMETRIC_TEST,
   EXPR_FUNCTIONAL_TEST,

   EXPR_ILLEGAL_TYPE
   /* Only used to indicate an illegal condition. */
};

/*
** Local Variables:
** c-file-style: "envision"
** End:
*/
#endif

