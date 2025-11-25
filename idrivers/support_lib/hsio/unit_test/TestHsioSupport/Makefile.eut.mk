include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB

LIBS := -lhsio_support

COPY_FILES := $(wildcard *EUT.err *.uno unison_config.*) README.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
