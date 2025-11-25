//-----------------------------------------------------------------------------
/*
 * (c) Copyright 2003 Credence Systems Corporation, Inc.
 * This computer program includes Confidential, Proprietary Information
 * and is a trade secret of Credence Systems Corporation. All use, disclosure, and/or
 * reproduction is prohibited unless authorized in writing by an officer
 * of Credence Systems Corporation. All Rights Reserved.
*/
//-----------------------------------------------------------------------------

#ifndef _ERROR_H_
#define _ERROR_H_

extern void PrintError(const char *description, const char *error,
                       const char *detail);

//! Handy macro to catch exceptions that can be thrown by a CAP or Orion API function
#define CATCH_TESTER_EXCEPTIONS(description) \
	catch(Sapphire::lib::error::Basic& err) \
	{ \
		PrintError(description, "XTOS runtime error", err.msg); \
	} \
	catch(Sapphire::lib::error::Fatal& err) \
	{ \
		PrintError(description, "XTOS runtime error", err.msg); \
	} \
	catch(CORBA::SystemException&) \
	{ \
		PrintError(description, "CORBA system exception occurred", NULL); \
	} \
	catch(CORBA::Exception&) \
	{ \
		PrintError(description, "CORBA user exception occurred", NULL); \
	} \
	catch(...) \
	{ \
		PrintError(description, "unknown exception occurred", NULL); \
	}

#endif // _ERROR_H_
