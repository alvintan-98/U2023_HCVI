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
    
    `main.h'
    GTKWave top level

    $Id: main.h,v 1.7 2002/02/22 11:53:14 fellowsd Exp $
*/

#ifndef WAVE_MAIN_H
#define WAVE_MAIN_H

#define HAVE_PANED_PACK         /* undefine this if you have an older GTK */

extern char *whoami, *TMP_FILE;

GtkWidget *create_entry_box (void);
GtkWidget *create_wavewindow (void);
GtkWidget *create_signalwindow (void);

extern GtkWidget *signalwindow;
extern GtkWidget *wavewindow;
extern char paned_pack_semantics; /* 1 for paned_pack, 0 for paned_add */

//######### New code ##################
int load_new_file (char *fname, char *fsettings);
//######### End of new code ############
#endif
