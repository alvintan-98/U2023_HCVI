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
    
    `rc.h'
    Configuration file parsing

    $Id: rc.h,v 1.6 2002/03/11 16:22:15 fellowsd Exp $
*/

#ifndef WAVE_RC_H
#define WAVE_RC_H

#include <stdio.h>

struct rc_entry {
    char *name;
    int (*parse) (char *);
    void (*write) (FILE *handle);
};

void read_rc_file (void);
void read_rc_file_driver(int driver_entryc, struct rc_entry *driver_entryv);
void write_rc_file (void);
int get_rgb_from_name (char *str);

extern int rc_line_no;

#endif
