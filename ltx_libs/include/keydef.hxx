#ifndef _KEYDEF_HXX_
#define _KEYDEF_HXX_

#ifdef CLASSDOC

NAME
	KeyDefManager (keydef.hxx)
	
BASE CLASSES
	None
	
SYNOPSIS
	See the class definition.
		
DATA TYPES
	KeyDefManager, XtActionProc
    KeyDefinition: support class which stores the definition for one key 
    KeyDefinitionList: a dynamically allocated array of addresses of copies of
                       KeyDefinition objects representing currently defined
                       keys.  The final element of the array contains NULL.
		
DESCRIPTION
		This class allows a programmer to modify a widget-s translation table.
	This allows the programmer to design into his application the ability to
	dynamically change the translations of key strokes, events, button clicks,
	et. al. The syntax for a "key def" is as follows:
		| KeyName      | DefinitionString
		| XTranslation |
		where KeyName is a selection from a standard set of definitions (i.e.
	F1, F1S, ^F1, ^F1S), XTranslation is a standard X translation event string
	(i.e. Shift<Key>F5), and the definition is a string to be passed back. If
	the arguments have white space, they must be quoted. A quoted string that
	needs to have a quote character in it can achieve this by supplying a
	double quote ("") (i.e. F2 "print ""hello""" defines F2 to be print 
	"hello"). The X style keys support all of the standard X event strings
	(i.e. <Btn1Down>,<Btn1Up>).
		It is expected that these key defs would be processed by some parser
	for the applications command line or transcript pad. For example, the
	debugger might recieve a command as follows from the input pad in a
	transcript pad:
		kd "Shift Ctrl<Key>G" "goto ""on_load"""
		The debugger-s parser would pass everything after the "kd" to either
	overrideKeyDef or augmentKeyDef. The key def manager then converts that
	to a standard X key translation.
		The key def manager will take a key name and a definition and
	translate it into a standard X translation. It will then either augment
	or override	the translations for a set of widgets.
		The owner must supply an XtActionProc and a name for the action so that
	the definition string can be handled by the owner. For example, the owner
	creates a key def manager object with an action called "cmd" and an action
	procedure. The owner then passes the key def "F2S save" to the manager. It
	translate this to the X key def of "Shift<Key>F2: cmd(save)". The action
	procedure will be handed the string, at which point it can parse it as a
	command or do what ever it wants.
		There are many limitations of these types of key definitions. The
	first is that X does not allow the programer to retrieve the translation
	of a key from a translation table. This means that the old syntax of
	"kd f5" in the debugger, which would normally tell you what F5 was bound
	to, no longer works. This could be augmented by changing the table that
	is used to store the Apollo to X translations. The table supports a wider
	range of keys than the Apollo-based debugger did.
		There is also the limitation that at the time of coding, we could not
	the "tkn" tokenizer to parse the key defs because if we used it in our
	class, it could not be used in the owners app because tkn relies on the
	integrity of many global variables. This is why a parser class object
	should be created.
		There is already enough code in the class to support X action
	definitions. What needs to be decided to make this work is a way of 
	determining whether a keys definition is straight syntax or is it an X
	action list. If the user wished to define an X action, we could use
	the action deined in the constructor to pass commands back to the app.
	For example, a key def could be set as follows:
			F5 "check-line() cmd(save)"
		This would call the check-line() action and then the cmd action which
	might have been defined by the app. It passes "save" in the arguments.
		If there is ever a decision to move away from dynamic key defining,
	then this class becomes useless.
		
METHODS

	KeyDefManager (VOID)
			The constructor creates the object. The user is required to setup
		the action before being allowed to modify the key defs of a widget.
		This can be done throught the setupAction member function.
		
	KeyDefManager (XtAppContext appContext,
							   String szActionName,
							   XtActionProc actionCallback)
			The constructor adds an app action by the given name and the given
		action procedure. This action will be used translate syntax to the
		owner.
		
	~KeyDefManager ()
			Destroys all of the allocated items for the class.
	
	Boolean overrideKeyDef (String szKey, String szDef, Widget, ..., NULL)
			Translates the szKey and szDef strings and converts it to an X key
		def. It	then calls XtOverrideTranslations for the list of widgets
		specified.
				
	Boolean augmentKeyDef (String szKey, String szDef, Widget, ..., NULL)
			Translates the szKey and szDef strings and converts it to an X key
		def. It	then calls XtAugmentTranslations for the list of widgets
		specified.
			
	Boolean setupAction (XtAppContext appContext,
						 String szActionName,
						 XtActionProc actionCallback)
			Create an application action of the specified name and callback.
		This action will be used in the translation of key defs to application
		specific commands.
			
	Boolean isKeyValid (String szKey)
			Returns a boolean indicating whether the key def manager knows how
		to convert the given key to an X key.

    VOID storeDefinition (TEXT *kname, TEXT *defn, TEXT *cmnt = NULL);
            Stores the definition 'defn' for the key named kname

    KeyDefinition *lookup (TEXT *kname, int state = 0)
            Looks up the definition for the key name kname.  When used
            in an event handler, the state of the KeyPress event indicating
            modifiers can be passed.

    TEXT *lookupDefinition (TEXT *kname, int state = 0);
            Returns a string which is the definition of the key named kname
            suitable for execution by a command processor.  See lookup for
            an explanation of state.

    TEXT *lookupDefinition (KeySym keysym, int state = 0) 
            Returns a string which is the definition of the key corresponding
            to the KeySym keysym.  See lookup for an explanation of state. 

    TEXT *lookupCommentedDefinition (TEXT *kname, int state = 0) 
            Returns a string which is the definition and the comment (if any)
            associated with the key named kname.  The string is in the
            form definition-surrounded-by-quotes -c comment-surrounded-by-quotes
            See lookup for an explanation of state.  

    KeyDefinitionList listKeyDefs (KD_TYPE type) 
            Creates a dynamically allocated array (a KeyDefinitionList) containing
            address of copies of KeyDefinition objects representing currently
            defined keys.  The final element of the array contains NULL.  The
            type argument can be KD_FUNCT (create list of function keys) or
            KD_ALPHA (create list of non-function keys).

    Boolean printFunctionKeys (STRM &strm = strm_stdout) 
            Prints a sorted list of function key definitions to the 
            indicated stream.  Returns True if there were key definitions to
            print and False if not.  In either case, something is always
            printed to the stream (an error message in the second case).

    Boolean printAlphaKeys (STRM &strm = strm_stdout) 
            Prints a sorted list of non-function key definitions to the
            indicated stream.  Returns True if there were key definitions to
            print and False if not.  In either case, something is always
            printed to the stream (an error message in the second case).

    Boolean printAllKeys (STRM &strm = strm_stdout)
            Prints a sorted list of all key definitions to the indicated
            stream. Returns True if there were key definitions to
            print and False if not.  In either case, something is always
            printed to the stream (an error message in the second case). 
            Function keys are printed first followed by non-function keys.

    Non-member functions:

    VOID    freeKeyDefList (KeyDefinitionList klist)
            Frees a dynamically allocated KeyDefinitionList

    LCOUNT  sizeKeyDefList (KeyDefinitionList klist)
            Returns the number of non-NULL elements in a KeyDefinitionList.

    VOID    sortKeyDefList (KeyDefinitionList klist) 
            Sorts a KeyDefinitionList using qsort. See sort_key in 
            xclasslib/keydef.cxx for the collating sequence that it uses.


CALLBACKS
	None, with the exception of the required action procedure to parse syntax.
	
ACTIONS
		The action specified in the constructor is used for translating key
	definitions. The owner supplies what essentially amounts to an XtActionRec
	for calling XtAppAddAction.  

NOTES/BUGS
        In practice, the overrideKeyDef method does not work consistently
        with  function keys on all nodes and platforms.  What has proven
        to work reliably is to lookup the function key definition from
        within a KeyPress event handler followed by executing the definition
        directly.  Use lookupDefinition (KeySym, INT) for this purpose. Calling
        overrideKeyDef on function keys should be avoided entirely.  Just
        store the definition of the key using storeDefinition (TEXT *, TEXT *).
				
EXAMPLES
	extern XtActionProc parseActionProc;
		
	main ()
		{
			KeyDefManager		*kd;
			XtAppContext		 appContext;
			Widget				 wText;
			
			...
			// Create our text widget.
			wText = XmCreateTextWidget (...);
			...
			// Create our key def manager.
			kd = new KeyDefManager (appContext, "parse",
									parseActionProc);

			// Define some keys.
			kd->overrideKeyDef ("F2", "save", wText, NULL);
			kd->overrideKeyDef ("F3", "quit", wText, NULL);
			...
		}
		
	// Procedure to handle key defs.
	void parseActionProc (Widget w, XEvent *xevent, String *szArgs,
						  Cardinal *cArgs)
		{
			Cardinal	cArg;
			
			// Print out what we should parse as syntax.
			printf ("Parse: ");
			for (cArg = 0; cArg < *cArgs; cArg++)
				{
					printf ("%s ", szArgs [cArg]);
				}
			printf ("\n");
		}
            
SEE ALSO
	XtOverrideTranslations
	XtAugmentTranslations
	XtConvert
	XtTranslationTable
	
KEYWORDS
            
REVISION HISTORY
    015-Nov-94      alb     added support for listing and printing definitions
    03-Nov-94       alb     added support for storing, retrieving definitions
        02-04-94    judd    Fixed unterminated strings.
	10-19-93    Alski   Added isKeyValid.
	08-04-93    Alski   Added a VOID argument constructor and setupAction so
	                    that users of this constructor can setup the action at
	                    a later time.
	08-04-93    Alski   Changed the class name to KeyDefManager, the fact that
                        it is a type is known by the capital K in its name.
	07-23-93	Alski	Removed the parser and made the owner pass in the key
						and definition portions individually. This allows more
						flexability in the owners parsing.
    07-01-93    Alski   Big Bang!
                        
#endif // CLASSDOC

#include <stdio.h>
#include <X11/Intrinsic.h>
#include <Xm/Xm.h>

#include "include/hash.hxx" 

typedef struct tagKeyTransType {
		const char *	szApolloKey;
		const char *	szState;
		const char * 	szEvent;
		KeySym	ksKeySym;
		} KeyTransType;  

typedef enum {KD_FUNCT, KD_ALPHA} KD_TYPE;

class KeyDefinition: public LL_ENTRY
    {
    TEXT *keyname;
    TEXT *_definition;
    TEXT *_comment;
    Boolean function_key;

    public:

    KeyDefinition (TEXT *kname, TEXT *kdef = NULL, TEXT *comment = NULL); 
    KeyDefinition (KeyDefinition *kd);
        
    virtual ~KeyDefinition()
        {
        if (keyname)
            XtFree (keyname);
        if (_definition)
            XtFree (_definition);
        if (_comment)
            XtFree (_comment);
        }

    INT compare (const char *str)
        { return strcmp (str, keyname); }

    INT compare (INT)
        { return -1; }

    INT compare (const LL_ENTRY *)
        { return -1; }  

    INT compare (VOID *vp, WORD n)
        { return LL_ENTRY::compare(vp, n); }
         
    VOID print (STRM &strm, STS &sts);
    VOID print (STRM &strm)
        { STS sts(STS_DIE); print(strm, sts); }

    TEXT *definition() 
        { return _definition; }


    TEXT *comment()
        { return _comment; } 


    Boolean isFunctionKey()
        { return function_key; } 

    TEXT *name()
        { return keyname; }
        
    };  

DEFINE_HASH (KeyDefinition, KeyDefinitionTable);  

typedef KeyDefinition **KeyDefinitionList;

class KeyDefManager
{   


public:	

    KeyDefinitionTable keyDefTable;


	// Class Functions
	KeyDefManager (VOID);
	KeyDefManager (XtAppContext appContext,
							   String szActionName,
							   XtActionProc actionCallback);
	~KeyDefManager ();
	
	// The Action Functions
	Boolean setupAction (XtAppContext appContext, String szActionName,
						 XtActionProc actionCallback);
	
private:
	
	// Data
	String szAction;
    LCOUNT number_function_keys;
    LCOUNT number_alpha_keys;

};    


VOID freeKeyDefList (KeyDefinitionList klist);

#endif // _KEYDEF_HXX
