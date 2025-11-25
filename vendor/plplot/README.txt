get: plplot-5.9.7.tar.gz
copy it into a directory ... ( I'll call it plplot-5.9.7-vob )
cd plplot-5.9.7-vob 
gunzip plplot-5.9.7.tar.gz
tar -xvf plplot-5.9.7.tar
cd plplot-5.9.7 
mkdir deploy
mkdir build_dir
cd build_dir
run: /u/vgreene/tools/bin/cmake -DCMAKE_INSTALL_PREFIX=/u/vgreene/unison/vendor/plplot-5.9.7-vob/deploy ../

run: /u/vgreene/tools/bin/ccmake ../

x-turn on wxwidgets ( turn on Liberation TTF, turn off fortran and other crap we wont use...)

 PL_FREETYPE_FONT_PATH            /usr/share/fonts/liberation
 PL_FREETYPE_MONO                 LiberationMono-Regular.ttf
 PL_FREETYPE_MONO_BOLD            LiberationMono-Bold.ttf 
 PL_FREETYPE_MONO_BOLD_ITALIC     LiberationMono-BoldItalic.ttf 
 PL_FREETYPE_MONO_BOLD_OBLIQUE    LiberationMono-BoldItalic.ttf 
 PL_FREETYPE_MONO_ITALIC          LiberationMono-Italic.ttf 
 PL_FREETYPE_MONO_OBLIQUE         LiberationMono-Italic.ttf 
 PL_FREETYPE_SANS                 LiberationSans-Regular.ttf 
 PL_FREETYPE_SANS_BOLD            LiberationSans-Bold.ttf     
 PL_FREETYPE_SANS_BOLD_ITALIC     LiberationSans-BoldItalic.ttf  
 PL_FREETYPE_SANS_BOLD_OBLIQUE    LiberationSans-BoldItalic.ttf 
 PL_FREETYPE_SANS_ITALIC          LiberationSans-Italic.ttf
 PL_FREETYPE_SANS_OBLIQUE         LiberationSans-Italic.ttf 
 PL_FREETYPE_SCRIPT               LiberationSans-Regular.ttf
 PL_FREETYPE_SCRIPT_BOLD          LiberationSans-Bold.ttf
 PL_FREETYPE_SCRIPT_BOLD_ITALIC   LiberationSans-BoldItalic.ttf
 PL_FREETYPE_SCRIPT_BOLD_OBLIQU   LiberationSans-BoldItalic.ttf
 PL_FREETYPE_SCRIPT_ITALIC        LiberationSans-Italic.ttf
 PL_FREETYPE_SCRIPT_OBLIQUE       LiberationSans-Italic.ttf
 PL_FREETYPE_SERIF                LiberationSerif-Regular.ttf
 PL_FREETYPE_SERIF_BOLD           LiberationSerif-Bold.ttf
 PL_FREETYPE_SERIF_BOLD_ITALIC    LiberationSerif-BoldItalic.ttf
 PL_FREETYPE_SERIF_BOLD_OBLIQUE   LiberationSerif-BoldItalic.ttf
 PL_FREETYPE_SERIF_ITALIC         LiberationSerif-Italic.ttf
 PL_FREETYPE_SERIF_OBLIQUE        LiberationSerif-Italic.ttf
 PL_FREETYPE_SYMBOL               LiberationMono-Regular.ttf
 PL_FREETYPE_SYMBOL_BOLD          LiberationMono-Bold.ttf 
 PL_FREETYPE_SYMBOL_BOLD_ITALIC   LiberationMono-BoldItalic.ttf
 PL_FREETYPE_SYMBOL_BOLD_OBLIQU   LiberationMono-BoldItalic.ttf
 PL_FREETYPE_SYMBOL_ITALIC        LiberationMono-Italic.ttf
 PL_FREETYPE_SYMBOL_OBLIQUE       LiberationMono-Italic.ttf
 WITH_FREETYPE                    ON
 wxWidgets_CONFIG_EXECUTABLE      /vobs/vendor/wx/wxGTK-2.8.9/i686_412/bin/wx-config
 wxWidgets_wxrc_EXECUTABLE        /vobs/vendor/wx/wxGTK-2.8.9/i686_412/bin/wxrc


then: make >& make.out
then: make install >& make_install.out
then prune out everything that is unneeded except to compile & run
then copy that stuff into vobs/vendor 

--need to make i686_346, i686_412 versions

/vobs/vendor/plplot/
/vobs/vendor/plplot/5.9.7
/vobs/vendor/plplot/5.9.7/i686_346
/vobs/vendor/plplot/5.9.7/i686_346/include
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot

/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/disptab.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/drivers.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/gcw.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/pdf.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/plConfig.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/pldebug.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/plDevs.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/pldll.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/plevent.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/plplotcanvas.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/plplot.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/plplotP.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/plstream.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/plstrm.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/pltcl.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/pltk.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/plxwd.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/qsastimedll.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/qsastime.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/tclMatrix.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/wxPLplotstream.h
/vobs/vendor/plplot/5.9.7/i686_346/include/plplot/wxPLplotwindow.h

/vobs/vendor/plplot/5.9.7/i686_346/lib

/vobs/vendor/plplot/5.9.7/i686_346/lib/libplplotd.so.10.0.0
/vobs/vendor/plplot/5.9.7/i686_346/lib/libplplotcxxd.so.9.3.0
/vobs/vendor/plplot/5.9.7/i686_346/lib/libplplotwxwidgetsd.so.0.0.0
/vobs/vendor/plplot/5.9.7/i686_346/lib/libqsastime.so.0.0.1 

/vobs/vendor/plplot/5.9.7/i686_346/lib/pkgconfig

/vobs/vendor/plplot/5.9.7/i686_346/lib/pkgconfig/plplotd.pc 
/vobs/vendor/plplot/5.9.7/i686_346/lib/pkgconfig/plplotd-c++.pc
/vobs/vendor/plplot/5.9.7/i686_346/lib/pkgconfig/plplotd-wxwidgets.pc


/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd

/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/gd.rc
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/gd.so
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/mem.rc
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/mem.so
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/null.rc
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/null.so
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/ps.rc
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/ps.so
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/svg.rc
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/svg.so
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/wxwidgets.rc
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/wxwidgets.so
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/xwin.rc
/vobs/vendor/plplot/5.9.7/i686_346/lib/plplot5.9.7/driversd/xwin.so
 





/vobs/vendor/plplot/5.9.7/i686_412
/vobs/vendor/plplot/5.9.7/i686_412/include
/vobs/vendor/plplot/5.9.7/i686_412/lib

--(once) add in...
/vobs/src/ST_Makefile
/vobs/src/ev_make/LINUX.mk
/vobs/src/ev_make/GCC3.4.6.mk
/vobs/src/ev_make/GCC4.1.2.mk


3-10-2011 missed file


****  needed to up the number of concurrent stream handles...

  edit file .../include/plplotP.h to do this : 

  #define PL_NSTREAMS      100    /* Max number of concurrent streams. */
to
  #define PL_NSTREAMS      500    /* Max number of concurrent streams. LTXC modified */

 /vobs/vendor/plplot/5.9.7/i686_346/lib/libqsastime.so.0.0.1 


 the dir lib/plplot5.9.7/driversd contains the device drivers needed to operate! 
 lib/plplot5.9.7/driversd:
 gd.rc  mem.rc  null.rc  ps.rc  svg.rc  tk.rc  tkwin.rc  wxwidgets.rc  xwin.rc
 gd.so  mem.so  null.so  ps.so  svg.so  tk.so  tkwin.so  wxwidgets.so  xwin.so

 it looks for them in getenv( "PLPLOT_DRV_DIR" ); which will have to be added to the unison environment.


3-29-2011, add back in the api call gstrm() to return the stream handle
for a c++ api plotting construct, so it can call C api stuff in utility
functions.


in the file ltxc-changed-files.tar.gz
bindings/c++/plstream.h
bindings/c++/plstream.cc
include/plplotP.h
