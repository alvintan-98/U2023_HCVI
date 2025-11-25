/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: 

    Created:  Mark Deome,  Date 4-3-90

    Purpose: RTTS routine for ev_load_pin_type. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
            4-27-93 wrc Added ds support - First shot. not all features will work yet
           06-17-93 JNN Added D100 register names for FormReg and RespReg.
	 07-27-93 .JNN. Removed FARMP register definitions from D50 builds.
	   05-16-95 vas Revised for D50 to limit tester channels in 'init_dcl_pins' and 'init_dps_pins'
	                  when second TPAT is not installed
           09-13-96 vas Removed code for D50 second TPAT checking (SPR LTXtr07777)
           08-12-97 vas Revised for Delta NT (SPR LTXtr12059)

   ***************************************************************************** */
#include <tpa_context.h>
#include <rtts_stubs.h>
#include <ev_TM_tmuplus.hxx>

/* RespReg and FormReg don't do anything */
/* all the bits are set to 0x0 for these */
/* This code is kept for compatibility reasons */
   reg_names RespReg = FAFMTMD;     
    reg_names FormReg = FAFMTMD;
    reg_names PecReg  = PEPINFUN;
    reg_names ModeReg = PEMODE;

#define EVr_STROBE_MASK 0x270000 

extern void evR_set_power_vi_channels(int pins);

enum {
  EVx_FT_OFF,					/* off state in formatter low speed control */
  EVx_FT_ON,					/* on state in formatter low speed control */
  EVx_FT_MUX,					/* on and mux state in formatter low speed control */
  EVx_ANALOG,					/* measure source pin */
  EVx_RE_OFF,					/* off state in response low speed control */
  EVx_RE_ON,					/* on state in response low speed control */
  EVx_RE_MUX,					/* on and mux state in response low speed control */
  EVx_PE_NORM,					/* normal pin_mode */
  EVx_PE_UP,					/* pull_up pin_mode */
  EVx_PE_DOWN,					/* pull_down pin_mode */
  EVx_PE_ON,					/* load on pin_mode */
  EVx_PE_OFF,					/* load off pin_mode */
  EVx_PE_LOW,					/* drive low pin_mode */
  EVx_PE_HIGH,					/* drive high pin_mode */
  EVx_DC_REF,                                   /* DCRef pin */
  EVx_RELAY_ON,					/* DCL relay on */
  EVx_DPS_RELAY_ON,				/* DPS relay on */
  EVx_MAX_PIN_FUNC
};

#define EVr_TYPE_MASK (PT_POWER | PT_DC | PT_HIGHPOWER | PT_NORM | PT_ANALOG | PT_DCREF | PT_HIGHVOLTAGE)

inline 
void EVr_ADD_PIN_ELEMENT(int &element, int pin) {

   if (element == 0) {				/* pin_group needs allocating */
	element = tr_grp_alloc((ev_tpa_num)cxt->this_tpa, TR_NULL_GROUP);	/* allocate any pin_group number */
  } 
   tr_grp_change((ev_tpa_num)cxt->this_tpa,element,TR_NO_INT, pin);	/* append to the end */
}

static void SetAnalogPin (int pin)
{
    ev_SiteIterator Iter (cxt -> LoadedSites);

    evPin TempPin;
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	TempPin.Set (pin);
	int t_pin = TempPin.MapToTestCh (site);
	cxt -> SetPEType (t_pin, EVc_AnalogPin);
    }
}

/* ***************************************************************************** */
/* Micromaster & Delta Series RTTS */
/* ***************************************************************************** */
void ev_load_pin_types(tr_int_array pins, int32 p_size, tr_int_array keys, int32 size)
{
  if (cxt == NULL) return; // Protect against bad or invalid context

  int32 ii, elements;
  int32 pin_defs[EVx_MAX_PIN_FUNC];

  RTTS_TRACE4(EV_LOAD_PIN_TYPES,"ev_load_pin_type(0x%08X, %d, 0x%08X, %d)",pins, p_size, keys, size);

  for (ii = 0; ii < EVx_MAX_PIN_FUNC; ii++)
    pin_defs[ii] = 0;

  if (cxt->init_dma_block != NULL)				/* clear previous DMA block out */
    {
      for (ii = 0; ii < cxt->init_dma_size; ii++)		/* deallocate used pin groups */
        if (EV_ValidGroup(cxt->init_dma_block[ii].pin_def))	/* if allocated pin_def */
            tr_grp_dealloc((ev_tpa_num)cxt->this_tpa,cxt->init_dma_block[ii].pin_def);
      free((char *)cxt->init_dma_block);				/* deallocate memory for dma block */
      cxt->init_dma_block = NULL;
    }

	/* Calculate pin_type usage for DMA block and relay load */
  if (cxt->init_dcl_pins != TR_NULL_GROUP)
    {
      tr_grp_dealloc((ev_tpa_num)cxt->this_tpa,cxt->init_dcl_pins);		/* deallocate pin group */
      cxt->init_dcl_pins = TR_NULL_GROUP;
    }

  if (cxt->init_dc_ref_pins != TR_NULL_GROUP)
    {
	cxt->init_dc_ref_pins = TR_NULL_GROUP; // pin group already deallocated
    }

  if (cxt->init_dps_pins != TR_NULL_GROUP)
    {
      tr_grp_dealloc((ev_tpa_num)cxt->this_tpa,cxt->init_dps_pins);		/* deallocate pin group */
      cxt->init_dps_pins = TR_NULL_GROUP;
    }

  cxt -> ResetPEType ();

  for (ii = 0; ii < p_size; ii++) {
      if (keys[ii] & EVr_TYPE_MASK) {
          if (keys[ii] & (PT_POWER | PT_DC | PT_HIGHPOWER)) {			/* install relay enable */

	      {
                  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_DPS_RELAY_ON], pins[ii]);
  RTTS_TRACE1(EV_LOAD_PIN_TYPES,"ev_load_pin_type: pin_defs[EVx_DPS_RELAY_ON] = %d", pins[ii]);
	      }
	  } 
	  else if(keys[ii] & (PT_DCREF)){ // DCRef pins
                  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_DC_REF], pins[ii]);
		  RTTS_TRACE1(EV_LOAD_PIN_TYPES,"ev_load_pin_type: pin_defs[EVx_DC_REF] = %d", pins[ii]);
	  }
	  else {
	         {
			  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_RELAY_ON], pins[ii]);
  RTTS_TRACE1(EV_LOAD_PIN_TYPES,"ev_load_pin_type: pin_defs[EVx_RELAY_ON] = %d", pins[ii]);

		  if (keys[ii] & PT_MUX) {			/* muxed tester pin */
		      if (keys[ii] & (PT_IN | PT_BI)) {	/* input pin */
			  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_FT_MUX], pins[ii]);
		      } else { 
			  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_FT_OFF], pins[ii]);
		      }
		      if (keys[ii] & (PT_OUT | PT_BI)) {	/* output pin */
			  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_RE_MUX], pins[ii]); 
		      } else { 
			  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_RE_OFF], pins[ii]); 
		      }
		  } else {
		      if (keys[ii] & (PT_IN | PT_BI)) {	/* input pin */
			  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_FT_ON], pins[ii]);
		      } else { 
			  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_FT_OFF], pins[ii]);
		      }
		      if (keys[ii] & (PT_OUT | PT_BI)) {	/* output pin */
			  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_RE_ON], pins[ii]); 
		      } else { 
			  EVr_ADD_PIN_ELEMENT(pin_defs[EVx_RE_OFF], pins[ii]); 
		      }
		  }

		  if (keys[ii] & PT_ANALOG) {
		      EVr_ADD_PIN_ELEMENT(pin_defs[EVx_ANALOG], pins[ii]); 
		      SetAnalogPin (pins[ii]);
		  }

		  if (keys[ii] & PT_LOAD_ON_PIN) {
		      EVr_ADD_PIN_ELEMENT(pin_defs[EVx_PE_ON], pins[ii]); 
		  } else if (keys[ii] & PT_PUP) {			/* pull-up */
		      EVr_ADD_PIN_ELEMENT(pin_defs[EVx_PE_UP], pins[ii]); 
		  } else if (keys[ii] & PT_PDOWN) {			/* pull-down */
		      EVr_ADD_PIN_ELEMENT(pin_defs[EVx_PE_DOWN], pins[ii]); 
		  } else if (keys[ii] & PT_LOAD_OFF_PIN) {
		      EVr_ADD_PIN_ELEMENT(pin_defs[EVx_PE_OFF], pins[ii]); 
		  } else if (keys[ii] & PT_DRIVE_LOW_PIN) {
		      EVr_ADD_PIN_ELEMENT(pin_defs[EVx_PE_LOW], pins[ii]); 
		  } else if (keys[ii] & PT_DRIVE_HIGH_PIN) {
		      EVr_ADD_PIN_ELEMENT(pin_defs[EVx_PE_HIGH], pins[ii]); 
		  } else {						/* no termination */
		      EVr_ADD_PIN_ELEMENT(pin_defs[EVx_PE_NORM], pins[ii]); 
		  }
	      }
	  }
       } else if (keys[ii] & EVd_PT_RES_BIT) {

	   {
	       EVr_ADD_PIN_ELEMENT(pin_defs[EVx_FT_OFF], pins[ii]);
	       EVr_ADD_PIN_ELEMENT(pin_defs[EVx_RE_OFF], pins[ii]);
	   }
       }
  }

  elements = 0;
  for (ii = 0; ii < EVx_RELAY_ON; ii++)
      if (pin_defs[ii]) {
  RTTS_TRACE2(EV_LOAD_PIN_TYPES,"ev_load_pin_type: pin_defs[%d] = %d", ii, pin_defs[ii]);
          elements++;
	  if(ii == EVx_DC_REF)
	      elements++;	      
      }

  cxt->init_dma_block = (ev_block_array)malloc(sizeof(struct ev_block_struct_t) * elements);
  cxt->init_dma_size = elements;
  if (pin_defs[EVx_RELAY_ON] > 0)
      cxt->init_dcl_pins = pin_defs[EVx_RELAY_ON];
  if (pin_defs[EVx_DPS_RELAY_ON] > 0)
      cxt->init_dps_pins = pin_defs[EVx_DPS_RELAY_ON];

  /* Fill the cxt->used_dcl_tch array with used dcl tester channels for all loaded sites */
  if (EV_ValidGroup (cxt -> init_dcl_pins)) {
      if (cxt -> num_valid_dcl_tch > 0) {
	  // Init the used_dcl_tch to it's default state
	  (cxt -> used_dcl_tch).Zap();
	  cxt -> num_valid_dcl_tch = 0;
      }
      // Save the active sites, before overwriting with loaded site
      ev_SiteInfo SavedSites = cxt -> ActiveSites;
      // Set the active site as loaded sites before using the iterator
      cxt -> ActiveSites.SetSite (cxt -> LoadedSites);
      TPAChannelIterator ChanLoop (cxt -> init_dcl_pins);
      int channel = TR_NULL_PIN;
      while ((channel = ChanLoop.Next()) != TR_NULL_PIN) {
	  if ((channel >= 0) && (channel < PINS_PER_TPA)) {
	      cxt -> used_dcl_tch [cxt -> num_valid_dcl_tch] = channel;
	      cxt -> num_valid_dcl_tch++;
	  }
      }
      if (cxt -> num_valid_dcl_tch > 0) 
          PatternManagement::init_dcl_SegmentConfig.SetData (cxt -> used_dcl_tch.GetArray (), cxt -> num_valid_dcl_tch, EVr_PT_SINGLE_SEGMENT_VSEGID);

      // restore back the active sites
      cxt -> ActiveSites.SetSite (SavedSites);
      cxt -> SetLoadedSites(cxt -> LoadedSites);
  }

 if (pin_defs[EVx_DC_REF] > 0)
      cxt->init_dc_ref_pins = pin_defs[EVx_DC_REF];

 for( ii = 0; ii <EV_MAX_POSSIBLE_TESTER_PINS; ii++)
     cxt -> used_dc_ref_tch [ii] = FALSE; 
     
  if (EV_ValidGroup (cxt -> init_dc_ref_pins)) {
      // Save the active sites, before overwriting with loaded site
      ev_SiteInfo SavedSites = cxt -> ActiveSites;
      // Set the active site as loaded sites before using the iterator
      cxt -> ActiveSites.SetSite (cxt -> LoadedSites);
      TPAChannelIterator ChanLoop (cxt -> init_dc_ref_pins);
      int channel = TR_NULL_PIN;
      while ((channel = ChanLoop.Next()) != TR_NULL_PIN) {
	  if ((channel >= 0) && (channel < PINS_PER_TPA)) {
	      cxt -> used_dc_ref_tch [channel] = TRUE;
	  }
      }
      // restore back the active sites
      cxt -> ActiveSites.SetSite (SavedSites);
  }
 

  elements = 0;
  for (ii = 0; ii < EVx_RELAY_ON; ii++)
      if (pin_defs[ii]) {
          cxt->init_dma_block[elements].pin_def = pin_defs[ii];
          cxt->init_dma_block[elements].f_value = TR_NO_FLOAT;
          switch(ii) {
              case EVx_FT_OFF:
                  cxt->init_dma_block[elements].reg_name = FormReg;
                  cxt->init_dma_block[elements++].i_value = EVr_FT_OFF;
                  break;
              case EVx_FT_ON:
                  cxt->init_dma_block[elements].reg_name = FormReg;
                  cxt->init_dma_block[elements++].i_value = EVr_FT_INPUT_PIN;
                  break;
              case EVx_FT_MUX:
                  cxt->init_dma_block[elements].reg_name = FormReg;
                  cxt->init_dma_block[elements++].i_value = EVr_FT_INPUT_MUX;
                  break;
              case EVx_ANALOG:
                  cxt->init_dma_block[elements].reg_name = FormReg;
                  cxt->init_dma_block[elements++].i_value = EVr_FT_INPUT_PIN;
                  break;
              case EVx_RE_OFF:
                  cxt->init_dma_block[elements].reg_name = RespReg;
                  cxt->init_dma_block[elements++].i_value = EVr_RE_OFF;
                  break;
              case EVx_RE_ON:
                  cxt->init_dma_block[elements].reg_name = RespReg;
                  cxt->init_dma_block[elements++].i_value = EVr_RE_OUTPUT_PIN;
                  break;
              case EVx_RE_MUX:
                  cxt->init_dma_block[elements].reg_name = RespReg;
                  cxt->init_dma_block[elements++].i_value = EVr_RE_OUTPUT_MUX;
                  break;
              case EVx_PE_NORM:
                  cxt->init_dma_block[elements].reg_name = PecReg;
                  cxt->init_dma_block[elements++].i_value = EVr_PE_NORMAL;
                  break;
              case EVx_PE_UP:
                  cxt->init_dma_block[elements].reg_name = PecReg;
                  cxt->init_dma_block[elements++].i_value = EVr_PE_PULL_UP;
                  break;
              case EVx_PE_DOWN:
                  cxt->init_dma_block[elements].reg_name = PecReg;
                  cxt->init_dma_block[elements++].i_value = EVr_PE_PULL_DOWN;
                  break;
              case EVx_PE_ON:
                  cxt->init_dma_block[elements].reg_name = PecReg;
                  cxt->init_dma_block[elements++].i_value = EVr_PE_LOAD_ON;
                  break;
              case EVx_PE_OFF:
                  cxt->init_dma_block[elements].reg_name = PecReg;
                  cxt->init_dma_block[elements++].i_value = EVr_PE_LOAD_OFF;
                  break;
              case EVx_PE_HIGH:
                  cxt->init_dma_block[elements].reg_name = PecReg;
                  cxt->init_dma_block[elements++].i_value = EVr_PE_DRIVE_HI;
                  break;
              case EVx_PE_LOW:
                  cxt->init_dma_block[elements].reg_name = PecReg;
                  cxt->init_dma_block[elements++].i_value = EVr_PE_DRIVE_LO;
                  break;
	      case EVx_DC_REF:
                  cxt->init_dma_block[elements].reg_name = ModeReg;
                  cxt->init_dma_block[elements++].i_value = (EVr_PE2_LOAD_OFF | EVr_PE2_DRIVE_OFF);
      
		  cxt->init_dma_block[elements].pin_def = pin_defs[EVx_DC_REF];
		  cxt->init_dma_block[elements].f_value = TR_NO_FLOAT;
      
		  cxt->init_dma_block[elements].reg_name = FormReg;
		  cxt->init_dma_block[elements++].i_value = EVr_STROBE_MASK;
                  break;
          default:
            tr_assert(0);                                       /* cause failure in software */
        }
      }

  ev_scal.ReadyHWCal ();
  cxt -> GetFailsPtr ().DeletePtr (); /* LTXun12040 Need to rebuild the CollectFailsPtr */
  RTTS_TRACE0(EV_LOAD_PIN_TYPES,"ev_load_pin_type complete");
}

