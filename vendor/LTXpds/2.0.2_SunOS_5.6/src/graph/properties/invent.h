/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This software is the confidential and proprietary information of KL
* Group, Inc. ("Confidential Information").  You shall not disclose such
* Confidential Information and shall use it only in accordance with the
* terms of the license agreement you entered into with KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef __XRT_INVENT_H
#define __XRT_INVENT_H

/*
 *  This structure defines a complete inventory of all the attributes
 *  of a graph.  It is used as a temporary location for XRT values
 *  when loading and saving XRT description files.  It is based on,
 *  but not identical to, the XrtImpl structure used within XRT/graph.
 */

#ifdef VAX
#if defined(VAXC)
#pragma member_alignment
#endif
#endif

#include <Xm/XrtPDSImageObj.h>

typedef enum {
    XRT_LOCALE_NOT_JAPANESE = 0,
    XRT_LOCALE_EUC_JP,
    XRT_LOCALE_SJIS
} XrtPropPageLocaleType;

/*
 *  This is the fundamental set of data types that XRT deals with (at
 *  least as far as the Property Editor is concerned).  The values in this
 *  type are used to index a set of routines which are used for parsing,
 *  extracting, saving and generating Intrinsics code for that particular
 *  type.  See inv_write.c, inv_read.c and inv_gxt.c for examples
 *  of how they are used.  Also the XrtInvProp table in invent.c
 *  to see how they are attached to all the known attributes.
 *
 *  Whenever a new data type is added, one must write new routines
 *  for each of these group of functions.  Also, if the new
 *  type is an enumerated type, then Key_tables must be written
 *  (see below) which map between the enumerated value, the
 *  Intrinsics string of that value, and the .XRT description string
 *  for that value.
*/

typedef enum {
	XRT_BOOL = 0,
	XRT_SHORT,
	XRT_INT,
	XRT_FLOAT,
	XRT_STRING,
	XRT_STRINGS,
	XRT_DSTYLE,
	XRT_DSTYLES,
	XRT_ADJUST,
	XRT_ANCHOR,
	XRT_ALIGN,
	XRT_GTYPE,
	XRT_FONT,
	XRT_ORDER,
	XRT_THRESHOLD,
	XRT_BRDR,
	XRT_DATA_FILE,
	XRT_VALUE_LBL,
	XRT_ANNO_MTHD,
	XRT_ANNO_PLCMT,
	XRT_ORG_PLCMT,
	XRT_NUM_MTHD,
	XRT_TMUNIT,
	XRT_MARKER_MTHD,
	XRT_SHDNG,
	XRT_ANG_UNIT,
	XRT_ROTATE,
	XRT_TXT_ATTACH,
	XRT_BUBBLE_MTHD,
	XRT_IMG_LAYOUT,
	XRT_IMG,

	XRT_NUM_TYPES			/* keep this last - tells size */
} XrtDType;

/*
 *	XRT Inventory Property structure.  Used to store information about
 *	a particular property/resource of XRT/graph.  An inventory table
 *	based on this structure is the backbone of the XRT Property Editor
 *	and xrt_gmf.
 */

typedef struct {
	XrtProperty	 res;			/* XRT Property Name */
	char		*token;			/* token which defines attribute */
	XrtDType	 dtype;			/* data type of attribute */
	char		*attr;			/* XRT attribute name */
	char		*xrt_name;		/* string-ized attr */
#if (_MIPS_SZPTR==64)
    long         offset;        /* offset into inventory */
    long         roffset;       /* offset for resource generation */
#else
    int          offset;        /* offset into inventory */
    int          roffset;       /* offset for resource generation */
#endif
	char		*sort_token;	/* tokens in sorted order */
	int			 sort_index;	/* index to look for sorted token */
	int			 pass;			/* the pass during which attribute gets set */
	int			 save;			/* save-able attribute; some are
								   for compatiblity only
								*/
} XrtInvProp;

/*
 *	XRT Property Info -- Used to get to the inventory table from the
 *	the XrtInventory structure and to store other pertinent property info.
 */

typedef struct {
	Bool		 appd;			/* Generate app default to resource file? */
	XrtProperty	 prop;			/* Back pointer into itable for property */
	XrtProperty	 prop_use_def;	/* Back pointer into itable for use_def*/
	char		*name;
} XrtPropInfo;

typedef struct {
	XrtPropertyType	type;
	int				offset;
} XrtPropType;

typedef struct {
    char	*name;
    int		 encoding;
} XrtPropJapaneseLocales;

#define XRT_PROP_NONE		(XRT_Y2AXIS_DATA_STYLE_USE_DEFAULT + 1)

#ifdef XRT_USE_FLOAT
#define XrtFloat					float
#else
#define XrtFloat					double
#endif
#define	XRT_NUM_AXES				3
#define XRT_NUM_CHART_GROUPS		2
#define XRT_NUM_MARKERS				2

#define OFF_XAXIS			chart_area.axis_list[0]
#define OFF_YAXIS			chart_area.axis_list[1]
#define OFF_Y2AXIS			chart_area.axis_list[2]
#define OFF_CHT_GRP_1		chart_group_list[0]
#define OFF_CHT_GRP_2		chart_group_list[1]
#define OFF_XMARKER			chart_area.marker_list[0]
#define OFF_YMARKER			chart_area.marker_list[1]

#define XAXIS(w)			w->OFF_XAXIS
#define YAXIS(w)			w->OFF_YAXIS
#define Y2AXIS(w)			w->OFF_Y2AXIS
#define CHT_GRP_1(w)	    w->OFF_CHT_GRP_1
#define CHT_GRP_2(w)	    w->OFF_CHT_GRP_2
#define XMARKER(w)			w->OFF_XMARKER
#define YMARKER(w)			w->OFF_YMARKER

typedef struct tag_XrtTextInventory	XrtTextInventory;

/* XrtImageStruct */
typedef struct tag_XrtImageStruct {
	XrtPDSImage		  img_obj;
	XrtImageLayout	  layout;
	XrtPropInfo		  img_obj_info;
	XrtPropInfo		  layout_info;
} XrtImageStruct;

/* XrtColorStruct */
typedef struct tag_XrtColorStruct {
	XrtColor		  name;
	XrtColor		  rgb;
	Boolean			  is_fg;
	XrtPropInfo		  info;
} XrtColorStruct;

/* XrtFontStruct */
typedef struct tag_XrtFontStruct {
	XrtFont			  font;
	char			  *name;
	XrtPropInfo		  info;
} XrtFontStruct;

/* DataStyle */
typedef struct tag_DataStyle {
	XrtDataStyle	 *item;
	Bool      		  use_default;
	XrtPropInfo		  info;
	XrtColorStruct	  color;
} DataStyle;

/* DataStyleList */
typedef struct tag_DataStylesList {
	XrtDataStyle	**item;
	int				  count;
	Bool      		  use_default;
	int				  current_item;
	int				  chart_group;
	XrtPropInfo		  info;
	XrtColorStruct	  line_color;
	XrtColorStruct	  symbol_color;
} DataStyleList;

/* StringList */
typedef struct tag_StringList {
	char			**item;
	int				  count;
	XrtPropInfo		  info;
} StringList;

/* TextAreaBag */
typedef struct tag_TextAreaBag {
	XrtTextInventory	**item;
	int				  	  count;
	int				  	  current_item;
} TextAreaBag;

/* ValueLabelList */
typedef struct tag_ValueLabelList {
	XrtValueLabel	**item;
	int				  count;
	XrtPropInfo		  info;
} ValueLabelList;


/* DerivedDouble */
typedef struct tag_DerivedDouble {
	XrtFloat		  value;
	Bool      		  use_default;
	XrtPropInfo		  info;
} DerivedDouble;

/* DerivedInt */
typedef struct tag_DerivedInt {
	int				  value;
	Bool      		  use_default;
	XrtPropInfo		  info;
} DerivedInt;

/* DerivedCoord */
typedef struct tag_DerivedCoord {
	XrtPosition		  value;
	Bool      		  use_default;
	XrtPropInfo		  info;
} DerivedCoord;

/* DerivedString */
typedef struct tag_DerivedString {
	char *			  value;
	Bool      		  use_default;
	XrtPropInfo		  info;
} DerivedString;

/* GridLines */
typedef struct tag_GridLines {
	DerivedDouble	  spacing;
	DataStyle		  data_style;
} GridLines;

/* TimeScale */
typedef struct tag_TimeScale {
	XrtTimeUnit		  unit;
	long			  base;
	DerivedString	  format;
	long			  offset;

	XrtPropInfo       unit_info;
	XrtPropInfo		  base_info;
} TimeScale;

/* Axis */
typedef struct tag_Axis {
	char					*name;
	XrtAxis					axis_id;
	
	DerivedDouble			data_min;
	DerivedDouble			data_max;
	DerivedDouble			min;
	DerivedDouble			max;
	DerivedDouble			num_spacing;
	DerivedDouble			origin;
	DerivedDouble			tick_spacing;
	DerivedInt				precision;			/* Must be int for Motif */
	
	Bool      				is_showing;
	Bool      				is_logarithmic;
	Bool      				is_reversed;

	char					*title;
	char					*label_format;
	ValueLabelList			value_label_list;
	TimeScale				time;				/* Only used for X Axis */
	GridLines				major_grid;
	DataStyle				data_style;
	XrtFontStruct			font;

	XrtRotate  				title_rotation;
	XrtRotate  				anno_rotation;
	XrtAnnoMethod			anno_method;
	XrtAnnoPlacement		anno_placement;
	XrtOriginPlacement		origin_placement;
	XrtNumMethod			num_method;
	
	XrtFloat				constant;			/* Only used for Y2 Axis */
	XrtFloat				multiplier;			/* Only used for Y2 Axis */
	
    XrtFloat			    origin_base;
	DerivedDouble			anno_angle;
	Bool			  		is_100_percent;

	XrtPropInfo      		is_showing_info;
	XrtPropInfo      		is_logarithmic_info;
	XrtPropInfo      		is_reversed_info;
	XrtPropInfo      		title_info;
	XrtPropInfo      		label_format_info;
	XrtPropInfo      		title_rotation_info;
	XrtPropInfo      		anno_rotation_info;
	XrtPropInfo      		anno_method_info;
	XrtPropInfo      		anno_placement_info;
	XrtPropInfo      		origin_placement_info;
	XrtPropInfo      		num_method_info;
	XrtPropInfo      		constant_info;
	XrtPropInfo      		multiplier_info;
	XrtPropInfo      		origin_base_info;
	XrtPropInfo      		is_100_percent_info;
} Axis;

/* Bar */
typedef struct tag_Bar {
	int				  cluster_overlap;
	int				  cluster_width;
	
	XrtPropInfo       cluster_overlap_info;
	XrtPropInfo       cluster_width_info;
} Bar;

/* Border */
typedef struct tag_Border {
	XrtBorder	  	  style;
	XrtDimension	  width;
	
	XrtPropInfo       style_info;
	XrtPropInfo       width_info;
} Border;

/* Bubble */
typedef struct tag_Bubble {
    XrtBubbleMethod   method;
    XrtFloat          min;
    XrtFloat          max;

	XrtPropInfo		  method_info;
	XrtPropInfo		  min_info;
	XrtPropInfo		  max_info;
} Bubble;

/* Candle */
typedef struct tag_Candle {
	Bool      		  is_complex;
	XrtPropInfo       is_complex_info;
} Candle;

/* Coord */
typedef struct tag_Coord {
	XrtPosition		  x;
	XrtPosition		  y;
} Coord;

/* DataCoord */
typedef struct tag_DataCoord {
	XrtFloat		  x;
	XrtFloat		  y;
	int				  chart_group;

	XrtPropInfo       x_info;
	XrtPropInfo       y_info;
	XrtPropInfo       chart_group_info;
} DataCoord;

/* DataIndex */
typedef struct tag_DataIndex {
	int				  set;
	int				  point;
	int				  chart_group;

	XrtPropInfo       set_info;
	XrtPropInfo       point_info;
	XrtPropInfo       chart_group_info;
} DataIndex;

/* Interior */
typedef struct tag_Interior {
	XrtColorStruct	  fg;
	XrtColorStruct	  bg;
	XrtImageStruct	  image;
} Interior;

/* HiLo */
typedef struct tag_HiLo {
	Bool      		  open_is_showing;
	Bool      		  close_is_showing;
	Bool			  open_close_full_width;
	
	XrtPropInfo       open_is_showing_info;
	XrtPropInfo       close_is_showing_info;
	XrtPropInfo       open_close_full_width_info;
} HiLo;

/* Location */
typedef struct tag_Location {
	DerivedCoord	  x;
	DerivedCoord	  y;
	DerivedCoord	  width;
	DerivedCoord	  height;
} Location;

/* Marker */
typedef struct tag_Marker {
	DataStyle		  data_style;
	Bool      		  is_showing;
	XrtMarkerMethod	  method;
	DataIndex		  index;
	DataCoord		  value;

	XrtAxis			  marker_id;
	XrtPropInfo       is_showing_info;
	XrtPropInfo       method_info;
} Marker;

/* Pie */
typedef struct tag_Pie {
	DataStyle		  other_data_style;
	Bool			  merge_missing_slices;
	char			 *other_label;
	XrtPieOrder		  sort_order;
	XrtPieThresholdMethod
					  threshold_method;
    XrtFloat          threshold_value;
	int				  min_slices;
	XrtFloat		  start_angle;

	XrtPropInfo		  merge_missing_slices_info;
	XrtPropInfo       other_label_info;
	XrtPropInfo       sort_order_info;
	XrtPropInfo       threshold_method_info;
	XrtPropInfo       threshold_value_info;
	XrtPropInfo       min_slices_info;
	XrtPropInfo       start_angle_info;
} Pie;

/* Polar */
typedef struct tag_Polar {
	Bool			  is_half_range;
    Bool              allow_neg_values;

	XrtPropInfo       is_half_range_info;
    XrtPropInfo       allow_neg_values_info;
} Polar;

/* PlotArea */
typedef struct tag_PlotArea {
	Bool      		  is_boxed;
	Interior		  interior;
	DerivedCoord	  top;
	DerivedCoord	  bottom;
	DerivedCoord	  left;
	DerivedCoord	  right;

	XrtPropInfo       is_boxed_info;
} PlotArea;

/* View3D */
typedef struct tag_View3D {
	int				  depth;
	int				  rotation;
	int				  inclination;
	XrtShading		  shading;

	XrtPropInfo       depth_info;
	XrtPropInfo       rotation_info;
	XrtPropInfo       inclination_info;
	XrtPropInfo       shading_info;
} View3D;

/* ChartArea */
typedef struct tag_ChartArea {
	Bool      		  invert_orientation;	/* is_horizontal */
	Bool      		  transpose_data;		/* ignored -- backwars compat */
	PlotArea		  plot_area;
	Border			  border;
	Location		  location;
	Interior		  interior;
	Candle			  candle;
	Bar				  bar;
	Pie				  pie;
	HiLo			  hilo;
	Polar			  polar;
	Bubble			  bubble;
	View3D			  view3d;
	XrtAngleUnit	  angle_unit;
	Bool			  show_outlines;
	Axis			  axis_list[XRT_NUM_AXES];	/* X, Y, and Y2 Axis */
	Marker			  marker_list[XRT_NUM_MARKERS];
	DataStyle		  old_marker_data_style;

	Axis			 *current_axis;
	Marker			 *current_marker;
	XrtPropInfo       invert_orientation_info;
	XrtPropInfo       angle_unit_info;
	XrtPropInfo       show_outlines_info;
	XrtPropInfo       transpose_data_info;
} ChartArea;

/* Data */
typedef struct tag_Data {
	XrtDataHandle	  data_handle;
	Bool			  create_mode;
	Bool      		  old_data;
	Bool      		  is_sets;
	int				  cur_set;
	char			 *file_name;
	XrtPropInfo       info;
} Data;

/* ChartGroup */
typedef struct tag_ChartGroup {
	int				  number;
	XrtType			  chart_type;
	int				  drawing_order;		/* Either 1 or 2 */
	Data			  data;
	DataStyleList	  data_style_list;
	StringList		  set_label_list;
	StringList		  point_label_list;
	Bool			  is_stacked;

	StringList		 *current_label_list;
	XrtPropInfo       chart_type_info;
	XrtPropInfo       drawing_order_info;
	XrtPropInfo       is_stacked_info;
} ChartGroup;

/* Legend */
typedef struct tag_Legend {
	Border			  border;
	XrtFontStruct	  font;
	Interior		  interior;
	Location		  location;
	Bool      		  is_showing;
    Bool              is_reversed;
	XrtAnchor		  anchor;
	XrtAlign		  orientation;
    char             *title;

	XrtPropInfo       is_showing_info;
    XrtPropInfo       is_reversed_info;
	XrtPropInfo       anchor_info;
	XrtPropInfo       orientation_info;
    XrtPropInfo       title_info;
} Legend;

/* Title */
typedef struct tag_Title {
	Border			  border;
	XrtFontStruct	  font;
	Interior		  interior;
	Location		  location;
	StringList		  string_list;
	XrtAdjust		  adjust;
	Bool      		  is_showing;
	Bool			  image_has_min_size;

	XrtPropInfo       adjust_info;
	XrtPropInfo       is_showing_info;
	XrtPropInfo		  image_has_min_size_info;
} Title;

/* Inventory structure */
typedef struct tag_XrtInventory {
    Display			 *display;
	int				  screen;
	Colormap		  cmap;
	int				  visual_class;
	
	Widget			  graph;				/* Back pointer to graph widget */
	Widget			  tabm_main;			/* Main property page tabm */
	char *			  base_name;
	char *			  title_string;
	Bool      		  dbl_buffer;
	Bool      		  repaint;
	Bool      		  debug;
	Bool			  allow_load_save;
	Border			  border;
	ChartArea		  chart_area;
	ChartGroup		  chart_group_list[XRT_NUM_CHART_GROUPS];
	Interior		  interior;
	Title			  header;
	Title			  footer;
	Legend			  legend;
	TextAreaBag		  text_area_bag;
    Bool	          use_extra_default;
	
	XrtDimension	  win_width, win_height;

	XrtPropInfo       dbl_buffer_info;
	XrtPropInfo       repaint_info;
	XrtPropInfo       debug_info;
	XrtPropInfo       win_width_info;
	XrtPropInfo       win_height_info;
	XrtPropInfo       use_extra_default_info;

	Title			 *current_title;
	ChartGroup		 *current_cg;
} XrtInventory;

/* ChartLabel or Text area structure */
struct tag_XrtTextInventory {
	char			 *name;
	char			 *print_font;
    XrtInventory	 *pInventory;

	Title			  text;
	XrtRotate         rotation;
	XrtAnchor		  anchor;
	Bool      		  is_connected;
    int				  offset;              /*This is not an offset
											*into a structure.  It is
											*a spacing for text
											*/
    XrtAttachType	  attach_type;
	int				  attach_dataset;
	int				  attach_set;
	int               attach_point;
	XrtPosition       attach_pixel_x;
	XrtPosition       attach_pixel_y;
	XrtFloat          attach_value_x;
	XrtFloat          attach_value_y;

	XrtPropInfo       name_info;
	XrtPropInfo       print_font_info;
    XrtPropInfo       rotation_info;

	XrtPropInfo       anchor_info;
	XrtPropInfo       is_connected_info;
    XrtPropInfo       offset_info;
	
	XrtPropInfo       attach_type_info;
	XrtPropInfo       attach_dataset_info;
	XrtPropInfo       attach_set_info;
	XrtPropInfo       attach_point_info;
	XrtPropInfo       attach_pixel_x_info;
	XrtPropInfo       attach_pixel_y_info;
	XrtPropInfo       attach_value_x_info;
	XrtPropInfo       attach_value_y_info;

    } ;						


#ifdef VAX
#if defined(VAXC)
#pragma nomember_alignment /* VAXC Default */
#endif
#endif

/*
 *  This table is defined in invent.c.  It is used throughout the
 *  inventory portion of the property editor to determine how to parse,
 *  save, etc. that particular attribute of XRT/graph.  In particular,
 *  the 'dtype' field is used as an index into a set of functions which
 *  (for instance) parse an XRT description file.
 */
extern XrtInvProp	xrt_inv_res_table[];
extern XrtPropType	xrt_inv_type_table[];
extern int			xrt_inv_num_attrs;

/*
 *  This is a fundamental structure which is used to map between
 *  an enumerated value, and either the name used in the XRT
 *  description file, or the name required to generate Intrinsics code.
 *  The tables 'externed' below are defined in invent.c.
*/

typedef struct {
	int		 key;
	char	*name;
} XrtKeyString;

extern XrtKeyString	xrt_inv_adjust_str[];
extern XrtKeyString	xrt_inv_align_str[];
extern XrtKeyString	xrt_inv_anchor_str[];
extern XrtKeyString	xrt_inv_type_str[];
extern XrtKeyString	xrt_inv_lpat_str[];
extern XrtKeyString	xrt_inv_fpat_str[];
extern XrtKeyString	xrt_inv_point_str[];
extern XrtKeyString	xrt_inv_order_str[];
extern XrtKeyString	xrt_inv_threshold_str[];
extern XrtKeyString	xrt_inv_border_str[];
extern XrtKeyString	xrt_inv_anno_method_str[];
extern XrtKeyString	xrt_inv_anno_placement_str[];
extern XrtKeyString	xrt_inv_org_placement_str[];
extern XrtKeyString	xrt_inv_num_method_str[];
extern XrtKeyString	xrt_inv_timeunit_str[];
extern XrtKeyString	xrt_inv_marker_method_str[];
extern XrtKeyString	xrt_inv_shading_str[];
extern XrtKeyString	xrt_inv_angle_str[];
extern XrtKeyString	xrt_inv_rotate_str[];
extern XrtKeyString	xrt_inv_text_attach_str[];
extern XrtKeyString	xrt_inv_display_str[];
extern XrtKeyString	xrt_inv_bubble_method_str[];
extern XrtKeyString xrt_inv_image_layout_str[];
extern XrtKeyString xrt_inv_attach_dataset_str[];

extern XrtKeyString	xrt_inv_adjust_enums[];
extern XrtKeyString	xrt_inv_align_enums[];
extern XrtKeyString	xrt_inv_anchor_enums[];
extern XrtKeyString	xrt_inv_type_enums[];
extern XrtKeyString	xrt_inv_lpat_enums[];
extern XrtKeyString	xrt_inv_fpat_enums[];
extern XrtKeyString	xrt_inv_point_enums[];
extern XrtKeyString	xrt_inv_order_enums[];
extern XrtKeyString	xrt_inv_threshold_enums[];
extern XrtKeyString	xrt_inv_border_enums[];
extern XrtKeyString	xrt_inv_anno_method_enums[];
extern XrtKeyString	xrt_inv_anno_placement_enums[];
extern XrtKeyString	xrt_inv_origin_placement_enums[];
extern XrtKeyString	xrt_inv_num_method_enums[];
extern XrtKeyString	xrt_inv_tmunit_enums[];
extern XrtKeyString	xrt_inv_marker_method_enums[];
extern XrtKeyString	xrt_inv_shading_enums[];
extern XrtKeyString	xrt_inv_angle_enums[];
extern XrtKeyString	xrt_inv_rotate_enums[];
extern XrtKeyString	xrt_inv_text_attach_enums[];
extern XrtKeyString	xrt_inv_display_enums[];
extern XrtKeyString	xrt_inv_bubble_method_enums[];
extern XrtKeyString xrt_inv_image_layout_enums[];
extern XrtKeyString xrt_inv_attach_dataset_enums[];

extern XrtKeyString	xrt_inv_adjust_str_res[];
extern XrtKeyString	xrt_inv_align_str_res[];
extern XrtKeyString	xrt_inv_anchor_str_res[];
extern XrtKeyString	xrt_inv_type_str_res[];
extern XrtKeyString	xrt_inv_lpat_str_res[];
extern XrtKeyString	xrt_inv_fpat_str_res[];
extern XrtKeyString	xrt_inv_point_str_res[];
extern XrtKeyString	xrt_inv_order_str_res[];
extern XrtKeyString	xrt_inv_threshold_str_res[];
extern XrtKeyString	xrt_inv_border_str_res[];
extern XrtKeyString	xrt_inv_anno_method_str_res[];
extern XrtKeyString	xrt_inv_anno_placement_str_res[];
extern XrtKeyString	xrt_inv_org_placement_str_res[];
extern XrtKeyString	xrt_inv_num_method_str_res[];
extern XrtKeyString	xrt_inv_timeunit_str_res[];
extern XrtKeyString	xrt_inv_marker_method_str_res[];
extern XrtKeyString	xrt_inv_shading_str_res[];
extern XrtKeyString	xrt_inv_angle_str_res[];
extern XrtKeyString	xrt_inv_rotate_str_res[];
extern XrtKeyString	xrt_inv_text_attach_str_res[];
extern XrtKeyString	xrt_inv_display_str_res[];
extern XrtKeyString xrt_inv_set_type_str_res[];
extern XrtKeyString	xrt_inv_bubble_method_str_res[];
extern XrtKeyString xrt_inv_image_layout_str_res[];
extern XrtKeyString xrt_inv_attach_dataset_str_res[];

#ifndef _NO_PROTO
extern char *			xrt_inv_strdup(char *);
extern XrtDataStyle *	xrt_inv_dup_datastyle(XrtDataStyle *);
extern XrtDataStyle **	xrt_inv_dup_dstyles(XrtDataStyle **);
extern char **			xrt_inv_dup_strings(char **);
extern XrtValueLabel **	xrt_inv_dup_vlabels(XrtValueLabel **);
extern void				xrt_inv_free_text(XrtTextInventory *);
extern void				xrt_inv_free_text_list(XrtTextInventory **);
extern void				xrt_inv_free_datastyle(XrtDataStyle *);
extern void				xrt_inv_free_dstyles(XrtDataStyle **);
extern void				xrt_inv_free_strings(char **);
extern void				xrt_inv_free_vlabels(XrtValueLabel **);
extern void				xrt_inv_free(XrtInventory *);
extern int				xrt_inv_find_key(int, XrtKeyString *);
extern int				xrt_inv_find_name(char *, XrtKeyString *);
extern void				xrt_inv_reset_current(XrtInventory *);
extern void				xrt_inv_defaults(XrtInventory *);
extern void             xrt_inv_text_defaults(XrtTextInventory *);
extern int				xrt_inv_read(XrtInventory *, Widget, char *, char *);
extern int				xrt_inv_write(XrtInventory *, char *, char *);
extern void				xrt_inv_sort();
extern XrtInvProp *		xrt_inv_property_entry(XrtProperty);
extern int				xrt_inv_setup_table();
extern Boolean			xrt_inv_already_has_suffix(char *, char *);
extern Boolean			xrt_inv_is_C_ident(char *);
extern void				xrt_inv_append_file_suffix(char *, char *);
extern char *			xrt_inv_get_directory(char *);
extern char *			xrt_inv_get_basename(char *);
extern XmFontList		xrt_inv_string_to_fontlist(Widget, char *);
extern char *			xrt_inv_fontlist_to_string(Widget, XmFontList);
extern XrtImage			xrt_inv_string_to_image(Widget, char *);
extern void				xrt_inv_get_window_info(XrtInventory *, Widget);
extern void				xrt_inv_sync_markers(XrtInventory *pInventory);
extern int      		xrt_inv_get_locale(void);
#else
extern char *			xrt_inv_strdup();
extern XrtDataStyle *	xrt_inv_dup_datastyle();
extern XrtDataStyle **	xrt_inv_dup_dstyles();
extern char **			xrt_inv_dup_strings();
extern XrtValueLabel **	xrt_inv_dup_vlabels();
extern void				xrt_inv_free_text();
extern void				xrt_inv_free_text_list();
extern void				xrt_inv_free_datastyle();
extern void				xrt_inv_free_dstyles();
extern void				xrt_inv_free_strings();
extern void				xrt_inv_free_vlabels();
extern void				xrt_inv_free();
extern int				xrt_inv_find_key();
extern int				xrt_inv_find_name();
extern void				xrt_inv_reset_current();
extern void				xrt_inv_defaults();
extern void             xrt_inv_text_defaults();
extern int				xrt_inv_read();
extern int				xrt_inv_write();
extern void				xrt_inv_sort();
extern XrtInvProp *		xrt_inv_property_entry();
extern int				xrt_inv_setup_table();
extern Boolean			xrt_inv_already_has_suffix();
extern Boolean			xrt_inv_is_C_ident();
extern void				xrt_inv_append_file_suffix();
extern char *			xrt_inv_get_directory();
extern char *			xrt_inv_get_basename();
extern XmFontList		xrt_inv_string_to_fontlist();
extern char *			xrt_inv_fontlist_to_string();
extern XrtImage			xrt_inv_string_to_image();
extern void				xrt_inv_get_window_info();
extern void				xrt_inv_sync_markers();
extern int      		xrt_inv_get_locale();
#endif

/*
 * A little magic to make SunOS compile free of warnings with gcc -Wall
 */

#if defined(sun) && !defined(SOLARIS) && defined(__GNUC__)
int		fputs(char *, FILE *fp);
size_t	fwrite(const void *, size_t, size_t, FILE *);
time_t	time(time_t *tloc);
time_t	mktime(struct tm *);
int		printf(char *format, ...);
int		fprintf(FILE *stream, char *format, ...);
int     fscanf(FILE *, const char *, ...);
int     sscanf(const char *, const char *, ...);
int		vfprintf(FILE *, const char *, void *);
char *	vsprintf(char *, const char *, void *);
void	bcopy(char *b1, char *b2, int length);
int		tolower(int);
int		toupper(int);
long	strtol(const char *str, char **ptr, int base);
double	strtod(const char *str, char **ptr);
char *	ecvt(double, int, int *, int *);
int		fflush(FILE *stream);
int		ungetc(int, FILE *);
int		_flsbuf(unsigned char c, FILE *stream);
int		_filbuf(FILE *);
void	perror(char *s);
void	fclose(FILE *stream);
int		strftime(char *buf, int bufsize, char *fmt, struct tm *tm);
int     system(const char *);
#endif

#define IS_MONO(inv)		((inv)->visual_class == StaticGray)
#define NO_PIXEL_VALUE      (~0)
#ifndef MIN
#define MIN(a, b)   		((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b)   		((a) > (b) ? (a) : (b))
#endif

#define XTMALLOC(size)			XtMalloc(((size) > 0 ? (size) : 1))
#define XTCALLOC(nelem, elsize)	XtCalloc(((nelem) > 0 ? (nelem) : 1), (elsize))
#define XTREALLOC(ptr, size)	XtRealloc((ptr), ((size) > 0 ? (size) : 1))
#define XTFREE(ptr) 			XtFree((char *)(ptr))

#ifdef __VMS
#define DIR_SEPARATOR ']'
#else /* UNIX */
#define DIR_SEPARATOR '/'
#endif

#define	XRT_FILE_SUFFIX			".XRT"
#define XRT_DEFAULT_BASE_NAME	"XrtBaseName"
#define XRT_DEFAULT_DATA_NAME	"xrt_data"
#define XRT_GXT	  				"xrt_gmf"
#define APP_DEF_SUFFIX			"_appd"
#define XRT_HUGE_NAME			"Huge"

#ifndef _NO_PROTO
#define COMPARE_PROC        int (*)(const void *, const void *)
#else
#define COMPARE_PROC        int (*)()
#endif

#if defined(INVENT) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)invent.h	4.10	00/05/02		KL Group Inc.";
#endif

#endif /* __XRT_INVENT_H */
