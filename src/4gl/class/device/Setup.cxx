//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: PinType.cxx
// Created: Oct 24, 1994
// Description:
//

#include <Device.hxx>
#include "TestProg.hxx"

EVO_SetupConnection::
EVO_SetupConnection(const char *name) :
   BaseSymbol(name, EV_CONNECTION_SETUP),
   Connect(),
   Disconnect()
{

    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    Connect.SetNull(); 
    Disconnect.SetNull(); 
    EV_CURTP -> SetChangeFlags (EVG_LB_CHANGED_AND_NEEDS_RESOLVE);

}

EVO_SetupConnection::
EVO_SetupConnection() :
   BaseSymbol(EV_CONNECTION_SETUP),
   Connect(),
   Disconnect()
{

    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    Connect.SetNull(); 
    Disconnect.SetNull(); 
    EV_CURTP -> SetChangeFlags (EVG_LB_CHANGED_AND_NEEDS_RESOLVE);

}

EVO_SetupConnection::
EVO_SetupConnection( const EVO_SetupConnection &conn ) :
   BaseSymbol(conn),
   Connect(conn.Connect),
   Disconnect(conn.Disconnect)
{

    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    EV_CURTP -> SetChangeFlags (EVG_LB_CHANGED_AND_NEEDS_RESOLVE);

}

EVO_SetupConnection::
~EVO_SetupConnection()
{

    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    EV_CURTP -> SetChangeFlags (EVG_LB_CHANGED_AND_NEEDS_RESOLVE);

}

EVO_BaseMid *EVO_SetupConnection::
GetConnectPtr()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    EVO_BaseMid *rval = (EVO_BaseMid *)Connect.dref();

    return rval;
}

const char *EVO_SetupConnection::
GetConnectName() const
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    BaseSymbol *bb = Connect.dref();
    if ( bb != NULL )
    {
        return bb->GetName();
    }
    else
    {
        return NULL;
    }
}

EVO_BaseMid *EVO_SetupConnection::
GetDisconnectPtr()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    EVO_BaseMid *rval = (EVO_BaseMid *) Disconnect.dref();

    return rval;
}

const char *EVO_SetupConnection::
GetDisconnectName() const
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    BaseSymbol *bb = Disconnect.dref();
    if ( bb != NULL )
    {
        return bb->GetName();
    }
    else
    {
        return NULL;
    }
}

void EVO_SetupConnection::
PutMid( BaseSymbolPtr &midp, const char *name )
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    EV_CURTP -> SetChangeFlags (EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
    midp.SetNull(); 
}

void EVO_SetupConnection::
DebugDump__vtl(FILE *file, unsigned int indent, const char*) const
{
    fprintf(file,"%sDebugDump of EVO_SetupConnection %s %s\n", EV_NS(Indent(indent)), EV_NS(GetFullName()), EV_NS(to_cmd_line()));
    BaseSymbol::DebugDump__vtl(file, indent+2);
    fprintf(file,"%sConnect=%s\n",EV_NS(Indent(indent+1)),EV_NS(GetConnectName()));
    fprintf(file,"%sDisconnect=%s\n",EV_NS(Indent(indent+1)),EV_NS(GetDisconnectName()));
    fprintf(file,"%sEnd of DebugDump of EVO_SetupConnection %s\n",
            EV_NS(Indent(indent)),EV_NS(GetFullName()));
}

