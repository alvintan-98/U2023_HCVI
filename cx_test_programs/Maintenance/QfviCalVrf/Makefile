include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \

TARGET := QfviCalibration

include /vobs/lc-comp/cosmos/environment/make/cx_diag.mk

MY_EXTRA_TARGETS:= QfviVerify
MY_EXTRA_LIBRARIES:= $(patsubst %,$(LIB_DEST)/%,$(MY_EXTRA_TARGETS))

# this rule must be after the one in library.mk
library:: $(MY_EXTRA_LIBRARIES)

$(MY_EXTRA_LIBRARIES): $(LIB_DEST)/$(TARGET)
	$(RM) -f $@
	ln -s $(notdir $<) $@

clean::
	$(RM) -f $(MY_EXTRA_LIBRARIES)


