OPTIMIZATION_LEVEL := -O3

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := stgcore_lsp

PCH = PCH.h

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-isystem $(RAPIDJSON_DIR) \

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden

CPPSOURCES := common.cpp convert.cpp protocol.cpp servers.cpp LSPInterface.cpp CompileCommands.cpp

LIBS := \
	-Wl,--no-undefined \
	-lstgcore_jsonrpc \
	-lboost_unison_filesystem \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
