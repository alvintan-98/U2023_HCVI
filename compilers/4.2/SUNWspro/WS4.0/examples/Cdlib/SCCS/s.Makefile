h23781
s 00000/00010/00013
d D 1.6 96/10/07 12:56:58 tor 7 6
c Removed demo-targets (fix, reset)
e
s 00008/00002/00015
d D 1.5 96/05/10 15:47:03 daveng 6 5
c Added clean target
e
s 00001/00001/00016
d D 1.4 93/10/26 11:20:04 spdemo 5 4
c Add test to "sccs unedit" in reset target
e
s 00011/00000/00006
d D 1.3 93/10/14 11:55:50 shiffman 4 3
c Added fix and reset targets for Debugger demo.
e
s 00002/00000/00004
d D 1.2 93/10/06 10:37:15 shiffman 3 1
c Added default target: Cdlib
c 
e
s 00000/00000/00000
d R 1.2 93/09/01 12:52:54 Codemgr 2 1
c SunPro Code Manager data about conflicts, renames, etc...
c Name history : 1 0 Makefile
e
s 00004/00000/00000
d D 1.1 93/09/01 12:52:53 shiffman 1 0
c date and time created 93/09/01 12:52:53 by shiffman
e
u
U
f e 0
t
T
I 1
D 6
CFLAGS=-g
CCFLAGS=-g
E 6
I 6
CFLAGS=-g -xsb
CCFLAGS=-g -sb
E 6

.KEEP_STATE:
I 3

Cdlib:
I 4

D 7
fix:
	@if [ ! -w Cdlib.c ]; then sccs edit Cdlib.c >/dev/null; fi
	@cp .Cdlib.c Cdlib.c
	@touch Cdlib.c

reset:
	@if [ -f Cdlib ]; then rm Cdlib 2>/dev/null; fi
D 5
	@sccs unedit Cdlib.c >/dev/null 2>&1
E 5
I 5
	@if [ -w Cdlib.c ]; then sccs unedit Cdlib.c >/dev/null 2>&1; fi
E 5
	@make -s Cdlib
I 6

E 7
clean:
	@-sccs clean
	@-$(RM) -rf .sb Cdlib \
	  *.BAK *.delta core .prof .nm mon.out \
	  *.tcov *.d tags *~
E 6

E 4
E 3
E 1
