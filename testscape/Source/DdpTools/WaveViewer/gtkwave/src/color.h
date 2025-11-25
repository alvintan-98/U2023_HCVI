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

    `color.h'
    Colour handling

    $Id: color.h,v 1.6 2002/03/08 14:43:44 fellowsd Exp $
*/

#ifndef WAVE_COLOR_H
#define WAVE_COLOR_H

#include <stdlib.h>
#include <gtk/gtk.h>

extern int color_back;
extern int color_float;
extern int color_grid;
extern int color_high;
extern int color_ifill;
extern int color_init;
extern int color_low;
extern int color_mark;
extern int color_mid;
extern int color_time;
extern int color_timeb;
extern int color_trans;
extern int color_umark;
extern int color_value;
extern int color_vbox;
extern int color_vtrans;
extern int color_x;
extern int color_xfill;

GdkGC *alloc_color (GtkWidget * widget, int tuple, GdkGC * fallback); /* tuple is encoded as 32bit: --RRGGBB (>=0 is valid) */

#endif
