//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Ted Johns
// Module: EVe_SerdesLevels.hxx
//
// History:
//    10/05/09  MED  Initial version

#ifndef EVE_SERDESLEVELS_HXX
#define EVE_SERDESLEVELS_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Validate.hxx>

#include <etic/unetics.h> // specifying the full path makes it uncessary to modify /vobs/ltx_drivers/serdes/serdes.c and other files compiled in phase MTPLIB

class EVe_SerdesLevels
  : public EVe_BaseEtic
{
  public:
    enum Action_E{
	GET,
	SET
    };
    
    EVe_SerdesLevels(Action_E action,
		     const EV_Pgid& pin_grp,
		     tr_float_t &vil,
		     tr_float_t &vih,
		     tr_float_t &vob,
		     tr_float_t &vcom,
		     tr_float_t &emphasis,
		     tr_float_t &vod,
		     tr_float_t &vref,
		     tr_float_t &equalization,		     
		     const ev_MinorId& minor_id,
		     const char *file, unsigned32 line);
    
    void GetLevels(	const EV_Pgid &pin_def,
			tr_float_t &vil,
			tr_float_t &vih,
			tr_float_t &vob	,
			tr_float_t &vcom,
			tr_float_t &emphasis,
			tr_float_t &vod,
			tr_float_t &vref,
			tr_float_t &equalization) const;


    void SetReturnVal(boolean return_val);
    boolean GetReturnVal() const;

    virtual boolean ParamCheck() const;

  private:
    Action_E Action;
    float Vil; 
    float Vih;
    float Vob;
    float Vcom;
    float Emphasis;
    float Vod;
    float Vref;
    float Equalization;
    EV_Pgid PinDef;
    tr_error_codes_t return_val;   // Actually is only meaningful in GET_LEVELS
    ev_tpa_num TpaIds;             // all TPAs for pgid
    boolean IsDiag;
    
    tr_error_codes_t GetLevels();
    void SetLevels();	// Called by Execute() (declared in ETIC_DECLARATIONS)

    ETIC_DECLARATIONS(EVe_SerdesLevels);
};
/*
void serdes_levels(		const EV_Pgid &pin_def,
				tr_float_t vil,
				tr_float_t vih,
				tr_float_t vob	,
				tr_float_t vcom,
				tr_float_t emphasis,
				tr_float_t vod,
				tr_float_t vref,
				tr_float_t equalization,
				const ev_MinorId& minor_id = ev_MinorId::NIL,
				const char *source_file = NULL,
				unsigned32 line_num = 0);
*/
boolean get_serdes_levels(	const EV_Pgid &pin_def,
				tr_float_t &vil,
				tr_float_t &vih,
				tr_float_t &vob	,
				tr_float_t &vcom,
				tr_float_t &emphasis,
				tr_float_t &vod,
				tr_float_t &vref,
				tr_float_t &equalization,
				const ev_MinorId& minor_id = ev_MinorId::NIL,
				const char *source_file = NULL,
				unsigned32 line_num = 0);

#endif		// #ifndef EVE_SERDESLEVELS_HXX
