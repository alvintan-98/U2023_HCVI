h37940
s 00006/00008/00038
d D 1.3 95/07/19 19:21:07 kts 4 3
c Intermediate save: file and about pop-ups
e
s 00003/00000/00043
d D 1.2 95/07/18 11:32:37 kts 3 1
c Restructing of UI classes: more pointers, etc.
e
s 00000/00000/00000
d R 1.2 95/07/13 11:08:19 Codemgr 2 1
c SunPro Code Manager data about conflicts, renames, etc...
c Name history : 1 0 traffic.h
e
s 00043/00000/00000
d D 1.1 95/07/13 11:08:18 kts 1 0
c date and time created 95/07/13 11:08:18 by kts
e
u
U
f e 0
t
T
I 1
#pragma ident   "%W%    %E% SMI"

// Copyright 1991, 1994 Sun Microsystems, Inc.  All Rights Reserved
 
//
// Freeway traffic-simulation control functions
//
//

class Vehicle;
I 3
class FreewayWindow;

extern void traffic_init(int, char **);
E 3

extern void traffic_start();
extern void traffic_stop();
D 4
extern void traffic_close();
E 4
extern void traffic_display();
extern void traffic_reset();
extern void traffic_clear();
D 4
extern void traffic_popup_display(int);
E 4
extern void traffic_popup_done();
I 4
extern void traffic_popup_display(int);
E 4
extern void traffic_generate();
extern void traffic_popup(Vehicle *);
extern void traffic_gap(int);
extern void traffic_time(int);
extern void traffic_state(int);
extern void traffic_class(int);
extern void traffic_randomize(int);
extern void traffic_position(char *);
extern void traffic_velocity(int);
extern void traffic_max_speed(int);
extern void traffic_step();
extern void traffic_remove();
extern void traffic_speed(int zone, int limit);
extern void traffic_force_popup_done();
extern void traffic_set_popup_values(Vehicle *);
extern void traffic_popup_scroll(Vehicle *);
D 4
extern void traffic_save();
extern void traffic_saveAs();
E 4
extern void traffic_cancel();
D 4
extern void traffic_do_load();
extern void traffic_load();
extern void traffic_load_save();
extern void traffic_story();
E 4
I 4
extern void traffic_do_load(char *);
extern void traffic_do_save(char *);
extern void traffic_file_close();

extern char *traffic_current_file;
E 4

E 1
