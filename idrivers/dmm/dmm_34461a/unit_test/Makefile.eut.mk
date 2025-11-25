include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)

COPY_FILES := $(wildcard *EUT.err.* *EUT.uno)

CPPDEFS :=

CPPINCS := \
	-I/vobs/diags \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \

LIBPATHS := \

LIBS :=

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
