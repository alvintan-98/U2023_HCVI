//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_VoltagePs.cxx
// Created: Dec 15, 1994
// Description:
//
// History:
//    12-30-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     1-20-95  vas  Revised pin looping
//     2-03-95  vas  Code corrections
//     2-18-95  vas  Modified evWrite calls for float->reg conversion
//     2-28-95  vas  Modified evRead calls for reg->float conversion
//     5-22-95  JFA  Added support for Callbacks, and fixed trace problems.
//     7-2-95   JWY  Added ParamCheck
//    10-27-95  vas  Revised for D100 multiple TPAs
//    11-30-95  vas  Revised initialization of ETIC variables
//     6-13-96  vas  Revised Delta Series power up/down sequence
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//    04-08-97  RST  Added AutoProfiler.
//    01-09-98  vas  Compiler warnings cleanup (SPR LTXtr14591).
//    06-03-98  las  Add support for Fusion HF (WWs DPS board)
//    08-11-04  glm  Added validate functions

#include <etic/EVe_VoltagePs.hxx>
#include <etic/FX1_EVe_Utilities.hxx>
#include <math.h>
#include <FX1_tester_specific.hxx>
#include <rtts_macros.h>
#include <ev_TM_vi.hxx>

#ifdef TPA
#include <stdio.h>
#endif


// ETIC_DEFINITIONS(EVe_VoltagePs);

#if !TPA
boolean EVe_VoltagePs::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK() && Action==GET){
	if(BadParameter((reg_names)EVp_DPS_DEF,(int)PinDef,PinDef))
	    return(FALSE);
    }

    if(ETIC_NEED_PARAM_CHECK() && Action==SET){
	if(BadParameter((reg_names)EVp_DPS_DEF,(int)PinDef,PinDef) ||
	   BadParameter((reg_names)EVp_PWR_PIN_DEF,(int)PinDef,PinDef))
	    return(FALSE);

        if(BadParameter((reg_names)EVp_VCC,Vcc,PinDef) ||
           BadParameter((reg_names)EVp_ICC_MAX,I_Range,PinDef) ||
           BadParameter((reg_names)EVp_ICC_MAX,I_Limit,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C,(int)State,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef))
            return(FALSE);
    }

    return(TRUE);
}


#endif //!TPA

#if TPA

tr_error_codes_t eve_get_voltage_ps(EV_Pgid PinDef, ev_multi_float& Vcc, float& I_Range, float& I_Limit, ev_RTLS_on_off& State, float& Delay)
{

    tr_error_codes_t Result = EVe_NO_ERROR;
    ev_RTLS_on_off state;
    boolean first_vi = TRUE;

    evTestCh vi_chan_list[MAX_VI];//These two go together to keep track of which
    ev_SiteNumber vi_site_list[MAX_VI];//channel belongs to which site
    evTestCh vi_chan;
    int chan_num = 0;

    if (!EV_IsPin(PinDef))		// if PinDef is a pin_group
	if (!EV_ValidGroup(PinDef))	// if not valid group on this NO_TPA
	    Result = EVe_PG_NOT_ALLOC;

    //get list of enum channels
    TPAChannelIterator ChanLoop(PinDef, TRUE);
    while((vi_chan = ChanLoop.Next()) != TR_NULL_PIN) 
    {
        if ( ev_VI_TM::ValidVI(vi_chan) )
        {
            vi_chan_list[chan_num] = vi_chan;
            vi_site_list[chan_num] = ChanLoop.Site();
            chan_num++;
        }
    }
    if(chan_num)
    {

        ev_VISettings *vis = (ev_VISettings *)malloc(chan_num * sizeof(ev_VISettings));
        if(vis == NULL)
        {
            perror("malloc");
            exit(1); 
        }
	ev_MakeChannelArrayUnique(vi_chan_list, chan_num);
        int status = ev_vi_action_execute(vi_chan_list, chan_num, VI_GET_SETTINGS, vis, NULL);

        if(status == 0) //get ev_VISettings successfully
        {
            I_Range = vis[0].MeasRange; //first VI channel
            I_Limit = vis[0].ClampMax; //first VI channel

            for(int i = 0; i < chan_num; i++)
            {
                Vcc[vi_site_list[i]] = vis[i].ForceValue;

                if(I_Range != vis[i].MeasRange)
                    I_Range = (float)TR_MULTI_FLOAT;

                if(I_Limit != vis[i].ClampMax)
                    I_Limit = (float)TR_MULTI_FLOAT;

                if((vis[i].Gate == ev_VISettings::GATE_ON)&&
                   (vis[i].ConnectMode == ev_VISettings::REMOTE))
                    state = APPLY;
                else
                    state = REMOVE;

                if(first_vi)
                    State = state;
                else if(state != State)
                {
                    State = (ev_RTLS_on_off)TR_MULTI_INT; // multiple definitions
                    Result = EVe_MULTI_VALUES;
                }
                if(first_vi)
                    first_vi = FALSE;           
            } //for
        }//status
        else
        {
            Vcc     = (float)TR_NO_FLOAT;
            I_Range = (float)TR_NO_FLOAT;
            I_Limit = (float)TR_NO_FLOAT;
            State   = (ev_RTLS_on_off)TR_NO_INT;
        }

        free(vis);
   }//if(chan_num)


   boolean first_delay = TRUE;
   int32   vi_index;

   TPAChannelIterator Loop_inner(PinDef, TRUE);
   while ((vi_chan = Loop_inner.Next()) != TR_NULL_PIN) {
       vi_index = (int)vi_chan - ev_VI_TM::GetFirstOVIChan(); 
       if((vi_index >= 0) && (vi_index < MAX_DPS_ARRAYSIZE)){
           if (first_delay) {			// first time through
               Delay = ev_conf.GetDpsDelay(vi_index);
               first_delay = FALSE; 
           }
           else
               if (ev_conf.GetDpsDelay(vi_index) != Delay) {
                   Delay  = TR_MULTI_FLOAT; 	// multiple definitions
                   Result = EVe_MULTI_VALUES;
               }
       }
   }

    return(Result);
}

void EVe_VoltagePs::
Execute()
{

    
    evTestCh      vi_chan_list[MAX_VI];
    ev_SiteNumber vi_site_list[MAX_VI];
    evTestCh      vi_chan;
    int           chan_num = 0;

    TPADone = FALSE;
    if (Action == GET)
    {
            RTTS_TRACE6(TR_GET_VOLTAGE_PS,"EVe_VoltagePs::Execute-GET(%d, 0x%x, 0x%x, 0x%x, 0x%x, 0x%x)",
                        (int)PinDef, &Vcc, &I_Range, &I_Limit, &State, &Delay);

            Result = eve_get_voltage_ps(PinDef, Vcc, I_Range, I_Limit, State, Delay);

            RTTS_TRACE0(TR_VOLTAGE_PS,"EVe_VoltagePs::Execute-GET complete");

    }
    else if (Action == SET)
    {
	RTTS_TRACE6(TR_VOLTAGE_PS,"EVe_VoltagePs::Execute-SET(%d, %g, %g, %g, %d, %g)",
		    (int)PinDef, (float)Vcc, I_Range, I_Limit, State, Delay);

	tr_float_t delay = EVr_DELAY_VALUE(Delay, EVr_PS_VOLTAGE_DELAY);

        
        // boolean multiValue = FALSE;
        
        //get list of enum channels and sites associating to them
        TPAChannelIterator ChanLoop(PinDef, TRUE);
        while((vi_chan = ChanLoop.Next()) != TR_NULL_PIN) 
            if ( ev_VI_TM::ValidVI(vi_chan) )
            {
                vi_chan_list[chan_num] = vi_chan;
                vi_site_list[chan_num] = ChanLoop.Site();
                chan_num++;
            }
        if(chan_num)
        {
            ev_MakeChannelArrayUnique(vi_chan_list, chan_num);
            ev_VISettings *vis_read = (ev_VISettings *)malloc(chan_num * sizeof(ev_VISettings));
            if(vis_read == NULL)
                {
                perror("malloc");
                exit(1);
                }
            int sts = ev_vi_action_execute(vi_chan_list, chan_num, VI_GET_SETTINGS, vis_read, NULL, FALSE);

            if(sts == 0) //get settings successfuly
            {
                boolean need_post_relay_delay = FALSE;
                for(int i = 0; i < chan_num; i++)
                {
                    ev_VISettings vis1;
                    if(Vcc.GetState() != ev_multi_float::GT_NO_CHANGE)
                    {    
                        vis1.ForceMode  = ev_VISettings::VOLTAGE;
                        vis1.ForceValue = Vcc[vi_site_list[i]];
                    }    
                    if ((State != REMOVE) && F_SPECIFIED(I_Range))
                    {
                        vis1.MeasMode = ev_VISettings::CURRENT;
                        vis1.MeasRange = I_Range;
                    }
                    if (F_SPECIFIED(I_Limit))
                    {
                        vis1.ClampMax = I_Limit;
                        vis1.ClampMin = -I_Limit;
                    }
                    if(State == REMOVE)
                    {
                        if((vis_read[i].Gate == ev_VISettings::GATE_OFF) && (vis_read[i].ConnectMode == ev_VISettings::DISCONNECTED))
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis1, NULL, FALSE);
                        else if((vis_read[i].Gate == ev_VISettings::GATE_OFF) && (vis_read[i].ConnectMode != ev_VISettings::DISCONNECTED))
                        {
                            ev_VISettings vis_disc;
                            vis_disc.ConnectMode = ev_VISettings::DISCONNECTED;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_disc, NULL, FALSE); //disconnect
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis1, NULL, FALSE);
                            need_post_relay_delay = TRUE;
                        }
                        else if((vis_read[i].Gate == ev_VISettings::GATE_ON) && (vis_read[i].ConnectMode == ev_VISettings::DISCONNECTED))
                        {
                            ev_VISettings vis_gate;
                            vis_gate.Gate = ev_VISettings::GATE_OFF;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis1, NULL, FALSE); 
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_gate, NULL, FALSE); //gate off
                        }
                        else if((vis_read[i].Gate == ev_VISettings::GATE_ON) && (vis_read[i].ConnectMode != ev_VISettings::DISCONNECTED))
                        {
                            ev_VISettings vis_gate, vis_disc;
                  
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis1, NULL, FALSE);
                            vis_gate.Gate = ev_VISettings::GATE_OFF;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_gate, NULL, FALSE); 
                            vis_disc.ConnectMode = ev_VISettings::DISCONNECTED;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_disc, NULL, FALSE);
                            need_post_relay_delay = TRUE;
                        }
                    }
                    else if (State == APPLY)
                    {
                        if((vis_read[i].Gate == ev_VISettings::GATE_OFF) && (vis_read[i].ConnectMode == ev_VISettings::DISCONNECTED))
                        {
                            ev_VISettings vis_gate, vis_con;
                  
                            vis_con.ConnectMode = ev_VISettings::REMOTE;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_con, NULL, FALSE); //connect
                            ev_delay(1e-3);
                            vis_gate.Gate = ev_VISettings::GATE_ON;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_gate, NULL, FALSE); //gate on
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis1, NULL, FALSE);
                        }
                        else if((vis_read[i].Gate == ev_VISettings::GATE_OFF) && (vis_read[i].ConnectMode != ev_VISettings::DISCONNECTED))
                        {
                            ev_VISettings vis_gate;
                            vis_gate.Gate = ev_VISettings::GATE_ON;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_gate, NULL, FALSE); //gate on
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis1, NULL, FALSE);     
                        }
                        else if((vis_read[i].Gate == ev_VISettings::GATE_ON) && (vis_read[i].ConnectMode == ev_VISettings::DISCONNECTED))
                        {
                            ev_VISettings vis_gate,vis_con;
                  
                            vis_gate.Gate = ev_VISettings::GATE_OFF;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_gate, NULL, FALSE); //gate off
                            vis_con.ConnectMode = ev_VISettings::REMOTE;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_con, NULL, FALSE);  //connect
                            ev_delay(1e-3);
                            vis_gate.Gate = ev_VISettings::GATE_ON;
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis_gate, NULL, FALSE); //gate on
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis1, NULL, FALSE); 
                        }
                        else if((vis_read[i].Gate == ev_VISettings::GATE_ON) && (vis_read[i].ConnectMode != ev_VISettings::DISCONNECTED))
                            ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis1, NULL, FALSE);    
                    } 
		    else
			ev_vi_action_execute(&vi_chan_list[i], 1, VI_SET, &vis1, NULL, FALSE);
                } //for
                if(need_post_relay_delay)
			ev_delay(1e-3); 
            }//sts

            free(vis_read);
        }//chan_num
        ev_delay(delay);

        if (F_SPECIFIED(delay)) {
	  // save DPS delay values
	    TPAChannelIterator Loop(PinDef, TRUE);
	    while((vi_chan = Loop.Next()) != TR_NULL_PIN) {
		int vi_offset = (int)vi_chan - ev_VI_TM::GetFirstOVIChan(); 
		if ((vi_offset >= 0) && (vi_offset < MAX_DPS_ARRAYSIZE))
		    ev_conf.SetDpsDelay(vi_offset, delay);		// save delay value for reading
	    }
	}

	RTTS_TRACE0(TR_VOLTAGE_PS,"EVe_VoltagePs::Execute-SET complete");
    } //action == SET
    else if(Action == CAD_SET)
    {
        TPAChannelIterator ChanLoop(PinDef, TRUE);
        while((vi_chan = ChanLoop.Next()) != TR_NULL_PIN) 
            if ( ev_VI_TM::ValidVI(vi_chan) )
            {
                vi_chan_list[chan_num] = vi_chan;
                vi_site_list[chan_num] = ChanLoop.Site();
                chan_num++;
            }
        if(chan_num)
        {
            ev_VISettings *vis = (ev_VISettings *)malloc(chan_num * sizeof(ev_VISettings));
            if(vis == NULL)
            {
                perror("malloc");
                exit(1);
            }
            for(int i = 0; i < chan_num; i++)
            {
                vis[i].Init();
                vis[i].ForceMode  = ev_VISettings::VOLTAGE;
                vis[i].ForceValue = Vcc[vi_site_list[i]];
                if(F_SPECIFIED(Force_Vrange))
                    vis[i].ForceRange = Force_Vrange;
                if (F_SPECIFIED(Meas_Irange)) 
                {
                    vis[i].MeasMode  = ev_VISettings::CURRENT;
                    vis[i].MeasRange = Meas_Irange;
                } 
                if(F_SPECIFIED(Clamp_Imax) && F_SPECIFIED(Clamp_Imin))
                {
                    
                    vis[i].ClampMax = Clamp_Imax;
                    vis[i].ClampMin = Clamp_Imin;
                }
            }//for
            	ev_MakeChannelArrayUnique(vi_chan_list, chan_num);
		ev_vi_action_execute(vi_chan_list, chan_num, VI_MULTI_SET, vis, NULL, FALSE);//ship everything to EVTC
            free(vis);
        }
    }
    else if(Action == CONNECT_REMOTE || Action == CONNECT_LOCAL
            || Action == DISCONNECT || Action == GATE_ON || Action == GATE_OFF)
    {
        TPAChannelIterator ChanLoop(PinDef, TRUE);
        while((vi_chan = ChanLoop.Next()) != TR_NULL_PIN) 
            if ( ev_VI_TM::ValidVI(vi_chan) )
            {
                vi_chan_list[chan_num] = vi_chan;
                chan_num++;
            }
        if(chan_num)
        {
            ev_VISettings vis;
            if(Action == CONNECT_REMOTE)
                vis.ConnectMode = ev_VISettings::REMOTE;
            else if(Action == CONNECT_LOCAL)
                vis.ConnectMode = ev_VISettings::LOCAL;
            else if(Action == DISCONNECT)
                vis.ConnectMode = ev_VISettings::DISCONNECTED;
            else if(Action == GATE_ON)
                vis.Gate = ev_VISettings::GATE_ON;
            else if(Action == GATE_OFF)
                vis.Gate = ev_VISettings::GATE_OFF;

	    ev_MakeChannelArrayUnique(vi_chan_list, chan_num);
	    ev_vi_action_execute(vi_chan_list, chan_num, VI_SET, &vis, NULL, FALSE);//ship everything to EVTC
        }
    }
    else if(Action == CAD_MEASURE)
    {
        TPAChannelIterator ChanLoop(PinDef, TRUE);
        while((vi_chan = ChanLoop.Next()) != TR_NULL_PIN) 
            if ( ev_VI_TM::ValidVI(vi_chan) )
            {
                vi_chan_list[chan_num] = vi_chan;
                vi_site_list[chan_num] = ChanLoop.Site();
                chan_num++;
            }
        if(chan_num)
        {
            float *meas = (float *)malloc(chan_num * sizeof(float));
            if(meas == NULL)
            {
                perror("malloc");
                exit(1);
            }
            ev_VISettings vis; 
            vis.MeasMode = ev_VISettings::VOLTAGE;
            if(I_SPECIFIED(Average))
                vis.MeasAverage = Average; 
            if(F_SPECIFIED(Delay))
                vis.MeasPeriod = Delay;     
                        	ev_MakeChannelArrayUnique(vi_chan_list, chan_num);
				ev_vi_action_execute(vi_chan_list, chan_num, VI_SET_AND_MEASURE, &vis, meas, TRUE);
        
            for (int i = 0; i < chan_num; i++)
	      if (tr_sp -> hwp_to_hw)                     
                Vcc[vi_site_list[i]] = meas[i];
	      else
                Vcc[vi_site_list[i]] = 1.0;

                free(meas);
        }
    }
    // clear the run flag
    TPADone = TRUE;
}
#endif  // TPA
