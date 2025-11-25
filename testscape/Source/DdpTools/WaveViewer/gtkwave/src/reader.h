/*    
 * The GTKWave electronic waveform viewer
 * Copyright (C) 2002 University of Manchester
 * 
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 * 
 * `reader.h'
 * Generic interface to trace file reading engines.
 *
 * $Id: reader.h,v 1.4 2002/02/25 09:53:19 fellowsd Exp $
 */

#ifndef GTKWAVE_READER_H
#define GTKWAVE_READER_H

#include <glib.h>
#include "debug.h"
#include "analyzer.h"
#include "rc.h"

#define READER_DRIVER_VERSION 0

typedef struct reader_driver {
    /* Generic stuff */
    unsigned int version;
    const char *name;
    const char **extensions;
    gboolean handles_compressed, autosave_enabled;
    const char *rcs_revision;

    /* Primary operations */
    TimeType (* load_declarations) (char *fname);
    void (*seek_end) (void);
    void (*load_times) (TimeType from, TimeType to);
    void (*import_trace) (nptr np);
    void (*cleanup) (void);

    /* Config file extensions */
    int config_length;
    struct rc_entry *config_vector;

    /* Configure GUI extensions */
    void (*append_config_panel) (GtkNotebook *notebook);
    void (*backup_properties) (void);
    void (*restore_properties) (void);
} reader_driver;

extern void register_reader_driver(reader_driver *d);

extern TimeType driver_load_declarations(char *fname);
extern void driver_seek_end(void);
extern gboolean driver_can_load_times(void);
extern void driver_load_times(TimeType from, TimeType to);
extern void driver_import_trace(nptr np);
extern void driver_cleanup(void);
extern const char *driver_name(void);
extern void driver_install_config_panel_extension(GtkWidget *tabbook);
extern void driver_backup_properties(void);
extern void driver_restore_properties(void);

#endif /* GTKWAVE_READER_H */
