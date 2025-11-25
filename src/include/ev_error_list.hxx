#ifndef EV_ERROR_LIST_HXX
#define EV_ERROR_LIST_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

        Module:ev_error_list.hxx 

        Created:Ivy Chow, March 4,1993 

 ***************************************************************************/

#include <ev_error.hxx>

// This list is maintained by tr_error_handler and EV_ErrorStatus
// member functions.

class EV_ErrorList {

    private:

        static EV_ErrorStatus *head;
        static EV_ErrorStatus *tail;

        EV_ErrorList();
        ~EV_ErrorList();

        friend class EV_ErrorStatus;
// SPR LTXun13457 [dls]
    friend EV_ErrorStatus::HINT ev_set_error_hint( EV_ErrorStatus::HINT thint );
// end SPR LTXun13457 [dls]
        friend EV_ErrorStatus::HINT ev_get_error_hint();
        friend EV_ErrorData *ev_error_status_log(int tpa,const char *message,
               EV_ErrorData::SEVERITY,const char *,
               EV_ErrorData::TYPE, const char *,int,const char *,int,boolean);
};

#endif
