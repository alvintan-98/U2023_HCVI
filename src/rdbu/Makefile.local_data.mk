include /vobs/lc-comp/cosmos/environment/make/base.mk

# RDBU executable to call
RDBU_EXE := /vobs/release/$(ARCH_NAME)/bin/rdbu

# Initial storage of input data for $(RDBU_EXE)
RDBU_DB = /vobs/src/rdbu/database

# Files loaded by RDBU executable
DAT_FILES := $(wildcard $(RDBU_DB)/*.dat)

# Manuals related variables
FX1_MAN_GEN_DIR := /vobs/src/rdbu/working/help_doc/FX1

MAN_GEN_FILES := reg_manual
MAN_LOCAL_DIR := /vobs/src/rdbu/local/help_doc

FX1_MAN_GEN_PS := $(MAN_GEN_FILES:%=$(FX1_MAN_GEN_DIR)/ps/%)
FX1_MAN_GEN_TEXT := $(MAN_GEN_FILES:%=$(FX1_MAN_GEN_DIR)/text/%)

FX1_MAN_LOCAL_PS := $(MAN_GEN_FILES:%=$(MAN_LOCAL_DIR)/FX1_%.ps)
FX1_MAN_LOCAL_TEXT := $(MAN_GEN_FILES:%=$(MAN_LOCAL_DIR)/FX1_%.text)

MAN_GEN_FILES := \
	$(FX1_MAN_GEN_PS) \
	$(FX1_MAN_GEN_TEXT) \

MAN_LOCAL_FILES := \
	$(FX1_MAN_LOCAL_PS) \
	$(FX1_MAN_LOCAL_TEXT) \

############################################################
# All/stage registry files related variables
# These files are generated under their direct names, no renaming is needed, so they may be
# created right in local/include

RDBU_LOCAL_INCLUDE := /vobs/src/rdbu/local/include

INC_LOCAL_DIR := /vobs/src/rdbu/local/include
ALLREG_LOCAL_FILES := \
	$(RDBU_LOCAL_INCLUDE)/reg_arrays.h \
	$(RDBU_LOCAL_INCLUDE)/ALL_register_names.h \
	$(RDBU_LOCAL_INCLUDE)/VX6_STAGE3_register_names.h \

# Targets to create common/stage reg files
local_allreg: $(ALLREG_LOCAL_FILES)

clean::
	$(RM) -f $(ALLREG_LOCAL_FILES)

$(RDBU_LOCAL_INCLUDE)/reg_arrays.h $(RDBU_LOCAL_INCLUDE)/ALL_register_names.h: $(DAT_FILES)
	$(RM) -f $(RDBU_LOCAL_INCLUDE)/reg_arrays.h
	$(RM) -f $(RDBU_LOCAL_INCLUDE)/ALL_register_names.h
	cd $(RDBU_LOCAL_INCLUDE) ; LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(RDBU_EXE) $(RDBU_DB) stage1_include -t NA

# VX6_STAGE3_register_names.h depends on VX6_register_names.h and FX1_registernames.h 
# The input files are copied from the FX1 and VX6 subdirectories

	$(RM) -f $@
	cd /vobs/src/rdbu/local/include ; LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(RDBU_EXE) $(RDBU_DB) gen_common_reg_file -t FX1

############################################################
# REG_GEN_HEADERS (4 files) are created in /vobs/src/rdbu/working/sources/FX1 (and VX6)
# The "FX1_" or "VX6_" prefix is added when it is copied into local/include/FX1
# The final destination is /vobs/src/include/FX1/FX1_* (and VX6/VX6_*)

REG_GEN_FILES := extreg.h regsim.h reg_global.h reg_test.h
FX1_REG_GEN_DIR := /vobs/src/rdbu/working/sources/FX1
VX6_REG_GEN_DIR := /vobs/src/rdbu/working/sources/VX6
FX1_REG_GEN_FILES := $(REG_GEN_FILES:%=$(FX1_REG_GEN_DIR)/%)
VX6_REG_GEN_FILES := $(REG_GEN_FILES:%=$(VX6_REG_GEN_DIR)/%)
FX1_REG_GEN_OUTPUTS := $(REG_GEN_FILES:%=$(RDBU_LOCAL_INCLUDE)/FX1/FX1_%)
VX6_REG_GEN_OUTPUTS := $(REG_GEN_FILES:%=$(RDBU_LOCAL_INCLUDE)/VX6/VX6_%)

reg_gen_headers:: $(FX1_REG_GEN_FILES) $(FX1_REG_GEN_OUTPUTS)
reg_gen_headers:: $(VX6_REG_GEN_FILES) $(VX6_REG_GEN_OUTPUTS)

clean::
	$(RM) -f $(FX1_REG_GEN_FILES) $(FX1_REG_GEN_OUTPUTS)
	$(RM) -f $(VX6_REG_GEN_FILES) $(VX6_REG_GEN_OUTPUTS)

$(FX1_REG_GEN_DIR)/reg_global.h $(FX1_REG_GEN_DIR)/reg_test.h: $(DAT_FILES)
	$(RM) -f $(FX1_REG_GEN_DIR)/reg_global.h $(FX1_REG_GEN_DIR)/reg_test.h
	cd $(FX1_REG_GEN_DIR) ; LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(RDBU_EXE) $(RDBU_DB) pcbb -t FX1

$(VX6_REG_GEN_DIR)/reg_global.h $(VX6_REG_GEN_DIR)/reg_test.h: $(DAT_FILES)
	$(RM) -f $(VX6_REG_GEN_DIR)/reg_global.h $(VX6_REG_GEN_DIR)/reg_test.h
	cd $(VX6_REG_GEN_DIR) ; LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(RDBU_EXE) $(RDBU_DB) pcbb -t VX6

$(FX1_REG_GEN_DIR)/extreg.h $(FX1_REG_GEN_DIR)/regsim.h: $(DAT_FILES)
	$(RM) -f $(FX1_REG_GEN_DIR)/extreg.h $(FX1_REG_GEN_DIR)/regsim.h
	cd $(FX1_REG_GEN_DIR) ; LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(RDBU_EXE) $(RDBU_DB) simulator -t FX1

$(VX6_REG_GEN_DIR)/extreg.h $(VX6_REG_GEN_DIR)/regsim.h: $(DAT_FILES)
	$(RM) -f $(VX6_REG_GEN_DIR)/extreg.h $(VX6_REG_GEN_DIR)/regsim.h
	cd $(VX6_REG_GEN_DIR) ; LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(RDBU_EXE) $(RDBU_DB) simulator -t VX6

$(RDBU_LOCAL_INCLUDE)/FX1/FX1_%: /vobs/src/rdbu/working/sources/FX1/%
	$(copy-file)

$(RDBU_LOCAL_INCLUDE)/VX6/VX6_%: /vobs/src/rdbu/working/sources/VX6/%
	$(copy-file)

############################################################
# SRC_GEN_HEADERS (4 files) are created in /vobs/src/rdbu/working/sources/FX1 (and VX6)
# The "FX1_" or "VX6_" prefix is added when it is copied into local/include/FX1
# The final destination is /vobs/src/include/FX1/FX1_* (and VX6/VX6_*)

clean::

$(RDBU_LOCAL_INCLUDE)/FX1/FX1_%: /vobs/src/rdbu/working/sources/FX1/%
	$(copy-file)

$(RDBU_LOCAL_INCLUDE)/VX6/VX6_%: /vobs/src/rdbu/working/sources/VX6/%
	$(copy-file)

$(RDBU_LOCAL_GENED_C)/FX1_%.cxx: $(FX1_SRC_GEN_DIR)/%.cxx
	$(copy-file)

############################################################

# Comparison related variables
DIFFTOOL := /vobs/src/rdbu/local/DiffAndCheckout

executable:: local_doc reg_gen_headers local_allreg

# This target will still do the comparison thing...only not as part
# of the build, but part of /user/tools/bld_utils/bin/xdb_doc_update_check
# -brinaldo 2012-04-21
update_check:   diff

# Comparison target (diffonly mode)
diff: $(DIFFTOOL)
	$(DIFFTOOL) --diffonly

############################################################
# Targets to create manuals
local_doc: $(MAN_GEN_FILES) $(MAN_LOCAL_FILES)

$(MAN_LOCAL_DIR)/FX1_%.ps: $(FX1_MAN_GEN_DIR)/ps/%
	$(copy-file)

$(MAN_LOCAL_DIR)/FX1_%.text: $(FX1_MAN_GEN_DIR)/text/%
	$(copy-file)

$(FX1_MAN_GEN_PS): $(RDBU_DB)/FX1_boards.dat
	$(RM) -f $(FX1_MAN_GEN_PS)
	cd $(FX1_MAN_GEN_DIR)/ps ; LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(RDBU_EXE) $(RDBU_DB) manual -t FX1

$(FX1_MAN_GEN_TEXT): $(RDBU_DB)/FX1_boards.dat
	$(RM) -f $(FX1_MAN_GEN_TEXT)
	cd $(FX1_MAN_GEN_DIR)/text ; LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(RDBU_EXE) $(RDBU_DB) text -t FX1

clean::
	$(RM) -f $(MAN_LOCAL_FILES)
	$(RM) -f $(MAN_GEN_FILES)
