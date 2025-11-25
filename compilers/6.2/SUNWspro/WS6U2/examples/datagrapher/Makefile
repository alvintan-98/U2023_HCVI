#  Copyright 2000,2001 Sun Microsystems, Inc. All Rights Reserved

FFLAGS =-g -silent
CFLAGS =-g

all:  dg_cexamp dg_fexamp

dg_cexamp: 
	$(LINK.c) -o dg_cexamp dg_cexamp.c -lm

dg_fexamp: 
	$(LINK.f) -o dg_fexamp dg_fexamp.f -lm

clean:
	@rm -rf dg_cexamp dg_fexamp tags *~ *%

recompile: clean all



