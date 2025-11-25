/*
    The GTKWave electronic waveform viewer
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

    `help.h'
    Declarations of help strings.
*/

#ifndef WAVE_HELP
#define WAVE_HELP(token) help_index(token)

extern void help_index(int);
typedef struct {
    const char *bold, *rest;
} gtkwave_help_strings_struct;
extern gtkwave_help_strings_struct gtkwave_help_strings[];

/* BE CAREFUL TO KEEP THIS IN SYNC WITH ARRAY IN HELP.H */
enum {
    WAVE_HELP_ZOOM_START,
    WAVE_HELP_ZOOM_END,
    WAVE_HELP_ZOOM_OUT,
    WAVE_HELP_ZOOM_IN,
    WAVE_HELP_ZOOM_UNDO,
    WAVE_HELP_ZOOM_REDO,
    WAVE_HELP_ZOOM_BEST,
    WAVE_HELP_PAGE_LEFT,
    WAVE_HELP_PAGE_RIGHT,
    WAVE_HELP_SHIFT_LEFT,
    WAVE_HELP_SHIFT_RIGHT,
    WAVE_HELP_MARK_LIST,
    WAVE_HELP_MARK_MAKE,
    WAVE_HELP_MARK_DEL,
    WAVE_HELP_MARK_DELALL,
    WAVE_HELP_DATA_ASCII,
    WAVE_HELP_DATA_HEX,
    WAVE_HELP_DATA_DEC,
    WAVE_HELP_DATA_SIGNDEC,
    WAVE_HELP_DATA_OCT,
    WAVE_HELP_DATA_BIN,
    WAVE_HELP_DATA_JUSTIFY,
    WAVE_HELP_DATA_INVERT,
    WAVE_HELP_DATA_REVERSE,
    WAVE_HELP_DATA_EXCLUDE,
    WAVE_HELP_DATA_INCLUDE,
    WAVE_HELP_EDIT_MAXHIER,
    WAVE_HELP_EDIT_BLANK,
    WAVE_HELP_EDIT_COMMENT,
    WAVE_HELP_EDIT_ALIAS,
    WAVE_HELP_EDIT_UNALIAS,
    WAVE_HELP_EDIT_CUT,
    WAVE_HELP_EDIT_PASTE,
    WAVE_HELP_EDIT_EXPAND,
    WAVE_HELP_EDIT_COMBDOWN,
    WAVE_HELP_EDIT_COMBUP,
    WAVE_HELP_EDIT_REDUCE,
    WAVE_HELP_EDIT_HIGHALL,
    WAVE_HELP_EDIT_HIGHNONE,
    WAVE_HELP_SIGS_ADD,
    WAVE_HELP_SIGS_PATSEARCH,
    WAVE_HELP_EDIT_HIGHRE,
    WAVE_HELP_VIEW_CENTRE,
    WAVE_HELP_VIEW_MAXMARK,
    WAVE_HELP_TIME_ZOOM,
    WAVE_HELP_HELP_HELP,        /* I like this identifier! */
    WAVE_HELP_HELP_ABOUT,
    WAVE_HELP_TIME_WARP,
    WAVE_HELP_FILE_OPENLOG,
    WAVE_HELP_FILE_QUIT,
    WAVE_HELP_EDIT_CHANGEALL,
    WAVE_HELP_EDIT_CHANGE,
    WAVE_HELP_FILE_PRINT,
    WAVE_HELP_FILE_OPEN,
    WAVE_HELP_FILE_LOAD,
    WAVE_HELP_FILE_SAVE,
    WAVE_HELP_SIGS_SORTASCII,
    WAVE_HELP_SIGS_SORTDICT,
    WAVE_HELP_SIGS_SORTSIG,
    WAVE_HELP_SIGS_SORTREV,
    WAVE_HELP_EDIT_SAVEPROPS,
    WAVE_HELP_EDIT_DISPDIGITAL,
    WAVE_HELP_EDIT_DISPANALOG,
};

#endif /* WAVE_HELP */
