/*    
    The GTKWave electronic waveform viewer
    Copyright (C) 2000 Udi Finkelstein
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
    
   `print.h'
   Printing

   $Id: print.h,v 1.6 2002/02/03 23:05:13 bardslea Exp $
*/

/*
    This module has been re-implemented by Udi Finkelstein.
    Since it is no longer a PostScript-only module, it had been
    renamed "print.c".

    Much of the code has been "C++"-ized in style, yet written in C.
    We use classes, virtual functions, class members, and "this" pointers
    written in C.
*/

#ifndef WAVE_PRINT_H
#define WAVE_PRINT_H

typedef void print_image_function (FILE *, gdouble, gdouble, gboolean,
  gboolean);

print_image_function print_mif_image;
print_image_function print_ps_image;

#endif
