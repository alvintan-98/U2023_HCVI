//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Ted Johns
// Module: EVe_SerdesPinMode.hxx
//
// History:
//    10/05/09  MED  Initial version

#ifndef EVE_SERDESPINMODE_HXX
#define EVE_SERDESPINMODE_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Validate.hxx>


class EVe_SerdesPinMode
  : public EVe_BaseEtic
{
  public:
    enum Action_E {	
	GET,
	SET
    };


    EVe_SerdesPinMode(Action_E aa,
		      const EV_Pgid& pin_def,
		      ev_RTLS_serdes_drv_mode  driver_mode,
		      ev_RTLS_serdes_cmp_mode  compare_mode,
		      ev_RTLS_serdes_load_mode load_mode,
		      ev_RTLS_serdes_vcom_mode vcom_mode,
		      ev_RTLS_serdes_jitter_mode jitter_mode,
		      const ev_MinorId& minor_id,
		      const char *file, unsigned32 line);
    
    void Get(ev_RTLS_serdes_drv_mode&  driver_mode,
	     ev_RTLS_serdes_cmp_mode&  compare_mode, 
	     ev_RTLS_serdes_load_mode& load_mode,
	     ev_RTLS_serdes_vcom_mode& vcom_mode,
	     ev_RTLS_serdes_jitter_mode& jitter_mode );

    boolean GetRetVal();
    virtual boolean ParamCheck() const;
  private:


    Action_E Action;
    EV_Pgid PinDef;
    ev_RTLS_serdes_drv_mode  DriverMode;
    ev_RTLS_serdes_cmp_mode  CompareMode;
    ev_RTLS_serdes_load_mode LoadMode;
    ev_RTLS_serdes_vcom_mode VComMode;
    ev_RTLS_serdes_jitter_mode  JitterMode;

    tr_error_codes_t Error;
    ev_tpa_num TpaIds;        // all TPAs for pgid

#if TPA
    void GetPinMode();
    void SetPinMode();	

#endif

    ETIC_DECLARATIONS(EVe_SerdesPinMode);
};


#if !TPA
/*void serdes_pin_mode(		const EV_Pgid& pin_def,
				ev_RTLS_serdes_drv_mode drive_mode,
				ev_RTLS_serdes_cmp_mode compare_mode,
				ev_RTLS_serdes_load_mode load_mode,
				ev_RTLS_serdes_vcom_mode vcmon_mode,
				ev_RTLS_serdes_jitter_mode jitter_mode,
				const ev_MinorId& minor_id = ev_MinorId::NIL,
				const char *source_file= NULL,
				unsigned32 line_num =0);
*/
boolean get_serdes_pin_mode(	const EV_Pgid& pin_def,	
				ev_RTLS_serdes_drv_mode &driver_mode,
				ev_RTLS_serdes_cmp_mode &compare_mode,
				ev_RTLS_serdes_load_mode &load_mode,
				ev_RTLS_serdes_vcom_mode &vcom_mode,
				ev_RTLS_serdes_jitter_mode &jitter_mode,
				const ev_MinorId& minor_id = ev_MinorId::NIL,
				const char *source_file= NULL,
				unsigned32 line_num =0);

#endif                // #if !TPA
#endif		// #ifndef EVE_SERDESPINMODE_HXX
