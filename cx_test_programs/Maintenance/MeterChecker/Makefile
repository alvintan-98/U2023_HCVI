include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/diags \

LIBPATHS += \
	-L$(ARCH_DEST)/plugins/idrivers/required/dmm/diag/$(IDRIVERS_REVISION) \

LIBS := \
	-lDMDcscCommon \

include /vobs/lc-comp/cosmos/environment/make/cx_diag.mk

