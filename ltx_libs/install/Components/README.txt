Files to support creation of Unison component RPMs and 
meta packages.




========================================================================================
File type           Purpose
========================================================================================
.list               Contains the list of files for a component.
                    NOTE: Any components that are added or removed should be added
                    or removed in release.meta if they are expected to be installed
                    for Unison simulators.  In other words - not a tester.  Things
                    specifically needed for testers should be added to the appropriate
                    tester meta files.
                    Plugin components should be named PName-plugin.list

                    Each .list file must include a .info file that has a pkg description
----------------------------------------------------------------------------------------
.info               Contains a line similar to the following:
                    Summary:  pkg description goes here on one line
----------------------------------------------------------------------------------------
.deps               Special packaging options and dependencies for a component.
                    The .dpes files are mostly used for dependencies that can't be calculated
                    by rpm packaging. All arguments are passed directly to rpmgen for special
                    handling - because special handling is like - awesome.
                    A good example is unison-tools.deps.  It includes an rpmgen arg that
                    overrides the default package name of unison-URELNAME-LIST-FILE-NAME eg.
                    unison-U1709-core.

                    Sample entries:
                    -rq 'unison-RELNAME-plugin-psm'
                    -conflicts unison-RELNAME-tester-diamond


----------------------------------------------------------------------------------------
.meta               Meta packages.  Empty packages that require other packages.
                    These exist so a customer can do something like "yum install X-Series"
                    and get all the packages needed to run an X-Series tester.
                    Meta packages should have a partner .deps list
----------------------------------------------------------------------------------------
.cdep               Custom target to source dependencies. These dependencies
                    are loaded into Component DB by compdb_updater script
----------------------------------------------------------------------------------------
plugin.excludes     A list of plugins that should not be installed automatically
