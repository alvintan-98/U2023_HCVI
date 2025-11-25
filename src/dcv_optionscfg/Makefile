include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := dcv_optionscfg

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden
CXXFLAGS += -Wall -Wextra

CPPSOURCES := \
	details.cpp \
	DCVOptions.cpp \
	dcv_options.cfg/Instruments.cpp \
	dcv_options.cfg/Instruments_HSI2x.cpp \
	dcv_options.cfg/Instruments_DPIN96.cpp \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-isystem /vobs/source/third_party/cpptoml

LIBS := \
	-lboost_unison_filesystem \
	-Wl,--no-undefined \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
