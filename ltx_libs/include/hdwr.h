/* include file for hdwr.h
 *  11/11/91    Ruth    ANSI TASK FORCE
 *  01/30/91    Ruth    created for ansi
*/


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif
#ifdef _LTX_PROTOTYPES
extern VOID  reuse_ap_stmt (ENV *tm, STMT *s);
extern VOID  reuse_dp_stmt (ENV *tm, STMT *s);

#else /* not_LTX_PROTOTYPES */ 
extern VOID  reuse_ap_stmt ();
extern VOID  reuse_dp_stmt ();

#endif
#ifdef  _LTX_CXX
    }
#endif
