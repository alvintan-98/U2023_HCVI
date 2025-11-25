OPTIMIZATION_LEVEL := -O3

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET  	:= stgcore_jsonrpc

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-isystem $(RAPIDJSON_DIR) \

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden

CPPSOURCES := jsonrpc.cpp process.cpp

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
