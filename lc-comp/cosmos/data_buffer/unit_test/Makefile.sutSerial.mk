include /vobs/lc-comp/cosmos/environment/make/base.mk

SERIALTEST_PHASE := YES

# Library section
CPPSOURCES:= $(wildcard *SUTSerial.cpp)

CPPINCS:= \

#warning: inverse dependency order is important
LIBS:= -ldatabuffer -lCap

#.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
