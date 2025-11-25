/*    
    The GTKWave electronic waveform viewer
    Copyright (C) 1999-2002 Tony Bybell
    Copyright (C) 2000-2002 AMULET Group, Department of Computer Science
    The University of Manchester, Oxford Road, Manchester, M13 9PL, UK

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
    
    `utils.h'
    Utility functions

    $Id: utils.h,v 1.5 2002/02/20 16:28:10 fellowsd Exp $
*/

#ifndef WAVE_UTILS_H
#define WAVE_UTILS_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "alloc.h"
#include "analyzer.h"
#include "currenttime.h"
#include "debug.h"
#include "tree.h"

#define SYMPRIME 65519
#define WAVE_DECOMPRESSOR "gzip -cd " /* zcat alone doesn't cut it for AIX */

struct fac {
    int array_height, msb, lsb, len;
    char *name;
    unsigned int lastchange, flags;
    struct Node *resolve_lxt_alias_to;
    char bus;
};

struct symbol {
    struct symbol *nextinaet;   /* for aet node chaining */
    struct HistEnt *h;          /* points to previous one */
    struct symbol *vec_root, *vec_chain;
    struct symbol *next;        /* for hash chain */
    char *name;
    char selected;              /* for the clist object */
    struct Node *n;
};

struct symchain {		/* for restoring state of ->selected in signal regex search */
    struct symchain *next;
    struct symbol *symbol;
};

struct symbol *symfind (char *);
struct symbol *symadd (char *, int);
int hash (char *s);

void copy_change_delim(char *dst, const char *src);
struct HistEnt *histent_calloc (void);
void insert_histent(TimeType time, struct Node *n, char ch,
		    int regadd, char *vector, int cp, int direction);

void facsplit (char *, int *, int *);
int sigcmp (char *, char *);
void quicksort (struct symbol **, int, int);
void wave_heapsort (struct symbol **a, int num);

int parsewavline (char *);

extern TimeType start_time, end_time, current_time, time_scale;
extern int num_glitches, num_glitch_regions;
extern struct symbol **sym, **facs;
extern int numfacs, longestname, hashcache;
extern struct symbol *firstnode, *curnode;
extern char facs_are_sorted, anna_compatibility, atomic_vectors;
extern int explicit_zero_subscripts; /* 0=yes, -1=no */

/* additions to bitvec.c because of search.c/menu.c ==> formerly in analyzer.h */
bvptr bits2vector (struct Bits *b);
struct Bits *makevec_selected (char *vec, int numrows, char direction);
int add_vector_selected (char *alias, int numrows, char direction);
struct Bits *makevec_range (char *vec, int lo, int hi, char direction);
int add_vector_range (char *alias, int lo, int hi, char direction);
struct Bits *makevec_chain (char *vec, struct symbol *sym, int len);
int add_vector_chain (struct symbol *s, int len);
char *makename_chain (struct symbol *sym);

#endif
