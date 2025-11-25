//////////////////////////////////////////////////////////////////////
//             Copyright 2011, LTX -Credence
//
// Author: Jim Panopulos
// evxio_suppot.h  --  support file for the evx_io nic process.  
// Keep seperate from evxio.hxx for compile reasons.
//
// HISTORY:
//   yymmdd    name   description
//   --------------------------------------------------------------
//  
//
//////////////////////////////////////////////////////////////////////

#ifndef EVXIO_SUPPORT_H
#define EVXIO_SUPPORT_H

#include "evxa/evxa_error_support.h"
#include "mtplib/error_msg_support.h"
#include "include/sock_ipc.hxx"
#include <vector>
#include <memory>


// Error Client Class
class EVX_ErrorClientElem : public SOCK_IPC
{
private:
    EVX_ERROR_CONNECTION m_connectionType;

    EVX_ErrorClientElem();  // private so not used


public:
    EVX_ErrorClientElem(int fd);
    EVX_ErrorClientElem(const EVX_ErrorClientElem &other);  // Need copy constructor
    ~EVX_ErrorClientElem();
    EVX_ErrorClientElem& operator = (const EVX_ErrorClientElem &other);
    void AddConnectionType(EVX_ERROR_CONNECTION err_connection);
    SOCK_IPC *GetSock();
    bool IsInternalConnection();  // true if connected to errorTool or internal system software tool...
};

typedef std::vector<std::unique_ptr<EVX_ErrorClientElem>> EVX_pErrorClientList;


class EVX_ErrorInterchange
{
private:
    EVX_ErrorInterchange();  // private constructor for singleton
    EVX_ErrorInterchange(const EVX_ErrorInterchange &);
    ~EVX_ErrorInterchange();
    EVX_ErrorInterchange& operator = (const EVX_ErrorInterchange &);

    void InterchangeSeverity(const UTL_ERR_SEVERITY &utl_severity, EVX_ERR_SEVERITY &evx_severity);
    void InterchangeErrorResponseFromInternal(const err_recv_rec &utl_rec, evx_err_recv_rec &evx_rec);
    void InterchangeButtonFromInternal(const int &utl_button, EVX_ERROR_BUTTON_TYPE &evxa_button);
    void InterchangeButtonFromExternal(const EVX_ERROR_BUTTON_TYPE &evxa_button, int &utl_button);
    void InterchangeMTypeFromInternal(const signed int &utl_mtype, EVX_ERROR_MTYPE &evxa_mtype);
    void InterchangeMTypeFromExternal(const EVX_ERROR_MTYPE &evxa_mtype, signed int &utl_mtype);


    static EVX_ErrorInterchange *m_singleInterchange;

public:
    static EVX_ErrorInterchange* instance();
    void InterchangeMsgRec(const DSP_MSG &utl_msg, DSP_MSG &evx_msg);
    void InterchangeErrorResponse(const DSP_MSG &orig_msg, DSP_MSG &new_msg, bool internal_conn);
    void InterchangeErrorResponseFromExternal(const evx_err_recv_rec &evx_rec, err_recv_rec &utl_rec);
};


#endif // EVXIO_SUPPORT_H
