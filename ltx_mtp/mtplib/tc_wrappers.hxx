//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// tc_wrappers.hxx  --  
// 
//////////////////////////////////////////////////////////////////////

//  Revision History : (Most Recent First)
//
//  November 7, 2008  Albert  Added enumerated types OUTPUT_SUMMARY_REPORT_TYPE,
//                            OUTPUT_SUMMARY_LOT_TYPE, and function prototypes 
//                            evx_tc_wrapper_output_summary,    
//                            evx_tc_wrapper_summary_event, 
//                            evx_tc_wrapper_end_of_lot_event,
//                            evx_tc_wrapper_end_of_wafer_event,
//                            that will be used by new BIFs output_summary, 
//                            summary_event, end_of_lot_event and 
//                            end_of_wafer_event

#ifndef TC_WRAPPERS_HXX
#define TC_WRAPPERS_HXX

#include <string>
#include <list>
#include <vector>

#include <include/symbol_defs.h>
#include <mtplib/system_reset_flags.h>

class EvxTestInfo
{ 
public:  
  EvxTestInfo();
  ~EvxTestInfo();


  char* column_string;
  char* test_name;
  void* flownode;
  void* test_id;
  ev_type test_type;
  int column;
};

typedef enum
{
 OUTPUT_SUMMARY_PARTIAL,
 OUTPUT_SUMMARY_FINAL
}OUTPUT_SUMMARY_REPORT_TYPE;

typedef enum
{
 OUTPUT_SUMMARY_LOT,
 OUTPUT_SUMMARY_SUBLOT
}OUTPUT_SUMMARY_LOT_TYPE;

void evx_reset_datalog();


void evx_reset_system_hardware(ev_RTLS_sys_resources reset_flags);



const char *evx_get_active_cad_tp();



//
//------------------------------------------------------------------------------
//
//	Interface to Unison
//

static const unsigned short MAX_BOARD_NAME_LEN = 31;

struct	NEW_BOARD_ENTRY
{
	unsigned	short	crate;		//	the crate the board is installed in
	unsigned	short	slot;		//	the slot the board is installed into

	unsigned	short	pfx;		//	the 3 digit part number prefix
	unsigned	short	id;			//	the 4 digit part number id

	unsigned	short	var;		//	the board variation
	unsigned	short	rev;		//	the board revision ( 2 byte ASCII char - ex. 0x4142 (AB)

	unsigned	short	bank;		//	the board number of the board
	unsigned	short	spare;		//	spare field to help structure alignment

	unsigned int	snum;		//	board serial number
	void				*hss_ptr;	//	pointer to hss object of this board if it exists
	unsigned int	hss_offset;	//	offset address for hss object of this board if it exists
	unsigned int	pad[ 4 ];	//	extra space

	unsigned	char	brd_name[ MAX_BOARD_NAME_LEN + 1 ];		//	ASCII name of the board
};

extern	BOOL	SetupDriverManager   ( std::list< std::string > &driverLoadMessages, bool loadDiagDrivers = false );
extern	BOOL	LoadUTLDrivers       ( std::list< std::string > &driverLoadMessages, bool loadDiagDrivers = false );

extern	void	RemoveDriverManager( void );
extern	void	DeleteDriverManager( void );

extern	BOOL	ExchangeUTLDriverInventory( std::list< std::string > &driverInvMessages );
extern	BOOL	ExchangeUTLDriverInv( std::list< std::string > &driverInvMessages );

extern	BOOL	GetUTLDriverInventory( std::list< std::string > &driverInvList );
extern	BOOL	GetInvUTLDrivers( std::list< std::string > &driverInvList );

extern	BOOL	GetUTLBoardInventory( std::vector< NEW_BOARD_ENTRY >& refNewBoards );
extern	BOOL	GetUTLInvBoards( std::vector< NEW_BOARD_ENTRY >& refNewBoards );
extern  void    UTLEnableAnonymousSystemDelays ();
extern  void    EnableUTLAnonymousSystemDelays ();

extern	BOOL	InitializeUTLDrivers ( void );

extern	BOOL	IsUDSProgram();


//
//------------------------------------------------------------------------------
//
//	Interface for UIMA
//

extern	bool	IsIMA		  		( void );
extern	bool	IsIMAHost	  		( void );
extern	bool	IsIMATesthead 		( void );
extern	int		GetIMATesthead		( void );
extern	int		GetIMATestheadCount	( void );
//extern	int		GetIMASlotsPerTesthead( void );

//------------------------------------------------------------------------------
//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

