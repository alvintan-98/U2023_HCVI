h09777
s 00000/00000/00034
d D 1.4 95/06/22 16:43:19 kts 5 4
c Motif of basic functionality: still problems with canvas size
e
s 00006/00005/00028
d D 1.3 94/11/23 11:56:35 kts 4 3
c get rid of file-name prefixes 
e
s 00006/00007/00027
d D 1.2 94/11/23 11:48:25 kts 3 1
c name and comment update
e
s 00000/00000/00000
d R 1.2 94/09/19 17:42:54 Codemgr 2 1
c SunPro Code Manager data about conflicts, renames, etc...
c Name history : 1 0 maniac.h
e
s 00034/00000/00000
d D 1.1 94/09/19 17:42:53 kts 1 0
c date and time created 94/09/19 17:42:53 by kts
e
u
U
f e 0
t
T
I 4
#pragma ident   "%W%    %E% SMI"

// Copyright 1991, 1994 Sun Microsystems, Inc.  All Rights Reserved

E 4
I 1
#ifndef V_MANIAC_H
#define V_MANIAC_H

//
D 4
// v_maniac.H
E 4
//
D 4
// Header file for maniac class for "highway".
E 4
I 4
// Header file for maniac class for "Freeway"
E 4
//
D 3
// Written by Adam Finkelstein, summer 1991.
// Copyright 1991 by Sun Microsystems, Inc.
E 3
I 3
D 4
// Copyright 1991, 1994 by Sun Microsystems, Inc.
E 3
//
E 4

#include <stream.h>

#include "vehicle.h"
D 4
#include "v_sports.h"
E 4
I 4
#include "sports.h"
E 4

#define CLASS_MANIAC 3

D 3
class maniac : public sports_car {
E 3
I 3
class Maniac : public Sports_car {
E 3
 protected:
  
 public:
D 3
  maniac (int = 0, int = 0, double = 0.0, double = 0.0);
E 3
I 3
  Maniac (int = 0, int = 0, double = 0.0, double = 0.0);
E 3

D 3
  virtual char   *classname()       { return "maniac"; }
E 3
I 3
  virtual char   *classname()       { return "Maniac"; }
E 3
  virtual int     classnum()        { return CLASS_MANIAC; }

D 3
  virtual void    check_lane_change(vehicle *in_front, void *neighbors);
  virtual double  optimal_dist (vehicle *in_front);
E 3
I 3
  virtual void    check_lane_change(Vehicle *in_front, void *neighbors);
  virtual double  optimal_dist (Vehicle *in_front);
E 3
  virtual int     limit_speed (int limit);
};

#endif
E 1
