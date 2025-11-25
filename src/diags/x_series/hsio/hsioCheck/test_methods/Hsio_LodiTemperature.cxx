//
// Hsio_LodiTemperature.cxx
// Oct 12, 2010
// Kurt R. Bunce
// 
// Moving The Lodi Temperature portion of Adel's Temperature test to the Common Directory
// so that we can run it from the verifier as well
// 
#include "HsioDcvLibrary.hxx"
#include <tm_globals.h>      // for EVt_CONNECTED_TO_TESTER

DcvStatus LodiTemperature (EV_Pgid pinId, double max_temp_value, int tid)
{
    EV_Pgid currPin;

    tester->DLogTestSubtitle(" LODI Temperature Test (ADC)");
    double min_temp_value = 5.0;
    int LodiNum=0; // Lodi number (0~7)
    //int32 ADC_MEAS_POS_SRC_SEL_WE=0x200000; // bit 21 Write Enable
    int32 ANY_BUSY=0x80000000; 
    int32 ADC_LODI0_TEMP=0x10000;// bit 16 Lodi0 temperature select, shifting this bit left will select the next LODI (0~7)
    int32 hsioInstPin = 0;  //0..255
    int32 dataToWrite=0;
    int32 errval, *errptr = &errval;
    // boolean busy=true;
    int maxCount=0;
    int32 temperature_int32;
    double voltage=0.0, Va=0.0, Vb=0.0;
    double gain, offset;
    HsioPinGroupFilter filtByLane(pinId, 2);
    evPinIterator pinInfoByLane(filtByLane.DlogGroup());
    int32 ADCSampleNum=1024; // number of ADC samples.
    int32 BPMUMON_Rstore, BPMUMD_Rstore, BPMUCHDIAG_Rstore;
    //int32 BPMUMON_WR=0x400, BPMUMD_WR=0x400, BPMUCHDIAG_WR=0x50;
            int32 BPMUMON_Msk=0x600, BPMUMD_Msk=0x600, BPMUCHDIAG_Msk=0xFF;
            int32 BPMUMON_WR=0x400, BPMUMD_WR=0x400, BPMUCHDIAG_WR=0x50;
    DcvStatus ret = DcvPass;
    int firstHsioRes = UTL_GetFirstHsioResource();

    pinInfoByLane.Start();
    for (currPin = pinInfoByLane.Next(); !pinInfoByLane.Done(); currPin = pinInfoByLane.Next()){  //Check group.
            if (tr_sp->reset_flag != EVs_RUN_MODE)
                    return( DcvHalted );

            int32 hsioChan = currPin.GetTCResource(1);
            int slot= getDigitalSlotNum( hsioChan);
            int pinOnCard=getPinNumberOnCard( hsioChan); //0~31

            LodiNum=pinOnCard>>2;// lanes 0~7
            hsioInstPin =  hsioChan - firstHsioRes; //0..255

            BPMUMD_Rstore = tr_read_int(TPA_0, BPMUMD, currPin, errptr); 
            //		setup the mux
            tr_write_int(BCHCTL, currPin, 0x3 , 0); //  Enable Channel selection by hardware control register
            tr_write_int(BCHSEL, currPin,  0x1<<pinOnCard, 0); // HW_CH_SEL
            dataToWrite=(ADC_LODI0_TEMP<<LodiNum);// | ADC_MEAS_POS_SRC_SEL_WE;
            tr_write_int(BADCMUXHI, currPin, dataToWrite, 0); // set the ADC MuX to the right Lodi
            tr_write_int(BADCMUXLO, currPin, 0x8 , 0); // Tied to Ground
            tr_write_int(BPMUMD, currPin,  0x600, 0); // Calibration bypassed on PMU_ADC measurement

            const double
                v75 = 2.05, // sensor voltage at 75 degrees
                gain = -4.0e-3;
            double temperature = 62.5;
            if (EVt_CONNECTED_TO_TESTER)
                temperature = 75 + (HsioAdcInputVoltage(currPin) - v75) / gain;
//             gain = -242.72;
//             offset = 571.12;
//             double temperature = (voltage * gain) + offset ;
            // We are seeing a 750 uS to 1mS delay on the datalogging.
            if (!tester->DLog (tid, "Lodi Temperature", temperature,
                   min_temp_value, max_temp_value, U_deg_C, NULL, slot, getPinNumberOnCard( hsioChan)))
                ret = DcvFail;
            tr_write_int(BCHCTL, currPin, 0x2 , 0); //  Disable Channel selection by hardware control register
            tr_write_int(BPMUMD, currPin, (BPMUMD_Rstore&BPMUMD_Msk) | BPMUMD_WR, 0); // Restore
            waitForBpestBusy(currPin, BPEST_ANY_BUSY);
    }
    return ret;
}
