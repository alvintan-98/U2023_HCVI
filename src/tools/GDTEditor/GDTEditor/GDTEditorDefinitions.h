#pragma once

#include "wx/msgdlg.h"

#include <vector>

namespace GDTEditor
{

typedef std::vector<std::string> SubStringsCont_t;
typedef SubStringsCont_t::iterator SubStringsContIter_t;
typedef SubStringsCont_t::const_iterator SubStringsContConstIter_t;

typedef std::vector<wxString> SimulationEnumsCont_t;
typedef SimulationEnumsCont_t::iterator SimulationEnumsContIter_t;
typedef SimulationEnumsCont_t::const_iterator SimulationEnumsContConstIter_t;

class GDTEditableObject;

typedef short	GDT_EDIT_SHORT;
typedef int		GDT_EDIT_INT;
typedef signed int	GDT_EDIT_LONG;
typedef double	GDT_EDIT_DOUBLE;

// #define ALLOW_TO_RESIZE_CUSTOM_CONTROLS
// #define SET_EDIT_MODE

#define DOUBLE_COMPARE_APPROXIMATION		0.00001

#define GDT_NULL							NULL

#define GDT_EMPTY_WX_STRING					_("")

#define UPDATE_OFFSET						10.0

#define MOUSE_UNUSABLE_DISTANCE				5.0

#define CLICKING_DISTANCE					5

#define SELECTED_VERTEX_MARGIN				2.0
#define SELECTED_VERTEX_SIZE				SELECTED_VERTEX_MARGIN * 2 + 1
#define SELECTION_MARGIN					2.0

#define VERTEX_SEARCHING_REGION				4.0
#define EDGE_SEARCHING_REGION				2.0

#define TEXT_FONT_POINTS_DEFAULT_VALUE		12

#define MAXIMAL_DOUBLE_VALUE				1000000.0
#define MAXIMAL_INT_VALUE					1000000

#define ELEM_TEXT_DRAWING_APPROXIMATION		3

#define INCORRECT_POINT_COORD				-10.0

#define Spacing_In_Data_File				"\t"
#define Spacing_Between_Coords_In_Data_File	" "

#define Application_Default_Title										_("GDT Editor 12.08.23")
#define Application_New_Title											_("New working area.")
#define Application_Title_Separator										_(" - ")
#define Application_Create_Custom_Controls_And_Components_Mode_Title	_("Edit mode")

#define wxEVT_UNSET_CONTROL_EDIT			wxEVT_USER_FIRST + 500

#define UNSET_CONTROL_EDITING_FROM_MOUSE	0
#define UNSET_CONTROL_EDITING_FROM_KEYBOARD	1
#define UNSET_CONTROL_EDITING				2

#define GLOBAL_LIB_PREFIX						"GDTEdit_Global_"
#define LOCAL_LIB_PREFIX						"GDTEdit_Local_"

// Command names.
#define Add_Control_Command						"AddControlCommand"
#define Delete_Control_Command					"DeleteControlCommand"
#define Move_Control_Command					"MoveControlCommand"
#define Rename_Control_Command					"RenameControlCommand"
#define ChangeX1_Control_Command				"ChangeX1ControlCommand"
#define ChangeY1_Control_Command				"ChangeY1ControlCommand"
#define ChangeX2_Control_Command				"ChangeX2ControlCommand"
#define ChangeY2_Control_Command				"ChangeY2ControlCommand"
#define ChangeCoords_Control_Command			"ChangeCoordsControlCommand"
#define ChangeWidth_Control_Command				"ChengeWidthControlCommand"
#define ChangeHeight_Control_Command			"ChangeHeightControlCommand"
#define ChangeToolTip_Control_Command			"ChangeToolTipControlCommand"
#define ChangeCharsCount_Control_Command		"ChangeCharCountsControlCommand"
#define ChangeSimulateEnums_Control_Command		"ChangeSimulateEnumsControlCommand"
#define ChangeCustomState_Control_Command		"ChangeCustomStateControlCommand"
#define ChangeVisibility_Control_Command		"ChangeVisibilityControlCommand"
#define ChangeColor_Control_Command				"ChangeColorCommand"
#define ChangeLineStyle_Control_Command			"ChangeLineStyleControlCommand"
#define ChangeLineWidth_Control_Command			"ChangeLineWidthControlCommand"
#define ChangeFillingChecker_Control_Command	"ChangeFillingCheckerControlCommand"
#define ChangeTextString_Control_Command		"ChangeTextStringControlCommand"
#define ChangeTextFont_Control_Command			"ChangeTextFontControlCommand"
#define ChangeTextPoints_Control_Command		"ChangeTextPointsControlCommand"
#define ChangeTag_Control_Command				"ChangeTag_ControlControlCommand"
#define Copy_Control_Command					"CopyControlCommand"
#define Cut_Control_Command						"CutControlCommand"
#define Paste_Control_Command					"PasteControlCommand"
#define Load_Control_Command					"LoadControlCommand"
#define Save_Control_Command					"SaveControlCommand"
#define Select_Control_Command					"SelectControlCommand"
#define Deselect_Control_Command				"DeselectControlCommand"

// Start key word definitions.

#define Open_Data_File_Header				"<blockdiagram>"
#define Close_Data_File_Header				"</blockdiagram>"

// Groups definitions.
#define Open_Controls_Group					"<controls>"
#define Close_Controls_Group				"</controls>"
#define Open_Pictures_Group					"<pictures>"
#define Close_Pictures_Group				"</pictures>"
#define Open_Elements_Group					"<elements>"
#define Close_Elements_Group				"</elements>"
#define Open_Control_Group					"<control>"
#define Close_Control_Group					"</control>"
#define Open_Picture_Group					"<dc_picture>"
#define Close_Picture_Group					"</dc_picture>"
#define Open_Element_Group					"<dc_elem>"
#define Close_Element_Group					"</dc_elem>"

// Snapping points tags.
#define Open_Snap_Shift_Size				"<snap_shift_size>"
#define Close_Snap_Shift_Size				"</snap_shift_size>"
#define Open_Snap_Shift_Size_W				"<w>"
#define Close_Snap_Shift_Size_W				"</w>"
#define Open_Snap_Shift_Size_H				"<h>"
#define Close_Snap_Shift_Size_H				"</h>"

// Control types.
#define Cntrl_Type_PushButton				"PushButton"
#define Cntrl_Type_CheckButton				"CheckButton"
#define Cntrl_Type_Choice					"Choice"
#define Cntrl_Type_ComboBox					"ComboBox"
#define Cntrl_Type_List						"List"
#define Cntrl_Type_SpinText					"SpinText"
#define Cntrl_Type_Text						"Cntrl_Text"
#define Cntrl_Type_Text_From_File_Data		"Text"
#define Cntrl_Type_Label					"Label"
#define Cntrl_Type_Led						"Led"
#define Cntrl_Type_Plot						"Plot"
#define Cntrl_Type_Table					"Table"
#define Cntrl_Type_Custom					"Custom"

// Controls data tags definitions.
#define Open_Cntrl_Type						"<type>"
#define Close_Cntrl_Type					"</type>"
#define Open_Cntrl_Name						"<name>"
#define Close_Cntrl_Name					"</name>"
#define Open_Cntrl_X1						"<x1>"
#define Close_Cntrl_X1						"</x1>"
#define Open_Cntrl_Y1						"<y1>"
#define Close_Cntrl_Y1						"</y1>"
#define Open_Cntrl_X2						"<x2>"
#define Close_Cntrl_X2						"</x2>"
#define Open_Cntrl_Y2						"<y2>"
#define Close_Cntrl_Y2						"</y2>"
#define Open_Cntrl_ToolTip					"<tootip>"
#define Close_Cntrl_ToolTip					"</tootip>"
#define Open_Cntrl_Chars					"<chars>"
#define Close_Cntrl_Chars					"</chars>"
#define Open_Cntrl_Simulate_Enums			"<strings>"
#define Close_Cntrl_Simulate_Enums			"</strings>"
#define Open_Cntrl_State					"<state>"
#define Close_Cntrl_State					"</state>"

// Pictures names
#define Pic_Name_Diagram					"diagram"
#define Pic_Name_As_Type					"Picture"

// Pictures data tags definitions.
#define Open_Pic_Name						"<name>"
#define Close_Pic_Name						"</name>"
#define Open_Pic_OffX						"<offx>"
#define Close_Pic_OffX						"</offx>"
#define Open_Pic_OffY						"<offy>"
#define Close_Pic_OffY						"</offy>"

// Elements types.
#define Elem_Type_Box						"Box"
#define Elem_Type_Circle					"Circle"
#define Elem_Type_Text						"Elem_Text"
#define Elem_Type_Text_From_File_Data		"Text"
#define Elem_Type_Dot						"Dot"
#define Elem_Type_Line						"Line"

// Elements data tags definitions.
#define Open_Elem_Type						"<type>"
#define Close_Elem_Type						"</type>"
/*
#define Open_Elem_Name						"<name>"
#define Close_Elem_Name						"</name>"
*/
#define Open_Elem_X1						"<x1>"
#define Close_Elem_X1						"</x1>"
#define Open_Elem_Y1						"<y1>"
#define Close_Elem_Y1						"</y1>"
#define Open_Elem_X2						"<x2>"
#define Close_Elem_X2						"</x2>"
#define Open_Elem_Y2						"<y2>"
#define Close_Elem_Y2						"</y2>"
#define Open_Elem_Visible					"<visible>"
#define Close_Elem_Visible					"</visible>"
#define Open_Elem_Color						"<color>"
#define Close_Elem_Color					"</color>"
#define Open_Elem_Line_Style				"<style>"
#define Close_Elem_Line_Style				"</style>"
#define Open_Elem_Line_Width				"<width>"
#define Close_Elem_Line_Width				"</width>"
#define Open_Elem_Fill						"<fill>"
#define Close_Elem_Fill						"</fill>"
#define Open_Elem_Tag						"<tag>"
#define Close_Elem_Tag						"</tag>"
#define Open_Elem_Font_Family				"<family>"
#define Close_Elem_Font_Family				"</family>"
#define Open_Elem_Points					"<points>"
#define Close_Elem_Points					"</points>"
#define Open_Elem_Text_String				"<string>"
#define Close_Elem_Text_String				"</string>"

// Error codes.
#define Err_Data_For_Loading_Is_Empty					"There is no data for object loading."
#define Err_Data_For_Loading_Is_Incorrect				"There is incorrect data for object loading."
#define Err_No_Editable_Objects_For_Processing			"There is no any editable object available for processing."
#define Err_Incorrect_Editable_Object					"Incorrect editable object: the object is null."
#define Err_Incorrect_Editable_Obejct_Family_Type		"The given family type of editable object is incorrect."
#define Err_Incorrect_Command_Name						"There is no any registered command with given name."
#define Err_Incorrect_Command							"Incorrect command: the command is null."
#define Err_File_Doesnt_Open_For_Write					"File with given name %s cannot be opened for write."
#define Err_File_Doesnt_Open_For_Read					"File with given name %s cannot be opened for read."
#define Err_Control_Of_Editable_Object_Doesnt_Create	"Unable to create control of editable object."
#define Err_SubControl_Of_Editable_Object_Doesnt_Create	"Unable to create sub control of editable object."
#define Err_Incorrect_Clipboard							"Clipboard is not created to copy, cut or paste processing."
#define Err_Permission_For_Global_Library				"Application has no permission to change global library."
#define Err_Permission_For_Save_File					"Application has no permission to save file."

// Configurations data tags definitions.
#define open_main_frame									"<main_frame>"
#define close_main_frame								"</main_frame>"
#define open_aui_perspectives							"<aui_perspectives>"
#define close_aui_perspectives							"</aui_perspectives>"
#define open_current_directory							"<current_directory>"
#define close_current_directory							"</current_directory>"
#define open_grid_size									"<grid_size>"
#define close_grid_size									"</grid_size>"
#define open_snap_to_grid								"<snap_to_grid>"
#define close_snap_to_grid								"</snap_to_grid>"
#define open_show_grid									"<show_grid>"
#define close_show_grid									"</show_grid>"
#define open_including_selection						"<including_selection>"
#define close_including_selection						"</including_selection>"
#define open_graphics_color								"<graphics_color>"
#define close_graphics_color							"</graphics_color>"
#define open_graphics_line_style						"<graphics_line_style>"
#define close_graphics_line_style						"</graphics_line_style>"
#define open_graphics_line_width						"<graphics_line_width>"
#define close_graphics_line_width						"</graphics_line_width>"
#define open_graphics_filling_checker					"<graphics_filling_checker>"
#define close_graphics_filling_checker					"</graphics_filling_checker>"
#define open_text_font_family							"<text_font_family>"
#define close_text_font_family							"</text_font_family>"
#define open_text_font_points							"<text_font_points>"
#define close_text_font_points							"</text_font_points>"
#define open_show_states_choosing_control				"<show_states_choosing_control>"
#define close_show_states_choosing_control				"</show_states_choosing_control>"

// End key word definitions.

#ifndef gdt_edit_max
	#define gdt_edit_max( a_first, a_second )		(((a_first) > (a_second)) ? (a_first) : (a_second))
#endif

#ifndef gdt_edit_min
	#define gdt_edit_min( a_first, a_second )		(((a_first) < (a_second)) ? (a_first) : (a_second))
#endif

// For locations checking.
enum Library_Location_Checker{ global_library, local_library, no_library };

// Grid drawing modes.
enum Grid_Drawing_Modes{ no_grid_mode, dot_grid_mode, line_grid_mode };

// Selected objects color.
enum Selection_Color{ selected_red = 255, selected_green = 128, selected_blue = 0 };

// Invisible objects color.
enum Invisible_Color{ invisible_red = 220, invisible_green = 220, invisible_blue = 220 };

// Control editing states.
enum Control_Editing_State{ no_editing_state, edit_add_object_state, edit_move_state,
							edit_select_state, edit_vertex_state, edit_edge_state };

// controls family types.
enum Control_Family_Type{ no_fam_type, control_fam_type, cust_control_fam_type, dc_picture_fam_type, dc_elem_fam_type };

// Editable data for controls.
enum Editable_Data_Of_Controls{ cntrl_edit_name, cntrl_edit_coords, cntrl_edit_coords_start, cntrl_edit_tooltip,
								cntrl_edit_size, cntrl_edit_chars, cntrl_edit_strings, cntrl_edit_custom_state,
								cntrl_edit_size_height, cntrl_edit_size_width,
								pic_edit_nothing,/* pic_edit_name,*/ pic_edit_offx, pic_edit_offy,
								elem_edit_visible, elem_edit_color, elem_edit_style, elem_edit_width,
								elem_edit_fill, elem_edit_coords, elem_edit_coords_no_size, elem_edit_string,
								elem_edit_coords_start, elem_edit_family, elem_edit_points, elem_edit_tag };

// Editable property.
enum Editable_Property{ no_prop, type_prop, name_prop, x1_prop, y1_prop, x2_prop, y2_prop, tool_tip_prop,
						width_prop, height_prop, chars_count_prop, simulate_enums_prop, custom_state_prop,
						offset_x_prop, offset_y_prop, visible_prop, color_prop, line_style_prop, line_width_prop,
						fill_prop, text_string_prop, text_font_prop, text_points_prop, tag_prop, prop_type_count };

// Element's color indexes.
enum Color_Index{ default_color_index, brown_color_index, yellow_color_index,
				  red_color_index, green_color_index, blue_color_index, colors_count };

// Element's line styles.
#define Line_Style_Solide					"Solid"
#define Line_Style_Dotted					"Dotted"
#define Line_Style_Transparent				"Transparent"
#ifdef __WINDOWS__
enum Line_Style{ no_style = 0, solid_style = wxSOLID, dotted_style = wxDOT, transparent_style = wxTRANSPARENT };
#else
enum Line_Style{ no_style = 0, solid_style = wxSOLID, dotted_style = wxSHORT_DASH, transparent_style = wxTRANSPARENT };
#endif

// Text's fonts.
enum Font_Family{ default_font, decorative_font, roman_font,
				  script_font, swiss_font, modern_font, teletype_font,
				  fonts_count };

// Type of vertex.
enum VertexType{ no_vertex, top_left_vertex, bottom_left_vertex,
				 top_right_vertex, bottom_right_vertex,
				 line_start_vertex, line_end_vertex };

// Type of edge.
enum EdgeType{ no_edge, top_edge, bottom_edge, left_edge, right_edge, line_edge };

// Switch custom control orientation checker.
enum SwitchCustCntrlOrientationChecker{ switch_no_orientation, switch_right_orientation, switch_left_orientation };

// Accelerators: used with mouse actions.
#define No_Accel							0
#define Accel_Control						1
#define Accel_Shift							2
#define Accel_Alt							4

#ifdef __WINDOWS__
#define FILE_PATH_SEPARATOR			'\\'
#else
#define FILE_PATH_SEPARATOR			'/'
#endif

class ErrorProcessor
{
public:
	// Constructor.
	ErrorProcessor( const std::string &a_strErrorCode );

	// Function to returns error code.
	const std::string& getErrorCode() const;

private:
	std::string m_strErrorCode;
};

// Rounding function.
GDT_EDIT_INT g_roundToInt( GDT_EDIT_DOUBLE a_dData );

// Doubles compare function.
bool g_isDoublesEquale( GDT_EDIT_DOUBLE a_dNum1, GDT_EDIT_DOUBLE a_dNum2 );

// Calculates and returns rectangle based on received points and offset.
wxRect g_getRectangleByPoints( const wxPoint &a_StartPoint,
							   const wxPoint &a_EndPoint,
							   GDT_EDIT_DOUBLE a_Offset,
							   bool a_bInflate = true );

// Calculate and return update rectangle.
wxRect g_getUpdateRect( GDTEditableObject *a_pObject,
					    GDT_EDIT_DOUBLE a_Offset = UPDATE_OFFSET,
						bool a_bInflate = true );

// Convert std::string to wxString.
wxString g_stdStr2wxStr( const std::string &a_strStdStr );

// Convert wxString to std::string.
std::string g_wxStr2stdStr( const wxString &a_strWxStr );

/*
	Function to get sub string of string based on open and close tags
	and current index. Function will return new index.
*/
std::string::size_type g_getSubString( const std::string &a_strString,
									   const std::string &a_strOpenTag,
									   const std::string &a_strCloseTag,
									   std::string::size_type a_CurrentPos,
									   std::string &a_strSubString );

// Function to separate string to sub strings based on received separator.
void g_separateStringToSubStrings( const std::string &a_strData,
								   SubStringsCont_t &a_SubStringsCont,
								   char a_cSeparator = ' ' );

// Remove substring from string.
void g_removeSubStringFromString( std::string &a_strModifiedString,
								  char a_cFirstSymb, char a_cSecondSymb );

// Make string case sensitive.
void g_makeStringCaseSensitive( const std::string &a_strOriginal,
							    std::string &a_strConverted );

// Check if file is writable.
bool g_isFileWritable( const std::string &a_strFilePath );

// Removes prefix from string.
void g_removePrefixFromString( std::string &a_strData, Library_Location_Checker &a_LocationChecker );

extern GDT_EDIT_INT g_iControlsCurrID;
extern GDT_EDIT_INT g_iElementsCurrID;
extern GDT_EDIT_INT g_iPicturesCurrID;

} // namespace GDTEditor
