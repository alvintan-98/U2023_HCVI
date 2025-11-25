#ifndef	_DEBUG_GOODIES_HXX_
#define	_DEBUG_GOODIES_HXX_

#if !defined (CERR) && defined (USE_ERROR_LOG_FILE)
	class __osterrlog__
	{
		public:
		// setfile close() & open() are not done atomically so be careful w/ MT
		static void		setfile(const char* name)
		{	if (out.rdbuf()->is_open()) { out.close(); }
			out.open(name);
		}
		static ofstream out;
	};
#	define CERR					__osterrlog__::out
#	define SETERRLOGFILE(s)		__osterrlog__::out.setfile((s));
#	define ERRLOGINSTANCE(s)	ofstream __osterrlog__::out((s))
#else
#	ifndef CERR
#		define CERR	cerr
#	endif
#	define SETERRLOGFILE(s)
#	define ERRLOGINSTANCE(s)
#endif

#ifdef	ASSERT
#	undef	ASSERT
#endif
#ifdef	INTERNAL_ERROR
#	undef	INTERNAL_ERROR
#endif

// Assertions use stringize operator so that message displays the condition that failed.
// ASSERT_FAIL_ACTION is what happens when an assert fails or internal error occurs (aside
// from printing a message). If USE_EV_ASSERT is defined then the action is always nothing.
// Otherwise if ASSERT_FAIL_ACTION is undefined and DEBUG is undefined then the action is nothing.
// If ASSERT_FAIL_ACTION is undefined and DEBUG IS defined and TERMINATE_ABORT IS defined then
// the action is abort(), otherwise it is exit(). If ASSERT_FAIL_ACTION was previously defined
// then that action will be used as long as USE_EV_ASSERT is not defined.
#ifdef USE_EV_ASSERT
#	ifdef ASSERT_FAIL_ACTION
#		undef  ASSERT_FAIL_ACTION
#		define ASSERT_FAIL_ACTION(s)		// never terminate even in DEBUG
#	endif
#else
#	ifndef ASSERT_FAIL_ACTION
#		ifdef DEBUG
#			ifdef TERMINATE_ABORT
#				define ASSERT_FAIL_ACTION(s) abort()
#			else
#				define ASSERT_FAIL_ACTION(s) exit(EXIT_FAILURE)
#			endif
#		else
#			define ASSERT_FAIL_ACTION(s)	// if not DEBUG and action is undefined don't terminate
#		endif
#	endif
#endif	// USE_EV_ASSERT

#ifdef	NO_ASSERT
#	define ASSERT(s)
#else
#	define ASSERT(exp)		_Assert_((exp), "(" #exp ")", __FILE__, __LINE__)
#endif	// NO_ASSERT

// DBG_ASSERT is never present in production code
#ifdef DEBUG
#	define DBG_ASSERT(exp)	_Assert_((exp), "(" #exp ")", __FILE__, __LINE__)
#endif

inline void _Assert_(boolean exp, const char* expstr, const char* file, int line)
{
#ifdef USE_EV_ASSERT
	EV_ASSERT3(exp, "Assertion: \"%s\" failed in %s at %d", expstr, file, line);
#	ifdef ASSERT_FAIL_ACTION
	if (!exp) { ASSERT_FAIL_ACTION(expstr); }
#	endif
#else
	if (!exp)
	{	CERR << "\nAssertion: \"" << expstr << "\" failed in " << file << " at " << line << endl;
#	ifdef ASSERT_FAIL_ACTION
		ASSERT_FAIL_ACTION(expstr);
#	endif
	}
#endif // USE_EV_ASSERT
}


#define INTERNAL_ERROR(s)	_Internal_((s), __FILE__, __LINE__) // always available even in production

inline void _Internal_(const char* str, const char* file, int line)
{
#ifdef USE_EV_ASSERT
	EV_ASSERT3(0, "Internal error: \"%s\" in %s at %d", str, file, line);
#else
	CERR << "\nInternal error: \"" << str << "\" in " << file << " at " << line << endl;
#endif // USE_EV_ASSERT
#ifdef ASSERT_FAIL_ACTION
	ASSERT_FAIL_ACTION(str);
#endif
}


// VERIFY is always present even in production code. It returns a boolean: TRUE if exp is TRUE.
// Usage: if (!VERIFY(ptr != NULL)) { return ERROR; } // prints error message if untrue
// If VERIFY_FAIL_ACTION is defined it will happen if exp resolves to FALSE. It would typically
// call a local error logging routine. VERIFY_FAIL_ACTION and any function it covers should be
// defined to take one string parameter: the stringized assertion expression.
// Use VERIFYF to verify that an expression is false. VERIFYT equals VERIFY.
#define VERIFY(exp) 	_VerifyT((exp), "(" #exp ") == TRUE",  __FILE__, __LINE__)
#define VERIFYT(exp) 	_VerifyT((exp), "(" #exp ") == TRUE",  __FILE__, __LINE__)
#define VERIFYF(exp) 	_VerifyF((exp), "(" #exp ") == FALSE", __FILE__, __LINE__)

// The three inline functions exist due to the requirement to return the exp value.
// Despite appearances the overhead is very small: no function calls unless there is
// an error so typically there is just one equal/not-equal to zero test.
inline void _Verify_(boolean exp, const char* expstr, const char* file, int line)
{
#ifdef USE_EV_ASSERT
	EV_ASSERT3(exp, "Verify: \"%s\" failed in %s at %d", expstr, file, line);
#	ifdef VERIFY_FAIL_ACTION
	if (!exp) { VERIFY_FAIL_ACTION(expstr); }
#	endif
#else
	if (!exp)
	{	CERR << "Verify: \"" << expstr << "\" failed in " << file << " at " << line << endl;
#	ifdef VERIFY_FAIL_ACTION
		VERIFY_FAIL_ACTION(expstr);
#	endif
	}
#endif // USE_EV_ASSERT
}

inline boolean _VerifyT(boolean exp, const char* expstr, const char* file, int line)
{
	_Verify_(exp, expstr, file, line);
	return exp;
}

inline boolean _VerifyF(boolean exp, const char* expstr, const char* file, int line)
{
	_Verify_(!exp, expstr, file, line);
	return exp;
}

#ifdef	DEBUG
//	DBG executes statement within ()
#	define DBG(tokens)			tokens
//	Note DBG_MSG macros do NOT use printf format strings; they just send each arg to CERR in order
#	define DBG_MSG(a)			CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << endl
#	define DBG_MSG1(a)			CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << endl
#	define DBG_MSG2(a,b)		CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << endl
#	define DBG_MSG3(a,b,c)		CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << endl
#	define DBG_MSG4(a,b,c,d)	CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << endl
#	define DBG_MSG5(a,b,c,d,e)	CERR << __FILE__ << ":" << __LINE__ << " - " << (a) << (b) << (c) << (d) << (e) << endl
//	DBG_VAL prints out the value of the variable; ex: "xyz=21"
#	define DBG_VAL(var) 		CERR << __FILE__ << ":" << __LINE__ << " - " #var "=" << (var) << endl
#	define DBG_VALX(var) 		CERR << __FILE__ << ":" << __LINE__ << hex << " - " #var "=0x" << (var) << dec << endl
//	DBG_SET unconditionally sets the variable var to the value val
#	define DBG_SET(var,val) 	var = (val)
//	DBG_SET conditionally sets the variable var to the value val only if exp is true
#	define DBG_SETIF(exp,var,val) if ((exp)) var = (val)
#	define LOGENTRY(s) 			CERR << "----- " << (s) << " -----\n"
#else
#	define DBG(tokens)
#	define DBG_MSG(a)
#	define DBG_MSG1(a)
#	define DBG_MSG2(a,b)
#	define DBG_MSG3(a,b,c)
#	define DBG_MSG4(a,b,c,d)
#	define DBG_MSG5(a,b,c,d,e)
#	define DBG_VAL(var)
#	define DBG_SET(var,val)
#	define DBG_SETIF(exp,var,val)
#	define LOGENTRY(s)
#endif // DEBUG


#endif // _DEBUG_GOODIES_HXX_
