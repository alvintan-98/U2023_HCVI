#ifndef UTL_COMMON_PWT
#define UTL_COMMON_PWT

// ***************************************************************************** 
// File:     UTL_CommonPWT.h
// Note:     Contains common enumeration / structures used by legacy enVision
//           code and the Unison physical drivers related to PWT
// Created:  3/9/2011 Henk Zantman
// ***************************************************************************** 

enum ev_ss_type {	/* specify which type of stored state to open */
	EV_SS_TY_SEQ	= 1,	/* sequential type (By default) */
	EV_SS_TY_NON_SEQ,	/* non-sequential type */
	EV_SS_TY_MAX
};

#endif
