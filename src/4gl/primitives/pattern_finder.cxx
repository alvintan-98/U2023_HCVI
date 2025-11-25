#define EVM_LEGACY_FINDER 0
#define EVM_TEST_PSEQ_FINDER 10

#include <stdlib.h>

/*
 * Required Motif Include Files
 */
#include <Xm/Xm.h>
#include <Xm/TextF.h>
#include <Xm/ArrowB.h>
#include <Xm/ScrollBar.h>
#include <Xm/Separator.h>
#include <Xm/CascadeB.h>
#include <Xm/PushB.h>
#include <Xm/Label.h>
#include <Xm/List.h>
#include <Xm/DrawingA.h>
#include <Xm/MainW.h>
#include <Xm/ScrolledW.h>
#include <Xm/Form.h>
#include <Xm/MessageB.h>
#include <Xm/FileSB.h>
#include <Xm/SelectioB.h>
#include <Xm/RowColumn.h>
#include <Xm/DialogS.h>
#include <Xm/MenuShell.h>
#include <Xm/Text.h>
#include "ev_motif_common.hxx"
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <stdio.h>

// LTXun17843 support Multiple IGEN project for Vx4, and to plug a
// hole where the user could select a pattern index not referenced
// by a pattern available to the test object. 10-15-01 VG
static Widget find_patternNameDialog;
static Widget pattern_form;
static Widget find_patternSelectionBox1;
static Widget threadScrolledWindow1;
static Widget patternnamelist1;
static Widget patternScrolledWindow1;
static Widget threadlist1;
static Widget find_pingroupDialog;
static Widget patternnameLabel;
static Widget patternLabel;

int pattern_end = 0;
static int evm_pf_internal_mode = EVM_LEGACY_FINDER; // default
