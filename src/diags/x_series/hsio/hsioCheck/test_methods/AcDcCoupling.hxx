// 
// AcDcCoupling.hxx
// Kurt R. Bunce
// March 15, 2010
// 
// This is a test of the switches that select AC or DC coupling between the Lodi and the DUT
// on the HSIO.

#ifndef   DCV_HSIO_ACDC_COUPLING_HXX
#define   DCV_HSIO_ACDC_COUPLING_HXX

#include "dcvTask.hxx"
#include "HsioKrbLibrary.hxx"
#include "HsioDcvLibrary.hxx"

class AcDcCoupling : public DcvTask
{
    HsioPinGroupFilter m_wires, m_lanes;
    void datalog (int Id, const char *subtitle, double expect, int wire = -1, double other = 0);
public:
    class TaskSetup : public dcvTaskSetup
    {
    public:
        TaskSetup (evc_Pgid cpg, DiagRegistry reg[]);
    };
    AcDcCoupling (TaskSetup &setup);
    virtual ~AcDcCoupling (void);
protected:
    virtual DcvStatus Test();
};

#endif // DCV_HSIO_ACDC_COUPLING_HXX
