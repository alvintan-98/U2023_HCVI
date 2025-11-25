include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPSOURCES:= $(wildcard *SUT.cpp)

CPPINCS:= \

#warning: inverse dependency order is important
LIBS:= -ldatabuffer -lCap

#.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
