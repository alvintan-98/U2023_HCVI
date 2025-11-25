include /vobs/lc-comp/cosmos/environment/make/base.mk
TARGET := QtmuCalibration
include /vobs/lc-comp/cosmos/environment/make/cx_diag.mk

MY_EXTRA_TARGETS:= QtmuVerify
MY_EXTRA_LIBRARIES:= $(patsubst %,$(LIB_DEST)/%,$(MY_EXTRA_TARGETS))

CPPINCS += \
	-isystem $(BOOST_DIR)/include \

# this rule must be after the one in library.mk
library:: $(MY_EXTRA_LIBRARIES)

$(MY_EXTRA_LIBRARIES): $(LIB_DEST)/$(TARGET)
	$(RM) -f $@
	ln -s $(notdir $<) $@

clean::
	$(RM) -f $(MY_EXTRA_LIBRARIES)

