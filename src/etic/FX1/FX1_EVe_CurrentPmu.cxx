/********************************************************************************
   Created:  Rajshri

   Module:  FX1_EVe_CurrentPmu.cxx

   Description:

   History:
   
***********************************************************************************/

#include <etic/EVe_CurrentPmu.hxx>
#include <FX1_tester_specific.hxx>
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

extern void eve_get_voltage_pmu(EV_Pgid PinDef, ev_multi_float& Value, float& V_Range, float& I_Range,
                                float& Clamp_Lo, float& Clamp_Hi, ev_RTLS_on_off& State, float& Delay);

extern void eve_GetCPMUs(EV_Pgid PinDef, evTestCh *cpmu_list, unsigned short *chan_num); 

extern void eve_GetChanSiteLists(EV_Pgid PinDef,
                             evTestCh *l1,ev_SiteNumber *s1, unsigned short *chan_num1,
                             evTestCh *l2,ev_SiteNumber *s2, unsigned short *chan_num2,
                             evTestCh *l3,ev_SiteNumber *s3, unsigned short *chan_num3,
                             evTestCh *l4,ev_SiteNumber *s4, unsigned short *chan_num4);

#include <stdlib.h>

    /* This routine is used for auto range to get into a range where the value is greater than 5% of the range */
static float EVr_RangeDelays[] = {
    200e-6,
    500e-6,
    1e-3,
    2e-3,
    4e-3,
    8e-3
};

// This routine returns the delay based on the user's Force Current range
tr_float_t EVe_GetIForceDelay( int range ){

    tr_float_t force_delay = 0.0;

    switch (range){
            case EVr_PPMU_2UA_RANGE:  
		 force_delay = 400e-6; 
		 break;
            case EVr_PPMU_20UA_RANGE:
	         force_delay = 130e-6; 
		 break;
            case EVr_PPMU_200UA_RANGE:
	         force_delay = 45e-6; 
		 break;
            case EVr_PPMU_2MA_RANGE:
            case EVr_PPMU_25MA_RANGE:
	         force_delay = 35e-6; 
		 break;
                 default: 
		 force_delay = 400e-6; 
		 break;
    }
return force_delay;
}

// This routine returns the delay based on the user's Current Meas range
tr_float_t EVe_GetIMeasDelay( int range ){

    tr_float_t meas_delay = 0.0;

    switch (range){
            case EVr_PPMU_2UA_RANGE:  
		 meas_delay = 620e-6; 
		 break;
            case EVr_PPMU_20UA_RANGE:
	         meas_delay = 65e-6; 
		 break;
            case EVr_PPMU_200UA_RANGE:
	         meas_delay = 45e-6; 
		 break;
            case EVr_PPMU_2MA_RANGE:
            case EVr_PPMU_25MA_RANGE:
	         meas_delay = 30e-6; 
		 break;
                 default: 
		 meas_delay = 620e-6;
		 break;
    }
return meas_delay;
}

void
eve_measure_current_pmu(const EV_Pgid& pin_def, tr_float_t i_range, ev_RTLS_on_off state, tr_float_t delay,
            int32 averages, ev_multi_float& result, float sim_result);
void
eve_get_current_pmu(EV_Pgid PinDef, ev_multi_float& Value, float& V_Range, float& I_Range, float& Clamp_Lo,
            float& Clamp_Hi, ev_RTLS_on_off& State, float& Delay);

bool ev_ChannelHasAttr(const evTestCh &ch, evAttrFlags flag)
{
    evTestChAttr *attr = ev_conf.GetTesterChannelAttr(ch.Get());
    return (attr != NULL) ? attr -> IsAttrFlagSet(flag) : false;
}

void EVe_CurrentPmu::
Execute()
{
  if(F_SPECIFIED(Average))
      MAX_AVERAGE(Average);
  TPADone = FALSE;

  if (Action == GET)
    {
        RTTS_TRACE8(EV_GET_CURRENT_PMU,"EVe_CurrentPmu::Execute-GET(%d, 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X, 0x%08X)",
                (int)PinDef, &Value, &I_Range, &V_Range, &Clamp_Lo, &Clamp_Hi, &State, &Delay);

        eve_get_current_pmu(PinDef, Value, V_Range, I_Range, Clamp_Lo, Clamp_Hi, State, Delay);

        RTTS_TRACE0(EV_GET_CURRENT_PMU,"EVe_CurrentPmu::Execute-GET complete");

    }
    else if (Action == SET)
    {
        Region_Timer rt( "EVe_CurrentPmu::Execute -- SET", __FILE__, __LINE__,
            this );
                      // current_pmu

    tr_float_t new_irange, new_clamp = TR_NO_FLOAT;
    tr_float_t value = TR_NO_FLOAT;

    ev_multi_float::GT_State value_state = Value.GetState();

    tr_float_t delay = EVr_DELAY_VALUE(Delay, EVr_PMU_POWER_STATE_DELAY);
    if (delay < EVr_PMU_POWER_STATE_DELAY)
        delay = EVr_PMU_POWER_STATE_DELAY;
    // NEED_REPLACE - There are up to 4 CPMUs - don't see this gets used anywhere
    //                will come back here if there's any problem relating to this PMU delay
    if (F_SPECIFIED(delay))
        ev_conf.SetPmuDelay( 0 , delay); 

    RTTS_TRACE8(EV_CURRENT_PMU,"EVe_CurrentPmu::Execute-SET(%d, %g, %g, %g, %g, %g, %d, %g)",
            (int)PinDef, (float)Value, I_Range, V_Range, Clamp_Lo, Clamp_Hi, State, Delay);

    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;

    eve_GetCPMUs(PinDef, cpmu_list, &chan_num);
    ev_SiteIterator SiteIter(cxt -> ActiveSites);
    ev_SiteNumber FirstSite = SiteIter.Start();
    if (value_state != ev_multi_float::GT_NO_CHANGE)       // get proper force value
        value = Value.GetValue(FirstSite);
    else
        value = TR_NO_FLOAT;

    if (F_SPECIFIED(I_Range))
        new_irange = I_Range;
    else
        new_irange = value;

    int SeqMode = 0;
    if (State != OO_NC)
    {
        switch (State) {
                case DISCONN:
            SeqMode = 0x10;
            break;
                case REMOVE:
            SeqMode = 0x30;
            break;
                case APPLY:
            SeqMode = 0x3;
            break;
                case CONN:
            SeqMode = 0x1;
            break;
                case POWER_DOWN:
            SeqMode = 0x20;
            break;
                case POWER_UP:
            SeqMode = 0x2;
            break;
                default:
            break;
        }
    }

    if (F_SPECIFIED(value)) {

        ev_VISettings vis1;
        vis1.ForceMode = ev_VISettings::CURRENT;
        vis1.ForceValue = 0.0;
        vis1.ForceRange = F_SPECIFIED (new_irange) ? new_irange : 200e-6;
        if(F_SPECIFIED(Clamp_Lo))
            vis1.ClampMin = Clamp_Lo;
        if(F_SPECIFIED(Clamp_Hi))
            vis1.ClampMax = Clamp_Hi;
        vis1.Bandwidth = ev_VISettings::LOW_BANDWIDTH;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis1, NULL, FALSE);
    }

    if (SeqMode & 0x1) {                                   // Connect
        evWrite(PERLY, PinDef, EVr_MEAS_RELAY_OFF);
        evWrite(PERLY, PinDef, EVr_CAL_RELAY_ON); //CAL relay on
    }

    // POWER_UP and CONN must connect these relays LTXun06883
    if (SeqMode & 0x3) {                                    // Connect and Power up
        evWrite(PECAL, PinDef, EVr_PMU_RELAY_ON); //Analog1 relay on
        //connect ovi as CPMU to analog bus 
        ev_VISettings abus;
        abus.AbusMode = ev_VISettings::ABUS_ON;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
        ev_delay (1.0e-3);//wait 1ms for connecting to analog bus 
    }

    if (SeqMode & 0x2) {                                    // Power up
        // power down for relay sequence        
        ev_VISettings vis_gate;
        vis_gate.Gate = ev_VISettings::GATE_OFF;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate,NULL, FALSE);
    }
    if (SeqMode & 0x10) {                               // Disconnect
        evWrite(PERLY, PinDef, EVr_MEAS_RELAY_OFF);
        evWrite(PERLY, PinDef, EVr_CAL_RELAY_OFF);
        ev_delay (100e-6); // Wait for relay to settle
    }

    if (SeqMode & 0x20) {                               // Power down        
        //turn gate off
        ev_VISettings vis_gate;
        vis_gate.Gate = ev_VISettings::GATE_OFF;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate,NULL, FALSE);
    }

    if (SeqMode & 0x10) {                               // Disconnect
        evWrite(PERLY, PinDef, EVr_CAL_RELAY_OFF);      //Disconnect pin from DPMTX
    }

    // POWER_DOWN and DISCONN must connect these relays LTXun06883
    if (SeqMode & 0x30) {                               // Disconnect and Power down
       evWrite(PECAL, PinDef, EVr_PMU_RELAY_OFF);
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
        vis4.ForceMode = ev_VISettings::CURRENT;
        vis4.ForceRange = new_irange;
    }
    if (F_SPECIFIED(V_Range))
    {
        vis4.MeasRange = V_Range;
        vis4.MeasMode  = ev_VISettings::VOLTAGE;
    }
    
    if (F_SPECIFIED(FLOAT_ABSOLUTE(Clamp_Lo)) || F_SPECIFIED(FLOAT_ABSOLUTE(Clamp_Hi)))
    {
        vis4.ClampMax = ( F_SPECIFIED(Clamp_Hi) ? Clamp_Hi : (F_SPECIFIED(V_Range) ?  FLOAT_ABSOLUTE(V_Range) : 15.999));
        vis4.ClampMin = ( F_SPECIFIED(Clamp_Lo) ? Clamp_Lo : (F_SPECIFIED(V_Range) ?  -(FLOAT_ABSOLUTE(V_Range)) : -15.999));
    }
    if(F_SPECIFIED(value) || F_SPECIFIED(V_Range))
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis4, NULL, FALSE);

    ev_delay (delay);  // user specified delay

    RTTS_TRACE0(EV_CURRENT_PMU,"EVe_CurrentPmu::Execute-SET complete");

    }
    else if (Action == MEASURE)
    {
        Region_Timer rt( "EVe_CurrentPmu::Execute -- MEASURE", __FILE__,
            __LINE__, this );
          // measure_current_pmu     Fusion - Delta Series RTTS

    RTTS_TRACE4(EV_MEASURE_CURRENT_PMU,"EVe_CurrentPmu::Execute-MEASURE(%d, %g, %g, %d)",
            (int)PinDef, I_Range, Delay, Average);

    
    /* Before MeasMethod support was added, it defaulted to MM_NC
       and Delay was not altered, so only change Delay if we
       are not MM_NC
    */
#if 0
    tr_float_t delay;
    if (MeasMethod != MM_NC) {  /* backwards compatible before adding MeasMethod delay was not set */
       if ((Delay == TR_NO_FLOAT) && ((State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)))
           delay = 1.0e-3;
       else
           delay = EVr_DELAY_VALUE(Delay, EVr_PMU_MEAS_DELAY);
    }
#endif
    
    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;
    //get CPMU list
    eve_GetCPMUs(PinDef, cpmu_list, &chan_num);

    if ( MeasMethod == SERIAL )
    {      // sequence through each pin and test
          ev_VISettings vis_gate;
          vis_gate.Gate = ev_VISettings::GATE_OFF;
          if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
              
              ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);
              evWrite(PERLY, PinDef, EVr_MEAS_RELAY_OFF);
              ev_delay(400e-6); //400us to turn off OVI gate 
          }

         
          evTestCh      l1[MAX_TESTER_PINS_ARRAYSIZE],l2[MAX_TESTER_PINS_ARRAYSIZE], l3[MAX_TESTER_PINS_ARRAYSIZE], l4[MAX_TESTER_PINS_ARRAYSIZE]; //one pin at a time
          ev_SiteNumber s1[MAX_TESTER_PINS_ARRAYSIZE],s2[MAX_TESTER_PINS_ARRAYSIZE], s3[MAX_TESTER_PINS_ARRAYSIZE], s4[MAX_TESTER_PINS_ARRAYSIZE];
          unsigned short chan_num1=0,chan_num2=0,chan_num3=0,chan_num4=0;

          //get channel list and site list for each cage - 4 cages
          eve_GetChanSiteLists(PinDef,l1,s1,&chan_num1,l2,s2,&chan_num2,l3,s3,&chan_num3,l4,s4,&chan_num4);

          //Make 4 measurements max for each RPC
          float           res[MAX_CPMU];
          evTestCh        vi_chan_list[MAX_CPMU];
          evTestCh        test_chan_list[MAX_CPMU];
          ev_SiteNumber   site_list[MAX_CPMU];
          unsigned short  ch_num = 0;
          ev_VISettings   meas;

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
                  ev_PmuPreConnect(l1[i1], State,cpmu_list[ch_num]); //Take out gate parameter      
                  vi_chan_list[ch_num] = cpmu_list[ch_num];
                  test_chan_list[ch_num] = l1[i1];
                  site_list[ch_num] = s1[i1];
                  ch_num++;
                  i1++;
              }
              if(i2 < chan_num2)
              {
                  //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
                  evWrite(PECAL, l2[i2],EVr_PMU_RELAY_ON);
                  // perform any pre-measurement relay sequencing
                  ev_PmuPreConnect(l2[i2], State,cpmu_list[ch_num]); //Take out gate parameter 
                  vi_chan_list[ch_num] = cpmu_list[ch_num];
                  test_chan_list[ch_num] = l2[i2];
                  site_list[ch_num] = s2[i2];
                  ch_num++;
                  i2++;
              }
              if(i3 < chan_num3)
              {
                  //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
                  evWrite(PECAL, l3[i3],EVr_PMU_RELAY_ON);
                  // perform any pre-measurement relay sequencing
                  ev_PmuPreConnect(l3[i3], State,cpmu_list[ch_num]); //Take out gate parameter 
                  vi_chan_list[ch_num] = cpmu_list[ch_num];
                  test_chan_list[ch_num] = l3[i3];
                  site_list[ch_num] = s3[i3];
                  ch_num++;
                  i3++;
              }
              if(i4 < chan_num4)
              {
                  //if (ev_ConnectPEC_PMU(l1[chan_num], connected_board)) 
                  evWrite(PECAL, l4[i4],EVr_PMU_RELAY_ON);
                  // perform any pre-measurement relay sequencing
                  ev_PmuPreConnect(l4[i4], State,cpmu_list[ch_num]); //Take out gate parameter 
                  vi_chan_list[ch_num] = cpmu_list[ch_num];
                  test_chan_list[ch_num] = l4[i4];
                  site_list[ch_num] = s4[i4]; 
                  ch_num++;
                  i4++;
              }

              if (F_SPECIFIED (Delay))
                  ev_delay (Delay);

              meas.MeasRange = I_Range;
              if(I_SPECIFIED(Average))
                  meas.MeasAverage = Average;
              
              meas.MeasMode = ev_VISettings::CURRENT;
              ev_vi_action_execute(vi_chan_list, ch_num, VI_SET_AND_MEASURE, &meas, res);
              for(int i =0; i < ch_num; i++)
              {
                  Measurement[site_list[i]] += MeasVal[test_chan_list[i]] = res[i];
                  // perform any post-measurement relay sequencing
                  ev_PmuPostConnect(test_chan_list[i], State, vi_chan_list[i]);           
                  // perform limit checking and update boolean result return data
                  ResultAttr[test_chan_list[i]] = TRUE; 
                  TR_DEBUG4(EV_TEST_CURRENT_PMU, BIT_0,0, "site = %d, channel = %d, measured value = %f, result = %d",
                            site_list[i], (int)test_chan_list[i], res[i], Result[site_list[i]]);
              }
              meas.Init();
          }//for
          if(chan_num)
          {
              ev_VISettings disconn;
              disconn.AbusMode = ev_VISettings::ABUS_OFF;
              ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &disconn, NULL, FALSE);
          }

      } else {  // end of SERIAL measurement mode

          if (MeasMethod != MM_NC) {
	      GangedMeas = TRUE;
	  }

          eve_measure_current_pmu(PinDef, I_Range, State, Delay, Average, Measurement, EVe_simulated_user_result);

      }  // end of GANGED/PARALLEL measurement mode

    RTTS_TRACE0(EV_MEASURE_CURRENT_PMU,"EVe_CurrentPmu::Execute-MEASURE complete");
    }
    else if (Action == TEST)
    {
        Region_Timer rt( "EVe_CurrentPmu::Execute -- TEST", __FILE__, __LINE__,
            this );

    tr_float_t delay;

    RTTS_TRACE7(EV_TEST_CURRENT_PMU,"EVe_CurrentPmu::Execute-TEST(%d, %f, %f, %f, %d, %f, %d)",
            (int)PinDef, (float)Lo_Lim, (float)Hi_Lim, I_Range, Average, Delay, State);

    if ((Delay == TR_NO_FLOAT) && ((State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)))
        delay = 1.0e-3;
    else
        delay = EVr_DELAY_VALUE(Delay, EVr_PMU_MEAS_DELAY);

    if (MeasMethod == SERIAL)
    {      // sequence through each pin and test
          
          evTestCh cpmu_list[MAX_CPMU];
          unsigned short chan_num = 0;

          eve_GetCPMUs(PinDef, cpmu_list, &chan_num);
          ev_VISettings vis_gate;
          vis_gate.Gate = ev_VISettings::GATE_OFF;
          if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
              ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);
              evWrite(PERLY, PinDef, EVr_MEAS_RELAY_OFF);
              ev_delay(400e-6); //400us to turn off OVI gate 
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
                  evWrite(PECAL, l2[i2],EVr_PMU_RELAY_ON);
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
                  evWrite(PECAL, l3[i3],EVr_PMU_RELAY_ON);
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
                  evWrite(PECAL, l4[i4],EVr_PMU_RELAY_ON);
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
              meas.MeasRange = I_Range;
              if(I_SPECIFIED(Average))
                  meas.MeasAverage = Average;
              
              meas.MeasMode = ev_VISettings::CURRENT;
              ev_vi_action_execute(vi_chan_list, ch_num, VI_SET_AND_MEASURE, &meas, res);
              meas.Init();
              tr_float_t low_limit; 
              tr_float_t high_limit; 

              for(int i =0; i < ch_num; i++)
              {
		if (tr_sp->hwp_to_hw)
                  Measurement[site_list[i]] += MeasVal[test_chan_list[i]] = res[i];
		else
                  Measurement[site_list[i]] = MeasVal[test_chan_list[i]] = EVe_simulated_user_result;
                  // perform any post-measurement relay sequencing
                  ev_PmuPostConnect(test_chan_list[i], State, vi_chan_list[i]);
              
                  // perform limit checking and update boolean result return data
                  ResultAttr[test_chan_list[i]] = TRUE;             
              
                  low_limit = Lo_Lim.GetValue(site_list[i]);
                  high_limit = Hi_Lim.GetValue(site_list[i]);
              
                  if (F_SPECIFIED(low_limit))
                  {
                      if (MeasVal[test_chan_list[i]] < low_limit) 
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

                  TR_DEBUG4(EV_TEST_CURRENT_PMU, BIT_0,0, "site = %d, channel = %d, measured value = %f, result = %d",
                            site_list[i], (int)test_chan_list[i], res[i], Result[site_list[i]]);
              }
          }//end pin loop
          if(chan_num)
          {
              ev_VISettings disconn;
              disconn.AbusMode = ev_VISettings::ABUS_OFF;
              ev_vi_action_execute(vi_chan_list, ch_num, VI_SET, &disconn, NULL, FALSE);
          }

      } else {  // end of SERIAL measurement mode

          GangedMeas = TRUE;

          eve_measure_current_pmu(PinDef, I_Range, State, delay, Average, Measurement, EVe_simulated_user_result);

          // perform limit checking and update boolean result return data
          ev_PackedSiteIterator iter (cxt -> ActiveSites);
          for (ev_SiteNumber site_num_inner = iter.Start (); !iter.Done (); site_num_inner = iter.Next ()) {
          Result[site_num_inner] = TRUE;        // default to PASS

          // get the parameters for this site
          tr_float_t low_limit  = Lo_Lim.GetValue(site_num_inner);
          tr_float_t high_limit = Hi_Lim.GetValue(site_num_inner);

          if (F_SPECIFIED(low_limit))
              if (Measurement[site_num_inner] < low_limit)
              Result[site_num_inner] = FALSE;

          if (F_SPECIFIED(high_limit))
              if (Measurement[site_num_inner] > high_limit)
              Result[site_num_inner] = FALSE;
          }
      }  // end of GANGED measurement mode

      if (DlogOFF != TRUE) {
          float noVal = 0.0;
          ev_RTLS_on_off offState =  OO_NC;
          eve_get_current_pmu( PinDef, DlogVal, noVal, noVal, noVal, noVal,offState, noVal );
      }

      RTTS_TRACE0(EV_TEST_CURRENT_PMU,"EVe_CurrentPmu::Execute-TEST complete");

    }
    else if (Action == SET_PPMU)
    {
        Region_Timer rt( "EVe_CurrentPmu::Execute -- SET_PPMU", __FILE__, __LINE__, this );

	RTTS_TRACE7(TR_CURRENT_PPMU,"EVe_CurrentPmu::Execute-SET_PPMU(%d, %g, %g, %g, %g, %d, %g)",
		    (int)PinDef, (float)Value, I_Range, Clamp_Lo, Clamp_Hi, State, Delay);

    /* Fusion RTTS */

    int connect_type = 0;
    int32 dummy_rng = 0;
    ev_multi_int32 dummy_multi_rng = 0;
    tr_float_t delay_value = 0.0;
    tr_float_t value = TR_NO_FLOAT;
    ev_multi_float::GT_State value_state = Value.GetState();

    ev_SiteIterator SiteIter(cxt -> ActiveSites);
    ev_SiteNumber FirstSite = SiteIter.Start();
    if (value_state != ev_multi_float::GT_NO_CHANGE)       // get proper force value
        value = Value.GetValue(FirstSite);
    int32 IterPin = 0;
    TPAChannelIterator ChanLoop (PinDef);

    switch (State){
	    case CONN:       connect_type = 0x2; break;
            case POWER_UP:   connect_type = 0x1; break;
            case APPLY:      connect_type = 0x3; break;
            case POWER_DOWN: break;
            case DISCONN:
            case REMOVE:     break;
	}


	// If the pin group has PECFX attributes
    if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX)){	    
	
	evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter
	
	int hiZ_val = evRead (PPMUCR, PinDef, hiZ_val);
	
	if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {

	    if (DisableVoltageClampFixes == false) {
		evWrite (PPMUCR, PinDef, 0xC0);
		if (F_SPECIFIED (Clamp_Lo))
		    evWrite (PEPPCL, PinDef, Clamp_Lo, dummy_rng);
		if (F_SPECIFIED (Clamp_Hi))
		    evWrite (PEPPCH, PinDef, Clamp_Hi, dummy_rng);
	    }
	    else {
		if((F_SPECIFIED (Clamp_Lo))||(F_SPECIFIED (Clamp_Hi))){//--mk
		    evWrite (PPMUCR, PinDef, 0xC0); 
		    if(F_SPECIFIED (Clamp_Lo))
			evWrite(PEPPCL, PinDef, Clamp_Lo, dummy_rng);
		    if(F_SPECIFIED (Clamp_Hi))
			evWrite(PEPPCH, PinDef, Clamp_Hi, dummy_rng);
		}
	    }

	    if(Value != ev_multi_float(0.0)){ 
		if(!(hiZ_val & EVr_PPMU_MASK)){//PPMU in HiZ mode
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_IRangeBits[0]); // Lowest Current Range and force voltage mode 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE); // Lowest Current Range and force voltage mode 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);//gate on PPMU
		    ev_delay (30e-6);
		    evWrite (PPMUCR, PinDef, EVr_PPMU_IFORCE_MODE);// force current 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);// measure voltage 
		    evWrite (PEPPMUFI, PinDef, (float)0.0);// force 0.0A
		    
		    if (I_Range == TR_AUTO_RANGE){
			evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range i.e 25mA 
			delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
		    }
		    else if (F_SPECIFIED (I_Range)) {                   // Set the PECFX I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    else { // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    
		    if (Value != ev_multi_float(TR_NO_FLOAT)){
			if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
			    evWrite (PEPPMUFI, PinDef, Value, dummy_multi_rng);
			ev_delay(delay_value); // Set the delay based on the force range
		    }
		    
		}else{// not HiZ
		    evWrite (PPMUCR, PinDef, EVr_PPMU_IFORCE_MODE);  // force current 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);   // measure voltage 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);       // enable PPMU driver

		    if (I_Range == TR_AUTO_RANGE){
			evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range i.e 25mA 
			delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE);
		    }
		    else if (F_SPECIFIED (I_Range)) {                   // Set the PECFX I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    else { // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    
		    if (Value != ev_multi_float(TR_NO_FLOAT)){
			if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
			    evWrite (PEPPMUFI, PinDef, Value, dummy_multi_rng);
			ev_delay (delay_value); // Set the delay based on the force range  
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
		while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		    ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	    }else{// FI = 0A  --   HiZ mode
		if (connect_type & 0x3) {
		    if (connect_type & 0x1){
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);   // disonnect the PPMU relay
			ev_delay (200e-6);
			evWrite (PPMUCR, PinDef, ev_IRangeBits[0]);// Lowest Current Range
			evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);// Voltage Force Mode
			evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE); // Meas Voltage Mode
			evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);//gate off PPMU
			ev_delay (50e-6);
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   // re-connect the PPMU relay
			while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
			    ev_conf.SetPPmuHiZMode (IterPin, true); // PPMU Enabled, turn off HiZ Mode
		    }
		    if (connect_type & 0x2) {
			int meas_val = evRead (PERLY, PinDef, meas_val);
			if (((meas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (meas_val == TR_MULTI_INT)){
			    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			    ev_delay (500e-6);
			}
			else if (((meas_val & EVr_MEAS_RELAY_MASK) == 0) || (meas_val == TR_MULTI_INT)) {
			    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			    ev_delay (250e-6);
			}    
		    }    
		}
	    }
	}else {
	    if ((State == REMOVE) || (State == DISCONN)) {
		evWrite (PPMUCR, PinDef, 0xC0); //Enable the PPMU clamps before doing the remove/disconn
		if(hiZ_val & EVr_PPMU_MASK){
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_IRangeBits[0]);// Lowest Current Range                   
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);// Voltage Force Mode                
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE );// Meas Voltage Mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);//gate on PPMU
		    ev_delay (30e-6);
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		}else{
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_IRangeBits[0]);// Lowest Current Range
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		}
		evWrite (PPMUCR, PinDef, 0x80); //Disable the voltage clamps --mk
	    }
	    else if (State == POWER_DOWN){
		evWrite (PPMUCR, PinDef, 0xC0); //Enable the PPMU clamps before doing the remove/disconn
		evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);    //gate off PPMU
		evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		evWrite (PPMUCR, PinDef, 0x80); //Disable the voltage clamps --mk
	    }
	    while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	}
    } // end of if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX))


    // If the pin group has PECHV  attributes
    if (ev_conf.HasPinAttr(PinDef, evAttr_PECHV)){ // TEMPNT - Need to update once the driver sequencing is established.
	
	evTestChAttrFilter HV_Filter (evAttr_PECHV); // Set the PECHV filter
	
	int hiZ_val = evRead (PPMUCR, PinDef, hiZ_val);
	
	if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {

	    if (DisableVoltageClampFixes == false) {
		evWrite (PPMUCR, PinDef, 0xC0);                            // Enable the clamps
		if (F_SPECIFIED (Clamp_Lo))
		    evWrite (PEPPCL, PinDef, Clamp_Lo, dummy_rng);         // Set the Low Clamp
		if (F_SPECIFIED (Clamp_Hi))
		    evWrite(PEPPCH, PinDef, Clamp_Hi, dummy_rng);          // Set the High Clamp
	    }
	    else {
		if((F_SPECIFIED (Clamp_Lo))||(F_SPECIFIED (Clamp_Hi))){ 
		    evWrite (PPMUCR, PinDef, 0xC0);                        // Enable the clamps
		    if(F_SPECIFIED (Clamp_Lo))
			evWrite(PEPPCL, PinDef, Clamp_Lo, dummy_rng);      // Set the Low Clamp
		    if(F_SPECIFIED (Clamp_Hi))
			evWrite(PEPPCH, PinDef, Clamp_Hi, dummy_rng);      // Set the High Clamp
		}
	    }

	    if(Value != ev_multi_float(0.0)){ 
		if(!(hiZ_val & EVr_PPMU_MASK)){                         //PPMU in HiZ mode
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHV_IRangeBits[0]);   // Lowest Current Range i.e. 20uA 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);     // Set PPMU to force voltage mode 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);          // Gate ON PPMU
		    ev_delay (30e-6);
		    evWrite (PPMUCR, PinDef, EVr_PPMU_IFORCE_MODE);     // Set PPMU to force current mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);      // Set PPMU to measure voltage mode
		    evWrite (PEPPMUFI, PinDef, (float)0.0);             // Force 0.0A
		    
		    if (I_Range == TR_AUTO_RANGE){
			evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);         // Highest I range i.e 20mA 
			delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
		    }
		    else if (F_SPECIFIED (I_Range)) {                          // Set the PECHV I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHV_FIRangeVals[RangeIndex])    // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHV_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHV_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    else { // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHV_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHV_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHV_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    
		    if (Value != ev_multi_float(TR_NO_FLOAT)){
			if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
			    evWrite (PEPPMUFI, PinDef, Value, dummy_multi_rng);
			ev_delay(delay_value);                                   // Set the delay based on the force range
		    }
		    
		} else {                                                 //PPMU is  not in HiZ mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_IFORCE_MODE);     // Set PPMU to force current mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);      // Set PPMU to measure voltage mode 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);          // Enable/Gate ON  PPMU driver
		    if (I_Range == TR_AUTO_RANGE){
			evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);  // Highest I range i.e 20mA 
			delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE);
		    }
		    else if (F_SPECIFIED (I_Range)) {                   // Set the PECHV I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHV_FIRangeVals[RangeIndex])  // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHV_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHV_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    else { // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHV_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHV_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHV_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    
		    if (Value != ev_multi_float(TR_NO_FLOAT)){
			if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
			    evWrite (PEPPMUFI, PinDef, Value, dummy_multi_rng);
			ev_delay (delay_value);                                  // Set the delay based on the force range  
		    }
		}
		
		int32 perly_val = evRead (PERLY, PinDef, perly_val);                  
		if ((State == CONN) || (State == APPLY)) {
		    if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON );
			ev_delay (250e-6);
		    }
		}

		if ((State == POWER_UP) || (State == APPLY)) {
		    if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON );
			ev_delay (500e-6);
		    }
		}
		while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		    ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	    } else {                                                          // FI = 0A  --   HiZ mode
		if (connect_type & 0x3) {  // APPLY
		    if (connect_type & 0x1){ // POWER_UP
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);        // disonnect the PPMU "relay"
			ev_delay (200e-6);
			evWrite (PPMUCR, PinDef, ev_PECHV_IRangeBits[0]);   // Set PPMU to  Lowest Current Range
			evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);     // Set PPMU to Voltage Force Mode
			evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);      // Set PPMU to Measure Voltage Mode
			evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);         // Disable/Gate OFF PPMU
			ev_delay (50e-6);
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);         // re-connect the PPMU "relay"
			while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
			    ev_conf.SetPPmuHiZMode (IterPin, true); // PPMU Enabled, turn off HiZ Mode
		    }
		    if (connect_type & 0x2) { // CONNECT
			int meas_val = evRead (PERLY, PinDef, meas_val);
			if (((meas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (meas_val == TR_MULTI_INT)){
			    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			    ev_delay (500e-6);
			}
			else if (((meas_val & EVr_MEAS_RELAY_MASK) == 0) || (meas_val == TR_MULTI_INT)) {
			    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			    ev_delay (250e-6);
			}
		    }    
		}
	    }
	}else {
	    if ((State == REMOVE) || (State == DISCONN)) {

		evWrite (PPMUCR, PinDef, 0xC0);                              //Enable the PPMU clamps before doing the remove/disconn

		if(hiZ_val & EVr_PPMU_MASK){
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHV_IRangeBits[0]);        // Set the PPMU to the Lowest Current Range                   
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);          // Set the PPMU to Force Voltage Mode                
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE );          // Set the PPMU to Measure Voltage Mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);               // Enable/Gate ON PPMU
		    ev_delay (30e-6);
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		}else{
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHV_IRangeBits[0]);        // Set PPMU to the  Lowest Current Range
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);          // Set the PPMU to Force Voltage Mode   
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);           // Set the PPMU to Measure Voltage Mode
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		}

		evWrite (PPMUCR, PinDef, 0x80);                            // Disable the voltage clamps
	    }
	    else if (State == POWER_DOWN){
		evWrite (PPMUCR, PinDef, 0xC0); //Enable the PPMU clamps before doing the remove/disconn
		evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);    //gate off PPMU
		evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		evWrite (PPMUCR, PinDef, 0x80); //Disable the voltage clamps
	    }
	    while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	}
    } // end of if (ev_conf.HasPinAttr(PinDef, evAttr_PECHV))

    // If the pin group has PECHS  attributes
    if (ev_conf.HasPinAttr(PinDef, evAttr_PECHS)){ 
	
	evTestChAttrFilter HS_Filter (evAttr_PECHS); // Set the PECHS filter
	
	int hiZ_val = evRead (PPMUCR, PinDef, hiZ_val);
	
	if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {

	    if (DisableVoltageClampFixes == false) {
		evWrite (PPMUCR, PinDef, 0xC0);                            // Enable the clamps
		if (F_SPECIFIED (Clamp_Lo))
		    evWrite (PEPPCL, PinDef, Clamp_Lo, dummy_rng);         // Set the Low Clamp
		if (F_SPECIFIED (Clamp_Hi))
		    evWrite (PEPPCH, PinDef, Clamp_Hi, dummy_rng);         // Set the High Clamp
	    }
	    else {
		if((F_SPECIFIED (Clamp_Lo))||(F_SPECIFIED (Clamp_Hi))){ 
		    evWrite (PPMUCR, PinDef, 0xC0);                        // Enable the clamps
		    if(F_SPECIFIED (Clamp_Lo))
			evWrite(PEPPCL, PinDef, Clamp_Lo, dummy_rng);      // Set the Low Clamp
		    if(F_SPECIFIED (Clamp_Hi))
			evWrite(PEPPCH, PinDef, Clamp_Hi, dummy_rng);      // Set the High Clamp
		}
	    }

	    if(Value != ev_multi_float(0.0)){ 
		if(!(hiZ_val & EVr_PPMU_MASK)){                         //PPMU in HiZ mode
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]);         // Lowest Current Range i.e. 2uA 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);     // Set PPMU to force voltage mode 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);          // Gate ON PPMU
		    ev_delay (30e-6);
		    evWrite (PPMUCR, PinDef, EVr_PPMU_IFORCE_MODE);     // Set PPMU to force current mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);      // Set PPMU to measure voltage mode
		    evWrite (PEPPMUFI, PinDef, (float)0.0);             // Force 0.0A
		    
		    if (I_Range == TR_AUTO_RANGE){
			evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);         // Highest I range i.e 32mA 
			delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
		    }
		    else if (F_SPECIFIED (I_Range)) {                          // Set the PECHV I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])    // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    else { // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    
		    if (Value != ev_multi_float(TR_NO_FLOAT)){
			if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
			    evWrite (PEPPMUFI, PinDef, Value, dummy_multi_rng);
			ev_delay(delay_value);                                   // Set the delay based on the force range
		    }
		    
		}else {                                                 //PPMU is  not in HiZ mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_IFORCE_MODE);     // Set PPMU to force current mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);      // Set PPMU to measure voltage mode 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);          // Enable/Gate ON  PPMU driver
		    if (I_Range == TR_AUTO_RANGE){
			evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);  // Highest I range i.e 32mA 
			delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE);
		    }
		    else if (F_SPECIFIED (I_Range)) {                   // Set the PECHS I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])  // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    else { // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    
		    if (Value != ev_multi_float(TR_NO_FLOAT)){
			if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
			    evWrite (PEPPMUFI, PinDef, Value, dummy_multi_rng);
			ev_delay (delay_value);                                  // Set the delay based on the force range  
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
		while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		    ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	    }else{                                                          // FI = 0A  --   HiZ mode
		if (connect_type & 0x3) {
		    if (connect_type & 0x1){
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);        // Disonnect PPMU to MEAS
			ev_delay (200e-6);
			evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]);   // Set PPMU to  Lowest Current Range
			evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);     // Set PPMU to Voltage Force Mode
			evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);      // Set PPMU to Measure Voltage Mode
			evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);         // Disable/Gate OFF PPMU
			ev_delay (50e-6);
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);         // Connect PPMU to MEAS
			while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
			    ev_conf.SetPPmuHiZMode (IterPin, true);
		    }
		    if (connect_type & 0x2) {
			int meas_val = evRead (PERLY, PinDef, meas_val);
			if (((meas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (meas_val == TR_MULTI_INT)){
			    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);      // Connect PPMU to MEAS
			    ev_delay (500e-6);
			}
			else if (((meas_val & EVr_MEAS_RELAY_MASK) == 0) || (meas_val == TR_MULTI_INT)) {
			    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			    ev_delay (250e-6);
			}    
		    }    
		}
	    }
	}else {
	    if ((State == REMOVE) || (State == DISCONN)) {

		evWrite (PPMUCR, PinDef, 0xC0);                              //Enable the PPMU clamps before doing the remove/disconn

		if(hiZ_val & EVr_PPMU_MASK){
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]);        // Set the PPMU to the Lowest Current Range                   
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);          // Set the PPMU to Force Voltage Mode                
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE );          // Set the PPMU to Measure Voltage Mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);               // Enable/Gate ON PPMU
		    ev_delay (30e-6);
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		}else{
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]);        // Set PPMU to the  Lowest Current Range
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);          // Set the PPMU to Force Voltage Mode   
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);           // Set the PPMU to Measure Voltage Mode
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		}
		evWrite (PPMUCR, PinDef, 0x80);                              // Disable the voltage clamps
	    }
	    else if (State == POWER_DOWN){
		evWrite (PPMUCR, PinDef, 0xC0); //Enable the PPMU clamps before doing the remove/disconn
		evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);    //gate off PPMU
		evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		evWrite (PPMUCR, PinDef, 0x80); //Disable the voltage clamps --mk
	    }
	    while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	}
    } // end of if (ev_conf.HasPinAttr(PinDef, evAttr_PECHS))

    // If the pin group has PECHS  attributes
    if (ev_conf.HasPinAttr(PinDef, evAttr_PECHD)){ 
	
	evTestChAttrFilter HD_Filter (evAttr_PECHD); // Set the PECHD filter
	
	int hiZ_val = evRead (PPMUCR, PinDef, hiZ_val);
	
	if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {

	    if (DisableVoltageClampFixes == false) {
		evWrite (PPMUCR, PinDef, 0xC0);                            // Enable the clamps
		if (F_SPECIFIED (Clamp_Lo))
		    evWrite (PEPPCL, PinDef, Clamp_Lo, dummy_rng);         // Set the Low Clamp
		if (F_SPECIFIED (Clamp_Hi))
		    evWrite (PEPPCH, PinDef, Clamp_Hi, dummy_rng);         // Set the High Clamp
	    }
	    else {
		if((F_SPECIFIED (Clamp_Lo))||(F_SPECIFIED (Clamp_Hi))){ 
		    evWrite (PPMUCR, PinDef, 0xC0);                        // Enable the clamps
		    if(F_SPECIFIED (Clamp_Lo))
			evWrite(PEPPCL, PinDef, Clamp_Lo, dummy_rng);      // Set the Low Clamp
		    if(F_SPECIFIED (Clamp_Hi))
			evWrite(PEPPCH, PinDef, Clamp_Hi, dummy_rng);      // Set the High Clamp
		}
	    }

	    if(Value != ev_multi_float(0.0)){ 
		if(!(hiZ_val & EVr_PPMU_MASK)){                         //PPMU in HiZ mode
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]);         // Lowest Current Range i.e. 2uA 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);     // Set PPMU to force voltage mode 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);          // Gate ON PPMU
		    ev_delay (30e-6);
		    evWrite (PPMUCR, PinDef, EVr_PPMU_IFORCE_MODE);     // Set PPMU to force current mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);      // Set PPMU to measure voltage mode
		    evWrite (PEPPMUFI, PinDef, (float)0.0);             // Force 0.0A
		    
		    if (I_Range == TR_AUTO_RANGE){
			evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);         // Highest I range i.e 32mA 
			delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
		    }
		    else if (F_SPECIFIED (I_Range)) {                          // Set the PECHV I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])    // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    else { // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    
		    if (Value != ev_multi_float(TR_NO_FLOAT)){
			if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
			    evWrite (PEPPMUFI, PinDef, Value, dummy_multi_rng);
			ev_delay(delay_value);                                   // Set the delay based on the force range
		    }
		    
		}else {                                                 //PPMU is  not in HiZ mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_IFORCE_MODE);     // Set PPMU to force current mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);      // Set PPMU to measure voltage mode 
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);          // Enable/Gate ON  PPMU driver
		    if (I_Range == TR_AUTO_RANGE){
			evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);  // Highest I range i.e 32mA 
			delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE);
		    }
		    else if (F_SPECIFIED (I_Range)) {                   // Set the PECHS I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])  // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    else { // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
			delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
		    }
		    
		    if (Value != ev_multi_float(TR_NO_FLOAT)){
			if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
			    evWrite (PEPPMUFI, PinDef, Value, dummy_multi_rng);
			ev_delay (delay_value);                                  // Set the delay based on the force range  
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
		while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		    ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	    }else{                                                          // FI = 0A  --   HiZ mode
		if (connect_type & 0x3) {
		    if (connect_type & 0x1){
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);        // Disonnect PPMU to MEAS
			ev_delay (200e-6);
			evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]);   // Set PPMU to  Lowest Current Range
			evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);     // Set PPMU to Voltage Force Mode
			evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);      // Set PPMU to Measure Voltage Mode
			evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);         // Disable/Gate OFF PPMU
			ev_delay (50e-6);
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);         // Connect PPMU to MEAS
			while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
			    ev_conf.SetPPmuHiZMode (IterPin, true); // PPMU Enabled, turn off HiZ Mode
		    }
		    if (connect_type & 0x2) {
			int meas_val = evRead (PERLY, PinDef, meas_val);
			if (((meas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (meas_val == TR_MULTI_INT)){
			    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);      // Connect PPMU to MEAS
			    ev_delay (500e-6);
			}
			else if (((meas_val & EVr_MEAS_RELAY_MASK) == 0) || (meas_val == TR_MULTI_INT)) {
			    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			    ev_delay (250e-6);
			}    
		    }    
		}
	    }
	}else {
	    if ((State == REMOVE) || (State == DISCONN)) {

		evWrite (PPMUCR, PinDef, 0xC0);                              //Enable the PPMU clamps before doing the remove/disconn

		if(hiZ_val & EVr_PPMU_MASK){
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]);        // Set the PPMU to the Lowest Current Range                   
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);          // Set the PPMU to Force Voltage Mode                
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE );          // Set the PPMU to Measure Voltage Mode
		    evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);               // Enable/Gate ON PPMU
		    ev_delay (30e-6);
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		}else{
		    evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[0]);        // Set PPMU to the  Lowest Current Range
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VFORCE_MODE);          // Set the PPMU to Force Voltage Mode   
		    evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);           // Set the PPMU to Measure Voltage Mode
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		}
		evWrite (PPMUCR, PinDef, 0x80);                              // Disable the voltage clamps
	    }
	    else if (State == POWER_DOWN){
		evWrite (PPMUCR, PinDef, 0xC0); //Enable the PPMU clamps before doing the remove/disconn
		evWrite (PPMUCR, PinDef, EVr_PPMU_DISABLE);    //gate off PPMU
		evWrite (PERLY, PinDef, EVr_PPMU_RELAY_OFF);
		evWrite (PPMUCR, PinDef, 0x80); //Disable the voltage clamps --mk
	    }
	    while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	}
    } // end of if (ev_conf.HasPinAttr(PinDef, evAttr_PECHD))

    if (F_SPECIFIED (Delay))
       ev_delay (Delay);  // Wait the users delay

    RTTS_TRACE0(TR_CURRENT_PPMU,"EVe_CurrentPmu::Execute-SET_PPMU complete");

    }
    else if (Action == CAD_SET)
    {
        Region_Timer rt( "EVe_CurrentPmu::Execute -- CAD_SET", __FILE__, __LINE__, this );
	
	RTTS_TRACE7(TR_CURRENT_PPMU,"EVe_CurrentPmu::Execute-CAD_SET(%d, %g, %g, %g, %g, %d, %g)",
		    (int)PinDef, (float)Value, I_Range, Clamp_Lo, Clamp_Hi, State, Delay);
 
	int32 dummy_rng = 0;
	ev_multi_int32 dummy_multi_rng = 0;
	tr_float_t delay_value = 0.0;
	tr_float_t value = TR_NO_FLOAT;
	ev_multi_float::GT_State value_state = Value.GetState();
	
	ev_SiteIterator SiteIter(cxt -> ActiveSites);
	ev_SiteNumber FirstSite = SiteIter.Start();
	if (value_state != ev_multi_float::GT_NO_CHANGE)       // get proper force value
	    value = Value.GetValue(FirstSite);
	
	if (DisableVoltageClampFixes == false) {
	    evWrite (PPMUCR, PinDef, 0xC0); 
	    if (F_SPECIFIED (Clamp_Lo))
		evWrite (PEPPCL, PinDef, Clamp_Lo, dummy_rng);
	    if (F_SPECIFIED (Clamp_Hi))
		evWrite (PEPPCH, PinDef, Clamp_Hi, dummy_rng);
	}
	else {
	    if((F_SPECIFIED (Clamp_Lo))||(F_SPECIFIED (Clamp_Hi))){
		evWrite (PPMUCR, PinDef, 0xC0); 
		if(F_SPECIFIED (Clamp_Lo))
		    evWrite(PEPPCL, PinDef, Clamp_Lo, dummy_rng);
		if(F_SPECIFIED (Clamp_Hi))
		    evWrite(PEPPCH, PinDef, Clamp_Hi, dummy_rng);
	    }
	}
	
	evWrite (PPMUCR, PinDef, EVr_PPMU_IFORCE_MODE);  // force current 
	evWrite (PPMUCR, PinDef, EVr_PPMU_VMEAS_MODE);   // measure voltage 
	evWrite (PPMUCR, PinDef, EVr_PPMU_ENABLE);       // enable PPMU driver

	int32 IterPin = 0;
	TPAChannelIterator ChanLoop (PinDef);
	while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
	    ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	
	// If the pin group has PECFX attributes
	if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX)){	    
	    
	    evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);   // Highest I range i.e 25mA 
		delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE);
	    }
	    else if (F_SPECIFIED (I_Range)){                   // Set the PECFX I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++)
		    if (i_range <= ev_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_FIRangeBits[RangeIndex]);
		delay_value = EVe_GetIForceDelay(ev_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
	    }
	    else { // if user has not specified current force range
		float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++)
		    if (i_range <= ev_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_FIRangeBits[RangeIndex]);
		delay_value = EVe_GetIForceDelay(ev_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
	    }
	}
	
	// If the pin group has PECHV  attributes
	if (ev_conf.HasPinAttr(PinDef, evAttr_PECHV)) { // TEMPNT - Need to update once the driver sequencing is established.
	    
	    evTestChAttrFilter HV_Filter (evAttr_PECHV); // Set the PECHV filter

	    evWrite (PERLY, PinDef, (EVr_PPMU_RELAY_ON | EVr_MEAS_RELAY_ON));  // Turn the PPMU ON, this is only for PECHV
	    
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);         // Highest I range i.e 20mA 
		delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range		
	    }
	    else if (F_SPECIFIED (I_Range)) {                          // Set the PECHV I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxFIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHV_FIRangeVals[RangeIndex])    // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHV_FIRangeBits[RangeIndex]);
		delay_value = EVe_GetIForceDelay(ev_PECHV_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
	    }
	    else { // if user has not specified current force range
		float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxFIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHV_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHV_FIRangeBits[RangeIndex]);
		delay_value = EVe_GetIForceDelay(ev_PECHV_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
	    }	    
	}
	
	// If the pin group has PECHS  attributes
	if (ev_conf.HasPinAttr(PinDef, evAttr_PECHS)){ 
	    
	    evTestChAttrFilter HS_Filter (evAttr_PECHS); // Set the PECHS filter
	    
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);         // Highest I range i.e 32mA 
		delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                          // Set the PECHV I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])    // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
		delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
	    }
	    else { // if user has not specified current force range
		float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
		delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
	    }
	}	
	
	// If the pin group has PECHD attributes
	if (ev_conf.HasPinAttr(PinDef, evAttr_PECHD)){ 
	    
	    evTestChAttrFilter HD_Filter (evAttr_PECHD); // Set the PECHS filter
	    
	    if (I_Range == TR_AUTO_RANGE){
		evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);         // Highest I range i.e 32mA 
		delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE); // Get the delay value based on the  range
	    }
	    else if (F_SPECIFIED (I_Range)) {                          // Set the PECHV I range based on the users range
		float i_range = FLOAT_ABSOLUTE (I_Range);
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])    // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
		delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
	    }
	    else { // if user has not specified current force range
		float i_range = FLOAT_ABSOLUTE (value); // get the current range based on the force value
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
			break;
		evWrite (PPMUCR, PinDef, ev_PECHS_FIRangeBits[RangeIndex]);
		delay_value = EVe_GetIForceDelay(ev_PECHS_FIRangeBits[RangeIndex]); // Get the delay value based on the newly found range
	    }
	}	
	
	if (Value != ev_multi_float(TR_NO_FLOAT)){
	    if (Value.GetState () != ev_multi_float::GT_NO_CHANGE)   // Program the force value
		evWrite (PEPPMUFI, PinDef, Value, dummy_multi_rng);
	    ev_delay (delay_value); // Set the delay based on the force range  
	}
	
	if (F_SPECIFIED (Delay))
	    ev_delay (Delay);  // Wait the users delay
       
	RTTS_TRACE0(TR_CURRENT_PPMU,"EVe_CurrentPmu::Execute-CAD_SET complete");
    }
    else if (Action == SET_PPMU_ARRAY){

	    Region_Timer rt( "EVe_CurrentPmu::Execute -- SET_PPMU_ARRAY", __FILE__, __LINE__, this );
	    int32 dummy_rng = 0;
	    ev_multi_int32 dummy_multi_rng = 0;
	    evTestCh TestPin;
	    PinStruct pin_array;
	    pin_array.NumPinData = 0;
	    pin_array.PinData = NULL;
	    pin_array.LoLimData = NULL;
	    int NumVals = 0;
	    
	    Data.Receive ((void *)&pin_array.NumPinData, sizeof (pin_array.NumPinData));
	    Data.Receive ((void *)&NumVals, sizeof (NumVals));
	    
	    pin_array.PinData   = new ev_ArrayInt[pin_array.NumPinData];
	    EV_ASSERT0(pin_array.PinData != NULL, "EVe_CurrentPmu::Execute () cannot allocate more memory!");
	    Data.Receive ((void *)pin_array.PinData, sizeof (pin_array.PinData[0]) * pin_array.NumPinData);
	    
	    if (NumVals > 0){
		pin_array.LoLimData = new ev_multi_float[NumVals]; // pin_array.LoLimData will contain the force value
		
		EV_ASSERT0(pin_array.LoLimData != NULL, "EVe_CurrentPmu::Execute () cannot allocate more memory!");
		Data.Receive ((void *)pin_array.LoLimData, sizeof (pin_array.LoLimData[0]) * NumVals);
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

		if(ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHS))
		    HasHSPins = TRUE;

		if(ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHD))
		    HasHDPins = TRUE;
	    }

	    // Enabling the PPMU in current mode, flag HiZ bits off
	    for (int ii = 0; ii < pin_array.NumPinData; ii++)
	    {
		int32 IterPin = 0;
		TPAChannelIterator ChanLoop ((EV_Pgid)pin_array.PinData[ii]);

		while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN)
		    ev_conf.SetPPmuHiZMode (IterPin, false); // PPMU Enabled, turn off HiZ Mode
	    }

	    /*int connect_type = 0;
	    switch (State){
                   case CONN:       connect_type = 0x2; break;
                   case POWER_UP:   connect_type = 0x1; break;
                   case APPLY:      connect_type = 0x3; break;
                   case POWER_DOWN: break;
                   case DISCONN:
                   case REMOVE:     break;
                }*/
		
	    if (DisableVoltageClampFixes == false)
		EV_ARRAY_WRITE (PPMUCR, pin_array, 0xC0);

	    if(F_SPECIFIED (Clamp_Lo))
		EV_ARRAY_WRITE(PEPPCL, pin_array, (int)Clamp_Lo);
	    if(F_SPECIFIED (Clamp_Hi))
		EV_ARRAY_WRITE(PEPPCH, pin_array, (int)Clamp_Hi);
	    
	    // If the pin group has PECFX attributes
	    if (HasFXPins){	    
	
		evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter
		float force_value = pin_array.LoLimData[0];
	    
		if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		    int perly_val = EV_ARRAY_READ (PERLY, pin_array);
		    
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IFORCE_MODE); 
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE); 
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_ENABLE); 
		    
		    if (I_Range == TR_AUTO_RANGE)
			EV_ARRAY_WRITE (PPMUCR, pin_array,  EVr_PPMU_25MA_RANGE);
		    else if (F_SPECIFIED (I_Range)) {                   // Set the PECVX I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			EV_ARRAY_WRITE (PPMUCR, pin_array,  ev_FIRangeBits[RangeIndex]);
		    }
		    else { // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (force_value);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			EV_ARRAY_WRITE (PPMUCR, pin_array,  ev_FIRangeBits[RangeIndex]);
		    }
		    
		    EV_ARRAY_WRITE_F (PEPPMUFI, pin_array, pin_array.LoLimData);
		    ev_delay (200e-6);   
		    
		    if ((State == CONN) || (State == APPLY)) {
			if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			    ev_delay (500e-6);
			}
		    }
		    if ((State == POWER_UP) || (State == APPLY)) {
			if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			    ev_delay (500.0e-6);
			}
		    }
		}
		
		if ((State == REMOVE) || (State == DISCONN)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, ev_IRangeBits[0]);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VFORCE_MODE);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
	    } // end of if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX))
	    
	    // If the pin group has PECHV attributes
	    if (HasHVPins) {	// TEMPNT - need to update once PPMU sequencing is established 
	
		evTestChAttrFilter HV_Filter (evAttr_PECHV); // Set the PECHV filter
		float force_value = pin_array.LoLimData[0];
	    
		if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		    int perly_val = EV_ARRAY_READ (PERLY, pin_array);
		    
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IFORCE_MODE); 
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE); 
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_ENABLE); 
		    
		    if (I_Range == TR_AUTO_RANGE){
			EV_ARRAY_WRITE (PPMUCR, pin_array,  EVr_PPMU_25MA_RANGE);
			tr_float_t delay_value = EVe_GetIForceDelay(EVr_PPMU_25MA_RANGE);
		    }
		    else if (F_SPECIFIED (I_Range)) {                   // Set the PECVX I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHV_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			EV_ARRAY_WRITE (PPMUCR, pin_array,  ev_PECHV_FIRangeBits[RangeIndex]);
		    }
		    else { // user does not specify range 
			float i_range = FLOAT_ABSOLUTE (force_value);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHV_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			EV_ARRAY_WRITE (PPMUCR, pin_array,  ev_PECHV_FIRangeBits[RangeIndex]);
		    }
		    
		    EV_ARRAY_WRITE_F (PEPPMUFI, pin_array, pin_array.LoLimData);
		    ev_delay (200e-6);   
		    
		    if ((State == CONN) || (State == APPLY)) {
			if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			    ev_delay (500e-6);
			}
		    }
		    if ((State == POWER_UP) || (State == APPLY)) {
			if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			    ev_delay (500.0e-6);
			}
		    }
		}
		
		if ((State == REMOVE) || (State == DISCONN)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHV_IRangeBits[0]);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VFORCE_MODE);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);

		}
	    } // end of if (ev_conf.HasPinAttr(PinDef, evAttr_PECHV))

	    // If the pin group has PECHS attributes
	    if (HasHSPins) {	// TEMPNT - need to update once PPMU sequencing is established 
	
		evTestChAttrFilter HS_Filter(evAttr_PECHS); // Set the PECHS filter
	    
		if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		    int perly_val = EV_ARRAY_READ (PERLY, pin_array);
		    float force_value = pin_array.LoLimData[0];
		    
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IFORCE_MODE); 
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE); 
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_ENABLE); 
		    
		    if (I_Range == TR_AUTO_RANGE)
			EV_ARRAY_WRITE (PPMUCR, pin_array,  EVr_PPMU_25MA_RANGE);
		    else if (F_SPECIFIED (I_Range)) {                   // Set the I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			EV_ARRAY_WRITE (PPMUCR, pin_array,  ev_PECHS_FIRangeBits[RangeIndex]);
		    }
		    else{ // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (force_value);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			EV_ARRAY_WRITE (PPMUCR, pin_array,  ev_PECHS_FIRangeBits[RangeIndex]);
		    }
		    
		    EV_ARRAY_WRITE_F (PEPPMUFI, pin_array, pin_array.LoLimData);
		    ev_delay (200e-6);   
		    
		    if ((State == CONN) || (State == APPLY)) {
			if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			    ev_delay (500e-6);
			}
		    }
		    if ((State == POWER_UP) || (State == APPLY)) {
			if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			    ev_delay (500.0e-6);
			}
		    }
		}
		
		if ((State == REMOVE) || (State == DISCONN)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHS_IRangeBits[0]);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VFORCE_MODE);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
	    } // end of if (HasHSPins)

	    // If the pin group has PECHD attributes
	    if (HasHDPins) {	// TEMPNT - need to update once PPMU sequencing is established 
	
		evTestChAttrFilter HD_Filter(evAttr_PECHD); // Set the PECHD filter
	    
		if ((State == POWER_UP) || (State == APPLY) || (State == CONN)) {
		    int perly_val = EV_ARRAY_READ (PERLY, pin_array);
		    float force_value = pin_array.LoLimData[0];
		    
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IFORCE_MODE); 
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE); 
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_ENABLE); 
		    
		    if (I_Range == TR_AUTO_RANGE)
			EV_ARRAY_WRITE (PPMUCR, pin_array,  EVr_PPMU_25MA_RANGE);
		    else if (F_SPECIFIED (I_Range)) {                   // Set the I range based on the users range
			float i_range = FLOAT_ABSOLUTE (I_Range);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			EV_ARRAY_WRITE (PPMUCR, pin_array,  ev_PECHS_FIRangeBits[RangeIndex]);
		    }
		    else{ // if user has not specified current force range
			float i_range = FLOAT_ABSOLUTE (force_value);
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxFIRangeIndex; RangeIndex++)
			    if (i_range <= ev_PECHS_FIRangeVals[RangeIndex])   // Find the first range that is larger than the users
				break;
			EV_ARRAY_WRITE (PPMUCR, pin_array,  ev_PECHS_FIRangeBits[RangeIndex]);
		    }
		    
		    EV_ARRAY_WRITE_F (PEPPMUFI, pin_array, pin_array.LoLimData);
		    ev_delay (200e-6);   
		    
		    if ((State == CONN) || (State == APPLY)) {
			if (((perly_val & EVr_MEAS_RELAY_MASK) == 0) || (perly_val == TR_MULTI_INT)) {
			    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			    ev_delay (500e-6);
			}
		    }
		    if ((State == POWER_UP) || (State == APPLY)) {
			if (((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (perly_val == TR_MULTI_INT)) {
			    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			    ev_delay (500.0e-6);
			}
		    }
		}
		
		if ((State == REMOVE) || (State == DISCONN)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_OFF);
		    ev_delay (200e-6);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHS_IRangeBits[0]);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VFORCE_MODE);
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_VMEAS_MODE);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
	    } // end of if (HasHDPins))

	    if (F_SPECIFIED (Delay))
		ev_delay (Delay);  // Wait the users delay

	    // delete the memory assigned by new
	    if (pin_array.PinData)
		delete [] pin_array.PinData;

	    RTTS_TRACE0(TR_CURRENT_PPMU,"EVe_CurrentPmu::Execute-SET_PPMU_ARRAY complete");
    } 
  else if (Action == GET_PPMU)
      {
	  Region_Timer rt( "EVe_CurrentPmu::Execute -- GET_PPMU", __FILE__,
			   __LINE__, this );
	  
	  RTTS_TRACE7(TR_GET_CURRENT_PPMU,"EVe_CurrentPmu::Execute-GET_PPMU(%d, 0x%08x, 0x%08x, 0x%08x, 0x%08x, 0x%08x, 0x%08x)",
		      (int)PinDef, &Value, &I_Range, &Clamp_Lo, &Clamp_Hi, &State, &Delay);
	  ev_multi_int32 dummy_rng =0;
	  int32 temp_int = 0;
	  int ppmucr = evRead (PPMUCR, PinDef, ppmucr);
          if ((ppmucr & (EVr_PPMU_VFORCE_BIT | EVr_PPMU_MASK)) == 0) {
				// The PPMU is put into FV and HighZ when 0A is passed in. This is not
				// 100% correct but by far the most typical so we will fake out this
				// driver to return the typical.
	      ppmucr |= (EVr_PPMU_VFORCE_BIT | EVr_PPMU_MASK);
          }
	  
	  if ( ppmucr & EVr_PPMU_VFORCE_BIT ) {  // non-zero means force current mode
	    if (&Value != NULL)
	      evRead (PEPPMUFI, PinDef, Value, dummy_rng);
	  
	    if (&I_Range != NULL)  {
	      int RangeIndex = ev_MaxIRangeIndex;
	      for ( RangeIndex = ev_MaxIRangeIndex; RangeIndex > 0; RangeIndex--)
		  if ((( ppmucr | 0x800) & ev_FIRangeBits[RangeIndex]) == ev_FIRangeBits[RangeIndex]) 
		  break;
	      I_Range = ev_FIRangeVals[RangeIndex];
	    }

	    if(&Clamp_Lo)
	    Clamp_Lo = evRead (PEPPCL, PinDef, Clamp_Lo, dummy_rng);
	    if(&Clamp_Hi)
	     Clamp_Hi = evRead (PEPPCH, PinDef, Clamp_Hi, dummy_rng);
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
	    
	  if (&State != NULL) {
	    int connect = 0;
	    int temp_connect = eve_get_connect(PinDef, (ev_RTLS_relays&)connect, 0.0);
	    temp_int = (connect & (MEAS_RELAY | PPMU_RELAY)) ? 2 : 0;
	    temp_int |= (ppmucr & EVr_PPMU_MASK) ? 1 : 0;

	    switch(temp_int) 
	    {
	    case 0x2 : State = CONN;      break;
	    case 0x3 : State = APPLY;     break;    // The meanings of each bit
	    case 0x1 : State = POWER_UP;  break;	
	    default  : State = REMOVE;	  break;
	    }
	  }
	  if (&Delay != NULL)
	      Delay = 0.0;
	  
	  RTTS_TRACE0(TR_GET_CURRENT_PPMU,"EVe_CurrentPmu::Execute-GET_PPMU complete");
	  
    }
  else if (Action == MEASURE_PPMU)
      {
	  Region_Timer rt( "EVe_CurrentPmu::Execute -- MEASURE_PPMU", __FILE__, __LINE__, this );
	  
	  RTTS_TRACE4(EV_MEASURE_CURRENT_PPMU,"EVe_CurrentPmu::Execute-MEASURE_PPMU(%d, %g, %d, %g)",
		      (int)PinDef, I_Range, Average, Delay);
	  
	  Measurement = 0.0;
	  int32 dummy_rng = 0, Pin = 0;
	  evTestCh TestPin;
	  tr_float_t delay_new = 0.0, user_delay = 0.0;
	  float RetVal = 0.0;
	  
 	  if(F_SPECIFIED(Delay))
	     user_delay  = Delay;
	  
	  int NumChannels = 0, NumToMeas = 0, BoardsInstalled = MAX_TESTER_PINS/PINS_PER_PE; /* Need to find number of boards installed */
	  unsigned16 BoardMask[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];
	  memset( BoardMask, 0, sizeof( unsigned16 ) * BoardsInstalled);
	  unsigned16 PinMask = 0;
	  PinInfo *PinInfoArray = (PinInfo *) malloc (sizeof (PinInfo) * (BoardsInstalled * PINS_PER_PE));
	  
	  for (int ii = 0; ii < BoardsInstalled; ii++) /* Assumes boards are installed contiguously */
	      BoardMask[ii] = 0;
	  
	  int32 IterPin = 0;
	  unsigned16 Channel = 0;
	  TPAChannelIterator ChanLoop (PinDef);
	  while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN) {
	      Channel = (unsigned16) IterPin;
	      if(Channel < EV_NUM_LOGIC_PINS){ // Don't let the SSync Clk pins thru
		  PinInfoArray[NumChannels++].SetInfo (Channel, ChanLoop.Site());
		  unsigned16 ThisPin = (Channel & 0xf);  /* 16 Pins Per PECVX */
		  unsigned16 ThisBit = (1 << ThisPin);
		  BoardMask[Channel >> 4] |= ThisBit;
		  if (!(ThisBit & PinMask)) {
		      PinMask |= ThisBit;
		      NumToMeas++;
		  }
	      }
	  }
	  	  
	  // If the pin group has PECFX attributes
	  if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX)){
	      
	      evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter
	      
	      if (F_SPECIFIED (I_Range) && (I_Range != TR_AUTO_RANGE)) {  // Set the PECFX I range based on the users value
		  float i_range = FLOAT_ABSOLUTE (I_Range);
		  
		  int RangeIndex = 0;
		  for (RangeIndex = 0; RangeIndex <= ev_MaxIRangeIndex; RangeIndex++)
		      if (i_range <= ev_IRangeVals[RangeIndex])      // Loop through IRanges until a current range is found
			  break;                                      // that is greater that the users specified range
		  
		  evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE); // Set ppmu to measure current mode
		  evWrite (PPMUCR, PinDef, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		  delay_new = EVe_GetIMeasDelay(ev_IRangeBits[RangeIndex]); // Get the default delay based on the range
	      }
	      else{  // no user specified measure range, set to highest range
		  evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		  evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);
		  delay_new = EVe_GetIMeasDelay(EVr_PPMU_25MA_RANGE);// get delay based on the highest meas range
	      }
	      
	      if (MeasMethod == MM_NC) {
		  // Perform pre measurement relay switching as specified. The measurements are made in parallel
		  // so all the relays have to be set for a measurement once in the beginning and reset at the end.
		  ev_PpmuPreConnect(PinDef, State);
		  
		  ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		  
		  if (I_Range == TR_AUTO_RANGE) {
		      evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		      evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		      
  		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)) {
			  TPADone = TRUE;
			  return;
		      }
		    }
		      
		    for (int index = 0; index < NumChannels; index++) {
			  TestPin = PinInfoArray[index].Channel;
                          if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
				continue;
			  RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_IRangeVals[RangeIndex])
				  break; // Find the current range based on the measured value
			  evWrite (PPMUCR, TestPin, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		      }
		  }
		  
		  if (tr_sp->hwp_to_hw) {
		    if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		      TPADone = TRUE;
		      return;
		    }
		  }
		  
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			  continue;
		      int siteindex = PinInfoArray[index].Site;
		      
		      if (tr_sp->hwp_to_hw) {
		        RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng); // Read the result
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      ResultAttr[TestPin] = TRUE;             // default to PASS
		  }
		  
		  ev_PpmuPostConnect(PinDef, State);  // perform post measurement relay switching as specified
		  
	      } else if (MeasMethod == SERIAL) {
		  /* The measurements are made serially, so all the relays have to be */
		  /* disconnected, then one channel at a time, connected for a measurement, */
		  /* and finally disconnected again.  */
		  
		  if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		      eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		      eve_connect (PinDef, PPMU_RELAY,500e-6);
		  }
		  
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			  continue;
		      int siteindex = PinInfoArray[index].Site;
		      
		      if (State == RSEQ_SWAP_FROM) {
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ_SWAP) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      
		      ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		      if (I_Range == TR_AUTO_RANGE) {
			  evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
			  evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
			  
			  if (tr_sp->hwp_to_hw) {
			    if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			      TPADone = TRUE;
			      return;
			    }
			  }
			  RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result; 
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_IRangeVals[RangeIndex])
				  break; // Find the current range based on the measured value
			  evWrite (PPMUCR, TestPin, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		      }
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      
		        RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		        Measurement[siteindex] += RetVal;
		      }
        	      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      MeasVal[TestPin] = RetVal;            // Initialize MeasVal with the first measurement for this pin
		      ResultAttr[TestPin] = TRUE;           // default to PASS
		      
		      
		      if (State == RSEQ_SWAP_FROM) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ_SWAP) {
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      
		  } /* Pin Loop */
	      } /* END OF SERIAL */
	      else { /* PARALLEL or GANGED */   
		  /* The measurements are made in parallel so all the relays have to be */
		  /* set for a measurement once in the beginning and reset at the end.  */
		  if (State == RSEQ_SWAP_FROM) {
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		      ev_delay(500e-6);                                // allow relays to close
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		  }
		  else if (State == RSEQ_SWAP) {
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		      ev_delay(500e-6);                                // allow relays to close
		  }
		  else if (State == RSEQ) {
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);  //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		  }
		  
		  ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		  
		  if (I_Range == TR_AUTO_RANGE) {
		      evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
		      evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
			  TPADone = TRUE;
			  return;
		        }
		      }
		      
		      for (int index = 0; index < NumChannels; index++) {
			  TestPin = PinInfoArray[index].Channel;
                          if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			      continue;
			  
			  RetVal = (tr_sp->hwp_to_hw) ?  evRead(PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_IRangeVals[RangeIndex])
				  break; // Find the current range based on the measured value
			  
			  evWrite (PPMUCR, TestPin, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		      }
		  }
		  
		  if (tr_sp->hwp_to_hw) {
		    if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		      TPADone = TRUE;
		      return;
		    }
		  }
	       
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
		      if (tr_sp->hwp_to_hw) {
		        RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		        Measurement[siteindex] += RetVal;
		      }
  		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      MeasVal[TestPin] = RetVal;                                       
		      ResultAttr[TestPin] = TRUE;        
		  }
		  
		  if (State == RSEQ_SWAP_FROM) {
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		      ev_delay (250e-6);
		  }
		  else if (State == RSEQ_SWAP) {
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      ev_delay (250e-6);
		  }
		  else if (State == RSEQ) {
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      ev_delay (250e-6);
		  }
		  
	      } /* END OF PARALLEL */
	      
	      if (MeasMethod == GANGED) {
		  GangedMeas = TRUE;
	      } /* END OF GANGED */
	  }// end of if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX))
	  
	  // If the pin group has PECHV attributes
	  if (ev_conf.HasPinAttr(PinDef, evAttr_PECHV)) { 
	      
	      evTestChAttrFilter HV_Filter (evAttr_PECHV);                         // Set the PECHV filter

	      if (F_SPECIFIED (I_Range) && (I_Range != TR_AUTO_RANGE)) {           // Set the PECHV I range based on the users value
		  float i_range = FLOAT_ABSOLUTE (I_Range);
		  
		  int RangeIndex = 0;
		  for (RangeIndex = 0; RangeIndex <= ev_PECHV_MaxIRangeIndex; RangeIndex++)
		      if (i_range <= ev_PECHV_IRangeVals[RangeIndex])              // Loop through IRanges until a current range is found
			  break;                                                   // that is greater that the users specified range
		  
		  evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);                   // Set ppmu to measure current mode
		  evWrite (PPMUCR, PinDef, ev_PECHV_IRangeBits[RangeIndex]);       // Set ppmu current range to newly found range
		  delay_new = EVe_GetIMeasDelay(ev_PECHV_IRangeBits[RangeIndex]);  // Get the default delay based on the range
	      }
	      else{                                                                // no user specified measure range, set to highest range
		  evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		  evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);
		  delay_new = EVe_GetIMeasDelay(EVr_PPMU_25MA_RANGE);              // get delay based on the highest meas range
	      }
	      
	      if (MeasMethod == MM_NC) {
		  // Perform pre measurement relay switching as specified. The measurements are made in parallel
		  // so all the relays have to be set for a measurement once in the beginning and reset at the end.

		  ev_PpmuPreConnect(PinDef, State);
		  
		  ev_delay(delay_new + user_delay);                                 // Add the user defined delay to the default delay 
		                                                                    // before making any measurements
		  
		  if (I_Range == TR_AUTO_RANGE) {
		      evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		      evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);                  // 2mA selected for compatibility
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      }
		      for (int index = 0; index < NumChannels; index++) {
			  TestPin = PinInfoArray[index].Channel;
                          if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			    continue;
			  RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_PECHV_IRangeVals[RangeIndex])
				  break;                                               // Find the current range based on the measured value
			  evWrite (PPMUCR, TestPin, ev_PECHV_IRangeBits[RangeIndex]);  // Set ppmu current range to newly found range
		      }
		  }
		  
		  if (tr_sp->hwp_to_hw) {
		    if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		      TPADone = TRUE;
		      return;
		    }
		  }
		  
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
                      if (tr_sp->hwp_to_hw) {
		        RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);     // Read the result
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      ResultAttr[TestPin] = TRUE;                                   // default to PASS
		  }
		  
		  ev_PpmuPostConnect(PinDef, State);                                // perform post measurement relay switching as specified
		  
	      } else if (MeasMethod == SERIAL) {
		  /* The measurements are made serially, so all the relays have to be */
		  /* disconnected, then one channel at a time, connected for a measurement, */
		  /* and finally disconnected again.  */

		  if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		      eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		      eve_connect (PinDef, PPMU_RELAY,500e-6);
		  }
		  
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
		      
		      if (State == RSEQ_SWAP_FROM) {
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ_SWAP) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      
		      ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		      
		      if (I_Range == TR_AUTO_RANGE) {
			  evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
			  evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
			  
			  if (tr_sp->hwp_to_hw) {
			    if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			      TPADone = TRUE;
			      return;
			    }
			  }
			  
			  RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_PECHV_IRangeVals[RangeIndex])
				  break;                                              // Find the current range based on the measured value
			  evWrite (PPMUCR, TestPin, ev_PECHV_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		      }
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      
		        RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      MeasVal[TestPin] = RetVal;            // Initialize MeasVal with the first measurement for this pin
		      ResultAttr[TestPin] = TRUE;           // default to PASS
		      
		      
		      if (State == RSEQ_SWAP_FROM) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ_SWAP) {
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      
		  } /* Pin Loop */
	      } /* END OF SERIAL */
	      else { /* PARALLEL or GANGED */   
		  /* The measurements are made in parallel so all the relays have to be */
		  /* set for a measurement once in the beginning and reset at the end.  */

		  if (State == RSEQ_SWAP_FROM) {
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		      ev_delay(500e-6);                                // allow relays to close
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		  }
		  else if (State == RSEQ_SWAP) {
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		      ev_delay(500e-6);                                // allow relays to close
		  }
		  else if (State == RSEQ) {
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);  //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		  }
		  
		  ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		  
		  if (I_Range == TR_AUTO_RANGE) {
		      evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
		      evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      }
		      
		      for (int index = 0; index < NumChannels; index++) {
			  TestPin = PinInfoArray[index].Channel;
                          if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			    continue;
			  
			  RetVal = (tr_sp->hwp_to_hw) ? evRead(PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_PECHV_IRangeVals[RangeIndex])
				  break; // Find the current range based on the measured value
			  
			  evWrite (PPMUCR, TestPin, ev_PECHV_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		      }
		  }
		  
		  if (tr_sp->hwp_to_hw) {
		    if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		      TPADone = TRUE;
		      return;
		    }
		  }
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
		      if (tr_sp->hwp_to_hw) {
		        RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      MeasVal[TestPin] = RetVal;                                       
		      ResultAttr[TestPin] = TRUE;        
		  }
		  
		  if (State == RSEQ_SWAP_FROM) {
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		      ev_delay (250e-6);
		  }
		  else if (State == RSEQ_SWAP) {
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      ev_delay (250e-6);
		  }
		  else if (State == RSEQ) {
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      ev_delay (250e-6);
		  }
		  
	      } /* END OF PARALLEL */
	      
	      if (MeasMethod == GANGED) {
		  GangedMeas = TRUE;
	      } /* END OF GANGED */

	  } // if (ev_conf.HasPinAttr(PinDef, evAttr_PECHV))

	  // If the pin group has PECHS attributes
	  if (ev_conf.HasPinAttr(PinDef, evAttr_PECHS)) {
	      
	      evTestChAttrFilter HS_Filter (evAttr_PECHS);                         // Set the PECHS filter

	      if (F_SPECIFIED (I_Range) && (I_Range != TR_AUTO_RANGE)) {           // Set the PECHS I range based on the users value
		  float i_range = FLOAT_ABSOLUTE (I_Range);
		  
		  int RangeIndex = 0;
		  for (RangeIndex = 0; RangeIndex <= ev_PECHS_MaxIRangeIndex; RangeIndex++)
		      if (i_range <= ev_PECHS_IRangeVals[RangeIndex])              // Loop through IRanges until a current range is found
			  break;                                                   // that is greater that the users specified range
		  
		  evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);                   // Set ppmu to measure current mode
		  evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[RangeIndex]);       // Set ppmu current range to newly found range
		  delay_new = EVe_GetIMeasDelay(ev_PECHS_IRangeBits[RangeIndex]);  // Get the default delay based on the range
	      }
	      else{                                                                // no user specified measure range, set to highest range
		  evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		  evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);
		  delay_new = EVe_GetIMeasDelay(EVr_PPMU_25MA_RANGE);              // get delay based on the highest meas range
	      }
	      
	      if (MeasMethod == MM_NC) {
		  // Perform pre measurement relay switching as specified. The measurements are made in parallel
		  // so all the relays have to be set for a measurement once in the beginning and reset at the end.
		  ev_PpmuPreConnect(PinDef, State);
		  
		  ev_delay(delay_new + user_delay);                                 // Add the user defined delay to the default delay 
		                                                                    // before making any measurements
		  
		  if (I_Range == TR_AUTO_RANGE) {
		      evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		      evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);                  // 2mA selected for compatibility
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      }
		      for (int index = 0; index < NumChannels; index++) {
			  TestPin = PinInfoArray[index].Channel;
                          if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			    continue;
			  RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				  break;                                               // Find the current range based on the measured value
			  evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]);  // Set ppmu current range to newly found range
		      }
		  }
		  
		  if (tr_sp->hwp_to_hw) {
		    if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		      TPADone = TRUE;
		      return;
		    }
		  }
		  
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
		      
		      if (tr_sp->hwp_to_hw) {
		        RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);     // Read the result
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      ResultAttr[TestPin] = TRUE;                                   // default to PASS
		  }
		  
		  ev_PpmuPostConnect(PinDef, State);                                // perform post measurement relay switching as specified
		  
	      } else if (MeasMethod == SERIAL) {
		  /* The measurements are made serially, so all the relays have to be */
		  /* disconnected, then one channel at a time, connected for a measurement, */
		  /* and finally disconnected again.  */
		  
		  if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		      eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		      eve_connect (PinDef, PPMU_RELAY,500e-6);
		  }
		  
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
		      
		      if (State == RSEQ_SWAP_FROM) {
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ_SWAP) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      
		      ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		      

		      if (I_Range == TR_AUTO_RANGE) {
			  evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
			  evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
			  
		  	  if (tr_sp->hwp_to_hw) {
			    if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			      TPADone = TRUE;
			      return;
			    }
			  }
			  
			  RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				  break;                                              // Find the current range based on the measured value
			  evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		      }
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      
		        RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      MeasVal[TestPin] = RetVal;            // Initialize MeasVal with the first measurement for this pin
		      ResultAttr[TestPin] = TRUE;           // default to PASS
		      
		      
		      if (State == RSEQ_SWAP_FROM) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ_SWAP) {
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      
		  } /* Pin Loop */
	      } /* END OF SERIAL */
	      else { /* PARALLEL or GANGED */   
		  /* The measurements are made in parallel so all the relays have to be */
		  /* set for a measurement once in the beginning and reset at the end.  */
		  if (State == RSEQ_SWAP_FROM) {
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		      ev_delay(500e-6);                                // allow relays to close
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		  }
		  else if (State == RSEQ_SWAP) {
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		      ev_delay(500e-6);                                // allow relays to close
		  }
		  else if (State == RSEQ) {
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);  //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		  }
		  
		  ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		  
		  if (I_Range == TR_AUTO_RANGE) {
		      evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
		      evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      }
		      
		      for (int index = 0; index < NumChannels; index++) {
			  TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			   continue;
			  
			  RetVal = (tr_sp->hwp_to_hw) ? evRead(PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				  break; // Find the current range based on the measured value
			  
			  evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		      }
		  }
		  
		  if (tr_sp->hwp_to_hw) {
		    if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		      TPADone = TRUE;
		      return;
		    }
		  }
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
		      
		      if (tr_sp->hwp_to_hw) {
		        RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      MeasVal[TestPin] = RetVal;                                       
		      ResultAttr[TestPin] = TRUE;        
		  }
		  
		  if (State == RSEQ_SWAP_FROM) {
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		      ev_delay (250e-6);
		  }
		  else if (State == RSEQ_SWAP) {
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      ev_delay (250e-6);
		  }
		  else if (State == RSEQ) {
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      ev_delay (250e-6);
		  }
		  
	      } /* END OF PARALLEL */
	      
	      if (MeasMethod == GANGED) {
		  GangedMeas = TRUE;
	      } /* END OF GANGED */

	  } // if (ev_conf.HasPinAttr(PinDef, evAttr_PECHS))

	  // If the pin group has PECHD attributes
	  if (ev_conf.HasPinAttr(PinDef, evAttr_PECHD)) { 
	      
	      evTestChAttrFilter HD_Filter (evAttr_PECHD);                         // Set the PECHD filter

	      if (F_SPECIFIED (I_Range) && (I_Range != TR_AUTO_RANGE)) {           // Set the PECHD I range based on the users value
		  float i_range = FLOAT_ABSOLUTE (I_Range);
		  
		  int RangeIndex = 0;
		  for (RangeIndex = 0; RangeIndex <= ev_PECHS_MaxIRangeIndex; RangeIndex++)
		      if (i_range <= ev_PECHS_IRangeVals[RangeIndex])              // Loop through IRanges until a current range is found
			  break;                                                   // that is greater that the users specified range
		  
		  evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);                   // Set ppmu to measure current mode
		  evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[RangeIndex]);       // Set ppmu current range to newly found range
		  delay_new = EVe_GetIMeasDelay(ev_PECHS_IRangeBits[RangeIndex]);  // Get the default delay based on the range
	      }
	      else{                                                                // no user specified measure range, set to highest range
		  evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		  evWrite (PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);
		  delay_new = EVe_GetIMeasDelay(EVr_PPMU_25MA_RANGE);              // get delay based on the highest meas range
	      }
	      
	      if (MeasMethod == MM_NC) {
		  // Perform pre measurement relay switching as specified. The measurements are made in parallel
		  // so all the relays have to be set for a measurement once in the beginning and reset at the end.
		  ev_PpmuPreConnect(PinDef, State);
		  
		  ev_delay(delay_new + user_delay);                                 // Add the user defined delay to the default delay 
		                                                                    // before making any measurements
		  
		  if (I_Range == TR_AUTO_RANGE) {
		      evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		      evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);                  // 2mA selected for compatibility
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      }
		      for (int index = 0; index < NumChannels; index++) {
			  TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			   continue;
			  RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				  break;                                               // Find the current range based on the measured value
			  evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]);  // Set ppmu current range to newly found range
		      }
		  }
		  
		  if (tr_sp->hwp_to_hw) {
		    if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		      TPADone = TRUE;
		      return;
		    }
		  }
		  
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
		      
		      if (tr_sp->hwp_to_hw) {
		        RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);     // Read the result
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      ResultAttr[TestPin] = TRUE;                                   // default to PASS
		  }
		  
		  ev_PpmuPostConnect(PinDef, State);                                // perform post measurement relay switching as specified
		  
	      } else if (MeasMethod == SERIAL) {
		  /* The measurements are made serially, so all the relays have to be */
		  /* disconnected, then one channel at a time, connected for a measurement, */
		  /* and finally disconnected again.  */
		  
		  if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		      eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		      eve_connect (PinDef, PPMU_RELAY,500e-6);
		  }
		  
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
		      
		      if (State == RSEQ_SWAP_FROM) {
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ_SWAP) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      
		      ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		      
		      if (I_Range == TR_AUTO_RANGE) {
			  evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
			  evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
			  
			  if (tr_sp->hwp_to_hw) {
			    if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			      TPADone = TRUE;
			      return;
			    }
			  }
			  
			  RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				  break;                                              // Find the current range based on the measured value
			  evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		      }
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      
		        RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      MeasVal[TestPin] = RetVal;            // Initialize MeasVal with the first measurement for this pin
		      ResultAttr[TestPin] = TRUE;           // default to PASS
		      
		      
		      if (State == RSEQ_SWAP_FROM) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ_SWAP) {
			  evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      else if (State == RSEQ) {
			  evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			  ev_delay (250e-6);
		      }
		      
		  } /* Pin Loop */
	      } /* END OF SERIAL */
	      else { /* PARALLEL or GANGED */   
		  /* The measurements are made in parallel so all the relays have to be */
		  /* set for a measurement once in the beginning and reset at the end.  */
		  if (State == RSEQ_SWAP_FROM) {
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		      ev_delay(500e-6);                                // allow relays to close
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		  }
		  else if (State == RSEQ_SWAP) {
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		      ev_delay(500e-6);                                // allow relays to close
		  }
		  else if (State == RSEQ) {
		      int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		      if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			  evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			  ev_delay (250e-6);
		      }
		      if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			  evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);  //Connect PPMU to MEAS
			  ev_delay (500e-6);
		      }
		  }
		  
		  ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		  
		  if (I_Range == TR_AUTO_RANGE) {
		      evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
		      evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		      
		      if (tr_sp->hwp_to_hw) {
		        if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)) {
			  TPADone = TRUE;
			  return;
		        }
		      }
		      
		      for (int index = 0; index < NumChannels; index++) {
			  TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			   continue;
			  
			  RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			  int RangeIndex = 0;
			  for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			      if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				  break; // Find the current range based on the measured value
			  
			  evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		      }
		  }
		  
		  if (tr_sp->hwp_to_hw) {
		    if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		      TPADone = TRUE;
		      return;
		    }
		  }
		  for (int index = 0; index < NumChannels; index++) {
		      TestPin = PinInfoArray[index].Channel;
                      if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			   continue;
		      int siteindex = PinInfoArray[index].Site;
		      
		      if (tr_sp->hwp_to_hw) {
		        RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		        Measurement[siteindex] += RetVal;
		      }
		      else {
		        RetVal = EVe_simulated_user_result;
		        Measurement[siteindex] = RetVal;
		      }
		      MeasVal[TestPin] = RetVal;                                       
		      ResultAttr[TestPin] = TRUE;        
		  }
		  
		  if (State == RSEQ_SWAP_FROM) {
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		      ev_delay (250e-6);
		  }
		  else if (State == RSEQ_SWAP) {
		      evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      ev_delay (250e-6);
		  }
		  else if (State == RSEQ) {
		      evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		      ev_delay (250e-6);
		  }
		  
	      } /* END OF PARALLEL */
	      
	      if (MeasMethod == GANGED) {
		  GangedMeas = TRUE;
	      } /* END OF GANGED */

	  } // if (ev_conf.HasPinAttr(PinDef, evAttr_PECHD))

	  if (PinInfoArray != NULL)
	      free (PinInfoArray);
	  
	  RTTS_TRACE0(EV_MEASURE_CURRENT_PPMU,"EVe_CurrentPmu::Execute-MEASURE_PPMU complete");
      }
    else if (Action == TEST_PPMU)
    {
        Region_Timer rt( "EVe_CurrentPmu::Execute -- TEST_PPMU", __FILE__, __LINE__, this );
	
	RTTS_TRACE7(EV_TEST_CURRENT_PPMU,"EVe_CurrentPmu::Execute-TEST_PPMU(%d, %f, %f, %f, %d, %f, %d)",
		    (int)PinDef, (float)Lo_Lim, (float)Hi_Lim, I_Range, Average, Delay, State);
	
	Measurement = 0.0;
	int32 dummy_rng = 0;
	evTestCh TestPin;
	tr_float_t delay_new = 0.0, user_delay = 0.0;
	float RetVal = 0.0;
	
	if(F_SPECIFIED(Delay))
	    user_delay = Delay;
	
        int NumChannels = 0, NumToMeas = 0, BoardsInstalled = MAX_TESTER_PINS/PINS_PER_PE; /* Need to find number of boards installed */
        unsigned16 BoardMask[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];
        unsigned16 PinMask = 0;
        PinInfo *PinInfoArray = (PinInfo *) malloc (sizeof (PinInfo) * (BoardsInstalled * PINS_PER_PE));

        for (int ii = 0; ii < BoardsInstalled; ii++) /* Assumes boards are installed contiguously */
            BoardMask[ii] = 0;

        int32 IterPin = 0;
        unsigned16 Channel = 0;
        TPAChannelIterator ChanLoop (PinDef);
        while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN) {
            Channel = (unsigned16) IterPin;
	    if (Channel < EV_NUM_LOGIC_PINS){// Don't let the SSync Clk pins thru
		PinInfoArray[NumChannels++].SetInfo (Channel, ChanLoop.Site());
		unsigned16 ThisPin = (Channel & 0xf);  /* 16 Pins Per PECVX */
		unsigned16 ThisBit = (1 << ThisPin);
		BoardMask[Channel >> 4] |= ThisBit;
		if (!(ThisBit & PinMask)) {
		    PinMask |= ThisBit;
		    NumToMeas++;
		}
	    }
        }

	// If the pin group has PECFX attributes
	if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX)){
	    
	    evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter
	    
	    if(F_SPECIFIED(I_Range) && (I_Range != TR_AUTO_RANGE)) { // Set the PECFX I range based on the users value
		float i_range = FLOAT_ABSOLUTE(I_Range);
		
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex <= ev_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_IRangeVals[RangeIndex])      // Loop through IRanges until a current range is found
			break;                                         // that is greater that the users specified range
		
		evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE); // Set ppmu current to current measure mode
		evWrite (PPMUCR, PinDef, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		delay_new = EVe_GetIMeasDelay(ev_IRangeBits[RangeIndex]); // Get the default delay based on the range
	    }
	    else{  // no user specified measure range, set to highest range
		evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		evWrite(PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);
		delay_new = EVe_GetIMeasDelay(EVr_PPMU_25MA_RANGE);// get delay based on the highest meas range
	    }
	    
	    if (MeasMethod == SERIAL) {
		/* The measurements are made serially, so all the relays have to be */
		/* disconnected, then one channel at a time, connected for a measurement, */
		/* and finally disconnected again.  */
		
		if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		    eve_connect (PinDef, PPMU_RELAY,500e-6);
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    
		    ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		    
		    if (I_Range == TR_AUTO_RANGE) {
			evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
			evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
			
			if (tr_sp->hwp_to_hw) {
			  if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			    TPADone = TRUE;
			    return;
			  }
			}
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			TPADone = TRUE;
			return;
		      }
		    
		    RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		    Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;            // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;           // default to PASS		
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		} /* Pin Loop */
	    } /* END OF SERIAL */
	    else { /* PARALLEL or GANGED */   
		/* The measurements are made in parallel so all the relays have to be */
		/* set for a measurement once in the beginning and reset at the end.  */
		if (State == RSEQ_SWAP_FROM) {
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		    ev_delay(500e-6);                                // allow relays to close
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ_SWAP) {
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		    ev_delay(250e-6);                                // allow relays to close
		}
		else if (State == RSEQ) {
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);  //Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		}
		
		ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		
		if (I_Range == TR_AUTO_RANGE) {
		    evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
		    evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
			TPADone = TRUE;
			return;
		      }
		    }
		    for (int index = 0; index < NumChannels; index++) {
			TestPin = PinInfoArray[index].Channel;
                        if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			  continue;
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		}
		
		if (tr_sp->hwp_to_hw) {
		  if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		    TPADone = TRUE;
		    return;
		  }
		}
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (tr_sp->hwp_to_hw) {
		      RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;                                       
		    ResultAttr[TestPin] = TRUE;        
		}
		
		if (State == RSEQ_SWAP_FROM) {
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ_SWAP) {
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ) {
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		
	    } /* END OF PARALLEL */
	    
	    if (MeasMethod == GANGED) {
		GangedMeas = TRUE;
		ev_PackedSiteIterator iter (cxt -> ActiveSites);
		for (ev_SiteNumber siteindex = iter.Start (); !iter.Done (); siteindex = iter.Next ()) {
		    tr_float_t low_limit = Lo_Lim.GetValue(siteindex);
		    tr_float_t high_limit = Hi_Lim.GetValue(siteindex);
		    if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			if (Measurement[siteindex] < low_limit) {
			    Result[siteindex] = FALSE;
			}
		    if (F_SPECIFIED(high_limit))                // Check the measured value against the user defined limits
			if (Measurement[siteindex] > high_limit) {
			    Result[siteindex] = FALSE;
			}
		}
	    } /* END OF GANGED */
	    else {
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    tr_float_t low_limit = Lo_Lim.GetValue(siteindex);
		    tr_float_t high_limit = Hi_Lim.GetValue(siteindex);
		    if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			if (MeasVal[TestPin] < low_limit) {
			    ResultAttr[TestPin] = FALSE;
			    Result[siteindex] = FALSE;
			}
		    if (F_SPECIFIED(high_limit)) 
			if (MeasVal[TestPin] > high_limit) {
			    ResultAttr[TestPin] = FALSE;
			    Result[siteindex] = FALSE;
			}
		}
	    } /* PARALLEL or STATIC */
	} // end of if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX))
	
        // If the pin group has PECHV attributes
	if (ev_conf.HasPinAttr(PinDef, evAttr_PECHV)) { 
	    
	    evTestChAttrFilter HV_Filter (evAttr_PECHV);                         // Set the PECHV filter

	    if(F_SPECIFIED(I_Range) && (I_Range != TR_AUTO_RANGE)) {             // Set the PECHV I range based on the users value
		float i_range = FLOAT_ABSOLUTE(I_Range);
		
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex <= ev_PECHV_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHV_IRangeVals[RangeIndex])              // Loop through IRanges until a current range is found
			break;                                                   // that is greater that the users specified range
		
		evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);                   // Set ppmu current to current measure mode
		evWrite (PPMUCR, PinDef, ev_PECHV_IRangeBits[RangeIndex]);       // Set ppmu current range to newly found range
		delay_new = EVe_GetIMeasDelay(ev_PECHV_IRangeBits[RangeIndex]);  // Get the default delay based on the range
	    }
	    else{  // no user specified measure range, set to highest range
		evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		evWrite(PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);
		delay_new = EVe_GetIMeasDelay(EVr_PPMU_25MA_RANGE);              // get delay based on the highest meas range
	    }
	    
	    if (MeasMethod == SERIAL) {
		/* The measurements are made serially, so all the relays have to be */
		/* disconnected, then one channel at a time, connected for a measurement, */
		/* and finally disconnected again.  */
		
		if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		    eve_connect (PinDef, PPMU_RELAY,500e-6);
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    int siteindex = PinInfoArray[index].Site;
		    TestPin = PinInfoArray[index].Channel;
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    
		    ev_delay(delay_new + user_delay);                            // Add the user defined delay to the default delay before making any measurements
		    
		    if (I_Range == TR_AUTO_RANGE) {
			evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);           // 2mA selected for compatibility
			evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);            // 2mA selected for compatibility
			if (tr_sp->hwp_to_hw) {
			  if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			    TPADone = TRUE;
			    return;
			  }
			}
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHV_IRangeVals[RangeIndex])
				break;                                              // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHV_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			TPADone = TRUE;
			return;
		      }
		    
		      RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;                                      // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;                                     // default to PASS		
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		} /* Pin Loop */
	    } /* END OF SERIAL */
	    else { /* PARALLEL or GANGED */   
		/* The measurements are made in parallel so all the relays have to be */
		/* set for a measurement once in the beginning and reset at the end.  */

		if (State == RSEQ_SWAP_FROM) {
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		    ev_delay(500e-6);                                               // allow relays to close
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);                 //Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ_SWAP) {
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);                 //Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		    ev_delay(250e-6);                                               // allow relays to close
		}
		else if (State == RSEQ) {
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);                 // Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		}
		
		ev_delay(delay_new + user_delay);                                   // Add the user defined delay to the default delay before making any measurements
		
		if (I_Range == TR_AUTO_RANGE) {
		    evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);                   // 2mA selected for compatibility
		    evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);                    // 2mA selected for compatibility

		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
			TPADone = TRUE;
			return;
		      }
		    }
		    for (int index = 0; index < NumChannels; index++) {
			TestPin = PinInfoArray[index].Channel;
                        if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			  continue;
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHV_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHV_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		}
		
		if (tr_sp->hwp_to_hw) {
		  if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		    TPADone = TRUE;
		    return;
		  }
		}
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (tr_sp->hwp_to_hw) {
		      RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;                                       
		    ResultAttr[TestPin] = TRUE;        
		}
		
		if (State == RSEQ_SWAP_FROM) {
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ_SWAP) {
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ) {
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}		
	    } /* END OF PARALLEL */
	    
	    if (MeasMethod == GANGED) {
		GangedMeas = TRUE;
		ev_PackedSiteIterator iter (cxt -> ActiveSites);
		for (ev_SiteNumber siteindex = iter.Start (); !iter.Done (); siteindex = iter.Next ()) {
		    tr_float_t low_limit = Lo_Lim.GetValue(siteindex);
		    tr_float_t high_limit = Hi_Lim.GetValue(siteindex);
		    if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			if (Measurement[siteindex] < low_limit) {
			    Result[siteindex] = FALSE;
			}
		    if (F_SPECIFIED(high_limit))                // Check the measured value against the user defined limits
			if (Measurement[siteindex] > high_limit) {
			    Result[siteindex] = FALSE;
			}
		}
	    } /* END OF GANGED */
	    else {
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    tr_float_t low_limit = Lo_Lim.GetValue(siteindex);
		    tr_float_t high_limit = Hi_Lim.GetValue(siteindex);
		    if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			if (MeasVal[TestPin] < low_limit) {
			    ResultAttr[TestPin] = FALSE;
			    Result[siteindex] = FALSE;
			}
		    if (F_SPECIFIED(high_limit)) 
			if (MeasVal[TestPin] > high_limit) {
			    ResultAttr[TestPin] = FALSE;
			    Result[siteindex] = FALSE;
			}
		}
	    } /* PARALLEL or STATIC */	    
	} // end of (ev_conf.HasPinAttr(PinDef, evAttr_PECHV))
	
        // If the pin group has PECHS attributes
	if (ev_conf.HasPinAttr(PinDef, evAttr_PECHS)) { 
	    
	    evTestChAttrFilter HS_Filter (evAttr_PECHS);                         // Set the PECHS filter

	    if(F_SPECIFIED(I_Range) && (I_Range != TR_AUTO_RANGE)) {             // Set the PECHS I range based on the users value
		float i_range = FLOAT_ABSOLUTE(I_Range);
		
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex <= ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])              // Loop through IRanges until a current range is found
			break;                                                   // that is greater that the users specified range
		
		evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);                   // Set ppmu current to current measure mode
		evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[RangeIndex]);       // Set ppmu current range to newly found range
		delay_new = EVe_GetIMeasDelay(ev_PECHS_IRangeBits[RangeIndex]);  // Get the default delay based on the range
	    }
	    else{  // no user specified measure range, set to highest range
		evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		evWrite(PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);
		delay_new = EVe_GetIMeasDelay(EVr_PPMU_25MA_RANGE);              // get delay based on the highest meas range
	    }
	    
	    if (MeasMethod == SERIAL) {
		/* The measurements are made serially, so all the relays have to be */
		/* disconnected, then one channel at a time, connected for a measurement, */
		/* and finally disconnected again.  */
		
		if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		    eve_connect (PinDef, PPMU_RELAY,500e-6);
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    
		    ev_delay(delay_new + user_delay);                            // Add the user defined delay to the default delay before making any measurements
		    
		    if (I_Range == TR_AUTO_RANGE) {
			evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);           // 2mA selected for compatibility
			evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);            // 2mA selected for compatibility
			
			if (tr_sp->hwp_to_hw) {
			  if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			    TPADone = TRUE;
			    return;
			  }
			}
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				break;                                              // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			TPADone = TRUE;
			return;
		      }
		    
		      RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;                                      // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;                                     // default to PASS		
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		} /* Pin Loop */
	    } /* END OF SERIAL */
	    else { /* PARALLEL or GANGED */   
		/* The measurements are made in parallel so all the relays have to be */
		/* set for a measurement once in the beginning and reset at the end.  */
		if (State == RSEQ_SWAP_FROM) {
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		    ev_delay(500e-6);                                               // allow relays to close
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);                 //Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ_SWAP) {
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);                 //Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		    ev_delay(250e-6);                                               // allow relays to close
		}
		else if (State == RSEQ) {
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);                 // Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		}
		
		ev_delay(delay_new + user_delay);                                   // Add the user defined delay to the default delay before making any measurements
		
		if (I_Range == TR_AUTO_RANGE) {
		    evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);                   // 2mA selected for compatibility
		    evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);                    // 2mA selected for compatibility
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
			TPADone = TRUE;
			return;
		      }
		    }
		    for (int index = 0; index < NumChannels; index++) {
			TestPin = PinInfoArray[index].Channel;
                        if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			  continue;
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		}
		
		if (tr_sp->hwp_to_hw) {
		  if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		    TPADone = TRUE;
		    return;
		  }
		}
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (tr_sp->hwp_to_hw) {
		      RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;                                       
		    ResultAttr[TestPin] = TRUE;        
		}
		
		if (State == RSEQ_SWAP_FROM) {
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ_SWAP) {
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ) {
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}		
	    } /* END OF PARALLEL */
	    
	    if (MeasMethod == GANGED) {
		GangedMeas = TRUE;
		ev_PackedSiteIterator iter (cxt -> ActiveSites);
		for (ev_SiteNumber siteindex = iter.Start (); !iter.Done (); siteindex = iter.Next ()) {
		    tr_float_t low_limit = Lo_Lim.GetValue(siteindex);
		    tr_float_t high_limit = Hi_Lim.GetValue(siteindex);
		    if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			if (Measurement[siteindex] < low_limit) {
			    Result[siteindex] = FALSE;
			}
		    if (F_SPECIFIED(high_limit))                // Check the measured value against the user defined limits
			if (Measurement[siteindex] > high_limit) {
			    Result[siteindex] = FALSE;
			}
		}
	    } /* END OF GANGED */
	    else {
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    tr_float_t low_limit = Lo_Lim.GetValue(siteindex);
		    tr_float_t high_limit = Hi_Lim.GetValue(siteindex);
		    if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			if (MeasVal[TestPin] < low_limit) {
			    ResultAttr[TestPin] = FALSE;
			    Result[siteindex] = FALSE;
			}
		    if (F_SPECIFIED(high_limit)) 
			if (MeasVal[TestPin] > high_limit) {
			    ResultAttr[TestPin] = FALSE;
			    Result[siteindex] = FALSE;
			}
		}
	    } /* PARALLEL or STATIC */	    
	} // end of (ev_conf.HasPinAttr(PinDef, evAttr_PECHS))
	
        // If the pin group has PECHD attributes
	if (ev_conf.HasPinAttr(PinDef, evAttr_PECHD)) { 
	    
	    evTestChAttrFilter HD_Filter (evAttr_PECHD);                         // Set the PECHD filter

	    if(F_SPECIFIED(I_Range) && (I_Range != TR_AUTO_RANGE)) {             // Set the PECHD I range based on the users value
		float i_range = FLOAT_ABSOLUTE(I_Range);
		
		int RangeIndex = 0;
		for ( RangeIndex = 0; RangeIndex <= ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])              // Loop through IRanges until a current range is found
			break;                                                   // that is greater that the users specified range
		
		evWrite (PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);                   // Set ppmu current to current measure mode
		evWrite (PPMUCR, PinDef, ev_PECHS_IRangeBits[RangeIndex]);       // Set ppmu current range to newly found range
		delay_new = EVe_GetIMeasDelay(ev_PECHS_IRangeBits[RangeIndex]);  // Get the default delay based on the range
	    }
	    else{  // no user specified measure range, set to highest range
		evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);
		evWrite(PPMUCR, PinDef, EVr_PPMU_25MA_RANGE);
		delay_new = EVe_GetIMeasDelay(EVr_PPMU_25MA_RANGE);              // get delay based on the highest meas range
	    }
	    
	    if (MeasMethod == SERIAL) {
		/* The measurements are made serially, so all the relays have to be */
		/* disconnected, then one channel at a time, connected for a measurement, */
		/* and finally disconnected again.  */
		
		if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		    eve_disconnect (PinDef, MEAS_RELAY, 50e-6);
		    eve_connect (PinDef, PPMU_RELAY,500e-6);
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    
		    ev_delay(delay_new + user_delay);                            // Add the user defined delay to the default delay before making any measurements
		    
		    if (I_Range == TR_AUTO_RANGE) {
			evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);           // 2mA selected for compatibility
			evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);            // 2mA selected for compatibility
			
			if (tr_sp->hwp_to_hw) {
			  if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			    TPADone = TRUE;
			    return;
			  }
			}
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				break;                                              // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			TPADone = TRUE;
			return;
		      }
		    
		      RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;                                      // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;                                     // default to PASS		
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		} /* Pin Loop */
	    } /* END OF SERIAL */
	    else { /* PARALLEL or GANGED */   
		/* The measurements are made in parallel so all the relays have to be */
		/* set for a measurement once in the beginning and reset at the end.  */
		if (State == RSEQ_SWAP_FROM) {
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		    ev_delay(500e-6);                                               // allow relays to close
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);                 //Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ_SWAP) {
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);                 //Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_OFF);
		    ev_delay(250e-6);                                               // allow relays to close
		}
		else if (State == RSEQ) {
		    int pepmeas_val = evRead (PERLY, PinDef, pepmeas_val);
		    if ( (pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) {
			evWrite (PERLY, PinDef, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if ( (pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) {
			evWrite (PERLY, PinDef, EVr_PPMU_RELAY_ON);                 // Connect PPMU to MEAS
			ev_delay (500e-6);
		    }
		}
		
		ev_delay(delay_new + user_delay);                                   // Add the user defined delay to the default delay before making any measurements
		
		if (I_Range == TR_AUTO_RANGE) {
		    evWrite(PPMUCR, PinDef, EVr_PPMU_IMEAS_MODE);                   // 2mA selected for compatibility
		    evWrite(PPMUCR, PinDef, EVr_PPMU_2MA_RANGE);                    // 2mA selected for compatibility
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
			TPADone = TRUE;
			return;
		      }
		    }
		    for (int index = 0; index < NumChannels; index++) {
			TestPin = PinInfoArray[index].Channel;
                    	if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			  continue;
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		}
		
		if (tr_sp->hwp_to_hw) {
		  if (ev_PpmuMakeMeasurement (PinDef, Average)) { 
		    TPADone = TRUE;
		    return;
		  }
		}
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (tr_sp->hwp_to_hw) {
		      RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;                                       
		    ResultAttr[TestPin] = TRUE;        
		}
		
		if (State == RSEQ_SWAP_FROM) {
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ_SWAP) {
		    evWrite (PERLY, PinDef, EVr_DUT_RELAY_ON);
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ) {
		    evWrite (PERLY, PinDef, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}		
	    } /* END OF PARALLEL */
	    
	    if (MeasMethod == GANGED) {
		GangedMeas = TRUE;
		ev_PackedSiteIterator iter (cxt -> ActiveSites);
		for (ev_SiteNumber siteindex = iter.Start (); !iter.Done (); siteindex = iter.Next ()) {
		    tr_float_t low_limit = Lo_Lim.GetValue(siteindex);
		    tr_float_t high_limit = Hi_Lim.GetValue(siteindex);
		    if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			if (Measurement[siteindex] < low_limit) {
			    Result[siteindex] = FALSE;
			}
		    if (F_SPECIFIED(high_limit))                // Check the measured value against the user defined limits
			if (Measurement[siteindex] > high_limit) {
			    Result[siteindex] = FALSE;
			}
		}
	    } /* END OF GANGED */
	    else {
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    tr_float_t low_limit = Lo_Lim.GetValue(siteindex);
		    tr_float_t high_limit = Hi_Lim.GetValue(siteindex);
		    if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			if (MeasVal[TestPin] < low_limit) {
			    ResultAttr[TestPin] = FALSE;
			    Result[siteindex] = FALSE;
			}
		    if (F_SPECIFIED(high_limit)) 
			if (MeasVal[TestPin] > high_limit) {
			    ResultAttr[TestPin] = FALSE;
			    Result[siteindex] = FALSE;
			}
		}
	    } /* PARALLEL or STATIC */	    
	} // end of (ev_conf.HasPinAttr(PinDef, evAttr_PECHD))
	
	if (DlogOFF != TRUE) {
	    ev_multi_int32 dummy_rng_Dlog = 0 ;
	    evRead (PEPPMUFV, PinDef, DlogVal, dummy_rng_Dlog);
	}
	
	if (PinInfoArray != NULL)
	    free (PinInfoArray);
	
	RTTS_TRACE0(EV_TEST_CURRENT_PPMU,"EVe_CurrentPmu::Execute-TEST_PPMU complete");
	
    }
    else if (Action == TEST_PPMU_ARRAY)
    {
        Region_Timer rt( "EVe_CurrentPmu::Execute -- TEST_PPMU_ARRAY", __FILE__, __LINE__, this );

	float RetVal = 0.0;
        PinStruct pin_array;
        pin_array.LoLimData = NULL;
        pin_array.HiLimData = NULL;
        int NumLos = 0;
        int NumHis = 0;

        Data.Receive ((void *)&pin_array.NumPinData, sizeof (pin_array.NumPinData));
        Data.Receive ((void *)&NumLos, sizeof (NumLos));
        Data.Receive ((void *)&NumHis, sizeof (NumHis));

        pin_array.PinData   = new ev_ArrayInt[pin_array.NumPinData];
        EV_ASSERT0(pin_array.PinData != NULL, "EVe_CurrentPmu::Execute () cannot allocate more memory!");
        Data.Receive ((void *)pin_array.PinData, sizeof (pin_array.PinData[0]) * pin_array.NumPinData);

        if (NumLos > 0)
        {
            pin_array.LoLimData = new ev_multi_float[NumLos];
            EV_ASSERT0(pin_array.LoLimData != NULL, "EVe_CurrentPmu::Execute () cannot allocate more memory!");
            Data.Receive ((void *)pin_array.LoLimData, sizeof (pin_array.LoLimData[0]) * NumLos);
        }
        else { pin_array.LoLimData = NULL; }

        if (NumHis > 0)
        {
            pin_array.HiLimData = new ev_multi_float[NumHis];
            EV_ASSERT0(pin_array.HiLimData != NULL, "EVe_CurrentPmu::Execute () cannot allocate more memory!");
            Data.Receive ((void *)pin_array.HiLimData, sizeof (pin_array.HiLimData[0]) * NumHis);
        }
        else { pin_array.HiLimData = NULL; }

        Measurement = 0.0;

        int32 dummy_rng = 0;
        evTestCh TestPin;
	tr_float_t delay_new = 0.0, user_delay = 0.0;

        if(F_SPECIFIED(Delay))
            user_delay = Delay;

        int NumChannels = 0, NumToMeas = 0, BoardsInstalled = MAX_TESTER_PINS/PINS_PER_PE; /* Need to find number of boards installed */
        unsigned16 BoardMask[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];
        unsigned16 PinMask = 0;
        PinInfo *PinInfoArray = (PinInfo *) malloc (sizeof (PinInfo) * (BoardsInstalled * PINS_PER_PE));
        EV_ASSERT0(PinInfoArray != NULL, "EVe_CurrentPmu::Execute () cannot allocate more memory!");

        for (int ii = 0; ii < BoardsInstalled; ii++) /* Assumes boards are installed contiguously */
            BoardMask[ii] = 0;

        for (int ipin = 0; ipin < pin_array.NumPinData; ipin++) {
            int32 IterPin = 0;
            unsigned16 Channel = 0;
            TPAChannelIterator ChanLoop ((EV_Pgid)pin_array.PinData[ipin]);
            while ((IterPin = ChanLoop.Next()) != TR_NULL_PIN) {
                Channel = (unsigned16) IterPin;
		if(Channel < EV_NUM_LOGIC_PINS){
		    PinInfoArray[NumChannels++].SetInfo (Channel, ChanLoop.Site(), ipin);
		    unsigned16 ThisPin = (Channel & 0xf);  /* 16 Pins Per PECFX */
		    unsigned16 ThisBit = (1 << ThisPin);
		    BoardMask[Channel >> 4] |= ThisBit;
		    if (!(ThisBit & PinMask)) {
			PinMask |= ThisBit;
			NumToMeas++;
		    }
		}
            }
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

	    // If the pin group has PECHD attributes
	    if(ev_conf.HasPinAttr((EV_Pgid)pin_array.PinData[ii], evAttr_PECHD))
		HasHDPins = TRUE;
	}	

	// If the pin group has PECFX attributes
	if (HasFXPins){
	    
	    evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter

	    if (I_Range == EV_MAX_CONSTRAINT);	/* Leave range as programmed for this magic number */
	    else if(F_SPECIFIED(I_Range) && (I_Range != TR_AUTO_RANGE)) { // Set the PECFX I range based on the users value
		float i_range = FLOAT_ABSOLUTE(I_Range);
		
		int RangeIndex = 0;
		for (RangeIndex = 0; RangeIndex <= ev_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_IRangeVals[RangeIndex])      // Loop through IRanges until a current range is found
			break;                                     // that is greater that the users specified range
		
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE); // Set ppmu current range to newly found range
		EV_ARRAY_WRITE (PPMUCR, pin_array, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
	    }
	    else{  // no user specified measure range, set to highest range
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_25MA_RANGE);
	    }
	    
	    if (MeasMethod == SERIAL) {
		/* The measurements are made serially, so all the relays have to be */
		/* disconnected, then one channel at a time, connected for a measurement, */
		/* and finally disconnected again.  */
		
		if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (50e-6);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
		    ev_delay (500e-6);
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    
		    ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		    
		    if (I_Range == TR_AUTO_RANGE) {
			evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
			evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		    
			if (tr_sp->hwp_to_hw) {
			  if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			    TPADone = TRUE;
			    return;
			  }
			}
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int  RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		    
		    /* simular sequences are used several times in this section (TEST_PPMU),*/
		    /* so to keep them all looking the same (same variable names), I put    */
		    /* this sequence in its own block to localize the names.                */
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			TPADone = TRUE;
			return;
		      }
		    
		      RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;            // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;           // default to PASS
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    
		} /* Pin Loop */
	    } /* END OF SERIAL */
	    else { /* PARALLEL or GANGED */
		/* The measurements are made in parallel so all the relays have to be */
		/* set for a measurement once in the beginning and reset at the end.  */
		if (State == RSEQ_SWAP_FROM) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
		    ev_delay(50e-6);                                // allow relays to close
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ_SWAP) {
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
		    ev_delay(50e-6);                                // allow relays to close
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ) {
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		
		ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		
		if (I_Range == TR_AUTO_RANGE) {
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
			TPADone = TRUE;
			return;
		      }
		    }
		    for (int index = 0; index < NumChannels; index++) {
			TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			continue;
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		}
		
		if (tr_sp->hwp_to_hw) {
		  if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
		    TPADone = TRUE;
		    return;
		  }
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (tr_sp->hwp_to_hw) {
		    	RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		    	Measurement[siteindex] += RetVal;
		    }
		    else {
		    	RetVal = EVe_simulated_user_result;
		    	Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;              // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;             // default to PASS
		}
		
		if (State == RSEQ_SWAP_FROM) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ_SWAP) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		
	    } /*END OF PARALLEL */
	    
	    if (MeasMethod == GANGED) {
		GangedMeas = TRUE;
		ev_PackedSiteIterator iter (cxt -> ActiveSites);
		for (ev_SiteNumber siteindex = iter.Start (); !iter.Done (); siteindex = iter.Next ()) {
		    if (pin_array.LoLimData) {
			tr_float_t low_limit = pin_array.LoLimData[0].GetValue(siteindex);
			if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			    if (Measurement[siteindex] < low_limit) {
				Result[siteindex] = FALSE;
			    }
		    }
		    if (pin_array.LoLimData) {
			tr_float_t high_limit = pin_array.HiLimData[0].GetValue(siteindex);
			if (F_SPECIFIED(high_limit))                // Check the measured value against the user defined limits
			    if (Measurement[siteindex] > high_limit) {
				Result[siteindex] = FALSE;
			    }
		    }
		}
	    } /* END OF GANGED */
	    else {
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECFX) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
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
	    } /* PARALLEL or STATIC */
	} // end of if (ev_conf.HasPinAttr(PinDef, evAttr_PECFX))

        // If the pin group has PECHV attributes
	if (HasHVPins){ // TEMPNT - need to update this after PPMU sequencing rules are established	    
	    
	    evTestChAttrFilter HV_Filter (evAttr_PECHV);                               // Set the PECHV filter

	    if (I_Range == EV_MAX_CONSTRAINT);	                                       /* Leave range as programmed for this magic number */
	    else if(F_SPECIFIED(I_Range) && (I_Range != TR_AUTO_RANGE)) {              // Set the PECFX I range based on the users value
		float i_range = FLOAT_ABSOLUTE(I_Range);
		
		int RangeIndex = 0;
		for (RangeIndex = 0; RangeIndex <= ev_PECHV_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHV_IRangeVals[RangeIndex])                     // Loop through IRanges until a current range is found
			break;                                                          // that is greater that the users specified range
		
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);               // Set ppmu current range to newly found range
		EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHV_IRangeBits[RangeIndex]);   // Set ppmu current range to newly found range
	    }
	    else{  // no user specified measure range, set to highest range
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_25MA_RANGE);
	    }
	    
	    if (MeasMethod == SERIAL) {
		/* The measurements are made serially, so all the relays have to be */
		/* disconnected, then one channel at a time, connected for a measurement, */
		/* and finally disconnected again.  */
		
		if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (50e-6);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
		    ev_delay (500e-6);
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    
		    ev_delay(delay_new + user_delay);                                      // Add the user defined delay to the default delay before making any measurements 
		    
		    if (I_Range == TR_AUTO_RANGE) {
			evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);                    // 2mA selected for compatibility
			evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);                     // 2mA selected for compatibility
		    
			if (tr_sp->hwp_to_hw) {
			  if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			    TPADone = TRUE;
			    return;
			  }
			}
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int  RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHV_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHV_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		    
		    /* simular sequences are used several times in this section (TEST_PPMU),*/
		    /* so to keep them all looking the same (same variable names), I put    */
		    /* this sequence in its own block to localize the names.                */
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			TPADone = TRUE;
			return;
		      }
		    
		      RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;            // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;           // default to PASS
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    
		} /* Pin Loop */
	    } /* END OF SERIAL */
	    else { /* PARALLEL or GANGED */
		/* The measurements are made in parallel so all the relays have to be */
		/* set for a measurement once in the beginning and reset at the end.  */
		if (State == RSEQ_SWAP_FROM) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
		    ev_delay(50e-6);                                // allow relays to close
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ_SWAP) {
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
		    ev_delay(50e-6);                                // allow relays to close
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ) {
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		
		ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		
		if (I_Range == TR_AUTO_RANGE) {
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
			TPADone = TRUE;
			return;
		      }
		    }
		    for (int index = 0; index < NumChannels; index++) {
			TestPin = PinInfoArray[index].Channel;
                    	if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			  continue;
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHV_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHV_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHV_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		}
		
		if (tr_sp->hwp_to_hw) {
		  if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
		    TPADone = TRUE;
		    return;
		  }
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (tr_sp->hwp_to_hw) {
		      RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;              // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;             // default to PASS
		}
		
		if (State == RSEQ_SWAP_FROM) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ_SWAP) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		
	    } /*END OF PARALLEL */
	    
	    if (MeasMethod == GANGED) {
		GangedMeas = TRUE;
		ev_PackedSiteIterator iter (cxt -> ActiveSites);
		for (ev_SiteNumber siteindex = iter.Start (); !iter.Done (); siteindex = iter.Next ()) {
		    if (pin_array.LoLimData) {
			tr_float_t low_limit = pin_array.LoLimData[0].GetValue(siteindex);
			if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			    if (Measurement[siteindex] < low_limit) {
				Result[siteindex] = FALSE;
			    }
		    }
		    if (pin_array.LoLimData) {
			tr_float_t high_limit = pin_array.HiLimData[0].GetValue(siteindex);
			if (F_SPECIFIED(high_limit))                // Check the measured value against the user defined limits
			    if (Measurement[siteindex] > high_limit) {
				Result[siteindex] = FALSE;
			    }
		    }
		}
	    } /* END OF GANGED */
	    else {
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHV) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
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
	    } /* PARALLEL or STATIC */
	} // end of (ev_conf.HasPinAttr(PinDef, evAttr_PECHV))

        // If the pin group has PECHS attributes
	if (HasHSPins){ // TEMPNT - need to update this after PPMU sequencing rules are established	    
	    
	    evTestChAttrFilter HS_Filter (evAttr_PECHS);                               // Set the PECHS filter

	    if (I_Range == EV_MAX_CONSTRAINT);	                                       /* Leave range as programmed for this magic number */
	    else if(F_SPECIFIED(I_Range) && (I_Range != TR_AUTO_RANGE)) {              // Set the PECFX I range based on the users value
		float i_range = FLOAT_ABSOLUTE(I_Range);
		
		int RangeIndex = 0;
		for (RangeIndex = 0; RangeIndex <= ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])                     // Loop through IRanges until a current range is found
			break;                                                          // that is greater that the users specified range
		
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);               // Set ppmu current range to newly found range
		EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHS_IRangeBits[RangeIndex]);   // Set ppmu current range to newly found range
	    }
	    else{  // no user specified measure range, set to highest range
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_25MA_RANGE);
	    }
	    
	    if (MeasMethod == SERIAL) {
		/* The measurements are made serially, so all the relays have to be */
		/* disconnected, then one channel at a time, connected for a measurement, */
		/* and finally disconnected again.  */
		
		if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (50e-6);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
		    ev_delay (500e-6);
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    
		    ev_delay(delay_new + user_delay);                                      // Add the user defined delay to the default delay before making any measurements 
		    
		    if (I_Range == TR_AUTO_RANGE) {
			evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);                    // 2mA selected for compatibility
			evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);                     // 2mA selected for compatibility
		    
			if (tr_sp->hwp_to_hw) {
			  if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			    TPADone = TRUE;
			    return;
			  }
			}
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int  RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		    
		    /* simular sequences are used several times in this section (TEST_PPMU),*/
		    /* so to keep them all looking the same (same variable names), I put    */
		    /* this sequence in its own block to localize the names.                */
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			TPADone = TRUE;
			return;
		      }
		    
		      RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;            // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;           // default to PASS
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    
		} /* Pin Loop */
	    } /* END OF SERIAL */
	    else { /* PARALLEL or GANGED */
		/* The measurements are made in parallel so all the relays have to be */
		/* set for a measurement once in the beginning and reset at the end.  */
		if (State == RSEQ_SWAP_FROM) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
		    ev_delay(50e-6);                                // allow relays to close
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ_SWAP) {
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
		    ev_delay(50e-6);                                // allow relays to close
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ) {
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		
		ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		
		if (I_Range == TR_AUTO_RANGE) {
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
			TPADone = TRUE;
			return;
		      }
		    }
		    for (int index = 0; index < NumChannels; index++) {
			TestPin = PinInfoArray[index].Channel;
                    	if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			  continue;
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		}
		
		if (tr_sp->hwp_to_hw) {
		  if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
		    TPADone = TRUE;
		    return;
		  }
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (tr_sp->hwp_to_hw) {
		      RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;              // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;             // default to PASS
		}
		
		if (State == RSEQ_SWAP_FROM) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ_SWAP) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		
	    } /*END OF PARALLEL */
	    
	    if (MeasMethod == GANGED) {
		GangedMeas = TRUE;
		ev_PackedSiteIterator iter (cxt -> ActiveSites);
		for (ev_SiteNumber siteindex = iter.Start (); !iter.Done (); siteindex = iter.Next ()) {
		    if (pin_array.LoLimData) {
			tr_float_t low_limit = pin_array.LoLimData[0].GetValue(siteindex);
			if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			    if (Measurement[siteindex] < low_limit) {
				Result[siteindex] = FALSE;
			    }
		    }
		    if (pin_array.LoLimData) {
			tr_float_t high_limit = pin_array.HiLimData[0].GetValue(siteindex);
			if (F_SPECIFIED(high_limit))                // Check the measured value against the user defined limits
			    if (Measurement[siteindex] > high_limit) {
				Result[siteindex] = FALSE;
			    }
		    }
		}
	    } /* END OF GANGED */
	    else {
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHS) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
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
	    } /* PARALLEL or STATIC */
	} // end of (ev_conf.HasPinAttr(PinDef, evAttr_PECHS))

        // If the pin group has PECHD attributes
	if (HasHDPins){ // TEMPNT - need to update this after PPMU sequencing rules are established	    
	    
	    evTestChAttrFilter HD_Filter (evAttr_PECHD);                               // Set the PECHD filter

	    if (I_Range == EV_MAX_CONSTRAINT);	                                       /* Leave range as programmed for this magic number */
	    else if(F_SPECIFIED(I_Range) && (I_Range != TR_AUTO_RANGE)) {              // Set the PEC I range based on the users value
		float i_range = FLOAT_ABSOLUTE(I_Range);
		
		int RangeIndex = 0;
		for (RangeIndex = 0; RangeIndex <= ev_PECHS_MaxIRangeIndex; RangeIndex++)
		    if (i_range <= ev_PECHS_IRangeVals[RangeIndex])                     // Loop through IRanges until a current range is found
			break;                                                          // that is greater that the users specified range
		
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);               // Set ppmu current range to newly found range
		EV_ARRAY_WRITE (PPMUCR, pin_array, ev_PECHS_IRangeBits[RangeIndex]);   // Set ppmu current range to newly found range
	    }
	    else{  // no user specified measure range, set to highest range
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);
		EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_25MA_RANGE);
	    }
	    
	    if (MeasMethod == SERIAL) {
		/* The measurements are made serially, so all the relays have to be */
		/* disconnected, then one channel at a time, connected for a measurement, */
		/* and finally disconnected again.  */
		
		if ((State == RSEQ) || (State == RSEQ_SWAP) || (State == RSEQ_SWAP_FROM)) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (50e-6);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
		    ev_delay (500e-6);
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    
		    ev_delay(delay_new + user_delay);                                      // Add the user defined delay to the default delay before making any measurements 
		    
		    if (I_Range == TR_AUTO_RANGE) {
			evWrite(PPMUCR, TestPin, EVr_PPMU_IMEAS_MODE);                    // 2mA selected for compatibility
			evWrite(PPMUCR, TestPin, EVr_PPMU_2MA_RANGE);                     // 2mA selected for compatibility
		    
			if (tr_sp->hwp_to_hw) {
			  if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			    TPADone = TRUE;
			    return;
			  }
			}
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int  RangeIndex = 0;
			for (RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		    
		    /* simular sequences are used several times in this section (TEST_PPMU),*/
		    /* so to keep them all looking the same (same variable names), I put    */
		    /* this sequence in its own block to localize the names.                */
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (TestPin, Average)) {
			TPADone = TRUE;
			return;
		      }
		    
		      RetVal = evRead (PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;            // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;           // default to PASS
		    
		    if (State == RSEQ_SWAP_FROM) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ_SWAP) {
			evWrite (PERLY, TestPin, EVr_DUT_RELAY_ON);
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    else if (State == RSEQ) {
			evWrite (PERLY, TestPin, EVr_MEAS_RELAY_OFF);
			ev_delay (250e-6);
		    }
		    
		} /* Pin Loop */
	    } /* END OF SERIAL */
	    else { /* PARALLEL or GANGED */
		/* The measurements are made in parallel so all the relays have to be */
		/* set for a measurement once in the beginning and reset at the end.  */
		if (State == RSEQ_SWAP_FROM) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
		    ev_delay(50e-6);                                // allow relays to close
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ_SWAP) {
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_OFF);
		    ev_delay(50e-6);                                // allow relays to close
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		else if (State == RSEQ) {
		    int pepmeas_val = EV_ARRAY_READ (PERLY, pin_array);
		    if (((pepmeas_val & EVr_MEAS_RELAY_MASK) == 0) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_ON);
			ev_delay (250e-6);
		    }
		    if (((pepmeas_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK) || (pepmeas_val == TR_MULTI_INT)) {
			EV_ARRAY_WRITE (PERLY, pin_array, EVr_PPMU_RELAY_ON);
			ev_delay (500e-6);
		    }
		}
		
		ev_delay(delay_new + user_delay); // Add the user defined delay to the default delay before making any measurements >>>>>>>>>>>>>>>>>
		
		if (I_Range == TR_AUTO_RANGE) {
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_IMEAS_MODE);  // 2mA selected for compatibility
		    EV_ARRAY_WRITE (PPMUCR, pin_array, EVr_PPMU_2MA_RANGE);  // 2mA selected for compatibility
		    
		    if (tr_sp->hwp_to_hw) {
		      if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
			TPADone = TRUE;
			return;
		      }
		    }
		    for (int index = 0; index < NumChannels; index++) {
			TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			continue;
			
			RetVal = (tr_sp->hwp_to_hw) ? evRead (PEPMEM, TestPin, RetVal, dummy_rng) : EVe_simulated_user_result;
			int RangeIndex = 0;
			for ( RangeIndex = 0; RangeIndex < ev_PECHS_MaxIRangeIndex; RangeIndex++)
			    if (RetVal < ev_PECHS_IRangeVals[RangeIndex])
				break; // Find the current range based on the measured value
			
			evWrite (PPMUCR, TestPin, ev_PECHS_IRangeBits[RangeIndex]); // Set ppmu current range to newly found range
		    }
		}
		
		if (tr_sp->hwp_to_hw) {
		  if (ev_PpmuMakeMeasurement (BoardMask, BoardsInstalled, Average)){
		    TPADone = TRUE;
		    return;
		  }
		}
		
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
		    
		    if (tr_sp->hwp_to_hw) {
		      RetVal = evRead(PEPMEM, TestPin, RetVal, dummy_rng);
		      Measurement[siteindex] += RetVal;
		    }
		    else {
		      RetVal = EVe_simulated_user_result;
		      Measurement[siteindex] = RetVal;
		    }
		    MeasVal[TestPin] = RetVal;              // Initialize MeasVal with the first measurement for this pin
		    ResultAttr[TestPin] = TRUE;             // default to PASS
		}
		
		if (State == RSEQ_SWAP_FROM) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ_SWAP) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_DUT_RELAY_ON);
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		else if (State == RSEQ) {
		    EV_ARRAY_WRITE (PERLY, pin_array, EVr_MEAS_RELAY_OFF);
		    ev_delay (250e-6);
		}
		
	    } /*END OF PARALLEL */
	    
	    if (MeasMethod == GANGED) {
		GangedMeas = TRUE;
		ev_PackedSiteIterator iter (cxt -> ActiveSites);
		for (ev_SiteNumber siteindex = iter.Start (); !iter.Done (); siteindex = iter.Next ()) {
		    if (pin_array.LoLimData) {
			tr_float_t low_limit = pin_array.LoLimData[0].GetValue(siteindex);
			if (F_SPECIFIED(low_limit))                 // Check the measured value against the user defined limits
			    if (Measurement[siteindex] < low_limit) {
				Result[siteindex] = FALSE;
			    }
		    }
		    if (pin_array.LoLimData) {
			tr_float_t high_limit = pin_array.HiLimData[0].GetValue(siteindex);
			if (F_SPECIFIED(high_limit))                // Check the measured value against the user defined limits
			    if (Measurement[siteindex] > high_limit) {
				Result[siteindex] = FALSE;
			    }
		    }
		}
	    } /* END OF GANGED */
	    else {
		for (int index = 0; index < NumChannels; index++) {
		    TestPin = PinInfoArray[index].Channel;
                    if (ev_ChannelHasAttr(TestPin, evAttr_PECHD) == FALSE)
			continue;
		    int siteindex = PinInfoArray[index].Site;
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
	    } /* PARALLEL or STATIC */
	} // end of (ev_conf.HasPinAttr(PinDef, evAttr_PECHD))

	if (DlogOFF != TRUE) {
	    for (int index = 0; index < NumChannels; index++) {
		TestPin = PinInfoArray[index].Channel;
		tr_float_t RetVal;
		int32 rng = 0;
		int siteindex = PinInfoArray[index].Site;
		DlogVal[siteindex] = RetVal = evRead(PEPPMUFV, TestPin, RetVal, rng); 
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


        RTTS_TRACE0(EV_TEST_CURRENT_PPMU,"EVe_CurrentPmu::Execute-TEST_PPMU_ARRAY complete");

    }
    TPADone = TRUE;
}

// Fusion RTTS

void
eve_measure_current_pmu(const EV_Pgid& pin_def, tr_float_t i_range, ev_RTLS_on_off state, tr_float_t delay, int32 averages,
            ev_multi_float& result, float sim_result )
{
    Region_Timer rt( "eve_measure_current_pmu", __FILE__, __LINE__, 0 );
    RTTS_TRACE5(EV_MEASURE_CURRENT_PMU,"eve_measure_current_pmu(%d, %g, %d, %g, %d)", (int)pin_def, i_range, state, delay, averages);

    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;

    eve_GetCPMUs(pin_def, cpmu_list, &chan_num);
    ev_VISettings vis_gate;
    vis_gate.Gate = ev_VISettings::GATE_OFF;

    if ((state == RSEQ) || (state == RSEQ_SWAP) || (state == RSEQ_SWAP_FROM)) {
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);
    }
    switch (state) {
        case RSEQ:
        evWrite (PERLY, pin_def, EVr_CAL_RELAY_ON);          //Connect pin to DPMTX
        evWrite (PERLY, pin_def, EVr_MEAS_RELAY_ON);
        ev_delay(500e-6);

        vis_gate.Gate = ev_VISettings::GATE_ON;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);
        ev_delay(400e-6); // insure that PMU is powered on
        break;

        case RSEQ_SWAP:
        // make before break with delay
        evWrite (PERLY, pin_def, EVr_CAL_RELAY_ON);          //Connect pin to DPMTX   
        evWrite (PERLY, pin_def, EVr_MEAS_RELAY_ON);   
        ev_delay(500e-6);
        vis_gate.Gate = ev_VISettings::GATE_ON;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);        
        ev_delay(400e-6); // insure that PMU is powered on

        evWrite (PERLY, pin_def, EVr_DUT_RELAY_OFF); //Open DCL relay
        ev_delay(EVr_PIN_RELAY_DELAY); 
        break;

        case RSEQ_SWAP_FROM:
        // break before make with no delay
        evWrite (PERLY, pin_def, EVr_DUT_RELAY_OFF);
        evWrite (PERLY, pin_def, EVr_CAL_RELAY_ON);          //Connect pin to DPMTX
        evWrite (PERLY, pin_def, EVr_MEAS_RELAY_ON);      
        ev_delay(500e-6);
     
        vis_gate.Gate = ev_VISettings::GATE_ON;
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);
        ev_delay(400e-6);  // insure that PMU is powered on
        break;
    }

    if(chan_num) {           
	//connect all CPMUs to analog bus
	ev_VISettings abus;
	abus.AbusMode = ev_VISettings::ABUS_ON;
	ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
	ev_delay (1.0e-3); 
    }

    ev_VISettings meas;
    meas.MeasRange = i_range;
    if (F_SPECIFIED(delay))
        meas.MeasDelay = delay;
    if (F_SPECIFIED(averages))
        meas.MeasAverage = averages;
    meas.MeasMode = ev_VISettings::CURRENT;
    float res[MAX_CPMU];
    ev_vi_action_execute(cpmu_list, chan_num, VI_SET_AND_MEASURE, &meas, res);
    
    ev_SiteIterator Iter(cxt -> ActiveSites);
    int site_num = Iter.Start ();

    for(int i=0; i<chan_num; i++)
    {
	if (tr_sp->hwp_to_hw)
            result[site_num] += res[i];
	else
            result[site_num] = sim_result;
        TR_DEBUG2 (EV_MEASURE_CURRENT_PMU, BIT_24, 0, "Meas - User specified IRange %fmA, Measured %fmA",
                i_range * 1000, result[site_num] * 1000);
    }
    vis_gate.Gate = ev_VISettings::GATE_OFF;
    switch (state) {
        case RSEQ:
        evWrite (PERLY, pin_def, EVr_MEAS_RELAY_OFF);   
        evWrite (PERLY, pin_def, EVr_CAL_RELAY_OFF);         //Disconnect pin from DPMTX
        ev_delay(100e-6); 
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);        
        break;

        case RSEQ_SWAP:
        // make before break with delay
        evWrite (PERLY, pin_def, EVr_DUT_RELAY_ON);
        evWrite (PERLY, pin_def, EVr_MEAS_RELAY_OFF);    
        evWrite (PERLY, pin_def, EVr_CAL_RELAY_OFF);
        ev_delay(EVr_PIN_RELAY_DELAY); 
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);        
        break;

        case RSEQ_SWAP_FROM:
        // break before make with no delay
        evWrite (PERLY, pin_def, EVr_MEAS_RELAY_OFF);   
        evWrite (PERLY, pin_def, EVr_CAL_RELAY_OFF);         //Disconnect pin from DPMTX
        ev_delay(100e-6);
        ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis_gate, NULL, FALSE);        

        evWrite (PERLY, pin_def, EVr_DUT_RELAY_ON);
        ev_delay(EVr_PIN_RELAY_DELAY);
               
        break;
    }
    
    if(chan_num) {
	ev_VISettings disconn;
	disconn.AbusMode = ev_VISettings::ABUS_OFF;
	ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &disconn, NULL, FALSE);
    }
    
    RTTS_TRACE0(EV_MEASURE_CURRENT_PMU,"eve_measure_current_pmu complete");
}

void
eve_get_current_pmu(EV_Pgid PinDef, ev_multi_float& Value, float& V_Range, float& I_Range, float& Clamp_Lo, float& Clamp_Hi, ev_RTLS_on_off& State, float& Delay)
{
    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;
    ev_RTLS_on_off state;
    int vi_power = 0;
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
         if(vis[0].ForceMode == ev_VISettings::CURRENT)
             Value = vis[0].ForceValue;
         else
             Value = TR_NO_FLOAT;

         if(vis[0].ForceMode == ev_VISettings::CURRENT)
             I_Range = vis[0].ForceRange;
         else
             I_Range = TR_NO_FLOAT;

         if(vis[0].ForceMode == ev_VISettings::CURRENT)
             V_Range = vis[0].MeasRange;
         else
             V_Range = TR_NO_FLOAT;

         if(vis[0].ForceMode == ev_VISettings::CURRENT)
             Clamp_Lo = vis[0].ClampMin; //expect current clamp 
         else
             Clamp_Lo = TR_NO_FLOAT;

         if(vis[0].ForceMode == ev_VISettings::CURRENT)
             Clamp_Hi = vis[0].ClampMax; //expect current clamp 
         else
             Clamp_Hi = TR_NO_FLOAT;

         for(int i = 0; i < chan_num; i++)
         {
             if(Value != (ev_multi_float)TR_NO_FLOAT)
             {
                 if(Value != vis[i].ForceValue)
                     Value = (float)TR_MULTI_FLOAT;
             }
             if(I_Range != TR_NO_FLOAT)
             {
                 if(I_Range != vis[i].ForceRange)
                     I_Range = (float)TR_MULTI_FLOAT;                 
             }
             if(V_Range != TR_NO_FLOAT)
             {
                 if(V_Range != vis[i].MeasRange)
                     V_Range = (float)TR_MULTI_FLOAT;                 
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

             vi_power = (vis[i].Gate==ev_VISettings::GATE_ON);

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
                case 0xD :                              // xx1x = VI not powered or not connected to head
                case 0x9 : state = POWER_UP;  break;    // xxx1 = VI powered and connected to head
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
     else 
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
#endif

#if !defined(TPA)

boolean EVe_CurrentPmu::
ParamCheck() const
{
                                  //set_current_ppmu
    if(ETIC_NEED_PARAM_CHECK() && Action==SET_PPMU){
	if (EV_CURTP -> HasPinAttr (PinDef, evAttr_PECFX)) {
	    if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
	       BadParameter((reg_names)EVp_PPMU_CH, Clamp_Hi,(reg_names)EVp_PPMU_CL, Clamp_Lo,(float)EVr_PPMU_V_CLAMP_DIFF,PinDef,EVp_GREATER_THAN)||
	       BadParameter((reg_names)EVp_PPMU_IMAX, Value,PinDef) ||
	       BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
	       BadParameter((reg_names)EVp_DLY,Delay,PinDef))
		return(FALSE);
	}
	if (EV_CURTP -> HasPinAttr (PinDef, evAttr_PECHV)) {
	    if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
	       BadParameter((reg_names)EVp_PPMU_CH, Clamp_Hi,(reg_names)EVp_PPMU_CL, Clamp_Lo,(float)EVr_PPMU_V_CLAMP_DIFF_HV,PinDef,EVp_GREATER_THAN)||
	       BadParameter((reg_names)EVp_PPMU_IMAX, Value,PinDef) ||
	       BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
	       BadParameter((reg_names)EVp_DLY,Delay,PinDef))
		return(FALSE);
	}
	if (EV_CURTP -> HasPinAttr (PinDef, evAttr_PECHS)) {
	    if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
	       BadParameter((reg_names)EVp_PPMU_CH, Clamp_Hi,(reg_names)EVp_PPMU_CL, Clamp_Lo,(float)EVr_PPMU_V_CLAMP_DIFF_HS,PinDef,EVp_GREATER_THAN)||
	       BadParameter((reg_names)EVp_PPMU_IMAX, Value,PinDef) ||
	       BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
	       BadParameter((reg_names)EVp_DLY,Delay,PinDef))
		return(FALSE);
	}
	if (EV_CURTP -> HasPinAttr (PinDef, evAttr_PECHD)) {
	    if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
	       BadParameter((reg_names)EVp_PPMU_CH, Clamp_Hi,(reg_names)EVp_PPMU_CL, Clamp_Lo,(float)EVr_PPMU_V_CLAMP_DIFF_HS,PinDef,EVp_GREATER_THAN)||
	       BadParameter((reg_names)EVp_PPMU_IMAX, Value,PinDef) ||
	       BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
	       BadParameter((reg_names)EVp_DLY,Delay,PinDef))
		return(FALSE);
	}
    }
    
    //get_current_ppmu
    if(ETIC_NEED_PARAM_CHECK() && Action==GET_PPMU){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
            return(FALSE);
    }

                        //measure_current_ppmu
    if(ETIC_NEED_PARAM_CHECK() && Action==MEASURE_PPMU){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
           BadParameter((reg_names)EVp_AVERAGES,Average,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef)){
                        //nasty trick for handling
                        //indirect return value to the calling routine
            EVe_CurrentPmu *tmp = (EVe_CurrentPmu *)this;
            tmp->Measurement         = TR_NO_FLOAT;
            return(FALSE); //TR_NO_FLOAT return in original rtls
        }
    }
                        //test_current_ppmu
    if(ETIC_NEED_PARAM_CHECK() && Action==TEST_PPMU_ARRAY){
        if ((PinDefArray == NULL) || (Lo_LimArray == NULL) || (Hi_LimArray == NULL))
        {
            char buff[256];
            // 32_to_64_porting
            
            sprintf(buff, "EVe_CurrentPmu::ParamCheck() - PinDefArray == 0x%0*tX, Lo_LimArray == 0x%0*tX, Hi_LimArray == 0x%0*tX",
                    int(sizeof(ev_ArrayId*)<<1), reinterpret_cast<uintptr_t>(PinDefArray), int(sizeof(ev_ArrayId*)<<1), reinterpret_cast<uintptr_t>(Lo_LimArray), int(sizeof(ev_ArrayId*)<<1), reinterpret_cast<uintptr_t>(Hi_LimArray));

            oops (buff);
            return(FALSE);
        }
        if ((!PinDefArray->HasIntegerData ()) || (Lo_LimArray->HasIntegerData ()) || (Hi_LimArray->HasIntegerData ()))
        {
            char buff[256];
            sprintf(buff, "EVe_CurrentPmu::ParamCheck() - PinDefArray->HasIntegerData == %s, Lo_LimArray->HasIntegerData == %s, Hi_LimArray->HasIntegerData == %s",
                    PinDefArray->HasIntegerData () ? "TRUE" : "FALSE", Lo_LimArray->HasIntegerData () ? "TRUE" : "FALSE",
                    Hi_LimArray->HasIntegerData () ? "TRUE" : "FALSE");
            oops (buff);
            return(FALSE);
        }

        int num_pins = PinDefArray->GetNumPoints ();
        int num_mins = Lo_LimArray->GetNumPoints ();
        int num_maxs = Hi_LimArray->GetNumPoints ();
        const ev_ArrayInt *pin_array = PinDefArray->GetConstIntArray ();

        if ((pin_array == NULL) || (num_pins < 1))
        {
            char buff[256];
            // 32_to_64_porting

            sprintf(buff, "EVe_CurrentPmu::ParamCheck() - pin_array == 0x%0*tX, num_pins == %d, num_mins == %d, num_maxs == %d",
                     int(sizeof(ev_ArrayInt*)<<1), reinterpret_cast<uintptr_t>(pin_array), num_pins, num_mins, num_maxs);

            oops (buff);
            return(FALSE);
        }

        for (int ii = 0; ii < num_pins; ii++)
        {
            if (BadParameter((reg_names)EVp_PIN_DEF,(int)pin_array[ii],pin_array[ii]))
            {
                //nasty trick for handling
                //indirect return value to the calling routine
                EVe_CurrentPmu *tmp = (EVe_CurrentPmu *)this;
                tmp->Result = FALSE;
                return(FALSE);
            }
        }
        if(BadParameter((reg_names)EVp_AVERAGES,Average,pin_array[0]) ||
                BadParameter((reg_names)EVp_DLY,Delay,pin_array[0]) ||
                BadParameter((reg_names)EVp_UNIT_C,(int)State,pin_array[0]))
        {
            //nasty trick for handling
            //indirect return value to the calling routine
            EVe_CurrentPmu *tmp = (EVe_CurrentPmu *)this;
            tmp->Result = FALSE;
            return(FALSE);
        }
    }

                        //test_current_ppmu
    if(ETIC_NEED_PARAM_CHECK() && Action==TEST_PPMU){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
                BadParameter((reg_names)EVp_AVERAGES,Average,PinDef) ||
                BadParameter((reg_names)EVp_DLY,Delay,PinDef) ||
                BadParameter((reg_names)EVp_UNIT_C,(int)State,PinDef)){
            //nasty trick for handling
            //indirect return value to the calling routine
            EVe_CurrentPmu *tmp = (EVe_CurrentPmu *)this;
            tmp->Result = FALSE;
            return(FALSE);
        }
    }

                        //get_current_pmu
    if(ETIC_NEED_PARAM_CHECK() && (Action==GET))
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
            return(FALSE);
                        //current_pmu
    if(ETIC_NEED_PARAM_CHECK() && (Action==SET)){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
	   BadParameter((reg_names)EVp_PMU_I,Value,(reg_names)EVp_PMU_IR,I_Range,(float)0.0,PinDef, EVp_ABS_LESS_THAN) ||
           BadParameter((reg_names)EVp_PMU_VR,V_Range,PinDef) ||
        // the relationship check of upper to lower clamp values is always done for Delta Series (function ClampParamCheck())
           BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef))
            return(FALSE); //void return in original rtls
    }
                        //measure_current_pmu
    if(ETIC_NEED_PARAM_CHECK() && (Action==MEASURE)){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
           BadParameter((reg_names)EVp_PMU_IR,I_Range,PinDef) ||
           BadParameter((reg_names)EVp_AVERAGES,Average,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C,State,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef)){
                        //nasty trick for handling
                        //indirect return value to the calling routine
            EVe_CurrentPmu *tmp = (EVe_CurrentPmu *)this;
            tmp->Measurement         = TR_NO_FLOAT;
            return(FALSE); //TR_NO_FLOAT return in original rtls
        }
    }
                        //test_current_pmu
    if(ETIC_NEED_PARAM_CHECK() && (Action==TEST)){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
           BadParameter((reg_names)EVp_PMU_IR,I_Range,PinDef) ||
           BadParameter((reg_names)EVp_AVERAGES,Average,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef) ||
           BadParameter((reg_names)EVp_FLT_VAL,Lo_Lim,PinDef) ||
           BadParameter((reg_names)EVp_FLT_VAL,Hi_Lim,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C,(int)State,PinDef)){
                        //nasty trick for handling
                        //indirect return value to the calling routine
            EVe_CurrentPmu *tmp = (EVe_CurrentPmu *)this;
            tmp->Result = FALSE;
            return(FALSE);
        }
    }

    return(TRUE);
}


void
current_pmu(const EV_Pgid&        pin_def,
            const ev_multi_float& value,
            float                 i_range,
            float                 v_range,
            float                 v_limit_lo,
            float                 v_limit_hi,
            ev_RTLS_on_off        state,
            float                 delay,
            const ev_MinorId&     minor_id,
            const char*                 source_file,
            unsigned32            line_num)
{
    Region_Timer rt("current_pmu", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_CurrentPmu* pmu = new EVe_CurrentPmu(EVe_CurrentPmu::SET,
               pin_def,
               value,
               i_range,
               v_range,
               v_limit_lo,
               v_limit_hi,
               _NV_,
               _NV_,
               state,
               MM_NC,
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
    if (pmu->ParamCheck()==FALSE || pmu->ClampParamCheck() == FALSE) {
        pmu->SetStatusBits(EVe_BaseEtic::ParamError);
        pmu->SetParamCheckFail(TRUE);
        return;
    }
    pmu->DoRPC(TRUE);
}

boolean
validate_current_pmu( const char *method_name,
                      boolean runtime,
                      int32 pin_def,
                      const char *value_name,    float value,
                      const char *i_range_name,  float i_range,
                      const char *v_range_name,  float v_range,
                      const char *v_lim_lo_name, float v_lim_lo,
                      const char *v_lim_hi_name, float v_lim_hi,
                      const char *state_name,    ev_RTLS_on_off state,
                      const char *delay_name,    float delay,
                      const char *source_file,
                      unsigned32 line_num, 
                      boolean param_check)
{
    // the following variables are to remove compiler warnings
    const char *dummy_source_file    = source_file;
    unsigned32 dummy_line      = line_num;
    boolean dummy_param_check  = param_check;

    ev_multi_float mf_value(value);
    return(validate_current_pmu(method_name, runtime, (evc_Pgid) pin_def, value_name, mf_value, i_range_name, i_range, v_range_name, 
                                v_range, v_lim_lo_name, v_lim_lo, v_lim_hi_name, v_lim_hi, state_name, state, delay_name, delay));
                        
}


#endif
