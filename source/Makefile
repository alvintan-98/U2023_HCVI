
first_rule: lib1

UTL_DIR = \
	sys \
	embedded 

UTL_DIR_MAKERULE	= $(addsuffix /makerule, $(UTL_DIR))

lib1 lib3 unit_test appl_lib: $(UTL_DIR_MAKERULE)


$(UTL_DIR_MAKERULE):
	cd $(@D); $(MAKE) -k $(MAKECMDGOALS:subdir_%=%)


ifdef EVINBUILD

UTL_DIR_EVBUILD	= $(addsuffix /evbuild, $(UTL_DIR))

$(UTL_DIR_EVBUILD):
	$(dt)/getValueForIfCommand.sh UTL /vobs/$(@D) $(MAKECMDGOALS:subdir_%=%)

install_lib1 install_lib3 install_method subdir_install_include: $(UTL_DIR_EVBUILD)


install_test: $(UTL_DIR_EVBUILD)

else
install_lib1 install_lib3 install_test install_method subdir_install_include: $(UTL_DIR_MAKERULE)


endif

GLOBAL_USER_INCLUDE_PATH := /vobs/source/include/user
include /vobs/source/SourceInstallInclude.mk

install_include: \
	local_install_include \
	subdir_install_include

