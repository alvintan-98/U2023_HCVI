

///////////////////////////////////////////////////////
//
//		EXAMPLE GENERIC DIAG DRIVER
//
//	replace GENERIC below with the name of the driver
//
//	properties below are as samples only and should 
//	modified and added to for the driver being created
//
//	NOTE:	Nothing should be placed in this file that is
//			not directly needed by the test developer. 
//
///////////////////////////////////////////////////////


#ifndef		GENERIC_DIAG_DRVR_H
#define		GENERIC_DIAG_DRVR_H

namespace UTL
{

	//	define enums outside of the class

	enum GENERIC_PROP
	{
		GENERIC_PR_INVALID = -1,
		GENERIC_PR_VFORCE_ID,
		GENERIC_PR_VRANGE_ID,
		GENERIC_PR_IFORCE_ID,
		GENERIC_PR_IRANGE_ID
	};

	enum GENERIC_GDT_PANEL
	{
		GENERIC_GDT_PANEL_MAIN,
		GENERIC_GDT_PANEL_SECONDARY
	};

	//	methods only; no data

	class UTL_GENERIC
	{
	  public:

		// force voltage
		void   SetForceV	( const IntS	&volts );
		IntS   GetForceV	( void );

		void   SetRangeV	( const IntS	&volts );
		IntS   GetRangeV	( void );

	};

	//	instance name to be used by the apps developer

	extern	UTL_GENERIC	GENERIC;

}

#endif


