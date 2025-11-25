#ifndef EVE_ANALOGRECEIVE_HXX
#define EVE_ANALOGRECEIVE_HXX
//
// Copyright (C) Trillium A Division of LTX 1996-97
//               ALL RIGHTS RESERVED
//
// Author: Mark Deome 
// Module: EVe_AnalogReceive.hxx
// Created: July 5, 1996.
// Description:  ETIC prototypes to support Analog Receive operations from
//               either the ASPU-HR or the ADCU.
//
// History:
//      2-10-97  -JFA-  Added support for the ADCU.

#include <etic/BaseEtic.hxx>
#include <STSupport.hxx>


class evc_ArrayId;


class EVe_AnalogReceive : public EVe_BaseEtic {
public:
    enum EVe_ARStatus {
        NoStatus    = 0x0,
        UsingHR     = 0x1,
        UsingADC    = 0x2,
        ReturnFloat = 0x4
    };
#if !TPA
    EVe_AnalogReceive (const EV_Pgid&   pgid,
                       int              num_points,
                       boolean          voltage_meas,
                       ev_ArrayId**  	results,
                       tr_float_t       i_value = 1.0,
                       const char*      i_type = NULL,
		       tr_float_t 	ref_value = TR_NO_FLOAT,
                       int              offset = 0);

    void SetAverage (int aver, int end_aver = -1);
#endif
    boolean GetResult() const;

    ETIC_DECLARATIONS(EVe_AnalogReceive);

private:
    int              Pgid;
    int              NumPins;
    short            Average;
    short            EndAverage;
    int              NumPoints;
    int              TPAHandle;
    int              Offset;
    tr_float_t       IValue;
    const char*      IType;
    boolean          NoError;
    int              WritePtr;
    int              ReadPtr;
    int              MaxSite;
    int              LastWritePtr;
    EVs_AnalogComm_t DataBuff[EVs_COMM_BUFF_SIZE];
    char             SiteConfig[ev_MaxSite + 1];
    boolean          VoltageMeas;
    ev_ArrayId**     Results;
    EVe_ARStatus     Stat;
    tr_float_t       RefValue;

    virtual void TriggerAfterHook() const;
    boolean      DetermineResource() const;

    void SetStatus(int bits);
    void ResetStatus(int bits);

};

#if !TPA
boolean ev_analog_receive(const EV_Pgid&   pgid,
                          int              num_points,
                          int              aver,
                          int              end_aver,
                          boolean          voltage_meas,
                          evc_ArrayId&      results);
#endif

#endif		/* ifndef EVE_ANALOGRECEIVE_HXX */
