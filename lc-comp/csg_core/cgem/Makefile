# The following two are needed for part of the build, will be automatied shortly.
# mkdir -p /vobs/lc-comp/csg_core/cgem/equipLib/cgemSIM/libcgemSIM/Debug/Linux/common
# mkdir -p /vobs/lc-comp/csg_core/cgem/equipLib/cgemSIM/libcgemSIM/Debug/common

.DEFAULT: 
	+cd hsmslib                        && $(MAKE) $@
	+cd amcl_threads                   && $(MAKE) $@
	+cd secsapi                        && $(MAKE) $@
	+cd cgemapi2                       && $(MAKE) $@
	+cd cgemNoGuiLib                   && $(MAKE) $@

#	+cd equipLib/cgemSIM/libcgemSIM    && $(MAKE) $@

#	+cd cgemGUI                        && $(MAKE) $@
#	+cd csc_cgem_hif		   && $(MAKE) $@
#	+cd hifcon			   && $(MAKE) $@
#
#
#	+@cd equipLib/cgemD10/libcgemD10    && $(MAKE) -s $@
#	+@cd testProgs/DMD/myMultiTest/prog && $(MAKE) -s $@

# Added some vob defaults.
# -include ../../csg_build/makeTemplates/makefile.baseLocations
# Pick up correct g++32 for enVision builds if TESTER_TYPE is not already set.
# TESTER_TYPE?=enVision
# TESTER_TYPE?=unison
# -include $(CSG_BUILD)/makeTemplates/makefile.defs

# Origional Makefile was using +make instead of $(MAKE)
# this switched the make from clearmake (if choosen) to gmake.
# The selected make system should be caried through.

# just_a_target:;	$(MAKE) TESTER_TYPE=$(TESTER_TYPE) all
just_a_target:;	$(MAKE) all


