static char TIKeyHandler_hxx_Sccs_Id[80] = "@(#) TIKeyHandler.hxx 1.2 11/29/12 14:31:37   c TI";


 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIKeyHandler.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 03/19/08 12:26:28
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIKeyHandler.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIKeyHandler.hxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     02/07/08    Added TIKeyHandler                   ***/
/***   dvo  1.2     02/19/08    Add ANDROMEDA_TRACEID_REQUEST        ***/
/***                                                                 ***/
/***********************************************************************/
#if !defined(_TIKEYHANDLER_HXX_)
#define _TIKEYHANDLER_HXX_


#include "TWAC.hxx"

      enum KeyTypes { BT_REQUEST = 0,
                      MACID_REQUEST = 1,
                      PKI_REQUEST = 2,
                      KEY_REQUEST = 3,
                      ANDROMEDA_TRACEID_REQUEST
      }; // enum KeyTypes



#endif // _TIKEYHANDLER_HXX_
