ifdef DO_GCOV
ifdef NO_GCOV
NO_RUNTEST := yes
endif
endif

ifdef DO_GPROF
ifdef NO_GPROF
NO_RUNTEST := yes
endif
endif

ifdef DO_VALGRIND
ifdef NO_VALGRIND
NO_RUNTEST := yes
endif
endif

ifdef DO_HELGRIND
ifdef NO_HELGRIND
NO_RUNTEST := yes
endif
endif

ifdef DO_CALLGRIND
ifdef NO_CALLGRIND
NO_RUNTEST := yes
endif
endif