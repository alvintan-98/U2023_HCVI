#ifndef _VALUE_INPUT_HXX_
#define _VALUE_INPUT_HXX_

#include "include/ltx_std.h"
#include "include/ltx_std.hxx"
#include "X11/Intrinsic.h"
#include "Xm/Xm.h"

// The types of data that the class knows how to gather.
typedef enum
	{
	eBooleanValue,
	eIntegerValue,
	eListValue,
	eLwordValue,
	eRealValue,
	eSetValue,
	eShortValue,
	eStringValue,
	eUnsignedValue,
	eUserDefinedValue,
	eWordValue
	} eValueType;

// The types of display that the class can perform.
typedef enum
	{
	eListVisual,
	eStringVisual,
	eUserDefinedVisual
	} eVisualType;

// Function type that is used to validate string data.
typedef BOOL (* dataValidationFunction) (TEXT *szData, INT nLen);

//
// CLASSDOC
// ~~~~~~~~
//
// NAME        ValueInputWidget
//
// SYNOPSIS    Used to get a value from the user through a Motif interface
//             object. The interaction is currently modal.
//
// DESCRIPTION ValueInputWidget is a class that allows the programmer to prompt
//             the user for specific types of information. Specifically, the
//             programmer can request many diferent value types through two
//             types of visuals. The first is a "masked" edit and the second
//             is a list of choices. The types of variables that can be gathered
//             are integer types, strings, sets, lists, floats, etc.
//
//             The "masked" edit value types use a dialog box that allows the
//             user to enter a string. This string is checked programmatically
//             for the type that is allowed. For example, if the programmer
//             wanted the user to enter an integer, and the user attempted to
//             to enter an alphabetic character, the class would not allow the
//             modification. A Motif PromptDialog is used.
//
//             The other visual is used for enumerated entries. For example, to
//             get the user to enter a boolean value, the programmer could
//             present the user with a list of the two choices, true or false.
//             At that point, the user would have to enter one of the specific
//             values. The use of this type of prompt requires the use of an
//             XmStringTable, which can be constructed via the PageManagerWidget
//             class (see example below). A Motif SelectionDialog is used.
//
//             The programmer can also specify a "data validation" function.
//             This function is called whenever a modification is made to the
//             string that the user is entering. The entire string is passed to
//             the validation function and the function returns a boolean which
//             indicates whether or not to allow the modifaction to go through.
//
//             The current value can be passed for a default setting. The new
//             value will be returned in a buffer provided by the programmer.
//
//             When the object is created, the application is suspended until
//             the user either hits OK or CANCEL. The dialog are fully modal
//             at the application level. When the class constructor returns,
//             the value entered by the user will have been retrieved, relieving
//             the programmer of issues related to data availability.
//
//             To determine whether the user entered a value or canceled the
//             dialog box, check the bCanceled boolean in the class. If it is
//             true, then the data is returned in the buffer is not to be
//             considered valid.
//        
//             Please notice that many of the class parameters are defaulted.
//             This is because the class handles many situation automatically.
//             This is the case of all of the values specified in enumerated
//             type eValueType with the exception of eUserDefinedType. If you
//             need to pass a parameter that requires specifying several
//             defaulted parameters to be specified, remember that you can
//             also pass the default values and get the same results.
//
//             The labels that appear on the interface can also be specified
//             if it is deemed that the defaults are not adequate. This class
//             could be adapted to enter almost any type of value.
//

class ValueInputWidget
{
public:
	
	// Class functions.
	ValueInputWidget (Widget wParent, 
								  const char *szCurrentValue,
								  TEXT *szNewValue,
								  eValueType valType         = eStringValue,
								  const char *szTitle        = NULL,
								  const char *szLabel        = NULL,
								  eVisualType visualType     = eStringVisual,
								  XmStringTable xmsListItems = NULL,
								  INT nListItemCount         = 0,
								  dataValidationFunction dvf = NULL);
	//
	// Parameters
	// ~~~~~~~~~~
	// wParent         the widget to parent the dialog box off of
	// szCurrentValue  the value to display initialy
	// szNewValue      the buffer to return that value that the user enters
	// valType         the type of value to get from the user
	// szTitle         the dialog box title
	// szLabel         the label for the text box used to gather data from the
	//                 user
	// visualType      the visual method used to gather the data NOTE: if the
	//                 visual type is eListVisual, the xmsListItems and the
	//                 nListItemCount parameters must be supplied
	// xmsListItems    the list of items that the user can choose from (this
	//                 is only valid if visualType is eListVisual) NOTE: the
	//                 PageManagerWidgetType has the ability to build an
	//                 XmStringTable
	// nListItemCount  the number of items specified in the list (this is
	//                 only valid if visualType is eListVisual)
	// dvf             the function used to validate data entered by the user
	
	~ValueInputWidget ();
	
	// Data
	BOOL bCanceled;
	// bCanceled indicates whether the dialog box was canceled.
	
private:
	
	// Data gathering functions.
	BOOL getStringValue (Widget wParent, const char *szCurrentValue, TEXT *szNewValue,
				   const char *szTitle, const char *szLabel, dataValidationFunction dvf);
	BOOL getListValue (Widget wParent, const char *szCurrentValue, TEXT *szNewValue,
				       const char *szTitle, const char *szLabel, XmStringTable xmsListItems,
					   INT nListItemCount, dataValidationFunction dvf);

	STATIC_MEMBER VOID buttonCB (Widget w, XtPointer cd,
								 XmSelectionBoxCallbackStruct *cbs);

};
//
// EXAMPLES
//           // EXAMPLE A: simple
//           Widget     wTopLevel;
//
//           INT get_integer (BOOL &bGotOne)
//           {
//               TEXT	          szIntBuffer [1024];
//               ValueInputWidget vi (wTopLevel, "0", szIntBuffer,
//                                    eIntegerValue);
//
//               // Set the boolean
//               *bGotOne = !vi.bCanceled;
//
//               return (atoi (szIntBuffer));
//           }
//
//           // EXAMPLE B: advanced
//           Widget     wTopLevel;
//           typedef enum {eHigh, eMiddle, eLow} eState;
//
//           eState get_state (BOOL &bGotOne)
//           {
//               TEXT	               szStateBuffer [1024];
//               ValueInputWidget      *vi;
//               PageManagerWidgetType pmw;
//               XmStringTable         xmsItems;
//               eState                returnState;
//
//               // Make the list.
//               pmw.addPage ("High");
//               pmw.addPage ("Medium");
//               pmw.addPage ("Low");
//               xmsItems = pmw.buildXmStringTable ();
//
//               // Get the selection.
//               vi = new ValueInputWidget (wTopLevel, "High", szStateBuffer,
//                                          eUserDefinedValue, "State Chooser",
//                                          "Selected state:", eListVisual,
//                                          xmsItems, pmw.getNumberOfPages ());
//                                          
//               // Set the boolean
//               *bGotOne = !vi.bCanceled;
//
//               // Delete the object and table.
//               delete vi;
//               pmw.freeXmStringTable (xmsItems);
//
//               // Get the return value.
//               if (strcmp (szStateBuffer, "High") == 0)
//                   returnState = eHigh;
//               else if (strcmp (szStateBuffer, "Medium") == 0)
//                   returnState = eMedium;
//               else if (strcmp (szStateBuffer, "Low") == 0)
//                   returnState = eLow;
//
//               return (returnState);
//           }
//
// SEE ALSO XmStringTable, XmCreateSelectionDialog, XmCreatePromptDialog,
//          PageManagerWidgetType.
//
// HISTORY
//           03-05-94    alski    Created.


#endif // _VALUE_INPUT_HXX_
