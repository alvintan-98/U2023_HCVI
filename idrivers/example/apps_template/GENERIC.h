

///////////////////////////////////////////////////////
//
//		EXAMPLE GENERIC APPS DRIVER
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


#ifndef		GENERIC_APPS_DRVR_H
#define		GENERIC_APPS_DRVR_H


namespace UTL
{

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
		void   SetForceV	( const IntM	&volts );
		IntM   GetForceV	( void );

		void   SetRangeV	( const IntM	&volts );
		IntM   GetRangeV	( void );

	};

	//	instance name to be used by the apps developer

	extern	UTL_GENERIC	GENERIC;

}


#endif
