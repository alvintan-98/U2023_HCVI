

///////////////////////////////////////////////////////
//
//		EXAMPLE PHYSICAL DRIVER
//
//	replace PHYSICAL below with the name of the driver
//
//	resources, hardware type, and properties below are 
//	as samples only and should modified and added to 
//	for the driver being created
//
///////////////////////////////////////////////////////

#ifndef		PHYSICAL_DRVR_H
#define		PHYSICAL_DRVR_H

#define PHYSICAL_NAME			"physical"
#define PHYSICAL_GENERIC_NAME	"generic"
#define PHYSICAL_VERSION  		"version_unknown"


// PHYSICAL properties
enum PHYSICAL_PR
{
	PHYSICAL_PR_VFORCE_ID,
	PHYSICAL_PR_VRANGE_ID,
	PHYSICAL_PR_IFORCE_ID,
	PHYSICAL_PR_IRANGE_ID,
	NUM_PHYSICAL_PROPS			//	total number of PHYSICAL properties
};


class PHYSICAL_DRIVER : public UTL_DRIVER
{
	static PHYSICAL_DRIVER* PHYSICALDriver;

  public:

	int	HWTypePHYSICAL;

	// constructor creates single object 
	PHYSICAL_DRIVER( void  );

	// create and register resource and properties
	void Initialize( UTL_DRIVER_MODE driver_mode );

	// handle each event accordingly
	void ProcessEvent( UTL_DRIVER_EVENT driver_event );

};

class PHYSICAL_PR_VFORCE : public UTL_PROPERTY_INT_M
{
  public:

    PHYSICAL_PR_VFORCE ( UTL_PROPERTY_DESCRIPTION d ) 
		: UTL_PROPERTY_INT_M ( PHYSICAL_PR_VFORCE_ID, d, 0 ) 
	{ printf( "PHYSICAL_PR_VFORCE::PHYSICAL_PR_VFORCE( d=%d )\n", d ); }

    void Round ( UTL::IntM& v ) const           
	{ v = -v;       printf( "PHYSICAL_PR_VFORCE::Round()\n" );           }

    void Write ( const UTL::IntM& v )           
	{                       printf( "PHYSICAL_PR_VFORCE::Write()\n" );           }

    void Read  ( UTL::IntM& v )                 
	{ v = 7;            printf( "PHYSICAL_PR_VFORCE::Read()\n" );            }

    void GetConstraints (UTL::IntM& min, UTL::IntM& max) const  
	{ min = -10; max = 10;  printf( "PHYSICAL_PR_VFORCE::GetConstraints()\n" );  }

};

class PHYSICAL_PR_VRANGE : public UTL_PROPERTY_INT_M
{
  public:

    PHYSICAL_PR_VRANGE ( UTL_PROPERTY_DESCRIPTION d ) 
		: UTL_PROPERTY_INT_M ( PHYSICAL_PR_VRANGE_ID, d, 0 ) 
	{ printf( "PHYSICAL_PR_VRANGE::PHYSICAL_PR_VRANGE( d=%d )\n", d ); }

    void Round ( UTL::IntM& v ) const           
	{ v = -v;       printf( "PHYSICAL_PR_VRANGE::Round()\n" );           }

    void Write ( const UTL::IntM& v )           
	{                       printf( "PHYSICAL_PR_VRANGE::Write()\n" );           }

    void Read  ( UTL::IntM& v )                 
	{ v = 7;            printf( "PHYSICAL_PR_VRANGE::Read()\n" );            }

    void GetConstraints (UTL::IntM& min, UTL::IntM& max) const  
	{ min = -10; max = 10;  printf( "PHYSICAL_PR_VRANGE::GetConstraints()\n" );  }

};



#endif

