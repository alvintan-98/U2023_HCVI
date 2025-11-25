
#ifndef _LIB_E3T3_H
#define _LIB_E3T3_H

#include "libedt.h"

EDTAPI void
edt_tdk78P2344_e3t3_init(EdtDev *edt_p, int loopback, int transmit, u_int mcsr);

EDTAPI void
edt_tdk78P2344_dump(EdtDev *edt_p, int chip);


EDTAPI void
edt_setup_c3_e3t3(EdtDev *edt_p, 
		int reset, 
		int transmit, 
		int loopback,
		int t3);

EDTAPI void
edt_16te3_set_chip(EdtDev *edt_p, int chip);

EDTAPI void
edt_setup_16te3_e3t3(EdtDev *edt_p, 
		int reset, 
		int transmit, 
		int loopback,
		int t3);

#endif
