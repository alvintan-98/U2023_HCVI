/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: car_init.cxx

    Created:  Mark Deome,  Date 5-23-90

    Purpose: Car dispatch array initialization function and c_struct.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	8-2-91	.MED.	Converted from car_init.c
	8-19-93  vas    Added Delta Series analog car functions
       07-02-98  vas    Added DPS Compensation (SPR LTXsj21499)

   ***************************************************************************** */

#include <car.h>
#include <tpa_context.h>

// Forward declaration of evR_car_parked ()
int32 evR_car_parked(int32 param, int32 instance, tr_float_t fvalue, double dvalue, int32 range);

inline int32 evR_MarkerWrite (int32 param, int32 instance, tr_float_t fvalue, float64 /*dvalue*/, int32 range)
	{ ev_write_dr_marker ((reg_names) param, instance, fvalue, range); return 0; }

int32 (*car_functions[EVp_PARAM_END])(int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range);

/* ***************************************************************************** */
/* car dispatch function lookup table */
/* ***************************************************************************** */

struct ev_car_init_t {
  int32 param_enum;			/* parameter enumeration */
  int32 (*car_function)(int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range);
} ev_car_init[] = {
{	EVp_VIL 	,	evR_level_V_driver		},
{	EVp_VIH 	,	evR_level_V_driver		},
{	EVp_VOL 	,	evR_level_V_driver		},
{	EVp_VOH 	,	evR_level_V_driver		},
{	EVp_IOL 	,	evR_level_IOL_driver		},
{	EVp_IOH 	,	evR_level_IOH_driver		},
{	EVp_VREF 	,	evR_level_V_driver		},
{	EVp_TCLO	,	evR_level_TC_driver		},
{	EVp_TCHI	,	evR_level_TC_driver		},
{	EVp_RELAYS	,	evR_level_relay_driver		},
{	EVp_VCC 	,	evR_level_PS_driver		},
{	EVp_VCC_SEQ 	,	evR_level_PS_seq_driver		},
{	EVp_SEQ_STEP 	,	evR_level_PS_seq_driver	        },
{	EVp_STEP_DELAY	,	evR_level_PS_seq_driver  	},
{	EVp_SEQ_TRIG	,	evR_level_PS_seq_driver 	},
{	EVp_DELAY	,	evR_level_delay_driver		},  
{	EVp_ICC_MAX	,	evR_ps_limit_driver		},
{	EVp_PS_COMP	,	evR_ps_comp_driver		},
{	EVp_PS_T1	,	evR_hps_comp_driver		},
{	EVp_PS_T2	,	evR_hps_comp_driver		},
{	EVp_PS_GAIN	,	evR_hps_comp_driver		},
{	EVp_PIN_FILT	,	evR_PinFilter_driver		},
{	EVp_SETBFT	,	evR_SetBFT_driver		},
{	EVp_FLOWNODE_ID	,	evR_SetFNId_driver		},
{	EVp_PIN_UNFILT	,	evR_PinUnFilter_driver		},
{	EVp_SS_EXEC	,	evR_SS_Execute_driver		},
{       EVp_SUSPEND    	,       evR_pin_state_driver		},
{       EVp_SYNCBUS_TRIG,       evR_sync_bus_trig_driver	},
{       CPASOC    	,       evR_SOC_driver			},
{       CPAIFC    	,       evR_IFC_driver			},
{       EVp_VX_TRIGGER 	,       evR_VXTOC_driver		},


  /* Need to update for FX1 tester */
  //{	PESLEW   	,	evR_SlewRate_driver		},//taking care by level slew rate.
{	EXECMODE	, 	evR_exec_mode_driver		},
{       FATG1      	,	evR_MarkerWrite			},
{       TGD1      	,	evR_MarkerWrite			},
{       TGR1      	,	evR_MarkerWrite			},
{       FATG1_DNOA  	,	evR_MarkerWrite			},
{       FATG1_RNOA  	,	evR_MarkerWrite			},
{       FATG1_L	   	,	evR_MarkerWrite			},
{       FATG1_H	   	,	evR_MarkerWrite			},
{       FATG1_OFF  	,	evR_MarkerWrite			},
{       FATG1_ON   	,	evR_MarkerWrite			},
{       FATG1_ON_L 	,	evR_MarkerWrite			},
{       FATG1_L_ON 	,	evR_MarkerWrite			},
{       FATG1_ON_H 	,	evR_MarkerWrite			},
{       FATG1_H_ON 	,	evR_MarkerWrite			},
{       FATG1_ES1F 	,	evR_MarkerWrite			},
{       FATG1_ES1L 	,	evR_MarkerWrite			},
{       FATG1_ES1H 	,	evR_MarkerWrite			},
  /* Need to update for FX1  tester  for following registers */  
  //{       FATG1_ES3F 	,	evR_MarkerWrite			},
  //{       FATG1_ES3L 	,	evR_MarkerWrite			},
  //{       FATG1_ES3H 	,	evR_MarkerWrite			},
{       FATG1_IES1L 	,	evR_MarkerWrite			},
{       FATG1_IES1H 	,	evR_MarkerWrite			},
{       FATG1_OW_V 	,	evR_MarkerWrite			},
{       FATG1_OW_F 	,	evR_MarkerWrite			},
{       FATG1_OW_L 	,	evR_MarkerWrite			},
{       FATG1_OW_H 	,	evR_MarkerWrite			},
{       FATG1_DWC    	,	evR_MarkerWrite			},
{       FATG1_RWC    	,	evR_MarkerWrite			},
{       FATG1_ES1V    	,	evR_MarkerWrite			},

{       FATG2	   	,	evR_MarkerWrite			},
{       TGD2	   	,	evR_MarkerWrite			},
{       TGR2	   	,	evR_MarkerWrite			},
{       FATG2_DNOA  	,	evR_MarkerWrite			},
{       FATG2_RNOA  	,	evR_MarkerWrite			},
{       FATG2_L	   	,	evR_MarkerWrite			},
{       FATG2_H	   	,	evR_MarkerWrite			},
{       FATG2_OFF  	,	evR_MarkerWrite			},
{       FATG2_ON   	,	evR_MarkerWrite			},
{       FATG2_ON_L 	,	evR_MarkerWrite			},
{       FATG2_L_ON 	,	evR_MarkerWrite			},
{       FATG2_ON_H 	,	evR_MarkerWrite			},
{       FATG2_H_ON 	,	evR_MarkerWrite			},
{       FATG2_ES2F 	,	evR_MarkerWrite			},
{       FATG2_ES2L 	,	evR_MarkerWrite			},
{       FATG2_ES2H 	,	evR_MarkerWrite			},
{       FATG2_IES2L 	,	evR_MarkerWrite			},
{       FATG2_IES2H 	,	evR_MarkerWrite			},
{       FATG2_CW   	,	evR_MarkerWrite			},
{       FATG2_CW_V 	,	evR_MarkerWrite			},
{       FATG2_CW_F 	,	evR_MarkerWrite			},
{       FATG2_CW_L 	,	evR_MarkerWrite			},
{       FATG2_CW_H 	,	evR_MarkerWrite			},
{       FATG2_DWC   	,	evR_MarkerWrite			},
{       FATG2_RWC   	,	evR_MarkerWrite			},
{       FATG2_ES2V   	,	evR_MarkerWrite			},

{       FATG3       	,	evR_MarkerWrite			},
{       TGD3       	,	evR_MarkerWrite			},
{       TGR3       	,	evR_MarkerWrite			},
{       FATG3_DNOA   	,	evR_MarkerWrite			},
{       FATG3_RNOA   	,	evR_MarkerWrite			},
{       FATG3_L     	,	evR_MarkerWrite			},
{       FATG3_H     	,	evR_MarkerWrite			},
{       FATG3_OFF   	,	evR_MarkerWrite			},
{       FATG3_ON    	,	evR_MarkerWrite			},
{       FATG3_ON_L  	,	evR_MarkerWrite			},
{       FATG3_L_ON  	,	evR_MarkerWrite			},
{       FATG3_ON_H  	,	evR_MarkerWrite			},
{       FATG3_H_ON  	,	evR_MarkerWrite			},
{       FATG3_ES1F  	,	evR_MarkerWrite			},
{       FATG3_ES1L  	,	evR_MarkerWrite			},
{       FATG3_ES1H  	,	evR_MarkerWrite			},
  /* Need to update for FX1 tester  for following registers */  
  //{       FATG3_ES3F  	,	evR_MarkerWrite			},
  //{       FATG3_ES3L  	,	evR_MarkerWrite			},
  //{       FATG3_ES3H  	,	evR_MarkerWrite			},
{       FATG3_IES1L 	,	evR_MarkerWrite			},
{       FATG3_IES1H 	,	evR_MarkerWrite			},
{       FATG3_OW_V  	,	evR_MarkerWrite			},
{       FATG3_OW_F  	,	evR_MarkerWrite			},
{       FATG3_OW_L  	,	evR_MarkerWrite			},
{       FATG3_OW_H  	,	evR_MarkerWrite			},
{       FATG3_DWC    	,	evR_MarkerWrite			},
{       FATG3_RWC    	,	evR_MarkerWrite			},
{       FATG3_ES1V    	,	evR_MarkerWrite			},

{       FATG4       	,	evR_MarkerWrite			},
{       TGD4       	,	evR_MarkerWrite			},
{       TGR4       	,	evR_MarkerWrite			},
{       FATG4_DNOA   	,	evR_MarkerWrite			},
{       FATG4_RNOA   	,	evR_MarkerWrite			},
{       FATG4_L     	,	evR_MarkerWrite			},
{       FATG4_H     	,	evR_MarkerWrite			},
{       FATG4_OFF   	,	evR_MarkerWrite			},
{       FATG4_ON    	,	evR_MarkerWrite			},
{       FATG4_ON_L  	,	evR_MarkerWrite			},
{       FATG4_L_ON  	,	evR_MarkerWrite			},
{       FATG4_ON_H  	,	evR_MarkerWrite			},
{       FATG4_H_ON  	,	evR_MarkerWrite			},
{       FATG4_ES2F  	,	evR_MarkerWrite			},
{       FATG4_ES2L  	,	evR_MarkerWrite			},
{       FATG4_ES2H  	,	evR_MarkerWrite			},
{       FATG4_IES2L 	,	evR_MarkerWrite			},
{       FATG4_IES2H 	,	evR_MarkerWrite			},
{       FATG4_CW    	,	evR_MarkerWrite			},
{       FATG4_CW_V  	,	evR_MarkerWrite			},
{       FATG4_CW_F  	,	evR_MarkerWrite			},
{       FATG4_CW_L  	,	evR_MarkerWrite			},
{       FATG4_CW_H  	,	evR_MarkerWrite			},
{       FATG4_DWC    	,	evR_MarkerWrite			},
{       FATG4_RWC    	,	evR_MarkerWrite			},
{       FATG4_ES2V    	,	evR_MarkerWrite			},

{	SEGEN           ,	evR_segment_enable_driver       },
{	SEGCXT          ,	evR_segment_context_driver      },
{	SPEDIFF		,	evR_differential_control_driver },
{       SSCVER 		,	evR_source_sync_vernier_driver  },
{       RCVER		,	evR_source_sync_vernier_driver  }, 
{       SSVERDDRH	,	evR_source_sync_vernier_driver  },
{       SSVERDDRL	,	evR_source_sync_vernier_driver  },
{       SSVERSDR	,	evR_source_sync_vernier_driver  },
{       SSMD            ,       evR_source_sync_mode_driver     },
{       SWCLRCACHE	,	evR_dctest_driver               },
{       SWFORCEVALI	,	evR_dctest_driver               },
{       SWFORCEVALV	,	evR_dctest_driver               },
{       SWFORCERNGI	,	evR_dctest_driver               },
{       SWFORCERNGV	,	evR_dctest_driver               },
{       SWMEASRNGI	,	evR_dctest_driver               },
{       SWMEASRNGV	,	evR_dctest_driver               },
{       SWLOCLAMPI	,	evR_dctest_driver               },
{       SWLOCLAMPV	,	evR_dctest_driver               },
{       SWHICLAMPI	,	evR_dctest_driver               },
{       SWHICLAMPV	,	evR_dctest_driver               },
{       SWLOLIMITI	,	evR_dctest_driver               },
{       SWLOLIMITV	,	evR_dctest_driver               },
{       SWHILIMITI	,	evR_dctest_driver               },
{       SWHILIMITV	,	evR_dctest_driver               },
{       SWIREFRNG	,	evR_set_ref_range               },
{       SWVREFRNG	,	evR_set_ref_range               },
{       SWIREFCLAMPLO	,	evR_set_ref_clamps              },
{       SWVREFCLAMPLO	,	evR_set_ref_clamps              },
{       SWIREFCLAMPHI	,	evR_set_ref_clamps              },
{       SWVREFCLAMPHI	,	evR_set_ref_clamps              },
{       SWDCREFMDI	,	evR_set_ref_mode                },
{       SWDCREFMDV	,	evR_set_ref_mode                },
{       SWDCREFFI	,	evR_set_peppmu_driver           },
{       SWDCREFFV	,	evR_set_peppmu_driver           },
{	TSPER		,	evR_period_marker_driver	},
{	TSPERIOD	,	evR_pseudo_period_marker_driver	},
{	FATGEV_NOA	,	evR_set_ts_to_no_action	        },
{	BASE_PER	,	evR_base_period_driver	        },
{	FASCPER		,	evR_sync_period_marker_driver	},
{	TSPERIOD_SVM	,	evR_pseudo_period_marker_driver	},  
{	SWABORTPAT	,	evR_stop_pattern_driver		},
{	TGMODE          ,       evR_tgmode_driver		},
{	SETUP           ,       evR_setup_driver		},
{	PSTT            ,       evR_pstt_driver			},
{	TSEGCXT		,	evR_test_segment_context_driver	},
{	SWATTNCTL	,	evR_attenuator_control_driver	},
{       EVp_VIH_HSIO    ,       evR_hsio_level_V_driver         },
{       EVp_VIL_HSIO    ,       evR_hsio_level_V_driver         },
{       EVp_VOB         ,       evR_hsio_level_V_driver         },
{       EVp_EMPHASIS    ,       evR_hsio_level_V_driver         },
{       EVp_EQUALIZATION,       evR_hsio_level_V_driver         },
{       EVp_VOD         ,       evR_hsio_level_V_driver         },
{       EVp_VREF_HSIO   ,       evR_hsio_level_V_driver         },
{       EVp_VCOM        ,       evR_hsio_peppmu_driver          },
{       EVp_FREQ_HSIO   ,       evR_car_parked                  }, /* Defined in car_init.cxx, which does nothing */
{       SWHSIORCLK      ,       evR_hsio_ref_clk_driver         }, /* Defined in Serdes_ev_timing_oint.cxx */
{       SWHSIOMNSR      ,       evR_hsio_m_n_subrate_driver     }, /* Defined in Serdes_ev_timing_oint.cxx */
{       SWHSIORCST      ,       evR_hsio_rec_clk_start_driver   }, /* Defined in Serdes_ev_timing_oint.cxx */
{	SWSYNCKEY	,	evR_hsio_syncword_driver	}  /* Defined in Serdes_ev_timing_oint.cxx */
};

/* ***************************************************************************** */
/* car error processing routine */
/* ***************************************************************************** */

int32 evR_car_parked(int32 param, int32 instance, tr_float_t fvalue, double dvalue, int32 range)
{
	TR_DEBUG5(OINT,BIT_2,0,"evR_car_parked(param = %08x instance = %08x fvalue = %08x dvalue = %08x range = %08x)",
		param, instance, fvalue, dvalue, range);
	TR_DEBUG0(OINT,BIT_2,0,"evR_car_parked: No CAR dispatch routine available for parameter");

	if (param < LAST_REG) {				/* reg_info only goes to LAST_REG */
		TR_DEBUG1(OINT, BIT_2,0,"evR_car_parked: Reg name = %s", 
			reg_info[param].name);
	} else{						/* param can go to EVp_END_PARAM */
		TR_DEBUG1(OINT, BIT_2,0,"evR_car_parked: param(%d) is greater than LAST_REG!",
			param);
	}
   return 0; /* Added for C++3.0 compatability   Neela */
}

/* ***************************************************************************** */
/* evR_car_init()
	This routine is used to insert a small set of function pointers into a
	large array that matches the parameter checking array. This routine will
	be called upon intialization of the TPA. */
/* ***************************************************************************** */

void evR_car_init()
{
  int32 ii;

  for (ii = 0; ii < EVp_PARAM_END; ii++)
    car_functions[ii] = evR_car_parked;			/* initialize array to error routine */
  for (ii = 0; ii < sizeof(ev_car_init)/sizeof(struct ev_car_init_t); ii++)
    car_functions[ev_car_init[ii].param_enum] = ev_car_init[ii].car_function;
}
