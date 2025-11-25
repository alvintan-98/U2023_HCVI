include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/source \
	-I/vobs/source/plugins/include \
    -I/vobs/source/plugins/include/dev

UNSO_SOURCES := MidTestSource.cpp MakeReadyParamCheck.cpp

LIBS := -lplugins -lboost_unison_filesystem -lstgcore_comm_utils

include /vobs/lc-comp/cosmos/environment/make/sut.mk

buildtest:: \
	plugins/libMyPlugin.so \
	plugins/libMakeReadyParamCheck.so \

plugins/libMyPlugin.so: $(LOCAL_DEST)/libMidTestSource.un.so
	$(copy-file)

plugins/libMakeReadyParamCheck.so: $(LOCAL_DEST)/libMakeReadyParamCheck.un.so
	$(copy-file)

clean::
	$(RM) -rf plugins


