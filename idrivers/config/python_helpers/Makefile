include /vobs/lc-comp/cosmos/environment/make/base.mk

#------------------------------------
# Our deliverable:

prebuild:: \
	$(ARCH_DEST)/python/ConfigDisplay.py \
	$(ARCH_DEST)/python/EventDisplay.py \
	$(ARCH_DEST)/python/CapConfigUpdater.py \
	$(ARCH_DEST)/python/LoadFpga.py \
	$(ARCH_DEST)/python/LoadSvf.py \
	$(ARCH_DEST)/python/HSI2xRestoreDefault.py \
	$(ARCH_DEST)/python/ReadSensor.py \
	$(ARCH_DEST)/python/ScrubBootConfig.py \
	$(ARCH_DEST)/python/loadSbFlash.py \
	$(TARGET_DEST)/inhouse/python/BusSmash.py \
	$(TARGET_DEST)/inhouse/python/jtagScan.py \
	$(TARGET_DEST)/inhouse/python/LoadFpga.py \
	$(TARGET_DEST)/inhouse/python/LoadSvf.py \
	$(TARGET_DEST)/inhouse/python/HSI2xRestoreDefault.py \
	$(TARGET_DEST)/inhouse/python/readAdmPwrMonStat.py \
	$(TARGET_DEST)/inhouse/python/readPwrMonStat.py \
	$(TARGET_DEST)/inhouse/python/ScanPwrFreq.py \
	$(TARGET_DEST)/inhouse/python/wrDmdPlxEep.py \
	$(TARGET_DEST)/inhouse/python/UtlIDriverDisplay.py \
	$(TARGET_DEST)/inhouse/python/RfBrickDisplay.py \
	$(TARGET_DEST)/inhouse/python/ClearFpga.py \

%/ConfigDisplay.py: ConfigDisplay.py
	$(copy-file)

%/EventDisplay.py: EventDisplay.py
	$(copy-file)

%/BusSmash.py: BusSmash.py
	$(copy-file)

%/ScrubBootConfig.py: ScrubBootConfig.py
	$(copy-file)

%/loadSbFlash.py: loadSbFlash.py
	$(copy-file)

# SPR 140114: CapConfigUpdater.py is moved from inhouse to python
$(ARCH_DEST)/python/CapConfigUpdater.py: CapConfigUpdater.py
	$(copy-file)

# SPR 140114: Create a soft link for backward compatibility
$(TARGET_DEST)/inhouse/python/CapConfigUpdater.py:
	$(RM) -f $@
	$(LN) -s -f ../../$(ARCH_NAME)/python/$(@F) $(TARGET_DEST)/inhouse/python

%/jtagScan.py: jtagScan.py
	$(copy-file)

%/LoadFpga.py: LoadFpga.py
	$(copy-file)

%/LoadSvf.py: LoadSvf.py
	$(copy-file)

%/HSI2xRestoreDefault.py: HSI2xRestoreDefault.py
	$(copy-file)

%/readAdmPwrMonStat.py: readAdmPwrMonStat.py
	$(copy-file)

%/readPwrMonStat.py: readPwrMonStat.py
	$(copy-file)

%/ScanPwrFreq.py: ScanPwrFreq.py
	$(copy-file)

%/wrDmdPlxEep.py: wrDmdPlxEep.py
	$(copy-file)

%/UtlIDriverDisplay.py: UtlIDriverDisplay.py
	$(copy-file)

%/RfBrickDisplay.py: RfBrickDisplay.py
	$(copy-file)

%/ClearFpga.py: ClearFpga.py
	$(copy-file)

%/ReadSensor.py: ReadSensor.py
	$(copy-file)

clean::
	$(RM) -f $(ARCH_DEST)/python/ConfigDisplay.py
	$(RM) -f $(ARCH_DEST)/python/EventDisplay.py
	$(RM) -f $(ARCH_DEST)/python/CapConfigUpdater.py
	$(RM) -f $(ARCH_DEST)/python/LoadFpga.py
	$(RM) -f $(ARCH_DEST)/python/LoadSvf.py
	$(RM) -f $(ARCH_DEST)/python/HSI2xRestoreDefault.py
	$(RM) -f $(ARCH_DEST)/python/ReadSensor.py
	$(RM) -f $(ARCH_DEST)/python/ScrubBootConfig.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/BusSmash.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/CapConfigUpdater.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/jtagScan.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/LoadFpga.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/LoadSvf.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/HSI2xRestoreDefault.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/readAdmPwrMonStat.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/readPwrMonStat.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/ScanPwrFreq.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/wrDmdPlxEep.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/UtlIDriverDisplay.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/RfBrickDisplay.py
	$(RM) -f $(TARGET_DEST)/inhouse/python/ClearFpga.py
