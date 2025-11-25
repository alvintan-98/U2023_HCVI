h02254
s 00000/00000/00034
d D 1.4 95/06/22 16:43:19 kts 5 4
c Motif of basic functionality: still problems with canvas size
e
s 00001/00001/00033
d D 1.3 94/11/23 11:56:35 kts 4 3
c get rid of file-name prefixes 
e
s 00009/00010/00025
d D 1.2 94/11/23 11:48:25 kts 3 1
c name and comment update
e
s 00000/00000/00000
d R 1.2 94/09/19 17:42:55 Codemgr 2 1
c SunPro Code Manager data about conflicts, renames, etc...
c Name history : 1 0 police.h
e
s 00035/00000/00000
d D 1.1 94/09/19 17:42:54 kts 1 0
c CodeManager Uniquification: police.h
c date and time created 94/09/19 17:42:54 by kts
e
u
U
f e 0
t
T
I 3
#pragma ident   "%W%    %E% SMI"

// Copyright 1991, 1994 by Sun Microsystems, Inc.  All Rights Reserved


E 3
I 1
#ifndef V_POLICE_H
#define V_POLICE_H
D 3

E 3
//
D 3
// v_police.H
E 3
I 3
// Header file for police class for "Freeway"
E 3
//
D 3
// Header file for police class for "highway".
//
// Written by Adam Finkelstein, summer 1991.
// Copyright 1991 by Sun Microsystems, Inc.
//
E 3

#include <stream.h>

D 4
#include "v_maniac.h"
E 4
I 4
#include "maniac.h"
E 4

#define CLASS_POLICE 4

D 3
class police : public maniac {
E 3
I 3
class Police : public Maniac {
E 3
 protected:
  int flash_state;		// state of flashing lights
  
 public:
D 3
  police (int = 0, int = 0, double = 0.0, double = 0.0);
E 3
I 3
  Police (int = 0, int = 0, double = 0.0, double = 0.0);
E 3

D 3
  virtual char   *classname()       { return "police"; }
E 3
I 3
  virtual char   *classname()       { return "Police"; }
E 3
  virtual int     classnum()        { return CLASS_POLICE; }
  virtual double  vehicle_length();
  virtual void    recalc_pos();
  virtual void    draw (Display *display, Drawable pix, GC gc, 
			int x, int y, int direction_right, int scale, 
			int xorg, int yorg, int selected);
};

#endif
E 1
