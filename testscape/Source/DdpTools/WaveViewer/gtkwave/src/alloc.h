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

    `alloc.h'
    alloca(3) definition

    $Id: alloc.h,v 1.5 2002/02/11 15:38:22 bardslea Exp $
*/

#ifndef WAVE_ALLOCA_H
#define WAVE_ALLOCA_H

#include <stdlib.h>
#include "../config.h"

/*
    if your system really doesn't have alloca() at all, 
    you can force functionality by using malloc
    instead.  but note that you're going to have some
    memory leaks because of it.  you have been warned.
*/

#ifdef _MSC_VER
#define alloca _alloca
#endif

#ifndef __GNUC__
# if HAVE_ALLOCA_H
#  include <alloca.h>
# else
#  ifdef _AIX
#   pragma alloca
#  else
#   ifndef alloca               /* predefined by HP cc +Olibcalls */
void *alloca ( size_t );
#   endif
#  endif
# endif
#else
# if HAVE_ALLOCA_H
#  include <alloca.h>
# endif
#endif

#define wave_alloca alloca

#endif
