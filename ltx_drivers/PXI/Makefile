include ..\..\build\make\base.mk
include ..\..\build\Windows\Packages\version.mk

VIEW := $(shell cleartool.exe pwv -short)

export KEYWORDS=Build:$(BUILDNAME);View:$(VIEW)
export RELEASE_DIR=$(VOBS)\ltx_drivers\PXI\src
export DIR_PACKAGES=$(VOBS)\ltx_drivers\PXI\packages
export RELEASE_DIR_PACKAGES=$(VOBS)\release\$(ARCH_NAME)\packages
export INSTALLDIR_ID=InstallDir

build::
	if exist $(DIR_PACKAGES) rd /s /q $(DIR_PACKAGES)
	$(WIX_DIR)\heat.exe dir $(RELEASE_DIR) -o PxiScpi_release.wxs -scom -frag -srd -sreg -gg -cg PxiScpiId -dr $(INSTALLDIR_ID) -var env.RELEASE_DIR
	$(WIX_DIR)\candle.exe -arch x64 PxiScpi.wxs PxiScpi_release.wxs
	# Copy this local due to bug in light.exe not liking UNC or relative paths with -ext option
	copy /y $(WIX_DIR)\WixUtilExtension.dll $(VOBS)\ltx_drivers\PXI\WixUtilExtension.dll
	$(WIX_DIR)\light.exe -sval PxiScpi.wixobj PxiScpi_release.wixobj -o $(DIR_PACKAGES)\PxiScpi.$(MAJORVER).$(MINORVER).$(BUILDID).msi -ext $(VOBS)\ltx_drivers\PXI\WixUtilExtension.dll
	if not exist $(RELEASE_DIR_PACKAGES) md $(RELEASE_DIR_PACKAGES)
	copy /y $(DIR_PACKAGES)\PxiScpi.$(MAJORVER).$(MINORVER).*.* $(RELEASE_DIR_PACKAGES)
