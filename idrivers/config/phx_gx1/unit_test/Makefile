include /vobs/lc-comp/cosmos/environment/make/base.mk

# This rule deletes leftover cal files at buildtest to prevent them from causing runtest failures.
buildtest::
	$(RM) -f $(wildcard $(LOCAL_DEST)/*_SN*_Slot*.xml)

include /vobs/lc-comp/cosmos/environment/make/siblings.mk
