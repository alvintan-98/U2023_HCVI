#if !defined(CAR_HXX)
#define CAR_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: car.h - Cell Activation Record include file.

	Created: Don Organ - April 22, 1990

	Purpose: CARs are passed in the fifo from the object interpetters
		on the TC, to the TPA.

	History:
	   3-26-93  vas  Temporary modifications for Delta Series (revised
	                   prototype for 'ev_alloc_micro_packet()')
	  07-02-98  vas  Added DPS Compensation (SPR LTXsj21499)

 ***************************************************************************/


#if !defined(TR_TYPEDEFS)
#include "tr_typedefs.h"
#endif

 /* The CARs are passed in a FIFO/packet from the TC to the TPA. The packet contains a fixed size
    array of CARs. By convention the first element in the array is the header, all the rest are
    CARs. Each CAR corresponds to a single resource/value/pin-group to be programmed, and is
    normally handled by a RTTS (chosen by the resource enumeration). */

typedef struct ev_CarStruct {
    unsigned32 double_precision :1;	/* The double_precision and resource field should overlay in both */
    unsigned32 multi_values     :1;	/* Multisite usage of multiple values */
    unsigned32 resource         :30;	/* ev_CarStruct and ev_CarStructD */
    int32 instance;
    int32 range;
    tr_float_t value;
    unsigned32 domain_id;
    unsigned32 hwcell_flags;
} ev_CarStruct;

typedef struct ev_CarStructD {
    unsigned32 double_precision :1;
    unsigned32 multi_values     :1;
    unsigned32 resource         :30;
    int32 instance;
    float64 value;		/* Oint driver functions are updated to accept a double parameter. */
				/* The car_dispatch routine will check for the double_precision flag */
				/* before calling the oint driver. */
    unsigned32 domain_id;
    unsigned32 hwcell_flags;
} ev_CarStructD;


#define EVc_CAR_FIFO_CELLS	64	/* Make sure this is a power of 2 */
#define EVc_CAR_FIFO_CELL_MASK	(EVc_CAR_FIFO_CELLS - 1)

typedef struct ev_CarFifoD {
    tr_float_t Data[EVc_CAR_FIFO_CELLS];
    // added volatile keyword because of optimization issues 7//02 BB
    volatile int32 WPtr;
    volatile int32 RPtr;
} ev_CarFifoD;

#define EVc_CAR_EXTRA_CELLS	((sizeof (ev_CarFifoD) / sizeof (ev_CarStructD)) + 1)

#define ev_HWCELL_USE_DOUBLE INT_MAX

typedef struct ev_CarHeader {		/* Be careful - conserve space make sure this is no larger than the CarStruct. */
    // added volatile keyword because of optimization issues 7//02 BB
    volatile int32 last_written;
    int32 size;
    int32 magic;
    volatile int32 transaction_number;	/* Used as last_read for TPA to TC communication */
    unsigned32 domain_id;
    unsigned32 hwcell_flags;
} ev_CarHeader;

typedef union ev_Car {
    ev_CarStruct car;
    ev_CarStructD dcar;
    ev_CarHeader header;
} ev_Car;

enum evr_HwcellFlagsEnum {  // options for hardware driver
    ev_hwcell_flags_no_flags               = 0x00,
    ev_hwcell_flags_global_scope           = 0x01,
    ev_hwcell_flags_fx1_patgen_scope       = 0x02,
    ev_hwcell_flags_fx2_patgen_md8ch_scope = 0x04,
    ev_hwcell_flags_fx2_patgen_md4ch_scope = 0x08,
    ev_hwcell_flags_all_patgen_md4ch_scope = 0x10,
    ev_hwcell_flags_mask                   = 0x1F
};

class CarDispatchContext {
private:
	bool current_car_dispatch_status;
	static bool in_car_dispatch;

        CarDispatchContext (const CarDispatchContext &);
	CarDispatchContext &operator= (const CarDispatchContext &);
public:
	CarDispatchContext ();
	~CarDispatchContext ();
};

#if defined(TPA)
#if !defined(PARAM_ENUMS_H)
#include "param_enums.h"
#endif

#if !defined(PARAM_INTERCHANGE_H)
#endif

#if defined(__cplusplus) || defined(__STDC__)
extern int32 (*car_functions[EVp_PARAM_END])(int32 param, int32 instance, tr_float_t value, float64, int32 range);
#else
extern int32 (*car_functions[])();
#endif

/* Oint driver function declarations */

int32 evR_pseudo_period_marker_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_sync_period_marker_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_set_ts_to_no_action(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_base_period_driver(int32 param, int32 instance, tr_float_t, float64 value, int32 timeset);
int32 evR_ps_vlimit_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_stop_pattern_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_test_segment_context_driver (int32 param, int32 instance, tr_float_t, float64, int32 segments);

int32 evR_segment_enable_driver (int32 param, int32 instance, tr_float_t, float64, int32 segments);
int32 evR_segment_context_driver (int32 param, int32 instance, tr_float_t, float64, int32 segments);
int32 evR_differential_control_driver (int32 param, int32 instance, tr_float_t, float64, int32 segments);
int32 evR_source_sync_vernier_driver (int32 param, int32 instance, tr_float_t, float64, int32 segments);
int32 evR_source_sync_clock_period (int32 param, int32 instance, tr_float_t, float64, int32 range);
int32 evR_source_sync_mode_driver (int32 param, int32 instance, tr_float_t, float64, int32 range);
int32 evR_attenuator_control_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range);

int32 evR_hsio_level_V_driver(int32 param, int32 instance, tr_float_t value, float64 value64, int32 range);
int32 evR_hsio_peppmu_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range);
int32 evR_hsio_ref_clk_driver       (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range);
int32 evR_hsio_m_n_subrate_driver   (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range);
int32 evR_hsio_rec_clk_start_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range);
int32 evR_hsio_syncword_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range);

int32 evR_dctest_driver (int32 param, int32 instance, tr_float_t, float64, int32 range);
int32 evR_set_ref_value (int32 param, int32 instance, tr_float_t, float64, int32 range);
int32 evR_set_ref_range (int32 param, int32 instance, tr_float_t, float64, int32 range);
int32 evR_set_ref_clamps (int32 param, int32 instance, tr_float_t, float64, int32 range);
int32 evR_set_ref_mode (int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_set_peppmu_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_load_range_driver(int32 param, int32 instance, tr_float_t, float64 value, int32 timeset);
int32 evR_activate_zid(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_drive_marker_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_compare_marker_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_level_V_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_level_TC_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_level_IOL_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_level_IOH_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_level_relay_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_level_PS_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_level_PS_seq_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_level_delay_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_level_range_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_ps_limit_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_ps_comp_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_hps_comp_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_dt1_dt2_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_dt3_dt4_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_dt1_dt4_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_ct1_ct2_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_period_marker_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_PinFilter_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_PinUnFilter_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_SetBFT_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_SetFNId_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_exec_mode_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_SS_Execute_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_pin_state_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_sync_bus_trig_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_tgmode_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_setup_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_pstt_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_SOC_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_IFC_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_VXTOC_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);
int32 evR_SlewRate_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range);

#endif /* TPA */

#define CAR_MAGIC 	0x70395AB8

ev_Car *ev_alloc_micro_packet ( int32 OINT_SS, int32 total_cell, int32 *trans_num);
ev_Car *ev_get_micro_packet ();
int32 ev_remove_micro_packet ( int32 block_size);
void evR_car_init ();


#endif
