CXX_IS_CLANG := yes

include /vobs/lc-comp/cosmos/environment/make/base.mk

# Override CPPFLAGS for clang
# Send over MBITS here as we replace it below
CPPFLAGS := $(shell $(LLVM_CONFIG) --cxxflags) -DMBITS=$(MBITS)

# Override GCC with clang to use clang libraries

TARGET := preprocessor

CPPSOURCES := \
	main.cpp \
	bifHandlers.cpp \
	bifGenerators.cpp \
	enumHandlers.cpp \
	enumGenerators.cpp \
	functionHandlers.cpp \
	functionGenerators.cpp \
	diagUnitHandlers.cpp \
	literals.cpp \
	matchers.cpp \
        literalHandlers.cpp

CPPINCS := \
	-I/vobs/source/include/user

LIBS += -fuse-ld=lld
LIBS += -fPIC -rdynamic -fvisibility-inlines-hidden -Werror=date-time -fcolor-diagnostics
LIBS += $(shell $(LLVM_CONFIG) --ldflags)
LIBS += \
	-lclangBasic \
	-lclangTooling \
	-lclangASTMatchers \
	-lclangFormat \
	-lclangFrontend \
	-lclangDriver \
	-lclangParse \
	-lclangSerialization \
	-lclangSema \
	-lclangEdit \
	-lclangAnalysis \
	-lclangToolingCore \
	-lclangAST \
	-lclangRewrite \
	-lclangLex \
	-lclangBasic \
	-lclangToolingInclusions \

LIBS += -static-libstdc++
LIBS += $(shell $(LLVM_CONFIG) --system-libs --libs frontendopenmp option)

# Clang uses O3, we can too - llvm-config adds it itself
# but it always adds it, so we can overwrite it for debug
ifneq "$(BUILD_TYPE)" "dbg"
	OPTIMIZATION_OPTIONS := -DNDEBUG
else
# Note that we remove -DDEBUG here because LLVM decided to define it themselves in a header.
# It makes some sense in that NDEBUG is meant to be the macro to define debug vs non-debug,
# but it's still annoying.
	OPTIMIZATION_OPTIONS := -g -ggdb -O0 -fstandalone-debug
endif

CPPOBJECTS := $(CPPSOURCES:%.cpp=$(LOCAL_DEST)/%.o)
CPPFLAGS += -Wall 

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

# Everything is built in prebuild stage because later components
# need the preprocessor in the compile and/or library stages. 

prebuild:: $(BIN_DEST)/$(TARGET)
