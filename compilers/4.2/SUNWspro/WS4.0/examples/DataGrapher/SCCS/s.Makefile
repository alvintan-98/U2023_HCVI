h24024
s 00020/00000/00000
d D 1.1 96/05/21 12:57:00 jjw 1 0
c 
e
u
U
f b 
f e 0
t
T
I 1
FFLAGS =-g -silent
CFLAGS =-g

.KEEP_STATE:

all:  dg_cexamp dg_fexamp

dg_cexamp: 
	$(LINK.c) -o dg_cexamp dg_cexamp.c -lm

dg_fexamp: 
	$(LINK.f) -o dg_fexamp dg_fexamp.f -lm

clean:
	@rm -rf dg_cexamp dg_fexamp tags *~ *%

recompile: clean all



E 1
