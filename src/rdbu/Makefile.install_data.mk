include /vobs/lc-comp/cosmos/environment/make/base.mk

RDBU_DATA_DEST := $(ARCH_DEST)/../common/rdbu_data

RDBU_DATA_SRC := \
	ABDB            FACBX           IDDQP             SSBFX   TRIGNT \
	ABIF            FACFX           PECFX             SVI16   TSI500 \
	ADCU            FARM500         PECHF             SVI16B  TSINT \
	APSA            FARMNT          PECVX             SWDS    TSTD \
	APSB2           FLMYHF          PTRSNT            SWFFX   TSTI \
	APSB3                           PWRB              SWFVX \
	ASPUHR                          RCFX              SWFVX6 \
	AVLB                            rdbu.cntl         THBDHF \
	CBIFNT                          rdbu_post_header  TLBD \
	CPEC16          GLBIF                             TLBD3   \
	CPMU            GLOBAL          SAP               TLBD4   \
	                GLOBFX          SCPS              TMBD    VXBUF \
	                GLOBX           SDPS              TMBDFX \
	DUTP            GPEC            SHCOVI            TMBDX \
	DWBFNT          HSDC            SOVI              TMUFX \
	FACB            HSIO            SPPS              TPAT \
	FX1_boards.dat \
	FX1_rdbu.init \
	DNT_boards.dat \
	DNT_rdbu.init \
	\
	FX2_boards.dat \
	FX2_rdbu.init \
	VX4_boards.dat \
	VX4_rdbu.init \
	VX500_boards.dat \
	VX500_rdbu.init \
	VX6_boards.dat \
	VX6_rdbu.init \

RDBU_DATA_INSTALLED := $(RDBU_DATA_SRC:%=$(RDBU_DATA_DEST)/%)

MANUAL_FILES_SRC := \
	reg_manual/FX1_reg_manual.ps \
	reg_manual/FX1_reg_manual.text \

MANUAL_DIR_DEST := $(ARCH_DEST)/../common/help_doc/FX1
MANUAL_FILES_INSTALLED := $(MANUAL_FILES_SRC:reg_manual/%=$(MANUAL_DIR_DEST)/%)


postbuild:: $(RDBU_DATA_INSTALLED) $(MANUAL_FILES_INSTALLED)


$(RDBU_DATA_DEST)/%: database/%
	$(copy-file)


$(MANUAL_DIR_DEST)/%: reg_manual/%
	$(copy-file)


clean::
	$(RM) -f $(RDBU_DATA_INSTALLED) 
	$(RM) -f $(MANUAL_FILES_INSTALLED)
