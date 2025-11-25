//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Ivan-Pierre Batinic
// Module: GPMath.hxx
// Created: Jun 20, 1996
// Description:
//
//   This is a set of general purpose macros.
//
//                                 <<IPB>>

#ifndef GPMATH_HXX
#define GPMATH_HXX

#ifndef ABS
#define ABS(_v_) (((_v_) > 0)? (_v_) : -(_v_))
#endif
#ifndef MIN
#define MIN(_x_,_y_) (((_x_) > (_y_))? (_y_) : (_x_))
#endif
#ifndef MAX
#define MAX(_x_,_y_) (((_x_) > (_y_))? (_x_) : (_y_))
#endif

#define IN_RANGE(_v_,_l_,_u_) (((_v_) >= (_l_)) && ((_v_) <= (_u_)))
#define BETWEEN(_v_,_l_,_u_) (((_v_) > (_l_)) && ((_v_) < (_u_)))

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

