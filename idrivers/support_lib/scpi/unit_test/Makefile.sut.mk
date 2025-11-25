include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPSOURCES := \
	scpiSUT.cpp

CPPDEFS:= -DC_PLUSPLUS
CPPINCS := 

COPY_FILES := $(wildcard *.err)

#warning: inverse dependency order is important
LIBS:=	\
	-lscpi_support\

LIBPATHS := 

#.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
