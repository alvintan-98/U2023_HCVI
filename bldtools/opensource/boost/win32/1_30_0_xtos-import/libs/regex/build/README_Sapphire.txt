This area that is checked in is not the complete set of regex distributables needed to
build regex. It contains only the pieces that are necessary to re-construct an environment
to re-build regex if necessary. All of the sources needed to re-build and test regex
are not in the vob, but are stored in an archive mentioned below.

TO REBUILD AND TEST REGEX FROM SCRATCH AGAIN
--------------------------------------------

Copy over the following boost & regex items to a ClearCase view as view
private files, retaining existing vob elements if necessary.

  % copy \\boron01\sapphire00\topgun_cm\Sapphire_Third_Party_Installers\Boost\boost_1_30_0\libs\regex \
         \sapphire\3rdParty\boost\libs\regex

  % copy \\boron01\sapphire00\topgun_cm\Sapphire_Third_Party_Installers\Boost\boost_1_30_0\boost\test \
          \sapphire\3rdParty\boost\boost\

  % copy \\boron01\sapphire00\topgun_cm\Sapphire_Third_Party_Installers\Boost\boost_1_30_0\boost\libs\test \
          \sapphire\3rdParty\boost\boost\libs

Follow the build & test instructions below for the necessary platforms.


BUILDING FOR WINDOWS
--------------------
Build boost .dlls and .libs:

  % cd \sapphire\3rdParty\boost\libs\regex\build

  % nmake -f vc7_Sapphire.mak

Run the tests:

  % cd \sapphire\3rdParty\boost\libs\regex\test\regress

  % nmake -f vc7.mak

If the tests pass and you need to create new dlls we place in the Sapphire
build's destination area:

  Check out any .dlls * .libs in \sapphire\3rdParty\boost\boost\regex\v3\libraries
 
  % cd \sapphire\3rdParty\boost\libs\regex\build

  % nmake -f vc7_Sapphire.mak install

  Check in any .dlls * .libs in \sapphire\3rdParty\boost\boost\regex\v3\libraries
  you need to replace


BUILDING FOR SOLARIS
--------------------
Build the .a's and the .so's:

  % cd /usr/vobs/sapphire/3rdParty/boost/libs/regex/build

  % clearmake -C gnu -f sunpro_Sapphire.mak 

    Expect the following compiler warning to appear four times;
      "../src/c_regex_traits.cpp", line 722: Warning: i hides boost::c_regex_traits<char>::i.
    This has been investigated and is not be an issue.

Run the tests:

  % cd /usr/vobs/sapphire/3rdParty/boost/libs/regex/test/regress

  % setenv LD_LIBRARY_PATH ../../build/sunpro

  % clearmake -C gnu -f sunpro_Sapphire.mak 

If the tests pass and you need to create new .so we place in the Sapphire
build's destination area:

  % clearmake -C gnu -f sunpro_Sapphire.mak install


CLEAN UP
--------

  Remove all the non CLearCase elements from \sapphire\3rdParty\boost\libs\regex

  Remove \sapphire\3rdParty\boost\boost\test

  Remove \sapphire\3rdParty\boost\boost\libs\test




