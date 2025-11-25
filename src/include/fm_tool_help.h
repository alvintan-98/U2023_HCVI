#ifndef FM_TOOL_HELP_H
#define FM_TOOL_HELP_H


/* -*- Mode:C; tab-width: 8 -*-
 * remote.c --- remote control of Netscape Navigator for Unix.
 * version 1.1.3, for Netscape Navigator 1.1 and newer.
 *
 * Copyright © 1996 Netscape Communications Corporation, all rights reserved.
 * Created: Jamie Zawinski <jwz@netscape.com>, 24-Dec-94.
 *
 * Permission to use, copy, modify, distribute, and sell this software and its
 * documentation for any purpose is hereby granted without fee, provided that
 * the above copyright notice appear in all copies and that both that
 * copyright notice and this permission notice appear in supporting
 * documentation.  No representations are made about the suitability of this
 * software for any purpose.  It is provided "as is" without express or
 * implied warranty.
 *
 * To compile:
 *
 *    cc -o netscape-remote remote.c -DSTANDALONE -lXmu -lX11
 *
 * To use:
 *
 *    netscape-remote -help
 *
 * Documentation for the protocol which this code implements may be found at:
 *
 *    http://home.netscape.com/newsref/std/x-remote.html
 *
 * Bugs and commentary to x_cbug@netscape.com.
 */

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <X11/Xmu/WinUtil.h>	/* for XmuClientWindow() */

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#include <Xm/Xm.h>

#define FIX_UI_DELAY 3000

void xpose_update_delay ( Widget ww, XmTraversalDirection ); // 132821 support



#define EV_FM_TOOL_RPC_CONTROL     300006
#define EV_FM_TOOL_RPC_LT          300010          /*  Levels           Tool */
#define EV_FM_TOOL_RPC_DT          300011          /*  Device           Tool */
#define EV_FM_TOOL_RPC_ST          300012          /*  Spec             Tool */
#define EV_FM_TOOL_RPC_TT          300013          /*  Test             Tool */
#define EV_FM_TOOL_RPC_FT          300014          /*  Flow             Tool */
#define EV_FM_TOOL_RPC_LW          300015          /*  WaveForm         Tool */
#define EV_FM_TOOL_RPC_PT          300016          /*  Pattern          Tool */
#define EV_FM_TOOL_RPC_ET          300017          /*  Error            Tool */
#define EV_FM_TOOL_RPC_OT          300018          /*  Operator         Tool */
#define EV_FM_TOOL_RPC_AT          300019          /*  Access           Tool */
#define EV_FM_TOOL_RPC_CT          300020          /*  Config           Tool */
#define EV_FM_TOOL_RPC_SMT         300021          /*  Shmoo            Tool */
#define EV_FM_TOOL_RPC_PST         300022          /*  PatternSequence 	Tool */
#define EV_FM_TOOL_RPC_LGT         300023          /*  Log              Tool */
#define EV_FM_TOOL_RPC_PHT         300024          /*  Photo            Tool */
#define EV_FM_TOOL_RPC_TRIGT       300025          /*  Trigger          Tool */
#define EV_FM_TOOL_RPC_HT          300026          /*  Hardware         Tool */
#define EV_FM_TOOL_RPC_PDT         300027          /*  PlotData         Tool */
#define EV_FM_TOOL_RPC_PVT         300028          /*  PlotView         Tool */
#define EV_FM_TOOL_RPC_TM          300029          /*  TestMethod       Tool */
#define EV_FM_TOOL_RPC_EXPRT       300030          /*  Expression       Tool */
#define EV_FM_TOOL_RPC_spare2      300031          /*  spares                */
#define EV_FM_TOOL_RPC_spare3      300032          /*  spares                */
#define EV_FM_TOOL_RPC_spare4      300033          /*  spares                */
#define EV_FM_TOOL_RPC_spare5      300034          /*  spares                */
#define EV_FM_TOOL_RPC_VT          300035          /*  Vary             Tool */
#define EV_FM_TOOL_RPC_VTV         300036          /*  Vertical Vary    Tool */


// these functions retrieve the current help documents names. 130006
const char *getHelpContents();
const char *getHelpIndexName();
const char *getHelpAxis();
const char *getHelpBin();
const char *getHelpBitmap();
const char *getHelpBreak();
const char *getHelpConfiguration();
const char *getHelpExpr();
const char *getHelpFlow();
const char *getHelpGdt();
const char *getHelpHardware();
const char *getHelpLevels();
const char *getHelpLog();
const char *getHelpMargin();
const char *getHelpMemory();
const char *getHelpPackage();
const char *getHelpPatternDebug();
const char *getHelpPattern();
const char *getHelpPinstate();
const char *getHelpPlotData();
const char *getHelpPlotView();
const char *getHelpPatternSetup();
const char *getHelpPatternSequence();
const char *getHelpSpec();
const char *getHelpWafermap();
const char *getHelpWaveformCapture();
const char *getHelpWaveformCell();
const char *getHelpWaveform();
const char *getHelpTest();
const char *getHelpSignalHeader();
const char *getHelpError();


void InitFMHelpServer( signed int tool_rpc_number );
/* Trillium help server connector    */

int openDoc( const char *doc );
/* open document - FULL pathname     */

#endif /* !FM_TOOL_HELP_H */
