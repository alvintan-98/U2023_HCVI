include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := 
CSOURCES :=

CPPFLAGS +=
OPTIMIZATION_OPTIONS :=
CPPDEFS :=
PCHINC :=

CPPINCS := \
	-I. \
	-I/vobs/src/include \
	-I/vobs/release/include \


CXXSOURCES := \
	GetCustomer_Ev_exec_Patches.cxx

include /vobs/lc-comp/cosmos/environment/make/compile.mk

TARGET := customer_ev_exec

LDFLAGS +=
LIBPATHS :=
LIBS :=

include /vobs/lc-comp/cosmos/environment/make/library.mk
