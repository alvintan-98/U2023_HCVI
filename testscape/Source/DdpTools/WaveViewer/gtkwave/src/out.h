/*    
    The GTKWave electronic waveform viewer
    Copyright (C) 1999-2002 Tony Bybell
    
    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.
    
    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.
    
    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
    
    `out.h'
    Synopsis (EPIC) TimeMill .out file parser

    $Id: out.h,v 1.8 2002/02/21 14:08:57 fellowsd Exp $
*/

#ifndef WAVE_OUT_H
#define WAVE_OUT_H

#include <stdio.h>
#include <stdlib.h>

#ifndef _MSC_VER
#include <unistd.h>
#endif

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include "utils.h"
#include "alloc.h"
#include "debug.h"

#define OUT_BSIZ 32768          /* size of getch() emulation buffer--this val should be ok */

struct outsymbol {
    struct outsymbol *root, *chain;

    struct outsymbol *next;
    char *name;
    char *id;
    unsigned char vartype;
    int msi, lsi;
    int size;
    char *value;
    char branch_index;
    char one_of_set;
    struct Node **narray;
};

struct outfileinfo {
    char *name;
    double vdd;
    double time_resolution;
    double current_resolution;
    double voltage_resolution;
    double math_resolution;
    double high_threshold;
    double low_threshold;
    long num_of_nodes;
    long num_of_elems;
    long num_of_extras;
    char bus_notation[3];
    char hier_separator;
    char cse;

};

#endif

//############# New code ###################
void out_init(void);
//############# End of new code #################
