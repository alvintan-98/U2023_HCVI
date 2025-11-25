/******************************************************************************

    Created:  Rajshri Kumar
    
    Module:   FX1_EVe_VoltageAdc.cxx

    Description:

    History:
    
*****************************************************************************/
#include <etic/EVe_VoltageAdc.hxx>
#include <etic/EVe_Fifo.hxx>
#include <etic/EVe_Validate.hxx>

#ifdef TPA
#include <tr_typedefs.h>
#include <reg_arrays.h>
#include <tester_config.h>
#include <primitives.h>
#include <rtls_bit_codes.h>
#include <tr_magic.h>
#include <tr_reg_bit_values.h>
#include <tpa.h>
#include <packet.h>
#include <rtts_macros.h>
#include <rtts_stubs.h>
#include <reg_exceptions.h>
#include <hwp.h>
#include <ev_TM_vi.hxx>
#include <FX1_tester_specific.hxx>

extern void eve_connect_pin(evTestCh channel, ev_RTLS_relays relay_cntl, float delay);
extern void eve_disconnect_pin(evTestCh channel, ev_RTLS_relays relay_cntl, float delay);
extern void eve_GetCPMUs(EV_Pgid PinDef, evTestCh *cpmu_list, unsigned short *chan_num); 
extern void eve_GetChanSiteLists(EV_Pgid PinDef,
                      evTestCh *l1,ev_SiteNumber *s1, unsigned short *chan_num1,
                      evTestCh *l2,ev_SiteNumber *s2, unsigned short *chan_num2,
                      evTestCh *l3,ev_SiteNumber *s3, unsigned short *chan_num3,
                      evTestCh *l4,ev_SiteNumber *s4, unsigned short *chan_num4);
#endif /* TPA */

#include <evIterator.hxx>
#include <math.h>
#include <tester_struct.h>

#if TPA

#define EVr_AUTO_DEF_RANGE	15.0

void ev_AdcPreConnect(evTestCh test_pin, ev_RTLS_on_off state, evTestCh vi_chan);
void ev_AdcPostConnect(evTestCh test_pin, ev_RTLS_on_off state, evTestCh vi_chan);

void ev_AdcPreConnect(evTestCh test_pin, ev_RTLS_on_off state, evTestCh vi_chan)
{

    ev_VISettings vi_gate;
    vi_gate.Gate = ev_VISettings::GATE_ON;
    
    switch (state) {
           case RSEQ_SWAP_FROM:
	       // break before make with no delay
	       eve_disconnect_pin (test_pin, DCL_RELAY, 500e-6);
	       evWrite(PERLY, test_pin, EVr_CAL_RELAY_ON);       // connect pin channel to APIN matrix
	       evWrite(PERLY, test_pin, EVr_MEAS_RELAY_ON);      // connect Measure
	       ev_delay(2e-3);                                  	       
	       ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
	       ev_delay(500e-6);                                    
	       break;
	       
            case RSEQ_SWAP:
		// make before break with delay
		evWrite(PERLY, test_pin, EVr_CAL_RELAY_ON);      // connect pin channel to APIN matrix
		evWrite(PERLY, test_pin, EVr_MEAS_RELAY_ON);     // connect Measure
		ev_delay(2e-3);                                 
		ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
		ev_delay(500e-6);	   
		eve_disconnect_pin (test_pin, DCL_RELAY, 500e-6);
		break;

             case RSEQ: 
             case CONN:
		 evWrite(PERLY, test_pin, EVr_CAL_RELAY_ON);
		 evWrite(PERLY, test_pin, EVr_MEAS_RELAY_ON);     // connect Measure
		 ev_delay(2e-3);
		 ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
		 ev_delay(500e-6);                                    
		 break;
        }
}

void ev_AdcPostConnect(evTestCh test_pin, ev_RTLS_on_off state, evTestCh vi_chan)
{
    ev_VISettings vi_gate;
    vi_gate.Gate = ev_VISettings::GATE_OFF;
    switch (state) {
           case RSEQ_SWAP_FROM:
            // break before make with no delay
	       evWrite(PERLY, test_pin, EVr_MEAS_RELAY_OFF);      // Disconnect Measure
	       evWrite(PERLY, test_pin, EVr_CAL_RELAY_OFF);
	       ev_delay(500e-6);	       
	       ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
	       ev_delay(500e-6);                                    
	       eve_connect_pin (test_pin, DCL, 500e-6);
	       break;

            case RSEQ_SWAP:
            // make before break with delay
		eve_connect_pin (test_pin, DCL, 500e-6);
		ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
		ev_delay(500e-6);                                    
		evWrite(PERLY, test_pin, EVr_MEAS_RELAY_OFF);      // Disconnect Measure
		evWrite(PERLY, test_pin, EVr_CAL_RELAY_OFF);
		ev_delay(500e-6);
		break;

            case RSEQ:
            case DISCONN:
		ev_vi_action_execute(&vi_chan, 1, VI_SET, &vi_gate, NULL, FALSE);
		ev_delay(500e-6);                                    
		evWrite(PERLY, test_pin, EVr_MEAS_RELAY_OFF);      // Disconnect Measure
		evWrite(PERLY, test_pin, EVr_CAL_RELAY_OFF);
		ev_delay(500e-6);
		break;
    }
}

void EVe_VoltageAdc::
Execute()
{

    Region_Timer rt( "EVe_VoltageAdc::Execute -- MEASURE", __FILE__, __LINE__, this );

    float m_range = VRange;
    MAX_AVERAGE(Average);
    if ((Action == TEST) && (m_range == TR_AUTO_RANGE)) {
        ev_SiteIterator Iter(cxt -> ActiveSites);
        int first_site = Iter.Start ();
        m_range = EVr_TEST_RANGE(LoLimit.GetValue (first_site), HiLimit.GetValue (first_site));   // auto-range -> select according to limit value(s)
    }

    evTestCh cpmu_list[MAX_CPMU];
    unsigned short chan_num = 0;
    
    eve_GetCPMUs(PinDef, cpmu_list, &chan_num);

    // Must setup the Central PMU to force current, measure voltage
    ev_VISettings vis;
    vis.ForceMode = ev_VISettings::CURRENT;
    vis.ForceValue = 0.0;
    vis.ForceRange = 200e-6;

    ev_DPS_TM Range;
    float V_Range = EVr_AUTO_DEF_RANGE;
    if (m_range == TR_AUTO_RANGE) {
	vis.MeasRange = V_Range;
// 	vis.ClampMax = 15.99; //---->>>>>HELP
// 	vis.ClampMin = -15.99; //---->>>>>HELP
    }

    vis.ClampMax = m_range;
    vis.ClampMin = -m_range;
    
    vis.Bandwidth = ev_VISettings::LOW_BANDWIDTH;
    ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &vis, NULL, FALSE);

    evWrite(PERLY, PinDef, EVr_MEAS_RELAY_OFF);   // Disconnect all pins being tester first 
    ev_delay(500e-6);

    evTestCh      l1[MAX_TESTER_PINS_ARRAYSIZE],l2[MAX_TESTER_PINS_ARRAYSIZE], l3[MAX_TESTER_PINS_ARRAYSIZE], l4[MAX_TESTER_PINS_ARRAYSIZE]; 
    ev_SiteNumber s1[MAX_TESTER_PINS_ARRAYSIZE],s2[MAX_TESTER_PINS_ARRAYSIZE], s3[MAX_TESTER_PINS_ARRAYSIZE], s4[MAX_TESTER_PINS_ARRAYSIZE];
    unsigned short chan_num1=0,chan_num2=0,chan_num3=0,chan_num4=0;

    //get channel list and site list for each cage - 4 cages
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
    for(int i1=0,i2=0,i3=0,i4=0;i1<chan_num1||i2<chan_num2||i3<chan_num3||i4<chan_num4;){
        ch_num = 0;
        if(i1 < chan_num1) {
            evWrite(PECAL, l1[i1], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_AdcPreConnect(l1[i1], Unit_C, cpmu_list[ch_num]);
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l1[i1];
            site_list[ch_num] = s1[i1];
            ch_num++;
            i1++;
        }
        if(i2 < chan_num2) {
            evWrite(PECAL, l2[i2], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_AdcPreConnect(l2[i2], Unit_C, cpmu_list[ch_num]); 
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l2[i2];
            site_list[ch_num] = s2[i2];
            ch_num++;
            i2++;
        }
        if(i3 < chan_num3) {
            evWrite(PECAL, l3[i3], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_AdcPreConnect(l3[i3], Unit_C, cpmu_list[ch_num]);
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l3[i3];
            site_list[ch_num] = s3[i3];
            ch_num++;
            i3++;
        }
        if(i4 < chan_num4) {
            evWrite(PECAL, l4[i4], EVr_PMU_RELAY_ON);
            // perform any pre-measurement relay sequencing
            ev_AdcPreConnect(l4[i4], Unit_C, cpmu_list[ch_num]);
            vi_chan_list[ch_num] = cpmu_list[ch_num];
            test_chan_list[ch_num] = l4[i4];
            site_list[ch_num] = s4[i4]; 
            ch_num++;
            i4++;
        }
        if (F_SPECIFIED (Delay))
            meas.MeasDelay = Delay;

        meas.MeasRange = m_range;

        if(I_SPECIFIED(Average))
            meas.MeasAverage = Average;
        meas.MeasMode = ev_VISettings::VOLTAGE;
        ev_vi_action_execute(vi_chan_list, ch_num, VI_SET_AND_MEASURE, &meas, res);
        meas.Init();

        tr_float_t low_limit = 0.0;
        tr_float_t high_limit = 0.0;
        for(int i =0; i < ch_num; i++)
        {
	  if (tr_sp -> hwp_to_hw) 
	      MeasVal[test_chan_list[i]] = Measurement[site_list[i]] = res[i];
	  else
              MeasVal[test_chan_list[i]] = Measurement[site_list[i]] = EVe_simulated_user_result;

            // perform any post-measurement relay sequencing
            ev_AdcPostConnect(test_chan_list[i], Unit_C,vi_chan_list[i]);
        
            // perform limit checking and update boolean result return data
            ResultAttr[test_chan_list[i]] = TRUE;                          // default to PASS
            low_limit  = LoLimit.GetValue(site_list[i]);
            high_limit = HiLimit.GetValue(site_list[i]);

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
            
        TR_DEBUG4(EV_TEST_VOLTAGE_ADC, BIT_0,0, "site = %d, channel = %d, measured value = %f, result = %d",
                  site_list[i], (int)test_chan_list[i], res[i], Result[site_list[i]]);
        }
    }
}
#endif //ifdef TPA
