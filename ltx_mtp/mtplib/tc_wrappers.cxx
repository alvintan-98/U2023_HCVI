/////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// tc_wrappers.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

//  Revision History : (Most Recent First)
//
//  November 7, 2008  Albert  Added evx_tc_wrapper_output_summary, 
//                            evx_tc_wrapper_summary_event,
//                            evx_tc_wrapper_end_of_lot_event, 
//                            evx_tc_wrapper_end_of_wafer_event to be
//                            called by evx_output_summary, evx_summary_event,
//                            evx_end_of_lot_event and evx_end_of_wafer_event
//
//  02-12-02    son     Alignment project: rewrote using stack classes



#include <alloca.h>
#include <string.h>
#include <include/tc_pr.h>
#include <mtplib/tc_wrappers.hxx>


//#include <Profiler/Region_Timer.hxx>
#include <ev_datalog.hxx>


#include <include/tester_board_database.hxx>

static	const char *obsoleteWarningMsg = "\t===>>> Not Supported for Linux - Use DPRO4 Compatible Syntax <<<===";


// Following functions are defined in /vobs/src/exec/ghost/exec_datalog.cxx
extern void ev_summary_event (ev_summary_param1 summary_opt, bool unload);
extern void ev_end_of_lot_event();
extern void ev_end_of_wafer_event();
extern void ev_end_test_event (const char *);

// Support for hiding led in production.
extern EVX_OPERATION_MODE op_mode;

// Support for reverting hcovi remotehiz operation
//
extern BOOL	 DisableHcoviRemoteHiz;

//note: To make these direct call functions more efficient, I intentionally
//removed the error check part and make them inline
static char *read_data_pointer = NULL;   //read data from mem
static char *write_data_pointer = NULL;  //write data to mem

// First call should be with a pointer to the buffer that the data will be
// read out of. Subsequent calls should be made with data NULL (i.e. no
// third argument).
//
// This is intended to be almost a drop in replacement for IPC_MSG::read_data.
inline static void evx_set_direct_read_data(void *data)
{
    read_data_pointer = (char *)data;
}

inline static void
evx_read_direct_data(void* where, int num_bytes)
{
    memcpy(where, read_data_pointer, num_bytes);
    read_data_pointer += num_bytes;
}

inline static void evx_set_direct_write_data(void *data)
{
    write_data_pointer = (char *)data;
}

//this is the direct write version, call in the same way as the direct read version
inline static void
evx_write_direct_data(void* data, int num_bytes)
{
  if(num_bytes < 0)
    {
      fprintf(stderr, "ERROR: evx_write_direct_data with %i bytes! (ltx/mtp)\n", num_bytes);
      return;
    }

    if (data)
        memcpy(write_data_pointer, data, num_bytes);
    else
        memset(write_data_pointer, 0, num_bytes);
    write_data_pointer += num_bytes;
}

inline static void
evx_skip_direct_data(int num_bytes)
{
    write_data_pointer += num_bytes;
}


// TODO: We should try to encapsulate this stuff...
static EVO_FlowNode* current_flow_node = NULL;
static  ev_TestId* current_temp_id = NULL;
static char* current_test_name = NULL;
static  ev_type current_test_type;
static  LWORD current_major_id = 0;
static  LWORD current_minor_id = 1;
static  char* current_test_col_title = NULL;
static  int   current_test_col = 0;
static  int   global_minor_id = current_minor_id; 
static  WORD  record_type = EVX_TEST_VALUE;
 
EvxTestInfo::EvxTestInfo() 
{ 
  column_string = NULL;
  test_name = NULL;
  flownode = NULL;
  test_type = EV_NOTHING;
  column = -1;
  test_id = NULL;
}

EvxTestInfo::~EvxTestInfo() 
{
  if(test_name)
    free(test_name);
  if(column_string)
    free(column_string);
  if(test_id)
    delete (ev_TestId *) test_id;
}


void
evx_reset_datalog()
{
  // This method is called after each program execution. We need to
  // reset the minorId so that it gets incremented correctly for 
  // each run of the program.
  global_minor_id = current_minor_id = 1;
}

// Addition for SPR106358 - dloc_rec.cxx processPinTestValue sets the min/max to
// TR_NO_FLOAT or TR_NO_INT depending on the data type, these helpers translate
// the TR_NO_INT case to TR_NO_FLOAT
template<class T>
double evx_dlog_minmax_to_double(T val)
{
    return val;
}

//get cadence (.tp or .vti) full path name
const char *evx_get_active_cad_tp()
{
    return (EV_CURTP->GetCadenceFilePath());
}


//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//		UTL routines
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
//
BOOL	SetupDriverManager( std::list< std::string > &driverLoadMessages, bool loadDiagDrivers )
{
	return 	LoadUTLDrivers( driverLoadMessages, loadDiagDrivers );
}

//------------------------------------------------------------------------------
//
void	RemoveDriverManager( void )
{
	DeleteDriverManager();
}

//------------------------------------------------------------------------------
//
BOOL	ExchangeUTLDriverInventory( std::list< std::string > &driverInvMessages )
{
	return 	ExchangeUTLDriverInv( driverInvMessages );
}


//------------------------------------------------------------------------------
//
BOOL	GetUTLDriverInventory( std::list< std::string > &driverInvList )
{
	return 	GetInvUTLDrivers( driverInvList );
}

//------------------------------------------------------------------------------
//
BOOL	GetUTLBoardInventory( std::vector< NEW_BOARD_ENTRY >& refNewBoards )
{
	return	GetUTLInvBoards( refNewBoards );
}


void	UTLEnableAnonymousSystemDelays()
{
		EnableUTLAnonymousSystemDelays ();
}
//------------------------------------------------------------------------------
//
BOOL	IsUDSProgram()
{
	if (tr_sp != NULL)
                return tr_sp->IsUDSProgram();
        return FALSE;
}

//
//------------------------------------------------------------------------------
//
//	Interface for UIMA
//

extern	int		tr_sw_test_program;
extern	bool	LtxSoftwareUnitTest;

//static	int		IMASlotsPerTesthead	= 10;

static	bool	IMAConfig	   	 =  false;
static	bool	IMAHost		   	 =  false;
static	int		IMATestheadNum	 =  0;
static	int		IMATestheadCount =  3;


bool	IsIMA		  		( void )
{
#ifdef	USING_ENVVARS
	static	bool	firstTime = true;
	if ( firstTime )
	{
		if ( getenv( "IMA_HOST" ) != 0 )
		{
			IMAHost		= true;
			IMAConfig	= true;
		} 
		else if ( getenv( "IMA_TESTHEAD" ) != 0 )
		{
			IMATestheadNum = atoi( getenv( "IMA_TESTHEAD" ) );
			if ( (IMATestheadNum >= 0) && (IMATestheadNum < IMATestheadCount) )
			{
				IMAConfig	= true;
			}
		}
		firstTime = false;
	}
#else
	if ( tr_sp != NULL )
	{
		IMAConfig = tr_sp->InMIMAMode();
	}
#endif
	return	IMAConfig && ! tr_sw_test_program && ! LtxSoftwareUnitTest ;
}

bool	IsIMAHost( void )
{
#ifdef	USING_ENVVARS
	return 	IMAHost;
#else
	if (tr_sp != NULL)
	{
		return 	tr_sp->IsMIMAHost();
	}
	return false;
#endif
}

bool	IsIMATesthead( void )
{
	return    IsIMA() && ! IsIMAHost();
}

int		GetIMATesthead( void )
{
#ifdef	USING_ENVVARS
	return	IsIMA() ?  IMATestheadNum : 0;
#else
	if ( tr_sp != NULL )
	{
		return	tr_sp->GetIMAModuleNum();
	}
	return 0;
#endif
}

int		GetIMATestheadCount( void )
{
#ifdef	USING_ENVVARS
	return	IsIMA() ? IMATestheadCount : 0;
#else
	if ( tr_sp != NULL )
	{
		return	tr_sp->GetNumberOfIMAModules();
	}
	return 0;
#endif
}

//int		GetIMASlotsPerTesthead( void )
//{
//	return	IMASlotsPerTesthead;
//}

