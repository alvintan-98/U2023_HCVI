//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Ted Johns
// Module: EVe_SerdesConnect.hxx
//
// History:
//    10/05/09  MED  Initial version

#ifndef EVE_SERDESCONNECT_HXX
#define EVE_SERDESCONNECT_HXX

#include <etic/BaseEtic.hxx>
#include <etic/unetics.h>

class EVe_SerdesConnect : public EVe_BaseEtic
{
public:
    enum Action_E
    {
        CONNECT,        // connect the relays
        DISCONNECT,     // disconnect the relays
        GETCONNECT,     // get the relays that are connected
	GETSTATE
    };
    EVe_SerdesConnect( Action_E aa,
                       const EV_Pgid& pin_def,
                       ev_RTLS_serdes_relays relay_cntl,
		       ev_RTLS_serdes_couple rly_couple,
                       float   delay,
		       bool    safe_state,
		       bool    ppmu_act,
		       bool    vcom_act,
		       boolean ret_state,
                       const ev_MinorId& minor_id,
                       const char *file, unsigned32 line);

    void Get (ev_RTLS_serdes_relays& relay_cntl, float& delay);

    bool GetState( bool &safe_state, 
		   bool &ppmu_act, 
		   bool &vcom_act, 
		   ev_RTLS_serdes_couple &rly_couple );

    virtual boolean ParamCheck() const;

    
private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_RTLS_serdes_relays RelayCntl;
    ev_RTLS_serdes_couple Rly_Couple;
    float   Delay;
    bool    Safe_State;
    bool    Ppmu_Act;
    bool    Vcom_Act;
    boolean RTN_State;
    ev_tpa_num TpaIds;           // all TPAs for pgid
    ev_multi_int32 TPAsPerSite;  // all TPAs for pgid by site
    ETIC_DECLARATIONS(EVe_SerdesConnect);
};


#if !TPA
/*void serdes_connect_pins( const EV_Pgid &pin_def,
                          ev_RTLS_serdes_relays relay_cntl,
                          float delay,
                          const char *source_file=NULL,
                          unsigned32 line_num=0,
                          boolean param_check = FALSE
                        );
*/
/* void serdes_disconnect_pins( const EV_Pgid &pin_def,
                             ev_RTLS_serdes_relays relay_cntl,
                             float delay = TR_NO_FLOAT,
                             const ev_MinorId& minor_id = ev_MinorId::NIL,
                             const char *source_file= NULL,
                             unsigned32 line_num = 0                            
                           );
*/
boolean serdes_get_connect( const EV_Pgid &pin_def,
                            ev_RTLS_serdes_relays &relay_cntl,
                            float &delay,
                            const ev_MinorId &minor_id = ev_MinorId::NIL,
                            const char *source_file = NULL,
                            unsigned32  line_num = 0
                          );

boolean get_serdes_connect_state( const EV_Pgid &pin_def,
				  bool    &safe_state,
				  bool    &ppmu_active,
				  bool    &vcom_active,
				  ev_RTLS_serdes_couple &rly_couple,
				  const ev_MinorId &minor_id = ev_MinorId::NIL,
				  const char *source_file = NULL,
				  unsigned32  line_num = 0 
				);

#endif

#endif  // #ifndef EVE_SERDESCONNECT_HXX

