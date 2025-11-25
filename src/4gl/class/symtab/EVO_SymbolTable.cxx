// 10-12-04 JT Use the existing member data SymbolCount -- fully updated when
//             add and delete symbol to/from table.  The value of SymbolCount
//             should be the same as the value of calling LargestDefined() on
//             Head array.  This is done to avoid calling LargestDefined() which
//             iterate the array backward which is very costly and so that we
//             can presize the Head array and set step size of the array to be
//             reasonable, instead of 1 which causes the array to be resize and
//             reallocate every time a symbol is added to the table.

#include <TestProg.hxx>
#include <EVRegExpr.hxx>
#include <iostream>

using namespace std;

static int shmDelete = -1;


#define SYMTAB_ALPHABET_SIZE 7

double insert_time	= 0.0;
double delete_time	= 0.0;
double symtab_find_time	= 0.0;

EVO_SymbolTable::
EVO_SymbolTable ()
  : EVD_StateMachine (SYMTAB_ALPHABET_SIZE),
    Head (BASE_SHARED_SHMINFO, 256, 1024),
    CurrentTempSymbol (0),
    SymbolCount (-1), // is the same value as LargestDefined
    symbol_overlay (FALSE),
    InsideTableDestroy (FALSE)
{
} // end EVO_SymbolTable

EVO_SymbolTable::
EVO_SymbolTable (int input_alphabet_size, int realloc_size)
  : EVD_StateMachine (input_alphabet_size, realloc_size),
    Head (BASE_SHARED_SHMINFO, 256, 1024),
    CurrentTempSymbol (0),
    SymbolCount (-1), // is the same value as LargestDefined
    symbol_overlay (FALSE),
    InsideTableDestroy (FALSE)
{
} // end EVO_SymbolTable

EVO_SymbolTable::
~EVO_SymbolTable ()
{
  Destroy();
} // end ~EVO_SymbolTable ... 


//-----------------------------------------------------------------------------
//
// EV_ALIAS_MAP depends on EV_CALIBRATION
// EV_CALIBRATION depends on EV_TEST_PROG
// EV_BIN depends on EV_LIMIT_TABLE
//
// EV_TI_PATTERN depends on EV_PATTERN_MAP
// EV_PATTERN_MAP depends on EV_PAT_SETUP
// EV_PAT_SETUP depends on EV_PATTERN_GROUP
//
//-----------------------------------------------------------------------------

static bool isDeleteOk(int iteration, BaseSymbol *symbol)
{
	bool ok = false;
	ev_type type = symbol->GetType();

	switch (iteration)
	{
	case 0:
		ok = ((type != EV_PIN) &&
		      (type != EV_NULL_SYMBOL) &&
		      (type != EV_ALIAS_MAP) &&
		      (type != EV_UWAVEFORM_TABLE) &&	// Depended on by EV_PAT_SETUP
		      (type != EV_PATTERN_MAP) &&		// Depended on by EV_TI_PATTERN
		      (type != EV_PAT_SETUP) &&			// Depended on by EV_PATTERN_MAP
		      (type != EV_PATTERN_GROUP) &&		// Depended on by EV_PAT_SETUP
		      (type != EV_TI_PATTERN) &&
		      (type != EV_UTEST) &&	
		      (type != EV_SPEC) &&	
		      (type != EV_SUBFLOW) &&
		      (type != EV_SHARED_SUBFLOW) &&
		      (type != EV_MID_FUNC_DESCRIPTOR) &&
		      (type != EV_FORMAT_SET) &&		// Depended on by EV_UWAVEFORM_TABLE
		      (type != EV_TEST_PROG) &&	
		      (type != EV_CALIBRATION) &&		// Depended on by flow nodes
		      (type != EV_RESERVED_WORD) &&
		      (type != EV_PIN_GROUP) &&
		      (type != EV_DEVICE_SETUP) &&
		      (type != EV_LOADBOARD));
		break;

	case 1:
		ok = (type == EV_SUBFLOW)  ||
		     (type == EV_SHARED_SUBFLOW) ||
		     (type == EV_CALIBRATION);
		break;

	case 2:
		ok = (type == EV_UTEST);
		break;

	case 3:
		ok = (type == EV_SIGNAL_HEADER);
		break;

	case 4:
		ok = (type == EV_ALIAS_MAP);
		break;

	case 5:
		ok = (type == EV_TI_PATTERN);
		break;

	case 6:
		ok = (type == EV_PATTERN_MAP);
		break;

	case 7:
		ok = (type == EV_PAT_SETUP);
		break;

	case 8:
		// EV_UWAVEFORM_TABLE has to be after EV_PAT_SETUP because
		// EVO_PatSetup does not handle UNO_WaveformTable destruction properly
		ok = (type == EV_PATTERN_GROUP) ||
		     (type == EV_DEVICE_SETUP) ||
		     (type == EV_UWAVEFORM_TABLE);
		break;

	case 9:
		// EV_FORMAT_SET has to be after EV_UWAVEFORM_TABLE because of the
		// advisory message about the missing default FormatSet from
		// UNO_WaveformTable
		ok = (type == EV_FORMAT_SET);
		break;

	case 10:
		ok = (type == EV_SPEC);
		break;

	case 11:
		ok = (type == EV_PIN_GROUP);
		break;

	case 12:
		ok = (type == EV_MID_FUNC_DESCRIPTOR);
		break;

	case 13:
		//ok = (type == EV_PIN);
		break;

	case 14:
		ok = (type == EV_LOADBOARD);
		break;

	case 15:
		ok = (type == EV_RESERVED_WORD);
		break;

	case 16:
		ok = (type == EV_TEST_PROG);
		break;

	case 17:
		ok = (type == EV_NULL_SYMBOL);
		break;

	case 18:
		ok = (type == shmDelete);
		break;

	default:
		ok = false;
		break;
	}

	return ok;
}



void EVO_SymbolTable::Destroy()
{
  TR_DEBUG0 (SYMBOL_TABLE, BIT_12, FALSE, "ENTER EVO_SymbolTable::Destroy()");
	InsideTableDestroy = true;

	bool shmDebug = getenv("LTXC_DEBUG_SHM_DEBUG") ? true : false;
	if (getenv("LTXC_DEBUG_SHM_DELETE"))
   {
		shmDelete = atoi(getenv("LTXC_DEBUG_SHM_DELETE"));
		cout << "Always deleting " << EV_Name_ev_action(shmDelete) << endl;
	}

	if (shmDebug)
	{
		for (int i = 0; i <= SymbolCount; ++i)
		{
			BaseSymbol *symbol = Head[i].dref();

			while (symbol != NULL)
			{
				cout << hex << (void *)symbol << dec << " " << symbol->GetType() << " " << EV_Name_ev_action(symbol->GetType()) << " ->";
				for (int j = 0; j < symbol->NumAncestors(); ++j)
					cout << " " << (void *)symbol->GetAncestor(j) << dec << " " << symbol->GetAncestor(j)->GetType();
				cout << endl;
				symbol = symbol->GetNext();
			}
		}
	}

	// We need to destroy base symbols in a known order because the
	// destructors for some objects depend on other objects still existing.
	// Therefore we do multiple iterations through all the objects.

	for (int iteration = 0; iteration < 20; ++iteration)
	{
		for (int i = 0; i <= SymbolCount; ++i)
		{
			BaseSymbol *symbol = Head[i].dref();

			while (symbol)
			{
				while (symbol && !isDeleteOk(iteration, symbol))
					symbol = symbol->GetNext();

				if (symbol)
				{
					if (shmDebug)
						cout << "deleting " << hex << (void *)symbol << dec << " " << symbol->GetType() << " " 
                        << EV_Name_ev_action(symbol->GetType()) << " " << EV_NS(symbol->GetName()) << endl;

					symbol->Destruct();

					// Deleting a symbol may cause other symbols to be
					// deleted. This may change the linked-list, for example
					// the next pointer may now be invalid. So don't try to
					// step along the list, but just start again from the
					// head of the list.

					symbol = Head[i].dref();
				}
			}
		}
	}

	if (shmDebug)
	{
		int total = 0;
		for (int i = 0; i <= SymbolCount; ++i)
		{
			BaseSymbol *symbol = Head[i].dref();

			while (symbol != NULL)
			{
				++total;
				symbol = symbol->GetNext();
			}
		}

		cout << "Total BaseSymbols after delete = " << total << endl;
	}

	InsideTableDestroy = false;
  TR_DEBUG0 (SYMBOL_TABLE, BIT_12, FALSE, "EXIT EVO_SymbolTable::Destroy()");
}

boolean EVO_SymbolTable::
Insert (BaseSymbol * symbol)
{
#ifdef DO_SYMTAB_TIMING
    double start = ev_GetTime ();
#endif
    
    TR_DEBUG2 (SYMBOL_TABLE, BIT_8, FALSE,
	       "ENTER EVO_SymbolTable::Insert(symbol=%s),this=%s",
	       ( symbol ? EV_NS( symbol->Id() ) : "(null)" ), EV_NS( Id() ));
    boolean rval = TRUE;
    if (symbol != NULL)
    {
	EVD_StateDataId id =
	    EVD_StateMachine::Insert (symbol -> GetFullName ());
			// Insert it and get a new data id
	EV_ASSERT1 (id.Valid (),
		    "Invalid data id after insert: %d",
		    (int) id);
	TR_DEBUG1 (SYMBOL_TABLE, BIT_9, FALSE,
		   "\tGot back DataId %d from state machine",
		   (int) id);
	BaseSymbol *temp = Head[(int)id].dref ();
	BaseSymbol *prev = NULL;
	while (temp != NULL)
			// Walk the list headed by the found data id and make
			// sure that the symbol is not on the list 
	{	       
	    TR_DEBUG2 (SYMBOL_TABLE, BIT_11, FALSE,
		       "\tComparing: %s to %s",
		       temp -> GetFullName (), symbol -> GetFullName ());
	    
	    if (strcmp (temp -> GetFullName (), symbol -> GetFullName ()) == 0)
	    {
		rval = FALSE;
		break;
	    } // end if ... 
	    prev = temp;
	    temp = temp -> GetNext ();
	} // end while ... 
	if (rval)
	{
	    TR_DEBUG0 (SYMBOL_TABLE, BIT_10, FALSE,
		       "\tSymbol not found on linked list, inserting at end");
	    if (prev != NULL)
	    {
		symbol -> SetNext (prev -> GetNext ());
		prev -> SetNext (symbol);
	    } // end if ... 
	    else
		Head[(int)id] = *symbol;
            if( (int)id > SymbolCount ) SymbolCount = (int)id;
	} // end if ... 
	else
	{
	    TR_DEBUG0 (SYMBOL_TABLE, BIT_10, FALSE,
		       "\tSymbol found on linked list, deleting from state machine");
    	    EVD_StateMachine::Delete (symbol -> GetFullName ());
			// symbol was on the list, so need to make sure and
			// delete it from the state machine 
	} // end if ... else
    } // end if ... 
    
#ifdef DO_SYMTAB_TIMING
    double end	 = ev_GetTime ();
    insert_time	+= (end - start);
#endif
    
    TR_DEBUG3 (SYMBOL_TABLE, BIT_8, FALSE,
	       "EXIT  EVO_SymbolTable::Insert(symbol=%s)=%s,this=%s",
	       ( symbol ? EV_NS( symbol->Id() ) : "(null)" ),
               BooleanName( rval ), EV_NS( Id() ));
    return rval;
} // end Insert ... 

BaseSymbol *EVO_SymbolTable::
Find (const char *name, ev_type type)
{
    
#ifdef DO_SYMTAB_TIMING
    double start = ev_GetTime ();
#endif
    
    BaseSymbol *rval = NULL;
    if (name != NULL)
    {
	EVD_StateDataId id =
	    EVD_StateMachine::Find (name);
			// First find out if it in the state machine 
	if (id.Valid ())
	{
	    BaseSymbol *symbol = Head[(int)id].dref ();
	    while (symbol != NULL)
	    {
//		TR_DEBUG2 (SYMBOL_TABLE, BIT_11, FALSE,
//			   "\tComparing: %s to %s",
//			   name, symbol -> GetFullName ());
		if (strcmp (name, symbol -> GetNameFast ()) == 0)
		{
		    if ((type == EV_NOTHING) ||
			(type == symbol -> GetType ()))
		    {
			rval = symbol;
		    } // end if ... 
		    break;
		} // end if ... 
		symbol = symbol -> GetNext ();
	    } // end while ... 
	} // end if ... 
    } // end if ... 
    TR_DEBUG4 (SYMBOL_TABLE, BIT_8, FALSE,
	       "EXIT  EVO_SymbolTable::Find(name=%s,type=%s)=%s,this=%s",
	       EV_NS( name ), EV_NS( ev_GetTypeStr( type )),
	       ( rval ? EV_NS( rval->Id() ) : "(null)" ),
	       EV_NS( Id() ));
    
#ifdef DO_SYMTAB_TIMING
    double end	      = ev_GetTime ();
    symtab_find_time += (end - start);
#endif

    return rval;
} // end Find ... 

boolean EVO_SymbolTable::
Delete (BaseSymbol * symbol, boolean retain_name)
{
#ifdef DO_SYMTAB_TIMING
    double start = ev_GetTime ();
#endif
    
    TR_DEBUG2 (SYMBOL_TABLE, BIT_8, FALSE,
	       "ENTER EVO_SymbolTable::Delete(symbol=%s),this=%s",
	       ( symbol ? EV_NS( symbol->Id() ) : "(null)" ), EV_NS( Id() ));
    boolean rval = FALSE;
    if (symbol != NULL)
    {
	EVD_StateDataId id =
	    EVD_StateMachine::Find (symbol -> GetFullName ());
			// first see if the symbol is in the state machine
	TR_DEBUG1 (SYMBOL_TABLE, BIT_9, FALSE,
		   "\tGot back DataId %d from state machine",
		   (int) id);
	if (id.Valid ())
	{
	    BaseSymbol *temp = Head[(int)id].dref ();
	    BaseSymbol *prev = NULL;
	    while (temp != NULL)
	    {
		TR_DEBUG2 (SYMBOL_TABLE, BIT_11, FALSE,
			   "\tComparing: %s to %s",
			   temp -> GetFullName (), symbol -> GetFullName ());
		if (temp ==  symbol)
		{
		    rval = TRUE;
		    break;
		} // end if ... 
		prev = temp;
		temp = temp -> GetNext ();
	    } // end while ... 
	    if (rval) // delete it from the linked list
	    {
		if (prev != NULL)
                   prev -> SetNext (temp -> GetNext ());
		else
		{
		    BaseSymbol *next = temp -> GetNext ();
		    if (next != NULL)
                       Head[(int)id] = *next;
		    else
                       Head[(int)id].SetNull(); 
		} // end if ... else
                temp->SetNext( 0 );
		if (retain_name == FALSE)
		  EVD_StateMachine::Delete (symbol -> GetFullName ());
                if( SymbolCount == (int)id )
                {  // if the last defined symbol is deleted, decrease
                   // SymbolCount
                   SymbolCount--;
                   // Check to make sure that now this element is defined, if
                   // not, we have no choice but to call LargestDefined() to
                   // update the SymbolCount value
                   while( Head[SymbolCount].IsNull() )
                      SymbolCount--;
                }
	    } // end if ... 
	} // end if ... 
    } // end if ... 
    
#ifdef DO_SYMTAB_TIMING
    double end	 = ev_GetTime ();
    delete_time	+= (end - start);
#endif
    
    TR_DEBUG3 (SYMBOL_TABLE, BIT_8, FALSE,
	       "EXIT  EVO_SymbolTable::Delete(symbol=%s)=%s,this=%s",
	       ( symbol ? EV_NS( symbol->Id() ) : "(null)" ),
               BooleanName( rval ), EV_NS( Id() ));

    return rval;
} // end Delete ... 

int EVO_SymbolTable::
IncCurrentTempSymbol ()
{
    return ++CurrentTempSymbol;
} // end IncCurrentTempSymbol ... 

void EVO_SymbolTable::
DumpDataId (const EVD_StateDataId & id, FILE * file, int indent)
{
    int temp = (int) id;
    if(( temp >= 0 ) && ( temp <= SymbolCount ))
    {
	fprintf (file, "%sDataId[%d]:\n", EV_NS(Indent (indent)), (int) id);
	BaseSymbol *symbol = Head[(int)id].dref ();
	while (symbol != NULL)
	{
	    fprintf (stderr, "%s%s\n", EV_NS(Indent (indent + 1)), EV_NS(symbol -> Id ()));
	    symbol = symbol -> GetNext ();
	} // end while ... 
    } // end if ... 
    else
	fprintf (file, "%s(Bad data_id %d)\n", EV_NS(Indent (indent)), (int) id);
} // end DumpDataId ... 

void EVO_SymbolTable::
DebugDump (FILE * file, int indent) const
{
	cout << "EVO_SymbolTable::DebugDump" << endl;

	for (int i = 0; i <= SymbolCount; ++i)
	{
		BaseSymbol *symbol = Head[i].dref();

		while (symbol != NULL)
		{
			cout << hex << (void *)symbol << dec << " " << symbol->GetType() << " ->";
			for (int j = 0; j < symbol->NumAncestors(); ++j)
				cout << " " << (void *)symbol->GetAncestor(j) << dec << " " << symbol->GetAncestor(j)->GetType();
			cout << endl;
			symbol = symbol->GetNext();
		}
	}

	cout << "EVO_SymbolTable::DebugDump done" << endl;


} // end DebugDump ... 

boolean SymbolMatch(const char* name, EVRegExpr& regexp, ev_type type, 
                    BaseSymbol *symbol, const char* flavor_filter, 
                    boolean getEntireTypeGroup = FALSE);

inline boolean SymbolMatch(const char* name, EVRegExpr& regexp, ev_type type, BaseSymbol *symbol, const char* flavor_filter, boolean getEntireTypeGroup)
{
  ev_type symType = (getEntireTypeGroup ? symbol->GetGroupEvType() : symbol->GetType());

	return ((name != NULL) &&
		regexp.ExactMatch (name) &&
		((type == symType) || (type == EV_NOTHING)) &&
		symbol -> FilterMatch( flavor_filter)  ) ? ev_True : ev_False;
};

int EVO_SymbolTable::
GetNumOfNames (ev_type type, char *rexp, const char* flavor_filter, 
               boolean the_anonymous, boolean getEntireTypeGroup)
{
    EVRegExpr regexp (rexp);
    int rval = 0;
    SharedMemory::lock shmLock;
    for( int ii = 0; ii <= SymbolCount; ii++ )
    {
	BaseSymbol *symbol = Head[ii].dref ();
	while (symbol != NULL)
	{
           const char *name = ( the_anonymous
                                ? symbol->GetFullName()
                                : symbol -> GetName () );
	    if ( SymbolMatch( name, regexp, type, symbol, flavor_filter, 
                              getEntireTypeGroup ) )
	    {
		rval++;
	    } // end if ... 
	    symbol = symbol -> GetNext ();
	} // end while ... 
    } // end for ... 
    return rval;
} // end GetNumOfNames ... 

#define MAXDIG 5  /* This is the Maximum number of digits for sort*/
void AddZerosBeforeNumbr(char *s)
{
    int len = 0,ix = 0,jx = 0,dig = 0;
    char *left = NULL, *num = NULL;
    if (left = (char *)malloc(strlen(s)+MAXDIG+1)) {  }
    else { fprintf(stderr,"Malloc failed !! out of memory\n"); return; }
    if (num  = (char *)malloc(strlen(s)+MAXDIG+1)) {  }
    else 
    {
    	free(left);  
        fprintf(stderr,"Malloc failed !! out of memory\n"); 
        return; 
    }
    len=strlen(s);
    ix=len-1;
    while ( (ix>=0) && (s[ix]>='0') && (s[ix]<='9'))  { ix = ix-1; }
    ix = ix+1; /* ix points to the 1st digit of number on end of string */
    dig=len-ix; /* number of digits in number */
    if (ix == 0)
    {
	if (left) free(left); /* free up this leak */
	if (num)  free(num);
	return;
    } /*no change if string is all digits */
    if (dig >=MAXDIG)
    {
	if (left) free(left); /* free up this leak */
	if (num)  free(num);
	return;
    } /*only change string if number of digits>MAX*/
    if (dig == 0)
    {
	if (left) free(left); /* free up this leak */
	if (num)  free(num);
	return;
    } /*no digits on end of string, no change*/
    strcpy(num,&s[ix]);
    s[ix]='\0';
    strcpy(left,s);  /* rebuild the new string */
    for (jx=0; jx < (MAXDIG-dig); jx++) { strcat(left,"0"); }
    strcat(left,num);
    strcpy(s,left);   /* s should have room because it was expanded before */
    if (left) free(left); /* free up this leak */
    if (num)  free(num);
    return;
}

extern "C"
{
int
CharSrt (const void *d1, const void *d2)
{
    const char *a1 = *(const char**) d1;
    const char *a2 = *(const char**) d2;
    const char *s1 = (a1 != NULL ? a1 : "");
    const char *s2 = (a2 != NULL ? a2 : "");

    /* These lines need added in place of the returns */
    char *Ls1 = NULL;  /* Local copies of strings */
    char *Ls2 = NULL;
    /* Now check that s1 and s2 have strlen > 0 */
    int Len_s1 = strlen(s1);
    int Len_s2 = strlen(s2);
    if (Len_s1==0) return(-1); /* don't crash if no length */
    if (Len_s2==0) return(1);
    /* make local copies of the strings with pad  */
    /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
    if (Ls1 = (char *)malloc(Len_s1+MAXDIG+1)) { strcpy(Ls1,s1); }
    else   { fprintf(stderr,"Malloc failed !! out of memory\n"); return(0); }
    if (Ls2 = (char *)malloc(Len_s2+MAXDIG+1)) { strcpy(Ls2,s2); }
    else 
    { 
    	free(Ls1);
    	fprintf(stderr,"Malloc failed !! out of memory\n"); 
    	return(0); 
    }
    /* The malloc errors above should be handled better  */

    /* change the strings , add enough 0s to make the number MAXDIG long*/
    AddZerosBeforeNumbr(Ls1);
    AddZerosBeforeNumbr(Ls2);

    int return_int = strcmp(Ls1,Ls2); /* do standard strcmp on local strings */
    if (Ls1) free(Ls1);
    if (Ls2) free(Ls2);
    return(return_int); /* return standard strcmp on local strings */
} // end CharSrt ... 
}
void EVO_SymbolTable::
GetNameList (char **names, int list_len,
	     int stringlen, ev_type type, char *rexp, const char* flavor_filter,
             boolean getEntireTypeGroup)
			  // 12-14-92 VG
{
    // SPR 137404
    if(names == NULL)
        return;

    EVRegExpr regexp (rexp);
    int index = 0;
    for( int ii = 0; ii <= SymbolCount; ii++ )
    {
        BaseSymbol *symbol = Head[ii].dref ();
        while (symbol != NULL)
	{
            const char *name = symbol -> GetName ();
	    if ( SymbolMatch( name, regexp, type, symbol, flavor_filter, 
                              getEntireTypeGroup ) )
	    {
                if (index < list_len)
		{
                    strncpy ( names[index], name, stringlen);
		    names[index++][stringlen - 1] = '\0';
		}
                else
                    break;
            } // end if ... 
            symbol = symbol -> GetNext ();
        } // end while ... 
        if (index >= list_len)
            break;
    } // end for ... 
    qsort ((void *) names, index, sizeof (char*), CharSrt);
} // end GetNameList ... 

extern "C"
{
int 
ObjPtrSrt (const void *n1, const void *n2)
			// n1 and n2 are pointers to BaseSymbol *
{		
    BaseSymbol *b1 = *(BaseSymbol **) n1;
    BaseSymbol *b2 = *(BaseSymbol **) n2;

    const char *s1 = (b1 != NULL ? b1 -> GetFullName () : "");
    const char *s2 = (b2 != NULL ? b2 -> GetFullName () : "");
    return strcmp (s1, s2);
} // end ObjPtrSrt ... 
}

std::vector<BaseSymbol*> EVO_SymbolTable::
GetObjectPtrVector (ev_type type, char *rexp, boolean GetAnonymous, const char* flavor_filter)
{
    std::vector<BaseSymbol*> rval;
    EVRegExpr regexp (rexp);
    for( int ii = 0; ii <= SymbolCount; ii++ )
    {
	BaseSymbol *symbol = Head[ii].dref ();
	while (symbol != NULL)
	{
	    const char *name = (GetAnonymous)
		? symbol -> GetFullName ()
		: symbol -> GetName ();
	    
	    if ( SymbolMatch( name, regexp, type, symbol, flavor_filter ) )
                rval.push_back(symbol);
	    symbol = symbol -> GetNext ();
	} // end while ... 
    } // end for ... 
    return rval;
} // end GetObjectPtrList ... 

int EVO_SymbolTable::
GetObjectPtrList (BaseSymbol ** obj_list, int len,
		  ev_type type, char *rexp, boolean GetAnonymous, const char* flavor_filter)
{
    EVRegExpr regexp (rexp);
    int index = 0;
    for( int ii = 0; ii <= SymbolCount; ii++ )
    {
	BaseSymbol *symbol = Head[ii].dref ();
	while (symbol != NULL)
	{
	    const char *name = (GetAnonymous)
		? symbol -> GetFullName ()
		: symbol -> GetName ();
	    
	    if ( SymbolMatch( name, regexp, type, symbol, flavor_filter ) )
	    {
		if (index < len)
		    obj_list[index++] = symbol;
		else
		    break;
	    } // end if ... 
	    symbol = symbol -> GetNext ();
	} // end while ... 
	if (index >= len)
	    break;
    } // end for ... 
    qsort ((void *) obj_list, index, sizeof (BaseSymbol *), ObjPtrSrt);
    return index;
} // end GetObjectPtrList ... 


BaseSymbol *EVO_SymbolTable::FindDisplaySymbol(const char *name, ev_type type)
{
    if (!name)
       return 0;

    // first find out if it in the state machine 
    EVD_StateDataId id = EVD_StateMachine::Find(name);
    if (!id.Valid ())
        return 0;

    BaseSymbol *symbol = Head[(int)id].dref();
    for ( ; symbol; symbol = symbol->GetNext()) {
        if (strcmp(name, symbol->GetNameFast()) != 0)
            continue;

        switch (type) {
            case EV_SUBFLOW:
                // return the 1st subflow of the shared subflow it belongs to
                if (symbol->GetType() == EV_SHARED_SUBFLOW)
                    return ((EVO_SharedSubFlow *)symbol)->GetFirstSubFlow();
                break;

            case EV_FLOWNODE:
                // return the 1st flow node of the shared flow node it belongs to
                if (symbol->GetType() == EV_SHARED_FLOWNODE)
                    return ((EVO_SharedFlowNode *)symbol)->GetFirstFlowNode();
                break;

            case EV_UTEST:
                // return the 1st flow node of the shared flow node it belongs to
                if (symbol->GetType() == EV_TESTGROUP)
                    return ((EVO_SharedFlowNode *)symbol)->GetFirstFlowNode();
                break;

            case EV_CTEST:
                // return the 1st flow node of the shared flow node it belongs to
                if (symbol->GetType() == EV_CTESTGROUP)
                    return ((EVO_SharedFlowNode *)symbol)->GetFirstFlowNode();
                break;

            default:
                if (symbol->GetType() == type)
                    return symbol;
                break;
        }
        break;
    }

    return 0;
}

void EVO_SymbolTable::GetDisplayNameList(char **names, int listLen, int strLen, ev_type type)
{
    int numNames = 0;
    for (int id = 0; id <= SymbolCount && numNames < listLen; ++id) {
        BaseSymbol *symbol = Head[id].dref();
        for ( ; symbol; symbol = symbol->GetNext()) {
            const char *name = symbol->GetName();
            if (!name)
                continue;

            bool copy = false;
            switch (type) {
                case EV_SUBFLOW: // return shared subflow name
                    if (symbol->GetType() == EV_SHARED_SUBFLOW)
                        copy = true;
                    break;

                case EV_FLOWNODE: // return shared flow node name
                    if (symbol->GetType() == EV_SHARED_FLOWNODE &&
                        !((EVO_SharedFlowNode *)symbol)->IsTempObj())
                        copy = true;
                    break;

                case EV_UTEST: // return test group name
                    if (symbol->GetType() == EV_TESTGROUP &&
                        !((EVO_SharedFlowNode *)symbol)->IsTempObj())
                        copy = true;
                    break;

                case EV_CTEST: // return ctest group name
                    if (symbol->GetType() == EV_CTESTGROUP &&
                        !((EVO_SharedFlowNode *)symbol)->IsTempObj())
                        copy = true;
                    break;

                case EV_TESTGROUP:  // return if not temp obj
                case EV_CTESTGROUP:
	            if (symbol->GetType() == type && 
                        !((EVO_SharedFlowNode *)symbol)->IsTempObj())
                        copy = true;
                    break;

                default:
	            if (symbol->GetType() == type)
                        copy = true;
            }
	    if (copy) {
                strncpy(names[numNames], name, strLen);
		names[numNames][strLen - 1] = '\0';
                if (++numNames >= listLen)
                    break;
            }
        }
    }
    qsort ((void *)names, numNames, sizeof (char *), CharSrt);
}

void EVO_SymbolTable::
DebugDumpAll (FILE * file, int indent, ev_type type, const char *rexp, boolean l_version)
{
    EVRegExpr regexp (rexp);
    for( int ii = 0; ii <= SymbolCount; ii++ )
    {
	BaseSymbol *symbol = Head[ii].dref ();
	while (symbol != NULL)
	{
	    const char *name = symbol -> GetFullName ();
	    if (regexp.ExactMatch (name) && ((type == symbol -> GetType ()) ||
					     (type == EV_NOTHING)))
	    {
		if (l_version)
		    symbol -> DebugDump (file, indent, NULL);
		else
                   fprintf (file, "%s%s\n", EV_NS(Indent (indent)), EV_NS(symbol -> Id ()));
	    } // end if ... 
	    symbol = symbol -> GetNext ();
	} // end while ... 
    } // end for ... 
} // end DebugDumpAll ... 



void EVO_SymbolTable::
MarkLSymtabStatus (const EVO_SymStatus & status)
{
    for( int ii = 0; ii <= SymbolCount; ii++ )
    {
	BaseSymbol *symbol = Head[ii].dref ();
	while (symbol != NULL)
	{
	    symbol -> SetStatus (status);
	    symbol = symbol -> GetNext ();
	} // end while ... 
    } // end for ... 
} // end MarkLSymtabStatus ... 





EXTERN_FUNCTION (char *lsearch, (const char *, char *, unsigned *, unsigned, int (*) (const void *, const void *)));

const int TableSize = 400;	       /* Arbitrary - I think 10 or 20 should be sufficient! (DVO
				          4/14/94) */
const int StringSize = 200;	       /* Arbitrary - I think 20 should be sufficient! (DVO
				          4/14/94) */
struct FilterTable {
    char table[TableSize][StringSize];
};


