include /vobs/lc-comp/cosmos/environment/make/base.mk

# Force to use threading execMode where possible, do not auto-tune away.
export UTL_PROPERTY_EXECMODE := 2

TEST_EXES	:= TestPerf.ut

CPPSOURCES := TestPerf.cpp \

UTSO_SOURCES := TestPerfLib.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/common/unit_test/MTPerformance/idriver/required/gperf/apps/ \
	-I/vobs/bifs \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \

xxxINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \

COPY_FILES := \
	TestPerf.uno \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
