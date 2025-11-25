include /vobs/lc-comp/cosmos/environment/make/base.mk

## Prevent unit test failure caused by missing soft-link on the build system (or developer CPU)
prebuild:: /opt/ltx/FMI

/opt/ltx/FMI:
	ln -s /opt/ltx/releases/FMILATEST /opt/ltx/FMI

include /vobs/lc-comp/cosmos/environment/make/sut.mk
