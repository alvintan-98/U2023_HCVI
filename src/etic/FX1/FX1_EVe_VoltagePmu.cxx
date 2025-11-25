/****************************************************************************
    Created:   Rajshri

    Module: FX1_EVe_VoltagePmu.cxx
   
    Description:

    History:
    
*******************************************************************************/

#include <etic/EVe_VoltagePmu.hxx>
#include <etic/FX1_EVe_Utilities.hxx>

#if defined TPA

#include <reg_exceptions.h>
#include <ev_TM_vi.hxx>

extern void eve_connect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float delay);
extern void eve_disconnect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float delay);
extern tr_error_codes_t eve_get_connect(const EV_Pgid& pin_def, ev_RTLS_relays& relay_cntl, float delay);

extern void eve_connect_pin(evTestCh channel, ev_RTLS_relays relay_cntl, float delay);
extern void eve_disconnect_pin(evTestCh channel, ev_RTLS_relays relay_cntl, float delay);
extern void eve_get_connect_pin(evTestCh channel, ev_RTLS_relays& relay_cntl, float& delay);

extern void eve_get_current_pmu(EV_Pgid PinDef, ev_multi_float& Value, float& V_Range, float& I_Range, float& Clamp_Lo,
                          float& Clamp_Hi, ev_RTLS_on_off& State, float& Delay);

#define EVr_VRANGE_OFFSET   0e-3    /* Buffer for choosing voltage range */

void eve_get_voltage_pmu(EV_Pgid PinDef, ev_multi_float& Value, float& V_Range, float& I_Range,
             float& Clamp_Lo, float& Clamp_Hi, ev_RTLS_on_off& State, float& Delay);

void eve_GetCPMUs(EV_Pgid PinDef, evTestCh *cpmu_list, unsigned short *chan_num); 
void eve_GetChanSiteLists(EV_Pgid PinDef,
                      evTestCh *l1,ev_SiteNumber *s1, unsigned short *chan_num1,
                      evTestCh *l2,ev_SiteNumber *s2, unsigned short *chan_num2,
                      evTestCh *l3,ev_SiteNumber *s3, unsigned short *chan_num3,
                      evTestCh *l4,ev_SiteNumber *s4, unsigned short *chan_num4);

// This routine returns the delay based on the user's Force Voltage range
tr_float_t EVe_GetVForceDelay( int range ){

    tr_float_t force_delay = 0.0;

    switch (range){
            case EVr_PPMU_2UA_RANGE:  
		 force_delay = 200e-6; 
		 break;
            case EVr_PPMU_20UA_RANGE:
	         force_delay = 50e-6; 
		 break;
            case EVr_PPMU_200UA_RANGE:
            case EVr_PPMU_2MA_RANGE:
            case EVr_PPMU_25MA_RANGE:
	         force_delay = 30e-6; 
		 break;
                 default: 
		 force_delay = 200e-6; 
		 break;
    }
return force_delay;
}

// This routine returns the delay based on the user's Voltage Meas range
tr_float_t EVe_GetVMeasDelay( int range ){

    tr_float_t meas_delay = 0.0;

    switch (range){
            case 0x0:  
            case 0x1:                // 2uA range
		 meas_delay = 2.1e-3; 
		 break;
            case 0x2:                // 20uA range
	         meas_delay = 220e-6; 
		 break;
            case 0x3:               // 200uA range
	         meas_delay = 50e-6; 
		 break;
            case 0x4:               // 2mA range
            case 0x5:               // 25mA range  
	         meas_delay = 35e-6; 
		 break;
                 default: 
		 meas_delay = 2.1e-3; 
		 break;
    }
return meas_delay;
}

void EVe_VoltagePmu::
Execute()
{
    
    if(I_SPECIFIED(Averages))
        MAX_AVERAGE(Averages);
    TPADone = FALSE;
    if (Action == GET) {

        RTTS_TRACE8(EV_GET_VOLTAGE_PMU,"EVe_VoltagePmu::Execute-GET($d, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x)",
               (int)PinDef, &Value, &V_Range, &I_Range, &Clamp_Lo, &Clamp_Hi, &State, &Delay);

        eve_get_voltage_pmu(PinDef, Value, V_Range, I_Range, Clamp_Lo, Clamp_Hi, State, Delay);

        RTTS_TRACE0(EV_GET_VOLTAGE_PMU,"EVe_VoltagePmu::Execute-GET complete");

    }
    else if (Action == SET) {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- SET", __FILE__, __LINE__, this );

    
    tr_float_t new_vrange, new_clamp_lo = TR_NO_FLOAT, new_clamp_hi = TR_NO_FLOAT;
    tr_float_t value = TR_NO_FLOAT;

    ev_multi_float::GT_State value_state = Value.GetState();

    tr_float_t delay = EVr_DELAY_VALUE(Delay, EVr_PMU_POWER_STATE_DELAY);
    if (delay < EVr_PMU_POWER_STATE_DELAY)
        delay = EVr_PMU_POWER_STATE_DELAY;

    RTTS_TRACE8(EV_VOLTAGE_PMU,"EVe_VoltagePmu::Execute-SET(%d, %g, %g, %g, %g, %g, %d, %g)",
            (int)PinDef, (float)Value, V_Range, I_Range, Clamp_Lo, Clamp_Hi, State, delay);

    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;
    
    eve_GetCPMUs(PinDef, cpmu_list, &chan_num);

    ev_SiteIterator SiteIter(cxt -> ActiveSites);
    ev_SiteNumber FirstSite = SiteIter.Start();
    if (value_state != ev_multi_float::GT_NO_CHANGE)                   // get proper force value
        value = Value.GetValue(FirstSite);
    else
        value = TR_NO_FLOAT;

    if (F_SPECIFIED(V_Range))
        new_vrange = V_Range;
    else
        new_vrange = value;
    // NEED_REPLACE - There are up to 4 CPMUs - don't see this gets used anywhere
    //                will come back here if there's any problem relating to this PMU delay
    if (F_SPECIFIED(delay)) 
        ev_conf.SetPmuDelay( 0 , delay); // Always use unit 1

    int SeqMode = 0;
    if (State != OO_NC) {
        switch (State) {
                case DISCONN:    SeqMode = 0x10; break;
                case REMOVE:     SeqMode = 0x30; break;
                case APPLY:      SeqMode = 0x3;  break;
                case CONN:       SeqMode = 0x1;  break;
                case POWER_DOWN: SeqMode = 0x20; break;
                case POWER_UP:   SeqMode = 0x2;  break;
                default:         break;
        }
        if (F_SPECIFIED(value)) 
        {
            ev_VISettings vis1;
            vis1.ForceMode = ev_VISettings::VOLTAGE;
            vis1.ForceValue = 0.0;
            vis1.ForceRange = F_SPECIFIED (new_vrange) ? new_vrange : 7.999;
            if(F_SPECIFIED(Clamp_Lo))
                vis1.ClampMin = Clamp_Lo;
            if(F_SPECIFIED(Clamp_Hi))
                vis1.ClampMax = Clamp_Hi;
            vis1.Bandwidth = ev_VISettings::LOW_BANDWIDTH;
            ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis1, NULL, FALSE);
        }
    }

    if (SeqMode & 0x1) {                                // Connect
        evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
        evWrite (PERLY, PinDef, EVr_CAL_RELAY_ON);     // CAL relay on (BUS_RLY_0)
    }

    // POWER_UP and CONN must connect these relays LTXun06883
    if (SeqMode & 0x3) {                                // Connect and Power up
/*
        evWriteDigital(PECAL, PinDef, EVr_DPMTX_RELAY_ON, Digital_Pins);
        EVe_TH_Matrix (EVe_SCMConnect, PinDef, EVe_DPSZeroOhm);
        ev_delay (1.5e-3); // Wait for relay to settle
*/
        evWrite (PECAL, PinDef, EVr_PMU_RELAY_ON); //Analog1 relay on
        //connect ovi as CPMU to analog bus 
        ev_VISettings abus;
        abus.AbusMode = ev_VISettings::ABUS_ON;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
        ev_delay (1.0e-3); //wait 1ms for relay to settle  
    }

    if (SeqMode & 0x2) {                                // Power up
        //turn gate off
        // power down for relay sequence
        ev_VISettings vis_gate;
        vis_gate.Gate = ev_VISettings::GATE_OFF;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate,NULL, FALSE);
    }
    if (SeqMode & 0x10) {                               // Disconnect
        evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
        evWrite (PERLY, PinDef, EVr_CAL_RELAY_OFF); //disconnect bus
        ev_delay (100e-6); 
    }

    if (SeqMode & 0x20) {                               // Power down
        //turn gate off
        ev_VISettings vis_gate;
        vis_gate.Gate = ev_VISettings::GATE_OFF;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate,NULL, FALSE);
    }

    if (SeqMode & 0x10) {                               // Disconnect
	evWrite (PECAL, PinDef, EVr_PMU_RELAY_OFF); //disconnect from analog bus
        evWrite (PERLY, PinDef, EVr_CAL_RELAY_OFF); //CAL relay off
    }

    // POWER_DOWN and DISCONN must connect these relays LTXun06883
    if (SeqMode & 0x30) {                               // Disconnect and Power down
       evWrite (PECAL, PinDef, EVr_PMU_RELAY_OFF);
       //disconnect ovi from analog bus
       ev_VISettings abus;
       abus.AbusMode = ev_VISettings::ABUS_OFF;
       ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
    }

    if (SeqMode & 0x1)
        eve_connect(PinDef, PMU, 2e-3);
    if (SeqMode & 0x2) {
        //turn gate on
        ev_VISettings vis_gate;
        vis_gate.Gate = ev_VISettings::GATE_ON;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);
    }
    
    ev_VISettings vis4;
    if(F_SPECIFIED(value))
    {
        vis4.ForceValue = value;
        vis4.ForceMode = ev_VISettings::VOLTAGE;
        vis4.ForceRange = new_vrange;
    }
    if (F_SPECIFIED(I_Range))
    {
        vis4.MeasRange = I_Range;
        vis4.MeasMode  = ev_VISettings::CURRENT;
    }
    if(F_SPECIFIED(Clamp_Lo))
        vis4.ClampMin = Clamp_Lo;
    if(F_SPECIFIED(Clamp_Hi))
        vis4.ClampMax = Clamp_Hi;
    if(F_SPECIFIED(value) || F_SPECIFIED(I_Range))
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis4, NULL, FALSE);

    ev_delay (delay);                                  // user specified delay

    RTTS_TRACE0(EV_VOLTAGE_PMU,"EVe_VoltagePmu::Execute-SET complete");


    }
    else if (Action == MEASURE)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- MEASURE", __FILE__, __LINE__, this );

    RTTS_TRACE5(EV_MEASURE_VOLTAGE_PMU,"EVe_VoltagePmu::Execute-MEASURE(%d, %f, %d, %f, %d)",
            (int)PinDef, V_Range, Averages, Delay, State);

    if (!(EV_IsPin(PinDef)))     // only a single pin is allowed
    {
	TPADone = TRUE;
        return;
    }

    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;
    //get CPMU list
    eve_GetCPMUs(PinDef, cpmu_list, &chan_num);
    ev_VISettings vis_gate;
    vis_gate.Gate = ev_VISettings::GATE_OFF;
    if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);
        evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
        ev_delay(400e-6);  
    }

    
    evTestCh       l1[ev_MaxSite],l2[ev_MaxSite], l3[ev_MaxSite], l4[ev_MaxSite];      //one pin at a time
    ev_SiteNumber  s1[ev_MaxSite],s2[ev_MaxSite], s3[ev_MaxSite], s4[ev_MaxSite];      //one pin at a time
    unsigned short chan_num1=0,chan_num2=0,chan_num3=0,chan_num4=0;

    //get channel list and site list for each cage - 4 cages
    eve_GetChanSiteLists(PinDef,l1,s1,&chan_num1,l2,s2,&chan_num2,l3,s3,&chan_num3,l4, s4,&chan_num4);

    //Make 4 measurements max for each RPC
    float          res[MAX_CPMU];
    evTestCh       vi_chan_list[MAX_CPMU]; //CPMU list per RPC
    evTestCh       test_chan_list[MAX_CPMU]; //test chan list per RPC
    ev_SiteNumber  site_list[MAX_CPMU];      //site list per RPC
    unsigned short ch_num = 0;
    ev_VISettings  meas;

    if(chan_num)
    {           
        //connect all CPMUs to analog bus
        ev_VISettings abus;
        abus.AbusMode = ev_VISettings::ABUS_ON;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
        ev_delay (1.0e-3); 
    }
    for(int i1=0,i2=0,i3=0,i4=0;i1<chan_num1||i2<chan_num2||i3<chan_num3||i4<chan_num4;)
    {
        ch_num = 0;
        if(i1 < chan_num1)
        {
            //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
            evWrite(PECAL, l1[i1],EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_PmuPreConnect(l1[i1], State, cpmu_list[ch_num]); //Take out gate parameter      
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l1[i1];
            site_list[ch_num] = s1[i1];
            ch_num++;
            i1++;
        }
        if(i2 < chan_num2)
        {
            //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
            evWrite(PECAL, l2[i2], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_PmuPreConnect(l2[i2], State, cpmu_list[ch_num]); //Take out gate parameter 
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l2[i2];
            site_list[ch_num] = s2[i2];
            ch_num++;
            i2++;
        }
        if(i3 < chan_num3)
        {
            //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
            evWrite(PECAL, l3[i3], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_PmuPreConnect(l3[i3], State, cpmu_list[ch_num]); //Take out gate parameter 
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l3[i3];
            site_list[ch_num] = s3[i3];
            ch_num++;
            i3++;
        }
        if(i4 < chan_num4)
        {
            //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
            evWrite(PECAL, l4[i4], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_PmuPreConnect(l4[i4], State, cpmu_list[ch_num]); //Take out gate parameter 
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l4[i4];
            site_list[ch_num] = s4[i4]; 
            ch_num++;
            i4++; 
        }

        if (F_SPECIFIED (Delay))
            meas.MeasDelay = Delay;
        meas.MeasRange = V_Range; //Don't check if V_Range is specified - it may be auto range
        if(I_SPECIFIED(Averages))
            meas.MeasAverage = Averages;
        meas.MeasMode = ev_VISettings::VOLTAGE;
        ev_vi_action_execute(vi_chan_list, ch_num, VI_SET_AND_MEASURE, &meas, res);
        meas.Init();
        for(int i =0; i < ch_num; i++)
        {
	  if (tr_sp -> hwp_to_hw)        
            Measurement[site_list[i]] = res[i];
	  else
            Measurement[site_list[i]] = EVe_simulated_user_result;

        // perform any post-measurement relay sequencing
            ev_PmuPostConnect(test_chan_list[i], State, vi_chan_list[i]);
        }
    }//for

    if(chan_num)
    {           
        //disconnect all CPMUs from analog bus
        ev_VISettings disconn;
        disconn.AbusMode = ev_VISettings::ABUS_OFF;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &disconn, NULL, FALSE);
    }

    RTTS_TRACE0(EV_MEASURE_VOLTAGE_PMU,"EVe_MeasureVoltagePmu::Execute-MEASURE complete");

    }//Action == MEASURE 
    else if (Action == TEST)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- TEST", __FILE__, __LINE__, this );

    tr_float_t m_range = TR_NO_FLOAT, meas_val = TR_NO_FLOAT;

    RTTS_TRACE7(EV_TEST_VOLTAGE_PMU,"EVe_VoltagePmu::Execute-TEST(%d, %f, %f, %f, %d, %f, %d)",
            (int)PinDef, (float)Lo_Lim, (float)Hi_Lim, V_Range, Averages, Delay, State);
    
    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;

    eve_GetCPMUs(PinDef, cpmu_list, &chan_num);
    ev_VISettings vis_gate;
    vis_gate.Gate = ev_VISettings::GATE_OFF;

    if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);
        evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
        ev_delay(400e-6); 
    }
    
    evTestCh      l1[MAX_TESTER_PINS_ARRAYSIZE],l2[MAX_TESTER_PINS_ARRAYSIZE], l3[MAX_TESTER_PINS_ARRAYSIZE], l4[MAX_TESTER_PINS_ARRAYSIZE]; 
    ev_SiteNumber s1[MAX_TESTER_PINS_ARRAYSIZE],s2[MAX_TESTER_PINS_ARRAYSIZE], s3[MAX_TESTER_PINS_ARRAYSIZE], s4[MAX_TESTER_PINS_ARRAYSIZE];
    unsigned short chan_num1=0,chan_num2=0,chan_num3=0,chan_num4=0;

    ////get channel list and site list for each cage - 4 cages
    eve_GetChanSiteLists(PinDef,l1,s1,&chan_num1,l2,s2,&chan_num2,l3,s3,&chan_num3,l4,s4,&chan_num4);
    //Make 4 measurement max each RPC
    float          res[MAX_CPMU];
    evTestCh       vi_chan_list[MAX_CPMU];  //cpmu list per RPC
    evTestCh       test_chan_list[MAX_CPMU];//test chan list per RPC
    ev_SiteNumber  site_list[MAX_CPMU];     //site list per RPC
    unsigned short ch_num = 0;
    ev_VISettings  meas;

    if(chan_num)
    {           
        //connect all CPMUs to analog bus
        ev_VISettings abus;
        abus.AbusMode = ev_VISettings::ABUS_ON;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
        ev_delay (1.0e-3); 
    }
    
    for(int i1=0,i2=0,i3=0,i4=0;i1<chan_num1||i2<chan_num2||i3<chan_num3||i4<chan_num4;)
    {
        ch_num = 0;
        if(i1 < chan_num1)
        {
            //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
            evWrite(PECAL, l1[i1], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_PmuPreConnect(l1[i1], State, cpmu_list[ch_num]); //Take out gate parameter      
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l1[i1];
            site_list[ch_num] = s1[i1];
            ch_num++;
            i1++;
        }
        if(i2 < chan_num2)
        {
            //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
            evWrite(PECAL, l2[i2], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_PmuPreConnect(l2[i2], State, cpmu_list[ch_num]); //Take out gate parameter 
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l2[i2];
            site_list[ch_num] = s2[i2];
            ch_num++;
            i2++;
        }
        if(i3 < chan_num3)
        {
            //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
            evWrite(PECAL, l3[i3], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_PmuPreConnect(l3[i3], State, cpmu_list[ch_num]); //Take out gate parameter 
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l3[i3];
            site_list[ch_num] = s3[i3];
            ch_num++;
            i3++;
        }
        if(i4 < chan_num4)
        {
            //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
            evWrite(PECAL, l4[i4], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_PmuPreConnect(l4[i4], State, cpmu_list[ch_num]); //Take out gate parameter 
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l4[i4];
            site_list[ch_num] = s4[i4]; 
            ch_num++;
            i4++;
        }
  
        if (F_SPECIFIED (Delay))
            meas.MeasDelay = Delay;

        meas.MeasRange = V_Range;

        if(I_SPECIFIED(Averages))
            meas.MeasAverage = Averages;
        meas.MeasMode = ev_VISettings::VOLTAGE;
        ev_vi_action_execute(vi_chan_list, ch_num, VI_SET_AND_MEASURE, &meas, res);
        meas.Init();

        tr_float_t low_limit;
        tr_float_t high_limit;
        for(int i =0; i < ch_num; i++)
        {
	  if (tr_sp -> hwp_to_hw)
            MeasVal[test_chan_list[i]] = res[i];
	  else
            MeasVal[test_chan_list[i]] = meas_val = EVe_simulated_user_result;

            // perform any post-measurement relay sequencing
            ev_PmuPostConnect(test_chan_list[i], State,vi_chan_list[i]);
        
            // perform limit checking and update boolean result return data
            ResultAttr[test_chan_list[i]] = TRUE;                          // default to PASS
            low_limit  = Lo_Lim.GetValue(site_list[i]);
            high_limit = Hi_Lim.GetValue(site_list[i]);

            if (F_SPECIFIED(low_limit))
            {
                if ( MeasVal[test_chan_list[i]] < low_limit) 
                {
                    ResultAttr[test_chan_list[i]] = FALSE;
                    Result[site_list[i]] = FALSE;
                }
            }
            if (F_SPECIFIED(high_limit))
            {
                if (MeasVal[test_chan_list[i]] > high_limit) 
                {
                    ResultAttr[test_chan_list[i]] = FALSE;
                    Result[site_list[i]] = FALSE;
                }
            }
            
        TR_DEBUG4(EV_TEST_VOLTAGE_PMU, BIT_0,0, "site = %d, channel = %d, measured value = %f, result = %d",
                  site_list[i], (int)test_chan_list[i], res[i], Result[site_list[i]]);
        }
    }//for

    if(chan_num)
    {
        //disconnect all CPMUs from analog bus
        ev_VISettings disconn;
        disconn.AbusMode = ev_VISettings::ABUS_OFF;
        ev_vi_action_execute(cpmu_list, ch_num, VI_SET, &disconn, NULL, FALSE);
    }
    if ( DlogOFF != TRUE ) {
     float noVal = 0.0;
         ev_RTLS_on_off offState =  OO_NC;
     eve_get_current_pmu(PinDef, DlogVal, noVal, noVal, noVal, noVal,offState,noVal );
    RTTS_TRACE0(EV_TEST_VOLTAGE_PMU,"EVe_VoltagePmu::Execute-TEST complete");
    }
    }//action == TEST
    else if (Action == MEASURE_MULTI)
    {

        Region_Timer rt( "EVe_VoltagePmu::Execute -- MEASURE_MULTI", __FILE__, __LINE__, this );
    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;
    
    eve_GetCPMUs(PinDef, cpmu_list, &chan_num);
    ev_VISettings vis_gate;
    vis_gate.Gate = ev_VISettings::GATE_OFF;

    if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) 
    {
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);
        evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
        ev_delay(500e-6);
    }
        evTestCh      l1[MAX_TESTER_PINS_ARRAYSIZE],l2[MAX_TESTER_PINS_ARRAYSIZE], l3[MAX_TESTER_PINS_ARRAYSIZE], l4[MAX_TESTER_PINS_ARRAYSIZE]; //one pin at a time
        ev_SiteNumber s1[MAX_TESTER_PINS_ARRAYSIZE],s2[MAX_TESTER_PINS_ARRAYSIZE], s3[MAX_TESTER_PINS_ARRAYSIZE], s4[MAX_TESTER_PINS_ARRAYSIZE];
        unsigned short chan_num1=0,chan_num2=0,chan_num3=0,chan_num4=0;

        //get channel list and site list for each cage - 4 cages
        eve_GetChanSiteLists(PinDef,l1,s1,&chan_num1,l2,s2,&chan_num2,l3,s3,&chan_num3,l4,s4,&chan_num4);
        
        //Make 4 measurements max for each RPC
        float          res[MAX_CPMU];
        evTestCh       vi_chan_list[MAX_CPMU];
        evTestCh       test_chan_list[MAX_CPMU];
        ev_SiteNumber  site_list[MAX_CPMU];
        unsigned short ch_num = 0;
        ev_VISettings  meas;

        if(chan_num)
        {           
            //connect all CPMUs to analog bus
            ev_VISettings abus;
            abus.AbusMode = ev_VISettings::ABUS_ON;
            ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
            ev_delay (1.0e-3); 
        }

        for(int i1=0,i2=0,i3=0,i4=0;i1<chan_num1||i2<chan_num2||i3<chan_num3||i4<chan_num4;)
        {
            ch_num = 0;
            if(i1 < chan_num1)
            {
                //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
                evWrite(PECAL, l1[i1], EVr_PMU_RELAY_ON);
                // perform any pre-measurement relay sequencing
                ev_PmuPreConnect(l1[i1], State, cpmu_list[ch_num]); //Take out gate parameter      
                vi_chan_list[ch_num] = cpmu_list[ch_num];
                test_chan_list[ch_num] = l1[i1];
                site_list[ch_num] = s1[i1];
                ch_num++;
                i1++;
            }
            if(i2 < chan_num2)
            {
                //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
                evWrite(PECAL, l2[i2], EVr_PMU_RELAY_ON);
                // perform any pre-measurement relay sequencing
                ev_PmuPreConnect(l2[i2], State, cpmu_list[ch_num]); //Take out gate parameter 
                vi_chan_list[ch_num] = cpmu_list[ch_num];
                test_chan_list[ch_num] = l2[i2];
                site_list[ch_num] = s2[i2];
                ch_num++;
                i2++;
            }
            if(i3 < chan_num3)
            {
                //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
                evWrite(PECAL, l3[i3], EVr_PMU_RELAY_ON);
                // perform any pre-measurement relay sequencing
                ev_PmuPreConnect(l3[i3], State, cpmu_list[ch_num]); //Take out gate parameter 
                vi_chan_list[ch_num] = cpmu_list[ch_num];
                test_chan_list[ch_num] = l3[i3];
                site_list[ch_num] = s3[i3];
                ch_num++;
                i3++;
            }
            if(i4 < chan_num4)
            {
                //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
                evWrite(PECAL, l4[i4], EVr_PMU_RELAY_ON);
                // perform any pre-measurement relay sequencing
                ev_PmuPreConnect(l4[i4], State, cpmu_list[ch_num]); //Take out gate parameter 
                vi_chan_list[ch_num] = cpmu_list[ch_num];
                test_chan_list[ch_num] = l4[i4];
                site_list[ch_num] = s4[i4]; 
                ch_num++;
                i4++;
            }
    
            if (F_SPECIFIED (Delay))
                meas.MeasDelay = Delay;
            meas.MeasRange = V_Range;
            if(I_SPECIFIED(Averages))
                meas.MeasAverage = Averages;
            
            meas.MeasMode = ev_VISettings::VOLTAGE;
            ev_vi_action_execute(vi_chan_list, ch_num, VI_SET_AND_MEASURE, &meas, res);
            meas.Init();
            for(int i =0; i < ch_num; i++)
            {
	      if (tr_sp -> hwp_to_hw)
                  MeasVal[test_chan_list[i]] = res[i];
	      else
                  MeasVal[test_chan_list[i]] = EVe_simulated_user_result;

                // perform any post-measurement relay sequencing
                ev_PmuPostConnect(test_chan_list[i], State,vi_chan_list[i]);
            
                MeasVal[test_chan_list[i]] = res[i];
                TR_DEBUG3(EV_TEST_VOLTAGE_PMU, BIT_0,0, "site = %d, channel = %d, measured value = %f, result = %d",
                  site_list[i], (int)test_chan_list[i], res[i]);
            }
        }//for

        if(chan_num)
        {
            //disconect all CPMUs from analog bus
            ev_VISettings disconn;
            disconn.AbusMode = ev_VISettings::ABUS_OFF;
            ev_vi_action_execute(cpmu_list, ch_num, VI_SET, &disconn, NULL, FALSE);
        }
        if ( DlogOFF != TRUE ) {
         float noVal = 0.0;
             ev_RTLS_on_off offState =  OO_NC;
         eve_get_current_pmu(PinDef, DlogVal, noVal, noVal, noVal, noVal,offState,noVal );
    }
    RTTS_TRACE0(EV_TEST_VOLTAGE_PMU,"EVe_VoltagePmu::Execute-MEASURE_MULTI complete");
    }
    else if (Action == SET_PPMU)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- SET_PPMU", __FILE__, __LINE__, this );

    RTTS_TRACE5(EV_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-SET_PPMU(%d, %g, %g, %d, %g)",
            (int)PinDef, (float)Value, I_Range, State, Delay);

        int32 dummy_rng = 0;
        ev_multi_int32 dummy_multi_rng = 0;
	tr_float_t delay_value = 0.0;
        evTestCh TestPin;

	evWrite (PPMUCR, PinDef, 0x80);  // Disable the PPMU voltage clamps
	evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);// force voltage 
	evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);// meas current
	int32 IterPin = 0;
	TPAChannelIterator ChanLoop (PinDef);
	while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
	    ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode

	// If the pin group has PECFX attributes
	if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX)){

	    evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter
    
	    evWrite (PEPPCH, PinDef, EVr_PPMU_CLAMP_HI_VAL, dummy_rng); // Set the PPMU clamps to highest value
	    evWrite (PEPPCL, PinDef, EVr_PPMU_CLAMP_LO_VAL, dummy_rng);// Set the PPMU clamps to lowest value
	    
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                   // Set the PECFX I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_IRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	    
	    if (Value != ev_multi_float(TR_NO_FLOAT)){
		if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)  // Program the force value
		    evWrite (PEPPMUFV, PinDef, Value, dummy_multi_rng);
		ev_delay(delay_value); // Set the delay based on the force range
	    }
	    
	    if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		if ((State == POWER_UP) || (State == APPLY)) {
		    int32 hiZ_val = evRead (PPMUCR, PinDef, hiZ_val);
		    if(!(hiZ_val & EVr_PPMU_MASK)){//PPMU in HiZ mode
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
			ev_delay (200e-6);
			evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
			evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);//gate on PPMU
			ev_delay (2e-6);
		    }
		}
		int32 perly_val = evRead (PERLY, PinDef, perly_val);
		if ((State == CONN) || (State == APPLY)) {
		    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		}
		if ((State == POWER_UP) || (State == APPLY)) {
		    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
	    } else {
		if ((State == REMOVE) || (State == DISCONN)) {
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		    evWrite (PPMUCR, PinDef, ev_IRangeBits[0]); // Lowest Current Range
		}
		else if (State == POWER_DOWN){
		    evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);    //gate off PPMU
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		}
	    }
	} // end of  if(ev_conf.HasPinAttr(PinDef, evAttr_PECFX))

	// If the pin group has PECHV attributes
 	if(ev_conf.HasPinAttr(PinDef, evAttr_PECHV)) { // TEMPNT - Need to update once the driver sequencing is established.	    

	    evTestChAttrFilter HV_Filter (evAttr_PECHV); // Set the PECHV filter

	    evWrite (PEPPCH, PinDef, EVr_PECHV_PPMU_CLAMP_HI_VAL, dummy_rng); // Set the PPMU clamps to highest value
	    evWrite (PEPPCL, PinDef, EVr_PECHV_PPMU_CLAMP_LO_VAL, dummy_rng);// Set the PPMU clamps to lowest value
	    
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range i.e. 20mA
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                   // Set the PECFX I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHV_IRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHV_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_PECHV_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	    
	    if (Value != ev_multi_float(TR_NO_FLOAT)){
		if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)  // Program the force value
		    evWrite (PEPPMUFV, PinDef, Value, dummy_multi_rng);
		ev_delay(delay_value); // Set the delay based on the force range
	    }
	    
	    if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		if ((State == POWER_UP) || (State == APPLY)) {
		    int32 hiZ_val = evRead (PPMUCR, PinDef, hiZ_val);
		    if(!(hiZ_val & EVr_PPMU_MASK)){//PPMU in HiZ mode
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
			ev_delay (200e-6);
			evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
			evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);//gate on PPMU
			ev_delay (2e-6);
		    }
		}
		int32 perly_val = evRead (PERLY, PinDef, perly_val);
		if ((State == CONN) || (State == APPLY)) {
		    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, ( EVr_MEAS_RELAY_ON));
			ev_delay (250e-6);
		    }
		}
		if ((State == POWER_UP) || (State == APPLY)) {
		    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}			    
	    } else {
		if ((State == REMOVE) || (State == DISCONN)) {
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHV_IRangeBits[0]); // Lowest Current Range 
		}
		else if (State == POWER_DOWN){
		    evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);    //gate off PPMU
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		}
	    }
	} // end of  if(ev_conf.HasPinAttr(PinDef, evAttr_PECHV))
	
	// If the pin group has PECHS attributes
 	if(ev_conf.HasPinAttr(PinDef, evAttr_PECHS)) {
	    	    
	    evTestChAttrFilter HS_Filter(evAttr_PECHS); // Set the PECHS  filter

	    evWrite (PEPPCH, PinDef, EVr_PECHS_PPMU_CLAMP_HI_VAL, dummy_rng); // Set the PPMU clamps to highest value
	    evWrite (PEPPCL, PinDef, EVr_PECHS_PPMU_CLAMP_LO_VAL, dummy_rng); // Set the PPMU clamps to lowest value
	    
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range i.e. 32mA
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                   // Set the I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_PECHS_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	    
	    if (Value != ev_multi_float(TR_NO_FLOAT)){
		if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)  // Program the force value
		    evWrite (PEPPMUFV, PinDef, Value, dummy_multi_rng);
		ev_delay(delay_value); // Set the delay based on the force range
	    }
	    
	    if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		if ((State == POWER_UP) || (State == APPLY)) {
		    int32 hiZ_val = evRead (PPMUCR, PinDef, hiZ_val);
		    if(!(hiZ_val & EVr_PPMU_MASK)){                     //PPMU in HiZ mode
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
			ev_delay (200e-6);
			evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
			evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);      //gate on PPMU
			ev_delay (2e-6);
		    }
		}
		int32 perly_val = evRead (PERLY, PinDef, perly_val);
		if ((State == CONN) || (State == APPLY)) {
		    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		}
		if ((State == POWER_UP) || (State == APPLY)) {
		    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
	    } else {
		if ((State == REMOVE) || (State == DISCONN)) {
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]); // Lowest Current Range 
		}
		else if (State == POWER_DOWN){
		    evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);    //gate off PPMU
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		}
	    }
	} // end of  if(ev_conf.HasPinAttr(PinDef, evAttr_PECHS))
	
	// If the pin group has PECHD attributes
	if(ev_conf.HasPinAttr(PinDef, evAttr_PECHD)) {
	    	    
	    evTestChAttrFilter HD_Filter(evAttr_PECHD); // Set the PECHD filter

	    evWrite (PEPPCH, PinDef, EVr_PECHS_PPMU_CLAMP_HI_VAL, dummy_rng); // Set the PPMU clamps to highest value
	    evWrite (PEPPCL, PinDef, EVr_PECHS_PPMU_CLAMP_LO_VAL, dummy_rng); // Set the PPMU clamps to lowest value
	    
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range i.e. 32mA
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                   // Set the I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_PECHS_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	    
	    if (Value != ev_multi_float(TR_NO_FLOAT)){
		if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)  // Program the force value
		    evWrite (PEPPMUFV, PinDef, Value, dummy_multi_rng);
		ev_delay(delay_value); // Set the delay based on the force range
	    }
	    
	    if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		if ((State == POWER_UP) || (State == APPLY)) {
		    int32 hiZ_val = evRead (PPMUCR, PinDef, hiZ_val);
		    if(!(hiZ_val & EVr_PPMU_MASK)){                     //PPMU in HiZ mode
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
			ev_delay (200e-6);
			evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
			evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);      //gate on PPMU
			ev_delay (2e-6);
		    }
		}
		int32 perly_val = evRead (PERLY, PinDef, perly_val);
		if ((State == CONN) || (State == APPLY)) {
		    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		}
		if ((State == POWER_UP) || (State == APPLY)) {
		    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
	    } else {
		if ((State == REMOVE) || (State == DISCONN)) {
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]); // Lowest Current Range 
		}
		else if (State == POWER_DOWN){
		    evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);    //gate off PPMU
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		}
	    }
	} // end of  if(ev_conf.HasPinAttr(PinDef, evAttr_PECHD))
	
         if (F_SPECIFIED (Delay))
            ev_delay (Delay);      

    RTTS_TRACE0(EV_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-SET_PPMU complete");

    }
    else if (Action == CAD_SET)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- CAD_SET", __FILE__, __LINE__, this );
 
	RTTS_TRACE5(EV_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-CAD_SET(%d, %g, %g, %d, %g)",
		    (int)PinDef, (float)Value, I_Range, State, Delay);

        int32 dummy_rng = 0;
        ev_multi_int32 dummy_multi_rng = 0;
	tr_float_t delay_value = 0.0;

	evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);// force voltage 
	evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);// meas current

	if (DisableVoltageClampFixes == false)
	    evWrite (PPMUCR, PinDef, 0x80); 
	evWrite (PEPPCH, PinDef, EVr_PPMU_CLAMP_HI_VAL, dummy_rng); // Set the PPMU clamps to highest value
	evWrite (PEPPCL, PinDef, EVr_PPMU_CLAMP_LO_VAL, dummy_rng);// Set the PPMU clamps to lowest value

	int32 IterPin = 0;
	TPAChannelIterator ChanLoop (PinDef);
	while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
	    ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode

	if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX)){	    
	    evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                   // Set the PECFX I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_IRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	}

 	if(ev_conf.HasPinAttr(PinDef, evAttr_PECHV)){ // TEMPNT - Need to update once the driver sequencing is established.
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range i.e. 20mA
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                   // Set the PECFX I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHV_IRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHV_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_PECHV_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	}

 	if(ev_conf.HasPinAttr(PinDef, evAttr_PECHS)){	    
	    	    
	    evTestChAttrFilter HS_Filter (evAttr_PECHS); // Set the PECHS filter
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range i.e. 32mA
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                   // Set the I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_PECHS_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	}
    
 	if(ev_conf.HasPinAttr(PinDef, evAttr_PECHD)){
	    	    
	    evTestChAttrFilter HD_Filter (evAttr_PECHD); // Set the PECHS filter
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range i.e. 32mA
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                   // Set the I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_PECHS_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	}
    
	if (Value != ev_multi_float(TR_NO_FLOAT)){
            if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)  // Program the force value
                 evWrite (PEPPMUFV, PinDef, Value, dummy_multi_rng);
	    ev_delay(delay_value); // Set the delay based on the force range
	}
	
        if (F_SPECIFIED (Delay))
            ev_delay (Delay);      

	RTTS_TRACE0(EV_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-CAD_SET complete");

    }
    else if (Action == SET_PPMU_ARRAY)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- SET_PPMU_ARRAY", __FILE__, __LINE__, this );

        int32 dummy_rng = 0;
        ev_multi_int32 dummy_multi_rng = 0;
        evTestCh TestPin;
        PinStruct pin_array;
        pin_array.NumPinData = 0;
        pin_array.PinData = NULL;
        pin_array.LoLimData = NULL;
        int NumVals = 0;
	tr_float_t delay_value = 0.0;

        Data.Receive ((void *)&pin_array.NumPinData, sizeof (pin_array.NumPinData));
        Data.Receive ((void *)&NumVals, sizeof (NumVals));

        pin_array.PinData   = new ev_ArrayInt[pin_array.NumPinData];
        EV_ASSERT0(pin_array.PinData != NULL, "EVe_VoltagePmu::Execute () cannot allocate more memory!");
        Data.Receive ((void *)pin_array.PinData, sizeof (pin_array.PinData[0]) * pin_array.NumPinData);

        if (NumVals > 0)
        {
            pin_array.LoLimData = new ev_multi_float[NumVals]; // pin_array.LoLimData will contain the force value

            EV_ASSERT0(pin_array.LoLimData != NULL, "EVe_VoltagePmu::Execute () cannot allocate more memory!");
            Data.Receive ((void *)pin_array.LoLimData, sizeof (pin_array.LoLimData[0]) * NumVals);
        }

	for (int ii = 0; ii < pin_array.NumPinData; ii++){
	    evWrite (PPMUCR, (EV_Pgid)pin_array.PinData[ii], EVr_PPMU_VFORCE_MODE);// force voltage 
	    evWrite (PPMUCR, (EV_Pgid)pin_array.PinData[ii], EVr_PPMU_IMEAS_MODE);// meas current
	}

	// Enabling the PPMU in current mode, flag HiZ bits off
	for (int ii = 0; ii < pin_array.NumPinData; ii++)
	{
	    int32 IterPin = 0;
	    TPAChannelIterator ChanLoop ((EV_Pgid)pin_array.PinData[ii]);
	    while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	}
	boolean HasFXPins = FALSE;
	boolean HasHVPins = FALSE;
	boolean HasHSPins = FALSE;
	boolean HasHDPins = FALSE;

	for (int ii = 0; ii < pin_array.NumPinData; ii++){

	    // If the pin group has PECFX attributes
	    if(ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECFX))
		HasFXPins = TRUE;
	    
	    // If the pin group has PECHV attributes
	    if(ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHV))
		HasHVPins = TRUE;

	    // If the pin group has PECHS attributes
	    if(ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHS))
		HasHSPins = TRUE;

	    if(ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHD))
		HasHDPins = TRUE;
	}	

	// If the pin group has PECFX attributes
 	if(HasFXPins){
	    
	    evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter

	    if (DisableVoltageClampFixes == false) 
		EV_ARRAY_WRITE (PPMUCR, pin_array, 0x80);
	    for (int ii = 0; ii < pin_array.NumPinData; ii++){
		evWrite (PEPPCH, (EV_Pgid)pin_array.PinData[ii], EVr_PPMU_CLAMP_HI_VAL, dummy_rng);
		evWrite (PEPPCL, (EV_Pgid)pin_array.PinData[ii], EVr_PPMU_CLAMP_LO_VAL, dummy_rng);
	    }
	    
	    if (I_Range == TR_AUTO_RANGE){
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_25MA_RANGE);  // Highest I range
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                            // Set the PECFX I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for (RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_IRangeVals[RangeIndex])            // Find the first range that is larger than the users
			break;
		EV_ARRAY_WRITE (PPMUCR, pin_array, ev_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	    
	    if (NumVals > 0){
		EV_ARRAY_WRITE_F (PEPPMUFV, pin_array, pin_array.LoLimData);// pin_array.LoLimData will contain the force value
		ev_delay(delay_value); // Set the delay based on the force range
	    }
	    
	    if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		if ((State == POWER_UP) || (State == APPLY)) {
		    int32 hiZ_val = EV_ARRAY_READ (PPMUCR, pin_array);
		    if(!(hiZ_val & EVr_PPMU_MASK)){//PPMU in HiZ mode
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
			ev_delay (200e-6);
			EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
			EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_ENABLE);//gate on PPMU
			ev_delay (2e-6);
		    }
		}
		int32 perly_val = EV_ARRAY_READ (PERLY, pin_array);
		if ((State == CONN) || (State == APPLY)) {
		    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		}
		if ((State == POWER_UP) || (State == APPLY)) {
		    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
	    }
	    else {
		if ((State == REMOVE) || (State == DISCONN)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (50e-6);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, ev_IRangeBits[0]); // Lowest Current Range
		}
	    }
	} // end of if(ev_conf.HasPinAttr(PinDef, evAttr_PECFX))

	// If the pin group has PECHV attributes
 	if(HasHVPins){	    

	    evTestChAttrFilter HV_Filter (evAttr_PECHV); // Set the PECHV filter

	    if (DisableVoltageClampFixes == false) 
		EV_ARRAY_WRITE (PPMUCR, pin_array, 0x80);
	    for (int ii = 0; ii < pin_array.NumPinData; ii++){
		evWrite (PEPPCH, (EV_Pgid)pin_array.PinData[ii], EVr_PECHV_PPMU_CLAMP_HI_VAL, dummy_rng);
		evWrite (PEPPCL, (EV_Pgid)pin_array.PinData[ii], EVr_PECHV_PPMU_CLAMP_LO_VAL, dummy_rng);
	    }

	    if (I_Range == TR_AUTO_RANGE){
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_25MA_RANGE);  // Highest I range i.e 20mA
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE);    // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                             // Set the PECHV I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for (RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHV_IRangeVals[RangeIndex])       // Find the first range that is larger than the users
			break;
		EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHV_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_PECHV_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	    
	    if (NumVals > 0){
		EV_ARRAY_WRITE_F (PEPPMUFV, pin_array, pin_array.LoLimData);// pin_array.LoLimData will contain the force value
		ev_delay(delay_value);                                      // Set the delay based on the force range
	    }
	    
	    if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		if ((State == POWER_UP) || (State == APPLY)) {
		    int32 hiZ_val = EV_ARRAY_READ (PPMUCR, pin_array);
		    if(!(hiZ_val & EVr_PPMU_MASK)){                          //PPMU in HiZ mode
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF );
			ev_delay (200e-6);
			EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
			EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_ENABLE); //gate on PPMU
			ev_delay (2e-6);
		    }
		}
		int32 perly_val = EV_ARRAY_READ (PERLY, pin_array);
		if ((State == CONN) || (State == APPLY)) {
		    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		}
		if ((State == POWER_UP) || (State == APPLY)) {
		    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
	    }
	    else {
		if ((State == REMOVE) || (State == DISCONN)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);

		    EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHV_IRangeBits[0]); // Lowest Current Range
 		}
	    }
	} // end of if(ev_conf.HasPinAttr(PinDef, evAttr_PECHV))

	// If the pin group has PECHS attributes
 	if(HasHSPins){

	    evTestChAttrFilter HS_Filter (evAttr_PECHS); // Set the PECHS filter

	    if (DisableVoltageClampFixes == false) 
		EV_ARRAY_WRITE (PPMUCR, pin_array, 0x80);
	    for (int ii = 0; ii < pin_array.NumPinData; ii++){
		evWrite (PEPPCH, (EV_Pgid)pin_array.PinData[ii], EVr_PECHS_PPMU_CLAMP_HI_VAL, dummy_rng);
		evWrite (PEPPCL, (EV_Pgid)pin_array.PinData[ii], EVr_PECHS_PPMU_CLAMP_LO_VAL, dummy_rng);
	    }

	    if (I_Range == TR_AUTO_RANGE){
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_25MA_RANGE);  // Highest I range i.e 32mA
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE);    // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                             // Set the PECHV I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])       // Find the first range that is larger than the users
			break;
		EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHS_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_PECHS_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	    
	    if (NumVals > 0){
		EV_ARRAY_WRITE_F (PEPPMUFV, pin_array, pin_array.LoLimData);// pin_array.LoLimData will contain the force value
		ev_delay(delay_value);                                      // Set the delay based on the force range
	    }
	    
	    if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		if ((State == POWER_UP) || (State == APPLY)) {
		    int32 hiZ_val = EV_ARRAY_READ (PPMUCR, pin_array);
		    if(!(hiZ_val & EVr_PPMU_MASK)){                          //PPMU in HiZ mode
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
			ev_delay (200e-6);
			EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
			EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_ENABLE); //gate on PPMU
			ev_delay (2e-6);
		    }
		}
		int32 perly_val = EV_ARRAY_READ (PERLY, pin_array);
		if ((State == CONN) || (State == APPLY)) {
		    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		}
		if ((State == POWER_UP) || (State == APPLY)) {
		    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
	    }
	    else {
		if ((State == REMOVE) || (State == DISCONN)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (50e-6);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHS_IRangeBits[0]); // Lowest Current Range
		}
	    }
	} // end of if(ev_conf.HasPinAttr(PinDef, evAttr_PECHS))

	// If the pin group has PECHS attributes
 	if(HasHDPins){

	    evTestChAttrFilter HD_Filter (evAttr_PECHD); // Set the PECHS filter

	    if (DisableVoltageClampFixes == false) 
		EV_ARRAY_WRITE (PPMUCR, pin_array, 0x80);
	    for (int ii = 0; ii < pin_array.NumPinData; ii++){
		evWrite (PEPPCH, (EV_Pgid)pin_array.PinData[ii], EVr_PECHS_PPMU_CLAMP_HI_VAL, dummy_rng);
		evWrite (PEPPCL, (EV_Pgid)pin_array.PinData[ii], EVr_PECHS_PPMU_CLAMP_LO_VAL, dummy_rng);
	    }

	    if (I_Range == TR_AUTO_RANGE){
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_25MA_RANGE);  // Highest I range i.e 32mA
		delay_value = EVe_GetVForceDelay(EVr_PPMU_25MA_RANGE);    // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                             // Set the PECHV I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])       // Find the first range that is larger than the users
			break;
		EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHS_IRangeBits[RangeIndex]);
		delay_value = EVe_GetVForceDelay(ev_PECHS_IRangeBits[RangeIndex]);// Get the delay value based on the newly found range
	    }
	    
	    if (NumVals > 0){
		EV_ARRAY_WRITE_F (PEPPMUFV, pin_array, pin_array.LoLimData);// pin_array.LoLimData will contain the force value
		ev_delay(delay_value);                                      // Set the delay based on the force range
	    }
	    
	    if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		if ((State == POWER_UP) || (State == APPLY)) {
		    int32 hiZ_val = EV_ARRAY_READ (PPMUCR, pin_array);
		    if(!(hiZ_val & EVr_PPMU_MASK)){                          //PPMU in HiZ mode
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
			ev_delay (200e-6);
			EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
			EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_ENABLE); //gate on PPMU
			ev_delay (2e-6);
		    }
		}
		int32 perly_val = EV_ARRAY_READ (PERLY, pin_array);
		if ((State == CONN) || (State == APPLY)) {
		    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		}
		if ((State == POWER_UP) || (State == APPLY)) {
		    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
	    }
	    else {
		if ((State == REMOVE) || (State == DISCONN)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (50e-6);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHS_IRangeBits[0]); // Lowest Current Range
		}
	    }
	} // end of if(ev_conf.HasPinAttr(PinDef, evAttr_PECHD))

        if (F_SPECIFIED (Delay))
            ev_delay (Delay);  // Wait the users delay
	// delete the memory assigned by new
	if (pin_array.PinData)
	    delete [] pin_array.PinData;
	if (pin_array.LoLimData)
	    delete [] pin_array.LoLimData;
	
    RTTS_TRACE0(EV_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-SET_PPMU_ARRAY complete");
    }
    else if (Action == GET_PPMU)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- GET_PPMU", __FILE__, __LINE__, this );

	RTTS_TRACE5(EV_GET_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-GET_PPMU((%d, 0x%08X, 0x%08X, 0x%08X, 0x%08X)",
            (int)PinDef, &Value, &I_Range, &State, &Delay);

	int dummy_rng = 0;
	ev_multi_int32 dummy_multi_rng = 0;
	int ppmucr = evRead (PPMUCR, PinDef, ppmucr);
	
	if (!(ppmucr & EVr_PPMU_VFORCE_BIT) ) {  // zero means force voltage mode
	    
	    if (&Value != NULL)
		evRead(PEPPMUFV, PinDef, Value, dummy_multi_rng);
	    
	    if (&I_Range != NULL){
		
		int RangeIndex = ev_MaxIRangeIndex;
		for (RangeIndex = ev_MaxIRangeIndex; RangeIndex > 0; RangeIndex--)
		    if (((ppmucr | 0x800)  & ev_IRangeBits[RangeIndex]) == ev_IRangeBits[RangeIndex])
			break;
		
		I_Range = ev_IRangeVals[RangeIndex];
	    }
	}

        if (&V_Range != NULL) {
			// This is ascending from lowest to highest
            if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX))
                V_Range = reg_info[EVp_PEPPMUFV].max_limit;
            else if (ev_conf.HasPinAttr(PinDef, evAttr_PECHS) || ev_conf.HasPinAttr(PinDef, evAttr_PECHD))
                V_Range = reg_info[EVp_PEPPMUFV_HS].max_limit;
            else if (ev_conf.HasPinAttr(PinDef, evAttr_PECHV))
                V_Range = reg_info[EVp_PEPPMUFV_HV].max_limit;
            else
                V_Range = TR_NO_FLOAT;
        }

	if (&State != NULL){
	    int connect = 0;
	    int32 temp_int = 0;
	    int temp_connect = eve_get_connect(PinDef, (ev_RTLS_relays&)connect, 0.0);
            temp_int = (connect & (MEAS_RELAY | PPMU_RELAY)) ? 2 : 0;
            temp_int |= (ppmucr & EVr_PPMU_MASK) ? 1 : 0;

	    switch(temp_int) 
	    {
	    case 0x2 : State = CONN;      break;
	    case 0x3 : State = APPLY;     break;    // The meanings of each bit
	    case 0x1 : State = POWER_UP;    break;	
	    default  : State = REMOVE;  break;
	    }
	}

      if (&Delay != NULL)
          Delay = 0.0;

    RTTS_TRACE0(EV_GET_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-GET_PPMU complete");
    }
    else if (Action == MEASURE_PPMU)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- MEASURE_PPMU", __FILE__, __LINE__, this );

	evTestCh TestPin;
        Measurement = 0.0;
        float delay_new = 0.0, user_delay = 0.0;
	float RetVal = 0.0;

        if(F_SPECIFIED(Delay))
            user_delay = Delay;
	
        int dummy_rng = 0, Pin;

        if (!(EV_IsPin(PinDef))) {
            RTTS_TRACE0(EV_MEASURE_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-MEASURE_PPMU returning: Not a single pin");
	    TPADone =TRUE;
            return;
        }

        int NumChannels = 0, NumToMeas = 0, BoardsInstalled = MAX_TESTER_PINS/PINS_PER_PE;
        unsigned16 BoardMask[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];
        memset( BoardMask, 0, sizeof( unsigned16 ) * BoardsInstalled);
        unsigned16 PinMask = 0;
        PinInfo *PinInfoArray = (PinInfo *) malloc (sizeof (PinInfo) * (BoardsInstalled * 16));

        for (int ii = 0; ii < BoardsInstalled; ii++)
            BoardMask[ii] = 0;

	evTestCh  First_TestPin;
        int32 IterPin = 0;
        unsigned16 Channel = 0;
        TPAChannelIterator ChanLoop (PinDef);
        while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN) {
            Channel = (unsigned16) IterPin;
	    if(Channel < EV_NUM_LOGIC_PINS){ // Don't let SSync Clk pins thru
		PinInfoArray[NumChannels++].SetInfo (Channel, ChanLoop.Site());
		unsigned16 ThisPin = (Channel & 0xf);  /* Assumes 16 Pins Per PECVX */
		unsigned16 ThisBit = (1 << ThisPin);
		BoardMask[Channel >> 4] |= ThisBit;
		if (!(ThisBit & PinMask)) {
		    PinMask |= ThisBit;
		    NumToMeas++;
		}
            }
        }

	int ppmucr_value = evRead(PPMUCR, PinDef, ppmucr_value);
	
	int force_range = ((ppmucr_value & 0xF00) >> 8);
	
	delay_new = EVe_GetVMeasDelay (force_range);

        ev_PpmuPreConnect(PinDef, State);

        if (V_Range == TR_AUTO_RANGE) {
	    evWrite(PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);  // MV mode
            if (ev_PpmuMakeMeasurement (PinDef, Averages)) { 
		TPADone =TRUE;
		return;
	   }
	   
	   TPASinglePinIterator SLoop(Pin);
	   while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
	     if (tr_sp -> hwp_to_hw)
                  RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
	     else
                  RetVal = EVe_simulated_user_result;

            }
        }
        else{
	    evWrite(PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE); // Default ppmu voltage measure mode.
	}

        ev_delay (delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements
	CheckBusyBit (PPMUCR, PinDef);
        
	if (ev_PpmuMakeMeasurement (PinDef, Averages)) { 
	    TPADone = TRUE;
	    return;
	}
	
	for (int index = 0; index < NumChannels; index++) {
	    TestPin = PinInfoArray[index].Channel;
	    int siteindex = PinInfoArray[index].Site;
	    if (tr_sp -> hwp_to_hw)
	        RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
	    else
	        RetVal = EVe_simulated_user_result;

	    Measurement[siteindex] = RetVal;
	}

	ev_PpmuPostConnect(PinDef, State);  // perform any post measurement relay switching

        if (PinInfoArray != NULL)
            free (PinInfoArray);

    RTTS_TRACE0(EV_MEASURE_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-MEASURE_PPMU complete");

    }
    else if (Action == MEASURE_MULTI_PPMU)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- MEASURE_MULTI_PPMU", __FILE__, __LINE__, this );

    RTTS_TRACE6(EV_TEST_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-MEASURE_MULTI_PPMU(%d, %f, %f, %f, %d, %f)",
            (int)PinDef, (float)Lo_Lim, (float)Hi_Lim, V_Range, Averages, Delay);

        Measurement = 0.0;
        int dummy_rng = 0, Pin = 0;
        evTestCh TestPin;
        float delay_new = 0, user_delay = 0.0;
	float RetVal = 0.0;

        if(F_SPECIFIED(Delay))
            user_delay = Delay;

	int ppmucr_value = evRead(PPMUCR, PinDef, ppmucr_value);
// 	int perly_value = evRead(PERLY, PinDef, perly_value);
	
	int force_range = ((ppmucr_value & 0xF00) >> 8);
	
	delay_new = EVe_GetVMeasDelay (force_range);

        ev_PpmuPreConnect(PinDef, State);                // Pre-measurement

        if (V_Range == TR_AUTO_RANGE)                    //Find range dynamically
        {
	    evWrite(PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);  // Set PPMU to measure V mode

            if (ev_PpmuMakeMeasurement (PinDef, Averages)) {
		TPADone = TRUE;
                return;
	    }

            TPAPinIterator PinLoop (PinDef);                 // The results from the measurement must be
            while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {  // read from PEPMEM and stuffed into Measurement[] by site
		TPASinglePinIterator SLoop(Pin);
                while ((TestPin = SLoop.Next()) != TR_NULL_PIN){
		  if (tr_sp -> hwp_to_hw)
                      RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng); // Read the result
		  else
                      RetVal = EVe_simulated_user_result;
                }
            }
        }
        else{
	    
	    evWrite(PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE); // Set ppmu to the V meas mode
	}

        ev_delay (delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements
	CheckBusyBit (PPBUG, PinDef);

	if (ev_PpmuMakeMeasurement (PinDef, Averages)) {
	    TPADone = TRUE;
	    return;
	}

	TPAPinIterator PinLoop (PinDef);           // The results from the measurement must be
	while ((Pin = PinLoop.Next()) != TR_NULL_PIN){ // read from PEPMEM and stuffed into Measurement[] by site
	    TPASinglePinIterator SLoop(Pin);
	    while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
		int siteindex = SLoop.GetSite();
		if (tr_sp -> hwp_to_hw)
		    RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		else
		    RetVal = EVe_simulated_user_result;

		Measurement[siteindex] = RetVal;
		MeasVal[TestPin] = RetVal;         // Initialize MeasVal with the first measurement for this pin
		ResultAttr[TestPin] = TRUE;        // default to PASS
	    }
	}

        ev_PpmuPostConnect(PinDef, State);               // post measurement
	
    RTTS_TRACE0(EV_TEST_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-MEASURE_MULTI_PPMU complete");
    }
    else if (Action == TEST_PPMU)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- TEST_PPMU", __FILE__, __LINE__, this );

    RTTS_TRACE6(EV_TEST_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-TEST_PPMU(%d, %f, %f, %f, %d, %f)",
            (int)PinDef, (float)Lo_Lim, (float)Hi_Lim, V_Range, Averages, Delay);

        Measurement = 0.0;
        int dummy_rng = 0, Pin = 0;
        evTestCh TestPin;
        float delay_new = 0, user_delay = 0.0;;
	float RetVal = 0.0;

        if(F_SPECIFIED(Delay))
            user_delay = Delay;

	int ppmucr_value = evRead(PPMUCR, PinDef, ppmucr_value);
	int force_range = ((ppmucr_value & 0xF00) >> 8);
	
	delay_new = EVe_GetVMeasDelay (force_range);

        ev_PpmuPreConnect(PinDef, State);                // Pre-measurement
	
        if (V_Range == TR_AUTO_RANGE)  {                  //Find range dynamically
	    evWrite(PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);  // measure V mode
	    
            if (ev_PpmuMakeMeasurement (PinDef, Averages)) {
		TPADone = TRUE;
                return;
	    }

            TPAPinIterator PinLoop (PinDef);                 // The results from the measurement must be
            while ((Pin = PinLoop.Next()) != TR_NULL_PIN){   // read from PEPMEM and stuffed into Measurement[] by site
            
                TPASinglePinIterator SLoop(Pin);
                while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
		  if (tr_sp -> hwp_to_hw)
                      RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng); // Read the result
		  else
                      RetVal = EVe_simulated_user_result;
                }
            }
        }
        else{
	    evWrite(PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE); // Set ppmu to Voltage Measure Mode
	}

        ev_delay (delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements
	CheckBusyBit (PPBUG, PinDef);

	if (ev_PpmuMakeMeasurement (PinDef, Averages))  {
	    TPADone = TRUE;
	    return;
	}
	
	TPAPinIterator PinLoop (PinDef);           // The results from the measurement must be
	while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {// read from PEPMEM and stuffed into Measurement[] by site
	    TPASinglePinIterator SLoop(Pin);
	    while ((TestPin = SLoop.Next()) != TR_NULL_PIN)  {
		int siteindex = SLoop.GetSite();
		if (tr_sp -> hwp_to_hw)
		    RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		else
		    RetVal = EVe_simulated_user_result;

		Measurement[siteindex] = RetVal;
		MeasVal[TestPin] = RetVal;         // Initialize MeasVal with the first measurement for this pin
		ResultAttr[TestPin] = TRUE;        // default to PASS
	    }
	}

        ev_PpmuPostConnect(PinDef, State);               // post measurement
	
        TPAPinIterator NewPinLoop (PinDef);                  // The results from the measurement must be
        while ((Pin = NewPinLoop.Next()) != TR_NULL_PIN) {    // stuffed into Measurement[] by site
	    
            TPASinglePinIterator SLoop(Pin);
            while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
                int siteindex = SLoop.GetSite();
                tr_float_t low_limit = Lo_Lim.GetValue(siteindex);
                tr_float_t high_limit = Hi_Lim.GetValue(siteindex);
                if (F_SPECIFIED(low_limit)) {            // Check the measured value against the user defined limits
                    if (MeasVal[TestPin] < low_limit) {
                        ResultAttr[TestPin] = FALSE;
                        Result[siteindex] = FALSE;
		    }
		}
                if (F_SPECIFIED(high_limit)) {           // Check the measured value against the user defined limits
                    if (MeasVal[TestPin] > high_limit) {
                        ResultAttr[TestPin] = FALSE;
                        Result[siteindex] = FALSE;
                    }
		}
            }
        }

       if (DlogOFF != TRUE) {
           ev_multi_int32 dummy_rng_Dlog = 0 ;
	   evRead (PEPPMUFI, PinDef, DlogVal, dummy_rng_Dlog);
       }

    RTTS_TRACE0(EV_TEST_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-TEST_PPMU complete");
    }
    else if (Action == TEST_PPMU_ARRAY)
    {
        Region_Timer rt( "EVe_VoltagePmu::Execute -- TEST_PPMU_ARRAY", __FILE__, __LINE__, this );

	RTTS_TRACE6(EV_TEST_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-TEST_PPMU(%d, %f, %f, %f, %d, %f)",
                    (int)PinDef, (float)Lo_Lim, (float)Hi_Lim, V_Range, Averages, Delay);

        PinStruct pin_array;
        pin_array.LoLimData = NULL;
        pin_array.HiLimData = NULL;
        int NumLos = 0;
        int NumHis = 0;
	float RetVal = 0.0;

        Data.Receive ((void *)&pin_array.NumPinData, sizeof (pin_array.NumPinData));
        Data.Receive ((void *)&NumLos, sizeof (NumLos));
        Data.Receive ((void *)&NumHis, sizeof (NumHis));

        pin_array.PinData   = new ev_ArrayInt[pin_array.NumPinData];
        EV_ASSERT0(pin_array.PinData != NULL, "EVe_VoltagePmu::Execute () cannot allocate more memory!");
        Data.Receive ((void *)pin_array.PinData, sizeof (pin_array.PinData[0]) * pin_array.NumPinData);

        if (NumLos > 0)
        {
            pin_array.LoLimData = new ev_multi_float[NumLos];
            EV_ASSERT0(pin_array.LoLimData != NULL, "EVe_VoltagePmu::Execute () cannot allocate more memory!");
            Data.Receive ((void *)pin_array.LoLimData, sizeof (pin_array.LoLimData[0]) * NumLos);
        }

        if (NumHis > 0)
        {
            pin_array.HiLimData = new ev_multi_float[NumHis];
            EV_ASSERT0(pin_array.HiLimData != NULL, "EVe_VoltagePmu::Execute () cannot allocate more memory!");
            Data.Receive ((void *)pin_array.HiLimData, sizeof (pin_array.HiLimData[0]) * NumHis);
        }

        int NumChannels = 0, NumToMeas = 0, BoardsInstalled = MAX_TESTER_PINS/PINS_PER_PE; /* Need to find number of boards installed */
        unsigned16 BoardMask[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];
        unsigned16 PinMask = 0;
        PinInfo *PinInfoArray = (PinInfo *) malloc (sizeof (PinInfo) * (BoardsInstalled * 16));
        EV_ASSERT0(PinInfoArray != NULL, "EVe_VoltagePmu::Execute () cannot allocate more memory!");

        for (int ii = 0; ii < BoardsInstalled; ii++) /* Assumes boards are installed contiguously */
            BoardMask[ii] = 0;

        for (int ipin = 0; ipin < pin_array.NumPinData; ipin++) {
            int32 IterPin = 0;
            unsigned16 Channel = 0;
            TPAChannelIterator ChanLoop ((EV_Pgid)pin_array.PinData[ipin]);
            while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN) {
                Channel = (unsigned16) IterPin;
		if(Channel < EV_NUM_LOGIC_PINS){ // Don't let SSync Clk pins thru
		    PinInfoArray[NumChannels++].SetInfo (Channel, ChanLoop.Site(), ipin);
		    unsigned16 ThisPin = (Channel & 0xf);  /* 16 Pins Per PECVX */
		    unsigned16 ThisBit = (1 << ThisPin);
		    BoardMask[Channel >> 4] |= ThisBit;
		    if (!(ThisBit & PinMask)) {
			PinMask |= ThisBit;
			NumToMeas++;
		    }
		}
	    }
	}

        Measurement = 0.0;
        int dummy_rng = 0, Pin = 0;
        evTestCh TestPin, First_TestPin;
        float delay_new = 0, user_delay = 0.0;;

        if(F_SPECIFIED(Delay))
            user_delay = Delay;

	int ppmucr_value = evRead(PPMUCR, PinDef, ppmucr_value);
// 	int perly_value = EV_ARRAY_READ (PERLY, pin_array);
	
	int force_range = ((ppmucr_value & 0xF00) >> 8);
	
	delay_new = EVe_GetVMeasDelay (force_range);

        ev_PpmuPreConnectArray(pin_array, State);       //Pre_measurement

	First_TestPin = PinInfoArray[0].Channel;

        if (V_Range == TR_AUTO_RANGE)  {                 //Dynamical range
	    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE);// measure V mode
	    if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Averages)) {
		TPADone = TRUE;
                return;
	    }

            for (int index = 0; index < NumChannels; index++) {
                TestPin = PinInfoArray[index].Channel;
                int siteindex = PinInfoArray[index].Site;
		if (tr_sp -> hwp_to_hw)
		    RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng); // Read the result
		else
		    RetVal = EVe_simulated_user_result;
            }
        }
        else {
	    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE); // Default ppmu voltage measure mode
	}

        ev_delay (delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements
	CheckBusyBit (PPMUCR, pin_array);

	if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Averages)) {
	    TPADone = TRUE;
	    return;
	}

	for (int index = 0; index < NumChannels; index++) {
	    TestPin = PinInfoArray[index].Channel;
	    int siteindex = PinInfoArray[index].Site;
	    if (tr_sp -> hwp_to_hw)
	        RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
	    else
	        RetVal = EVe_simulated_user_result;

	    Measurement[siteindex] = RetVal;
	    MeasVal[TestPin] = RetVal;              // Initialize MeasVal with the first measurement for this pin
	    ResultAttr[TestPin] = TRUE;             // default to PASS
	}

        ev_PpmuPostConnectArray(pin_array, State);  // perform post measurement relay switching for RSEQ

        for (int index = 0; index < NumChannels; index++) {
            int siteindex = PinInfoArray[index].Site;
            TestPin = PinInfoArray[index].Channel;
            int32 LimIndex = PinInfoArray[index].Index;

            if (pin_array.LoLimData && (NumLos > LimIndex)) {
                tr_float_t low_limit = pin_array.LoLimData[LimIndex].GetValue(siteindex);
                if (F_SPECIFIED(low_limit)) {               // Check the measured value against the user defined limits
                    if (MeasVal[TestPin] < low_limit) {
                        ResultAttr[TestPin] = FALSE;
                        Result[siteindex] = FALSE;
                    }
                }
            }
            if (pin_array.HiLimData && (NumHis > LimIndex)) {
                tr_float_t high_limit = pin_array.HiLimData[LimIndex].GetValue(siteindex);
                if (F_SPECIFIED(high_limit)) {              // Check the measured value against the user defined limits
                    if (MeasVal[TestPin] > high_limit) {
                        ResultAttr[TestPin] = FALSE;
                        Result[siteindex] = FALSE;
                    }
                }
            }
        }

	if (DlogOFF != TRUE) {
	    for (int index = 0; index < NumChannels; index++) {
		tr_float_t RetVal;
		int32 rng = 0;
		int siteindex = PinInfoArray[index].Site;
		TestPin = PinInfoArray[index].Channel;
		DlogVal[siteindex] = RetVal = evRead(PEPPMUFI, TestPin, RetVal, rng); 
            }
        }

        if (PinInfoArray != NULL)
            free (PinInfoArray);

        int32 SyncPoint;
        Data.Receive ((void *)&SyncPoint, sizeof (SyncPoint));
        if (pin_array.PinData)
            delete [] pin_array.PinData;
        if (pin_array.LoLimData)
            delete [] pin_array.LoLimData;
        if (pin_array.HiLimData)
            delete [] pin_array.HiLimData;

        RTTS_TRACE0(EV_TEST_VOLTAGE_PPMU,"EVe_VoltagePmu::Execute-TEST_PPMU_ARRAY complete");
    }
    TPADone = TRUE;
}


void
eve_get_voltage_pmu(EV_Pgid PinDef, ev_multi_float& Value, float& V_Range, float& I_Range, float& Clamp_Lo, float& Clamp_Hi,
            ev_RTLS_on_off& State, float& Delay)
{
    
    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;
    int vi_power = 0;
    ev_RTLS_on_off state;
        
    int32 temp_int = 0, connect = 0, power_up = 0;

    eve_GetCPMUs(PinDef, cpmu_list, &chan_num);    
    
    ev_VISettings *vis = (ev_VISettings *)malloc(chan_num * sizeof(ev_VISettings));
    if(vis == NULL)
    {
        perror("malloc");
        exit(1);
    }
    int status = ev_vi_action_execute(cpmu_list, chan_num, VI_GET_SETTINGS, vis, NULL);

    boolean first_cpmu = TRUE;

     if(status == 0) //successful
     {
         if(vis[0].ForceMode == ev_VISettings::VOLTAGE)
             Value = vis[0].ForceValue;
         else
             Value = TR_NO_FLOAT;
         if(vis[0].ForceMode == ev_VISettings::VOLTAGE)
             V_Range = vis[0].ForceRange;
         else
             V_Range = TR_NO_FLOAT;
         if(vis[0].ForceMode == ev_VISettings::VOLTAGE)
             I_Range = vis[0].MeasRange;
         else
             I_Range = TR_NO_FLOAT;
         if(vis[0].ForceMode == ev_VISettings::VOLTAGE)
             Clamp_Lo = vis[0].ClampMin; 
         else
             Clamp_Lo = TR_NO_FLOAT;
         if(vis[0].ForceMode == ev_VISettings::VOLTAGE)
             Clamp_Hi = vis[0].ClampMax; 
         else
             Clamp_Hi = TR_NO_FLOAT;

         for(int i = 0; i < chan_num; i++)
         {
             if(Value.operator != (TR_NO_FLOAT))
             {
                 if(Value != vis[i].ForceValue)
                     Value = (float)TR_MULTI_FLOAT;
             }
             if(V_Range != TR_NO_FLOAT)
             {
                 if(V_Range != vis[i].ForceRange)
                     V_Range = (float)TR_MULTI_FLOAT;                 
             }
             if(I_Range != TR_NO_FLOAT)
             {
                 if(I_Range != vis[i].MeasRange)
                     I_Range = (float)TR_MULTI_FLOAT;                 
             }
             if(Clamp_Lo != TR_NO_FLOAT)
             {
                 if(Clamp_Lo != vis[i].ClampMin)
                     Clamp_Lo = (float)TR_MULTI_FLOAT;
             }
             if(Clamp_Hi != TR_NO_FLOAT)
             {
                 if(Clamp_Hi != vis[i].ClampMax)
                     Clamp_Hi = (float)TR_MULTI_FLOAT;
             }

             vi_power = (vis[i].Gate==ev_VISettings::GATE_ON); //Only check if the gate is on

             temp_int = (tr_error_codes_t)eve_get_connect(PinDef, (ev_RTLS_relays&)connect, 0.0);
             connect = ((connect & (PMU_RELAY | MEAS_RELAY | PPMU_RELAY)) == (PMU_RELAY | MEAS_RELAY));// Are PECHF relays in a connect state
             power_up = (vi_power ? 1 : 2);  // Is the VI powered-up and connected to head
             if (vi_power == TR_MULTI_INT)  // Check for consistancy in the VIs state
                 power_up = 2;
             connect = ((temp_int == TR_MULTI_INT) ? 3 : ((connect) ? 1 : 2)); // Assign connect based on the return value of get_connect
             temp_int = power_up | (connect << 2);
             switch(temp_int) 
             {
                case 0x5 : state = APPLY;     break;    // The meanings of each bit
                case 0x7 :                              // 1xxx = PECHF relays not connected
                case 0x6 : state = CONN;      break;    // x1xx = PECHF relays are connected
                case 0xD :                              // xx1x = DPS not powered or not connected to head
                case 0x9 : state = POWER_UP;  break;    // xxx1 = DPS powered and connected to head
                case 0xA : state = REMOVE;    break;
                case 0xB : state = DISCONN;   break;
                case 0xE : state = POWER_DOWN;    break;
                default  : state = (ev_RTLS_on_off)TR_MULTI_INT;  break;
             }

             if(first_cpmu)
                 State = state;
             else if(state != State)
                 State = (ev_RTLS_on_off)TR_MULTI_INT; // multiple definitions
             
             if(first_cpmu)
                 first_cpmu = FALSE;           
         } //for

     } 
     else //failed to get the settings
     {
         Value = (float) TR_NO_FLOAT;              // The VI force current
         V_Range = (float) TR_NO_FLOAT;            // The VI voltage range
         I_Range = (float) TR_NO_FLOAT;            // The VI current range
         Clamp_Lo = (float) TR_NO_FLOAT;           // The VI low current clamp
         Clamp_Hi = (float) TR_NO_FLOAT;           // The VI high current clamp
         State = (ev_RTLS_on_off) TR_NO_INT;       // The state of the connection and DPS power 
     }
     Delay = 0.0;
     free(vis);
}

void eve_GetCPMUs(EV_Pgid PinDef, evTestCh *cpmu_list, unsigned short *chan_num)
{
    evTestCh chan = 0; 
    unsigned short q;
    unsigned short count = 0;
    boolean c1=FALSE,c2=FALSE,c3=FALSE,c4=FALSE;
    static std::vector<int> CPMU_Chans;
    if (CPMU_Chans.empty()) {
        CPMU_Chans.resize(MAX_CPMU, -1);
        UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
        int ResTypeOVI = mgr->GetResourceType("OVI");
        int first_instance = mgr->GetFirstResource(ResTypeOVI);
        int nres = mgr->GetResourceNum(ResTypeOVI);
        int slot, chan, idx;
        mgr->GetSlotAndChannel(first_instance, slot, chan);
        int ovi_first = ((slot == UTL_INVALID_BOARD_SLOT) || (chan == UTL_INVALID_BOARD_CHANNEL)) ? 1 : chan;
        for (int ii = 0; ii < nres; ii++) {
            mgr->GetSlotAndChannel(first_instance + ii, slot, chan);
            for (int idx = 0; idx < MAX_CPMU ; idx++) {
                int crate_start = idx * 32;
                int crate_stop = crate_start + 31;
                if ((chan == ovi_first) && (CPMU_Chans[idx] < 0) && (slot >= crate_start) && (slot <= crate_stop))
                    CPMU_Chans[idx] = first_instance + ii;
            }
        }
    }
    if(cpmu_list != NULL)  {
        TPAChannelIterator ChanLoop (PinDef);
        while ((chan = ChanLoop.Next()) != TR_NULL_PIN) {
            if(chan < MAX_TESTER_PINS) {
		
	      q = ((chan/FX1_PINS_PER_QUAD)&3);
		
                if(count == MAX_CPMU)
                    break;
                
                if(q == 0) {
                    if(!c1) {
                        cpmu_list[count++] = CPMU_Chans[0];  //cage1, slot2, chan1 - only OVI is accepted in this slot
                        c1 = TRUE;
                    }
                }
                else if(q == 1) {
                    if(!c2) {
                        cpmu_list[count++] = CPMU_Chans[1]; //cage2, slot2, chan1 - only OVI is accepted in this slot
                        c2 = TRUE;
                    }
                }
                else if(q == 2) {
                    if(!c3) {
                        cpmu_list[count++] = CPMU_Chans[2];//cage3, slot2, chan1 - only OVI is accepted in this slot
                        c3 = TRUE;
                    }
                }
                else if(q == 3) {
                    if(!c4) {
                        cpmu_list[count++] = CPMU_Chans[3];//cage4, slot2, chan1 - only OVI is accepted in this slot
                        c4 = TRUE;
                    }
                }
            }	    
        }//while
    }
    if(chan_num != NULL)
        *chan_num = count;
}

void eve_GetChanSiteLists(EV_Pgid PinDef,
                      evTestCh *l1,ev_SiteNumber *s1, unsigned short *chan_num1,
                      evTestCh *l2,ev_SiteNumber *s2, unsigned short *chan_num2,
                      evTestCh *l3,ev_SiteNumber *s3, unsigned short *chan_num3,
                      evTestCh *l4,ev_SiteNumber *s4, unsigned short *chan_num4)
{
    evTestCh chan = 0;
    unsigned short count1 = 0, count2 = 0, count3 = 0, count4 = 0;
    
    if(l1 != NULL &&  l2 != NULL && l3 != NULL && l4 != NULL
       && s1 != NULL && s2 != NULL && s3 != NULL && s4 != NULL)
    {
        TPAChannelIterator ChanLoop (PinDef);
        while ((chan = ChanLoop.Next()) != TR_NULL_PIN) 
        {
            if(chan < MAX_TESTER_PINS)
            {
	      if( (chan & FX1_512PIN_MASK) < FX1_PINS_PER_QUAD)
                {
                    l1[count1]   = chan;  
                    s1[count1++] = ChanLoop.Site();
                }
	      else if( (chan & FX1_512PIN_MASK)  < 2*FX1_PINS_PER_QUAD)
                {
                    l2[count2]   = chan; 
                    s2[count2++] = ChanLoop.Site();
                }
	      else if( (chan & FX1_512PIN_MASK) < 3*FX1_PINS_PER_QUAD)
                {
                    l3[count3]   = chan;
                    s3[count3++] = ChanLoop.Site();
                }
	      else if( (chan & FX1_512PIN_MASK) < 4*FX1_PINS_PER_QUAD)
                {
                    l4[count4]   = chan;
                    s4[count4++] = ChanLoop.Site();
                }
            }
	}
    }

    if(chan_num1 != NULL)
        *chan_num1 = count1;
    if(chan_num2 != NULL)
        *chan_num2 = count2;
    if(chan_num3 != NULL)
        *chan_num3 = count3;
    if(chan_num4 != NULL)
        *chan_num4 = count4;

}
#endif

#if !defined(TPA)
boolean EVe_VoltagePmu::
ClampParamCheck() const
{
   // this relationship check of upper to lower clamp values is always done for Delta Series
   if(BadParameter((reg_names)EVp_PMU_IMIN,Clamp_Lo,(reg_names)EVp_PMU_IMAX,Clamp_Hi,(float)0.0,PinDef,EVp_LESS_THAN))
      return(FALSE);

      return(TRUE);
}
boolean EVe_VoltagePmu::
ParamCheck() const
{
// Parameter checking is not necessary for range and limit values.  Beginning
// with DNT PPMU statements ranges/limits will not be checked.  PMU may be converted later.

                        //get_voltage_ppmu
    if(ETIC_NEED_PARAM_CHECK() && Action==GET_PPMU)
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
            return(FALSE);

                        //voltage_ppmu_array
    if(ETIC_NEED_PARAM_CHECK() && Action==SET_PPMU_ARRAY) {
        if ((PinDefArray == NULL) || (ValueArray == NULL)){
            char buff[256];
            sprintf(buff, "EVe_VoltagePmu::ParamCheck() - PinDefArray == 0x%0*tX, ValueArray == 0x%0*tX", int(sizeof(ev_ArrayId*)<<1), (uintptr_t)PinDefArray, int(sizeof(ev_ArrayId*)<<1), (uintptr_t)ValueArray); // 32_to_64_porting
            oops (buff);
            return(FALSE);
        }
        if ((!PinDefArray->HasIntegerData ()) || (ValueArray->HasIntegerData ())) {
            char buff[256];
            sprintf(buff, "EVe_VoltagePmu::ParamCheck() - PinDefArray->HasIntegerData == %s, ValueArray->HasIntegerData == %s",
                    PinDefArray->HasIntegerData () ? "TRUE" : "FALSE", ValueArray->HasIntegerData () ? "TRUE" : "FALSE");
            oops (buff);
            return(FALSE);
        }

        int num_pins = PinDefArray->GetNumPoints ();
        int num_vals = ValueArray->GetNumPoints ();
        const ev_ArrayInt *pin_array = PinDefArray->GetConstIntArray ();

        ev_multi_float *values = NULL;
        if (num_vals > 0) {
            values = new ev_multi_float[num_vals];
            EV_ASSERT0(values != NULL, "EVe_VoltagePmu::ParamCheck () cannot allocate more memory!");

            ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
            for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
                const ev_ArrayFloat *value_array = ValueArray->GetConstFloatArray (site);
                for (int ii = 0; ii < num_vals; ii++) {
                    values[ii][site] = value_array[ii];
                }
            }
        }


        if ((pin_array == NULL) || (num_pins < 1)) {
            char buff[256];
            sprintf(buff, "EVe_VoltagePmu::ParamCheck() - pin_array == 0x%0*tX, num_pins == %d, num_vals == %d",
                    int(sizeof(ev_ArrayId*)<<1), (uintptr_t)pin_array, num_pins, num_vals); // 32_to_64_porting
            oops (buff);
	    delete [] values;
            return(FALSE);
        }

        for (int ii = 0; ii < num_pins; ii++) {
            if (BadParameter((reg_names)EVp_PIN_DEF,(int)pin_array[ii],pin_array[ii])) {
                delete [] values;
		return(FALSE);
            }
            if (num_vals > ii) {
                if (BadParameter((reg_names)EVp_PPMU_V,values[ii],pin_array[ii])) {
                    delete [] values;
		    return(FALSE);
                }
            }
        }

        if(BadParameter((reg_names)EVp_UNIT_C,State,pin_array[0]) ||
                BadParameter((reg_names)EVp_DLY,Delay,pin_array[0])) {
	  delete [] values;
	  return(FALSE);
        }
	if (values){
	  delete [] values;
	  values = NULL;
	}
    }
                        //voltage_ppmu
    if(ETIC_NEED_PARAM_CHECK() && Action==SET_PPMU) {
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
                BadParameter((reg_names)EVp_PPMU_V,Value,PinDef) ||
                BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
                BadParameter((reg_names)EVp_DLY,Delay,PinDef))
            return(FALSE);

    }

                        //measure_voltage_ppmu
    if(ETIC_NEED_PARAM_CHECK() && Action==MEASURE_PPMU){

        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
           BadParameter((reg_names)EVp_AVERAGES,Averages,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef)){
                        //nasty trick for handling indirect
                        //return value to the calling routine
        EVe_VoltagePmu *tmp = (EVe_VoltagePmu *)this;
            tmp->Measurement    = TR_NO_FLOAT;
            return(FALSE);
        }
    }
                        //test_voltage_ppmu
    if(ETIC_NEED_PARAM_CHECK() && Action==TEST_PPMU){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
           BadParameter((reg_names)EVp_AVERAGES,Averages,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef)){
                        //nasty trick for handling
                        //indirect return value to the calling routine
            EVe_VoltagePmu *tmp = (EVe_VoltagePmu *)this;
            tmp->Result         = FALSE;
            return(FALSE);
        }
    }

                        //test_current_ppmu_array
    if(ETIC_NEED_PARAM_CHECK() && Action==TEST_PPMU_ARRAY){
        if ((PinDefArray == NULL) || (Lo_LimArray == NULL) || (Hi_LimArray == NULL)) {
            char buff[256];
            sprintf(buff, "EVe_VoltagePmu::ParamCheck() - PinDefArray == 0x%0*tX, Lo_LimArray == 0x%0*tX, Hi_LimArray == 0x%0*tX",
                    int(sizeof(ev_ArrayId*)<<1), (uintptr_t)PinDefArray, int(sizeof(ev_ArrayId*)<<1), (uintptr_t)Lo_LimArray, int(sizeof(ev_ArrayId*)<<1), (uintptr_t)Hi_LimArray); // 32_to_64_porting
            oops (buff);
            return(FALSE);
        }
        if ((!PinDefArray->HasIntegerData ()) || (Lo_LimArray->HasIntegerData ()) || (Hi_LimArray->HasIntegerData ())) {
            char buff[256];
            sprintf(buff, "EVe_VoltagePmu::ParamCheck() - PinDefArray->HasIntegerData == %s, Lo_LimArray->HasIntegerData == %s, Hi_LimArray->HasIntegerData == %s",
                    PinDefArray->HasIntegerData () ? "TRUE" : "FALSE", Lo_LimArray->HasIntegerData () ? "TRUE" : "FALSE",
                    Hi_LimArray->HasIntegerData () ? "TRUE" : "FALSE");
            oops (buff);
            return(FALSE);
        }

        int num_pins = PinDefArray->GetNumPoints ();
        int num_mins = Lo_LimArray->GetNumPoints ();
        int num_maxs = Hi_LimArray->GetNumPoints ();
        const ev_ArrayInt *pin_array = PinDefArray->GetConstIntArray ();

        if ((pin_array == NULL) || (num_pins < 1)) {
            char buff[256];
            sprintf(buff, "EVe_VoltagePmu::ParamCheck() - pin_array == 0x%0*tX, num_pins == %d, num_mins == %d, num_maxs == %d",
                    int(sizeof(ev_ArrayId*)<<1), (uintptr_t)pin_array, num_pins, num_mins, num_maxs); // 32_to_64_porting
            oops (buff);
            return(FALSE);
        }

        for (int ii = 0; ii < num_pins; ii++) {
            if (BadParameter((reg_names)EVp_PIN_DEF,(int)pin_array[ii],pin_array[ii])) {
                //nasty trick for handling
                //indirect return value to the calling routine
                EVe_VoltagePmu *tmp = (EVe_VoltagePmu *)this;
                tmp->Result = FALSE;
                return(FALSE);
            }
        }

        if(BadParameter((reg_names)EVp_AVERAGES,Averages,pin_array[0]) ||
                BadParameter((reg_names)EVp_DLY,Delay,pin_array[0]) ||
                BadParameter((reg_names)EVp_UNIT_C,(int)State,pin_array[0])) {
            //nasty trick for handling
            //indirect return value to the calling routine
            EVe_VoltagePmu *tmp = (EVe_VoltagePmu *)this;
            tmp->Result = FALSE;
            return(FALSE);
        }
    }

                                  //get_voltage_pmu
    if(ETIC_NEED_PARAM_CHECK() && (Action==GET))
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
            return(FALSE);

                        //voltage_pmu

    if(ETIC_NEED_PARAM_CHECK() && (Action==SET)){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
           BadParameter((reg_names)EVp_PMU_V,Value,(reg_names)EVp_PMU_VR,V_Range,(float)0.0,PinDef,EVp_ABS_LESS_THAN) ||
           BadParameter((reg_names)EVp_PMU_IR, I_Range,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C, State, PinDef) ||
           BadParameter((reg_names)EVp_DLY, Delay, PinDef))
            return(FALSE);
    }

                        //measure_voltage_pmu
    if(ETIC_NEED_PARAM_CHECK() && (Action==MEASURE)){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
           BadParameter((reg_names)EVp_PMU_VR, V_Range,PinDef) ||
           BadParameter((reg_names)EVp_AVERAGES,Averages,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef)){
                        //nasty trick for handling indirect
                        //return value to the calling routine
            EVe_VoltagePmu *tmp = (EVe_VoltagePmu *)this;
            tmp->Measurement    = TR_NO_FLOAT;
            return(FALSE);
        }
    }

                        //test_voltage_pmu
    if(ETIC_NEED_PARAM_CHECK() && (Action==TEST)){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
           BadParameter((reg_names)EVp_FLT_VAL,Lo_Lim,PinDef) ||
           BadParameter((reg_names)EVp_FLT_VAL,Hi_Lim,PinDef) ||
           BadParameter((reg_names)EVp_PMU_VR,V_Range,PinDef) ||
           BadParameter((reg_names)EVp_AVERAGES,Averages,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef)){
                        //nasty trick for handling
                        //indirect return value to the calling routine
            EVe_VoltagePmu *tmp = (EVe_VoltagePmu *)this;
            tmp->Result         = FALSE;
            return(FALSE);
        }
    }

    return(TRUE);
}

void
voltage_pmu(const EV_Pgid& pin_def,
        const ev_multi_float& value,
        float v_range,
        float i_range,
        float i_clamp_lo,
        float i_clamp_hi,
        ev_RTLS_on_off state,
        float delay,
        const ev_MinorId& minor_id,
        const char *source_file,
        unsigned32 line_num)
{
   Region_Timer rt( "voltage_pmu", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_VoltagePmu* pmu =
    new EVe_VoltagePmu(EVe_VoltagePmu::SET,
               pin_def,
               value,
               v_range,
               i_range,
               i_clamp_lo,
               i_clamp_hi,
               _NV_,
               _NV_,
               state,
               EX_NC,
               delay,
               TR_NO_INT,
               NULL,
               NULL,
               NULL,
               NULL,
               "",
               minor_id,
               source_file,
               line_num);
    if((pmu->ParamCheck()==FALSE) || (pmu->ClampParamCheck()==FALSE)){
        pmu->SetStatusBits(EVe_BaseEtic::ParamError);
        pmu->SetParamCheckFail(TRUE);
        return;
    }
    pmu->DoRPC(TRUE);
}

#endif
