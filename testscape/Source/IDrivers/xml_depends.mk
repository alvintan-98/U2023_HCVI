$(XML_DEST)/AwgHs.xml: AwgHs/AwgHs.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/AwgHs.xml

$(XML_DEST)/AwgHsbChannel.xml: AwgHsb/AwgHsbChannel.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/AwgHsbChannel.xml

$(XML_DEST)/AwgHsbChannelBl2.xml: AwgHsb/AwgHsbChannelBl2.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/AwgHsbChannelBl2.xml

$(XML_DEST)/AwgHsbChannelBl3.xml: AwgHsb/AwgHsbChannelBl3.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/AwgHsbChannelBl3.xml

$(XML_DEST)/SwgHsbChannel.xml: AwgHsb/SwgHsbChannel.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/SwgHsbChannel.xml

$(XML_DEST)/DctmAC.xml: Dctm/DctmAC.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/DctmAC.xml

$(XML_DEST)/DctmDC.xml: Dctm/DctmDC.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/DctmDC.xml

$(XML_DEST)/DigHsbChannel.xml: DigHsb/DigHsbChannel.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/DigHsbChannel.xml

$(XML_DEST)/DigHsbChannelBl2.xml: DigHsb/DigHsbChannelBl2.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/DigHsbChannelBl2.xml

$(XML_DEST)/DigHsbChannelBl3.xml: DigHsb/DigHsbChannelBl3.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/DigHsbChannelBl3.xml

$(XML_DEST)/AwgHr.xml: DspHr/AwgHr.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/AwgHr.xml

$(XML_DEST)/DigHr.xml: DspHr/DigHr.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/DigHr.xml

$(XML_DEST)/DigHs.xml: DspHs/DigHs.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/DigHs.xml

$(XML_DEST)/HcoviChannel.xml: Hcovi/HcoviChannel.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/HcoviChannel.xml

$(XML_DEST)/hsio_rx.xml: Hsio/hsio_rx.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/hsio_rx.xml

$(XML_DEST)/hsio_tx.xml: Hsio/hsio_tx.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/hsio_tx.xml

$(XML_DEST)/HvviChannel.xml: Hvvi/HvviChannel.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/HvviChannel.xml

$(XML_DEST)/OviChannel.xml: Ovi/OviChannel.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/OviChannel.xml

$(XML_DEST)/Vi16Channel.xml: Ovi/Vi16Channel.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/Vi16Channel.xml

$(XML_DEST)/QfviChannel.xml: Qfvi/QfviChannel.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/QfviChannel.xml

$(XML_DEST)/QtmuChannel.xml: Qtmu/QtmuChannel.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/QtmuChannel.xml

$(XML_DEST)/AnalogBus.xml: Sba/AnalogBus.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/AnalogBus.xml

$(XML_DEST)/DVM.xml: Sba/DVM.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/DVM.xml

$(XML_DEST)/InterCageAnalogBus.xml: Sba/InterCageAnalogBus.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/InterCageAnalogBus.xml

$(XML_DEST)/InterCageSyncBus.xml: Sba/InterCageSyncBus.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/InterCageSyncBus.xml

$(XML_DEST)/SbaBoard.xml: Sba/SbaBoard.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/SbaBoard.xml

$(XML_DEST)/Sequencer.xml: Sba/Sequencer.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/Sequencer.xml

$(XML_DEST)/SsbaBoard.xml: Sba/SsbaBoard.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/SsbaBoard.xml

$(XML_DEST)/SyncBus.xml: Sba/SyncBus.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/SyncBus.xml

$(XML_DEST)/XTester.xml: Sba/XTester.xml
	$(copy-file)
	$(CHMOD) 755 $@

DEST_XML_FILES += $(XML_DEST)/XTester.xml

