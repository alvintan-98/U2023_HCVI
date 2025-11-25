# created 10/14/2013 sak - Makefile for GX1 DCV patterns.
# This Makefile simply copies the patterns as is
# from vobs source to the corresponding build dir for the customer. 
# The patterns for GX1 includes both timing cal and checkers.
# (Levels cal does not use patterns.)
# Note: pattern files in GX1 have a ".xml" suffix, not a ".pat" suffix.

include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

_PATTERNS := \
	GX1_TCal_DriveAlignment_Patterns.xml \
	GX1_TCal_CompareAlignment_Patterns.xml \
	GX1_Chk_Pattern.xml \

COPY_SOURCES := \
	$(wildcard *.xml) \
	$(_PATTERNS) \

COPY_DEST := \
	$(ARCH_DEST)/plugins/diagnostics/patterns/gx1/$(DIAGNOSTICS_REVISION)

# NOTEA - The rules to generate the pattern ".xml" files
# must be above the include of main/copy.mk

# The Timing Cal patterns below for Drive and Compare Alignment

# Generate the pattern for 12 nodes (192 channels).
GX1_TCal_DriveAlignment_Patterns.xml: GX1_TCal_Drv_Gen_Pats.py
	./GX1_TCal_Drv_Gen_Pats.py -n 12

# Generate the pattern for 12 nodes (192 channels).
GX1_TCal_CompareAlignment_Patterns.xml: GX1_TCal_Cmp_Gen_Pats.py
	./GX1_TCal_Cmp_Gen_Pats.py -n 12

# The pattern below is for the Fail Counter Test.
# Generate the pattern for 192 channels.
GX1_Chk_Pattern.xml: GX1_Chk_Gen_Pats.py
	./GX1_Chk_Gen_Pats.py -n 192
	
# See NOTEA above.
include /vobs/lc-comp/cosmos/environment/make/copy.mk

clean::
	$(RM) -f $(_PATTERNS)

