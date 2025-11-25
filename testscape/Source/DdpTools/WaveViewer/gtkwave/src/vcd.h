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
    
    `vcd.h'
    VCD file parser

    $Id: vcd.h,v 1.11 2002/02/21 14:08:58 fellowsd Exp $
*/

#ifndef WAVE_VCD_H
#define WAVE_VCD_H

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

#define VCD_BSIZ 32768          /* size of getch() emulation buffer--this val should be ok */

struct sym_chain {
    struct sym_chain *next;
    struct symbol *val;
};

struct slist {
    struct slist *next;
    char *str;
    int len;
};

struct vcdsymbol {
    struct vcdsymbol *root, *chain;
    struct symbol *sym_chain;

    struct vcdsymbol *next;
    char *name;
    char *id;
    unsigned char vartype;
    int msi, lsi;
    int size;
    char *value;
    struct queuedevent *ev;     /* only if vartype==V_EVENT */
    struct Node **narray;
};

struct queuedevent {
    struct queuedevent *next;
    struct vcdsymbol *sym;
    TimeType last_event_time;   /* make +1 == 0 if there's not an event there too */
};

#endif


//############# New code ###################

void strcpy_vcdalt(char *too, char *from, char delim);

#ifdef _MSC_VER
void vcd_init(void);
TimeType vcd_main (char *fname);
#endif
//############# End of new code #################
