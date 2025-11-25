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
    
    `log.h'
    Log window control

    $Id: log.h,v 1.4 2002/02/21 14:08:56 fellowsd Exp $
*/

#ifndef WAVE_LOG_H
#define WAVE_LOG_H

#include <gtk/gtk.h>

enum LogLevels
{
    LOG_NEVER, LOG_ERROR, LOG_ALWAYS
};

extern void G_GNUC_PRINTF (2, 3) Log (gboolean isError, const char *fmt, ...);

extern enum LogLevels logLevel;

extern void G_GNUC_NORETURN G_GNUC_PRINTF (1, 2) panic (const char *fmt, ...);

#endif
