include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPSOURCES := \
	mathSUT.cpp

CPPDEFS:= -DC_PLUSPLUS
CPPINCS := 

COPY_FILES := $(wildcard *.err)

#warning: inverse dependency order is important
LIBS:=	\
	-lltxcmath\
#	-lltxcmklmath\

LIBPATHS := 

#.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
