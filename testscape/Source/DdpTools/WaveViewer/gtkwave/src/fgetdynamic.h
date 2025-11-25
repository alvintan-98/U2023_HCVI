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

    `fgetdynamic.h'
    fget(3) with dynamic allocation

    $Id: fgetdynamic.h,v 1.5 2002/02/20 16:28:08 fellowsd Exp $
*/

#ifndef WAVE_FGETDYNAMIC_H
#define WAVE_FGETDYNAMIC_H

#include <stdio.h>
#include <stdlib.h>
#include "alloc.h"

extern char *fgetmalloc (FILE * handle);

#endif
