/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Tue Sep 25 11:52:42 2001
 */
/* Compiler settings for D:\Credence\Tools Framework\src\WaveConnectServer\IWaveConnectTester.idl:
    Os (OptLev=s), W1, Zp8, env=Win32, ms_ext, c_ext
    error checks: allocation ref bounds_check enum stub_data 
*/
//@@MIDL_FILE_HEADING(  )


/* verify that the <rpcndr.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCNDR_H_VERSION__
#define __REQUIRED_RPCNDR_H_VERSION__ 440
#endif

#include "rpc.h"
#include "rpcndr.h"

#ifndef __RPCNDR_H_VERSION__
#error this stub requires an updated version of <rpcndr.h>
#endif // __RPCNDR_H_VERSION__

#ifndef COM_NO_WINDOWS_H
#include "windows.h"
#include "ole2.h"
#endif /*COM_NO_WINDOWS_H*/

#ifndef __IWaveConnectTester_h__
#define __IWaveConnectTester_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IWaveConnectTester_FWD_DEFINED__
#define __IWaveConnectTester_FWD_DEFINED__
typedef interface IWaveConnectTester IWaveConnectTester;
#endif 	/* __IWaveConnectTester_FWD_DEFINED__ */


/* header files for imported files */
#include "unknwn.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

/* interface __MIDL_itf_IWaveConnectTester_0000 */
/* [local] */ 

#define	Co_E_SYSTEM_ERROR	( 1 )

#define	Co_E_CLIENT_LIMIT	( 2 )

#define	Co_E_SERVER_LIMIT	( 3 )

#define	Co_E_USER_MISMATCH	( 4 )

#define	Co_E_UNKNOWN_HOST	( 5 )

#define	Co_E_INVALID_HEAD	( 6 )

#define	Co_E_CANT_CONNECT	( 7 )

#define	Co_E_SERVER_DIED	( 8 )

#define	Co_E_MEMORY_ERROR	( 9 )

#define	Co_E_NO_ENTRY	( 10 )

#define	Co_E_NO_ACCESS	( 11 )

#define	Co_E_NO_LOCK	( 12 )

#define	Co_E_UNKNOWN_PIN	( 13 )

#define	Co_E_WDB_WARNING	( 14 )

#define	Co_E_WDB_ERROR	( 15 )

#define	Co_E_PARAM_ERROR	( 16 )

#define	Co_E_TDOMAIN_ERROR	( 17 )

#define	Co_CB_NOP	( 0 )

#define	Co_CB_CHANGES	( 1 )

#define	Co_CB_RECONNECT	( 2 )

#define	Co_CB_LONG_OP	( 3 )

#define	Co_CB_LONG_OP_ERRORS	( 4 )

#define	Co_CB_LONG_OP_CANCEL	( 5 )

#define	Co_CB_UNKNOWN	( 255 )

#define	Co_ANY_CHANGE	( 0 )

#define	Co_WAVEFORM_CHANGE	( 1 )

#define	Co_ADD_WAVEFORM	( 2 )

#define	Co_DELETE_WAVEFORM	( 3 )

#define	Co_FCONTEXT_CHANGE	( 4 )

#define	Co_SCOPE_CHANGE	( 5 )

#define	Co_LONG_OP_DONE	( 6 )

#define	Co_SHMOO_CHANGE	( 7 )

#define	Co_MARGIN_CHANGE	( 8 )

#define	Co_FATAL_OS	( 0x80000000 )

#define	Co_FATAL_PRIM	( 0x40000000 )

#define	Co_FATAL_ELEM	( 0x20000000 )

#define	Co_FATAL_WDB	( 0x10000000 )

#define	Co_FATAL_DATA	( 0x8000000 )

#define	Co_WARN_OS	( 0x800000 )

#define	Co_WARN_PRIM	( 0x400000 )

#define	Co_WARN_ELEM	( 0x200000 )

#define	Co_WARN_WDB	( 0x100000 )

#define	Co_WARN_DATA	( 0x80000 )

#define	Co_FATAL_MASK	( 0xff000000 )

#define	Co_WARN_MASK	( 0xff0000 )

#define	Co_RES_WAVEFORM	( 1 )

#define	Co_RES_RESOURCE	( 2 )

#define	Co_MK_TEXT_DATA	( 1 )

#define	Co_MK_INT_DATA	( 2 )

#define	Co_MK_DBL_DATA	( 3 )

typedef unsigned int u_int;

#define	Co_OPEN_CONNECTION	( 1 )

#define	Co_CLOSE_CONNECTION	( 2 )

#define	Co_LOCK_TESTER	( 3 )

#define	Co_UNLOCK_TESTER	( 4 )

#define	Co_READ_WAVEFORM	( 5 )

#define	Co_WRITE_WAVEFORM	( 6 )

#define	Co_READ_RESOURCES	( 7 )

#define	Co_READ_CHANGES	( 8 )

#define	Co_INVOKE_SCOPE	( 9 )

#define	Co_SCOPE_DISPLAY	( 10 )

#define	Co_SCOPE_READ	( 11 )

#define	Co_GET_ADDR_RANGE	( 57 )

#define	Co_GET_PINLIST	( 58 )

#define	Co_CLIENT_CONNECTED	( 71 )

#define	Co_RPI_GET_PIN_DIRECTION	( 250 )

#define	Co_RPI_GET_PIN_CHANNEL	( 251 )

#define	Co_RPI_GET_PIN_ID	( 252 )

#define	Co_RPI_GET_TIMESET	( 253 )

#define	Co_RPI_SET_TIMESET	( 254 )

#define	Co_RPI_GET_CYCLESET	( 255 )

#define	Co_RPI_SET_CYCLESET	( 256 )

#define	Co_RPI_GET_OPCODE	( 257 )

#define	Co_RPI_SET_OPCODE	( 258 )

#define	Co_RPI_GET_FUNC_START	( 259 )

#define	Co_RPI_GET_FUNC_STOP	( 260 )

#define	Co_RPI_GET_VECTOR_TRIGGER	( 261 )

#define	Co_RPI_SET_VECTOR_TRIGGER	( 262 )

#define	Co_RPI_GET_SCAN_ENABLE	( 263 )

#define	Co_RPI_SET_SCAN_ENABLE	( 264 )

#define	Co_RPI_GET_PATTERN	( 265 )

#define	Co_RPI_SET_PATTERN	( 266 )

#define	Co_RPI_GET_SCAN	( 267 )

#define	Co_RPI_SET_SCAN	( 268 )

#define	Co_RPI_FILL_PATTERN	( 269 )

#define	Co_RPI_FIND_PATTERN	( 270 )

#define	Co_RPI_FIND_REPLACE_PATTERN	( 271 )

#define	Co_RPI_INVERT_PATTERN	( 272 )

#define	Co_RPI_GET_OPERATIONAL_SITES	( 273 )

#define	Co_RPI_GET_PINS	( 274 )

#define	Co_RPI_GET_PINNAME	( 275 )

#define	Co_RPI_MIN_VECTOR	( 277 )

#define	Co_RPI_MAX_VECTOR	( 278 )

#define	Co_RPI_GET_SCAN_SETUP	( 279 )

#define	Co_RPI_GET_SCAN_LEN	( 280 )

#define	Co_RPI_FILL_TIMESET	( 281 )

#define	Co_RPI_FIND_TIMESET	( 282 )

#define	Co_RPI_FIND_REPLACE_TIMESET	( 283 )

#define	Co_RPI_FILL_CYCLESET	( 284 )

#define	Co_RPI_FIND_CYCLESET	( 285 )

#define	Co_RPI_FIND_REPLACE_CYCLESET	( 286 )

#define	Co_RPI_FILL_VECTOR_TRIGGER	( 287 )

#define	Co_RPI_FIND_VECTOR_TRIGGER	( 288 )

#define	Co_RPI_FIND_REPLACE_VECTOR_TRIGGER	( 289 )

#define	Co_RPI_FILL_SCAN_ENABLE	( 290 )

#define	Co_RPI_FIND_SCAN_ENABLE	( 291 )

#define	Co_RPI_FIND_REPLACE_SCAN_ENABLE	( 292 )

#define	Co_RPI_FILL_OPCODE	( 293 )

#define	Co_RPI_FIND_OPCODE	( 294 )

#define	Co_RPI_FIND_REPLACE_OPCODE	( 295 )

#define	Co_RPI_FILL_SCAN_PATTERN	( 296 )

#define	Co_RPI_FIND_SCAN_PATTERN	( 297 )

#define	Co_RPI_FIND_REPLACE_SCAN_PATTERN	( 298 )

#define	Co_RPI_INVERT_SCAN_PATTERN	( 299 )

#define	Co_RPI_SAVE_PATTERN	( 300 )

#define	Co_RPI_PARSE_PINSPEC	( 301 )

#define	Co_RPI_GET_SEQUENCER	( 302 )

#define	Co_RPI_GET_SERVER_STUB	( 303 )

#define	Co_RPI_SET_SERVER_STUB	( 304 )

#define	Co_RPI_GET_DWAVE_DATA	( 305 )

#define	Co_RPI_GET_DERROR_DATA	( 306 )

#define	Co_RPI_SHMOO_EXECUTE	( 350 )

#define	Co_RPI_SHMOO_CALLBACK_NAMES_GET	( 351 )

#define	Co_RPI_SHMOO_EXECUTE_COORD	( 352 )

#define	Co_RPI_OPERATOR_NAME_GET	( 353 )

#define	Co_RPI_PROGRAM_NAME_GET	( 354 )

#define	Co_RPI_LOT_NUMBER_GET	( 355 )

#define	Co_RPI_SERIAL_NUMBER_GET	( 356 )

#define	Co_RPI_TESTNAME_GET	( 357 )

#define	Co_RPI_PROG_GROUPNAMES_GET	( 358 )

#define	Co_RPI_PROG_SPECNAMES_GET	( 359 )

#define	Co_RPI_CHANNELS_GET	( 360 )

#define	Co_RPI_SHMOO_LOOPBACK	( 361 )

#define	Co_RPI_LONGOP_LOOPBACK	( 362 )

#define	Co_RPI_READ_CHANGES	( 363 )

#define	Co_RPI_GET_SITE_COUNT	( 364 )

#define	Co_RPI_GET_CYCLE_TO_VECTOR	( 365 )

#define	Co_RPI_GET_VECTOR_TO_CYCLE	( 366 )

#define	Co_RPI_GET_FUNC_START_CYCLE	( 367 )

#define	Co_RPI_GET_FUNC_STOP_CYCLE	( 368 )

#define	Co_RPI_SHMOO_PORT_OPEN	( 369 )

#define	Co_RPI_SHMOO_PORT_CLOSE	( 370 )

#define	Co_RPI_CYCLE_TIMES_GET	( 371 )

#define	Co_RPI_PATREFS_GET	( 372 )

#define	Co_RPI_FORMAT_GET	( 373 )

#define	Co_RPI_MARGIN_EXECUTE	( 374 )

#define	Co_RPI_MARGIN_PORT_OPEN	( 375 )

#define	Co_RPI_MARGIN_PORT_CLOSE	( 376 )

#define	Co_RPI_MARGIN_LOOPBACK	( 377 )

struct  Co_WAVEFORM_MSG
    {
    int asize;
    int type;
    int flags;
    struct  
        {
        u_int lptr_len;
        int __RPC_FAR *lptr_val;
        }	lptr;
    struct  
        {
        u_int dptr_len;
        double __RPC_FAR *dptr_val;
        }	dptr;
    unsigned char __RPC_FAR *name;
    unsigned char __RPC_FAR *xunits;
    unsigned char __RPC_FAR *yunits;
    unsigned char __RPC_FAR *phunits;
    double xscale;
    double xoffset;
    };
typedef struct Co_WAVEFORM_MSG Co_WAVEFORM_MSG;

struct  Co_RESOURCE
    {
    unsigned char __RPC_FAR *name;
    int type;
    };
typedef struct Co_RESOURCE Co_RESOURCE;

struct  Co_MK_DATA_MSG
    {
    int type;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ double mk_dbl;
        /* [case()] */ int mk_int;
        /* [case()] */ unsigned char __RPC_FAR *mk_text;
        }	Co_MK_DATA_MSG_u;
    };
typedef struct Co_MK_DATA_MSG Co_MK_DATA_MSG;

struct  Co_MK_DATA_NODE_MSG
    {
    Co_MK_DATA_MSG data;
    /* [unique] */ struct Co_MK_DATA_NODE_MSG __RPC_FAR *next;
    unsigned char __RPC_FAR *label;
    };
typedef struct Co_MK_DATA_NODE_MSG Co_MK_DATA_NODE_MSG;

struct  Co_MK_NODE_MSG
    {
    double xCoord;
    double yCoord;
    int __RPC_FAR *prev;
    /* [unique] */ struct Co_MK_NODE_MSG __RPC_FAR *next;
    /* [unique] */ Co_MK_DATA_NODE_MSG __RPC_FAR *data;
    unsigned char __RPC_FAR *label;
    int type;
    };
typedef struct Co_MK_NODE_MSG Co_MK_NODE_MSG;

struct  Co_MK_TYPE_LIST_MSG
    {
    /* [unique] */ struct Co_MK_TYPE_LIST_MSG __RPC_FAR *next;
    unsigned char __RPC_FAR *marker_type;
    };
typedef struct Co_MK_TYPE_LIST_MSG Co_MK_TYPE_LIST_MSG;

struct  Co_MARKER_MSG
    {
    /* [unique] */ Co_MK_NODE_MSG __RPC_FAR *root;
    /* [unique] */ Co_MK_TYPE_LIST_MSG __RPC_FAR *typeRoot;
    int maxSize;
    int currSize;
    };
typedef struct Co_MARKER_MSG Co_MARKER_MSG;

struct  Co_COMBINED_READ_MSG
    {
    Co_WAVEFORM_MSG waveform;
    Co_MARKER_MSG marker;
    };
typedef struct Co_COMBINED_READ_MSG Co_COMBINED_READ_MSG;

struct  Co_OPEN_MSG
    {
    unsigned char __RPC_FAR *client_host_name;
    unsigned char __RPC_FAR *client_prog_name;
    unsigned char __RPC_FAR *client_user_name;
    int client_proc_id;
    int client_notify_port;
    int client_reconnect_port;
    int debug_flag;
    int trace_flag;
    };
typedef struct Co_OPEN_MSG Co_OPEN_MSG;

struct  Co_READ_MSG
    {
    unsigned char __RPC_FAR *path_name;
    };
typedef struct Co_READ_MSG Co_READ_MSG;

struct  Co_read_result
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ Co_COMBINED_READ_MSG combined;
        }	read_result_u;
    };
typedef struct Co_read_result Co_read_result;

struct  Co_resource_result
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ struct  
            {
            u_int resource_list_len;
            Co_RESOURCE __RPC_FAR *resource_list_val;
            }	Co_resource_list;
        }	Co_resource_result_u;
    };
typedef struct Co_resource_result Co_resource_result;

struct  Co_WRITE_MSG
    {
    unsigned char __RPC_FAR *path_name;
    Co_WAVEFORM_MSG waveform;
    };
typedef struct Co_WRITE_MSG Co_WRITE_MSG;

struct  Co_CHANGE_MSG
    {
    int type;
    unsigned char __RPC_FAR *waveform_path;
    /* [unique] */ struct Co_CHANGE_MSG __RPC_FAR *next;
    };
typedef struct Co_CHANGE_MSG Co_CHANGE_MSG;

struct  Co_changes_result
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()][unique] */ Co_CHANGE_MSG __RPC_FAR *changes;
        }	Co_changes_result_u;
    };
typedef struct Co_changes_result Co_changes_result;

struct  Co_void_res
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ int unused;
        }	Co_void_res_u;
    };
typedef struct Co_void_res Co_void_res;

struct  Co_int_res
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ int value;
        }	Co_int_res_u;
    };
typedef struct Co_int_res Co_int_res;

struct  Co_uint_res
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ u_int value;
        }	Co_uint_res_u;
    };
typedef struct Co_uint_res Co_uint_res;

struct  Co_bool_res
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ int value;
        }	Co_bool_res_u;
    };
typedef struct Co_bool_res Co_bool_res;

struct  Co_string_res
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ unsigned char __RPC_FAR *name;
        }	Co_string_res_u;
    };
typedef struct Co_string_res Co_string_res;

struct  Co_char_block_res
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ struct  
            {
            u_int block_len;
            unsigned char __RPC_FAR *block_val;
            }	Co_block;
        }	Co_char_block_res_u;
    };
typedef struct Co_char_block_res Co_char_block_res;

struct  Co_uint_block_res
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ struct  
            {
            u_int block_len;
            u_int __RPC_FAR *block_val;
            }	Co_block;
        }	Co_uint_block_res_u;
    };
typedef struct Co_uint_block_res Co_uint_block_res;

struct  Co_addr_range_msg
    {
    unsigned char __RPC_FAR *name;
    int start_addr;
    int stop_addr;
    int table_idx;
    };
typedef struct Co_addr_range_msg Co_addr_range_msg;

struct  Co_addr_res
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ Co_addr_range_msg res;
        }	Co_addr_res_u;
    };
typedef struct Co_addr_res Co_addr_res;

struct  Co_pinlist_msg
    {
    unsigned char __RPC_FAR *name;
    int table_idx;
    };
typedef struct Co_pinlist_msg Co_pinlist_msg;

struct  Co_pinlist_res
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()] */ Co_pinlist_msg res;
        }	Co_pinlist_res_u;
    };
typedef struct Co_pinlist_res Co_pinlist_res;

struct  Co_connected_msg
    {
    unsigned char __RPC_FAR *host_name;
    int pid;
    };
typedef struct Co_connected_msg Co_connected_msg;

struct  Co_scope_msg
    {
    int flags;
    int ref;
    int link;
    int cycles;
    int pts;
    int autoOn;
    unsigned char __RPC_FAR *name;
    unsigned char __RPC_FAR *pins;
    double val;
    double start;
    double stop;
    double samp;
    double vmin;
    double vmax;
    double vreso;
    };
typedef struct Co_scope_msg Co_scope_msg;

struct  Co_scope_result
    {
    int errnum;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()][unique] */ Co_scope_msg __RPC_FAR *changes;
        }	Co_scope_result_u;
    };
typedef struct Co_scope_result Co_scope_result;

typedef struct  REQUEST
    {
    int nSerial;
    int type;
    /* [switch_is] */ /* [switch_type] */ union 
        {
        /* [case()][unique] */ Co_OPEN_MSG __RPC_FAR *openMessage;
        /* [case()] */ int __RPC_FAR *i2;
        /* [case()] */ int __RPC_FAR *i3;
        /* [case()] */ int __RPC_FAR *i4;
        /* [case()][unique] */ Co_READ_MSG __RPC_FAR *readWaveformMessage;
        /* [case()][unique] */ Co_WRITE_MSG __RPC_FAR *writeMessage;
        /* [case()][unique] */ Co_READ_MSG __RPC_FAR *readResourcesMessage;
        /* [case()] */ int __RPC_FAR *i8;
        /* [case()] */ int __RPC_FAR *i9;
        /* [case()][unique] */ Co_scope_msg __RPC_FAR *scopeMessage;
        /* [case()] */ int __RPC_FAR *i11;
        /* [case()][unique] */ Co_addr_range_msg __RPC_FAR *addressRangeMessage;
        /* [case()][unique] */ Co_pinlist_msg __RPC_FAR *pinlistMsg;
        /* [case()][unique] */ Co_connected_msg __RPC_FAR *connectedMsg;
        }	REQUEST_u;
    }	REQUEST;

typedef int __RPC_FAR *RESULT;



extern RPC_IF_HANDLE __MIDL_itf_IWaveConnectTester_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_IWaveConnectTester_0000_v0_0_s_ifspec;

#ifndef __IWaveConnectTester_INTERFACE_DEFINED__
#define __IWaveConnectTester_INTERFACE_DEFINED__

/* interface IWaveConnectTester */
/* [helpstring][uuid][object] */ 


EXTERN_C const IID IID_IWaveConnectTester;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("B79509F0-3B56-11d5-A924-0020485B24A2")
    IWaveConnectTester : public IUnknown
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE clientRequest( 
            /* [in] */ struct REQUEST __RPC_FAR *req,
            /* [out] */ RESULT __RPC_FAR *pResult) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE freeResult( 
            /* [in] */ RESULT result) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE cancelRequest( 
            /* [in] */ int nSerial) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IWaveConnectTesterVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IWaveConnectTester __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IWaveConnectTester __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IWaveConnectTester __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *clientRequest )( 
            IWaveConnectTester __RPC_FAR * This,
            /* [in] */ struct REQUEST __RPC_FAR *req,
            /* [out] */ RESULT __RPC_FAR *pResult);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *freeResult )( 
            IWaveConnectTester __RPC_FAR * This,
            /* [in] */ RESULT result);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *cancelRequest )( 
            IWaveConnectTester __RPC_FAR * This,
            /* [in] */ int nSerial);
        
        END_INTERFACE
    } IWaveConnectTesterVtbl;

    interface IWaveConnectTester
    {
        CONST_VTBL struct IWaveConnectTesterVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IWaveConnectTester_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IWaveConnectTester_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IWaveConnectTester_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IWaveConnectTester_clientRequest(This,req,pResult)	\
    (This)->lpVtbl -> clientRequest(This,req,pResult)

#define IWaveConnectTester_freeResult(This,result)	\
    (This)->lpVtbl -> freeResult(This,result)

#define IWaveConnectTester_cancelRequest(This,nSerial)	\
    (This)->lpVtbl -> cancelRequest(This,nSerial)

#endif /* COBJMACROS */


#endif 	/* C style interface */



HRESULT STDMETHODCALLTYPE IWaveConnectTester_clientRequest_Proxy( 
    IWaveConnectTester __RPC_FAR * This,
    /* [in] */ struct REQUEST __RPC_FAR *req,
    /* [out] */ RESULT __RPC_FAR *pResult);


void __RPC_STUB IWaveConnectTester_clientRequest_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IWaveConnectTester_freeResult_Proxy( 
    IWaveConnectTester __RPC_FAR * This,
    /* [in] */ RESULT result);


void __RPC_STUB IWaveConnectTester_freeResult_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IWaveConnectTester_cancelRequest_Proxy( 
    IWaveConnectTester __RPC_FAR * This,
    /* [in] */ int nSerial);


void __RPC_STUB IWaveConnectTester_cancelRequest_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IWaveConnectTester_INTERFACE_DEFINED__ */


/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
