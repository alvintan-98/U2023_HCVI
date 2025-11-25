//
// HsioKrbLibrary.hxx
// Kurt R. Bunce
// Sept. 21, 2009
// 
// common stuff shared between different tasks
// 

#ifndef DCV_HSIO_KRB_LIBRARY_HXX
#define DCV_HSIO_KRB_LIBRARY_HXX

#include "dcvTask.hxx"

class DlogIdCounter
{
    struct Item
    {
        UINT cur, inc;
    } stack[10], *ptr;
    UINT dl_inc;
    // bool used;
    void LogTitle (const char *title);
    void GoodTop (void);
public:
    DlogIdCounter (UINT inc, UINT dlg);
    void FirstTitle (const char *title);
    void StepTitle (const char *title);
    void PushTitle (const char *title, UINT inc);
    void PopTitle (void);
    void RestartTitle(void);
    int Tid (void);
};

// from_dcv_controller *fill_out
//     (const char *title, DcvRoutineTypes routine, int shift,
//      DiagRegistry reg[], int BPoint, evc_Pgid cpg);

class dcvTaskSetup: public from_dcv_controller
{
    void init (DiagRegistry reg[], evc_Pgid cpg);
public:
    iterList m_list;
    EV_Pgid m_pg;
    dcvTaskSetup 
        (DiagRegistry reg[], evc_Pgid cpg, DcvRoutineTypes routine);
    dcvTaskSetup (DiagRegistry reg[], evc_Pgid cpg);
    virtual ~dcvTaskSetup(void);
    // stuff from constructors of derived classes
    dcvTaskSetup *finish(std::string title, DcvRoutineTypes routine);
    dcvTaskSetup *finish(std::string title);
    void set_TCN_list(EV_Pgid pg);
};
class DcvResultConverter: public DiagCriteriaInt
{
public:
    DcvStatus result(void);
    DcvResultConverter (void);
    virtual ~DcvResultConverter (void);
};
#endif // DCV_HSIO_KRB_LIBRARY_HXX
