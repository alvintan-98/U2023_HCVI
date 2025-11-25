# Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#
# Makefile for wrap example (Sparc machine)
#

OFLAGS = -g -xsb 

OPTS = $(OFLAGS) 

TARGETS= wrap 

SRCS= wrap.c \
	$(NULL)

OBJS= wrap.o \
	$(NULL)

default all:
	@$(MAKE) $(TARGETS)

wrap: $(SRCS)
	-cc $(OPTS) -o wrap $(SRCS)

clean:
	@-$(RM) -rf .sb *.BAK *.delta core \
	$(TARGETS) $(OBJS) \
	.prof .nm mon.out *.tcov  \
	*.d tags *~ $(TAG_FILE) SunWS_cache
