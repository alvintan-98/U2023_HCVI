# This file depends on data defined in base.mk and paths.mk


ifeq "$(DO_GPROF)" "text"
    INSTRUMENTATION_CPPFLAGS += -pg -fno-inline
    INSTRUMENTATION_LDFLAGS  += -pg
endif
