## ARCH is an environment variable on both Solaris (sun4)  and Linux (i686)
## expects gmake not make!

## we'll want these to pull out of the vobs so we can live w/o
EXPAT_INC=/vobs/vendor/expat/include
EXPAT_LIB=/vobs/vendor/expat/$(ARCH)/lib
HTML_INC=/vobs/vendor/XmHTML/include
HTML_LIB=/vobs/vendor/XmHTML/lib

## Solaris (sun4) macros
SUN_CCFLAGS=-DENABLE_DEBUG -DSYSV -DWS6 -features=no%conststrings -library=iostream -DNEED_C_LINKAGE
SUN_OPTIONS=-DDEBUG_BUILD -DTRIL -DSUN_TARGET=1 -DENVISION   -DTC  -Dsun4  -DFORCE  -g -xildoff -DUNIFIED_BUILD  -PIC -mt -DNARROWPROTO -DXTFUNCPROTO -xwe +w -Qoption ccfe -expand=420   -DC_PLUSPLUS -I.  -DNARROWPROTO -DXTFUNCPROTO
SUN_CC =/vobs/compilers/6.2/SUNWspro/bin/CC

## Linux (i686) macros
LINUX_CCFLAGS=-DDEBUG_BUILD -DLINUX  -DENABLE_DEBUG -Wwrite-strings -DV3  -DTRIL -DLINUX_TARGET -DENVISION -DTC -Di686  -DFORCE  -DUNIFIED_BUILD  -fPIC -pthread  -DNARROWPROTO -DXTFUNCPROTO -Werror   -Wno-error -DC_PLUSPLUS -I. -DNARROWPROTO -DXTFUNCPROTO
LINUX_OPTIONS=
LINUX_CC = /usr/bin/g++

## based on our architecture
ifneq ("$(ARCH)",  "i686")
CC = $(SUN_CC)
CCOPTIONS = $(SUN_OPTIONS)
CCFLAGS = -g -DDO_SAUILIB  $(SUN_CCFLAGS) 
else
CC = $(LINUX_CC)
CCOPTIONS =  $(LINUX_OPTIONS)
CCFLAGS = -g -DDO_SAUILIB  $(LINUX_CCFLAGS) 
endif

CFLAGS= -I./$(ARCH)/include  -I/usr/include -I/usr/dt/include -I/usr/openwin/include -I/usr/openwin/share/include/portable

## although standard lib doesn't use this, it is convenient to note this for 
## the application's benefit.
LIBDIR= -L/usr/dt/lib -L/usr/openwin/lib -L./$(ARCH)/libs
LIBS=  -lXm -lXtm -lX11 -lexpat

## Add any files that you want to compile into saulib that are not in the vobs ... 
################  DO NOT CHECK IN THIS MAKEFILE
## When you are satisfied with your work and are ready to check the files into 
## the vobs, move this down to the appropriate place. The vobs version of MY_EXTRA_DIR 
## should be only contain the '.' otherwise, make won't properly search for the 
## files to compile
MY_EXTRA_DIR = .


4GL_PRIMITIVES_DIR = /vobs/src/4gl/primitives
PRIMITIVES_DIR = /vobs/src/primitives
VPATH = $(ARCH)/src:$(PRIMITIVES_DIR):$(4GL_PRIMITIVES_DIR):$(4GL_PRIMITIVES_DIR)/Spreadsheet:$(ms)/include:$(EXPAT_INC)


## Add any files that you want to compile into saulib that are not in the vobs ... 
################  DO NOT CHECK IN THIS MAKEFILE 
## When you are satisfied with your work and are ready to check the files into 
## the vobs, move this down to the appropriate place. The vobs version of MY_EXTRA_FILES 
## and MY_EXTRA_INCLUDES should be empty
MY_EXTRA_FILES = 
MY_EXTRA_INCLUDES=

## these are the files that are in 4gl primitives that we aren't sauilibin' -- just so we know we didn't accidentally 
## forget to include them
## statusbar.cxx  use tr_find_file
4GL_PRIMITIVES_UNUSED_FILES = \
	assign_icon_index.cxx \
	bgo_cell.cxx  \
	bgo_icon.cxx   \
	CommentDialog.cxx     \
	ctname.cxx  \
	DoubleClick.cxx  \
	ev_motif_common.cxx   \
	ev_keywordList.cxx   \
	ev_od_usage.cxx  \
	ev_object_finder.cxx  \
	ev_x_error.cxx   \
	EVD_StateMachine.cxx   \
	evm_messagebox.cxx   \
	evm_noname.cxx     \
	evm_pattern_finder.cxx    \
	evm_statusbar.cxx   \
	FlavorFinder.cxx   \
	fm_tool_help.cxx    \
	icon_finder.cxx    \
	matrix_navigate.cxx    \
	levels_bgo.cxx   \
	obj_man_agents.cxx      \
	obj_noname.cxx  \
	pattern_finder.cxx  \
	pin_finder.cxx  \
	ProgramControlPanel.cxx   \
	ProgramValidate.cxx   \
	spec_finder.cxx          \
	pst_bgo.cxx   \
	swo.cxx  \
	swo_matrix.cxx  \
	tm_icon_loader.cxx   \
	tool_comm.cxx   \
	utility.cxx   \
	XdefaultDialog.cxx   
	
## these files are in primitives
PRIMITIVES_UNUSED_FILES = \
BuildId.cxx               \
ScatterStore.cxx          \
fail_assert.cxx\
CodedString.cxx           \
SiteSegmentMap.cxx        \
feng.cxx\
DynamicDoc.cxx            \
SourceInfo.cxx            \
filestuff.cxx\
EV_Buf.cxx                \
TargetName.cxx            \
find_file.cxx\
EV_LookupTable.cxx        \
TargetRoot.cxx            \
get_execfp.cxx\
EV_NS.cxx                 \
TimeStamp.cxx             \
get_shmem_ptr.cxx\
EV_String.as_tool         \
VMEBridge.cxx             \
gettime.cxx\
EV_String.cxx             \
link_list.cxx\
EV_TesterName.cxx         \
VirtNamePool.cxx          \
nearly_equal.cxx\
EV_Trie.as_tool           \
bogus_malloc.cxx          \
onekey.cxx\
EV_Trie.cxx               \
dll_method                \
passlib.cxx\
ErrorMgmt.cxx             \
enVisionAccess.def        \
enVisionAccess.passwd    \
round.cxx\
Hash.cxx                  \
enVisionUsers.def         \
rtls_log.cxx\
Indent.cxx                \
enum_names.cxx            \
rtls_parm_err.cxx\
KeywordTranslator.cxx     \
evFifoSync.as_ghost       \
sa_error_handler.c\
LinkedList.as_tool        \
evFifoSync.cxx            \
sw_test.cxx\
MakefileModification.cxx  \
ev_GetTime.cxx            \
text_util.cxx\
MarkErrorLine.cxx         \
ev_enum.cxx               \
tm_error.cxx\
MethodToBeCompiled.cxx    \
ev_error.cxx              \
tm_formats.mml\
Microcode.cxx             \
ev_get_file_list.cxx      \
tpa_fail_assert.cxx\
PerfReport.cxx            \
ev_mktemp.cxx             \
tr_debug.cxx\
PrintDialog.cxx           \
ev_signal.cxx             \
tr_error_handler.cxx\
ev_simulate_mode.cxx      \
tr_malloc.cxx\
ev_str_expr.cxx           \
tr_strncpy.cxx\
ev_timer.cxx              \
vmelib

PRIMITIVES_FILES = \
	pointer_base.cxx
	
## these  are the files that are in 4gl primitives the we compile into sauilib
## keep them alphabetized please!
4GL_PRIMITIVES_FILES =	\
	bgo_base.cxx  \
	bgo_frame.cxx  \
	bgo_matrix.cxx   \
	bgo_sm.cxx   \
	bxutils.cxx   \
	CacheTable.cxx\
	char_list.cxx   \
	char_list_dyn.cxx   \
	char_list_xt.cxx     \
	char_pointer.cxx     \
	colorselect.cxx    \
	coord.cxx        \
	cqueue.cxx \
	evm_dashboard.cxx   \
	ev_tree.cxx  \
	evm_fast_help.cxx    \
	evm_menu.cxx   \
	evm_multimenu.cxx   \
	evm_toolbar.cxx    \
	gcm_enh.cxx    \
	matrix_frame.cxx      \
	matrix_list.cxx         \
	motif_common.cxx     \
	l_list.cxx   \
	LTXSheetTestObject.cxx    \
	pm_cache.cxx   \
	ProgRes.cxx   \
	ProgXRes.cxx    \
	queue.cxx    \
	SciPlot.cxx       \
	simple_list.cxx       \
	stack.cxx  \
	stipple.cxx    \
	strBase.cxx \
	strfit.cxx  \
	SaUi_Utility.cxx \
	SwTestObject.cxx   \
	TagAttribute.cxx \
	true_matrix.cxx   \
	uiMonitor.cxx   \
	undo.cxx    \
	xdef_bgo.cxx   \
	xdef_list.cxx   \
	evm_pane_manager.cxx\
	evm_tab_manager.cxx \
        Pickers.cxx \
	FormatCellDialog.cxx\
	XrdbInterface.cxx   	
	
## list of files needed for the Editorworks
EDITORWORKS_FILES = \
	Editorworks.cxx \
	MotifEditorworks.cxx 
	
## list of files needed  for the spreadsheet	
SPREADSHEET_FILES = \
	buffer.cxx   \
	draw.cxx   \
	spreadsheet.cxx     \
	content.cxx      \
	format.cxx    \
	spreadsheetInterface.cxx   \
	actions.cxx    \
	drag.cxx     \
	print.cxx        \
	widgets.cxx


## combine all of the source files into one list
STAND_ALONE_FILES = $(MY_EXTRA_FILES) $(PRIMITIVES_FILES) $(4GL_PRIMITIVES_FILES) $(EDITORWORKS_FILES) $(SPREADSHEET_FILES)

## expand the stand alone files to have the full paths. Note does not include the MY_EXTRA_FILES
EXPANDED_STAND_ALONE_FILES =  $(addprefix $(PRIMITIVES_DIR)/, $(PRIMITIVES_FILES)) $(addprefix $(4GL_PRIMITIVES_DIR)/,$(4GL_PRIMITIVES_FILES)) \
		 $(addprefix $(4GL_PRIMITIVES_DIR)/Editorworks/,$(EDITORWORKS_FILES))  $(addprefix $(4GL_PRIMITIVES_DIR)/Spreadsheet/,$(SPREADSHEET_FILES)) 

## expand my extra files to have the full path. 
EXPANDED_MY_EXTRA_FILES = $(addprefix $(MY_EXTRA_DIR)/,$(MY_EXTRA_FILES))

EXPANDED_MY_EXTRA_INC = $(addprefix $(MY_EXTRA_DIR)/,$(MY_EXTRA_INCLUDES))

## prefix the destination (src) files with the directory name of where we're putting them w/ the dolib rule
DEST_SRC = $(addprefix $(ARCH)/src/,$(STAND_ALONE_FILES))
OBJ= $(DEST_SRC:%.cxx=%.o)

## here are suffix rules
.SUFFIXES :
.SUFFIXES: .c .cxx .o 

## the .c.o relationship wasn't tested... none of the files are this
.c.o:
	$(CC) $(CCOPTIONS) $(CFLAGS) -c $(@:%.o=.%c) -o $*.o

.cxx.o:
	$(CC) -c  $(@:%.o=%.cxx) $(CCFLAGS) $(CFLAGS) -o $@  2>&1


## you must copy the files to your directory via make docopy first then you 
## can call make doobjs or just make. make the library with make dolib
## compiles all of the objects via the suffix prerequisites
doobjs: $(DEST_SRC) $(OBJ)

## tell make where it should get the object files from
## $(OBJ): $(DEST_SRC)
	
## do the whole thing from start to finish
all:  dotree docopy doobjs dolib	

## just make the target directory tree
dotree:
	mkdir -p $(ARCH)/src;
	mkdir -p $(ARCH)/include;
	mkdir -p $(ARCH)/libs;

## copy all the files into our architecture. 
docopy:  
	ev_copy -p $(EXPANDED_STAND_ALONE_FILES) $(ARCH)/src;
	## blast our extras over any files in the src directory
	ev_copy -p -f  $(EXPANDED_MY_EXTRA_FILES) $(ARCH)/src;	 
	ev_copy -p  $(ms)/include/* $(ARCH)/include;
	ev_copy -p -f  $(EXPAT_INC)/*  $(ARCH)/include;
	ev_copy -p  $(EXPAT_LIB)/*  $(ARCH)/libs;
	ev_copy -p -f $(HTML_INC)/* $(ARCH)/include;
ifneq ("$(ARCH)",  "i686")
	ev_copy -p  $(HTML_LIB)/*  $(ARCH)/libs;
endif
	ev_copy -p $(EXPANDED_MY_EXTRA_FILES) $(ARCH)/include;

## create the library using the object files in  $ARCH/src
dolib: $(OBJ)
	rm -f $(ARCH)/libs/sauilib.a
	ar rcv $(ARCH)/libs/sauilib.a $(OBJ)

## print the list of $4GL_PRIMITIVES_FILES we are using	
dolist: 
	##  '4GL Primitive Files used are:' 
	'$(4GL_PRIMITIVES_FILES)'
	
usage:
	## "make  [doobjs | all | dotree | docopy | dolib | dolist | realclean | clean | usage]"

## Removes the directory tree for bot architectures
realclean: 
	rm -rf i686
	rm -rf sun4
	
## removes the current architecture's objects
clean:
	rm -rf $(ARCH)/src/*.o
	
	
	
