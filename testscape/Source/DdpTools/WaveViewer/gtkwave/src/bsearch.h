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

    `bsearch.h'
    Binary search compare predicates

    $Id: bsearch.h,v 1.6 2002/02/20 16:28:07 fellowsd Exp $
*/

#ifndef WAVE_BSEARCH_H
#define WAVE_BSEARCH_H

int bsearch_timechain (TimeType key);
hptr bsearch_node (nptr n, TimeType key);
vptr bsearch_vector (bvptr b, TimeType key);
char *bsearch_trunc (char *ascii, int maxlen);
struct symbol *bsearch_facs (char *ascii);

extern int maxlen_trunc;
extern TimeType shift_timebase, shift_timebase_default_for_add;

extern hptr *max_compare_index;
extern vptr *vmax_compare_index;

#endif
