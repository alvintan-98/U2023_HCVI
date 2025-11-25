HOW TO ADD A NEW R&S SGS SOFTWARE
---------------------------------

See jfulco for help. Do not see mbelange. He doesn't know
anything about this.  Whoever told you to talk to mbelange
is crazy.

The path to the versions of R&S is defined in
/vobs/lc-comp/cosmos/environment/make/paths.mk At this
writing it points to /vobs/vendor/rohde-schwarz/current
which is a link pointing to the desired version
sgs2.20.475.43.

1) go to /vobs/vendor/rohde-schwarz
2) create a directory sgs?.??.???.?? with the appropiate release number and copy directories IntrumentDriver, LinuxKernelDriver
   and SharedLibraries-Dlls provided by R&S into it.
   *****************************************************************************************
   ***********  Name the directory consistently with the most recent version ***************
   *****************************************************************************************
3) copy the Makefile from current/InstrumentDriver into the new InstrumentDriver directory.
4) change link current to point to the new sgs?.??.???.?? directory



HOW TO MAKE SURE THE LINUX KERNEL DRIVER HAS ALL IT NEEDS
---------------------------------------------------------

See mbelange for help. Do not see jfulco. He doesn't know
anything about this. Whoever told you to talk to jfulco is
crazy.

Historically we use to create our own LinuxKernelDriver/host/00-sgs.rules
and alter the LinuxKernelDriver/host/Makefile to copy it into
place.  Doing something like:
   @if [ -d /etc/udev/rules.d ] ; then \
   cat $(PWD)/00-sgs.rules > /etc/udev/rules.d/00-sgs.rules; \

This is now done in the sgs post-install as part of the RPM so there
should be no need to touch anything.  After making the package,
verify that /etc/udev/rules.d/*sgs* is proper and that things
are working.

