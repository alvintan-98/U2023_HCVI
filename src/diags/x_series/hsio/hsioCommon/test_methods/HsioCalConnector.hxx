//
// HsioCalConnector.hxx
// Kurt R. Bunce
// Sept 24, 2009
// 
// A class to connect the calibration resources on the Hsio
// 
#ifndef  DCV_HSIO_CAL_CONNECTOR_HXX
#define DCV_HSIO_CAL_CONNECTOR_HXX


#include "Pgid.hxx"               // pin groups

class HsioCalConnector
{
    EV_Pgid m_pg;
public:
    // HsioCalConnector (int32 tcn);  // tester channel number converted t a pin group
    HsioCalConnector (EV_Pgid pg); // pin group passed directly to tr_write_int
    virtual ~HsioCalConnector (void);
    typedef enum 
    {
        // A/D Positive Inputs
        VREF3V0, P2V5INT, VREF2V5LVL, VREF2V5, POS_GND, CAL_HS, CAL_HF, 
        PMU_MON, REF_DAC1, REF_DAC0, 
        // A/D Negative Inuts
        NEG_GND, NEG_CAL_HS, INSTR_DZ, CAL_LS, 
        // Meter Relays
        DMM_VIN, DMM_RSEN, 
        // Resistor Source One of these must be present
        RCAL_VREF, RCAL_GND,  
        // Current Calibration Resistors, If any, choose one from each line.
        RCAL_FRC, RCAL_SEN, 
        RCAL_65, RCAL_250, RCAL_1K, RCAL_4K, 
        // Terminates an array
        CPOINT_LAST 
    } ConnectPoint;
    void connect (ConnectPoint *pts);
};

#endif // DCV_HSIO_CAL_CONNECTOR_HXX
