
#include <TestProg_TRIL.hxx>


/* ***************************************************************************** */

EV_HeaderId EV_HeaderId::
Allocate (const EVO_SignalHeader &obj)
{
    EV_GenericIDArray &List = EV_CURTP -> Stage2 () -> GetHeaderList ();
    return List.Allocate ((const BaseSharedObject&)obj);
}

/* ***************************************************************************** */

EV_HeaderId EV_HeaderId::
Replace (const EVO_SignalHeader &obj, int id)
{
    EV_GenericIDArray &List = EV_CURTP -> Stage2 () -> GetHeaderList ();
    return List.Replace ((const BaseSharedObject&)obj, id);
}

/* ***************************************************************************** */

void EV_HeaderId::
Deallocate (const EV_HeaderId &id)
{
    EV_GenericIDArray &List = EV_CURTP -> Stage2 () -> GetHeaderList ();
    List.Deallocate ((int) id);
}

/* ***************************************************************************** */

EV_HeaderId::
EV_HeaderId (const EVO_SignalHeader &obj)
{
    EV_GenericIDArray &List = EV_CURTP -> Stage2 () -> GetHeaderList ();
    header_id = List.Find ((const BaseSharedObject&)obj);		/* Only headers create themselves with static Allocate */
}

/* ***************************************************************************** */

EV_HeaderId::
EV_HeaderId (const EV_HeaderId &obj)
{
    header_id = obj.header_id;		/* Only headers create themselves with static Allocate */
}

/* ***************************************************************************** */

EVO_SignalHeader *EV_HeaderId::
GetHeader () const
{
    EV_GenericIDArray &List = EV_CURTP -> Stage2 () -> GetHeaderList ();
    return (EVO_SignalHeader*) List.GetCell (header_id);
}

/* ***************************************************************************** */

EVO_SignalHeader *EV_HeaderId::
GetHeader (const EV_HeaderId &id)
{
    EV_GenericIDArray &List = EV_CURTP -> Stage2 () -> GetHeaderList ();
    return (EVO_SignalHeader*) List.GetCell ((int) id);
}

/* ***************************************************************************** */


