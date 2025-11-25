#ifndef EV_SERDES_CADENCE_API_H
#define EV_SERDES_CADENCE_API_H

/*
   Copyright (C) LTX-Credence Corporation 2010
                 ALL RIGHTS RESERVED

   File     : ev_serdes_cadence_api.h
   Created  : May, 2010
   Function : This file contains Serdes Cadence API declarations.
   History  :
      5/13/10   NMR  Initial version

*/

#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif

bool ev_connect_serdes_trigger (const EV_Pgid pgid, const char *trigger_name);
bool ev_disconnect_serdes_trigger (const EV_Pgid pgid);

#endif /* of #ifndef EV_SERDES_CADENCE_API_H */
