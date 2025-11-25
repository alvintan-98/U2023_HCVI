#ifndef EV_HSIO_ENUMS_H
#define EV_HSIO_ENUMS_H

#include "mtplib/evx_typedefs.hxx"

enum ev_RTLS_serdes_jitter_type {
  EV_SERDES_JITTER_SINE,			/* sine jitter, default */
  EV_SERDES_JITTER_TRIANGLE,			/* triangle jitter */
  EV_SERDES_JITTER_SQUARE,			/* squre jitter */
  EV_SERDES_NO_JITTER = TR_NO_INT		/* NOP the parameter */
};

#endif          /* ifndef EV_HSIO_ENUMS_H */

