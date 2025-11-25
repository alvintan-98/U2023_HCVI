
#
# Copyright (c) 1996,1997, by Sun Microsystems, Inc.
# All Rights Reserved
#
#ident	"@(#)Makefile	1.9	97/04/07 SMI"
#

TOP= ..

include Makefile.master
.SUFFIXES:
.KEEP_STATE:

MOD=stb
INST=sparc

OBJS=	stb.o

MOD_CONF= $(MOD:%=%.conf)

all: $(MOD)

include Makefile.driver

CFLAGS += -D$(INST) $(ENVCPPFLAGS1) $(ENVCPPFLAGS2)

