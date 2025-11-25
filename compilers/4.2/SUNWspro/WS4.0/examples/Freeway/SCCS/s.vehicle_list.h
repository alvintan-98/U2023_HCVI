h22159
s 00000/00000/00042
d D 1.3 95/06/22 16:43:26 kts 4 3
c Motif of basic functionality: still problems with canvas size
e
s 00021/00018/00021
d D 1.2 94/11/23 11:48:28 kts 3 1
c name and comment update
e
s 00000/00000/00000
d R 1.2 94/09/19 17:42:57 Codemgr 2 1
c SunPro Code Manager data about conflicts, renames, etc...
c Name history : 1 0 vehicle_list.h
e
s 00039/00000/00000
d D 1.1 94/09/19 17:42:56 kts 1 0
c date and time created 94/09/19 17:42:56 by kts
e
u
U
f e 0
t
T
I 3
#pragma ident   "%W%    %E% SMI"

// Copyright 1994 Sun Microsystems, Inc.  All Rights Reserved

E 3
I 1
#ifndef VEHICLE_LIST_H
#define VEHICLE_LIST_H

#include <stream.h>
#include <string.h>

#include "vehicle.h"

D 3
typedef vehicle * vehicleP;
E 3

D 3
class list {
E 3
I 3
class List {
E 3
 protected:
D 3
  list *n, *p;			// next and previous
  vehicleP v;			// this vehicle
E 3
I 3
  List *n, *p;			// next and previous
  Vehicle *v;			// this vehicle
E 3

 public:
D 3
  list()              { n = p = this; v = 0; }
  vehicleP value()    { return v; }
E 3
I 3
  List()              { n = p = this; v = 0; }
  Vehicle *value()    { return v; }
E 3
  int      hasValue() { return (this && v); }
  int      isEmpty()  { return (n == this); }
D 3
  list *   first()    { return n; }
  list *   last()     { return p; }
  list *   next()     { return n; }
  list *   prev()     { return p; }
  list *   next   (vehicleP);
  list *   prev   (vehicleP);
  list *   find   (vehicleP);
  void     remove (vehicleP);
  void     append (vehicleP);
  void     prepend(vehicleP);
  void     insert (vehicleP);
E 3
I 3
  List *   first()    { return n; }
  List *   last()     { return p; }
  List *   next()     { return n; }
  List *   prev()     { return p; }
  List *   next   (Vehicle*);
  List *   prev   (Vehicle*);
  List *   find   (Vehicle*);
  void     remove (Vehicle*);
  void     append (Vehicle*);
  void     prepend(Vehicle*);
  void     insert (Vehicle*);
E 3
};

#define insertAfter  prepend
#define insertBefore append

D 3
ostream & operator<< (ostream &, list &);
E 3
I 3
ostream & operator<< (ostream &, List &);
E 3

#endif
E 1
