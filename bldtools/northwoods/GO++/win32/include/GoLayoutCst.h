/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

#ifndef _GOLAYOUTCST_H_
#define _GOLAYOUTCST_H_

#define LD_DIRECTION_UP    0
#define LD_DIRECTION_DOWN  1
#define LD_DIRECTION_LEFT  2
#define LD_DIRECTION_RIGHT 3

#define LD_CYCLEREMOVE_GREEDY 0
#define LD_CYCLEREMOVE_DFS    1

#define LD_LAYERING_LONGESTPATHSINK   0
#define LD_LAYERING_LONGESTPATHSOURCE 1
#define LD_LAYERING_OPTIMALLINKLENGTH 2

#define LD_INITIALIZE_NAIVE  0
#define LD_INITIALIZE_DFSOUT 1
#define LD_INITIALIZE_DFSIN  2

#define LD_AGGRESSIVE_TRUE  0
#define LD_AGGRESSIVE_FALSE 1

#endif