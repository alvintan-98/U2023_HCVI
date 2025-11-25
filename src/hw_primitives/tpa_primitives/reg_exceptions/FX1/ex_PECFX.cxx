//**************************************************************************************
//      Copyright (C) LTX 2001. All rights reserved.
//
//      Module:  ex_PECFX.cxx
//
//      Created: 
//
//      Purpose: Register read/write exception handling routines for the PECFX board.
//               Tester configuration specific register read/write routine setup. The
//               proper register read/write routines are determined according to the
//               tester hardware configuration and are stored in the global register
//               read/write routine address tables of evReg (class RegHandler).
//
//      Limitations & Side effects:
//
//      Coding and Maintenance Information:
//
//      History:
//         2009/05/13  -mpb-  SPR 125410 - Add exception for SETUP.
//         
//         
//**************************************************************************************

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <reg_exceptions.h>

static boolean IsPerlyDiagBitSet[MAX_TESTER_PINS_ARRAYSIZE];

#define MAX_PECHV_PINS 512

enum ev_PPMU_DCL_Active_Flags {
      ev_PPMU_DCL_INACTIVE    = 0x0,
      ev_PPMU_IS_ACTIVE       = 0x1,
      ev_DCL_IS_ACTIVE        = 0x2,
      ev_PPMU_DCL_BOTH_ACTIVE = ev_PPMU_IS_ACTIVE | ev_DCL_IS_ACTIVE
  };

enum ev_Instrument_Status_Flags {
    ev_NONE_CONNECTED = 0x0,
    ev_PPMU_ENABLED   = 0x1,
    ev_PPMU_CONNECTED = 0x2,    // this bit doesn't actually get set in ActiveInstrument, it's used to build the value for PEPINFUN
    ev_DCL_CONNECTED  = 0x4,
    ev_PPMU_RELAY_CLOSED = 0x8,
    ev_MEAS_RELAY_CLOSED = 0x10
};

class ev_PpmuCachePin {

 public:
    ev_PpmuCachePin( ) : TesterChannel(-1),IsPpmuHiZ(false), evActiveInstrument(ev_DCL_IS_ACTIVE), 
                         DCLCR_Dirty_BIT_Flag(0), PPMUCR_Dirty_BIT_Flag(0), evInstrumentState(ev_NONE_CONNECTED) { };
    ~ev_PpmuCachePin( ) { };

    void  write_DCLCR_Cache (int32 value) {
	// If DCL is active then send the values to the hardware.
	if(evActiveInstrument & ev_DCL_IS_ACTIVE) {
	    tr_write(DCLCR, TesterChannel, value); 
	}
	else { // in all other cases cache the values 
	    if(value & (BIT_27 | BIT_3)) {                                                
		if(value & BIT_27) {  // if Termination clamp disable - bit is inverted
		    DCLCR_Dirty_BIT_Flag |= BIT_27;
		    if(value & BIT_26)
			DCLCR_Cache |= BIT_26;
		    else
			DCLCR_Cache &= ~BIT_26;
		}
		
		if(value & BIT_3) { // If Load disable
		    DCLCR_Dirty_BIT_Flag |= BIT_3;
		    if(value & BIT_2)
			DCLCR_Cache |= BIT_2;
		    else
			DCLCR_Cache &= ~BIT_2;
		}
	    }
	    tr_write(DCLCR, TesterChannel, (value & ~(BIT_27 | BIT_3))); // write the remaining bits
	}
    };

    void  write_DCLCR_Cache_SS (int32 value) {
	// If DCL is active then send the values to the hardware.
	if(evActiveInstrument & ev_DCL_IS_ACTIVE) {
	    tr_write_SS(DCLCR, TesterChannel, value); 
	}
	else { // in all other cases cache the values 
	    if(value & (BIT_27 | BIT_3)) {                                                
		if(value & BIT_27) {  // if Termination clamp disable - bit is inverted
		    DCLCR_Dirty_BIT_Flag |= BIT_27;
		    if(value & BIT_26)
			DCLCR_Cache |= BIT_26;
		    else
			DCLCR_Cache &= ~BIT_26;
		}
		
		if(value & BIT_3) { // If Load disable
		    DCLCR_Dirty_BIT_Flag |= BIT_3;
		    if(value & BIT_2)
			DCLCR_Cache |= BIT_2;
		    else
			DCLCR_Cache &= ~BIT_2;
		}
	    }
	    tr_write_SS(DCLCR, TesterChannel, (value & ~(BIT_27 | BIT_3))); // write the remaining bits
	}
    };

    int32 read_DCLCR_Cache () {
	int value = 0;
	if (evActiveInstrument & ev_DCL_IS_ACTIVE)
	    value = tr_read (DCLCR, TesterChannel);
	else {
	    value = tr_read (DCLCR, TesterChannel);
	    value &= 0x000FF000; // mask BIT_26 and BIT_2 values
	    value |= DCLCR_Cache ;
	}
	return value;
    };

    void  write_PPMUCR_Cache  (int32 value) {
	// When PPMU is not active and DCL is active, then cache PPMUCR bits
	// in all other cases write the value to the hardware, the assumption
        // here is that the user is trying to Gate On (PPMUCR BIT_4)  the PPMU 
	// and Enable (PERLY BIT_6) it  as well.
	if(evActiveInstrument & ev_PPMU_IS_ACTIVE) {
	    if(value & BIT_5) {
		if(value & BIT_4) {  // PPMU driver on		    
		    IsPpmuHiZ = false;  // PPMU is not in HiZ, the driver is enabled
		    SetInstrumentStatePin(ev_PPMU_ENABLED);
		}
		else { // the PPMU is in HiZ
		    IsPpmuHiZ = true;    // PPMU is in HiZ
// 		    evActiveInstrument = ev_DCL_IS_ACTIVE; // Since the PPMU is active and the HiZ bit is set, make the DCL foreground
		    ReSetInstrumentStatePin(ev_PPMU_ENABLED);
		}
	    }
	    tr_write (PPMUCR, TesterChannel, value);
	}
	else {
	    if(value & BIT_5) {
		PPMUCR_Dirty_BIT_Flag |= BIT_5; // Set the PPMU dirty bit flag
		
		if(value & BIT_4) {  // PPMU driver on		    
		    PPMUCR_Cache |= EVr_PPMU_MASK;
		    IsPpmuHiZ = false;
// 		    evActiveInstrument = ev_PPMU_IS_ACTIVE;
		    SetInstrumentStatePin(ev_PPMU_ENABLED);
		}
		else { // the PPMU is in HiZ
		    PPMUCR_Cache &= ~EVr_PPMU_MASK;
		    IsPpmuHiZ = true;
// 		    if(evInstrumentState & ev_DCL_CONNECTED)
// 		    evActiveInstrument = ev_DCL_IS_ACTIVE; // Put DCL in foreground
		    ReSetInstrumentStatePin(ev_PPMU_ENABLED);
		}
	    }
	    tr_write (PPMUCR, TesterChannel, (value & ~BIT_5)); // write the remaining values
	}
    };

    void  write_PPMUCR_Cache_SS (int32 value) {
	// When PPMU is not active and DCL is active, then cache PPMUCR bits
	// in all other cases write the value to the hardware, the assumption
        // here is that the user is trying to Gate On (PPMUCR BIT_4)  the PPMU 
	// and Enable (PERLY BIT_6) it  as well.
	if(evActiveInstrument & ev_PPMU_IS_ACTIVE) {
	    if(value & BIT_5) {
		if(value & BIT_4) {  // PPMU driver on		    
		    IsPpmuHiZ = false;  // PPMU is not in HiZ, the driver is enabled
// 		    evActiveInstrument = ev_PPMU_IS_ACTIVE; // Put DCL in background
		    SetInstrumentStatePin(ev_PPMU_ENABLED);
		}
		else { // the PPMU is in HiZ
		    IsPpmuHiZ = true;    // PPMU is in HiZ
// 		    evActiveInstrument = ev_DCL_IS_ACTIVE; // Since the PPMUU is active and the HiZ bit is set, make the DCL foreground
		    ReSetInstrumentStatePin(ev_PPMU_ENABLED);
		}
	    }  
	    tr_write_SS(PPMUCR, TesterChannel, value);
	}
	else {
	    if(value & BIT_5) {
		PPMUCR_Dirty_BIT_Flag |= BIT_5; // Set the PPMU dirty bit flag
		
		if(value & BIT_4) {  // PPMU driver on		    
		    PPMUCR_Cache |= EVr_PPMU_MASK;
		    IsPpmuHiZ = false;
// 		    evActiveInstrument = ev_PPMU_IS_ACTIVE;
		    SetInstrumentStatePin(ev_PPMU_ENABLED);
		}
		else { // the PPMU is in HiZ
		    PPMUCR_Cache &= ~EVr_PPMU_MASK;
		    IsPpmuHiZ = true;
// 		    evActiveInstrument = ev_DCL_IS_ACTIVE; // Put DCL in foreground
		    ReSetInstrumentStatePin(ev_PPMU_ENABLED);
		}
	    }
	    tr_write_SS(PPMUCR, TesterChannel, (value & ~BIT_5)); // write the remaining values
	}
    };

    int32 read_PPMUCR_Cache () {
	int value = 0;
	if (evActiveInstrument & ev_PPMU_IS_ACTIVE)
	    value = tr_read(PPMUCR, TesterChannel);
	else{
	    value =  tr_read(PPMUCR, TesterChannel);
	    value &= 0x0000FFC3;        // mask out BIT_4
	    value |=  PPMUCR_Cache;
	}

	return value;
    };

    void  write_PERLY_Cache  (int32 value) {
	// if PPMU enable and Meas relay ON, PPMU is in foreground. Also for DCRef pins PPMU is the foreground instrument
	value = value;

	if(evInstrumentState & ev_DCL_CONNECTED) {
	    if(((evInstrumentState & ev_PPMU_ENABLED) && (evInstrumentState & ev_PPMU_RELAY_CLOSED) && (evInstrumentState & ev_MEAS_RELAY_CLOSED)) || 
               (cxt->used_dc_ref_tch[TesterChannel]))	    
		evActiveInstrument = ev_PPMU_IS_ACTIVE; //  PPMU is in foreground.
	    else
		evActiveInstrument = ev_DCL_IS_ACTIVE;
	}
	else { 
	    if((evInstrumentState & ev_PPMU_ENABLED) && (evInstrumentState & ev_PPMU_RELAY_CLOSED) && (evInstrumentState & ev_MEAS_RELAY_CLOSED))
		evActiveInstrument = ev_PPMU_IS_ACTIVE; //  PPMU is in foreground.
	    else
		evActiveInstrument = ev_PPMU_DCL_INACTIVE;
	}

	int32 channel = GetTesterChannel();

	if(ev_conf.GetFXBoardChanMap (channel) == EVb_PECFXHV){
	    if(evActiveInstrument & ev_PPMU_IS_ACTIVE) {
		tr_write (PPMUCR, TesterChannel, (PPMUCR_Dirty_BIT_Flag | PPMUCR_Cache));
		tr_write (PERLY, TesterChannel, EVr_PPMU_RELAY_ON); // enable the PPMU
		PPMUCR_Dirty_BIT_Flag = 0;		// need to reset dirty
		PPMUCR_Cache =0;
	    }
	    
	    if(evActiveInstrument & ev_DCL_IS_ACTIVE) {
		tr_write (PPMUCR, TesterChannel, EVr_PPMU_DISABLE); // Put PPMU in Hi-Z mode/enabling Driver
		tr_write (PERLY, TesterChannel, EVr_PPMU_RELAY_OFF);
		tr_write (DCLCR, TesterChannel, (DCLCR_Dirty_BIT_Flag | DCLCR_Cache));
		DCLCR_Dirty_BIT_Flag = 0;		// need to reset dirty
	    DCLCR_Cache = 0;                    // reset the DCLCR cache for the next write
	    }
	}
    };

    void  write_PERLY_Cache_SS  (int32 /*value*/) {
	if (evInstrumentState & ev_DCL_CONNECTED) {
	    if((evInstrumentState & ev_PPMU_ENABLED) && (evInstrumentState & ev_PPMU_RELAY_CLOSED) && (evInstrumentState & ev_MEAS_RELAY_CLOSED))
		evActiveInstrument = ev_PPMU_IS_ACTIVE; //  PPMU is in foreground.
	    else
		evActiveInstrument = ev_DCL_IS_ACTIVE;
	}
	else { 
	    if((evInstrumentState & ev_PPMU_ENABLED) && (evInstrumentState & ev_PPMU_RELAY_CLOSED) && (evInstrumentState & ev_MEAS_RELAY_CLOSED))
		evActiveInstrument = ev_PPMU_IS_ACTIVE; //  PPMU is in foreground.
	    else
		evActiveInstrument = ev_DCL_IS_ACTIVE;
	}

	int32 channel = GetTesterChannel();

	if(ev_conf.GetFXBoardChanMap (channel) == EVb_PECFXHV){
	    if(evActiveInstrument & ev_PPMU_IS_ACTIVE) {
		tr_write_SS (PPMUCR, TesterChannel, (PPMUCR_Dirty_BIT_Flag | PPMUCR_Cache));
		tr_write_SS (PERLY, TesterChannel, EVr_PPMU_RELAY_ON); // enable the PPMU
		PPMUCR_Dirty_BIT_Flag = 0;		// need to reset dirty
		PPMUCR_Cache =0;
	    }
	    
	    if(evActiveInstrument & ev_DCL_IS_ACTIVE) {
		tr_write_SS (PPMUCR, TesterChannel, EVr_PPMU_DISABLE); // Put PPMU in Hi-Z mode/enabling Driver
		tr_write_SS (PERLY, TesterChannel, EVr_PPMU_RELAY_OFF);
		tr_write_SS (DCLCR, TesterChannel, (DCLCR_Dirty_BIT_Flag | DCLCR_Cache));
		DCLCR_Dirty_BIT_Flag = 0;		// need to reset dirty
		DCLCR_Cache = 0;                    // reset the DCLCR cache for the next write
	    }
	}
    };

    void  Reset() {
	DCLCR_Dirty_BIT_Flag = 0;		// need to reset dirty
	DCLCR_Cache = 0x4000000;                // all bits except BIT_26 are reset to 0 by PURST and PCLR
	PPMUCR_Dirty_BIT_Flag = 0;		// need to reset dirty
	PPMUCR_Cache = 0;                       // reset the PPMUCR cache for the next write
    };

    int32 Get_DCLCR_Dirty_BIT_Flag () {
	return DCLCR_Dirty_BIT_Flag;
    };

    int32 Get_PPMUCR_Dirty_BIT_Flag () {
	return PPMUCR_Dirty_BIT_Flag;
    };
    
    void SetTesterChannel (int channel) {
	if ((channel >= 0) && (channel < MAX_TESTER_PINS)) 
	    TesterChannel = channel;
    };
    
    int32 GetTesterChannel () {
	return ((TesterChannel >= 0) ? TesterChannel : -1);
    };

    int32 GetActiveInstrument() {
	
	int32 active = ev_PPMU_DCL_INACTIVE;
	int32 state = evInstrumentState & (ev_PPMU_ENABLED | ev_DCL_CONNECTED);
        if ((evInstrumentState & ev_PPMU_RELAY_CLOSED) && (evInstrumentState & ev_MEAS_RELAY_CLOSED))
            state |= ev_PPMU_CONNECTED;

	if ((TesterChannel >= 0) && ((ev_conf.GetFXBoardChanMap (TesterChannel) == EVb_PECFXHV) || (ev_conf.GetFXBoardChanMap (TesterChannel) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap (TesterChannel) == EVb_PECFX2))) {
	    if ((evInstrumentState & (ev_PPMU_ENABLED | ev_PPMU_RELAY_CLOSED | ev_MEAS_RELAY_CLOSED)) == 
                (ev_PPMU_ENABLED | ev_PPMU_RELAY_CLOSED | ev_MEAS_RELAY_CLOSED))
		active = ev_PPMU_IS_ACTIVE;
	    else if (evInstrumentState & ev_DCL_CONNECTED)
		active = ev_DCL_IS_ACTIVE;
	}

	return (active | (state << 4));
    };

    void SetInstrumentStatePin (int32 state) {
	evInstrumentState |= state;
    };

    void ReSetInstrumentStatePin (int32 state) {
	evInstrumentState &= ~state;
    };

 private:
    ev_PpmuCachePin(const ev_PpmuCachePin &);
    ev_PpmuCachePin &operator= ( const ev_PpmuCachePin Pin);

    int32 TesterChannel;
    bool  IsPpmuHiZ;              // if PPMU is in HiZ mode
    int32 evActiveInstrument;     // If PPMU or DCL is active instrument
    int32 DCLCR_Dirty_BIT_Flag;   // Stores BITs of DCLCR that are set, it flags off write protect bits of the DCLCR register
    int32 PPMUCR_Dirty_BIT_Flag;  // Stores BITs of PPMUCR that are set, it flags off write protect bits of the PMUCR register
    int32 DCLCR_Cache;            // Stores the relevant bits - the bits that matter for the mode switch in DCLCR register.
    int32 PPMUCR_Cache;           // Stores the relevant bits - the bits that matter for the mode switch in PPMUCR register.
    int32 evInstrumentState;      // if PPMU/DCL  is connected or PPMU is enabled. 
};

class ev_PpmuCache {

 public:
    ev_PpmuCache( ) {};
    ~ev_PpmuCache( ) {};
    
    void  write_DCLCR (int32 instance, int32 value) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    PpmuCachePinArr[instance].write_DCLCR_Cache(value);
	}
    };

    void  write_DCLCR_SS (int32 instance, int32 value) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    PpmuCachePinArr[instance].write_DCLCR_Cache_SS(value);
	}
    };

    int32 read_DCLCR (int32 instance) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    return  PpmuCachePinArr[instance].read_DCLCR_Cache( );
	}
	return 0;
    };

    void  write_PPMUCR (int32 instance,int32 value) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    PpmuCachePinArr[instance].write_PPMUCR_Cache(value);
	}
    };

    void  write_PPMUCR_SS (int32 instance,int32 value) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    PpmuCachePinArr[instance].write_PPMUCR_Cache_SS(value);
	}
    };

    int32 read_PPMUCR (int32 instance) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    return ( PpmuCachePinArr[instance].read_PPMUCR_Cache( ) );
	}
	return 0;
    };

    void  write_PERLY (int32 instance, int32 value) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    PpmuCachePinArr[instance].write_PERLY_Cache(value);
	}
    };

    void  write_PERLY_SS (int32 instance, int32 value) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    PpmuCachePinArr[instance].write_PERLY_Cache_SS(value);
	}
    };

    void  Reset (){
	for (int ii = 0; ii < MAX_TESTER_PINS; ii++) {
	    PpmuCachePinArr[ii].Reset();
	}
    };
    
    void SetConfig ( ) {
	for (int ii = 0; ii < MAX_TESTER_PINS; ii++) {
	    if((ev_conf.GetFXBoardChanMap (ii) == EVb_PECFXHV) || (ev_conf.GetFXBoardChanMap (ii) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap (ii) == EVb_PECFX2))
		PpmuCachePinArr[ii].SetTesterChannel(ii);
	    else 
		PpmuCachePinArr[ii].SetTesterChannel(-1);
	}
    };

    int32 GetTesterChannel (int32 instance) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0)
	    return instance;
	return -1;
    }; 

    int32 GetActiveInstrument(int32 channel) {
	return PpmuCachePinArr[channel].GetActiveInstrument( );
    };

    void SetInstrumentState(int32 instance, int32 state) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    PpmuCachePinArr[instance].SetInstrumentStatePin(state);
	}
    };
    void SetInstrumentStateAP(int32 state) {
	int npins = ev_conf.GetMaxDigitalPins();
	for (int ii = 0; ii < npins; ii++)
	    if (PpmuCachePinArr[ii].GetTesterChannel() >= 0)
	    	PpmuCachePinArr[ii].SetInstrumentStatePin(state);
    };

    void ReSetInstrumentState(int32 instance, int32 state) {
	if(PpmuCachePinArr[instance].GetTesterChannel() >= 0) {
	    PpmuCachePinArr[instance].ReSetInstrumentStatePin(state);
	}
    };
    void ReSetInstrumentStateAP(int32 state) {
	int npins = ev_conf.GetMaxDigitalPins();
	for (int ii = 0; ii < npins; ii++)
	    if (PpmuCachePinArr[ii].GetTesterChannel() >= 0)
	    	PpmuCachePinArr[ii].ReSetInstrumentStatePin(state);
    };

 private:
    ev_PpmuCachePin PpmuCachePinArr[MAX_TESTER_PINS_ARRAYSIZE];
};

static ev_PpmuCache ev_StateMachineCache;

void ev_PPMU_Cache_Reset() {
    ev_StateMachineCache.Reset();
}

void ev_PPMU_Cache_Config() {
    ev_StateMachineCache.SetConfig();
}

int32  ev_GetActiveInstrument(int32 channel) {
    return ev_StateMachineCache.GetActiveInstrument(channel);
}

/* ***************************************************************************** */

void wr_PERLY (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPERLY(instance, value);

    if ((ev_conf.GetFXBoardChanMap(instance) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap(instance) == EVb_PECFX2)|| (ev_conf.GetFXBoardChanMap(instance) == EVb_PECFXHV)) {
       if (ev_conf.GetFXBoardChanMap(instance) == EVb_PECFXHV)
	    tr_write(DCLCR, instance, (cxt -> GetAttenuatorRlyOnFlag (instance)) ? 0x30000000 : 0x20000000);

       if ((value & (BIT_1 | BIT_3 | BIT_5 | BIT_7)) && (instance >= 0) && (instance < MAX_TESTER_PINS_ARRAYSIZE)) {
	  ev_conf.QueueFirmwarePoll(instance);

	  if (value & BIT_1) {
	     if (value & BIT_0)
		ev_StateMachineCache.SetInstrumentState(instance, ev_DCL_CONNECTED);
	     else
		ev_StateMachineCache.ReSetInstrumentState(instance, ev_DCL_CONNECTED);
	  }

          if (value & BIT_7)
          {
              if (value & BIT_6)
		  ev_StateMachineCache.SetInstrumentState(instance, ev_PPMU_RELAY_CLOSED);
              else
                  ev_StateMachineCache.ReSetInstrumentState(instance, ev_PPMU_RELAY_CLOSED);
          }
          if (value & BIT_3)
          {
              if (value & BIT_2)
                   ev_StateMachineCache.SetInstrumentState(instance, ev_MEAS_RELAY_CLOSED);
               else
                   ev_StateMachineCache.ReSetInstrumentState(instance, ev_MEAS_RELAY_CLOSED);
          }
       }
    }
    tr_write(reg, instance, value);
}

void wr_PERLY_SS (reg_names reg, int32 instance, int32 value)
{
	// PERLY can be put into a PinState object which will appear in a StoredState. Since the firmware
	// busy poll can be fired we need to insure the the wr_PERLY is called.
    ev_SS_Exception(reg, instance, value);
}

inline void wr_PERLY_AP_body(int32 value)
{
    int32 t_pin = 0;
    int max_bds = ev_conf.GetMaxDigitalPins() / PINS_PER_PE;
    for (int32 bds =0; bds < max_bds; bds++) {
	int bdchan = bds * PINS_PER_PE;
	if ((ev_conf.GetFXBoardChanMap(bdchan) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap(bdchan) == EVb_PECFX2)|| (ev_conf.GetFXBoardChanMap(bdchan) == EVb_PECFXHV)) {
	   if (value & BIT_1) {
	      if (value & BIT_0)
		 ev_StateMachineCache.SetInstrumentStateAP(ev_DCL_CONNECTED);
	      else
		 ev_StateMachineCache.ReSetInstrumentStateAP(ev_DCL_CONNECTED);		
	   }

           if (value & BIT_7)
           {
               if (value & BIT_6)
                   ev_StateMachineCache.SetInstrumentStateAP(ev_PPMU_RELAY_CLOSED);
               else
                   ev_StateMachineCache.ReSetInstrumentStateAP(ev_PPMU_RELAY_CLOSED);
           }
           if (value & BIT_3)
           {
               if (value & BIT_2)
                   ev_StateMachineCache.SetInstrumentStateAP(ev_MEAS_RELAY_CLOSED);
               else
                   ev_StateMachineCache.ReSetInstrumentStateAP(ev_MEAS_RELAY_CLOSED);
           }

	   if (ev_conf.GetFXBoardChanMap(t_pin) == EVb_PECFXHV) {
	    	for (int ii = 0; ii < PINS_PER_PE; ii++) {
	    	    t_pin = ii + bdchan;
		    tr_write(DCLCR, t_pin, (cxt -> GetAttenuatorRlyOnFlag (t_pin)) ? 0x30000000 : 0x20000000);
	    	}
	    }
	}
    }
    if (value & (BIT_1 | BIT_3 | BIT_5 | BIT_7))
    	ev_conf.QueueFirmwarePoll(0, TRUE);
    ev_conf.SetCachedPERLY (0, value);
}

void wr_PERLY_AP (reg_names reg, int32 /*instance*/, int32 value )
{
    wr_PERLY_AP_body (value);
    tr_write (reg, 0, value);
}

void wr_PERLY_AP_SS (reg_names reg, int32 /*instance*/, int32 value ) 
{
    wr_PERLY_AP_body (value);
    tr_write_SS (reg, 0, value);
}

void config_PERLY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PERLY;
    wset[EVr_AllPinWriteReg] = wr_PERLY_AP;
    wset[EVr_StoredStateReg] = wr_PERLY_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PERLY_AP_SS;
    evReg.Configure (reg, tr_read, wset);
}

/* ***************************************************************************** */

void wr_StandardFWPoll (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SyncToFirmware();
    tr_write(reg, instance, value);
}

void wr_StandardFWPoll_SS (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SyncToFirmware();
    tr_write_SS(reg, instance, value);
}

void wr_StandardDACPoll (reg_names reg, int32 instance, int32 value)
{
    ev_conf.QueueDACPoll(instance);
    tr_write(reg, instance, value);
}

void wr_StandardDACPoll_SS (reg_names reg, int32 instance, int32 value)
{
    ev_conf.QueueDACPoll(instance);
    tr_write_SS(reg, instance, value);
}

/* ***************************************************************************** */

void wr_PECVH (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
} 
 
void wr_PECVH_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value);
}

void config_PECVH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = wr_PECVH;
    	wset[EVr_AllPinWriteReg] = wr_PECVH;
    	wset[EVr_StoredStateReg] = wr_PECVH_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_PECVH_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void wr_PECVL (reg_names reg, int32 instance, int value)
{
    tr_write (reg, instance, value);
} 
 
void wr_PECVL_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value);
}


void config_PECVL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = wr_PECVL;
        wset[EVr_AllPinWriteReg] = wr_PECVL;
        wset[EVr_StoredStateReg] = wr_PECVL_SS;
        wset[EVr_AllPinWriteSSReg] = wr_PECVL_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void wr_PEDVH (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPEDVH (instance, value);
    ev_conf.QueueDACPoll(instance);
    tr_write (reg, instance, value);
} 
 
void wr_PEDVH_SS (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPEDVH (instance, value, TRUE);
    ev_conf.QueueDACPoll(instance);
    tr_write_SS (reg, instance, value);
}
 
void config_PEDVH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEDVH;
    wset[EVr_AllPinWriteReg] = wr_PEDVH;
    wset[EVr_StoredStateReg] = wr_PEDVH_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEDVH_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void wr_PEDVL (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPEDVL (instance, value);
    ev_conf.QueueDACPoll(instance);
    tr_write (reg, instance, value);
}
 
void wr_PEDVL_SS (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPEDVL (instance, value, TRUE);
    ev_conf.QueueDACPoll(instance);
    tr_write_SS (reg, instance, value);
}
 
void config_PEDVL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEDVL;
    wset[EVr_AllPinWriteReg] = wr_PEDVL;
    wset[EVr_StoredStateReg] = wr_PEDVL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEDVL_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PETCH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PETCL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEISRC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEISNK (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEPPCH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEPPCL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEVREF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEVREFH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
       wset[EVr_NormalReg] = tr_write;
       wset[EVr_AllPinWriteReg] = tr_write;
       wset[EVr_StoredStateReg] = tr_write_SS;
       wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEVREFL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
       wset[EVr_NormalReg] = tr_write;
       wset[EVr_AllPinWriteReg] = tr_write;
       wset[EVr_StoredStateReg] = tr_write_SS;
       wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void wr_PEVTRM (reg_names reg, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < EV_NUM_LOGIC_PINS)) {
	ev_conf.SetCachedPEVTRM (instance, value);
	// Do not write to PEVTRM if we are in Pullup or Pulldown mode (PEVTRM cache still needs to be updated)
	int32 cached_PEMODE_DHL_value = ev_conf.GetCachedPEMODE (instance) & 0x7;
	if (((cached_PEMODE_DHL_value & 0x7) != 0x6) && ((cached_PEMODE_DHL_value & 0x7) != 0x7)) {
	    ev_conf.QueueDACPoll(instance);
	    tr_write (reg, instance, value);
	}
    }
}
 
void wr_PEVTRM_SS (reg_names reg, int32 instance, int32 value)
{
    if ((instance >= 0) && (instance < EV_NUM_LOGIC_PINS)) {
	ev_conf.SetCachedPEVTRM (instance, value, TRUE);
	// Do not write to PEVTRM if we are in Pullup or Pulldown mode (PEVTRM cache still needs to be updated)
	int32 cached_PEMODE_DHL_value = ev_conf.GetCachedPEMODE (instance) & 0x7;
	if (((cached_PEMODE_DHL_value & 0x7) != 0x6) && ((cached_PEMODE_DHL_value & 0x7) != 0x7)) {
	    ev_conf.QueueDACPoll(instance);
	    tr_write_SS (reg, instance, value);
	}
    }
}
 
void config_PEVTRM (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEVTRM;
    wset[EVr_AllPinWriteReg] = wr_PEVTRM;
    wset[EVr_StoredStateReg] = wr_PEVTRM_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEVTRM_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEHVTRM (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPEHVTRM (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PECAL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PMUMAX (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PMUMIN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEPPMUFV (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEPPMUFI (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PEPMEM (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_GPEPMEM (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void wr_PPMUCR (reg_names /*reg*/, int32 instance, int32 value)
{
    if (value &(BIT_13 | BIT_11))
        ev_conf.SetPPmuMeasRange (instance, value);
    if (value & BIT_11)
	ev_conf.SetPPmuFrcRange (instance, value);
    
    if((ev_conf.GetFXBoardChanMap(instance) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap(instance) == EVb_PECFX2) || (ev_conf.GetFXBoardChanMap(instance) == EVb_PECFXHV)) {
       if (value & BIT_5){ 				// Update the Cache for the instrument state
	    if (value & BIT_4)
		ev_StateMachineCache.SetInstrumentState(instance, ev_PPMU_ENABLED);
	    else
		ev_StateMachineCache.ReSetInstrumentState(instance, ev_PPMU_ENABLED);
	}
	if (value & (BIT_5 | BIT_15) && ((instance >= 0) && (instance < MAX_TESTER_PINS_ARRAYSIZE))) {			// Firmware state machine changing
            ev_conf.QueueFirmwarePoll(instance);
	}
    }
   tr_write (PPMUCR, instance, value);    
}
 
void wr_PPMUCR_SS (reg_names reg, int32 instance, int32 value)
{
    ev_SS_Exception(reg, instance, value);
}
 
inline void wr_PPMUCR_AP_body(int32 value)
{
    int32 instance = 0;

    if (value &(BIT_13 | BIT_11))
        ev_conf.SetPPmuMeasRange (instance, value);
    if (value & BIT_11)
	ev_conf.SetPPmuFrcRange (instance, value);
    
    if((ev_conf.GetFXBoardChanMap(instance) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap(instance) == EVb_PECFX2) || (ev_conf.GetFXBoardChanMap(instance) == EVb_PECFXHV)) {
       if (value & BIT_5){ 				// Update the Cache for the instrument state
	    if (value & BIT_4)
		ev_StateMachineCache.SetInstrumentState(instance, ev_PPMU_ENABLED);
	    else
		ev_StateMachineCache.ReSetInstrumentState(instance, ev_PPMU_ENABLED);
	}
	if (value & (BIT_5 | BIT_15)) {			// Firmware state machine changing
            ev_conf.QueueFirmwarePoll(instance, TRUE);
	}
    }
}
 
void wr_PPMUCR_AP (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
    wr_PPMUCR_AP_body (value);
    tr_write (PPMUCR, 0, value);
}

void wr_PPMUCR_AP_SS (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
    wr_PPMUCR_AP_body (value);
    tr_write_SS(PPMUCR, 0, value);
}	
 
void
config_PPMUCR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PPMUCR;
    wset[EVr_AllPinWriteReg] = wr_PPMUCR_AP;
    wset[EVr_StoredStateReg] = wr_PPMUCR_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PPMUCR_AP_SS;
    evReg.Configure (reg, tr_read, wset);
}

/* ******************************************************************** */

int32 rd_GPPMUCR (reg_names /*reg*/, int32 instance)
{
    // HELP : What should group register do?    

    return (tr_read (GPPMUCR, instance));
}
 
void wr_GPPMUCR (reg_names /*reg*/, int32 instance, int32 value)
{
    // HELP : What should group register do?

    if (value &(BIT_13 | BIT_11))
        ev_conf.SetPPmuMeasRange (instance, value);
   if (value & BIT_11)
      ev_conf.SetPPmuFrcRange (instance, value);

   tr_write (GPPMUCR, instance, value); 
}
 
/* If we ever decide to enable this register for applications use then
we need to deal with the Firmware polling solution (need to mark all boards
for the specified group) as well as the Cached_PERLY. */
void
config_GPPMUCR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_GPPMUCR;
    wset[EVr_AllPinWriteReg] = wr_GPPMUCR;
    wset[EVr_StoredStateReg] = wr_GPPMUCR;
    wset[EVr_AllPinWriteSSReg] = wr_GPPMUCR;
    evReg.Configure (reg, rd_GPPMUCR, wset);
}

/* ***************************************************************************** */

int32 rd_DCLCR (reg_names /*reg*/, int32 instance)
{
    int32 dclcr_val = tr_read (DCLCR, instance);
    if (tr_sp->hwp_to_hw == 0) {
    // if VHTT mode is set or clamps are programmed disabled
    // set the clamp state bit to disabled.
    	if (dclcr_val &  (EVr_DCLCR_HV_DATA_MASK | EVr_DCLCR_TC_DATA_MASK))
	    dclcr_val |= EVr_DCLCR_CS_DATA_MASK;
    }
    return (dclcr_val);
}
 
void wr_DCLCR (reg_names /*reg*/, int32 instance, int32 value)
{
        ev_conf.SyncToFirmware();
	tr_write (DCLCR, instance, value);
}
 
void wr_DCLCR_AP (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
        ev_conf.SyncToFirmware();
	tr_write (DCLCR, 0, value);
}

void wr_DCLCR_SS (reg_names /*reg*/, int32 instance, int32 value)
{
        ev_conf.SyncToFirmware();
	tr_write_SS(DCLCR, instance, value);
}

void wr_DCLCR_AP_SS (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
        ev_conf.SyncToFirmware();
	tr_write_SS(DCLCR, 0, value);
}

void config_DCLCR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_DCLCR;
    wset[EVr_AllPinWriteReg] = wr_DCLCR_AP;
    wset[EVr_StoredStateReg] = wr_DCLCR_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCLCR_AP_SS;
    evReg.Configure (reg, rd_DCLCR, wset);
}

/* ******************************************************************** */

int32 rd_GDCLCR (reg_names /*reg*/, int32 instance)
{
    return (tr_read (GDCLCR, instance));
}

void wr_GDCLCR (reg_names /*reg*/, int32 instance, int32 value)
{
        ev_conf.SyncToFirmware();
	tr_write (GDCLCR, instance, value);
}
 
void wr_GDCLCR_AP (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
        ev_conf.SyncToFirmware();
	tr_write (GDCLCR, 0, value);
}

void wr_GDCLCR_SS (reg_names /*reg*/, int32 instance, int32 value)
{
        ev_conf.SyncToFirmware();
	tr_write_SS(GDCLCR, instance, value);
}

void wr_GDCLCR_AP_SS (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
        ev_conf.SyncToFirmware();
	tr_write_SS(GDCLCR, 0, value);
}

void config_GDCLCR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_GDCLCR;
    wset[EVr_AllPinWriteReg] = wr_GDCLCR_AP;
    wset[EVr_StoredStateReg] = wr_GDCLCR_SS;
    wset[EVr_AllPinWriteSSReg] = wr_GDCLCR_AP_SS;
    evReg.Configure (reg, rd_GDCLCR, wset);
}

/* ******************************************************************** */

void config_GPEDVH (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else { 
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPEDVL (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPEVTRM (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}


/* ******************************************************************** */

void config_GPEVREF (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_GPEVREFH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
       wset[EVr_NormalReg] = tr_write;
       wset[EVr_AllPinWriteReg] = tr_write;
       wset[EVr_StoredStateReg] = tr_write_SS;
       wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_GPEVREFL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
       wset[EVr_NormalReg] = tr_write;
       wset[EVr_AllPinWriteReg] = tr_write;
       wset[EVr_StoredStateReg] = tr_write_SS;
       wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */
/* If we ever decide to enable this register for applications use then
we need to deal with the Firmware polling solution (need to mark all boards
for the specified group) as well as the Cached_PERLY. */

void config_GPERLY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
 
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPETCL (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}


/* ******************************************************************** */

void config_GPEPPMUFV (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPETCH (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPMUMIN (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPEPPCH (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPMUMAX (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPEPPCL (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPEPPMUFI (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPEISNK (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPECVL (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPEISRC (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GPECVH (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_GFAFMTMD (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
 
    evReg.Configure (reg, tr_read, wset);
}

/* ******************************************************************** */

void config_GTGMODE (reg_names reg)
{
    // HELP : How should the group register be configured?
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
 
    evReg.Configure (reg, tr_read, wset);
}

/* ******************************************************************** */

void wr_SEGID (reg_names reg, int32 inst, int32 value)
{
    if (value & BIT_4) {
	ev_conf.SetCachedSEGID (inst, value);
    }
    tr_write (reg, inst, value);
    tr_write (_REGSEGID, inst, value); // RegCap on FX1/HV and earlier revisions of HS/HD (rev < 84) had this broken, hence force it
}

void wr_SEGID_AP (reg_names reg, int32 inst, int32 value)
{
    if (value & BIT_4) {
	ev_conf.SetCachedSEGID (inst, value, TRUE);
    }
    tr_write (reg, inst, value);
    tr_write (_REGSEGID, inst, value); // RegCap on FX1/HV and earlier revisions of HS/HD (rev < 84) had this broken, hence force it
}

void wr_SEGID_SS (reg_names reg, int32 inst, int32 value)
{
    if (value & BIT_4) {
	ev_conf.SetCachedSEGID (inst, value, FALSE, TRUE);
    }
    tr_write_SS (reg, inst, value);
    tr_write_SS (_REGSEGID, inst, value); // RegCap on FX1/HV and earlier revisions of HS/HD (rev < 84) had this broken, hence force it
}

void wr_SEGID_SS_AP (reg_names reg, int32 inst, int32 value)
{
    if (value & BIT_4) {
	ev_conf.SetCachedSEGID (inst, value, TRUE, TRUE);
    }
    tr_write_SS (reg, inst, value);
    tr_write_SS (_REGSEGID, inst, value); // RegCap on FX1/HV and earlier revisions of HS/HD (rev < 84) had this broken, hence force it
}

void config_SEGID (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_SEGID;
    wset[EVr_AllPinWriteReg  ] = wr_SEGID_AP;
    wset[EVr_StoredStateReg  ] = wr_SEGID_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SEGID_SS_AP;

    evReg.Configure (reg, tr_read, wset);
}

/* ******************************************************************** */

void wr_FAFMTMD (reg_names reg, int32 inst, int32 value)
{
    if (value & EVr_FAFMTMD_PSEQ_CACHE_UPDATE) {
	value &= ~EVr_FAFMTMD_PSEQ_CACHE_UPDATE;	// Remove EVr_FAFMTMD_PSEQ_CACHE_UPDATE before writing to hardware
	ev_conf.SetCachedPSeqFAFMTMD (inst, value);
    }
    if (value & BIT_5) {
	ev_conf.SyncToFirmware();               // poll the hardware to ensure an IO or DATA force can occur
	ev_conf.SetCachedFAFMTMD (inst, value); // Cache only the FH, FRCDAT, FRCDRV bits
    }
    tr_write (reg, inst, value);
}

void wr_FAFMTMD_AP (reg_names reg, int32 inst, int32 value)
{
    if (value & EVr_FAFMTMD_PSEQ_CACHE_UPDATE) {
	value &= ~EVr_FAFMTMD_PSEQ_CACHE_UPDATE;	// Remove EVr_FAFMTMD_PSEQ_CACHE_UPDATE before writing to hardware
	ev_conf.SetCachedPSeqFAFMTMD (inst, value, TRUE);
    }
    if (value & BIT_5) {
	ev_conf.SyncToFirmware();                     // poll the hardware to ensure an IO or DATA force can occur
	ev_conf.SetCachedFAFMTMD (inst, value, TRUE); // Cache only the FH, FRCDAT, FRCDRV bits
    }
    tr_write (reg, inst, value);
}

void wr_FAFMTMD_SS (reg_names reg, int32 inst, int32 value)
{
    // FAFMTMD can be called from a StoredState. The firware requires polling before
    // FAFMTMD writes can occur, hence the call to ev_SS_Exception
    ev_SS_Exception(reg, inst, value);
}

void wr_FAFMTMD_SS_AP (reg_names reg, int32 inst, int32 value)
{
    // FAFMTMD can be called from a StoredState. The firware requires polling before
    // FAFMTMD writes can occur, hence the call to ev_SS_Exception
    ev_SS_Exception(reg, inst, value);
}

void config_FAFMTMD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_FAFMTMD;
    wset[EVr_AllPinWriteReg  ] = wr_FAFMTMD_AP;
    wset[EVr_StoredStateReg  ] = wr_FAFMTMD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FAFMTMD_SS_AP;

    evReg.Configure (reg, tr_read, wset);
}

void config_FAFMTMDCTA (reg_names)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

void config_FAFMTMDCTB (reg_names)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

void config_FAFMTMDCTC (reg_names)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

void config_FAFMTMDCTD (reg_names)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

/* ******************************************************************** */

void wr_FAFFLGS (reg_names reg, int32 inst, int32 value)
{
    ev_conf.SetCachedFAFFLGS (inst, value, FALSE);
    tr_write (reg, inst, value);
}

void wr_FAFFLGS_AP (reg_names reg, int32 inst, int32 value)
{
    ev_conf.SetCachedFAFFLGS (inst, value, TRUE);
    tr_write (reg, inst, value);
}

void wr_FAFFLGS_SS (reg_names reg, int32 inst, int32 value)
{
    ev_conf.SetCachedFAFFLGS (inst, value, FALSE);
    tr_write_SS (reg, inst, value);
}

void wr_FAFFLGS_SS_AP (reg_names reg, int32 inst, int32 value)
{
    ev_conf.SetCachedFAFFLGS (inst, value, TRUE);
    tr_write_SS (reg, inst, value);
}

void config_FAFFLGS (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_FAFFLGS;
    wset[EVr_AllPinWriteReg  ] = wr_FAFFLGS_AP;
    wset[EVr_StoredStateReg  ] = wr_FAFFLGS_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FAFFLGS_SS_AP;

    evReg.Configure (reg, NULL, wset);
}

/* ******************************************************************** */

void wr_TGMODE (reg_names reg, int32 inst, int32 value)
{
    tr_write (reg, inst, value);
    if ((value & 0x10000) != 0)
	tr_write (reg, inst, (value & 0x18000));  // double write the MSD/VLSI bit because of a marginal timing issue in the PEBIBB for rev 35 (0x23)
}

void wr_TGMODE_SS (reg_names reg, int32 inst, int32 value)
{
    tr_write_SS (reg, inst, value);
    if ((value & 0x10000) != 0 )
	tr_write_SS (reg, inst, (value & 0x18000));  // double write the MSD/VLSI bit because of a marginal timing issue in the PEBIBB for rev 35 (0x23)
}

void config_TGMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_TGMODE;
    wset[EVr_AllPinWriteReg  ] = wr_TGMODE;
    wset[EVr_StoredStateReg  ] = wr_TGMODE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGMODE_SS;

    evReg.Configure (reg, NULL, wset);
}

/* ******************************************************************** */

static int ConvrtSegenToSegId (int32 segen_value)
{
    int segid_value = -1;
    switch (segen_value) {
	case 0x00000001: segid_value =  0; break;
	case 0x00000002: segid_value =  1; break;
	case 0x00000004: segid_value =  2; break;
	case 0x00000008: segid_value =  3; break;
	case 0x00000010: segid_value =  4; break;
	case 0x00000020: segid_value =  5; break;
	case 0x00000040: segid_value =  6; break;
	case 0x00000080: segid_value =  7; break;
	case 0x00000100: segid_value =  8; break;
	case 0x00000200: segid_value =  9; break;
	case 0x00000400: segid_value = 10; break;
	case 0x00000800: segid_value = 11; break;
	case 0x00001000: segid_value = 12; break;
	case 0x00002000: segid_value = 13; break;
	case 0x00004000: segid_value = 14; break;
	case 0x00008000: segid_value = 15; break;
    } // switch (segen_value)
    return (segid_value);
} // ConvrtSegenToSegId ()

/* ******************************************************************** */

int32 rd_PEBIBBMD (reg_names /* reg */, int32 /* instance */)
{
    bool restore_AllPinWrite = false;
    if (ev_conf.GetAllPinWrite () == TRUE) {
	restore_AllPinWrite = true;
	evReg.Write (CBALL, 0, BIT_1);	// Switch off the AllPinWrite bit
    } // if (ev_conf.GetAllPinWrite () == TRUE)
    // tester channel to read defaults to -1, to indicate no cards are found for that segment
    int tester_ch_to_read[ev_MaxSegment];
    bool tester_ch_in_32tch_mode[ev_MaxSegment];
    for (int seg_index = 0; seg_index < ev_MaxSegment; seg_index++) {
	tester_ch_to_read[seg_index] = -1;
	tester_ch_in_32tch_mode[seg_index] = false;
    } // for (int seg_index = 0; ...)
    int local_SEGEN_value = ev_conf.GetCachedSEGEN ();
    for (int ii = 0; ii < (MAX_TESTER_PINS / PINS_PER_PE); ii++) {
	int32 board_ii_segen = ev_conf.GetCached_SEGEN_PerBoard (ii);
	if (board_ii_segen & local_SEGEN_value) {
	    if (ev_conf.GetResourceInstalled (ii)) {
		// Convert the board_ii_segen to board_segment_index (0..ev_MaxSegment)
		int board_segment_index = ConvrtSegenToSegId (board_ii_segen);
		if ((board_segment_index >= 0) && (board_segment_index < ev_MaxSegment)) {
		    int board_ii_channel = ii * PINS_PER_PE;
		    int board_ii_channel_map = ev_conf.GetFXBoardChanMap (board_ii_channel);
		    if ((board_ii_channel_map == EVb_PECFX) || (board_ii_channel_map == EVb_PECFXHV)) {
			tester_ch_to_read[board_segment_index] = board_ii_channel;
			// If we found PECFX, PECHV card, we are done finding board for the current segment
			local_SEGEN_value &= ~board_ii_segen;
			if (local_SEGEN_value == 0) {
			    break; // out of for (int ii = 0; ...) loop, as found all the boards for all enabled segments
			} // if (local_SEGEN_value == 0)
		    } // if ((board_ii_channel_map == EVb_PECFX) || )
		    else {
			if (tester_ch_to_read[board_segment_index] == -1) {
			    // Find first any board (i.e., PECHS, PECHD) other than PECFX, PECHV we use it
			    tester_ch_to_read[board_segment_index] = board_ii_channel;
			    tester_ch_in_32tch_mode[board_segment_index] = ev_conf.FXSlot32ModeChanMap[ii];
			} // if (tester_ch_to_read[board_segment_index] == -1)
			else if ((tester_ch_in_32tch_mode[board_segment_index] == true) && (ev_conf.FXSlot32ModeChanMap[ii] == false)) {
			    // If we find a PECHS, PECHD board in 16 TCH mode, that takes precedence over one in 32 TCH mode
			    // As the CPM Overlay for PECHS, PECHD in 16 TCH mode is slower as compared to it being in 32 TCH mode
			    tester_ch_to_read[board_segment_index] = board_ii_channel;
			    tester_ch_in_32tch_mode[board_segment_index] = ev_conf.FXSlot32ModeChanMap[ii];
			} // else if ((tester_ch_in_32tch_mode[board_segment_index] == true) && ...)
		    } // else part of if ((board_ii_channel_map == EVb_PECFX) || )
		} // if ((board_segment_index >= 0) && ...)
	    } // if (ev_conf.GetResourceInstalled (ii))
	} // if (board_ii_segen & local_SEGEN_value)
    } // for (int ii = 0; ...)
    // Read the PEBIBBMD on the tester channel identified
    int32 data_value = 0;
    for (int seg_index = 0; seg_index < ev_MaxSegment; seg_index++) {
	int segment_tester_ch_to_read = tester_ch_to_read[seg_index];
	if (segment_tester_ch_to_read != -1) {
	    data_value |= tr_read (PEBIBBMD, segment_tester_ch_to_read);
	} // if (segment_tester_ch_to_read != -1)
    } // for (int seg_index = 0; ...)
    if (restore_AllPinWrite == true) {
        evReg.Write (CBALL, 0, BIT_1 | BIT_0);
    } // if (restore_AllPinWrite == true)
    return (data_value);
} // rd_PEBIBBMD ()

/* ******************************************************************** */

void config_PEBIBBMD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    evRegReadSet rset;
    memset (rset, char (0), sizeof (rset));
    // Following is till the time, we know for ther fact that all the FX1 hardware SSBI BIBB
    // have been updated. By setting environment variable EV_READ_ALLPIN_PEBIBBMD, user could
    // select to do AllPin read of PEBIBBMD inside CBALL, otherwise only 1st installed board
    // is read.
    // Reading single instance v/s. all instances results in difference of 60uS to 240uS for
    // CPM Overlay block of 8 vectors.
    // Note : Reading of PEBIBBMD under CBALL is for both H/W StoredState as well for CPM Overlay.
    rset[EVr_AllPinReadReg] = (getenv("EV_READ_ALLPIN_PEBIBBMD") != NULL) ? tr_read_AllPinRead : rd_PEBIBBMD;

    evReg.Configure (reg, rset, wset);
}

/* ******************************************************************** */

void config_DCLTMP (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read, wset);
}

/* ******************************************************************** */

void config_DCLTMPEN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read, wset);
}

/* ***************************************************************************** */

void config_PCTTMPCMD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */


void config_PCTTMPDAT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCTTMPCON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCTTMPSTAT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCTTMPSL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCTTMPPL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCHTMPCMD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCHTMPDAT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCHTMPCON (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCHTMPSTAT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCHTMPSL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_PCHTMPPL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config__TSSCLR16 (reg_names /* reg */)
{
    // Default ev_DefHWPConfig/*  () read/write configuration 
}

/* ***************************************************************************** */

void config__TSSMODE4 (reg_names /* reg */)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

/* ***************************************************************************** */

void config__TSSMODE16 (reg_names /* reg */)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

/* ***************************************************************************** */

void config__DPASTR4 (reg_names /* reg */)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

/* ***************************************************************************** */

void config__DPASTR16 (reg_names /* reg */)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

/* ***************************************************************************** */

void wr_FATSPTR (reg_names reg, int32 inst, int32 value)
{
    if (!(value & EVr_BYPASS_CACHE))
	ev_conf.SetCachedFATSPTR (inst, value, FALSE);
    tr_write (reg, inst, value & ~EVr_BYPASS_CACHE);
}

void wr_FATSPTR_AP (reg_names reg, int32 inst, int32 value)
{
    if (!(value & EVr_BYPASS_CACHE))
	ev_conf.SetCachedFATSPTR (inst, value, TRUE);
    tr_write (reg, inst, value & ~EVr_BYPASS_CACHE);
}

void wr_FATSPTR_SS (reg_names reg, int32 inst, int32 value)
{
    if (!(value & EVr_BYPASS_CACHE))
	ev_conf.SetCachedFATSPTR (inst, value, FALSE);
    tr_write_SS (reg, inst, value & ~EVr_BYPASS_CACHE);
}

void wr_FATSPTR_SS_AP (reg_names reg, int32 inst, int32 value)
{
    if (!(value & EVr_BYPASS_CACHE))
	ev_conf.SetCachedFATSPTR (inst, value, TRUE);
    tr_write_SS (reg, inst, value & ~EVr_BYPASS_CACHE);
}

void config_FATSPTR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_FATSPTR;
    wset[EVr_AllPinWriteReg  ] = wr_FATSPTR_AP;
    wset[EVr_StoredStateReg  ] = wr_FATSPTR_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATSPTR_SS_AP;

    evReg.Configure (reg, NULL, wset);
}

/* ******************************************************************** */

void config_PEDVHGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEDVHOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEDVLGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEDVLOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECVHGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECVHOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECVHGNB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECVHOFB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECVLGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECVLOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECVLGNB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECVLOFB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEISRCGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEISRCOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEISNKGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEISNKOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEHVTRMGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEHVTRMOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPCHGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPCHOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPCLGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPCLOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIGA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIGB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIGC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIGD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIGE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIOB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIOC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIOD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFIOE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFVGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEPPMUFVOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PETCHGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PETCHOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PETCLGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PETCLOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEVREFADJ (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEVREFGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEVREFOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEVTRMGN (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEVTRMOF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUGNG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXGA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXGB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXGC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXGD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXGE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXGV (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXGVB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXOB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXOC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXOD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXOE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXOV (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMAXOVB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINGA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINGB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINGC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINGD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINGE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINGV (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINGVB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINOA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINOB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINOC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINOD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINOE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINOV (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PMUMINOVB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PPBUG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = tr_write;
    wset[EVr_AllPinWriteReg] = tr_write;
    wset[EVr_StoredStateReg] = tr_write_SS;
    wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    evReg.Configure (reg, tr_read, wset);
}

/* ******************************************************************** */

void config_PEDONDEL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEDIAG2A (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEDIAG2D (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PEDHIDEL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECHIDEL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ******************************************************************** */

void config_PECLODEL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardFWPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardFWPoll;
    	wset[EVr_StoredStateReg] = wr_StandardFWPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardFWPoll_SS;
    }
    else {
        wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] = tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);
}

/* ***************************************************************************** */

void config_DCLCALRF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_DCLCR2 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_GDCLCR2 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PECALDAC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEDIAGA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEDIAGD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEISNKPMUC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEISNKTRMC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEISRCPMUC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEISRCTRMC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEVREFGNH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEVREFGNL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEVREFOFH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */

void config_PEVREFOFL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    if (ev_conf.FirmwarePollEnabled()) {
    	wset[EVr_NormalReg] = wr_StandardDACPoll;
    	wset[EVr_AllPinWriteReg] = wr_StandardDACPoll;
    	wset[EVr_StoredStateReg] = wr_StandardDACPoll_SS;
    	wset[EVr_AllPinWriteSSReg] = wr_StandardDACPoll_SS;
    }
    else {
    	wset[EVr_NormalReg] = tr_write;
    	wset[EVr_AllPinWriteReg] = tr_write;
    	wset[EVr_StoredStateReg] = tr_write_SS;
    	wset[EVr_AllPinWriteSSReg] = tr_write_SS;
    }
    evReg.Configure (reg, tr_read_busy_poll, wset);

}/* ******************************************************************** */


// 2009/05/18 SPR 125410 -mpb-
// These exceptions for the SETUP register are to get around an apperent
// PATGEN issue that causes problems when switching the PATGEN 32 channel
// marker select bits (bits 26 & 27).  The fix is to put the PATGEN outputs
// in the 'HOLD' state via FAFMMTD, change the SETUP bits, then take the
// PATGEN outputs out of 'HOLD' state.  The original fix was to write only
// the pin being changed but it was found that MUX mode tests were still
// failing.  I tried code which read TGMODE to see if the pin was in MUX
// or not and, if so, to put the EVEN pin in 'HOLD' mode as well.  This
// seemed to work but using all-pin write was deemed a better solution as
// it does not involve using a register read (takes longer).
// 
void wr_SETUP (reg_names reg, int32 inst, int32 value)
{
   //Are we changing the FX2 marker mode bits?
   if ((value & 0x10000000) != 0)
   {
      tr_write (FAFMTMD, inst, 0xC00000);  //Put PATGEN output in 'HOLD' state
      tr_write (FAFMTMD, inst ^ 1, 0xC00000);  //Put PATGEN output of alternate pin in 'HOLD' state

      tr_write (reg, inst, value);

      tr_write (FAFMTMD, inst, 0x800000);  //Take PATGEN output out of 'HOLD' state
      tr_write (FAFMTMD, inst ^ 1, 0x800000);  //Take PATGEN output of alternate pin out of 'HOLD' state

   }
   else
      tr_write (reg, inst, value);
}

void wr_SETUP_SS (reg_names reg, int32 inst, int32 value)
{
   //Are we changing the FX2 marker mode bits?
   if ((value & 0x10000000) != 0)
   {
      tr_write_SS (FAFMTMD, inst, 0xC00000);  //Put PATGEN output in 'HOLD' state
      tr_write_SS (FAFMTMD, inst ^ 1, 0xC00000);  //Put PATGEN output of alternate pin in 'HOLD' state

      tr_write_SS (reg, inst, value);

      tr_write_SS (FAFMTMD, inst, 0x800000);  //Take PATGEN output out of 'HOLD' state
      tr_write_SS (FAFMTMD, inst ^ 1, 0x800000);  //Take PATGEN output of alternate pin out of 'HOLD' state
   }
   else
      tr_write_SS (reg, inst, value);
}


void wr_SETUP_AP (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
   //Are we changing the FX2 marker mode bits?
   if ((value & 0x10000000) != 0)
   {
      tr_write (FAFMTMD, 0, 0xC00000);  //Put PATGEN output in 'HOLD' state

      tr_write (SETUP, 0, value);

      tr_write (FAFMTMD, 0, 0x800000);  //Take PATGEN output out of 'HOLD' state
   }
   else
      tr_write (SETUP, 0, value);
}

void wr_SETUP_AP_SS (reg_names /*reg*/, int32 /*instance*/, int32 value)
{
   //Are we changing the FX2 marker mode bits?
   if ((value & 0x10000000) != 0)
   {
      tr_write_SS (FAFMTMD, 0, 0xC00000);  //Put PATGEN output in 'HOLD' state

      tr_write_SS (SETUP, 0, value);

      tr_write_SS (FAFMTMD, 0, 0x800000);  //Take PATGEN output out of 'HOLD' state
   }
   else
      tr_write_SS (SETUP, 0, value);
}	
 
void config_SETUP (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    wset[EVr_NormalReg       ] = wr_SETUP;
    wset[EVr_AllPinWriteReg  ] = wr_SETUP_AP;
    wset[EVr_StoredStateReg  ] = wr_SETUP_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SETUP_AP_SS;

    evReg.Configure (reg, NULL, wset);
}

void config_GSETUP (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));

    wset[EVr_NormalReg       ] = wr_SETUP;
    wset[EVr_AllPinWriteReg  ] = wr_SETUP_AP;
    wset[EVr_StoredStateReg  ] = wr_SETUP_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SETUP_AP_SS;

    evReg.Configure (reg, NULL, wset);
}

void config_SETUPCTA (reg_names)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

void config_SETUPCTB (reg_names)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

void config_SETUPCTC (reg_names)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

void config_SETUPCTD (reg_names)
{
    // Default ev_DefHWPConfig () read/write configuration 
}

/* ******************************************************************** */

int32 rd_FCNTLD (reg_names /* reg */, int32 instance)
{
    if(cxt != NULL)
	return cxt->GetFailsCache().ReadFCNTLD(instance);
    else
	return tr_read(FCNTLD, instance);
}

void config_FCNTLD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg]        = NULL;
    wset[EVr_AllPinWriteReg]   = NULL;
    wset[EVr_StoredStateReg]   = NULL;
    wset[EVr_AllPinWriteSSReg] = NULL;

    evRegReadSet rset;
    memset (rset, char (0), sizeof (rset));    
    rset[EVr_NormalReadReg] = rd_FCNTLD;
    rset[EVr_AllPinReadReg] = tr_read_AllPinRead;	

    evReg.Configure (reg, rset, wset);
}

/* ******************************************************************** */

int32 rd_FAILSD8 (reg_names /* reg */, int32 instance)
{
    if(cxt != NULL)
	return cxt->GetFailsCache().ReadFAILSD8(instance);
    else
	return tr_read(FAILSD8, instance);
}

void config_FAILSD8 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg]        = NULL;
    wset[EVr_AllPinWriteReg]   = NULL;
    wset[EVr_StoredStateReg]   = NULL;
    wset[EVr_AllPinWriteSSReg] = NULL;

    evRegReadSet rset;
    memset (rset, char (0), sizeof (rset));    
    rset[EVr_NormalReadReg] = rd_FAILSD8;
    rset[EVr_AllPinReadReg] = tr_read_AllPinRead;	

    evReg.Configure (reg, rset, wset);
}

/* ******************************************************************** */

int32 rd_BFCNT (reg_names /* reg */, int32 instance)
{
    if(cxt != NULL)
	return cxt->GetFailsCache().ReadBFCNT(instance);
    else
	return tr_read(BFCNT, instance);
}

void config_BFCNT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg]        = NULL;
    wset[EVr_AllPinWriteReg]   = NULL;
    wset[EVr_StoredStateReg]   = NULL;
    wset[EVr_AllPinWriteSSReg] = NULL;

    evRegReadSet rset;
    memset (rset, char (0), sizeof (rset));    
    rset[EVr_NormalReadReg] = rd_BFCNT;
    rset[EVr_AllPinReadReg] = tr_read_AllPinRead;	

    evReg.Configure (reg, rset, wset);
}

/* ******************************************************************** */

void config__LGPTR4 (reg_names /* reg */)
{
    // no-op
}

/* ***************************************************************************** */

void config__LGPTR16 (reg_names /* reg */)
{
    // no-op
}

/* ***************************************************************************** */

