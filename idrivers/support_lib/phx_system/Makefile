include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET:= phxSystemSupport

CPPINCS:= \
  -I/vobs/idrivers \
  -I/vobs/lc-comp/core \
  -I/vobs/lc-comp/cosmos \

LIBPATHS:= -Wl,-rpath='$$ORIGIN'
LIBS:= -lCosmLib -lCoreLib -lTesterBus -lInstrGeneric

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
