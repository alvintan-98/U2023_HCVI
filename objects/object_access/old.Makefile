include /vobs/objects/ObjectCommon.mk
first_rule: lib1

# This makefile doesn't really do anything right now, needs to be fixed

UT_SUBDIRS := \
	$(SOURCE_HOME)/object_access/pin_type/unit_test \
	$(SOURCE_HOME)/object_access/pattern_group/unit_test \
	$(SOURCE_HOME)/object_access/pattern_map/unit_test \
	$(SOURCE_HOME)/object_access/memory_descriptor/unit_test \
	$(SOURCE_HOME)/object_access/adapterboard/unit_test

include $(SOURCE_HOME)/object_access/adapterboard/Makefile
include $(SOURCE_HOME)/object_access/memory_descriptor/Makefile
include $(SOURCE_HOME)/object_access/pattern_map/Makefile
include $(SOURCE_HOME)/object_access/pattern_group/Makefile
include $(SOURCE_HOME)/object_access/pattern/Makefile
include $(SOURCE_HOME)/object_access/pin_type/Makefile

include /vobs/objects/ObjectAccess.mk
