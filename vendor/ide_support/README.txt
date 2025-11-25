This README.txt file describes how these ide support programs are made available 
in the vobs, how they are copied to the build, and how to upgrade the versions.

CURRENT LAYOUT IN THE VOBS

These IDE support programs are stored as precompiled applications (linux only).
Since they are GPL licensed programs, we need to be able to produce source
code for the programs, if requested, so the source code is also stored in the vob.
These programs are not built for a build, the binaries are only copied.

/vobs/vendor/ide_support (contents)
-------------------------------------------------------------------------------
drwxrwxr-x    2 val      eng1           61 Aug 29 11:16 cscope-15.6
drwxrwxr-x    2 val      eng1           59 Aug 29 11:17 ctags-5.6
drwxrwxr-x    3 val      eng1          265 Aug 31 10:30 libmigdb-0.8.11
drwxrwxr-x    3 val      eng1          237 Aug 31 09:57 lua-5.1.2
drwxrwxr-x    2 val      eng1           62 Aug 29 11:17 premake-3.3
-rw-rw-r--    1 val      eng1         3756 Aug 29 11:27 README.txt



CSCOPE
-------------------------------------------------------------------------------
-rw-rw-r--    1 val      eng1       391239 Aug 29 11:34 cscope-15.6.tar.gz
drwxrwxr-x    4 val      eng1           47 Aug 29 11:32 i686
drwxrwxr-x    2 val      eng1          124 Aug 29 11:41 i686/bin
-rwxrwxr-x    1 val      eng1       435497 Aug 29 11:38 i686/bin/cscope
drwxrwxr-x    2 val      eng1          130 Aug 29 11:42 i686/help
-rw-r--r--    1 val      eng1        16055 Aug 29 11:39 i686/help/cscope.1

Making cscope

1. ct mkdir cscope-xx.x ( what ever the new distribution numbers are... )
2. ct mkdir cscope-xx.x/i686  
3. ct mkdir cscope-xx.x/i686/bin  
4. ct mkdir cscope-xx.x/i686/help  
5. cp <somepath>/cscope-xx.x.tar.gz /vobs/vendor/ide_support/cscope-xx.x/
6. ct mkelem cscope-15.6.tar.gz
7. gunzip cscope-15.6.tar.gz
8. tar -xvf cscope-15.6.tar
9. cd cscope-15.6
10. ./configure --bindir='/ltx/bin' --libexecdir='/ltx/lib'
11. gmake
12. cp /vobs/vendor/ide_support/cscope-15.6/cscope-15.6/src/cscope /vobs/vendor/ide_support/cscope-15.6/i686/bin
13. cp /vobs/vendor/ide_support/cscope-15.6/cscope-15.6/doc/cscope.1 /vobs/vendor/ide_support/cscope-15.6/i686/help
14. cd /vobs/vendor/ide_support/cscope-15.6/i686/bin
15. ct mkelem cscope
16. cd /vobs/vendor/ide_support/cscope-15.6/i686/help
17. ct mkelem cscope.1
18. rm -rf /vobs/vendor/ide_support/cscope-15.6/cscope-15.6


CTAGS
-------------------------------------------------------------------------------
-rw-rw-r--    1 val      eng1       265881 Aug 29 11:53 ctags-5.6.tar.gz
drwxrwxr-x    4 val      eng1           47 Aug 29 11:31 i686
drwxrwxr-x    2 val      eng1          121 Aug 29 11:59 i686/bin
-rwxrwxr-x    1 val      eng1       389132 Aug 29 11:58 i686/bin/ctags
drwxrwxr-x    2 val      eng1          127 Aug 29 12:00 i686/help
-rw-r--r--    1 val      eng1        50864 Aug 29 11:59 i686/help/ctags.1

Making ctags

1. ct mkdir ctags-x.x ( what ever the new distribution numbers are... )
2. ct mkdir cscope-x.x/i686  
3. ct mkdir cscope-x.x/i686/bin  
4. ct mkdir cscope-x.x/i686/help  
5. cp <somepath>/ctags-5.6.tar.gz /vobs/vendor/ide_support/ctags-5.6/
6. ct mkelem ctags-5.6.tar.gz
7. gunzip ctags-5.6.tar.gz
8. tar -xvf ctags-5.6.tar
9. cd ctags-5.6
10. ./configure --bindir='/ltx/bin' --libexecdir='/ltx/lib'
11. gmake
12. cp /vobs/vendor/ide_support/ctags-5.6/ctags-5.6/ctags /vobs/vendor/ide_support/ctags-5.6/i686/bin
13. cp /vobs/vendor/ide_support/ctags-5.6/ctags-5.6/ctags.1 /vobs/vendor/ide_support/ctags-5.6/i686/help
14. cd /vobs/vendor/ide_support/ctags-5.6/i686/bin
15. ct mkelem ctags
16. cd /vobs/vendor/ide_support/ctags-5.6/i686/help
17. ct mkelem ctags.1
18. rm -rf /vobs/vendor/ide_support/ctags-5.6/ctags-5.6


PREMAKE
-------------------------------------------------------------------------------
drwxrwxr-x    4 val      eng1           47 Aug 29 11:31 i686
-rw-rw-r--    1 val      eng1       380464 Aug 29 12:05 premake-src-3.3.zip
drwxrwxr-x    2 val      eng1          127 Aug 29 12:13 i686/bin
-rwxrwxr-x    1 val      eng1       528521 Aug 29 12:12 i686/bin/premake
drwxrwxr-x    2 val      eng1          136 Aug 29 12:13 i686/help
-rw-r--r--    1 val      eng1          546 Aug 29 12:12 i686/help/README.txt

Making premake 

1. ct mkdir premake-x.x ( what ever the new distribution numbers are... )
2. ct mkdir premake-x.x/i686  
3. ct mkdir premake-x.x/i686/bin  
4. ct mkdir premake-x.x/i686/help  
5. cp <somepath>/premake-src-3.3.zip  /vobs/vendor/ide_support/premake-3.3/premake-src-3.3.zip 
6. ct mkelem premake-src-3.3.zip 
7. unzip premake-src-3.3.zip 
8. cd Premake-3.3  
9. make
10. cp /vobs/vendor/ide_support/premake-3.3/Premake-3.3/bin/premake  /vobs/vendor/ide_support/premake-3.3/i686/bin
11. cp /vobs/vendor/ide_support/premake-3.3/Premake-3.3/README.txt  /vobs/vendor/ide_support/premake-3.3/i686/help
12. cd /vobs/vendor/ide_support/premake-3.3/i686/bin
13. ct mkelem premake
14. cd /vobs/vendor/ide_support/premake-3.3/i686/help
15. ct mkelem README.txt 
16. rm -rf /vobs/vendor/ide_support/premake-3.3/Premake-3.3 


LUA
-------------------------------------------------------------------------------
-rw-rw-r--    1 val      eng1       214134 Aug 31 09:06 lua-5.1.2.tar.gz
drwxrwxr-x    6 val      eng1           97 Aug 31 09:13 i686
drwxrwxr-x    2 val      eng1          233 Aug 31 09:49 bin
-rw-rw-r--    1 val      eng1       145073 Aug 31 09:53 bin/lua
-rw-rw-r--    1 val      eng1        99487 Aug 31 09:52 bin/luac
drwxrwxr-x    2 val      eng1          245 Aug 31 09:51 help
-rw-rw-r--    1 val      eng1         3619 Aug 31 09:52 help/lua.1
-rw-rw-r--    1 val      eng1         3617 Aug 31 09:52 help/luac.1
drwxrwxr-x    2 val      eng1          644 Aug 31 09:55 include
-rw-rw-r--    1 val      eng1         5773 Aug 31 09:52 include/lauxlib.h
-rw-rw-r--    1 val      eng1        22237 Aug 31 09:52 include/luaconf.h
-rw-rw-r--    1 val      eng1        11613 Aug 31 09:52 include/lua.h
-rw-rw-r--    1 val      eng1          191 Aug 31 09:55 include/lua.hpp
-rw-rw-r--    1 val      eng1         1022 Aug 31 09:52 include/lualib.h
drwxrwxr-x    2 val      eng1          130 Aug 31 09:50 lib
-rw-rw-r--    1 val      eng1       198380 Aug 31 09:52 lib/liblua.a

Making lua

1. ct mkdir lua-x.x.x ( what ever the new distribution numbers are... )
2. ct mkdir lua-x.x.x/i686  
3. ct mkdir lua-x.x.x/i686/bin  
3. ct mkdir lua-x.x.x/i686/include  
3. ct mkdir lua-x.x.x/i686/lib  
4. ct mkdir lua-x.x.x/i686/help  
5. cp <somepath>/lua-5.1.2.tar.gz /vobs/vendor/ide_support/lua-5.1.2 
6. ct mkelem lua-5.1.2.tar.gz
7. gunzip lua-5.1.2.tar.gz
8. tar -xvf lua-5.1.2.tar
9. cd lua-5.1.2 
10. make linux
11. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/bin/lua 
12. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/bin/luac  
13. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/lib/liblua.a  
14. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/include/lauxlib.h  
15. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/include/luaconf.h 
16. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/include/lua.h  
17. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/include/lualib.h  
18. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/include/lua.hpp  
19. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/help/lua.1  
20. ct mkelem /vobs/vendor/ide_support/lua-5.1.2/i686/help/luac.1 
21. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/src/lua /vobs/vendor/ide_support/lua-5.1.2/i686/bin 
22. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/src/luac /vobs/vendor/ide_support/lua-5.1.2/i686/bin
23. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/src/lauxlib.h /vobs/vendor/ide_support/lua-5.1.2/i686/include
24. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/src/luaconf.h /vobs/vendor/ide_support/lua-5.1.2/i686/include
25. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/src/lua.h /vobs/vendor/ide_support/lua-5.1.2/i686/include
26. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/src/lualib.h /vobs/vendor/ide_support/lua-5.1.2/i686/include
27. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/etc/lua.hpp /vobs/vendor/ide_support/lua-5.1.2/i686/include
28. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/src/liblua.a /vobs/vendor/ide_support/lua-5.1.2/i686/lib
29. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/doc/lua.1 /vobs/vendor/ide_support/lua-5.1.2/i686/help
30. cp /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2/doc/luac.1 /vobs/vendor/ide_support/lua-5.1.2/i686/help
31. rm -rf /vobs/vendor/ide_support/lua-5.1.2/lua-5.1.2 
32. check all files in tree


MIGDB library
-------------------------------------------------------------------------------
-rw-rw-r--    1 val      eng1        61485 Aug 31 10:15 libmigdb-0.8.11.tar.bz2
drwxrwxr-x    5 val      eng1           74 Aug 31 10:13 i686
drwxrwxr-x    2 val      eng1          166 Aug 31 10:20 help
-rw-rw-r--    1 val      eng1       101490 Aug 31 10:21 help/migdb_reference.html
drwxrwxr-x    2 val      eng1          130 Aug 31 10:20 include
-rw-rw-r--    1 val      eng1        30960 Aug 31 10:29 include/mi_gdb.h
drwxrwxr-x    2 val      eng1          136 Aug 31 10:20 lib
-rw-rw-r--    1 val      eng1       621298 Aug 31 10:28 lib/libmigdb.a
 
Making libmigdb

1. ct mkdir libmigdb-x.x.x ( what ever the new distribution numbers are... )
2. ct mkdir libmigdb-x.x.x/i686  
3. ct mkdir libmigdb-x.x.x/i686/include  
3. ct mkdir libmigdb-x.x.x/i686/lib  
4. ct mkdir libmigdb-x.x.x/i686/help  
5. cp <somepath>/libmigdb-0.8.11.tar.bz2  /vobs/vendor/ide_support/libmigdb-0.8.11 
6. ct mkelem libmigdb-0.8.11.tar.bz2 
7. bunzip2 libmigdb-0.8.11.tar.bz2 
8. tar -xvf libmigdb-0.8.11.tar 
9. cd libmigdb 
10. make
11. ct mkelem /vobs/vendor/ide_support/libmigdb-0.8.11/i686/lib/libmigdb.a
12. ct mkelem /vobs/vendor/ide_support/libmigdb-0.8.11/i686/include/mi_gdb.h
13. ct mkelem /vobs/vendor/ide_support/libmigdb-0.8.11/i686/help/migdb_reference.html
14. cp /vobs/vendor/ide_support/libmigdb-0.8.11/libmigdb/src/libmigdb.a  /vobs/vendor/ide_support/libmigdb-0.8.11/i686/lib
15. cp /vobs/vendor/ide_support/libmigdb-0.8.11/libmigdb/src/mi_gdb.h  /vobs/vendor/ide_support/libmigdb-0.8.11/i686/include
16. cp /vobs/vendor/ide_support/libmigdb-0.8.11/libmigdb/doc/reference.html /vobs/vendor/ide_support/libmigdb-0.8.11/i686/help/migdb_reference.html
17. rm -rf /vobs/vendor/ide_support/libmigdb-0.8.11/libmigdb
18. checkin all files.



HARU library
-------------------------------------------------------------------------------
-rw-rw-r--    1 val      eng1      1572158 Aug 31 10:47 libharu_2_0_8.tgz
drwxrwxr-x    2 val      eng1          151 Aug 31 11:32 help
-rw-rw-r--    1 val      eng1         5062 Aug 31 11:52 help/HARU_README.txt
drwxrwxr-x    2 val      eng1          133 Aug 31 11:32 lib
-rw-rw-r--    1 val      eng1       731618 Aug 31 11:52 lib/libhpdf.a
drwxrwxr-x    2 val      eng1         3782 Aug 31 11:51 include
-rw-rw-r--    1 val      eng1         2162 Aug 31 11:52 include/hpdf_annotation.h
-rw-rw-r--    1 val      eng1         1842 Aug 31 11:52 include/hpdf_catalog.h
-rw-rw-r--    1 val      eng1         2464 Aug 31 11:52 include/hpdf_conf.h
-rw-rw-r--    1 val      eng1        24797 Aug 31 11:52 include/hpdf_consts.h
-rw-rw-r--    1 val      eng1         1099 Aug 31 11:52 include/hpdf_destination.h
-rw-rw-r--    1 val      eng1         3540 Aug 31 11:52 include/hpdf_doc.h
-rw-rw-r--    1 val      eng1         9386 Aug 31 11:52 include/hpdf_encoder.h
-rw-rw-r--    1 val      eng1         1689 Aug 31 11:52 include/hpdf_encryptdict.h
-rw-rw-r--    1 val      eng1         4238 Aug 31 11:52 include/hpdf_encrypt.h
-rw-rw-r--    1 val      eng1         8595 Aug 31 11:52 include/hpdf_error.h
-rw-rw-r--    1 val      eng1          884 Aug 31 11:52 include/hpdf_ext_gstate.h
-rw-rw-r--    1 val      eng1        11228 Aug 31 11:52 include/hpdf_fontdef.h
-rw-rw-r--    1 val      eng1         3301 Aug 31 11:52 include/hpdf_font.h
-rw-rw-r--    1 val      eng1         2343 Aug 31 11:52 include/hpdf_gstate.h
-rw-rw-r--    1 val      eng1        31260 Aug 31 11:52 include/hpdf.h
-rw-rw-r--    1 val      eng1         2053 Aug 31 11:52 include/hpdf_image.h
-rw-rw-r--    1 val      eng1         1164 Aug 31 11:52 include/hpdf_info.h
-rw-rw-r--    1 val      eng1         1736 Aug 31 11:52 include/hpdf_list.h
-rw-rw-r--    1 val      eng1         1903 Aug 31 11:52 include/hpdf_mmgr.h
-rw-rw-r--    1 val      eng1        13782 Aug 31 11:52 include/hpdf_objects.h
-rw-rw-r--    1 val      eng1         1630 Aug 31 11:52 include/hpdf_outline.h
-rw-rw-r--    1 val      eng1          904 Aug 31 11:52 include/hpdf_page_label.h
-rw-rw-r--    1 val      eng1         3094 Aug 31 11:52 include/hpdf_pages.h
-rw-rw-r--    1 val      eng1         6528 Aug 31 11:52 include/hpdf_streams.h
-rw-rw-r--    1 val      eng1        11172 Aug 31 11:52 include/hpdf_types.h
-rw-rw-r--    1 val      eng1         3730 Aug 31 11:52 include/hpdf_utils.h
 
Making libharu

1. ct mkdir libharu-x.x.x ( what ever the new distribution numbers are... )
2. ct mkdir libharu-x.x.x/i686  
3. ct mkdir libharu-x.x.x/i686/include  
3. ct mkdir libharu-x.x.x/i686/lib  
4. ct mkdir libharu-x.x.x/i686/help  
5. cp <somepath>/libharu_2_0_8.tgz  /vobs/vendor/ide_support/libharu-2.0.8
6. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/libharu_2_0_8.tgz
7. gunzip libharu_2_0_8.tgz 
8. tar -xvf libharu_2_0_8.tar 
9. cd libharu-2.0.8  
10. ./configure
11. make
12. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/lib/libhpdf.a  
13. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/help/HARU_README.txt
14. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_annotation.h
15. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_catalog.h
16. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_conf.h
17. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_consts.h
18. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_destination.h
19. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_doc.h
20. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_encoder.h
21. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_encryptdict.h
22. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_encrypt.h
23. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_error.h
24. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_ext_gstate.h
25. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_fontdef.h
26. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_font.h
27. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_gstate.h
28. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf.h
29. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_image.h
30. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_info.h
31. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_list.h
32. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_mmgr.h
33. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_objects.h
34. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_outline.h
35. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_page_label.h
36. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_pages.h
37. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_streams.h
38. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_types.h
39. ct mkelem /vobs/vendor/ide_support/libharu-2.0.8/i686/include/hpdf_utils.h
40. cp /vobs/vendor/ide_support/libharu-2.0.8/libharu-2.0.8/libhpdf.a /vobs/vendor/ide_support/libharu-2.0.8/i686/lib
41. cp /vobs/vendor/ide_support/libharu-2.0.8/libharu-2.0.8/include/*.h /vobs/vendor/ide_support/libharu-2.0.8/i686/include
42. cp /vobs/vendor/ide_support/libharu-2.0.8/libharu-2.0.8/README /vobs/vendor/ide_support/libharu-2.0.8/i686/help/HARU_README.txt 
43. rm -rf /vobs/vendor/ide_support/libharu-2.0.8/libharu-2.0.8
43. checkin all files.





BUILD SYSTEM

NOTE: I've put the gnuplot into the lib directory b/c cadence and envision build systems were fighting
over the common/help directory. and the ide_support programs are following in these footsteps.

/vobs/src/ev_make/PHASE_SA_TOOLS.mk contains the macros on where to find the programs
 in the vobs.

/vobs/src/ST_Makefile uses these macros during the stage 1 phase SA_TOOLS to copy the 
program executables into $CUSTOMER_DIR/bin.


UPGRADING PROGRAMS

To upgrade to new versions of these programs, create the appropriate version directory 
and add the appropriate files to this new directory. Change the PROGRAMXXX_BASE in 
/vobs/src/ev_make/PHASE_SA_TOOLS.mk to point to this new version.

2009-10-2 added ctags 5.8 to vob, 126804 VG
