include ../../make/base.mk
include version.mk

VIEW := $(shell cleartool.exe pwv -short)

export KEYWORDS=Build:$(BUILDNAME);View:$(VIEW)
export RELEASE_DIR=$(VOBS)\release\$(ARCH_NAME)
export RELEASE_DIR_BIN=$(VOBS)\release\$(ARCH_NAME)\bin
export RELEASE_DIR_PACKAGES=$(VOBS)\release\$(ARCH_NAME)\packages
export INSTALLDIR_ID=InstallDir

build::
	if exist $(RELEASE_DIR_PACKAGES) rd /s /q $(RELEASE_DIR_PACKAGES)
	$(QT_DIR)\bin\windeployqt.exe -webenginecore -webenginewidgets -quickwidgets -printsupport --list source $(RELEASE_DIR_BIN)\WorkspaceTool.exe
	copy $(LIBSSH2_DLL) $(RELEASE_DIR_BIN)
	copy $(LIBZLIB_DLL) $(RELEASE_DIR_BIN)
	copy $(UCRTLIB_DLL) $(RELEASE_DIR_BIN)
	copy qt.conf $(RELEASE_DIR_BIN)
	$(WIX_DIR)\heat.exe dir $(RELEASE_DIR_BIN) -o PETool_release.wxs -scom -frag -srd -sreg -gg -cg PEToolId -dr $(INSTALLDIR_ID) -var env.RELEASE_DIR_BIN
	$(WIX_DIR)\candle.exe -arch x64 PETool.wxs PETool_release.wxs
	$(WIX_DIR)\light.exe -sval PETool.wixobj PETool_release.wixobj -o $(RELEASE_DIR_PACKAGES)\PETool.$(MAJORVER).$(MINORVER).$(BUILDID).msi
