/*
	The GTKWave electronic waveform viewer
	Copyright (C) 2000-2002 AMULET Group, Department of Computer Science
	The University of Manchester, Oxford Road, Manchester, M13 9PL, UK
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

	`gui_cb.h'
	GUI Callbacks

	$Id: gui_cb.h,v 1.10 2002/06/27 10:19:01 bardslea Exp $
*/

#include <gtk/gtk.h>

void
on_file_open_menuitem_activate (GtkMenuItem * menuitem, gpointer user_data);

void on_openLog_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_file_quit_menuitem_activate (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_setTraceMaxHier_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
on_edit_insertBlank_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void
  on_edit_insertComment_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
on_edit_aliasTrace_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void
  on_edit_removeAliases_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void on_edit_cut_menuitem_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_edit_paste_menuitem_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_edit_expand_menuitem_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_edit_combine_down_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void
on_edit_combine_up_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void
  on_edit_reduce_single_bit_vectors_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_format_hex_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_format_decimal_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_formal_signed_decimal_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_format_binary_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_formal_octal_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_format_right_justify_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_format_invert_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_format_reverse_bits_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_show_change_all_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_show_change_first_selected_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
on_edit_exclude_menuitem_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_edit_show_menuitem_activate (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_select_regexp_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_select_all_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_unselect_all_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void on_properties_activate (GtkMenuItem * menuitem, gpointer user_data);

void
  on_traces_pattern_search_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void on_time_menu_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_time_move_to_time_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void on_time_zoomLevel_activate (GtkMenuItem * menuitem, gpointer user_data);

void
  on_time_zoom_zoom_factor_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
on_time_zoom_zoom_in_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void
on_time_zoom_bestFit_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void
on_time_zoom_start_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void
on_time_zoom_end_menuitem_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_time_zoom_undo_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void on_time_zoom_redo_activate (GtkMenuItem * menuitem, gpointer user_data);

void
  on_time_step_step_left_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_time_step_step_right_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_time_page_page_left_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_time_page_page_right_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void on_markers_menu_activate (GtkMenuItem * menuitem, gpointer user_data);

void
  on_markers_editMarkers_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_markers_placeMarker_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_markers_removeMarker_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_markers_collect_all_named_markers_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void on_view_menu_activate (GtkMenuItem * menuitem, gpointer user_data);

void
  on_view_dynamic_resize_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
on_view_center_zooms_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void
  on_view_toggle_max_marker_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_view_draw_roundcap_vectors_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_view_left_justified_signals_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_view_right_justified_signals_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void on_help_menu_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_help_about_menuitem_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_help_gtkwave_help_menuitem_activate (GtkMenuItem * menuitem,
  gpointer user_data);

void on_pageLeft_clicked (GtkButton * button, gpointer user_data);

void on_pageRight_clicked (GtkButton * button, gpointer user_data);

void on_fromEntry_changed (GtkEditable * editable, gpointer user_data);

void on_toEntry_changed (GtkEditable * editable, gpointer user_data);

void on_stepLeft_clicked (GtkButton * button, gpointer user_data);

void on_stepRight_clicked (GtkButton * button, gpointer user_data);

void on_autocoal_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void
on_autocoalRev_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void on_autoname_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void
on_searchHierGroup_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void on_showGrid_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void on_showBase_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void
on_constMarkUpdate_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void on_pow10snap_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void on_fullPrec_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void on_pageLength_changed (GtkEditable * editable, gpointer user_data);

void on_dragZoom_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void on_zoomFactor_changed (GtkEditable * editable, gpointer user_data);

void on_waveScroll_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void on_logNever_clicked (GtkButton * button, gpointer user_data);

void on_logError_clicked (GtkButton * button, gpointer user_data);

void on_logAlways_clicked (GtkButton * button, gpointer user_data);

void on_propsCancel_clicked (GtkButton * button, gpointer user_data);

void on_propsOK_clicked (GtkButton * button, gpointer user_data);

gboolean
search_delete_callback (GtkWidget * widget,
  GdkEvent * event, gpointer user_data);

void
search_signals_notebook_switch_page (GtkNotebook * notebook,
  GtkNotebookPage * page, gint page_num, gpointer user_data);

void
search_hier_select_row_callback (GtkCList * clist,
  gint row, gint column, GdkEvent * event, gpointer user_data);

void
search_hier_unselect_row_callback (GtkCList * clist,
  gint row, gint column, GdkEvent * event, gpointer user_data);

void
search_regexp_entry_activate_callback (GtkEditable * editable,
  gpointer user_data);

void search_regexp_match_all_callback (GtkButton * button, gpointer user_data);

void
search_regexp_unselect_all_callback (GtkButton * button, gpointer user_data);

void search_regexp_select_all_callback (GtkButton * button, gpointer user_data);

void
search_regexp_list_select_row_callback (GtkCList * clist,
  gint row, gint column, GdkEvent * event, gpointer user_data);

void
  search_regexp_list_unselect_row_callback
  (GtkCList * clist,
  gint row, gint column, GdkEvent * event, gpointer user_data);

void search_append_callback (GtkButton * button, gpointer user_data);

void search_insert_callback (GtkButton * button, gpointer user_data);

void search_replace_callback (GtkButton * button, gpointer user_data);

void search_close_callback (GtkButton * button, gpointer user_data);

gboolean
markers_sortByName (GtkWidget * widget,
  GdkEventButton * event, gpointer user_data);

gboolean
markers_sortByPosition (GtkWidget * widget,
  GdkEventButton * event, gpointer user_data);

gboolean
on_hierarchy_entry_key_press_event (GtkWidget * widget,
  GdkEventKey * event, gpointer user_data);

void on_hierarchy_entry_activate (GtkEditable * editable, gpointer user_data);

void clicked_zoomOut (GtkButton * button, gpointer user_data);

//########## New code ###########
void clicked_refreshSignals (GtkButton * button, gpointer user_data);
//########## End of new code ####

void clicked_zoomIn (GtkButton * button, gpointer user_data);

void clicked_zoomFit (GtkButton * button, gpointer user_data);

void clicked_zoomStart (GtkButton * button, gpointer user_data);

void clicked_zoomEnd (GtkButton * button, gpointer user_data);

void clicked_zoomUndo (GtkButton * button, gpointer user_data);

void clicked_zoomRedo (GtkButton * button, gpointer user_data);

gboolean
on_topLevel_delete_event (GtkWidget * widget,
  GdkEvent * event, gpointer user_data);

gboolean
on_logWindow_delete_event (GtkWidget * widget,
  GdkEvent * event, gpointer user_data);

void on_closeLog_clicked (GtkButton * button, gpointer user_data);

void on_fetchLength_changed (GtkEditable * editable, gpointer user_data);

void on_pageLengthUnits_clicked (GtkButton * button, gpointer user_data);

void on_fetchLengthUnits_clicked (GtkButton * button, gpointer user_data);

void
on_traces_notebook_switch_page (GtkNotebook * notebook,
  GtkNotebookPage * page, gint page_num, gpointer user_data);

void on_regexp_type_clicked (GtkButton * button, gpointer user_data);

gboolean
on_markerDialog_delete_event (GtkWidget * widget,
  GdkEvent * event, gpointer user_data);

gboolean
on_properties_delete_event (GtkWidget * widget,
  GdkEvent * event, gpointer user_data);

void
  on_edit_data_format_octal_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_format_signed_decimal_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_format_ascii_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void
  on_edit_data_format_justify_menuitem_activate
  (GtkMenuItem * menuitem, gpointer user_data);

void on_genericEntryCancel_clicked (GtkButton * button, gpointer user_data);

void on_genericEntryOK_clicked (GtkButton * button, gpointer user_data);

gboolean
on_logWindow_destroy_event (GtkWidget * widget,
  GdkEvent * event, gpointer user_data);

gboolean
on_logWindow_destroyed (GtkWidget * widget,
  GdkEvent * event, gpointer user_data);

void
on_dynamicResize_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void
on_roundcapVectors_toggled (GtkToggleButton * togglebutton, gpointer user_data);

void on_sigJustLeft_clicked (GtkButton * button, gpointer user_data);

void on_sigJustRight_clicked (GtkButton * button, gpointer user_data);

gboolean
on_genericEntryDialog_delete_event (GtkWidget * widget,
  GdkEvent * event, gpointer user_data);

GtkWidget *BuildMainWindow (void);

void
on_markerList_select_row (GtkCList * clist,
  gint row, gint column, GdkEvent * event, gpointer user_data);

void on_markersClose_clicked (GtkButton * button, gpointer user_data);

gboolean
on_genericEntry_key_press_event (GtkWidget * widget,
  GdkEventKey * event, gpointer user_data);

void on_markersAccept_clicked (GtkButton * button, gpointer user_data);

void on_file_print_activate (GtkMenuItem * menuitem, gpointer user_data);

void on_file_openTraces_activate (GtkMenuItem * menuitem, gpointer user_data);

void on_file_saveTraces_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_traces_sort_ascii_activate (GtkMenuItem * menuitem, gpointer user_data);

void on_traces_sort_dict_activate (GtkMenuItem * menuitem, gpointer user_data);

void
on_traces_sort_sigsort_activate (GtkMenuItem * menuitem, gpointer user_data);

void on_traces_sort_rev_activate (GtkMenuItem * menuitem, gpointer user_data);

void on_printPS_clicked (GtkButton * button, gpointer user_data);

void on_printMIF_clicked (GtkButton * button, gpointer user_data);

void on_printFileDoSelect_clicked (GtkButton * button, gpointer user_data);

void on_printSize_clicked (GtkButton * button, gpointer user_data);

void on_printFull_clicked (GtkButton * button, gpointer user_data);

void on_printCancel_clicked (GtkButton * button, gpointer user_data);

void on_printOK_clicked (GtkButton * button, gpointer user_data);

void on_printFileSelectOK_clicked (GtkButton * button, gpointer user_data);

void on_printFileSelectCancel_clicked (GtkButton * button, gpointer user_data);

void on_loadTracesOK_clicked (GtkButton * button, gpointer user_data);

void on_loadTracesCancel_clicked (GtkButton * button, gpointer user_data);

void on_saveTracesOK_clicked (GtkButton * button, gpointer user_data);

void on_saveTracesCancel_clicked (GtkButton * button, gpointer user_data);

void on_printOrientation_clicked (GtkButton * button, gpointer user_data);

void on_stepSizeEntry_changed (GtkEditable * editable, gpointer user_data);

void
on_edit_extendTrace_activate           (GtkMenuItem     *menuitem,
                                        gpointer         user_data);

void
on_edit_extendTrace_menuitem_activate  (GtkMenuItem     *menuitem,
                                        gpointer         user_data);

void
on_edit_extendTrace_menuitem_activate  (GtkMenuItem     *menuitem,
                                        gpointer         user_data);

void
on_save_properites_activate            (GtkMenuItem     *menuitem,
                                        gpointer         user_data);

void
on_save_properites_activate            (GtkMenuItem     *menuitem,
                                        gpointer         user_data);

void
on_setOscFrom_changed                  (GtkEditable     *editable,
                                        gpointer         user_data);

void
on_setOscTo_changed                    (GtkEditable     *editable,
                                        gpointer         user_data);

void
on_setOscCancel_clicked                (GtkButton       *button,
                                        gpointer         user_data);

void
on_setOscOK_clicked                    (GtkButton       *button,
                                        gpointer         user_data);

void
on_edit_display_format_digital_activate
                                        (GtkMenuItem     *menuitem,
                                        gpointer         user_data);

void
on_edit_display_format_analogue_activate
                                        (GtkMenuItem     *menuitem,
                                        gpointer         user_data);

void
on_traces_menu_activate                (GtkMenuItem     *menuitem,
                                        gpointer         user_data);

void
on_traces_add_traces_menuitem_activate (GtkMenuItem     *menuitem,
                                        gpointer         user_data);

void
on_handlebox_toggle_clicked            (GtkButton       *button,
                                        gpointer         user_data);

void
on_filter_dialogue_ok                  (GtkButton       *button,
                                        gpointer         user_data);

void
on_filter_dialogue_cancel              (GtkButton       *button,
                                        gpointer         user_data);

void
on_display_format_filter_activate      (GtkMenuItem     *menuitem,
                                        gpointer         user_data);
