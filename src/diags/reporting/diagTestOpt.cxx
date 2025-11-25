
#include <diagTestOpt.hxx>

dcvTestOpt::dcvTestOpt( const char *Name )
{
    Option = NULL;
    OptName = NULL;
    if ( Name == NULL )
        return;
    OptName = new char [ strlen(Name) + 1 ];
    strcpy( OptName , Name );
    EVO_Option *TestOpt;
    if (TR_SymbolExists( OptName ) )
        {
            TestOpt = (EVO_Option *)TR_FindSymbol( OptName );
            Option = TestOpt->GetContent();
        }
}

// enum ExprFundementalType {
// 	EXPR_REAL = 100,	/* The physical values (i.e. Volts, seconds, etc.
// 						including scalar) */
// 	EXPR_ANY_REAL,		/* Intended for TestMethods arguments - indicates that
// 					any type of EXPR_REAL is legal (i.e. EXPR_REAL
// 					with a don't care on the units). */
// 	EXPR_RATIO,		/* percentage (dB? ppm?) */
// 	EXPR_BOOLEAN,
// 	EXPR_STRING,
// 	EXPR_PIN,
// 	EXPR_ENUM,
// 	EXPR_INTEGER,		/* This can be used in FixType(), but will
// 					never be the resultant type of an expr.
// 					If the expected type (via FixType() or
// 					Change()) is EXPR_INTEGER, then the
// 					resultant type must be an EXPR_REAL and
// 					the units must be NULL (i.e. a scalar).
// 					There will then be a RUN-TIME check to
// 					ensure the value has no fractional
// 					component. */
// 	EXPR_PAT_LABEL,
// 	EXPR_COLOR,
// 	EXPR_SHMPTR,		/* To be used only by WACO - not to be used
// 					by the device engineer. */
// 	EXPR_NONE,
// 	EXPR_ANY,		/* Indicates any type is legal */
// 	EXPR_ILLEGAL_TYPE	/* Only used to indicate an illegal condition. */
// };

dcvTestOpt::~dcvTestOpt()
{
    Option = NULL;
    if ( OptName )
        {
            memset( OptName, (char)0, strlen( OptName ));
            delete OptName;
            OptName = NULL;
        }
}

boolean dcvTestOpt::Boolean( const char* file , const int line )
{
    ExprFundementalType Type = Option->GetFundementalType();
    if ( Type != EXPR_BOOLEAN )
        {
            char Warning[256];
	    	snprintf(Warning, sizeof(Warning), "%s%s%s%s%s",
                "Derererencing Test Option ",
                OptName,
                " as Boolean when Option is not Type Boolean in ",
                evc_RunTime::GetTestObjectName(),
                ", Returning TRUE !!!!!");
            tr_error_handler(ERR_ADVISORY, DIAG_TEST_OPT , TR, "ERROR_1_STR", 0, file, line, Warning );
            return ( TRUE );
        }
    if ( Option->GetIntValue() )
	return ( TRUE );
    return( FALSE );
}


boolean dcvTestOpt::Exist()
{
    if ( Option == NULL )
	return( FALSE );
    return( TRUE );
}
