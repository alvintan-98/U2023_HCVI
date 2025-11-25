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
    
    `tree.h'
    Signal search tree dialogue tree handling

    $Id: tree.h,v 1.9 2002/02/20 16:28:10 fellowsd Exp $
*/

#ifndef WAVE_TREE_H
#define WAVE_TREE_H

#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "debug.h"
#include "utils.h"

extern char hier_delimeter, hier_was_explicitly_set, alt_hier_delimeter;
extern char hier_grouping;
extern struct tree *selectedtree;

struct tree
{
    struct tree *parent;        /* null if toplevel */
    struct tree *next;
    struct tree *child;
    char *name;
    int which;                  /* 'i' for facs[i] table, -1 means not a full signame */
};

struct treechain
{
    struct tree *tree;          /* top of list of selected item in hierarchy */
    struct tree *label;         /* actual selected item in hierarchy */
    struct treechain *next;
};

extern struct tree *treeroot;

void init_tree (void);
void build_tree_from_name (char *s, int which);
int treeprune (struct tree *t);
#ifdef DEBUG_FACILITIES
void treedebug (struct tree *t, char *s);
#endif
void maketree (GtkCTreeNode * subtree, struct tree *t);

/* char *leastsig_hiername (char *nam); */

#endif
