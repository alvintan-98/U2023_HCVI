//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tester_board_database.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef TESTER_BOARD_DATABASE_HXX
#define TESTER_BOARD_DATABASE_HXX

#include "include/proc_pwrup.hxx"
#include "include/cctm_conv.h"
#include "include/tcif_cmds.h"
#include "include/pwrup_slots.h"
#include "include/pwrup.h"
#include "include/rrt.h"

//define enumration of board status
enum BD_STS
{
    BD_MISSING = 0,  //configured and not found
    BD_INSTALLED,    //configured and found
    BD_AVAILABLE,    //not configured but available (note: for boards that can not be configured,
                     //e.g. devices, pseudo crates), if we find it, we'll say it's installed
    BD_LAST_STS      //board not configured and we can't find it????
};

/////////////////////////////////////////////////////////////////
//
//	Support for Inventory Exchange with UTL DriverManager
//
/////////////////////////////////////////////////////////////////

#include <new>		//	allows 'allocation' within previously allocated memory

extern SLOT_DATA * bp_brd_slot(CRATE_DATA *cr);
extern const char* get_crate_name (CRATE_DATA *cr);

//
//	define memory constants for the Shared Inventory shared memory area
//	defining everything here makes it easier to obseve conflicts
//
static	unsigned int	MaxMemForSharedInv = 512 * 1024;	//	total size of shared memory area

static	unsigned int	OffsetForResources =   0 * 1024;	//	shared memory resource area starts here
static	unsigned int	MaxMemForResources = 128 * 1024;	//	size of shared memory resource area

static	unsigned int	OffsetForCrateData = 128 * 1024;	//	shared memory board database area starts here
static	unsigned int	MaxMemForCrateData = 384 * 1024;	//	size of shared memory board database area

//	Object to be used to manipulate shared memory for passing tester board information.
//	Object resides in process, not shared memory, but deals with shared memory structures.
//	Only evtc is intended to write to this area so instantiates with LoadMem = true : LoadInventoryToSharedMem
//	The evrt or utlrt sessions instantiate with LoadMem = false <default> to access data : GetInventoryFromSharedMem
//
class  utl_SharedCrateData
{

	public:

		utl_SharedCrateData( void *memBase, int maxCrates, bool LoadMem = false );

		~utl_SharedCrateData( void ) { }	//	everything allocated in shared memory so nothing to deallocate here

		intptr_t	GetTopOfHeapOffset( void ) { return reinterpret_cast<intptr_t>(TopOfHeap) - reinterpret_cast<intptr_t>(MemBase); }

		void	*GetBase( void )		{  return MemBase;  	}
		void	*GetTop( void )			{  return TopOfHeap;  	}
		int		GetMaxCrates( void )	{  return TotalCrates;  }

		CRATE_DATA	*GetCrate( int crate )	
		{  
			return	ModPtr( SharedCrates[ crate ] ); 
		}

		int	GetNumCrateBoards( int crate )	
		{  
			return	GetCrate( crate )->board_ct; 
		}

		SLOT_DATA	*GetCrateBackPlane( int crate )	
		{  
			CRATE_DATA *pCrate = GetCrate( crate );
			return	ModPtr( bp_brd_slot(pCrate) ); 
		}

		SLOT_DATA	*GetBoard( int crate, int board )	
		{  
			CRATE_DATA *pCrate = GetCrate( crate );
			if ( (pCrate->board_ct < 1) || (pCrate->board_data == NULL) )
			{
				return NULL;
			}
			return	ModPtr( pCrate->board_data ) + board;
		}

		SLOT_CONFIG 	*GetBoardConfig( SLOT_DATA *pBoard )
		{  
			return	(SLOT_CONFIG *)ModPtr( &(pBoard->config) );
		}

		BOARD_DATA 	*GetBoardData( SLOT_DATA *pBoard )
		{  
			return	(BOARD_DATA *)ModPtr( &(pBoard->data) );
		}

		const char 	*GetBoardName( SLOT_DATA *pBoard )
		{  
			return	(const char *)ModPtr( pBoard->brd_name );
		}

		const char 	*GetBoardName( int crate, int board )	
		{  
			return	(const char *)ModPtr( GetBoard( crate, board )->brd_name );
		}

		const char 	*GetBoardDriver( SLOT_DATA *pBoard )
		{  
			return	(const char *)( pBoard->extm_drvr_name );
		}

		const char 	*GetBoardDriver( int crate, int board )	
		{  
			return	(const char *)(  GetBoard( crate, board )->extm_drvr_name );
		}

		NAME_FILTER_ENTRY 	*GetBoardFilter( SLOT_DATA *pBoard, int num = 0 )
		{  
			if ( num < 1 )
			{
				return	(NAME_FILTER_ENTRY *)ModPtr( pBoard->name_filter );
			}
			else
			{
				NAME_FILTER_ENTRY 	*pNFE = GetBoardFilter( pBoard );
				for ( int idx = 0;  idx < num;  ++idx )
				{
					pNFE = ModPtr( pNFE->next );		//	walk the list until reaching correct node or fail
					if ( pNFE == NULL )
					{
						break;
					}
				}
				return pNFE;
			}
		}

		const char 	*GetBoardFilterFilter( SLOT_DATA *pBoard, int num = 0 )
		{  
			NAME_FILTER_ENTRY	*pNFE = GetBoardFilter( pBoard, num );
			return	(const char *)ModPtr( pNFE->filter );
		}

		const char 	*GetBoardFilterName( SLOT_DATA *pBoard, int num = 0 )
		{  
			NAME_FILTER_ENTRY	*pNFE = GetBoardFilter( pBoard, num );
			return	(const char *)ModPtr( pNFE->name );
		}

		void	CopyCrateDataToSharedMem( SLOT_DATA fromSlotData,	SLOT_DATA &toSharedMem );
		void	CopySharedMemToCrateData( SLOT_DATA *fromSharedMem,	SLOT_DATA &toSlotData );

		BD_STS	GetBoardStatus( WORD cn, SLOT_DATA *board );

		void DebugDump( void );

	private:

		//	pointers in shared memory are stored as offsets so 
		//	add back memory base for access
		//
		template < class T > T *ModPtr( T *ptr )
		{
			uintptr_t memBase = reinterpret_cast<uintptr_t>(MemBase);
			return ( ptr != NULL ) ? (T *)(((unsigned char *)ptr) + memBase ) : ptr;
		}

		//	after "allocating" memory move the TopOfHeap pointer
		//
		void	AdjustHeapTop( unsigned int  size )
		{
			TopOfHeap = (void *)(((unsigned char *)TopOfHeap) + size); 
		}

		//	allocate a single object - usually some kind of struct
		//	memory is not really allocated because that happened when shared
		//	memory was created; this applies a structure to the memory at TopOfHeap
		//	Notice the use of a placement new to achieve this
		//
		template < class T > T *AllocateObject( void  )
		{
			T *newObj = new( TopOfHeap ) T;
			AdjustHeapTop( sizeof( T ) );
			return newObj;
		}

		//	allocate an array of an object - usually some kind of struct
		//	memory is not really allocated because that happened when shared
		//	memory was created; this applies a structure to the memory at TopOfHeap
		//	Notice the use of a placement new to achieve this
		//
		template < class T > T *AllocateArray( int num )
		{
			T *newArray = new( TopOfHeap ) T[ num ];
			AdjustHeapTop( sizeof( T[ num ] ) );
			return newArray;
		}

		//	after storing a struct, adjusts any pointers to be an offset
		//	Note : this should not be used until after the pointer is no longer
		//		   in use for accessing
		//
		template < class T > void	AdjustPointer( T **ptr )
		{
			if ( *ptr != NULL )
			{
				uintptr_t  memBase = reinterpret_cast<uintptr_t>(MemBase);
				*ptr = (T *)(((unsigned char *)(*ptr)) - memBase ); 
			}
		}

		void	SetTopOfHeapOffset( void )
		{
			*((unsigned int *)MemBase) = reinterpret_cast<intptr_t>(TopOfHeap) - reinterpret_cast<intptr_t>(MemBase);
		}
	
		void	SetTopOfHeapFromOffset( void )
		{
			TopOfHeap = (void *)(reinterpret_cast<intptr_t>(MemBase) + *((unsigned int *)MemBase));
		}
	
		CRATE_DATA	**SharedCrates;		//	array of crate pointers to crate structures
		int			TotalCrates;		//	how many crate pointers are there

		void		*MemBase;			//	where in memory CRATE_DATA information begins
										//	this value is added to offsets to recreate pointers
		void 		*TopOfHeap;			//	where next object to be created should go
										//	i.e., points to top of "allocated" memory
		int 		TopOfHeapOffset;	//	indicator of how much shared memory has been used
										//	given as in integer offset not a pointer
};


//
//	define the ckdisp function options
//
extern	VOID	ill_tm_cky		( WORD	cky,	DEV_ENT *tm );
extern	VOID	ignore_tm_cky	( WORD	cky,	DEV_ENT *tm );
extern	VOID	tctm_ckdisp		( WORD	cky,	DEV_ENT *tm );
extern	VOID	ckdisp			( WORD	cky,	DEV_ENT *tm );
extern	VOID	mckdisp			( WORD	cky,	DEV_ENT *tm );
extern	VOID	gpib_ckdisp_dummy	( WORD	cky,	DEV_ENT *tm );

//
//	define the apdisp function options
//
extern	VOID 	ill_tm_apk		( WORD	*ap,	DEV_ENT *tm );
extern	VOID	ignore_tm_apk	( WORD	*ap,	DEV_ENT *tm );
extern	VOID	extm_new_apdisp	( WORD	*ap,	DEV_ENT *tm );
extern	VOID	glb_drvr		( WORD	*ap,	DEV_ENT *tm );
extern	VOID	apdisp			( WORD	*ap,	DEV_ENT *tm );
extern	VOID	mapdisp			( WORD	*ap,	DEV_ENT *tm );
extern	VOID	pm_disp			( WORD	*ap,	DEV_ENT *tm );
extern	VOID	aws_apdisp		( WORD	*ap,	DEV_ENT *tm );
extern	VOID	sms_dist_disp	( WORD	*ap,	DEV_ENT *tm );
extern	VOID	gpib_apdisp		( WORD	*ap,	DEV_ENT *tm );
extern	VOID	sync_ports		( WORD	*ap,	DEV_ENT *tm );
extern	"C"	{	VOID 	mclk_disp	( WORD	*ap,	DEV_ENT *tm );	}

//
//	define the get_data function options
//
extern	LWORD	*ill_rd			 	( DEV_ENT *tm );
extern	LWORD	*tm_null_readback	( DEV_ENT *tm );
extern	LWORD	*extm_get_data	 	( DEV_ENT *tm );
extern	LWORD	*extm_new_get_data	( DEV_ENT *tm );
extern	LWORD	*glb_read			( DEV_ENT *tm );
extern	LWORD	*gp_read			( DEV_ENT *tm );
extern	LWORD	*pm_rd				( DEV_ENT *tm );
extern	LWORD	*aws_send_data		( DEV_ENT *tm );
extern	LWORD	*sms_dist_send_data	( DEV_ENT *tm );
extern	"C"	{ LWORD	*mclk_read_data	( DEV_ENT *tm );	}

//
//	define the init function options
//
extern	VOID	ill_tm_init 	( DEV_ENT *tm );
extern	VOID	extm_init		( DEV_ENT *tm );
extern	VOID	tm_init_routine	( DEV_ENT *tm ); 
extern	VOID	init_pm			( DEV_ENT *tm );
extern	VOID	aws_init		( DEV_ENT *tm );
extern	"C"	{	VOID	gpib_init	( DEV_ENT *tm );	}
extern	"C"	{	VOID	glb_init	( DEV_ENT *tm );	}
extern	"C"	{ 	VOID	mclk_init	( DEV_ENT *tm );	}
extern	"C"	{ 	VOID	sync_init	( DEV_ENT *tm );	}
extern	"C"	{ 	VOID	sms_dist_init( DEV_ENT *tm );	}

//
//	define the read_alarm function options
//
//	extern	LWORD	*ill_rd			 ( DEV_ENT *tm );		//	duplicate from get_data
//	extern	LWORD	*tm_null_readback( DEV_ENT *tm );		//	duplicate from get_data


/* Sometimes we want to backplane data too, but the backplane is not in the crate->board_data
 * array, it is a separate element, to make it possible to get it, we used 0xFFFF as the index
 * for backplane data, see tester_board_database.cxx "get_slot" function
 */
//#define the backplane slot index, it's very unlikely that we get upto 0xFFFF slots in a crate
#define BP_SLOT_ID       0xFFFF
#define ILLEGAL_SLOT_NUM 0xFFFF 


/* Define BDB_REF as LWORD, this is used internally, not by the "restricted_board_xxx"
 * calls, where a WORD(BDHANDLE) was used
 *
 * Note: a BDB_REF is defined as CRATE_NUM << 16 | SLOT_INDEX
 * We used SLOT_INDEX instead of SLOT_NUM because by using index, we can directly get the
 * board data.
 *
 * BDB_REF is used as a quick reference to the board data in the tester board database from
 * IU database. It's upper WORD is the crate number and lower WORD is the slot index inside
 * the crate, so given a BDB_REF, we can quickly get the board that associated with an IU
 *
 * BDHANDLE, on the other hand, is the index of the flat board_dbd_info array
 */
typedef LWORD BDB_REF;
typedef WORD BDHANDLE;

//define this as an illegal board handle
#define ILLEGAL_BDB_REF        0xFFFFFFFF
#define ILLEGAL_BD_HANDLE      0xFFFF
#define CRATE_NUM_MASK         0xFFFF
#define BDB_REF_CRATE_SHIFT    16
#define SLOT_NUM_MASK          0xFFFF

#define Is_Valid_Crate(cn) (cn < CRATE_DATA_TBL_SIZE)


extern CRATE_DATA * get_crate(WORD cn);
extern VOID set_crate(WORD cn, CRATE_DATA* data);


extern VOID free_crate (COUNT cn);

extern VOID LoadInventoryToSharedMem ( void );
extern VOID GetInventoryFromSharedMem 
													( utl_SharedCrateData **shrCrateDataPtr 
													  );
extern VOID  ReleaseInventorySharedMemory ( void );

extern VOID send_crate_data ( void );

extern SLOT_DATA *find_slot (CRATE_DATA *crate, COUNT slot, WORD *si = NULL);
extern SLOT_DATA * find_slot(WORD cn, WORD sn, WORD *si = NULL);
extern SLOT_DATA * get_slot(WORD cn, WORD si);

extern VOID append_slot(WORD cn, SLOT_DATA *slot);
extern VOID add_slot(WORD cn, SLOT_DATA *slot);
extern BOOL add_slot_sorted(WORD cn, SLOT_DATA *slot);
extern BOOL add_slot_sorted(WORD cn, WORD sn, WORD id, WORD var, WORD rev, WORD pfx, LWORD snum = 0);
extern BOOL add_slot_sorted(WORD cn, WORD sn, BOARD_DATA data);
extern BOOL add_extm_bp_slot(WORD cn, SLOT_DATA *slot);

extern BOARD_DATA * get_board_hw_data(WORD cn, WORD sn);
extern VOID set_board_config(SLOT_DATA *board, SLOT_CONFIG *cfg);
extern VOID set_board_pseudo_config(SLOT_DATA *board);
extern VOID set_board_hw_data(SLOT_DATA *slot, BOARD_DATA *data);
extern VOID set_board_hw_data(SLOT_DATA *slot, BOARD_DATA data);
extern VOID set_board_hw_data(SLOT_DATA *slot, WORD id, WORD var, WORD rev, WORD pfx, LWORD snum = 0);

extern VOID sort_crate_slots(WORD cn);

extern BD_STS get_board_status(WORD cn, SLOT_DATA *board);
extern const TEXT * get_board_status_txt(BD_STS);
extern VOID board_database_display_header ( FILE *output );
extern VOID board_database_display_bdb_ref( FILE *output, BDB_REF board, BOOL zero_based );
extern VOID dump_crate(CRATE_DATA *crate, FILE *f = stdout);
extern VOID dump_board_database(FILE *fout = stdout);

//crate power status related functions
extern BOOL crate_powered_down(WORD cn);
extern VOID set_crate_powered_down(WORD cn, BOOL down);

//board handle related functions
extern VOID create_tester_board_bdb_refs();
extern BDB_REF* get_board_bdb_refs(WORD *ct);
extern BDB_REF get_board_bdb_ref(WORD cn, WORD sn);
extern WORD get_board_handle_count();
extern BOOL is_a_legal_bd_handle ( WORD handle );
extern BDHANDLE bdb_ref_to_board_handle(BDB_REF ref);
extern BDB_REF board_handle_to_bdb_ref(BDHANDLE handle);
extern SLOT_DATA *get_board_from_bdb_ref(BDB_REF ref);
extern const char* crate_num_to_name( int crate_num );

/***************************************************************************/
/* This function returns the board given it's handle
***************************************************************************/
inline SLOT_DATA *get_board_from_handle(BDHANDLE handle)
    {
    return get_board_from_bdb_ref(board_handle_to_bdb_ref(handle));
    }

//board reference to crate num
inline WORD bdb_ref_to_crate_num(BDB_REF ref)
    {
    return ((ref >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK);
    }

//board reference to slot index - NOTE: not slot num
inline WORD bdb_ref_to_slot_index(BDB_REF ref)
    {
    return (ref & SLOT_NUM_MASK);
    }
//board reference to slot num
extern WORD bdb_ref_to_slot_num (BDB_REF ref);

//board handle to crate/slot translation
inline WORD board_handle_to_crate_num(BDHANDLE handle)
    {
    return bdb_ref_to_crate_num(board_handle_to_bdb_ref(handle));
    }

inline WORD board_handle_to_slot_index(BDHANDLE handle)
    {
    return bdb_ref_to_slot_index(board_handle_to_bdb_ref(handle));
    }

inline WORD board_handle_to_slot_num(BDHANDLE handle)
    {
    return bdb_ref_to_slot_num(board_handle_to_bdb_ref(handle));
    }
//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

