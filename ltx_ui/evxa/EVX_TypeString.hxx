/*****************************************************************************************

  Copyright (C) LTX Corp. 2008 ALL RIGHTS RESERVED

  Module : EVX_TypeString.cxx
  Purpose: Provides string values for EVX types.

  History:
	2008.10.16 - Michael Holman
		-Original
*****************************************************************************************/


#ifndef EVX_TYPESTRING_HXX 
#define EVX_TYPESTRING_HXX 

#include <evxa/ProgramControl.hxx>
#if !defined (EV_IOSTREAMS_HXX)
#include <iostream>	    // for ostream
using std::ostream;
#endif // EV_IOSTREAMS_HXX

ostream& operator <<(ostream& ost, const ProgramControlBinInfoStruct* v);

ostream& operator <<(ostream& ost, const WAIT_MODE v);
ostream& operator <<(ostream& ost, const DISPLAY_MODE v);
ostream& operator <<(ostream& ost, const EVX_OBJMAN_ABORT_TYPE v);
ostream& operator <<(ostream& ost, const EVX_CONVERT_USER_MODE v);
ostream& operator <<(ostream& ost, const EVX_PROCESS_HEALTH_STATE v);
ostream& operator <<(ostream& ost, const EV_IO_TYPE v);
ostream& operator <<(ostream& ost, const EV_IO_FLUSH v);
ostream& operator <<(ostream& ost, const EVX_EXPR_DISPLAY_MODE v);
ostream& operator <<(ostream& ost, const EVX_SUMMARY_TYPE v);
ostream& operator <<(ostream& ost, const EVX_LOT_TYPE_SUMMARY v);
ostream& operator <<(ostream& ost, const EVX_Filter v);
ostream& operator <<(ostream& ost, const EVX_FlowPolicy v);
ostream& operator <<(ostream& ost, const EVX_OPERATION_MODE v);
ostream& operator <<(ostream& ost, const EVX_PERFORMANCE_STATE v);
ostream& operator <<(ostream& ost, const EVX_COMMENT_TYPE v);
ostream& operator <<(ostream& ost, const EVX_ACTIVEOBJECT_TYPE v);
ostream& operator <<(ostream& ost, const EVX_PROFILER_MODE v);
ostream& operator <<(ostream& ost, const EVX_TESTID_TYPE v);
ostream& operator <<(ostream& ost, const EVX_TESTID_INT_TYPE v);
ostream& operator <<(ostream& ost, const EVX_TESTID_INTEGERMODE v);
ostream& operator <<(ostream& ost, const EVXAStatus v);
ostream& operator <<(ostream& ost, const EVX_LOTINFO_TYPE v);


#endif	// EVX_TYPESTRING_HXX


