##############################################################################
#
# Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
# http://www.klgroup.com
#
# This file is provided for demonstration and educational uses only.
# Permission to use, copy, modify and distribute this file for
# any purpose and without fee is hereby granted, provided that the
# above copyright notice and this permission notice appear in all
# copies, and that the name of KL Group not be used in advertising
# or publicity pertaining to this material without the specific,
# prior written permission of an authorized representative of
# KL Group.
#
# KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
# OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
# TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
# PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
# DAMAGES SUFFERED BY USERS AS A RESULT OF USING, MODIFYING OR
# DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
#
##############################################################################
#
# SCCSID -- @(#)Makefile	1.21 00/03/22 KL Group Inc.
#

CPPFLAGS = -I$(XRTHOME)/include -I$(XRTHOME)/src/icons -I$(XRTHOME)/src/tools
CFLAGS = -g

RM   = rm -f
TARGETS.h = about_gf_xrt.h
TARGETS.c = about_gf_xrt.c
TARGETS.m = about_gf_xrt.make about_gf_xrt_main.c
TARGETS = $(TARGETS.c) $(TARGETS.h) $(TARGETS.m)

GRAPH_OBJ  = about_gf_xrt.o about_graph.o pdbox_graph.o mtgraph.o
GEAR_OBJ   = mtgear.o widgettips.o about_gear.o snapshot.o pdbox_gear.o
TABLE_OBJ  = about_table.o pdbox_table.o table_tools.o
3D_OBJ     = about_3d.o print_3d.o
FIELD_OBJ  = about_field.o
GAUGE_OBJ  = about_gauge.o mtgauge.o
COMMON_OBJ = motif_tools.o validate.o

LIBOBJ = $(TABLE_OBJ) $(GRAPH_OBJ) $(GEAR_OBJ) $(3D_OBJ) $(FIELD_OBJ) $(GAUGE_OBJ) $(COMMON_OBJ)

LIB  = tools
ILIB = lib$(LIB).a

.PRECIOUS: $(ILIB)

all: $(ILIB)

$(ILIB): $(LIBOBJ)
	for i in $?; do\
		if [ -f $$i ]; then list="$$list $$i"; fi;\
	done; \
	if [ -n "$$list" ]; then ar rv $@ $$list; ranlib $@; fi

clean:
	rm -f $(ILIB) $(LIBOBJ) $(TARGETS) core

# Inference rules

$(GAUGE_OBJ): $($@:.o=.c)
	if [ -f $(XRTHOME)/include/Xm/XrtGauge.h ]; then \
		$(CC) $(CFLAGS) $(CPPFLAGS) -c $(@:.o=.c) ;\
	fi

$(TABLE_OBJ): $($@:.o=.c)
	if [ -f $(XRTHOME)/include/Xm/XrtTable.h ]; then \
		$(CC) $(CFLAGS) $(CPPFLAGS) -c $(@:.o=.c) ;\
	fi

$(FIELD_OBJ): $($@:.o=.c)
	if [ -f $(XRTHOME)/include/Xm/XrtField.h ]; then \
		$(CC) $(CFLAGS) $(CPPFLAGS) -c $(@:.o=.c) ;\
	fi

$(3D_OBJ): $($@:.o=.c)
	if [ -f $(XRTHOME)/include/Xm/Xrt3d.h ]; then \
		$(CC) $(CFLAGS) $(CPPFLAGS) -c $(@:.o=.c) ;\
	fi

$(GRAPH_OBJ): $($@:.o=.c) $(TARGETS.c)
	if [ -f $(XRTHOME)/include/Xm/XrtGraph.h ]; then \
		$(CC) $(CFLAGS) $(CPPFLAGS) -c $(@:.o=.c) ;\
	fi

$(GEAR_OBJ): $($@:.o=.c) $(TARGETS.c)
	if [ -f $(XRTHOME)/include/Xm/XrtGear.h ]; then \
		$(CC) $(CFLAGS) $(CPPFLAGS) -c $(@:.o=.c) ;\
	fi

.XRT_xrt.c:
	if [ -f $(XRTHOME)/include/Xm/XrtGraph.h ]; then \
		$(XRTHOME)/bin/xrt_gmf $<; \
	fi

.XRT_xrt.h:
	if [ -f $(XRTHOME)/include/Xm/XrtGraph.h ]; then \
		$(XRTHOME)/bin/xrt_gmf $<; \
	fi

.XRT_xrt.res:
	if [ -f $(XRTHOME)/include/Xm/XrtGraph.h ]; then \
		$(XRTHOME)/bin/xrt_gmf $<; \
	fi

.XRT_xrt_main.c:
	if [ -f $(XRTHOME)/include/Xm/XrtGraph.h ]; then \
		$(XRTHOME)/bin/xrt_gmf $<; \
	fi

.SUFFIXES: .XRT _xrt.c _xrt.h _xrt.res _xrt_main.c
