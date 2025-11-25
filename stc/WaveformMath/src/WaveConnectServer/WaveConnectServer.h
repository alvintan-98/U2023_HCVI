/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Thu Jun 14 12:35:49 2001
 */
/* Compiler settings for C:\Program Files\Microsoft Visual Studio\MyProjects\WaveConnectServer\WaveConnectServer.idl:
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

#ifndef __WaveConnectServer_h__
#define __WaveConnectServer_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IWaveConnectServer_FWD_DEFINED__
#define __IWaveConnectServer_FWD_DEFINED__
typedef interface IWaveConnectServer IWaveConnectServer;
#endif 	/* __IWaveConnectServer_FWD_DEFINED__ */


#ifndef __WaveConnectServer_FWD_DEFINED__
#define __WaveConnectServer_FWD_DEFINED__

#ifdef __cplusplus
typedef class WaveConnectServer WaveConnectServer;
#else
typedef struct WaveConnectServer WaveConnectServer;
#endif /* __cplusplus */

#endif 	/* __WaveConnectServer_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"
#include "IWaveConnectTester.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

/* interface __MIDL_itf_WaveConnectServer_0000 */
/* [local] */ 


extern RPC_IF_HANDLE __MIDL_itf_WaveConnectServer_0000_v0_0_c_ifspec;
extern RPC_IF_HANDLE __MIDL_itf_WaveConnectServer_0000_v0_0_s_ifspec;

#ifndef __IWaveConnectServer_INTERFACE_DEFINED__
#define __IWaveConnectServer_INTERFACE_DEFINED__

/* interface IWaveConnectServer */
/* [unique][helpstring][uuid][object] */ 


EXTERN_C const IID IID_IWaveConnectServer;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("57635F98-526E-4C9C-BB79-BC8CA12B2FE7")
    IWaveConnectServer : public IDispatch
    {
    public:
        virtual HRESULT STDMETHODCALLTYPE Register( 
            /* [in] */ IWaveConnectTester __RPC_FAR *tester,
            int hasHardwareAccess,
            int sessionNumber,
            int maximumConnections) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE Unregister( 
            /* [in] */ IWaveConnectTester __RPC_FAR *tester) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE FireChangeNotification( void) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE GetReceiveBufferSize( 
            /* [out] */ int __RPC_FAR *bufferSize) = 0;
        
        virtual HRESULT STDMETHODCALLTYPE SetReceiveBufferSize( 
            /* [in] */ int bufferSize) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IWaveConnectServerVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            IWaveConnectServer __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            IWaveConnectServer __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            IWaveConnectServer __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfoCount )( 
            IWaveConnectServer __RPC_FAR * This,
            /* [out] */ UINT __RPC_FAR *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfo )( 
            IWaveConnectServer __RPC_FAR * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo __RPC_FAR *__RPC_FAR *ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetIDsOfNames )( 
            IWaveConnectServer __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR __RPC_FAR *rgszNames,
            /* [in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID __RPC_FAR *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Invoke )( 
            IWaveConnectServer __RPC_FAR * This,
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID riid,
            /* [in] */ LCID lcid,
            /* [in] */ WORD wFlags,
            /* [out][in] */ DISPPARAMS __RPC_FAR *pDispParams,
            /* [out] */ VARIANT __RPC_FAR *pVarResult,
            /* [out] */ EXCEPINFO __RPC_FAR *pExcepInfo,
            /* [out] */ UINT __RPC_FAR *puArgErr);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Register )( 
            IWaveConnectServer __RPC_FAR * This,
            /* [in] */ IWaveConnectTester __RPC_FAR *tester,
            int hasHardwareAccess,
            int sessionNumber,
            int maximumConnections);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Unregister )( 
            IWaveConnectServer __RPC_FAR * This,
            /* [in] */ IWaveConnectTester __RPC_FAR *tester);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *FireChangeNotification )( 
            IWaveConnectServer __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetReceiveBufferSize )( 
            IWaveConnectServer __RPC_FAR * This,
            /* [out] */ int __RPC_FAR *bufferSize);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *SetReceiveBufferSize )( 
            IWaveConnectServer __RPC_FAR * This,
            /* [in] */ int bufferSize);
        
        END_INTERFACE
    } IWaveConnectServerVtbl;

    interface IWaveConnectServer
    {
        CONST_VTBL struct IWaveConnectServerVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IWaveConnectServer_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IWaveConnectServer_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IWaveConnectServer_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IWaveConnectServer_GetTypeInfoCount(This,pctinfo)	\
    (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo)

#define IWaveConnectServer_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo)

#define IWaveConnectServer_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)

#define IWaveConnectServer_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)


#define IWaveConnectServer_Register(This,tester,hasHardwareAccess,sessionNumber,maximumConnections)	\
    (This)->lpVtbl -> Register(This,tester,hasHardwareAccess,sessionNumber,maximumConnections)

#define IWaveConnectServer_Unregister(This,tester)	\
    (This)->lpVtbl -> Unregister(This,tester)

#define IWaveConnectServer_FireChangeNotification(This)	\
    (This)->lpVtbl -> FireChangeNotification(This)

#define IWaveConnectServer_GetReceiveBufferSize(This,bufferSize)	\
    (This)->lpVtbl -> GetReceiveBufferSize(This,bufferSize)

#define IWaveConnectServer_SetReceiveBufferSize(This,bufferSize)	\
    (This)->lpVtbl -> SetReceiveBufferSize(This,bufferSize)

#endif /* COBJMACROS */


#endif 	/* C style interface */



HRESULT STDMETHODCALLTYPE IWaveConnectServer_Register_Proxy( 
    IWaveConnectServer __RPC_FAR * This,
    /* [in] */ IWaveConnectTester __RPC_FAR *tester,
    int hasHardwareAccess,
    int sessionNumber,
    int maximumConnections);


void __RPC_STUB IWaveConnectServer_Register_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IWaveConnectServer_Unregister_Proxy( 
    IWaveConnectServer __RPC_FAR * This,
    /* [in] */ IWaveConnectTester __RPC_FAR *tester);


void __RPC_STUB IWaveConnectServer_Unregister_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IWaveConnectServer_FireChangeNotification_Proxy( 
    IWaveConnectServer __RPC_FAR * This);


void __RPC_STUB IWaveConnectServer_FireChangeNotification_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IWaveConnectServer_GetReceiveBufferSize_Proxy( 
    IWaveConnectServer __RPC_FAR * This,
    /* [out] */ int __RPC_FAR *bufferSize);


void __RPC_STUB IWaveConnectServer_GetReceiveBufferSize_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


HRESULT STDMETHODCALLTYPE IWaveConnectServer_SetReceiveBufferSize_Proxy( 
    IWaveConnectServer __RPC_FAR * This,
    /* [in] */ int bufferSize);


void __RPC_STUB IWaveConnectServer_SetReceiveBufferSize_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __IWaveConnectServer_INTERFACE_DEFINED__ */



#ifndef __WAVECONNECTSERVERLib_LIBRARY_DEFINED__
#define __WAVECONNECTSERVERLib_LIBRARY_DEFINED__

/* library WAVECONNECTSERVERLib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_WAVECONNECTSERVERLib;

EXTERN_C const CLSID CLSID_WaveConnectServer;

#ifdef __cplusplus

class DECLSPEC_UUID("1299E636-06B7-47F6-AE57-04FD92ED8EC2")
WaveConnectServer;
#endif
#endif /* __WAVECONNECTSERVERLib_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
