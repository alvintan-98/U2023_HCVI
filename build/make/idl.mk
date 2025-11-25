ifeq "$(OSTYPE)" "linux"
	include /vobs/lc-comp/cosmos/environment/make/idl.mk
else

IDLSOURCES := $(wildcard *.idl)
IDLCPP := $(IDLSOURCES:%.idl=%.cpp)

ifeq ($(origin RVOBS), undefined)
IDLCEXE := $(VOBS)\release\$(ARCH_NAME)\bin\idlc.exe
else
IDLCEXE := $(RVOBS)\release\$(ARCH_NAME)\bin\idlc.exe
endif

ifeq ($(origin CPPSOURCES), undefined)
	CPPSOURCES := $(sort $(wildcard *.cpp) $(IDLCPP))
endif

build:: $(IDLCPP)

%.cpp %.h: %.idl
	$(IDLCEXE) $?

endif
