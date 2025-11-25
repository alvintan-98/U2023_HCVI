#if !defined(MEMORY_DESCRIPTOR_HXX)
#include <MemoryDescriptor.hxx>
#endif
#if defined(PHASE_EXEC_LIB)
#include <contextStack.hxx>
#include <vector>
#include <map>
#include <set>
#endif

#include <algorithm>

#if !defined(STAND_ALONE)
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB)
#include <TestProg_Stage3.hxx>
#endif
#endif // !defined(STAND_ALONE)


const char *EVMD_APSLoaderTypesToName (EVMD_APS_LDR_TYPES type)
{
    switch (type) {
	case EVw_TOPOLOGY_BANK_NUMBER: 		return "Set Topo Bank";
	case EVw_TOPOLOGY_RAM: 			return "Load Topo";
	case EVw_MATRIX_CONFIG_BANK_NUMBER: 	return "Set XBar Bank";
	case EVw_MATRIX_CONFIG: 		return "Load XBar";
	case EVw_APS_PIN_ASSIGN: 		return "Load Pin to Aps";
	case EVw_LOAD_MATRICES: 		return "Load Matrices";
	case EVw_INVALID_TYPE:
	default:
	    break;
    }
    return "Invalid type";
}

const char *EV_BitMapViewTypeToName (EV_BitMapViewType view)
{
    switch (view) {
    	case EVM_Logical:		return "Logical";
    	case EVM_Physical:		return "Physical";
    	case EVM_AsDefined:		return "AsDefined";
    	case EVM_NumBitMapViews:
	default:
	    break;
    }
    return "Unknown";
}

const char * EVM_RepairSolutionToName (EVM_RepairSolution rsol)
{
    switch (rsol) {
    	case EVM_Default:		return "EarlyTerminate";
    	case EVM_DefaultNoTerm:		return "NoTermination";
    	case EVM_UserDefined:		return "UserDefined";
    	case EVM_NumRepairSolutions:
	default:
	    break;
    }
    return "Unknown";
}

const char * EVM_SolutionDisplayToName (EVM_SolutionDisplay sdis)
{
    switch (sdis) {
    	case EVM_BothPoints:		return "BothPoints";
    	case EVM_TopRow:		return "TopRow";
    	case EVM_LeftCol:		return "LeftColumn";
    	case EVM_BotRow:		return "BottomRow";
    	case EVM_RightCol:		return "RighColumn";
    	case EVM_TopLeft:		return "TopLeft";
    	case EVM_BotRight:		return "BottomRight";
    	case EVM_NumSolutionDisplay:
	default:
	    break;
    }
    return "Unknown";
}

const char * EVM_SolutionRefToName (EVM_SolutionRef sref)
{
    switch (sref) {
    	case EVM_LocalCoord:		return "Sector";
    	case EVM_GlobalCoord:		return "Array";
    	case EVM_NumSolutionRef:
	default:
	    break;
    }
    return "Unknown";
}
		
#if defined(PHASE_EV_LIB) || defined(PHASE_EXEC_LIB) || defined(STAND_ALONE)

#if !defined(STAND_ALONE)

#if !defined(EVITERATOR_HXX)
#include <evIterator.hxx>
#endif

#if !defined(PATTERN_LOAD_H)
#endif

#if !defined(RTTS_STUBS_H)
#endif
 
#if !defined(STATUSDATA_HXX)
#endif

#if !defined(DEVICE_HXX)
#include <Device.hxx>
#endif

#if !defined(_char_list_hxx_)
#include <stdlib.h>
#include <string.h>
#endif

#if !defined(PIN_GROUP_ID_HXX)
#endif 

#include <TestProg_TRIL.hxx>

#if defined(PHASE_EXEC_LIB)
#endif


#endif // !defined(STAND_ALONE)

#include <math.h>
#include <ctype.h>


#define  NUMBER_OF_TYPE         9
const char EVMD_BusTypeName[NUMBER_OF_TYPE][32] = {
        "UnknownType",
        "Address",
        "Data",
        "Data",
        "Address",
        "Output",
        "Address",
        "Data",
        "Data",
};

inline boolean EVMD_VALID_FIELD_ATTR (char field_attr)
{
	return (((field_attr >= EVMD_BASE_FIELD_ATTR) && 
			(field_attr <= EVMD_LAST_FIELD_ATTR)) ? TRUE : FALSE);
}

static unsigned32 evM_BitMasks[] = {
	0x0,
	0x1,
	0x3,
	0x7,
	0xF,
	0x1F,
	0x3F,
	0x7F,
	0xFF,
	0x1FF,
	0x3FF,
	0x7FF,
	0xFFF,
	0x1FFF,
	0x3FFF,
	0x7FFF,
	0xFFFF,
	0x1FFFF,
	0x3FFFF,
	0x7FFFF,
	0xFFFFF,
	0x1FFFFF,
	0x3FFFFF,
	0x7FFFFF,
	0xFFFFFF,
	0x1FFFFFF,
	0x3FFFFFF,
	0x7FFFFFF,
	0xFFFFFFF,
	0x1FFFFFFF,
	0x3FFFFFFF,
	0x7FFFFFFF,
	0xFFFFFFFF
};


#if !defined(STAND_ALONE)

/**************************************************************************
 **************************************************************************
                        EV_MemoryDescriptor
 **************************************************************************
 *************************************************************************/

/* ***************************************************************************** */
/* EVM_ScrambleTerm */

EVM_ScrambleTerm::
EVM_ScrambleTerm () : Str (), AlgList (BASE_SHARED_SHMINFO, -1, 8), ValidSyntax (FALSE), LocalVar (0)
{
}

EVM_ScrambleTerm::
EVM_ScrambleTerm (const EVM_ScrambleTerm &other) : Str (other.Str, BASE_SHARED_SHMINFO), 
		AlgList (other.AlgList, BASE_SHARED_SHMINFO), ValidSyntax (other.ValidSyntax),
		LocalVar (other.LocalVar)
{
}

EVM_ScrambleTerm::
~EVM_ScrambleTerm ()
{
}

EVM_ScrambleTerm &EVM_ScrambleTerm::
operator = (const EVM_ScrambleTerm &other)
{
    Str = other.Str;
    AlgList = other.AlgList;
    ValidSyntax = other.ValidSyntax;
    LocalVar = other.LocalVar;
    return *this;
}

boolean EVM_ScrambleTerm::
Valid () const
{
    return ValidSyntax;
}

const char *EVM_ScrambleTerm::
GetString () const
{
    return Str.GetStringSafe ();
}

boolean EVM_ScrambleTerm::
Change (const char *str, const EV_MemoryDescriptor &mdesc)
{
    Str.strcpy (str, BASE_SHARED_SHMINFO);
    return Parse (mdesc);
}

boolean EVM_ScrambleTerm::
Parse (const EV_MemoryDescriptor &mdesc)
{
    ValidSyntax = FALSE;
    const char *str = Str.GetString ();
    if ((str != NULL) && (strlen (str) > 0)) {
	boolean status = TRUE;
	int VarNum = 0;
	EVm_SC_BitAlg Stack[64];
	memset (Stack, char (0), sizeof (Stack));
	int StackPtr = 0;
    	AlgList.Zap ();
	int AlgIndex = 0;
    	int len = strlen (str) + 1;
	char Opers[32];
	int OpLen = 0;
	for (int ii = 0; ii < len; ii++) {
	    switch (str[ii]) {
		case '(':	/* start of scope */
		    if (Stack[StackPtr].F.LOper != EVm_SC_Undefined) {
			Stack[StackPtr].F.ROper = EVm_SC_LocalVars;
			Stack[StackPtr].F.RBit = VarNum;
		    }
		    else {
			Stack[StackPtr].F.LOper = EVm_SC_LocalVars;
			Stack[StackPtr].F.LBit = VarNum;
		    }
		    StackPtr++;
		    Stack[StackPtr].Word = 0;
		    Stack[StackPtr].F.Result = VarNum++;
		    break;
		case ')':	/* end of scope */
		    if (OpLen > 0) {
			Opers[OpLen] = '\0';
					/* Do lookup and resolve operand */
			int BitNum = mdesc.LookupAddressBit (Opers);
			if (BitNum >= 0) {
			    if (Stack[StackPtr].F.LOper != EVm_SC_Undefined) {
				Stack[StackPtr].F.ROper = EVm_SC_DescReg;
				Stack[StackPtr].F.RBit = BitNum;
			    }
			    else {
				Stack[StackPtr].F.LOper = EVm_SC_DescReg;
				Stack[StackPtr].F.LBit = BitNum;
			    }
			}
			else {
			    char buff[512];
			    sprintf (buff, "\"%s\" : Syntax Error, cannot recognize \"%s\"", str, Opers);
			    tr_error_handler (ERR_CONTINUE, APG_SELECT, ERR_TR, "ERROR_1_STR", 0, 
						__FILE__, __LINE__, buff);
			    status = FALSE;
			}
		    }
		    OpLen = 0;
		    if (Stack[StackPtr].F.ROper != EVm_SC_Undefined)
			AlgList[AlgIndex++] = Stack[StackPtr].Word;
		    StackPtr--;
		    if ((StackPtr == 0) && (Stack[StackPtr].F.ROper != EVm_SC_Undefined))
			AlgList[AlgIndex++] = Stack[StackPtr].Word;
		    break;
		case '~':
		case '!':	/* NOT operator */
		    if (Stack[StackPtr].F.LOper != EVm_SC_Undefined)
			Stack[StackPtr].F.RInvert = TRUE;
		    else
			Stack[StackPtr].F.LInvert = TRUE;
		    break;
		case '^':	/* XOR operator */
		    if (Stack[StackPtr].F.Op != EVm_SC_Invalid) {
			Stack[StackPtr].F.Result = VarNum;
			AlgList[AlgIndex++] = Stack[StackPtr].Word;
			Stack[StackPtr].Word = 0;
			Stack[StackPtr].F.LOper = EVm_SC_LocalVars;
			Stack[StackPtr].F.LBit = VarNum++;
		    }
		    Stack[StackPtr].F.Op = EVm_SC_XOR;
		    break;
		case '|':	/* OR operator */
		    if (Stack[StackPtr].F.Op != EVm_SC_Invalid) {
			Stack[StackPtr].F.Result = VarNum;
			AlgList[AlgIndex++] = Stack[StackPtr].Word;
			Stack[StackPtr].Word = 0;
			Stack[StackPtr].F.LOper = EVm_SC_LocalVars;
			Stack[StackPtr].F.LBit = VarNum++;
		    }
		    Stack[StackPtr].F.Op = EVm_SC_OR;
		    break;
		case '&':	/* AND operator */
		    if (Stack[StackPtr].F.Op != EVm_SC_Invalid) {
			Stack[StackPtr].F.Result = VarNum;
			AlgList[AlgIndex++] = Stack[StackPtr].Word;
			Stack[StackPtr].Word = 0;
			Stack[StackPtr].F.LOper = EVm_SC_LocalVars;
			Stack[StackPtr].F.LBit = VarNum++;
		    }
		    Stack[StackPtr].F.Op = EVm_SC_AND;
		    break;
		case '#':	/* NOR operator */
		    if (Stack[StackPtr].F.Op != EVm_SC_Invalid) {
			Stack[StackPtr].F.Result = VarNum;
			AlgList[AlgIndex++] = Stack[StackPtr].Word;
			Stack[StackPtr].Word = 0;
			Stack[StackPtr].F.LOper = EVm_SC_LocalVars;
			Stack[StackPtr].F.LBit = VarNum++;
		    }
		    Stack[StackPtr].F.Op = EVm_SC_NOR;
		    break;
		case '@':	/* NAND operator */
		    if (Stack[StackPtr].F.Op != EVm_SC_Invalid) {
			Stack[StackPtr].F.Result = VarNum;
			AlgList[AlgIndex++] = Stack[StackPtr].Word;
			Stack[StackPtr].Word = 0;
			Stack[StackPtr].F.LOper = EVm_SC_LocalVars;
			Stack[StackPtr].F.LBit = VarNum++;
		    }
		    Stack[StackPtr].F.Op = EVm_SC_NAND;
		    break;
		case ' ':	/* white space */
		case '\0':
		     if (OpLen > 0) {
			Opers[OpLen] = '\0';
					/* Do lookup and resolve operand */
			int BitNum = mdesc.LookupAddressBit (Opers);
			if (BitNum >= 0) {
			    if (Stack[StackPtr].F.LOper != EVm_SC_Undefined) {
				Stack[StackPtr].F.ROper = EVm_SC_DescReg;
				Stack[StackPtr].F.RBit = BitNum;
				if (StackPtr > 0) {
				    AlgList[AlgIndex++] = Stack[StackPtr].Word;
				    StackPtr--;
				}
				else if (str[ii] == '\0')
				    AlgList[AlgIndex++] = Stack[StackPtr].Word;
			    }
			    else {
				Stack[StackPtr].F.LOper = EVm_SC_DescReg;
				Stack[StackPtr].F.LBit = BitNum;
				if (str[ii] == '\0') {
				    Stack[StackPtr].F.Op = EVm_SC_LEFT;
				    AlgList[AlgIndex++] = Stack[StackPtr].Word;
				}
			    }
			}
			else {
			    char buff[512];
			    sprintf (buff, "\"%s\" : Syntax Error, cannot recognize \"%s\"", str, Opers);
			    tr_error_handler (ERR_ADVISORY, APG_SELECT, ERR_TR, "ERROR_1_STR", 0, 
						__FILE__, __LINE__, buff);
			    status = FALSE;
			}
		     }
		     OpLen = 0;
		     break;
		default:
		    Opers[OpLen++] = str[ii];
		    break;
	    }
	    if (status == FALSE)
		break;
	}
	if (status) {
	    if (AlgIndex > 0) {
		Stack[0].Word = AlgList[AlgIndex - 1];
		Stack[0].F.FinalResult = TRUE;
		AlgList[AlgIndex - 1] = Stack[0].Word;
	    }
	    ValidSyntax = TRUE;
	}
    }
    return ValidSyntax;
}

int EVM_ScrambleTerm::
GetValue (EVm_SCOperands op, int bit, boolean invert, const EV_MemoryDescriptor &mdesc) const
{
    switch (op) {
	case EVm_SC_DescReg:
	    if (invert)
	    	return (~mdesc.GetBitValue (bit)) & 1;
	    return mdesc.GetBitValue (bit);
	case EVm_SC_LocalVars:
	    return ((LocalVar >> bit) & 1);
	case EVm_SC_Undefined:
	default:
	    break;
    }
    return 0;
}

int EVM_ScrambleTerm::
Evaluate (const EV_MemoryDescriptor &mdesc) const
{
    if (ValidSyntax) {
	EVM_ScrambleTerm *Ptr = (EVM_ScrambleTerm *) this;
	int Len = AlgList.LargestDefined () + 1;
	EVm_SC_BitAlg *Arr = (EVm_SC_BitAlg *) AlgList.GetArray ();
	tr_assert ((Arr != NULL) || (Len == 0));
	int Res = 0;
	for (int ii = 0; ii < Len; ii++) {
	    int left = GetValue (Arr[ii].F.LOper, Arr[ii].F.LBit, Arr[ii].F.LInvert, mdesc);
	    int right = GetValue (Arr[ii].F.ROper, Arr[ii].F.RBit, Arr[ii].F.RInvert, mdesc);
	    int res = 0;
	    switch (Arr[ii].F.Op) {
    		case EVm_SC_OR:
		    res = left | right;
		    break;
    		case EVm_SC_AND:
		    res = left & right;
		    break;
    		case EVm_SC_NAND:
		    res = ~(left & right) & 1;
		    break;
    		case EVm_SC_NOR:
		    res = ~(left | right) & 1;
		    break;
    		case EVm_SC_XOR:
		    res = left ^ right;
		    break;
    		case EVm_SC_LEFT:
		    res = left;
		    break;
    		case EVm_SC_NOP:
		default:
		    break;
	    }
	    if (Arr[ii].F.FinalResult)
		Res = res;
	    else {
		if (res & 1)
		    Ptr -> LocalVar |= (1 << Arr[ii].F.Result);
		else
		    Ptr -> LocalVar &= ~(1 << Arr[ii].F.Result);
	    }
	}
	return Res;
    }
    return -1;
}


int EVM_ScrambleTerm::
GetTermBits(int term_bit_list_size, int term_bit_list[])
{
  // while traversing the list of terms, store the terms now.
  int num_terms = 0;
  if(ValidSyntax) {
    int Len = AlgList.LargestDefined() + 1;
    EVm_SC_BitAlg *Arr = (EVm_SC_BitAlg *) AlgList.GetArray ();
    tr_assert ((Arr != NULL) || (Len == 0));
    
    // traverse the array and find the lookup bit that corresponds to a term
    for(int ii = 0; ii < Len; ii++) {
      if(Arr[ii].F.LOper == EVm_SC_DescReg) {
	// This is a term
	term_bit_list[num_terms++] = Arr[ii].F.LBit;
	if(num_terms >= term_bit_list_size)
	  break;
      }
      if(Arr[ii].F.ROper == EVm_SC_DescReg) {
	// This is a term
	term_bit_list[num_terms++] = Arr[ii].F.RBit;
	if(num_terms >= term_bit_list_size)
	  break;
      }
    }
  }
  return num_terms;
}



void EVM_ScrambleTerm::
DebugDump (FILE *fout, unsigned int indent, const char *) const
{
    if ((fout != NULL) && (this != NULL)) {
	fprintf (fout, "%sTerm <%s>, %s", EV_NS (BaseSymbol::Indent (indent)), EV_NS (Str.GetString ()), 
			EV_NS (BooleanName (ValidSyntax)));
    }
}

/* ***************************************************************************** */
/* ***************************************************************************** */

EVM_ScramblerArray::
EVM_ScramblerArray () : EVM_ScrambleTermArray (BASE_SHARED_SHMINFO)
{
}

EVM_ScramblerArray::
EVM_ScramblerArray (const EVM_ScramblerArray &other) : EVM_ScrambleTermArray (BASE_SHARED_SHMINFO)
{
    *this = other;
}

EVM_ScramblerArray::
~EVM_ScramblerArray ()
{
    Zap ();
}

EVM_ScramblerArray &EVM_ScramblerArray::
operator = (const EVM_ScramblerArray &other)
{
    Zap ();
    int num_terms = other.LargestDefined () + 1;
    if (num_terms > 0)
	PreSize (num_terms - 1);
    for (int ii = 0; ii < num_terms; ii++) {
	const EVM_ScrambleTerm *SC = other[ii].dref ();
	if (SC != NULL) {
	    EVM_ScrambleTerm *Term = new(BASE_SHARED_SHMINFO) EVM_ScrambleTerm (*SC);
	    EVM_ScrambleTermArray::operator[] (ii) = *Term;
	}
    }
    return *this;
}


void EVM_ScramblerArray::
Zap ()
{
    int num_terms = LargestDefined () + 1;
    for (int ii = 0; ii < num_terms; ii++) {
	EVM_ScrambleTerm *SC = (*this)[ii].dref ();
	if (SC != NULL) {
	    delete SC;
	    EVM_ScrambleTermArray::Zap (ii);
	}
    }
}


/* ***************************************************************************** */

EVMD_TransformAxis::
EVMD_TransformAxis (const EVMD_AddressTransform *parent, EVMD_ROWCOL_TYPE type) : Parent (), 
		Type (type), NumAddress (TR_NO_INT), NumBits (TR_NO_INT), 
		BitAssignments (BASE_SHARED_SHMINFO, 0), TopologyTerms (),
		TopologyEnabled (TRUE), ResolvedBits (BASE_SHARED_SHMINFO, -1)
{
    if (parent != NULL)
	Parent = *parent;
}

EVMD_TransformAxis::
EVMD_TransformAxis (const EVMD_TransformAxis &other) : Parent (), Type (other.Type),
		NumAddress (other.NumAddress), NumBits (other.NumBits),
		BitAssignments (other.BitAssignments, BASE_SHARED_SHMINFO),
		TopologyTerms (other.TopologyTerms), TopologyEnabled (other.TopologyEnabled),
		ResolvedBits (other.ResolvedBits, BASE_SHARED_SHMINFO)
{
}

EVMD_TransformAxis::
~EVMD_TransformAxis ()
{
}

EVMD_TransformAxis &EVMD_TransformAxis::
operator = (const EVMD_TransformAxis &other)
{
    Type = other.Type;
    NumAddress = other.NumAddress;
    NumBits = other.NumBits;
    BitAssignments = other.BitAssignments;
    TopologyTerms = other.TopologyTerms;
    TopologyEnabled = other.TopologyEnabled;
    SetStatus (EVMD_NeedsLookup);
    return *this;
}

const EV_MemoryDescriptor *EVMD_TransformAxis::
GetParentDesc () const
{
    EVMD_AddressTransform *parent =  Parent.dref ();
    if (parent != NULL)
	return parent -> GetParent ();
    return NULL;
}

void EVMD_TransformAxis::
SetStatus (EVMD_Status new_status) const
{
    EVMD_AddressTransform *parent =  Parent.dref ();
    if (parent != NULL)
	parent -> SetStatus (new_status);
}

void EVMD_TransformAxis::
SetNumAddress (int num)
{
    if ((num > 0) && (num <= EVM_MAX_ADDR_TRANSFORM)) {
        NumAddress = num;
        BitAssignments.PreSize (num - 1);
        TopologyTerms.PreSize (num - 1);
    	SetStatus (EVMD_NeedsLookup);
    }
    else if ((num == 0) || (num == TR_NO_INT)) {
        NumAddress = TR_NO_INT;
    	SetStatus (EVMD_NeedsLookup);
    }
}

int EVMD_TransformAxis::
GetNumAddress () const
{
    return (NumAddress == TR_NO_INT) ? 0 : NumAddress;
}

void EVMD_TransformAxis::
SetNumBits (int num)
{
    NumBits = num;
    if ((num > 0) && (num < (1 << NumAddress))) {
        NumBits = num;
    	SetStatus (EVMD_NeedsLookup);
    }
    else if ((num == TR_NO_INT) || (num == 0))
        NumBits = TR_NO_INT;
}

int EVMD_TransformAxis::
GetNumBits () const
{
    return (NumBits == TR_NO_INT) ? ((NumAddress != TR_NO_INT) ? (1 << NumAddress) : 0) : NumBits;
}

unsigned32 EVMD_TransformAxis::
GetLookup (const EV_MemoryDescriptor &mdesc) const
{
    unsigned32 ret = 0;
//    int nbits = ResolvedBits.LargestDefined () + 1;
    int nbits = (NumBits == TR_NO_INT) ? ((NumAddress != TR_NO_INT) ? (1 << NumAddress) : 0) : NumBits;
    int *bits = ResolvedBits.GetArray ();
    for (int bit = 0; bit < nbits; bit++) {
	if (bits[bit] < 0) {
	    if (bits[bit] == -2) {
		const EVM_ScrambleTerm *term = TopologyTerms[bit].dref ();
		tr_assert (term != NULL);
		if (term -> Evaluate (mdesc))
		    ret |= (1 << bit);
	    }
	}
	else
	    if (mdesc.GetBitValue (bits[bit]))
		ret |= (1 << bit);
    }
    return ret;
}

boolean EVMD_TransformAxis::
Resolve (const EV_MemoryDescriptor &mdesc) const
{
    boolean status = TRUE;
    EVMD_TransformAxis *Ptr = (EVMD_TransformAxis *) this;
    Ptr -> ResolvedBits.Zap ();
    int nbits = GetNumBits ();
    Ptr -> ResolvedBits.PreSize (nbits);
    for (int bit = 0; bit < nbits; bit++) {
	if (TopologyEnabled) {
	    const EVM_ScrambleTerm *term = TopologyTerms[bit].dref ();
	    if ((term != NULL) && term -> Valid ()) {
		Ptr -> ResolvedBits[bit] = -2;
		continue;
	    }
	}
	EVMD_BitIdentifier BI = BitAssignments[bit];
	Ptr -> ResolvedBits[bit] = mdesc.LookupAddressBit (BI.GetBitIdentifier ());
    }
    return status; 
}

void EVMD_TransformAxis::
SetBitAssignment (int addr, const EVMD_BitIdentifier &bit)
{
    if ((addr >= 0) && (addr < NumAddress)) {
	BitAssignments[addr] = (int) bit;
    	SetStatus (EVMD_NeedsLookup);
    }
}

EVMD_BitIdentifier EVMD_TransformAxis::
GetBitAssignment (int addr) const
{
    if ((addr >= 0) && (addr < NumAddress))
	return BitAssignments[addr];
    return 0;
}

boolean EVMD_TransformAxis::
SetTopologyTerm (int addr, const char *str)
{
    const EV_MemoryDescriptor *Desc = GetParentDesc ();
    if ((addr >= 0) && (addr < NumAddress) && (Desc != NULL)) {
	EVM_ScrambleTerm *SC = TopologyTerms[addr].dref ();
	if (SC == NULL) {
	    SC = new(BASE_SHARED_SHMINFO) EVM_ScrambleTerm ();
	    TopologyTerms[addr] = *SC;
	}
	boolean ret = SC -> Change (str, *Desc);
    	SetStatus (EVMD_NeedsLookup);
	return ret;
    }
    return FALSE;
}

const char *EVMD_TransformAxis::
GetTopologyTerm (int addr) const
{
    if ((addr >= 0) && (addr < NumAddress)) {
	const EVM_ScrambleTerm *SC = TopologyTerms[addr].dref ();
	if (SC != NULL)
	    return SC -> GetString ();
    }
    return NULL;
}

void EVMD_TransformAxis::
DebugDump (FILE *fout, unsigned int indent, const char *) const
{
    if ((fout != NULL) && (this != NULL)) {
	fprintf (fout, "%s%s, NAddress %d, NBits %d\n", EV_NS (BaseSymbol::Indent (indent)),
		(Type == EVMD_ROW) ? "Row" : "Col", NumAddress, GetNumBits ());
	for (int ii = 0; ii < NumAddress; ii++) {
	    EVMD_BitIdentifier bit = GetBitAssignment (ii);
	    const EVM_ScrambleTerm *term = TopologyTerms[ii].dref ();
	    fprintf (fout, "%s%2d : %4s, %s\n", EV_NS (BaseSymbol::Indent (indent + 1)), ii,
		EV_NS (bit.GetBitIdentifier ()), (term != NULL) ? EV_NS (term -> GetString ()) : "");
	}
    }
}

/* ***************************************************************************** */

EVMD_AddressTransform::
EVMD_AddressTransform (const EV_MemoryDescriptor *parent) : Parent (), Row (this, EVMD_ROW),
			Col (this, EVMD_COL) //, RowLookup (), ColLookup ()
{
    if (parent != NULL)
	Parent = *parent;
}

EVMD_AddressTransform::
EVMD_AddressTransform (const EVMD_AddressTransform &other) : Parent (),  Row (other.Row),
			Col (other.Col) //, RowLookup (other.RowLookup), ColLookup (other.ColLookup)
{
}

EVMD_AddressTransform::
~EVMD_AddressTransform ()
{
}

EVMD_AddressTransform &EVMD_AddressTransform::
operator = (const EVMD_AddressTransform &other)
{
    Row = other.Row;
    Col = other.Col;
    //RowLookup = other.RowLookup;
    //ColLookup = other.ColLookup;
    return *this;
}

void EVMD_AddressTransform::
SetParent (const EV_MemoryDescriptor &parent)
{
    Parent = parent;
}

const EV_MemoryDescriptor *EVMD_AddressTransform::
GetParent () const
{
    return  Parent.dref ();
}

void EVMD_AddressTransform::
SetStatus (EVMD_Status new_status) const
{
    EV_MemoryDescriptor *Ptr =  Parent.dref ();
    if (Ptr != NULL) {
	if (new_status & EVMD_NeedsLookup)
	    new_status = EVMD_Status (new_status | EVMD_NeedsResolve);
	Ptr -> SetStatus (new_status);
    }
}

boolean EVMD_AddressTransform::
GetLookup (unsigned32 &row, unsigned32 &col) const
{
    const EV_MemoryDescriptor *mdesc =  Parent.dref ();
    if (mdesc != NULL) {
    	row = Row.GetLookup (*mdesc);
    	col = Col.GetLookup (*mdesc);
    	return TRUE;
    }
    return FALSE;
}

boolean EVMD_AddressTransform::
Resolve () const
{
    const EV_MemoryDescriptor *mdesc =  Parent.dref ();
    if (mdesc != NULL) {
	if (Row.Resolve (*mdesc) && (Col.Resolve (*mdesc)))
	    return TRUE;
    }
    return FALSE;
}

void EVMD_AddressTransform::
SetNumAddress (EVMD_ROWCOL_TYPE type, int num)
{
    switch (type) {
	case EVMD_ROW:
	    Row.SetNumAddress (num);
	    break;
	case EVMD_COL:
	    Col.SetNumAddress (num);
	    break;
	default:
	    break;
    }
}

int EVMD_AddressTransform::
GetNumAddress (EVMD_ROWCOL_TYPE type) const
{
    switch (type) {
	case EVMD_ROW:
	    return Row.GetNumAddress ();
	case EVMD_COL:
	    return Col.GetNumAddress ();
	default:
	    break;
    }
    return 0;
}

void EVMD_AddressTransform::
SetNumBits (EVMD_ROWCOL_TYPE type, int num)
{
    switch (type) {
	case EVMD_ROW:
	    Row.SetNumBits (num);
	    break;
	case EVMD_COL:
	    Col.SetNumBits (num);
	    break;
	default:
	    break;
    }
}

int EVMD_AddressTransform::
GetNumBits (EVMD_ROWCOL_TYPE type) const
{
    switch (type) {
	case EVMD_ROW:
	    return Row.GetNumBits ();
	case EVMD_COL:
	    return Col.GetNumBits ();
	default:
	    break;
    }
    return 0;
}

void EVMD_AddressTransform::
SetBitAssignment (EVMD_ROWCOL_TYPE type, int addr, const EVMD_BitIdentifier &bit)
{
    switch (type) {
	case EVMD_ROW:
	    Row.SetBitAssignment (addr, bit);
	    break;
	case EVMD_COL:
	    Col.SetBitAssignment (addr, bit);
	    break;
	default:
	    break;
    }
}

EVMD_BitIdentifier EVMD_AddressTransform::
GetBitAssignment (EVMD_ROWCOL_TYPE type, int addr) const
{
    switch (type) {
	case EVMD_ROW:
	    return Row.GetBitAssignment (addr);
	case EVMD_COL:
	    return Col.GetBitAssignment (addr);
	default:
	    break;
    }
    return 0;
}

static char evAddrChars[] = {
        EVMD_ADDRESS_FIELD_ATTR,
        EVMD_SADDRESS_FIELD_ATTR,
        EVMD_BANK_FIELD_ATTR
};
 
int EVMD_AddressTransform::
GetAvaliableBits (EVMD_BitIdentifier *bits, int nbits) const
{
    int ret = 0;
    const EV_MemoryDescriptor *parent = GetParent ();
    if (parent != NULL) {
        for (int bc = 0; bc < EV_DIM (evAddrChars); bc++) {
            const EVMD_BusDescriptor *Bus = parent -> BusDescriptor (evAddrChars[bc]);
            if (Bus != NULL) {
                int bsize = Bus -> BusSize ();
                if (bsize > 0) {
                    for (int ii = 0; ii < bsize; ii++) {
                        bits[ret].FieldAttribute (evAddrChars[bc]);
                        bits[ret].BitNumber (ii);
                        ret++;
                        if (ret >= nbits)
                            break;
                    }
                }
            }
        }
	const EVMD_DataAddress &DA = parent -> GetDataAddress ();
	int bsize = DA.GetNumDataAddress ();
	if (bsize > 0) {
            for (int ii = 0; ii < bsize; ii++) {
                 bits[ret].FieldAttribute (EVMD_DATA_ADDR_FIELD);
                 bits[ret].BitNumber (ii);
                 ret++;
                 if (ret >= nbits)
                     break;
            }
	}
	else {
            const EVMD_BusDescriptor *Bus = parent -> BusDescriptor (EVMD_OUTPUT_FIELD_ATTR);
            if (Bus != NULL) {
                bsize = Bus -> BusSize ();
    		int Dbits = 0;
    		int ii = 0;
    		for ( ii = 0; ii < EVMD_MAX_DATA_BIT; ii++)
        	   if ((1 << ii) >= bsize)
            	  	break;
    		Dbits = ii;
		for (ii = 0; ii < Dbits; ii++) {
                    bits[ret].FieldAttribute (EVMD_DATA_ADDR_FIELD);
                    bits[ret].BitNumber (ii);
                    ret++;
                    if (ret >= nbits)
                     	break;
		}
	    }
	}
    }
    return ret;
}

boolean EVMD_AddressTransform::
SetTopologyTerm (EVMD_ROWCOL_TYPE type, int addr, const char *str)
{
    switch (type) {
	case EVMD_ROW:
	    return Row.SetTopologyTerm (addr, str);
	case EVMD_COL:
	    return Col.SetTopologyTerm (addr, str);
	default:
	    break;
    }
    return FALSE;
}

const char *EVMD_AddressTransform::
GetTopologyTerm (EVMD_ROWCOL_TYPE type, int addr) const
{
    switch (type) {
	case EVMD_ROW:
	    return Row.GetTopologyTerm (addr);
	case EVMD_COL:
	    return Col.GetTopologyTerm (addr);
	default:
	    break;
    }
    return NULL;
}

const char *EVMD_AddressTransform::
GetAddrBitName (EVMD_ROWCOL_TYPE type, int addr) const
{
    static char buff[32];
    int num_DB = GetNumAddress (type);
    if ((addr >= 0) && (addr < num_DB)) {
	sprintf (buff, "%cA%d", (type == EVMD_COL) ? 'C' : 'R', addr);
	return buff;
    }
    return "";
}

void EVMD_AddressTransform::
DebugDump (FILE *fout, unsigned int indent, const char *) const
{
    if ((fout != NULL) && (this != NULL)) {
	Row.DebugDump (fout, indent);
	Col.DebugDump (fout, indent);
    }
}

/* ***************************************************************************** */
/* EVM_SolutionResults */

EVM_SolutionResults::
EVM_SolutionResults () : SectorHandle (-1), RepairHandle (-1), TopLeft (), Sector (), Repair ()
{
    Zap ();
}

EVM_SolutionResults::
EVM_SolutionResults (const EVM_SolutionResults &other) : SectorHandle (other.SectorHandle),
			RepairHandle (other.RepairHandle), TopLeft (other.TopLeft),
			Sector (other.Sector), Repair (other.Repair), DisplayOut (other.DisplayOut),
			DisplayRef (other.DisplayRef)
{
}

EVM_SolutionResults::
~EVM_SolutionResults ()
{
    Zap ();
}

void EVM_SolutionResults::
Zap ()
{
    SectorHandle = RepairHandle = -1;
    DisplayOut = EVM_BothPoints;
    DisplayRef = EVM_LocalCoord;
    TopLeft.Reset ();
    Sector.Init ();
    Repair.Init ();
}

EVM_SolutionResults &EVM_SolutionResults::
operator = (const EVM_SolutionResults &other)
{
    SectorHandle = other.SectorHandle;
    RepairHandle = other.RepairHandle;
    DisplayOut = other.DisplayOut;
    DisplayRef = other.DisplayRef;
    TopLeft = other.TopLeft;
    Sector = other.Sector;
    Repair = other.Repair;
    return *this;
}

 


/* ***************************************************************************** */
/* EVM_SolutionArray */

EVM_SolutionArray::
EVM_SolutionArray () : Arr (BASE_SHMINFO)
{
}

EVM_SolutionArray::
EVM_SolutionArray (const EVM_SolutionArray &other) : Arr (other.Arr, BASE_SHMINFO)
{
}

EVM_SolutionArray::
~EVM_SolutionArray ()
{
}

EVM_SolutionArray &EVM_SolutionArray::
operator = (const EVM_SolutionArray &other)
{
    Arr = other.Arr;
    return *this;
}

#define EVM_SolutionSize	(sizeof (EVM_SolutionResults) / sizeof (int))

EVM_SolutionResults &EVM_SolutionArray::
operator [] (int which)
{
    if (which >= 0) {
    	Arr.PreSize ((which * EVM_SolutionSize) + (EVM_SolutionSize - 1));
    	return ((EVM_SolutionResults *) Arr.GetArray ())[which];
    }
static EVM_SolutionResults temp;
    return temp;
}

const EVM_SolutionResults &EVM_SolutionArray::
operator [] (int which) const
{
    if ((which >= 0) && (which < (Arr.GetSize () / EVM_SolutionSize)))
    	return ((const EVM_SolutionResults *) ((EVM_SolutionArray *) this) -> Arr.GetArray ())[which];
static EVM_SolutionResults temp;
    return temp;
}







/**************************************************************************
			EVMD_Topology::EVMD_Topology
 *************************************************************************/
EVMD_Topology::
EVMD_Topology (EVMD_BusDescriptor *parent) :
	parent_ptr (*parent), data_depth (0), data_type (EVMD_unsigned_integer), data_radix (EVMD_1),
	data_scrambler (BASE_SHARED_SHMINFO, 0, 128, 1 << EVMD_MAX_ADDRESS_BIT),
	expression_ids (BASE_SHARED_SHMINFO, 0, 128, 0), status (EVMD_UpToDate), 
	reload_id (-1), loader_mode (EVw_WLM_GEN_REC), file_path (), file_name ()
{
	TR_DEBUG0 (APG_SELECT, BIT_0, 0, "Enter EVMD_Topology constructor.\n");
	Reset1To1Map ();
}

EVMD_Topology::
EVMD_Topology (const EVMD_Topology &other, EVMD_BusDescriptor *parent) :
	parent_ptr (*parent), data_depth (other.data_depth), data_type (other.data_type), 
	data_radix (other.data_radix),
	data_scrambler (other.data_scrambler, BASE_SHARED_SHMINFO), 
	expression_ids (other.expression_ids, BASE_SHARED_SHMINFO),
	file_path(other.file_path, BASE_SHARED_SHMINFO), 
	file_name(other.file_name, BASE_SHARED_SHMINFO),
	status ((EVMD_Status) (other.status | EVMD_NeedsResolve)), 
	reload_id (-1), loader_mode (EVw_WLM_GEN_REC) 
{
}

EVMD_Topology::
~EVMD_Topology ()
{
#if defined(PHASE_EXEC_LIB)
#if NEEDS_MOVED_TO_XS_DRIVER
	/*
	 * Clear out stored state ids hold up by this object.
	 */
	EVMD_BusDescriptor *parent = GetParent ();
	if (parent != NULL) {
		ev_load_aps_topology (reload_id, EVw_WLM_DELETE, NULL, 0, NULL, 0);
	}
#endif
#endif
}

/**************************************************************************
			EVMD_Topology::GetParent
 *************************************************************************/
EVMD_BusDescriptor *
EVMD_Topology::
GetParent ()
{
	return  parent_ptr.dref ();
}

/**************************************************************************
			EVMD_Topology::DataDepth
	The depth of the scramble ram, ie. width of the bus.
 *************************************************************************/
unsigned32 
EVMD_Topology::
DataDepth () const
{ 
	TR_DEBUG1 (APG_SELECT, BIT_0, 0, "EVMD_Topology:: Get data_depth = %d\n", data_depth);
	return data_depth; 
}

void
EVMD_Topology::
DataDepth (unsigned32 depth)
{ 
	if (depth > data_depth) {
		SetStatus (EVMD_NeedsResolve);
		SetLoaderStatus (EVw_WLM_DELETE);
	}
	data_depth = depth; 
	TR_DEBUG1 (APG_SELECT, BIT_0, 0, "EVMD_Topology:: Set data_depth = %d\n", data_depth);
}

/**************************************************************************
			EVMD_Topology::DataType
 *************************************************************************/

/**************************************************************************
                        EVMD_Topology FilesSettings
 *************************************************************************/
void 
EVMD_Topology::
SetPathName(const char* pathname) 
{
	if ((pathname != NULL) && (pathname[0] != '\0')) {
		file_path.strcpy(pathname, BASE_SHARED_SHMINFO); 
		SetStatus ((EVMD_Status) (EVMD_TopologyNewFile | EVMD_NeedsResolve));
	}
}

void 
EVMD_Topology::
SetFileName(const char* filename) 
{
	if ((filename != NULL) && (filename[0] != '\0')) {
		file_name.strcpy(filename, BASE_SHARED_SHMINFO); 
		SetStatus ((EVMD_Status) (EVMD_TopologyNewFile | EVMD_NeedsResolve));
	}
}


boolean
EVMD_Topology::
SetDataFromFile ()
{
        FILE *fp=NULL;
 	char s[1024];
	char *token = NULL;	

	char *path = file_path.dref ();
	char *file = file_name.dref ();
	if ((path == NULL) || (file == NULL)) {
		return FALSE;
	}

        TR_DEBUG2 (APG_SELECT, BIT_0, 0, "EVMD_Topology:: Load topology file %s/%s\n", path, file);
	char *topfile = new char[strlen(path) + strlen(file) + 20];
        sprintf(topfile, "%s/%s", EV_NS(path), EV_NS(file));

	if ((fp = fopen(topfile, "r")) == NULL) {
                EV_WARNING1 (0, "Unable to open file %s to load topology data.\n", topfile);
                return FALSE;
        }

	int index = 0;
	char *p = NULL;
	boolean first_token = TRUE;
	int line_no = 0;
    char* l;
	while (fgets(s, 1024, fp) !=  NULL) {
		token = strtok_r(s, "\t \n", &l);
		while (token != NULL) {
			if (first_token) {
				int depth = atoi (token);
				data_scrambler[depth];		// Presize array;
				first_token = FALSE;
			} else {
				int num = 0;
				p = token;	
				while (*p != '\0') {
					if (isdigit(*p) == FALSE) {
						EV_WARNING1 (0, "All data have to be number, line number %d contains a non-integer. All data are reset back to 1 to 1 mapping.\n", *p);
						Reset1To1Map ();
						fclose(fp);
						delete [] topfile;
						return TRUE;
					}
					num = num * 10 + *p - '0';
					p++;
				}
				data_scrambler[index++] = num;			
			}
			token = strtok_r(NULL, "\t \n", &l);
		}
		line_no++;
	}
	if (index <  data_depth) {
		EV_WARNING3 (0, "All %d data in file %s has been exhausted. Topological scrambler ram will be padded to the new size of %d with 1 to 1 mapping", index, topfile, data_depth);
		Make1To1Map (index, data_depth);
	}
        SetStatus (EVMD_NeedsResolve);
        SetLoaderStatus (EVw_WLM_DELETE);

	fclose(fp);
	delete [] topfile;
	return TRUE;
}
	
/**************************************************************************
			EVMD_Topology::Reset1To1Map
	This is the default setup after a system reset.
 *************************************************************************/
void
EVMD_Topology::
Reset1To1Map ()
{
        int size = data_scrambler.GetSize();
	int reset_depth = (size > data_depth) ? size : data_depth;
	data_scrambler[reset_depth];
	int *arr = data_scrambler.GetArray ();
	for (int ii = 0; ii < reset_depth; ii++) {
		arr[ii] = ii;
	}
	TR_DEBUG0 (APG_SELECT, BIT_0, 0, "EVMD_Topology :: Reset Data scrambler memory to 1 to 1 mapping.\n");
	SetStatus (EVMD_NeedsResolve);
	SetLoaderStatus (EVw_WLM_DELETE);
}

/**************************************************************************
                        EVMD_Topology::Make1To1Map
        This routine is used to make one to one mapping for specific 
        locations of the scrambler array.
 *************************************************************************/
void
EVMD_Topology::
Make1To1Map (int start, int end)
{
	data_scrambler[end];
	int *arr = data_scrambler.GetArray ();
        for (int ii = start; ii < end; ii++) {
                arr[ii] = ii;
        }
	TR_DEBUG2 (APG_SELECT, BIT_0, 0, 
		"EVMD_Topology :: Reset Data Scrambler memory from %d to %d to become 1 to 1 mapping.\n", start, end);
        SetStatus (EVMD_NeedsResolve);
        SetLoaderStatus (EVw_WLM_DELETE);
}


/**************************************************************************
			EVMD_Topology::operator ==
 *************************************************************************/
boolean
EVMD_Topology::
operator == (const EVMD_Topology &other) const
{
	if ((data_depth == other.data_depth) &&
		(data_type == other.data_type) &&
		(data_radix == other.data_radix) &&
		(data_scrambler == other.data_scrambler) &&
		(expression_ids == other.expression_ids)) {
		return TRUE;
	}

	return FALSE;
}

/**************************************************************************
			EVMD_Topology::operator =
 *************************************************************************/
EVMD_Topology &
EVMD_Topology::
operator = (const EVMD_Topology &other)
{
	data_depth = other.data_depth;
	data_type = other.data_type;
	data_radix = other.data_radix;
	data_scrambler = other.data_scrambler;
	expression_ids = other.expression_ids;
	status = (EVMD_Status) (other.status | EVMD_NeedsResolve);
	reload_id = -1;
	loader_mode = EVw_WLM_GEN_REC;

	return *this;
}

/**************************************************************************
                        EVMD_Topology::Status
 *************************************************************************/
void 
EVMD_Topology::
SetStatus (EVMD_Status new_status)
{
	status = (EVMD_Status) (status | new_status);
        ((GetParent())->GetParent())->SetStatus (new_status);
}

void 
EVMD_Topology::
ResetStatus (EVMD_Status new_status)
{
	status = (EVMD_Status) (status & ~new_status);
}

EVMD_Status 
EVMD_Topology::
GetStatus () const
{
	return status;
}

/**************************************************************************
                        EVMD_Topology::LoaderStatus
 *************************************************************************/
void 
EVMD_Topology::
SetLoaderStatus (int32 mode)
{
	loader_mode |= mode;
}


void    
EVMD_Topology::
DebugDump(FILE *fout, int indent) const
{
        fprintf (fout, "%sData Depth = %d.\n", EV_NS(BaseSymbol::Indent (indent)), data_depth);
	fprintf (fout, "%sData Type = %d, Data Radix = %d, Reload ID = %d\n", 
			EV_NS(BaseSymbol::Indent (indent)), data_type, data_radix,  reload_id);
	int size= 0;
	if (data_depth > 10) {
		size = 10;
	} else {
		size = data_depth;
	}
	int *data = data_scrambler.GetArray();
	if (size > 0) {
		fprintf (fout, "%sData = %d ", EV_NS(BaseSymbol::Indent (indent)), *data);
		data++;
		for (int index = 1; index < size; index++) {
			fprintf (fout,  "%d " , *data);
			data++;
		}
	}
	fprintf (fout, "%sStatus = %d\n", EV_NS(BaseSymbol::Indent (indent)), status);
	
}

#if defined(PHASE_EXEC_LIB)
/**************************************************************************
                        EVMD_Topology::ExecPrep
	Double check the topology is for an address.
 *************************************************************************/
boolean
EVMD_Topology::
ExecPrep()
{
	if ((GetStatus () & EVMD_NeedsResolve) != EVMD_NeedsResolve) {
		return TRUE;
	}

	TR_DEBUG0 (APG_SELECT, BIT_0, 0, "EVMD_Topology :: Start ExecPrep\n"); 
	EVMD_BusDescriptor * bus_desc = GetParent ();
	if (bus_desc == NULL) {
		return FALSE;
	}

	EVMD_BusType bus_type = bus_desc -> ResolvedBusType ();
	if (!(bus_type & EVMD_AddressMask)) {
		return FALSE;
	}

	if ((GetStatus () & EVMD_TopologyNewFile) == EVMD_TopologyNewFile) {
		if (!SetDataFromFile ()) {
			return FALSE;
		}
	} else {
		int topo_init_size = data_scrambler.LargestDefined () + 1;
		if (topo_init_size < data_depth) {
			Make1To1Map (topo_init_size, data_depth);
		}
	}
	
	ResetStatus ((EVMD_Status) (EVMD_ResolvedAddressMask | EVMD_NeedsResolve | EVMD_TopologyNewFile));
	SetStatus ((EVMD_Status)bus_type);
	TR_DEBUG0 (APG_SELECT, BIT_0, 0, "EVMD_Topology :: Exit ExecPrep\n"); 
	return TRUE;
}

#endif // defined(PHASE_EXEC_LIB)


/* ***************************************************************************** */

EVMD_BitIdentifier::
EVMD_BitIdentifier (char attr, const char *bit)
{ 
    I.field_attribute = attr;
    BitNumber (bit);
}

EVMD_BitIdentifier::
EVMD_BitIdentifier (const EVMD_BitIdentifier &other)
{
    memset (str, char (0), sizeof (str));
    word = other.word;
}

EVMD_BitIdentifier::
EVMD_BitIdentifier (int xx)
{
    memset (str, char (0), sizeof (str));
    word = xx;
}

EVMD_BitIdentifier::
~EVMD_BitIdentifier () 
{
}

EVMD_BitIdentifier::
operator int () const
{
    return word;
}

EVMD_BitIdentifier &EVMD_BitIdentifier::
operator = (const EVMD_BitIdentifier &other)
{
    word = other.word;
    return *this;
}

/**************************************************************************
			EVMD_BitIdentifier::FieldAttribute
	Setting and getting the field attribute field.
 *************************************************************************/
char 
EVMD_BitIdentifier::
FieldAttribute () const
{ 
    if (((I.field_attribute >= EVMD_BASE_FIELD_ATTR) && (I.field_attribute <= EVMD_LAST_FIELD_ATTR)) ||
	((I.field_attribute >= EVMD_DATA_ADDR_FIELD) && (I.field_attribute <= EVMD_COL_ADDR_FIELD)))
	return I.field_attribute;
    return EVMD_NULL;
}

void 
EVMD_BitIdentifier::
FieldAttribute (char attr)
{ 
	I.field_attribute = toupper(attr); 
}

/**************************************************************************
			EVMD_BitIdentifier::BitNumber
	Setting and getting the bit number.
 *************************************************************************/
int32 
EVMD_BitIdentifier::
BitNumber () const
{
     if(I.bit_number[2] == '\0') {
 	if (I.bit_number[1] == '\0') {
		if (I.bit_number[0] == '\0')
			return -1;
		return (I.bit_number[0] - '0');
	}
	return (((I.bit_number[0] - '0') * 10) + (I.bit_number[1] - '0'));
     }
     return (((I.bit_number[0] - '0') * 100) + ((I.bit_number[1] - '0') * 10) + (I.bit_number[2] - '0'));
}

void 
EVMD_BitIdentifier::
BitNumber (const char *bit)
{  
    memset (I.bit_number, char (0), sizeof (I.bit_number));
    if (bit != NULL) {
	if ((bit[0] >= '0') && (bit[0] <= '9')) {
	    if ((bit[1] >= '0') && (bit[1] <= '9')) {
		if ((bit[2] >= '0') && (bit[2] <= '9'))
		    I.bit_number[2] = bit[2];
		I.bit_number[1] = bit[1];
	    }
	    I.bit_number[0] = bit[0];
	}
    }
}

boolean
EVMD_BitIdentifier::
BitNumber (int bit_num)
{
	memset (I.bit_number, char (0), sizeof (I.bit_number));
	if ((bit_num < 0) || (bit_num > EVMD_MAX_OUTPUT_BIT)) {
		return FALSE;
	}
	if (bit_num < 10)
		I.bit_number[0] = char ('0' + bit_num);
	else if (bit_num < 100){
		I.bit_number[0] = char ('0' + (bit_num / 10)); 
		I.bit_number[1] = char ('0' + (bit_num % 10));
	}
	else {
	        int temp_num = bit_num / 10;
		I.bit_number[0] = char ('0' + (temp_num / 10));
		I.bit_number[1] = char ('0' + (temp_num % 10));
		I.bit_number[2] = char ('0' + (bit_num % 10));
	}
	return TRUE;
}


/* ***************************************************************************** */

static struct evMD_AddrNameLookup {
	const char *Str;
	char FieldAttr;
} evMD_AddressNames[] = {
    {	EVMD_DATA_ADDR_STR,	EVMD_DATA_ADDR_FIELD },
    {	EVMD_ROW_ADDR_STR,	EVMD_ROW_ADDR_FIELD },
    {	EVMD_COL_ADDR_STR,	EVMD_COL_ADDR_FIELD }
};
	
/**************************************************************************
                        EVMD_BitIdentifier::SetBitIdentifier
 *************************************************************************/

boolean EVMD_BitIdentifier::
SetBitIdentifier(char *s, EV_MemoryDescriptor *mdes)
{
	if (s == NULL) {
//		I.field_attribute = (char)0x0F;
//		I.bit_number[0] = I.bit_number[1] = I.bit_number[2] = (char)0x0F;
		word = 0;
	}
	else {	
		/* strip write space */
		/* doing what Val refuse to do, sigh!!! */
		while (((*s == ' ') || (*s == '\t')) && (*s != '\0')) {
			s++;
		}
		if (*s == '\0') {
			return FALSE;
		}
		*s = toupper(*s);
		if (mdes == NULL) {
			if (!Valid (*s)) {
				EV_WARNING1 (0, "%c is not legal field character.\n", *s);       
				return FALSE;
			}
		}
		else {
			if (mdes->UsedFieldChar(*s) == FALSE) {
				if (isalpha (s[1]) == FALSE) {
					EV_WARNING1 (0, "%c is not legal field character.\n", *s);
					return FALSE;
				}
			}
		}

		if (strlen(s) <= 1) {
			EV_WARNING1 (0, "%s is not a legal string for bit set.\n", s);
			return FALSE;
		}

		char tmp_f_att = ' ';

		if (isalpha (s[1])) {		/* check for address string */
		    s[1] = toupper(s[1]);
		    for (int ii = 0; ii < EV_DIM (evMD_AddressNames); ii++) {
			if (strncmp (s, evMD_AddressNames[ii].Str, 2) == 0) {
			    tmp_f_att = evMD_AddressNames[ii].FieldAttr;
			    s += 2;
			    break;
			}
		    }
		    if (ValidAddrField (tmp_f_att) == FALSE) {
//			EV_WARNING1 (0, "%s is not a legal address string for bit set.\n", s);
			return FALSE;
		    }
		}
		else {
		 	tmp_f_att = *s;
			s++;
		}

		char tmp_b_num[12];

		int length = 0;
		int number = 0;
		while ((*s != '\0') && (length < 3)) {
			if ((*s < '0') || (*s > '9')) {
				return FALSE;
			}
			tmp_b_num[length] = *s;
			number = number * 10 + (*s) - '0';
			length++; s++;
		}
		if ((mdes != NULL) && ValidField (tmp_f_att)) {
			int size = mdes->BusSizeOfFieldChar(tmp_f_att);
			if (number >= size) {
				EV_WARNING2 (0, 
					"The bus size for Field character %c is %d, your number is too big.", 
					tmp_f_att, size);
				return FALSE;
			}
		}
		tmp_b_num[length] = '\0';
		I.field_attribute = tmp_f_att;
		strcpy(I.bit_number, tmp_b_num);
		TR_DEBUG2 (APG_SELECT, BIT_1, 0, 
				"EVMD_BitIdentifier:: Set field_attribute = %c, bit_number = %s\n",
				I.field_attribute, I.bit_number);
	}
	return TRUE;
}

/**************************************************************************
                        EVMD_BitIdentifier::GetBitIdentifier
 *************************************************************************/

char * EVMD_BitIdentifier::
GetBitIdentifier () const
{
    static char buff[sizeof (EVMD_BitIdentifier) * 2];
    if (ValidField (I.field_attribute)) {
	strcpy (buff, ((EVMD_BitIdentifier *) this) -> str);
	return buff;
    }
    if (ValidAddrField (I.field_attribute)) {
	strcpy (buff, evMD_AddressNames[I.field_attribute - EVMD_DATA_ADDR_FIELD].Str);
	strcat (buff, I.bit_number);
	return buff;
    }
    return NULL;
}
	
/**************************************************************************
			EVMD_BitIdentifier::Valid
 *************************************************************************/
boolean EVMD_BitIdentifier:: 
Valid ()
{
    return Valid (I.field_attribute);
}

boolean EVMD_BitIdentifier::
ValidField (char FA)
{
    return ((FA >= EVMD_BASE_FIELD_ATTR) && (FA <= EVMD_LAST_FIELD_ATTR)) ? TRUE : FALSE;
}
     
boolean EVMD_BitIdentifier::
ValidAddrField (char FA)
{
    return ((FA >= EVMD_DATA_ADDR_FIELD) && (FA <= EVMD_COL_ADDR_FIELD)) ? TRUE : FALSE;
}

boolean EVMD_BitIdentifier::
Valid (char FA)
{
    return (((FA >= EVMD_BASE_FIELD_ATTR) && (FA <= EVMD_LAST_FIELD_ATTR)) ||
		((FA >= EVMD_DATA_ADDR_FIELD) && (FA <= EVMD_COL_ADDR_FIELD))) ? TRUE : FALSE;
}

void EVMD_BitIdentifier::
DebugDump (FILE *fout, int indent) const
{
	fprintf (fout, "%sField Character = %c, Bit Number = %s\n", 
			EV_NS(BaseSymbol::Indent (indent)), I.field_attribute, EV_NS(I.bit_number));
}



/**************************************************************************
			EVMD_BusDescriptor::EVMD_BusDescriptor
 *************************************************************************/
EVMD_BusDescriptor::
EVMD_BusDescriptor (BaseSymbol *parent) :
	parent_ptr (*parent), bus_type (EVMD_Data), bus_size (0), 
	list_of_pins (BASE_SHARED_SHMINFO, 8, 8), topology_def (this),
	field_attribute (EVMD_NULL), status (EVMD_UpToDate), scrambler_terms ()
{
	TR_DEBUG0 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: Invoke constructor.\n");
	pin_group.Allocate();
}

EVMD_BusDescriptor::
EVMD_BusDescriptor (const EVMD_BusDescriptor &other, BaseSymbol *parent) :
	parent_ptr (*parent), bus_type (other.bus_type), 
	bus_size (other.bus_size), pin_group (other.pin_group),
	list_of_pins(BASE_SHARED_SHMINFO, other.list_of_pins), 
	topology_def (other.topology_def, this), field_attribute (other.field_attribute), 
	status ((EVMD_Status) (other.status | EVMD_NeedsResolve)),
	scrambler_terms (other.scrambler_terms)
{
}

EVMD_BusDescriptor::
~EVMD_BusDescriptor ()
{
	pin_group.Deallocate();
}


void 
EVMD_BusDescriptor::
BusType (EVMD_BusType type)
{ 
	SetStatus (EVMD_NeedsResolve);
	bus_type = type; 
	TR_DEBUG1 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: Set bus_type = %x\n", bus_type);
}

/**************************************************************************
                        EVMD_BusDescriptor::BusTypeString
        Return the string format bus type of the bus descriptor object. 
	Bus type can be one of Address(Primary and Secondary), Data, 
	and Control.
 *************************************************************************/
const char *
EVMD_BusDescriptor::
BusTypeString() const
{
	unsigned int i= 0;
	unsigned int bit_field = 0x01;
	
	for (i = 0; i < NUMBER_OF_TYPE - 1; i++) {
		if (bus_type & bit_field) {
			return EVMD_BusTypeName[i+1];
		}
		bit_field <<= 1;
	}
	return EVMD_BusTypeName[0];
}


/**************************************************************************
			EVMD_BusDescriptor::BusSize
	Number of bits in a bus.
 *************************************************************************/
unsigned32 
EVMD_BusDescriptor::
BusSize () const
{ 
	TR_DEBUG1 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: Get bus_size = %d\n", bus_size);
	return bus_size; 
}

void 
EVMD_BusDescriptor::
BusSize (unsigned32 size)
{ 
	SetStatus (EVMD_NeedsResolve);
	if (bus_size > size) {
		for (int index = size; index < bus_size; index++) 
			SetPinList(index, EV_Pgid(-1));
	}
	bus_size = size; 
	EV_MemoryDescriptor *Ptr =  parent_ptr.dref ();
	if (Ptr != NULL)
		Ptr -> UpdateTotalFails ();
	TR_DEBUG1 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: Set bus_size = %d\n", bus_size);
}

/**************************************************************************
			EVMD_BusDescriptor::GetPinListSize  	           
 *************************************************************************/
int32
EVMD_BusDescriptor::
GetPinListSize() const
{
	return list_of_pins.LargestDefined ();
}

/**************************************************************************
			EVMD_BusDescriptor::GetPinList           
 *************************************************************************/
EV_Pgid 
EVMD_BusDescriptor::
GetPinList(int index) const
{
	if ((index < 0) || (index > list_of_pins.LargestDefined ())) {
		return EV_Pgid::NIL;
	}
	EVO_Pin *pin_info = (EVO_Pin *)(list_of_pins[index].dref());
	if (pin_info == NULL) {
		return EV_Pgid::NIL;
	}
	EV_Pgid pgid = pin_info -> GetPinNumber();
	TR_DEBUG2 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: list_of_pins[%d] = %s\n", index, 
		pgid.GetName());
	return pgid;
}

const char *
EVMD_BusDescriptor::
GetPinListStr(int index) const
{
	if ((index < 0) || (index > list_of_pins.LargestDefined ())) {
		return NULL;
	}
	EVO_Pin *pin_info = (EVO_Pin *)(list_of_pins[index].dref());
	if (pin_info == NULL) {
		return NULL;
	}
	EV_Pgid pgid = pin_info -> GetPinNumber();
	TR_DEBUG2 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: list_of_pins[%d] = %s\n", index,
                pgid.GetName());
	return pgid.GetName();
}

/**************************************************************************
			EVMD_BusDescriptor::ResetPinList
 *************************************************************************/
void
EVMD_BusDescriptor::
ResetPinList(int index)
{
	SetStatus (EVMD_NeedsResolve);
	EVO_Pin *pin_info = (EVO_Pin *)(list_of_pins[index].dref());
	if (pin_info != NULL) {
		EV_Pgid old_pgid = pin_info -> GetPinNumber();
		if (old_pgid != EV_Pgid::NIL) {
			EV_MemoryDescriptor *mem = GetParent ();
			tr_assert (mem != NULL);
			char *assignment = NULL;
			if (field_attribute != EVMD_OUTPUT_FIELD_ATTR) {
			        int channel = -1;
				evChannelIterator Iter(old_pgid, TRUE, &EV_CURTP -> GetActiveSites ());
				while ((channel = Iter.Next ()) != TR_NULL_PIN) {
				  if ((channel >= 0) && (channel < EV_MAX_POSSIBLE_TESTER_PINS)) {
				    mem -> ClearApsVarsPin(channel);
				  }
				}
			} else {
				assignment = mem -> FlmAssignment ();
				int channel = -1;
				evChannelIterator Iter(old_pgid, TRUE, &EV_CURTP -> GetActiveSites ());
				while ((channel = Iter.Next ()) != TR_NULL_PIN) {
				  if ((channel >= 0) && (channel < EV_MAX_POSSIBLE_TESTER_PINS)) {
					    assignment[channel] = EVMD_NULL;
				  }
				}
			}
		}
	}
}

/* ***************************************************************************** */

void EVMD_BusDescriptor::
UpdatePinList ()
{
	pin_group.Clear ();
	int num = list_of_pins.LargestDefined () + 1;
	for (int ii = 0; ii < num; ii++) {
	    EVO_Pin *pin_info = (EVO_Pin *) list_of_pins[ii].dref ();
	    if (pin_info != NULL) {
		EV_Pgid temp = pin_info -> GetPinNumber ();
		if (temp.Valid ())
		    pin_group += temp;
	    }
	}
}

/**************************************************************************
			EVMD_BusDescriptor::SetPinList
 *************************************************************************/
boolean
EVMD_BusDescriptor::
SetPinList(int index, EV_Pgid pgid)
{
	if ((index < 0) || (index >= bus_size)) {
		return FALSE;
	}
	if (pgid == EV_Pgid(-1)) {
		ResetPinList (index);
		list_of_pins[index].SetNull(); 
		return TRUE;
	}
	if (pgid.NumPins() != 1) {
		return FALSE;
	}
	SetStatus (EVMD_NeedsResolve);
	ResetPinList (index);
	EVO_Pin *pin_info = pgid.GetEVO_Pin();
	if (pin_info == NULL) {
		return FALSE;
	}

        list_of_pins[index] = *pin_info;
	UpdatePinList ();
	if (pin_info  -> GetPinNumber() == -1) {
		return FALSE;
	}

	TR_DEBUG2 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: Set list_of_pins[%d] = %s\n", index, pgid.GetName());
	return TRUE;
}

boolean 
EVMD_BusDescriptor::
SetPinList(int index, const char *pin_name) 
{
	if ((index < 0) || (index >= bus_size)) {
                return FALSE;
	}
	SetStatus (EVMD_NeedsResolve);
	EVO_Pin *pin_info = (EVO_Pin *)TR_FindSymbol(pin_name, EV_PIN);
	if (pin_info == NULL) {
		return FALSE;
	}
	ResetPinList (index);
	list_of_pins[index] = *pin_info;
	if (pin_info  -> GetPinNumber() == -1) {
		return FALSE;
	}
	EV_Pgid pgid = pin_info -> GetPinNumber();
	if (pgid == EV_Pgid::NIL) {
		return FALSE;
	}

	UpdatePinList ();
	TR_DEBUG2 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: Set list_of_pins[%d] = %s\n", index, pin_name);
	return TRUE;
}

/* ***************************************************************************** */

const char *EVMD_BusDescriptor::
GetScramblerTerm (int index) const
{
    if ((index >= 0) && (index < bus_size)) {
       const EVM_ScrambleTerm *SC = scrambler_terms[index].dref ();
       if ((SC != NULL) && (SC->Valid()))
	  return SC -> GetString ();
    }
    
    return NULL;
}

boolean EVMD_BusDescriptor::
SetScramblerTerm (int index, const char *str)
{
    const EV_MemoryDescriptor *Desc = GetParent ();
    if ((index >= 0) && (index < bus_size) && (Desc != NULL)) {
      EVM_ScrambleTerm *SC = scrambler_terms[index].dref ();
      if (SC == NULL) {
	SC = new(BASE_SHARED_SHMINFO) EVM_ScrambleTerm ();
	scrambler_terms[index] = *SC;
      }

      boolean ret = SC -> Change (str, *Desc);
      SetStatus (EVMD_NeedsResolve);
      return ret;
    }
    return FALSE;
}

	
/**************************************************************************
			EVMD_BusDescriptor::Topology
	This is an optional object that controls the content of the 
	scrambler RAM for the X and Y address buses.
 *************************************************************************/

EVMD_Topology &
EVMD_BusDescriptor::
Topology ()
{ 
	return topology_def; 
}


/**************************************************************************
			EVMD_BusDescriptor::FieldAttribute
 *************************************************************************/
char 
EVMD_BusDescriptor::
FieldAttribute () const
{ 
	TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
			"EVMD_BusDescriptor:: Get field_attribute = %c\n", field_attribute);
	return field_attribute; 
}

boolean 
EVMD_BusDescriptor::
FieldAttribute (char attr)
{ 
	EV_MemoryDescriptor *md = GetParent();
	attr = toupper(attr);
	if (md->UsedFieldChar(attr) == FALSE) {
		field_attribute = attr; 
		TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
			"EVMD_BusDescriptor:: Set field_attribute = %c\n", field_attribute);
		return TRUE;
	} else {
		return FALSE;
	}
}

/**************************************************************************
			EVMD_BusDescriptor::ResolvedBusType
	Query the bus type of this bus descriptor object. The resolved
	bus type is obtained from the apg pattern lv object which 
	determine the bus type of a field attribute through parsing
	of the apg micro instructions. The resolved bus type take
	precedence over the bus type entered by the user to the
	bus descriptor object, in case the two are different.
 *************************************************************************/
EVMD_BusType
EVMD_BusDescriptor::
ResolvedBusType ()
{
	EV_MemoryDescriptor *mem_desc = GetParent ();
	if (mem_desc == NULL) {
		return EVMD_UnknownType;
	}

	return mem_desc -> ResolvedBusType (FieldAttribute ());
}

/**************************************************************************
			EVMD_BusDescriptor::operator =
 *************************************************************************/
EVMD_BusDescriptor &
EVMD_BusDescriptor::
operator = (const EVMD_BusDescriptor &other)
{
	bus_type = other.bus_type;
	bus_size = other.bus_size;
	list_of_pins = other.list_of_pins;
	topology_def = other.topology_def;
	field_attribute = other.field_attribute;
	status = (EVMD_Status) (other.status | EVMD_NeedsResolve);

	return *this;
}

/**************************************************************************
                        EVMD_BusDescriptor::GetPgid
 *************************************************************************/
const EV_Pgid &
EVMD_BusDescriptor::
GetPgid () const
{
	return pin_group;
}

/**************************************************************************
                        EVMD_BusDescriptor::Status
 *************************************************************************/
void 
EVMD_BusDescriptor::
SetStatus (EVMD_Status new_status)
{
	status = (EVMD_Status) (status | new_status);
	(GetParent())->SetStatus (new_status);
}

void 
EVMD_BusDescriptor::
ResetStatus (EVMD_Status new_status)
{
	status = (EVMD_Status) (status & ~new_status);
}

EVMD_Status 
EVMD_BusDescriptor::
GetStatus () const
{
	return status;
}

void
EVMD_BusDescriptor::
DebugDump(FILE *fout, int indent) const
{
        fprintf (fout, "%sBus Type = %x.\n", EV_NS(BaseSymbol::Indent (indent)), bus_type);
	fprintf (fout, "%sField Character = %c, Bus Size = %d\n", EV_NS(BaseSymbol::Indent (indent)), field_attribute, bus_size);
	topology_def.DebugDump(fout, indent+1);
        fprintf( fout, "%sPin List = %s", BaseSymbol::Indent(indent),GetPinListStr(0));
        for( int ii = 1; ii < GetPinListSize(); ++ii )
           fprintf( fout, ", %s", GetPinListStr( ii ));
        fprintf( fout, "\n" );
	fprintf (fout, "%sStatus = %d\n", EV_NS(BaseSymbol::Indent (indent)), status);
}

#if defined(PHASE_EXEC_LIB)
/**************************************************************************
                        EVMD_BusDescriptor::SortTermList()
			Sort the list of given terms.
			Fills empty terms with pin default
 *************************************************************************/
void 
EVMD_BusDescriptor::
SortTermBits(int &num_terms, const int max_terms, const int max_size, int term_bit_array[], const int default_term)
{
  // make sure the caller played nice
  if((num_terms > max_size) || (max_terms > max_size))
    return;

  // search the array for the default term.  If it's present and not the
  // first term then move it to the first term.
  int index = 0;
  for(index=0; index<num_terms; index++) {
    if(term_bit_array[index] == default_term)
      break;
  }
  
  if(index < num_terms) {
    // default_term present
    if(index != 0) {
      // need to move the default_term to the first term
      int temp_index = 0;
      int temp_term = term_bit_array[index];
      for(temp_index=index; temp_index > 0; temp_index--) {
	term_bit_array[temp_index] = term_bit_array[temp_index - 1];
      }
      term_bit_array[temp_index] = temp_term;
    }
  }

  // fill in the remaining required terms with the default term
  int temp_num = num_terms;
  for(index=temp_num; index<max_terms; index++) {
    term_bit_array[index] = default_term;
    num_terms++;
  }
}



/**************************************************************************
                        EVMD_BusDescriptor::GetApsTerms(int pin_num)
			Prepare aps terms..
 *************************************************************************/
unsigned32 
EVMD_BusDescriptor::
GetApsTerms(EV_MemoryDescriptor &mdesc, int pin_index)
{
  if(pin_index < bus_size) { // Lets get the scamble term for this pin
    // get the default bit for this pin
    char buff[10];
    sprintf (buff, "%d", pin_index);
    EVMD_BitIdentifier bit_ident (field_attribute, buff);

    unsigned32 mybit = mdesc.ApsBitSelect (bit_ident);
    
    EVM_ScrambleTerm *term = scrambler_terms[pin_index].dref();
    if((term != NULL) && (term->Valid())) {
      const int MAX_NUM_TERMS = 10;
      const int MAX_TERMS_ALLOWED = 4;
      int term_bit_array[MAX_NUM_TERMS] = {0};
      int num_bits = term->GetTermBits(MAX_NUM_TERMS, term_bit_array);
      
      if(num_bits > 0) {
	// Now do something with the array of bits

	int default_term = mdesc.LookupAddressBitFromTermNum(pin_index, field_attribute);
	SortTermBits(num_bits, MAX_TERMS_ALLOWED, MAX_NUM_TERMS, term_bit_array, default_term);
	if(num_bits > MAX_TERMS_ALLOWED) {
	  char errBuff1[256] = "";
	  char errBuff2[256] = "";
	  char errBuff3[256] = "";
	  sprintf(errBuff1, "Pin %d of Bus %c of MemoryDescriptor %s ", pin_index, field_attribute, EV_NS(mdesc.GetName()));
	  sprintf(errBuff2, "has %d scramble terms and only %d terms are allowed.", num_bits, MAX_TERMS_ALLOWED);
	  sprintf(errBuff3, "The default bit assignment and lookup will be used.");
	  tr_error_handler(ERR_CONTINUE, APG_SELECT, ERR_TR, "ERROR_3_STR", 0,
			   __FILE__, __LINE__, errBuff1, errBuff2, errBuff3);
	  num_bits = 0;
	}
	else {
	  char term_type = 0;
	  unsigned32 term_reg = 0;
	  int ii = 0;
	  for(ii=0; ii<num_bits; ii++) {
	    int bit = mdesc.GetBitNumber(term_bit_array[ii], term_type);
	    // pack the term data
	    char term_bits = 0;
	    switch(term_type) {
	    case EVMD_ADDRESS_FIELD_ATTR: // X
	      term_bits = EVMD_X_ADDR_FIELD;  
	      break;
	    case EVMD_SADDRESS_FIELD_ATTR: // Y
	      term_bits = EVMD_Y_ADDR_FIELD;
	      break;
	    case EVMD_BANK_FIELD_ATTR: // Z
	      term_bits = EVMD_Z_ADDR_FIELD;
	      break;
	    case EVMD_DATA_ADDR_FIELD: // D
	      term_bits = EVMD_D_DATA_FIELD;
	      break;
	    }
	    unsigned32 current_bit = (term_bits | (bit & 0xF));
	    term_reg |= current_bit << (ii * 8);	    
	  }
	  
	  if(ii < MAX_TERMS_ALLOWED) { 
	    // stuff the empty terms with the default bit assignment
	    for( ; ii < MAX_TERMS_ALLOWED; ii++) {
	      term_reg |= mybit << (ii * 8);
	    }
	  }
	  return (int)term_reg;
	}
      }
    }

  // return the default bit assignment if !VX4 or no terms were found
    unsigned32 bits = mybit;

    bits = bits | (bits << 8) | (bits << 16) | (bits << 24);
    return (int)bits;
  }
return 0;
}


/**************************************************************************
                        EVMD_BusDescriptor::GetApsLookup()
			Prepare aps lookup.
 *************************************************************************/
unsigned32 
EVMD_BusDescriptor::
GetApsLookup(int pin_index)
{

  /* 
     need the 1 of 64 format of the term.
     Want to pass the 4 terms(in 1 of 64 format) to MemoryDescriptor and then
     call MemoryDescriptor's evaluate(or something) to get the value.
     Need to do this 16 times to get the truth table.
     */
  EV_MemoryDescriptor *mdesc = GetParent ();
  tr_assert (mdesc != NULL);
  if(pin_index < bus_size) { // Lets get the scamble term for this pin
    EVM_ScrambleTerm *term = scrambler_terms[pin_index].dref();
    unsigned32 result = 0;
    if((term != NULL) && (term->Valid())) {
      const int MAX_NUM_TERMS = 10;
      const int MAX_TERMS_ALLOWED = 4;
      int term_bit_array[MAX_NUM_TERMS] = {0};
      int num_bits = term->GetTermBits(MAX_NUM_TERMS, term_bit_array);
      int default_term = mdesc->LookupAddressBitFromTermNum(pin_index, field_attribute);
      SortTermBits(num_bits, MAX_TERMS_ALLOWED, MAX_NUM_TERMS, term_bit_array, default_term);
      if(num_bits > 0) {
	if(num_bits <= MAX_TERMS_ALLOWED) {
	  // pass the terms to MemoryDescriptor
	  // num_bits should now be the correct number of terms
	  const int max_lookup_size = 1 << num_bits;
	  for(int ii=0; ii<max_lookup_size; ii++) {
	    mdesc->SetRegisterBit(num_bits, term_bit_array, ii);  // set the bits
	    result |= (term->Evaluate(*mdesc) << ii); // get the truth table result
	  }
	  return result;
	}
      }
    }
  }

  // if nothing good happens then return the default setting
  return 0xAAAA;

}
/**************************************************************************
                        EVMD_BusDescriptor::ExecPrep
	Prepare the topology scrambler object if one is present.
 *************************************************************************/
boolean
EVMD_BusDescriptor::
ExecPrep()
{
	if ((GetStatus () & EVMD_NeedsResolve) != EVMD_NeedsResolve) {
		return TRUE;
	}

        unsigned32 max;
        unsigned32 resize;
        char string[64];

	TR_DEBUG0 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: Start ExecPrep.\n");
        switch (bus_type) {
                case EVMD_Address :
                case EVMD_SecondaryAddress :
                                        max = EVMD_MAX_ADDRESS_BIT;
                                        if (bus_size > max) {
                                                resize = max;
					} else {
                                                resize = bus_size;
					}
                                        if (topology_def.DataDepth() != (unsigned32)pow((double)2, (double)resize)) {
                                                topology_def.DataDepth((unsigned32)pow((double) 2,(double)resize));
					}
                                        SetStatus (EVMD_TopologyUsed);
					strcpy(string, "Address");
                                        break;
		case EVMD_Bank :
					max = EVMD_MAX_BANK_BIT;
                                        if (bus_size > max) {
                                                resize = max;
					} else {
                                                resize = bus_size;
					}
					strcpy(string, "Bank");
					break;
                case EVMD_Data :        
                case EVMD_Expected :        
                case EVMD_FData :        
                case EVMD_GData :        
					max = EVMD_MAX_DATA_BIT;
                                        topology_def.DataDepth (0);
					strcpy (string, "Data");
                                        break;
                case EVMD_Output :        
					max = EVMD_MAX_OUTPUT_BIT;
					break;
                default :               
					max = EVMD_MAX_DATA_BIT;
					break;
        }
        if (bus_size > max) {
                EV_WARNING3 (0, "The maximum bus size for bus \"%c\" (%s Bus) is %d.\n", 
				FieldAttribute(), string, max);
		return FALSE;
        }

	EV_MemoryDescriptor *mem = GetParent ();
	tr_assert (mem != NULL);
	char *assignment = NULL;
	int num_of_pins = list_of_pins.LargestDefined () + 1;
	for (int index = 0; index < num_of_pins; index++) {
		EVO_Pin *pin_info = (EVO_Pin *)(list_of_pins[index].dref());
		if (pin_info == NULL) {
			continue;
		}
		EV_Pgid pgid = pin_info  -> GetPinNumber();
		if (pgid == EV_Pgid::NIL) {
			continue;
		}
		if (field_attribute != EVMD_OUTPUT_FIELD_ATTR) {
		  	mem -> PreSizeApsVars(bus_size);
		  	mem -> SetApsVars((int)pgid, GetApsTerms(*mem, index), GetApsLookup(index));
		} else {
		  	evChannelIterator Iter(pgid, TRUE, &EV_CURTP -> GetActiveSites ());
			int channel = -1;
			assignment = mem -> FlmAssignment ();
			while ((channel = Iter.Next ()) != TR_NULL_PIN) {
				if ((channel >= 0) && (channel < EV_MAX_POSSIBLE_TESTER_PINS)) {
					assignment[channel] = index;
				}
			}
		}
	}
	
	if ((GetStatus () & EVMD_TopologyUsed) && !topology_def.ExecPrep()) {
		return FALSE;
	}

	ResetStatus (EVMD_NeedsResolve);
	return TRUE;
}
#endif

#else // STAND_ALONE

// The following definitions are simplified definitions used for the
// STAND_ALONE version done at PatternCompile. This version only needs
// enough support to create the FLMLookup table info.

EVMD_BusDescriptor::
EVMD_BusDescriptor(BaseSymbol *parent): 
  bus_size(0), 
  parent_ptr((EV_MemoryDescriptor*)parent),
  field_attribute(EVMD_NULL),
  bus_type (EVMD_Data)
{
}

EVMD_BusDescriptor::
~EVMD_BusDescriptor()
{
}

unsigned32 EVMD_BusDescriptor::
BusSize () const 
{
  return bus_size;
}

void EVMD_BusDescriptor::
BusSize (unsigned32 size)
{
  bus_size = size;
}

char EVMD_BusDescriptor::
FieldAttribute () const
{
  return field_attribute;
}

boolean EVMD_BusDescriptor::
FieldAttribute (char attr)
{
  EV_MemoryDescriptor *md = GetParent();
  attr = toupper(attr);
  if (md->UsedFieldChar(attr) == FALSE) {
    field_attribute = attr; 
    return TRUE;
  } else {
    return FALSE;
  }
}


#endif // !defined(STAND_ALONE)


/**************************************************************************
			EVMD_BusDescriptor::GetParent
 *************************************************************************/
EV_MemoryDescriptor *
EVMD_BusDescriptor::
GetParent ()
{
	return  parent_ptr.dref ();
}



/**************************************************************************
			EVMD_BusDescriptor::BusType
	Return the bus type of the bus descriptor object. Bus type can be
	one of Address(Primary and Secondary), Data, and Control.
 *************************************************************************/
EVMD_BusType 
EVMD_BusDescriptor::
BusType () const
{ 
	TR_DEBUG1 (APG_SELECT, BIT_4, 0, "EVMD_BusDescriptor:: Get bus_type = %x\n", bus_type);
	return bus_type; 
}


#if !defined(STAND_ALONE)

/* ***************************************************************************** */
/* EVMD_DataAddress class */
/* ***************************************************************************** */

EVMD_DataAddress::
EVMD_DataAddress (const EV_MemoryDescriptor *parent) : BaseSharedObject (), Parent (), 
	NumDataAddress (TR_NO_INT), NumDataBits (TR_NO_INT), UserBits (BASE_SHARED_SHMINFO, -1),
	DecodedBits (BASE_SHARED_SHMINFO, -1)
{
    if (parent != NULL)
	Parent = *parent;
}

EVMD_DataAddress::
EVMD_DataAddress (const EVMD_DataAddress &other) : BaseSharedObject (), Parent (), 
	NumDataAddress (other.NumDataAddress), NumDataBits (other.NumDataBits), 
	UserBits (other.UserBits, BASE_SHARED_SHMINFO), DecodedBits (BASE_SHARED_SHMINFO, -1)
{
}

EVMD_DataAddress::
~EVMD_DataAddress ()
{
}

EVMD_DataAddress &EVMD_DataAddress::
operator = (const EVMD_DataAddress &other)
{
    NumDataAddress = other.NumDataAddress;
    NumDataBits = other.NumDataBits;
    UserBits = other.UserBits;
    SetStatus (EVMD_NeedsLookup);
    return *this;
}

void EVMD_DataAddress::
SetParent (const EV_MemoryDescriptor &parent)
{
    Parent = parent;
}

const EV_MemoryDescriptor *EVMD_DataAddress::
GetParent () const
{
    return  Parent.dref ();
}

void EVMD_DataAddress::
SetStatus (EVMD_Status new_status) const
{
    EV_MemoryDescriptor *Ptr =  Parent.dref ();
    if (Ptr != NULL) {
	if (new_status & EVMD_NeedsLookup)
	    new_status = EVMD_Status (new_status | EVMD_NeedsResolve);
	Ptr -> SetStatus (new_status);
    }
}

void EVMD_DataAddress::
SetNumDataAddress (int32 num)
{
    if ((num > 0) && (num <= EVM_MAX_DATA_ADDRESS)) {
	NumDataAddress = num;
	UserBits.PreSize ((1 << num) - 1);
	SetStatus (EVMD_NeedsLookup);
    }
    else if ((num == 0) || (num == TR_NO_INT))
	NumDataAddress = TR_NO_INT;
}

void EVMD_DataAddress::
SetNumDataBits (int32 num)
{
    if ((num > 0) && (num < (1 << NumDataAddress))) {
	NumDataBits = num;
	SetStatus (EVMD_NeedsLookup);
    }
    else if ((num == TR_NO_INT) || (num == 0))
	NumDataBits = TR_NO_INT;
}

void EVMD_DataAddress::
SetDecodedBit (int data_address, const EVMD_BitIdentifier &bit)
{
    int num_data = GetNumDataBits ();
    if ((data_address >= 0) && (data_address < num_data)) {
	UserBits[data_address] = bit;
	SetStatus (EVMD_NeedsLookup);
    }
	
}

int EVMD_DataAddress::
GetNumDataAddress () const
{
    return (NumDataAddress == TR_NO_INT) ? 0 : NumDataAddress;
}

int EVMD_DataAddress::
GetNumDataBits () const
{
    if (NumDataBits == TR_NO_INT)
	return (NumDataAddress == TR_NO_INT) ? 0 : (1 << NumDataAddress);
    return NumDataBits;
}

EVMD_BitIdentifier EVMD_DataAddress::
GetDecodedBit (int data_address) const
{
    if ((data_address >= 0) && (data_address < GetNumDataBits ()))
	return UserBits[data_address];
    return 0;
}

static char evDataChars[] = {
	EVMD_OUTPUT_FIELD_ATTR
};

int EVMD_DataAddress::
GetAvaliableDataBits (EVMD_BitIdentifier *bits, int nbits) const
{
    int ret = 0;
    const EV_MemoryDescriptor *parent = GetParent ();
    if (parent != NULL) {
	for (int bc = 0; bc < EV_DIM (evDataChars); bc++) {
    	    const EVMD_BusDescriptor *Bus = parent -> BusDescriptor (evDataChars[bc]);
	    if (Bus != NULL) {
	    	int bsize = Bus -> BusSize ();
	    	if (bsize > 0) {
		    for (int ii = 0; ii < bsize; ii++) {
		    	bits[ret].FieldAttribute (evDataChars[bc]);
		    	bits[ret].BitNumber (ii);
			ret++;
			if (ret >= nbits)
			    break;
		    }
		}
	    }
	}
    }
    return ret;
}

const char *EVMD_DataAddress::
GetDataAddressName (int data_addr) const
{
    static char buff[32];
    int num_DB = GetNumDataBits ();
    if ((data_addr >= 0) && (data_addr < num_DB)) {
	//sprintf (buff, "DA%d", data_addr); //commented for SPR LTXun16700
	sprintf (buff, "Q%d", data_addr);
	return buff;
    }
    return "";
}

int *EVMD_DataAddress::
Resolve (int nbits) const
{
    if (nbits > 0) {
    	EVMD_DataAddress *Ptr = (EVMD_DataAddress *) this;
    	Ptr -> DecodedBits.Zap ();
    	Ptr -> DecodedBits.PreSize (nbits);
	int *Arr = DecodedBits.GetArray ();
	tr_assert (Arr != NULL);
					/* Initialize array to 1 to 1 */
	int ii = 0;
	for ( ii = 0; ii < nbits; ii++)
	    Arr[ii] = ii;
					/* Update array with user lookup */
	int num_data_bits = GetNumDataBits ();
	for (ii = 0; ii < num_data_bits; ii++) {
	    EVMD_BitIdentifier BI = UserBits[ii];
	    if (BI.FieldAttribute () == EVMD_OUTPUT_FIELD_ATTR) {
		int bit = BI.BitNumber ();
		if ((bit >= 0) && (bit < nbits))
		    Arr[bit] = ii;
	    }
	}
	return Arr;
    }
    return NULL;
}

void EVMD_DataAddress::
DebugDump (FILE *fout, unsigned int indent, const char *) const
{
    if ((fout != NULL) && (this != NULL)) {
        fprintf (fout, "%sDataAddress: NAddress %d, NBits %d\n", EV_NS (BaseSymbol::Indent (indent)),
                GetNumDataAddress (), GetNumDataBits ());
	int nbits = UserBits.LargestDefined () + 1;
        for (int ii = 0; ii < nbits; ii++) {
            EVMD_BitIdentifier bit = GetDecodedBit (ii);
            fprintf (fout, "%s%4s : %4s\n", EV_NS (BaseSymbol::Indent (indent + 1)), 
			EV_NS (GetDataAddressName (ii)), EV_NS (bit.GetBitIdentifier ()));
        }
    }
}






/**************************************************************************
                        EV_MemoryDescriptor::EV_MemoryDescriptor
 *************************************************************************/
EV_MemoryDescriptor::
EV_MemoryDescriptor (const char *name) :
			BaseSymbol (EV_MEMORY_DESCRIPTOR, name), num_bus_descriptors (0), 
			bus_descriptor_array(BASE_SYMBOL_SHMINFO),
			status ((EVMD_Status)(EVMD_SectorsDirty | EVMD_ShowErr)), 
			aps_array_size (0), aps_pin_num (BASE_SYMBOL_SHMINFO, EV_Pgid::NIL),
			aps_terms (BASE_SYMBOL_SHMINFO), aps_lookup (BASE_SYMBOL_SHMINFO),
			reload_id (-1), loader_mode (EVw_WLM_GEN_REC),
			x_bus_size (0), data_size (0), pattern_name(NULL), bitmap_config (EVMD_Both),
			TotalFails (), DUTLatency (), RedundancyDefs (BASE_SYMBOL_SHMINFO),
			CountLookup (BASE_SYMBOL_SHMINFO), 
			MemId (EV_CURTP -> Stage2 () -> GetMemDescriptorId (*this)),
			CacheData (BASE_SYMBOL_SHMINFO), DataAddress (this),
			AddrTransform (this), PackedAddrs (), LogToPhys (-1), PhysToLog (-1),
			LookupFile (), SectorDefs (BASE_SYMBOL_SHMINFO), DefaultView (EVM_AsDefined),
			RepairSolution (EVM_Default), SolutionRef (EVM_LocalCoord),
			CachedRed (BASE_SYMBOL_SHMINFO), CachedSectors (BASE_SYMBOL_SHMINFO)
{
	TR_DEBUG0 (APG_SELECT, BIT_5, 0, "EV_MemoryDescriptor:: Invoke constructor.\n"); 
	(void) memset (resource_map, (char) 0, sizeof(resource_map));
	/*
	 * Fixed assignment for now. Should be able to open up to 26 different field attributes each 
	 * mapping to a certain bus type.
	 */
	resource_map[EVMD_ADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Address;
	resource_map[EVMD_SADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_SecondaryAddress;
	resource_map[EVMD_BANK_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Bank;
	resource_map[EVMD_DATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Data;
	resource_map[EVMD_EDATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Expected;
	resource_map[EVMD_FDATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_FData;
	resource_map[EVMD_GDATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_GData;
	resource_map[EVMD_OUTPUT_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Output;
	memset (aps_assignment, EVMD_NULL, sizeof (aps_assignment));
	memset (flm_assignment, EVMD_NULL, sizeof (flm_assignment));
	memset (log_output, (char) 0, sizeof (log_output));
	CheckNullReplace();
	(void) ObtainDUTLatencyExpr ();
 	memset (AddrRegisters, char (0), sizeof (AddrRegisters));

}

EV_MemoryDescriptor::
EV_MemoryDescriptor (const EV_MemoryDescriptor &other) :
			BaseSymbol (EV_MEMORY_DESCRIPTOR), num_bus_descriptors (other.num_bus_descriptors), 
			bus_descriptor_array(BASE_SYMBOL_SHMINFO),
			status ((EVMD_Status) (other.status | EVMD_NeedsResolve | EVMD_ShowErr)), 
			aps_array_size (other.aps_array_size),
			aps_pin_num (other.aps_pin_num, BASE_SYMBOL_SHMINFO ),
			aps_terms (other.aps_terms, BASE_SYMBOL_SHMINFO),
			aps_lookup (other.aps_lookup, BASE_SYMBOL_SHMINFO),
			reload_id (-1), loader_mode (EVw_WLM_GEN_REC),
			x_bus_size (other.x_bus_size), data_size (other.data_size), pattern_name(other.pattern_name), 
			bitmap_config (other.bitmap_config),
			TotalFails (), DUTLatency (), RedundancyDefs (BASE_SYMBOL_SHMINFO),
			CountLookup (BASE_SYMBOL_SHMINFO), 
			MemId (EV_CURTP -> Stage2 () -> GetMemDescriptorId (*this)),
			CacheData (BASE_SYMBOL_SHMINFO), DataAddress (other.DataAddress),
			AddrTransform (other.AddrTransform), PackedAddrs (other.PackedAddrs),
			LogToPhys (-1), PhysToLog (-1), LookupFile (other.LookupFile, BASE_SYMBOL_SHMINFO), 
			SectorDefs (BASE_SYMBOL_SHMINFO), DefaultView (other.DefaultView),
			RepairSolution (other.RepairSolution), SolutionRef (other.SolutionRef),
			CachedRed (BASE_SYMBOL_SHMINFO), CachedSectors (BASE_SYMBOL_SHMINFO)
{
    	DataAddress.SetParent (*this);
	AddrTransform.SetParent (*this);
	int size = other.bus_descriptor_array.LargestDefined () + 1;
	EVMD_BusDescriptorPtr *other_array = 
				(EVMD_BusDescriptorPtr *) other.bus_descriptor_array.GetArray ();
	(void) bus_descriptor_array[size]; // Presize the array
	EVMD_BusDescriptorPtr *new_array = (EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();

	/*	
	 * Perform a deep copy of the array.
	 */
	int ii = 0;
	for ( ii = 0; ii < size; ii++) {
		if (!other_array[ii].IsNull()) {
			EVMD_BusDescriptor *other_bus = 
				(EVMD_BusDescriptor *) other_array[ii].dref ();
			EVMD_BusDescriptor *new_bus = new(BASE_SYMBOL_SHMINFO) EVMD_BusDescriptor (*other_bus, this);
			new_array[ii] = *new_bus;
		}
	}
	(void) memset (resource_map, (char) 0, sizeof(resource_map));
	/*
	 * Fixed assignment for now. Should be able to open up to 26 different field attributes each 
	 * mapping to a certain bus type.
	 */
	resource_map[EVMD_ADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Address;
	resource_map[EVMD_SADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_SecondaryAddress;
	resource_map[EVMD_BANK_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Bank;
	resource_map[EVMD_DATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Data;
	resource_map[EVMD_EDATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Expected;
	resource_map[EVMD_FDATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_FData;
	resource_map[EVMD_GDATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_GData;
	resource_map[EVMD_OUTPUT_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Output;

	memcpy (aps_assignment, other.aps_assignment, sizeof (aps_assignment));
	memcpy (flm_assignment, other.flm_assignment, sizeof (flm_assignment));
	memcpy (log_output, other.log_output, sizeof (log_output));
	CheckNullReplace();

	Expr *other_ee = other.TotalFails.dref ();
	if (other_ee != NULL) {
	    Expr *ee = ObtainTotalFailsExpr ();
	    *ee = *other_ee;
	}
	other_ee = other.DUTLatency.dref ();
	if (other_ee != NULL) {
	    Expr *ee = ObtainDUTLatencyExpr ();
	    *ee = *other_ee;
	}

	int num_sect = other.SectorDefs.LargestDefined () + 1;
	if (num_sect > 0)
	    SectorDefs.PreSize (num_sect - 1);
	for (ii = 0; ii < num_sect; ii++) {
	    const EVM_SectorDef *odef = other.GetSectorDef (ii);
	    if (odef != NULL) {
		EVM_SectorDef &def = ObtainSectorDef (ii);
		def = *odef;
	    }
	}

	int num_red = other.RedundancyDefs.LargestDefined () + 1;
	if (num_red > 0)
	    RedundancyDefs.PreSize (num_red - 1);
	for (ii = 0; ii < num_red; ii++) {
	    const EVM_RedundancyDef *odef = other.GetRedundancyDef (ii);
	    if (odef != NULL) {
		EVM_RedundancyDef &def = ObtainRedundancyDef (ii);
		def = *odef;
	    }
	}

	int ncl = other.CountLookup.LargestDefined () + 1;
	for (ii = 0; ii < ncl; ii++) {
	    int len = other.CountLookup[ii].LargestDefined () + 1;
	    for (int zz = 0; zz < len; zz++) {
		const Expr *oee = other.GetAddressLookup (EVMD_ADDRESS_TYPE (ii), zz);
		if (oee != NULL) {
		    Expr *ee = ObtainAddressLookup (EVMD_ADDRESS_TYPE (ii), zz);
		    *ee = *oee;
		}
	    }
	}
 	memset (AddrRegisters, char (0), sizeof (AddrRegisters));
}

EV_MemoryDescriptor::
~EV_MemoryDescriptor ()
{
	TR_DEBUG0 (APG_SELECT, BIT_5, 0, "EV_MemoryDescriptor:: Invoke destructor.\n");
	int size = bus_descriptor_array.LargestDefined () + 1;
	EVMD_BusDescriptorPtr *array = (EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
	int ii = 0;
	for ( ii = 0; ii < size; ii++) {
	    if (!array[ii].IsNull()) {
		delete array[ii].dref ();
	    }
	}

	int num_sect = SectorDefs.LargestDefined () + 1;
	for (ii = 0; ii < num_sect; ii++) {
	    EVM_SectorDef *def =  SectorDefs[ii].dref ();
	    if (def != NULL) {
		delete def;
		SectorDefs.Zap (ii);
	    }
	}

	int num_red = RedundancyDefs.LargestDefined () + 1;
	for (ii = 0; ii < num_red; ii++) {
	    EVM_RedundancyDef *def =  RedundancyDefs[ii].dref ();
	    if (def != NULL) {
		delete def;
		RedundancyDefs.Zap (ii);
	    }
	}

	Expr *ee = DUTLatency.dref ();
	if (ee != NULL) {
	    delete ee;
	    DUTLatency.SetNull(); 
	}
	ee = TotalFails.dref ();
	if (ee != NULL) {
	    delete ee;
	    TotalFails.SetNull(); 
	}
	EV_CURTP -> Stage2 () -> DeleteMemDescriptorId (MemId);

#if defined(PHASE_EXEC_LIB)
#if NEEDS_MOVED_TO_XS_DRIVER
        /*
         * Clear out stored state ids held up by this object.
         */
    extern int tr_sw_test_program;
    if( !tr_sw_test_program )
        ev_load_aps_configuration (reload_id, EVw_WLM_DELETE, 0, 0, 0, NULL, NULL, NULL, 0, 0, 0);
#endif
#endif
}


/**************************************************************************
                        EV_MemoryDescriptor::BusSizeOfFieldChar
        Return the bus size of specific Field character
 *************************************************************************/
unsigned int EV_MemoryDescriptor::
BusSizeOfFieldChar(char c) 
{
        EVMD_BusDescriptorPtr *v_bus_descriptors =
                        (EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
        int max = bus_descriptor_array.LargestDefined();
        for (int ii = 0; ii <= max ; ii++) {
                if (!bus_descriptor_array[ii].IsNull()) {
                        if (c == v_bus_descriptors[ii] -> FieldAttribute ()) {
				return v_bus_descriptors[ii] ->BusSize ();
			}
		}
	}
	return 0;
}



/**************************************************************************
			EV_MemoryDescriptor::InsertBusDescriptor
 *************************************************************************/
void EV_MemoryDescriptor::
InsertBusDescriptor(int index, EVMD_BusDescriptor *bus_desc)
{
	if (index >= 0) {
		EVMD_BusDescriptor *there = BusDescriptor(index);
		if (there != NULL) {
			if (index <=  bus_descriptor_array.LargestDefined()) {
				bus_descriptor_array.Skootch(index);
			}
		}
		if (bus_desc != NULL) {
			bus_descriptor_array[index] = *bus_desc;
			SetStatus (EVMD_NeedsResolve);
		        num_bus_descriptors++;
		}
		UpdateTotalFails ();
	}
}
	

/* ***************************************************************************** */

EVMD_DataAddress &EV_MemoryDescriptor::
GetDataAddress ()
{
    return DataAddress;
}

const EVMD_DataAddress &EV_MemoryDescriptor::
GetDataAddress () const
{
    return DataAddress;
}

EVMD_AddressTransform &EV_MemoryDescriptor::
GetAddressTransform ()
{
    return AddrTransform;
}

const EVMD_AddressTransform &EV_MemoryDescriptor::
GetAddressTransform () const
{
    return AddrTransform;
}

/**************************************************************************
                        EV_MemoryDescriptor::RemoveBusDescriptor
 *************************************************************************/
boolean EV_MemoryDescriptor::
RemoveBusDescriptor (int which)
{
	TR_DEBUG0 (APG_SELECT, BIT_5, 0, "EV_MemoryDescriptor:: Delete a bus descriptor.\n");
	int max = bus_descriptor_array.LargestDefined();
	if (which <= max ) {
		if (!bus_descriptor_array[which].IsNull()) {
			delete bus_descriptor_array[which].dref ();
			num_bus_descriptors--;
		}
		bus_descriptor_array[which].SetNull(); 
		bus_descriptor_array.Squeeze (which);
		if (num_bus_descriptors < 0) {
			num_bus_descriptors = 0;
		}
		SetStatus (EVMD_NeedsResolve);
		return TRUE;
	}

	return FALSE;
}

/**************************************************************************
                        EV_MemoryDescriptor::NumBusDescriptors
 *************************************************************************/
int EV_MemoryDescriptor::
NumBusDescriptors () const
{
	TR_DEBUG1 (APG_SELECT, BIT_5, 0, 
			"EV_MemoryDescriptor:: Get num_bus_descriptors = %d.\n", 
			num_bus_descriptors);
	return num_bus_descriptors;
}

/**************************************************************************
                        EV_MemoryDescriptor::ResolvedBusType
	Query the resolved bus type, as determined from the apg pattern lv
	micro instruction loader, of a field attribute.
 *************************************************************************/
EVMD_BusType EV_MemoryDescriptor::
ResolvedBusType (char field_attribute)
{
	return (EVMD_BusType) (resource_map[field_attribute - EVMD_BASE_FIELD_ATTR]);
}



/**************************************************************************
			EV_MemoryDescriptor::EVMD_ApsBitAssignment
	This routine translates a bit identifier into a bit select number.
	resource_map contains the field attribute to generator resources
	mapping.
 *************************************************************************/
int EV_MemoryDescriptor::
ApsBitSelect (const EVMD_BitIdentifier &identifier)
{
	int base = -1;
	
	/*
	 * Return the base bit number.
	 */
	switch (resource_map[identifier.FieldAttribute () - EVMD_BASE_FIELD_ATTR]) {
		case EVMD_Address:
			base = EVMD_X_ADDR_FIELD;
			break;
		case EVMD_SecondaryAddress:
			base = EVMD_Y_ADDR_FIELD;
			break;
		case EVMD_Bank:
			base = EVMD_Z_ADDR_FIELD;
			break;
		case EVMD_Data:
			base = EVMD_D_DATA_FIELD;
			break;
		case EVMD_Expected:
			base = EVMD_D_DATA_FIELD;
			break;
		case EVMD_FData:
			base = EVMD_D_DATA_FIELD;
			break;
		//case EVMD_GData:
		//	base = EVMD_D_DATA_FIELD;
		//	break;
		default:
			break;
	}

	if (base == -1) {
		return base;
	}

	/*
	 * Offset by the bit number within the bus.
	 */
	return (base + identifier.BitNumber ());
}



/**************************************************************************
                        EV_MemoryDescriptor::Status
 *************************************************************************/
void EV_MemoryDescriptor::
SetStatus (EVMD_Status new_status)
{
#if defined(PHASE_EXEC_LIB)
	status = (EVMD_Status) (status | new_status);
#else
	int addition = (new_status & EVMD_NeedsResolve) ? EVMD_NeedsLookup : 0;
	status = (EVMD_Status) (status | new_status | addition);
#endif
}

void EV_MemoryDescriptor::
ResetStatus (EVMD_Status new_status)
{
	status = (EVMD_Status) (status & ~new_status);
}

EVMD_Status EV_MemoryDescriptor::
GetStatus () const
{
	return status;
}

/**************************************************************************
                        EV_MemoryDescriptor::LoaderStatus
 *************************************************************************/
void EV_MemoryDescriptor::
SetLoaderStatus (int32 mode)
{
        loader_mode |= mode;
}


/**************************************************************************
  			Setting Aps Terms and Stuff
			EV_MemoryDescriptor::PreSizeApsVars(int bus_size)
                        EV_MemoryDescriptor::SetApsVars
			EV_MemoryDescriptor::ClearApsVarsPin()
 *************************************************************************/
void EV_MemoryDescriptor::
PreSizeApsVars(int bus_size)
{
  if((aps_array_size == 0) || (aps_pin_num.GetSize() < (aps_array_size+bus_size))) {
    // need to resize arrays
    aps_pin_num.PreSize(aps_array_size+bus_size);
    aps_terms.PreSize(aps_array_size+bus_size);
    aps_lookup.PreSize(aps_array_size+bus_size);
  }
}

void EV_MemoryDescriptor::
SetApsVars(int pin_num, unsigned32 term, unsigned32 lookup)
{
  SetStatus (EVMD_NeedsResolve);		
  SetLoaderStatus (EVw_WLM_DELETE);
  
  aps_pin_num[aps_array_size] = pin_num;
  aps_terms[aps_array_size] = term;
  aps_lookup[aps_array_size] = lookup;
  aps_array_size++;
}

void EV_MemoryDescriptor::
ClearApsVarsPin( int pin_num)
{
  SetStatus (EVMD_NeedsResolve);		
  SetLoaderStatus (EVw_WLM_DELETE);

  // check if pin is actually set
  int foundIndex = -1;
  int index = 0;
  for(index=0; index<aps_array_size; index++) {
    if(aps_pin_num[index] == pin_num) {
      foundIndex = index;
      break;
    }
  }

  if(foundIndex != -1) {
    // push the remaining pins up to replace the deleted one.
    aps_pin_num.Squeeze(foundIndex);
    aps_terms.Squeeze(foundIndex);
    aps_lookup.Squeeze(foundIndex);
    aps_array_size--;
  }
}

/**************************************************************************
                        EV_MemoryDescriptor::FlmAssignment
 *************************************************************************/
char * EV_MemoryDescriptor::
FlmAssignment ()
{
	SetStatus (EVMD_NeedsResolve);		// Non const version is called with the intent to update content.
	SetLoaderStatus (EVw_WLM_DELETE);
	return flm_assignment;
}


/**************************************************************************
                        EV_MemoryDescriptor::FlmAssignment
 *************************************************************************/
void EV_MemoryDescriptor::
Logging (int index, boolean log)
{
	SetStatus (EVMD_NeedsResolve);
	if ((index >= 0) && (index < EVMD_MAX_OUTPUT_BIT)) {
		log_output[index] = (char)log; 
	}
}

/* ***************************************************************************** */

const Expr *EV_MemoryDescriptor::
GetTotalFailsExpr () const
{
    const Expr *ee = TotalFails.dref ();
    return ee;
}

void EV_MemoryDescriptor::
ClearTotalFails ()
{
    Expr *ee = ObtainTotalFailsExpr ();
    tr_assert (ee != NULL);
    ee -> Change ("");
    ee -> SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
    UpdateTotalFails ();
}

Expr *EV_MemoryDescriptor::
ObtainTotalFailsExpr ()
{
    Expr *ee = TotalFails.dref ();
    if (ee == NULL) {
	const SharedString *SStr =  EV_CURTP -> GetSharedStringTable ().Submit (EV_MEMORY_DESCRIPTOR, "TotalFails");
	ee = new(BASE_SYMBOL_SHMINFO) Expr (*this, SStr);
	tr_assert (ee != NULL);
	TotalFails = *ee;
	ee -> FixType (EXPR_INTEGER);
	ee -> SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
    }
    return ee;
}

void EV_MemoryDescriptor::
UpdateTotalFails () const
{
    const Expr *cee = TotalFails.dref ();
    if ((cee != NULL) && (cee -> IsStatusFlagSet (SYSTEM_DEFAULTED_VALUE) == FALSE))
    	return;				/* user defined value already there */

					/* Go count up the bus sizes so far */
    int size = bus_descriptor_array.LargestDefined () + 1;
    EVMD_BusDescriptorPtr *array = (EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
    unsigned char AttrSizes['Z' - 'A' + 1];
    memset (AttrSizes, char (0), sizeof (AttrSizes));
    for (int ii = 0; ii < size; ii++) {
	EVMD_BusDescriptor *BDesc = array[ii].dref ();
	if (BDesc != NULL) {
	    char FA = BDesc -> FieldAttribute ();
	    if ((FA >= EVMD_BASE_FIELD_ATTR) && (FA <= EVMD_LAST_FIELD_ATTR))
		AttrSizes[FA - EVMD_BASE_FIELD_ATTR] = BDesc -> BusSize ();
	}
    }
    int Xsize = (1 << AttrSizes[EVMD_ADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR]);
    int Ysize = (1 << AttrSizes[EVMD_SADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR]);
    int Zsize = (1 << AttrSizes[EVMD_BANK_FIELD_ATTR - EVMD_BASE_FIELD_ATTR]);
    int Dsize = AttrSizes[EVMD_OUTPUT_FIELD_ATTR - EVMD_BASE_FIELD_ATTR];
    int TotalSize = Xsize * Ysize * Zsize * Dsize;
    TR_DEBUG5 (APG_SELECT, BIT_13, 0, "UpdateTotalFails () X = %d, Y = %d, Z = %d, D = %d, Total = %d", 
				Xsize, Ysize, Zsize, Dsize, TotalSize);
    if (TotalSize < 1)
	return;
					/* Go set the default value */
    Expr *ee = ((EV_MemoryDescriptor *) this) -> ObtainTotalFailsExpr ();
    char buff[128];
    sprintf (buff, "%d", TotalSize - 1);
    ee -> Change (buff);
    ee -> SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
}

int32 EV_MemoryDescriptor::
GetTotalFails () const
{
    Expr *ee = TotalFails.dref ();
    if (ee != NULL)
	return ee -> GetIntValue ();
    return TR_NO_INT;
}

void EV_MemoryDescriptor::
SetTotalFails (int num)
{
    Expr *ee = ObtainTotalFailsExpr ();
    if (ee != NULL) {
	char buff[128];
	sprintf (buff, "%d", num);
	ee -> Change (buff);
    }
}
const Expr *EV_MemoryDescriptor::
GetDUTLatencyExpr () const
{
    const Expr *ee = DUTLatency.dref ();
    return ee;
}

Expr *EV_MemoryDescriptor::
ObtainDUTLatencyExpr ()
{
    Expr *ee = DUTLatency.dref ();
    if (ee == NULL) {
	const SharedString *SStr =  EV_CURTP -> GetSharedStringTable ().Submit (EV_MEMORY_DESCRIPTOR, "DUTLatency");
	ee = new(BASE_SYMBOL_SHMINFO) Expr (*this, SStr);
	tr_assert (ee != NULL);
	DUTLatency = *ee;
	ee -> FixType (EXPR_INTEGER);
	ee -> Change ("0");
	ee -> SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
    }
    return ee;
}

int32 EV_MemoryDescriptor::
GetDUTLatency () const
{
    Expr *ee = DUTLatency.dref ();
    if (ee != NULL)
	return ee -> GetIntValue ();
    return 0;
}

void EV_MemoryDescriptor::
ClearDUTLatency ()
{
    Expr *ee = ObtainDUTLatencyExpr ();
    tr_assert (ee != NULL);
    ee -> Change ("0");
    ee -> SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
}

static void evReadyCountLookup (Expr2dArray &CountLookup)
{
    if (CountLookup.LargestDefined () < (EVMD_NO_ADDR - 1)) {
	(void) CountLookup [EVMD_NO_ADDR - 1];
	for (int ii = 0; ii < EVMD_NO_ADDR; ii++)
	   CountLookup[ii].PreSize(0);
    }
}

int EV_MemoryDescriptor::
NumAddressLookup () const
{
    int ret = 0;
    evReadyCountLookup (((EV_MemoryDescriptor *) this) -> CountLookup);
    int ncol = CountLookup.LargestDefined () + 1;
    for (int ii = 0; ii < ncol; ii++) {
	int num = ((EV_MemoryDescriptor *) this) -> CountLookup[ii].LargestDefined () + 1;
	if (num > ret)
	    ret = num;
    }
    return ret;
}

const Expr *EV_MemoryDescriptor::
GetAddressLookup (EVMD_ADDRESS_TYPE type, int which) const
{
    if ((type >= 0) && (type < EVMD_NO_ADDR)) {
    	evReadyCountLookup (((EV_MemoryDescriptor *) this) -> CountLookup);
	if ((which >= 0) && (which < CountLookup[type].GetSize ()))
	    return /*(const Expr *)*/ CountLookup[type][which].dref ();
    }
    return NULL;
}

Expr *EV_MemoryDescriptor::
ObtainAddressLookup (EVMD_ADDRESS_TYPE type, int which)
{
    if ((type >= 0) && (type < EVMD_NO_ADDR) && (which >= 0)) {
    	evReadyCountLookup (((EV_MemoryDescriptor *) this) -> CountLookup);
	Expr *ee = /*(Expr *)*/ CountLookup[type][which].dref ();
	if (ee == NULL) {
	    ee = new(BASE_SYMBOL_SHMINFO) Expr ();
	    ee -> SetOutputExpr ();
	    ee -> JamType (EXPR_REAL);
	    ee -> Change ("#");
	    ee -> SetStatusFlag (SYSTEM_DEFAULTED_VALUE);
	    CountLookup[type][which] = *ee;
	}
	return ee;
    }
    return NULL;
}

void EV_MemoryDescriptor::
UpdateDefNumbers () const
{
    int ndefs = SectorDefs.LargestDefined () + 1;
    int num = 0;
    for (int ii = 0; ii < ndefs; ii++) {
	EVM_SectorDef *def = SectorDefs[ii].dref ();
	if (def != NULL) {
	    def -> SetNumber (num);
	    num += def -> GetNumSects ();
	}
    }
}

int EV_MemoryDescriptor::
NumSectorDef () const
{
    return SectorDefs.LargestDefined () + 1;
}

EVM_SectorDef &EV_MemoryDescriptor::
InsertSectorDef (int which)
{
    if (which < 0) which = 0;
    SectorDefs.Skootch (which);
    return ObtainSectorDef (which);
}

EVM_SectorDef &EV_MemoryDescriptor::
ObtainSectorDef (int which)
{
    if (which < 0) which = 0;
    EVM_SectorDef *def = SectorDefs[which].dref ();
    if (def == NULL) {
	def = new(BASE_SYMBOL_SHMINFO) EVM_SectorDef;
	tr_assert (def != NULL);
	def -> SetParent (*this);
	SectorDefs[which] = *def;
	UpdateDefNumbers ();
    }
    return *def;
}

const EVM_SectorDef *EV_MemoryDescriptor::
GetSectorDef (int which) const
{
    if ((which >= 0) && (which < SectorDefs.GetSize ()))
	return SectorDefs[which].dref ();
    return NULL;
}

void EV_MemoryDescriptor::
DeleteSectorDef (int which)
{
    if ((which >= 0) && (which < SectorDefs.GetSize ())) {
	EVM_SectorDef *def = SectorDefs[which].dref ();
	if (def != NULL)
	    delete def;
	SectorDefs.Squeeze (which);
    }
}

int EV_MemoryDescriptor::
NumRedundancyDef () const
{
    return RedundancyDefs.LargestDefined () + 1;
}

EVM_RedundancyDef &EV_MemoryDescriptor::
InsertRedundancyDef (int which)
{
    if (which < 0) which = 0;
    RedundancyDefs.Skootch (which);
    int ndefs = RedundancyDefs.LargestDefined () + 1;
    for (int ii = which + 1; ii < ndefs; ii++) {
	EVM_RedundancyDef *def = RedundancyDefs[ii].dref ();
	if (def != NULL)
	    def -> SetNumber (ii);
    }
    return ObtainRedundancyDef (which);
}

EVM_RedundancyDef &EV_MemoryDescriptor::
ObtainRedundancyDef (int which)
{
    if (which < 0) which = 0;
    EVM_RedundancyDef *def = RedundancyDefs[which].dref ();
    if (def == NULL) {
	def = new(BASE_SYMBOL_SHMINFO) EVM_RedundancyDef;
	tr_assert (def != NULL);
	def -> SetParent (*this);
	RedundancyDefs[which] = *def;
	def -> SetNumber (which);
    }
    return *def;
}

const EVM_RedundancyDef *EV_MemoryDescriptor::
GetRedundancyDef (int which) const
{
    if ((which >= 0) && (which < RedundancyDefs.GetSize ()))
	return RedundancyDefs[which].dref ();
    return NULL;
}

void EV_MemoryDescriptor::
DeleteRedundancyDef (int which)
{
    if ((which >= 0) && (which < RedundancyDefs.GetSize ())) {
	EVM_RedundancyDef *def = RedundancyDefs[which].dref ();
	if (def != NULL)
	    delete def;
	RedundancyDefs.Squeeze (which);
    }
}

int EV_MemoryDescriptor::
GetMemId () const
{
    return MemId;
}


EVM_RepairSolution EV_MemoryDescriptor::
GetRepairSolution () const
{
    return RepairSolution;
}

void EV_MemoryDescriptor::
SetRepairSolution (EVM_RepairSolution rsol)
{
    RepairSolution = rsol;
}

EVM_SolutionRef EV_MemoryDescriptor::
GetSolutionRef () const
{
    return SolutionRef;
}

void EV_MemoryDescriptor::
SetSolutionRef (EVM_SolutionRef ref)
{
    SolutionRef = ref;
}

EV_BitMapViewType EV_MemoryDescriptor::
GetDefaultView () const
{
    return DefaultView;
}

EV_BitMapViewType EV_MemoryDescriptor::
GetRealDefaultView () const
{
    switch (DefaultView) {
        case EVM_Logical:
        case EVM_Physical:
            return DefaultView;
        case EVM_AsDefined:
        case EVM_NumBitMapViews:
        default:
	    break;
    }
    evM_AddressPack &Pack = GetPackedAddrs ();
    if (Pack.GetRowCol ().GetNumBits () > 0)
	return EVM_Physical;
    return EVM_Logical;
}

void EV_MemoryDescriptor::
SetDefaultView (EV_BitMapViewType view)
{
    DefaultView = view;
}

EV_MemoryDescriptor &
EV_MemoryDescriptor::
operator = (const EV_MemoryDescriptor &other) 
{
	int size = other.bus_descriptor_array.LargestDefined () + 1;
	EVMD_BusDescriptorPtr *other_array = 
				(EVMD_BusDescriptorPtr *) other.bus_descriptor_array.GetArray ();
	(void) bus_descriptor_array[size]; // Presize the array
	EVMD_BusDescriptorPtr *new_array = (EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();

	/*	
	 * Perform a deep copy of the array.
	 */
	for (int ii = 0; ii < size; ii++) {
		if (!other_array[ii].IsNull()) {
			EVMD_BusDescriptor *other_bus = 
				(EVMD_BusDescriptor *) other_array[ii].dref ();
			EVMD_BusDescriptor *new_bus = new(BASE_SYMBOL_SHMINFO) EVMD_BusDescriptor (*other_bus, this);
			new_array[ii] = *new_bus;
		}
	}
	(void) memset (resource_map, (char) 0, sizeof(resource_map));
	/*
	 * Fixed assignment for now. Should be able to open up to 26 different field attributes each 
	 * mapping to a certain bus type.
	 */
	resource_map[EVMD_ADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Address;
	resource_map[EVMD_SADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_SecondaryAddress;
	resource_map[EVMD_BANK_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Bank;
	resource_map[EVMD_DATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Data;
	resource_map[EVMD_EDATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Expected;
	resource_map[EVMD_FDATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_FData;
	resource_map[EVMD_GDATA_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_GData;
	resource_map[EVMD_OUTPUT_FIELD_ATTR - EVMD_BASE_FIELD_ATTR] = EVMD_Output;

	memcpy (aps_assignment, other.aps_assignment, sizeof (aps_assignment));
	memcpy (flm_assignment, other.flm_assignment, sizeof (flm_assignment));

	aps_array_size = other.aps_array_size;
	aps_pin_num = other.aps_pin_num;
	aps_terms = other.aps_terms;
	aps_lookup = other.aps_lookup;
	
	num_bus_descriptors = other.num_bus_descriptors;
	status = (EVMD_Status) (other.status | EVMD_NeedsResolve | EVMD_NeedsLookup | EVMD_ShowErr);
	reload_id = -1;
	loader_mode = EVw_WLM_GEN_REC;
	x_bus_size = other.x_bus_size;
	data_size = other.data_size;
	pattern_name = other.pattern_name;
	DataAddress = other.DataAddress;
   	AddrTransform = other.AddrTransform;
	const char *file = other.LookupFile.GetStringSafe ();
	LookupFile.strcpy (file, BASE_SHMINFO);

	return *this;
}

/**************************************************************************
                        EV_MemoryDescriptor::
 *************************************************************************/

void EV_MemoryDescriptor::
DebugDump__vtl(FILE *fout, unsigned int indent, const char *) const
{
	fprintf (fout, "\n");
	fprintf (fout, "%sDebugDump of Memory Descriptor %s\n", EV_NS(Indent(indent)), EV_NS(GetName()));
        fprintf( fout, "%sIdentifier = %d\n", EV_NS(Indent(indent)),GetMemId());
        fprintf( fout, "%sMax Fail Setting = %d\n",Indent(indent),GetTotalFails());
        fprintf( fout, "%sLatency Pipeline = %d\n",Indent(indent),GetDUTLatency());
        fprintf (fout, "%sNumber of Bus Descriptor = %d.\n", EV_NS(Indent (indent+1)),num_bus_descriptors);
	for (int index = 0; index < num_bus_descriptors; index++) {
		BusDescriptor(index)->DebugDump(fout, indent+2);
	}
	fprintf (fout, "%sStatus = %d\n", EV_NS(Indent(indent)),status);
	DataAddress.DebugDump (fout, indent+1);
	AddrTransform.DebugDump (fout, indent+1);
}

evM_AddressPack &EV_MemoryDescriptor::
GetPackedAddrs () const
{
    UpdatePackedAddr ();
    return ((EV_MemoryDescriptor *) this) -> PackedAddrs;
}

void EV_MemoryDescriptor::
UpdatePackedAddr () const
{
    EV_MemoryDescriptor *Ptr = (EV_MemoryDescriptor *) this;
			/* Process Logical setup */
    int Xbits=0, Ybits=0, Zbits=0, Dsize = 0;
    (void) GetFLMYSizes (Xbits, Ybits, Zbits, Dsize);
    int Dbits = 0;
    int ii = 0; 
    for ( ii = 0; ii < EVMD_MAX_DATA_BIT; ii++)
        if ((1 << ii) >= Dsize)
            break;
    Dbits = ii;
    (void) Ptr -> PackedAddrs.GetXYZD ().Config (Xbits, Ybits, Zbits, Dbits);
			/* Process Physical setup */
    int Rsize = AddrTransform.GetNumAddress (EVMD_ROW);
    int Csize = AddrTransform.GetNumAddress (EVMD_COL);
    (void) Ptr -> PackedAddrs.GetRowCol ().Config (Rsize, Csize);
}

enum evM_SectorSetupDataT {
    EVM_NumSectorSetups,
    EVM_NumRepairSols,
    EVM_StartSectorSetups
};


boolean EV_MemoryDescriptor::
ResolveSectors ()
{
    boolean ret = TRUE;
    if (status & EVMD_SectorsDirty) {
    	int num_sects = SectorDefs.LargestDefined () + 1;    
    	CachedSectors.Zap ();
    	if (num_sects > 0) {
	    const EVM_SectorDef *Defs[4096];
	    int DefNums[4096];
	    int NDef = 0;
	    int cnt = 0;

	    int ii = 0; 
	    for ( ii = 0; ii < num_sects; ii++) {
	        Defs[NDef] = GetSectorDef (ii);
	        if ((Defs[NDef] != NULL) && (Defs[NDef] -> Complete ())) {
		    DefNums[NDef] = Defs[NDef] -> GetNumSects ();
		    cnt += DefNums[NDef];
		    NDef++;
	        }
	    }
	    CachedSectors.PreSize (cnt * (sizeof (evM_SectorSetup) / sizeof (int)) + EVM_StartSectorSetups);
	    CachedSectors[EVM_NumSectorSetups] = cnt;
	    CachedSectors[EVM_NumRepairSols] = 0;
	    int *IArr = CachedSectors.GetArray ();
	    tr_assert (IArr != NULL);
	    evM_SectorSetup *Arr = (evM_SectorSetup *) &IArr[EVM_StartSectorSetups];

	    cnt = 0;
	    for (ii = 0; ii < NDef; ii++) {
	        tr_assert (Defs[ii] != NULL);
	        for (int zz = 0; zz < DefNums[ii]; zz++) 
		    Defs[ii] -> StuffSetup (Arr[cnt++], zz);
	    }
	}
	else {			/* Put in the whole array as one sector */
            int Rsize = 1 << AddrTransform.GetNumAddress (EVMD_ROW);
            int Csize = 1 << AddrTransform.GetNumAddress (EVMD_COL);
	    if ((Rsize > 1) || (Csize > 1)) {
	    	CachedSectors.PreSize ((sizeof (evM_SectorSetup) / sizeof (int)) + EVM_StartSectorSetups);
	    	CachedSectors[EVM_NumSectorSetups] = 1;
	    	CachedSectors[EVM_NumRepairSols] = 0;
	    	int *IArr = CachedSectors.GetArray ();
	    	tr_assert (IArr != NULL);
	    	evM_SectorSetup *Arr = (evM_SectorSetup *) &IArr[EVM_StartSectorSetups];

	    	Arr[0].Handle = 0;
	    	Arr[0].NRows = Rsize;
	    	Arr[0].NCols = Csize;
	    	Arr[0].Area.Set (0, 0, Rsize - 1, Csize - 1);
	    	Arr[0].RowMod = 1;
	    	Arr[0].ColMod = 1;
	    }
	}
    	ResetStatus (EVMD_SectorsDirty);
    }
    return ret;
}

void EV_MemoryDescriptor::
MarkSectorsDirty ()
{
    SetStatus (EVMD_SectorsDirty);
}

evM_SectorSetup *EV_MemoryDescriptor::
GetSectorSetup (int &num_setups) const
{
    EV_MemoryDescriptor *Ptr = (EV_MemoryDescriptor *) this;
    Ptr -> ResolveSectors ();
    num_setups = Ptr -> CachedSectors[EVM_NumSectorSetups];
    if (num_setups > 0) {
	int *IArr = CachedSectors.GetArray ();
	tr_assert (IArr != NULL);
	return (evM_SectorSetup *) &IArr[EVM_StartSectorSetups];
    }
    return NULL;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
EVM_AddrLookupData::EVM_AddrLookupData( int        the_NumRows,
                                        int        the_NumCols,
                                        int        the_sizeOfX,
                                        const int* the_XValue,
                                        int        the_sizeOfY,
                                        const int* the_YValue,
                                        int        the_sizeOfZ,
                                        const int* the_ZValue,
                                        int        the_sizeOfQ,
                                        const int* the_QValue,
                                        int        the_sizeOfR,
                                        const int* the_Row,
                                        int        the_sizeOfC,
                                        const int* the_Col )
   : NumRows( the_NumRows ),
     NumCols( the_NumCols ),
     sizeOfX( the_sizeOfX ),
     XValues( the_XValue ),
     sizeOfY( the_sizeOfY ),
     YValues( the_YValue ),
     sizeOfZ( the_sizeOfZ ),
     ZValues( the_ZValue ),
     sizeOfQ( the_sizeOfQ ),
     QValues( the_QValue ),
     sizeOfR( the_sizeOfR ),
     Rows( the_Row ),
     sizeOfC( the_sizeOfC ),
     Cols( the_Col )
{}

//------------------------------------------------------------------------------
EVM_AddrLookupData::~EVM_AddrLookupData()
{
   NumRows = 0;
   NumCols = 0;
   sizeOfX = 0;
   XValues = NULL;
   sizeOfY = 0;
   YValues = NULL;
   sizeOfZ = 0;
   ZValues = NULL;
   sizeOfQ = 0;
   QValues = NULL;
   sizeOfR = 0;
   Rows    = NULL;
   sizeOfC = 0;
   Cols    = NULL;
}

//------------------------------------------------------------------------------
int EVM_AddrLookupData::numberOfIndexes() const
{
   int sizeOfAry[] = { sizeOfX,
                       sizeOfY,
                       sizeOfZ,
                       sizeOfQ,
                       sizeOfR,
                       sizeOfC };

   int max = -1;
   for( int ii = 0; ii < 6; ++ii )
   {
      max = sizeOfAry[ii];

      // when it is not a single values, all the rest of arrays must have the
      // same amount of indexes or 1
      if( max > 1 )
         for( int jj = ii+1; jj < 6; ++jj )
            if(( sizeOfAry[jj] > 1 ) && ( sizeOfAry[jj] != max ))
               return -1;
   }

   return max;
}

//==============================================================================
struct AddrLkupElement
{
      int        my_size;  // the number of elements of the array
      const int* my_array;
      unsigned   my_max;   // the number of possible values of bus (encoded)
};

//------------------------------------------------------------------------------
bool EVM_AddrLookupData::isAnyValueWithinRange( EV_MemoryDescriptor* the_md ) const
{
   if( the_md == NULL ) return false;

   AddrLkupElement elem[] = { { sizeOfX,
                                XValues,
                                the_md->BusSizeOfFieldChar( 'X' ) },

                              { sizeOfY,
                                YValues,
                                the_md->BusSizeOfFieldChar( 'Y' ) },

                              { sizeOfZ,
                                ZValues,
                                the_md->BusSizeOfFieldChar( 'Z' ) },

                              { sizeOfQ,
                                QValues,
                                the_md->BusSizeOfFieldChar( 'Z' ) },

                              { sizeOfR,
                                Rows,
                                static_cast<unsigned int>(NumRows) },

                              { sizeOfC,
                                Cols,
                                static_cast<unsigned int>(NumCols) },

                              { 0, NULL, 0U } };

   for( int ii = 0; elem[ii].my_array; ++ii )
   {
      unsigned max = elem[ii].my_max;
      if( max >= 0 ) max = 1 << elem[ii].my_max;
      for( int jj = 0; jj < elem[ii].my_size; ++jj )
         if( !(( 0 <= elem[ii].my_array[jj] ) && ( elem[ii].my_array[jj] < max )))
            return false;
   }

   return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
boolean EV_MemoryDescriptor::SetAddressLookup( const EVM_AddrLookupData& the_data )
{
   // Since both NumRows and NumCols are already encoded value.
   if( !PackedAddrs.GetRowCol().Config( the_data.NumRows, the_data.NumCols ))
      return FALSE;

   // six arrays must either have the same amount of indexes or a single index.
   int max = the_data.numberOfIndexes();
   if( max < 0 ) return FALSE;

   int numLog = 1 << PackedAddrs.GetXYZD().GetNumBits();
   int numPhy = 1 << PackedAddrs.GetRowCol().GetNumBits();

   LogToPhys.Zap();
   LogToPhys.PreSize( numLog );

   PhysToLog.Zap();

   for( int ii = 0; ii < max; ++ii )
   {
      int xVal = (( ii < the_data.sizeOfX ) ? the_data.XValues[ii] : the_data.XValues[0] );
      int yVal = (( ii < the_data.sizeOfY ) ? the_data.YValues[ii] : the_data.YValues[0] );
      int zVal = (( ii < the_data.sizeOfZ ) ? the_data.ZValues[ii] : the_data.ZValues[0] );
      int qVal = (( ii < the_data.sizeOfQ ) ? the_data.QValues[ii] : the_data.QValues[0] );
      int rVal = (( ii < the_data.sizeOfR ) ? the_data.Rows[ii] : the_data.Rows[0] );
      int cVal = (( ii < the_data.sizeOfC ) ? the_data.Cols[ii] : the_data.Cols[0] );

      unsigned logcode = PackedAddrs.GetXYZD().Pack( xVal, yVal, zVal, qVal );
      unsigned phycode = PackedAddrs.GetRowCol().Pack( rVal, cVal );
      LogToPhys[logcode] = phycode;
   }

   ResetStatus( EVMD_NeedsLookup );
   SetStatus( EVMD_LookupUsed );
   return TRUE;
}

/* ***************************************************************************** */
#if defined(PHASE_EXEC_LIB)

#include <neu_Redundancy.hxx>

class ev_RedundancyWrapper {
    public:
	ev_RedundancyWrapper ();
	~ev_RedundancyWrapper ();

	void SetRed (int mem, int which, neu_DefaultRedundancy *red);
	neu_DefaultRedundancy *GetRed (int mem, int which) const;
	int NumRed (int mem) const;

	void Zap (int mem);
	void Zap ();
	void PreSize (int mem, int num);
    private:
	VIntPtr2dArray Arr;
};

ev_RedundancyWrapper::
ev_RedundancyWrapper () : Arr (BASE_SHMINFO,0)
{
}

ev_RedundancyWrapper::
~ev_RedundancyWrapper ()
{
    Zap ();
}

void ev_RedundancyWrapper::
SetRed (int mem, int which, neu_DefaultRedundancy *red)
{
    if ((mem >= 0) && (which >= 0))
	Arr[mem][which] = (intptr_t) red;
}


int ev_RedundancyWrapper::
NumRed (int mem) const
{
    if ((mem >= 0) && (mem < Arr.GetSize ()))
	return ((ev_RedundancyWrapper *) this) -> Arr[mem].LargestDefined () + 1;
    return 0;
}

void ev_RedundancyWrapper::
Zap (int mem)
{
    if ((mem >= 0) && (mem < Arr.GetSize ())) {
	int num = Arr[mem].LargestDefined () + 1;
	neu_DefaultRedundancy **arr = (neu_DefaultRedundancy **) Arr[mem].GetArray ();
	for (int ii = 0; ii < num; ii++) {
	    if (arr[ii] != NULL) {
		delete arr[ii];
		arr[ii] = NULL;
	    }
	}
	Arr[mem].Zap ();
    }
}

void ev_RedundancyWrapper::
Zap ()
{
    int num = Arr.LargestDefined () + 1;
    for (int ii = 0; ii < num; ii++)
	Zap (ii);
    Arr.Zap ();
}

void ev_RedundancyWrapper::
PreSize (int mem, int num)
{
    if ((mem >= 0) && (num >= 0))
	Arr[mem].PreSize (num);
}

static ev_RedundancyWrapper *ev_DefaultRedundancy = NULL;

static ev_RedundancyWrapper &GetDefRed ()
{
    if (ev_DefaultRedundancy == NULL) {
	ev_DefaultRedundancy = new ev_RedundancyWrapper ();
	tr_assert (ev_DefaultRedundancy != NULL);
    }
    return *ev_DefaultRedundancy;
}

#endif		/* #if defined(PHASE_EXEC_LIB) */
/* ***************************************************************************** */

enum evM_RedSetupDataT {
    EVM_NumRedSetups,
    EVM_NumRowRepairs,
    EVM_NumColRepairs,
    EVM_StartRedSetups
};

EVM_RedundancySetup *EV_MemoryDescriptor::
GetRedundancySetup (int sectindex, int &num_setups, int &numr, int &numc) const
{
    if ((sectindex >= 0) && (sectindex < ((EV_MemoryDescriptor *) this) -> CachedRed.GetSize ())) {
	num_setups = CachedRed[sectindex][EVM_NumRedSetups];
	if (num_setups > 0) {
	    numr = CachedRed[sectindex][EVM_NumRowRepairs];
	    numc = CachedRed[sectindex][EVM_NumColRepairs];
	    return (EVM_RedundancySetup *) &(CachedRed[sectindex].GetArray ()[EVM_StartRedSetups]);
	}
    }
    num_setups = 0;
    numr = 0;
    numc = 0;
    return NULL;
}

#define EV_MAX_NUM_SECT		4096
#define EV_MAX_NUM_RED		4096
#define EV_MAX_NUM_SUBS		512
#define EV_SECT_SHIFT		12
#define EV_SECT_MASK		0xFFF

void EV_MemoryDescriptor::
CheckDefaultRedundancy ()
{
#if defined(PHASE_EXEC_LIB)
    if (status & EVMD_RedundancyUsed) {
					/* Check to see if DefaultRedundancy is there. If
					   the array is being rebuilt or if Ev_exec got
					   restarted, the redundancy class holder will not
					   match the shared memory setup class. */
	if (GetDefRed ().NumRed (MemId) < 1) {
					/* Build Default redundancy */
	    int num_sects = 0;
	    evM_SectorSetup *Sects = GetSectorSetup (num_sects);    
	    fprintf (stdout, "Rebuilding default redundancy for MemoryDescriptor %s. Number sectors = %d.\n", 
				EV_NS (GetName ()), num_sects);

    	    int Rsize = 1 << AddrTransform.GetNumAddress (EVMD_ROW);
    	    int Csize = 1 << AddrTransform.GetNumAddress (EVMD_COL);
	    SubRegion Subs[EV_MAX_NUM_SUBS];
	    Spare SpareR[EV_MAX_NUM_RED];
	    Spare SpareC[EV_MAX_NUM_RED];
	    int NSubs = 0;
	    int NSpareR = 0;
	    int NSpareC = 0;
	    int SPIndex[EV_MAX_NUM_RED * 2];

	    for (int sect = 0; sect < num_sects; sect++) {
		int num_reds = 0;
		int numr, numc;
		EVM_RedundancySetup *Reds = GetRedundancySetup (sect, num_reds, numr, numc);
		if (num_reds > 0) {
		    Subs[NSubs].Area.Top = Sects[sect].Area.GetTop ();
		    Subs[NSubs].Area.Left = Sects[sect].Area.GetLeft ();
		    Subs[NSubs].Area.Bottom = Sects[sect].Area.GetBottom ();
		    Subs[NSubs].Area.Right = Sects[sect].Area.GetRight ();
		    Subs[NSubs].RowModulo = Sects[sect].RowMod;
		    Subs[NSubs].ColModulo = Sects[sect].ColMod;

		    for (int ii = 0; ii < num_reds; ii++) {
			for (int zz = 0; zz < ii; zz++) {
			    if (Reds[zz] == Reds[ii]) {
				int oind = SPIndex[zz];
				if (oind >= 0) {
				    Spare *sp1 = (oind & 0x10000) ? &SpareC[oind & 0xFFFF] : &SpareR[oind];
				    sp1 -> NumberSpares++;
				    continue;
				}
			    }
			}
			SPIndex[ii] = (Reds[ii].IsColElement) ? 0x10000 | NSpareC : NSpareR;
			Spare *spare = (Reds[ii].IsColElement) ? &SpareC[NSpareC++] : &SpareR[NSpareR++];
			spare -> Handle = (sect << EV_SECT_SHIFT) | ii;	/* Gives us a pointer back into our data */
			spare -> NumberSpares = 1;
			if (TR_DEBUG (TR_APG_SELECT, BIT_20, 0))
			    spare -> NumberSpares = 2;
			spare -> VSize = Reds[ii].NRows;
			spare -> HSize = Reds[ii].NCols;
			spare -> RepairArea.Top = Reds[ii].Area.GetTop ();
			spare -> RepairArea.Left = Reds[ii].Area.GetLeft ();
			spare -> RepairArea.Bottom = Reds[ii].Area.GetBottom ();
			spare -> RepairArea.Right = Reds[ii].Area.GetRight ();
		    }
		    NSubs++;
		}
	    }
	    if (NSubs > 0) {
		RegionConfig RConf;
		RConf.NumSubs = NSubs;
		RConf.VSize = Rsize;
		RConf.HSize = Csize;
		RConf.Subs = Subs;
		RConf.NumSpareRows = NSpareR;
		RConf.SpareRows = SpareR;
		RConf.NumSpareCols = NSpareC;
		RConf.SpareCols = SpareC;

		neu_DefaultRedundancy *dred = new neu_DefaultRedundancy ();
		tr_assert (dred != NULL);
		GetDefRed ().SetRed (MemId, 0, dred);
		dred -> Config (RConf);
	    }
	}
    }
#endif 			/* #if defined(PHASE_EXEC_LIB) */
}

boolean EV_MemoryDescriptor::
ResolveRedundancy ()
{
#if defined(PHASE_EXEC_LIB)
    if (status & EVMD_RedundancyDirty) {
	if ((RepairSolution == EVM_Default) || (RepairSolution == EVM_DefaultNoTerm)) {
					/* Delete old versions */
	    CachedRed.Zap ();
	    GetDefRed ().Zap (MemId);
	    ResetStatus (EVMD_RedundancyUsed);
					/* Sort the redundant element records into Sectors */
				/* Get sectors and ready for sort */
	    int num_sects = 0;
	    evM_SectorSetup *Sects = GetSectorSetup (num_sects);    
	    if ((num_sects > 0) && (Sects != NULL)) {
	    	(void) CachedRed[num_sects];
	    	GetDefRed ().PreSize (MemId, num_sects);
	    	int RIndexes[EV_MAX_NUM_RED];
	    	int SIndexes[EV_MAX_NUM_RED];
	    	int SUsage[EV_MAX_NUM_SECT];
	    	memset (SUsage, char (0), num_sects * sizeof (int));
	    	int INum = 0;

				/* Walk through redundancy defs and sort them into sector setups */
	    	int num_reds = NumRedundancyDef ();
	    	int ii = 0;
	    	for ( ii = 0; ii < num_reds; ii++) {
		    const EVM_RedundancyDef *RDef = GetRedundancyDef (ii);
		    if ((RDef != NULL) && (RDef -> Complete ())) {
			EVM_Rect RRect;
			RRect.Set (RDef -> GetTopLeft (), RDef -> GetBotRight ());
			int snum = -1;
			for (int sect = 0; sect < num_sects; sect++) {
			    if (RRect <= Sects[sect].Area) {
				snum = sect;
				break;
			    }
			}
			if ((snum >= 0) && (snum < EV_MAX_NUM_SECT)) {
			    RIndexes[INum] = ii;
			    SIndexes[INum++] = snum;
			    SUsage[snum]++;
			}
		    }
		}

				/* Generate the redundancy Cache, indexed by sector setup index */
		CachedSectors[EVM_NumRepairSols] = INum;
		if (INum > 0) {
		    for (int sect = 0; sect < num_sects; sect++) {
			if (SUsage[sect] > 0) {
			    CachedRed[sect].PreSize (EVM_StartRedSetups + 
					(SUsage[sect] * (sizeof (EVM_RedundancySetup) / sizeof (int))));
			    int *RArr = CachedRed[sect].GetArray ();
			    tr_assert (RArr != NULL);
			    RArr[EVM_NumRedSetups] = SUsage[sect];
			    RArr[EVM_NumRowRepairs] = 0;
			    RArr[EVM_NumColRepairs] = 0;
			    EVM_RedundancySetup *RSetup = (EVM_RedundancySetup *) &RArr[EVM_StartRedSetups];
			    int cnt = 0;
			    for (ii = 0; ii < INum; ii++) {
				if (SIndexes[ii] == sect) {
				    const EVM_RedundancyDef *RDef = GetRedundancyDef (RIndexes[ii]);
				    tr_assert (RDef != NULL);
				    RDef -> StuffSetup (RIndexes[ii], RSetup[cnt], Sects[sect]);
				    if (RSetup[cnt].IsColElement)
					RArr[EVM_NumColRepairs]++;
				    else
					RArr[EVM_NumRowRepairs]++;
				    cnt++;
				}
			    }
			}
		    }
		    SetStatus (EVMD_RedundancyUsed);
		}
	    }
	}
	ResetStatus (EVMD_RedundancyDirty);
    }
    CheckDefaultRedundancy ();		/* It's possible Ev_exec got reset under us */
#endif 			/* #if defined(PHASE_EXEC_LIB) */
    return TRUE;
}

#if defined(PHASE_EXEC_LIB)
#endif


/* ***************************************************************************** */

boolean EV_MemoryDescriptor::
GenerateLookups () const
{
    if ((GetStatus () & EVMD_NeedsLookup) == 0)
	return TRUE;
    double start = ev_GetTime ();
    EV_MemoryDescriptor *Ptr = (EV_MemoryDescriptor *) this;
    Ptr -> LogToPhys.Zap ();
    Ptr -> PhysToLog.Zap ();

    int Xbits=0, Ybits=0, Zbits=0, Dsize = 0;
    (void) GetFLMYSizes (Xbits, Ybits, Zbits, Dsize);
    int Dbits = 0;
    int ii = 0; 
    for ( ii = 0; ii < EVMD_MAX_DATA_BIT; ii++)
        if ((1 << ii) >= Dsize)
            break;
    Dbits = ii;
    int Xsize = (1 << Xbits);
    int Ysize = (1 << Ybits);
    int Zsize = (1 << Zbits);
    if (Ptr -> PackedAddrs.GetXYZD ().Config (Xbits, Ybits, Zbits, Dbits) == FALSE)
	return FALSE;

    int Rsize = AddrTransform.GetNumAddress (EVMD_ROW);
    int Csize = AddrTransform.GetNumAddress (EVMD_COL);
    void (*transform)(int, int, int, int, int, int, unsigned32 &, unsigned32 &) = NULL;

    if ((Rsize + Csize) < 1) {		/* They didn't define a lookup, let's get out of here! */
    	Ptr -> ResetStatus (EVMD_NeedsLookup);
	return TRUE;
    }
					/* See if the user defined lookup table was supplied */
    FILE *user_file = GetLookupFilePtr (TRUE);
    if (user_file != NULL) {
	return Ptr -> ParseLookupFile (user_file);
    }

#if defined(PHASE_EXEC_LIB)
    fprintf (stdout, "Generating Logical to Physical Lookup for MemoryDescriptor %s.\n", GetFullName ());
#endif

					/* Get ready to generate the lookup file */
    if (Ptr -> PackedAddrs.GetRowCol ().Config (Rsize, Csize) == FALSE)
	return FALSE;
    int LogBits = PackedAddrs.GetXYZD ().GetNumBits ();
    int LogSize = 1 << LogBits;
    int PhyBits = PackedAddrs.GetRowCol ().GetNumBits ();
    int PhySize = 1 << PhyBits;
    if (Xsize == 0) Xsize = 1;
    if (Ysize == 0) Ysize = 1;
    if (Zsize == 0) Zsize = 1;
    if (Dsize == 0) Dsize = 1;
    Ptr -> LogToPhys.PreSize (LogSize);

    if (AddrTransform.Resolve () == FALSE)
	return FALSE;

					/* Walk the logical an generate both lookups */
    int Xreg = GetAddressPosition (EVMD_ADDRESS_FIELD_ATTR);
    int Yreg = GetAddressPosition (EVMD_SADDRESS_FIELD_ATTR);
    int Zreg = GetAddressPosition (EVMD_BANK_FIELD_ATTR);
    int Dreg = GetAddressPosition (EVMD_DATA_ADDR_FIELD);
    int *DALookup = DataAddress.Resolve (Dsize);
    for (int xa = 0; xa < Xsize; xa++) {
        Ptr -> SetRegister (Xreg, xa);
	for (int ya = 0; ya < Ysize; ya++) {
	    Ptr -> SetRegister (Yreg, ya);
	    for (int za = 0; za < Zsize; za++) {
		Ptr -> SetRegister (Zreg, za);
		for (int da = 0; da < Dsize; da++) {
		    int rda = DALookup[da];
		    Ptr -> SetRegister (Dreg, rda);
		    unsigned32 ra = 0;
		    unsigned32 ca = 0;
		    unsigned32 logcode = PackedAddrs.GetXYZD ().Pack (xa, ya, za, da);
		    unsigned32 phycode = 0;
		    if (transform != NULL) {	/* default transform */
			transform (xa, Xbits, ya, Ybits, za, rda, ra, ca);
			phycode = PackedAddrs.GetRowCol ().Pack (ra, ca);
		    }
		    else {			/* user defined transform */
			AddrTransform.GetLookup (ra, ca);
			phycode = PackedAddrs.GetRowCol ().Pack (ra, ca);
		    }
		    LogToPhys[logcode] = phycode;
		    TR_DEBUG9 (TR_APG_SELECT, BIT_16, 0, 
			"    X%02d:Y%02d:Z%02d:D%02d (%02d) = R%03d, C%03d .. Phy %08X, Log %08X",
			xa, ya, za, da, rda, ra, ca, phycode, logcode);
		}
	    }
	}
    }

    double stop = ev_GetTime ();
    TR_DEBUG2  (APG_SELECT, BIT_8, 0, "GenerateLookups () for %s took %sS", 
		GetFullName (), feng (stop - start, 0));
#if defined(PHASE_EXEC_LIB)
    fprintf (stdout, "X = %d (%d), Y = %d (%d), Z = %d (%d), DA = %d (%d), Row = %d (%d), Column = %d (%d).\n",
	Xbits, Xsize, Ybits, Ysize, Zbits, Zsize, Dbits, Dsize, Rsize, (1 << Rsize), Csize, (1 << Csize));
#endif
    Ptr -> ResetStatus (EVMD_NeedsLookup);
    Ptr -> SetStatus (EVMD_LookupUsed);
    return TRUE;
}

int EV_MemoryDescriptor::
GetFLMYSizes (int &Xsize, int &Ysize, int &Zsize, int &Dsize) const
{
    EV_MemoryDescriptor *Ptr = (EV_MemoryDescriptor *) this;
    					/* Program the bit packing structure */
    int bsize = bus_descriptor_array.LargestDefined () + 1;
    EVMD_BusDescriptorPtr *busses = (EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
    unsigned char AttrSizes['Z' - 'A' + 1];
    memset (AttrSizes, char (0), sizeof (AttrSizes));
    for (int ii = 0; ii < bsize; ii++) {
        EVMD_BusDescriptor *BDesc = busses[ii].dref ();
        if (BDesc != NULL) {
            char FA = BDesc -> FieldAttribute ();
            if ((FA >= EVMD_BASE_FIELD_ATTR) && (FA <= EVMD_LAST_FIELD_ATTR))
                AttrSizes[FA - EVMD_BASE_FIELD_ATTR] = BDesc -> BusSize ();
        }
    }
    Xsize = AttrSizes[EVMD_ADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR];
    Ysize = AttrSizes[EVMD_SADDRESS_FIELD_ATTR - EVMD_BASE_FIELD_ATTR];
    Zsize = AttrSizes[EVMD_BANK_FIELD_ATTR - EVMD_BASE_FIELD_ATTR];
    Dsize = AttrSizes[EVMD_OUTPUT_FIELD_ATTR - EVMD_BASE_FIELD_ATTR];
    return Xsize + Ysize + Zsize + Dsize;
}

enum evmd_LookupFields {
    EVMD_XLookup,
    EVMD_YLookup,
    EVMD_ZLookup,
    EVMD_DLookup,
    EVMD_RLookup,
    EVMD_CLookup,
    EVMD_MaxLookup
};

static const char *LookupHeaderNames[] = {
    "Xaddr",
    "Yaddr",
    "Zaddr",
    "Daddr",
    "Raddr",
    "Caddr",
    "addr"
};

void EV_MemoryDescriptor::
SaveLookupToFile (const char *file_name) const
{
    if ((file_name != NULL) && (strlen (file_name) > 0)) {
    	FILE *fp = GetLookupFilePtr (FALSE, file_name);
	if ((fp != NULL) &&  GenerateLookups ()) {
	    int bus_sizes[EVMD_MaxLookup];
    	    PackedAddrs.GetXYZD ().GetFields (0xFFFFFFF, bus_sizes[EVMD_XLookup], 
			bus_sizes[EVMD_YLookup], bus_sizes[EVMD_ZLookup], bus_sizes[EVMD_DLookup]);
    	    PackedAddrs.GetRowCol ().GetFields (0xFFFFFFF, bus_sizes[EVMD_RLookup], bus_sizes[EVMD_CLookup]);
	    int findex[EVMD_MaxLookup];
	    int ii = 0;
	    for ( ii = 0; ii < EVMD_MaxLookup; ii++) {
		if (bus_sizes[ii] != 0) {
		    bus_sizes[ii]++;
		    findex[ii] = ii;
		}
		else
		   findex[ii] = -1;
	    }
					/* Write out header names */
	    for (ii = 0; ii < EVMD_MaxLookup; ii++) {
		if (findex[ii] >= 0)
		    fprintf (fp, "%s\t", LookupHeaderNames[ii]);
	    }
	    fprintf (fp, "\n");
					/* Write out bus sizes */
	    for (ii = 0; ii < EVMD_MaxLookup; ii++) {
		if (findex[ii] >= 0)
		    fprintf (fp, "%d\t", bus_sizes[ii]);
	    }
	    fprintf (fp, "\n");
					/* Write out the data */
	    int data[EVMD_MaxLookup];
	    int log_size = LogToPhys.LargestDefined () + 1;
	    for (int zz = 0; zz < log_size; zz++) {
		PackedAddrs.GetXYZD ().GetFields (zz, data[EVMD_XLookup], data[EVMD_YLookup],
				data[EVMD_ZLookup], data[EVMD_DLookup]);
		PackedAddrs.GetRowCol ().GetFields (LogToPhys[zz], data[EVMD_RLookup], data[EVMD_CLookup]);
	    	for (ii = 0; ii < EVMD_MaxLookup; ii++) {
		if (findex[ii] >= 0)
		    fprintf (fp, "%d\t", data[ii]);
	    	}
	    	fprintf (fp, "\n");
	    }
	}
   	if (fp != NULL)
	    fclose (fp);
    }
}

static unsigned32 evM_GetEncodedValue (unsigned32 decoded)
{
    for (int ii = 0; ii < 32; ii++)
        if ((1 << ii) >= decoded)
            return ii;
    return 32;
}

boolean EV_MemoryDescriptor::
ParseLookupFile (FILE *fp)
{
    boolean ret = TRUE;
    tr_assert (fp != NULL);
#if defined(PHASE_EXEC_LIB)
    fprintf (stdout, "Loading Lookup for MemoryDescriptor %s from %s\n", GetFullName (), EV_NS (LookupFile.GetString ()));
#endif
    int Xbits=0, Ybits= 0 , Zbits= 0, Dsize=0;
    (void) GetFLMYSizes (Xbits, Ybits, Zbits, Dsize);
				/* Calculate data address range */
    //int Dbits = 0;
    int ii = 0;
    for ( ii = 0; ii < EVMD_MAX_DATA_BIT; ii++)
	if ((1 << ii) >= Dsize)
	    break;
    //Dbits = ii;
				/* Parse file header */
    boolean HeaderFound = FALSE;
    char buff[8192];
    char *ptr = NULL;
    int num_fields = 0;
    int field_offsets[EVMD_MaxLookup];
    memset (field_offsets, char (-1), sizeof (field_offsets));
    int user_sizes[EVMD_MaxLookup];
    memset (user_sizes, char (0), sizeof (user_sizes));
    char* l;
    while ((HeaderFound == FALSE) && ((ptr = fgets (buff, sizeof (buff), fp)) !=  NULL)) {
	if ((buff[0] != '#') && (strstr (buff, LookupHeaderNames[EVMD_MaxLookup]) != NULL)) {
	    char *tok = strtok_r (buff, "\t \n", &l);
	    while (tok != NULL) {
		switch (tok[0]) {
		    case 'X':		field_offsets[num_fields] = EVMD_XLookup; break;
		    case 'Y':		field_offsets[num_fields] = EVMD_YLookup; break;
		    case 'Z':		field_offsets[num_fields] = EVMD_ZLookup; break;
		    case 'D':		field_offsets[num_fields] = EVMD_DLookup; break;
		    case 'R':		field_offsets[num_fields] = EVMD_RLookup; break;
		    case 'C':		field_offsets[num_fields] = EVMD_CLookup; break;
		    default:
			break;
		}
		num_fields++;
		tok = strtok_r (NULL, "\t \n", &l);
	    }
	    HeaderFound = TRUE;
						/* Get the bus sizes from the user */
	    if ((ptr = fgets (buff, sizeof (buff), fp)) !=  NULL) {
		for (ii = 0; ii < num_fields; ii++) {
		    if (ii == 0)
			tok = strtok_r (buff, "\t \n", &l);
		    else
			tok = strtok_r (NULL, "\t \n", &l);
		    if (tok != NULL)
			user_sizes[field_offsets[ii]] = atoi (tok);
		}
	    }
	}
    }
						/* Get ready to parse the rest of the file */
    if (PackedAddrs.GetRowCol ().Config (evM_GetEncodedValue (user_sizes[EVMD_RLookup]), 
					 evM_GetEncodedValue (user_sizes[EVMD_CLookup])) == FALSE)
	ret = FALSE;
    int NumLog = 1 << PackedAddrs.GetXYZD ().GetNumBits ();
    int NumPhy = 1 << PackedAddrs.GetRowCol ().GetNumBits ();
    LogToPhys.Zap ();
    LogToPhys.PreSize (NumLog);
    PhysToLog.Zap ();

						/* Parse the rest of the file */
    int addrs[EVMD_MaxLookup];
    char *tok = NULL;
    while ((ptr = fgets (buff, sizeof (buff), fp)) !=  NULL) {
	if (buff[0] != '#') {
    	    memset (addrs, char (0), sizeof (addrs));
	    for (ii = 0; ii < num_fields; ii++) {
		if (ii == 0)
		    tok = strtok_r (buff, "\t \n", &l);
		else
		    tok = strtok_r (NULL, "\t \n", &l);
		if (tok != NULL) {
		    int val = atoi (tok);
		    int foff = field_offsets[ii];
		    if ((val >= 0) && (val < user_sizes[foff]))
		    	addrs[foff] = val;
		}
	    }
	    unsigned32 logcode = PackedAddrs.GetXYZD ().Pack (addrs[EVMD_XLookup], addrs[EVMD_YLookup], 
					 		addrs[EVMD_ZLookup], addrs[EVMD_DLookup]);
	    unsigned32 phycode = PackedAddrs.GetRowCol ().Pack (addrs[EVMD_RLookup], addrs[EVMD_CLookup]);
	    LogToPhys[logcode] = phycode;
	}
    }
    fclose (fp);
    if (ret) {
    	ResetStatus (EVMD_NeedsLookup);
    	SetStatus (EVMD_LookupUsed);
    }
    return ret;
}

FILE *EV_MemoryDescriptor::
GetLookupFilePtr (boolean rd, const char *file_name) const
{
    FILE *ret = NULL;

    if (file_name == NULL)
    	file_name = LookupFile.GetString ();
    if ((file_name != NULL) && (strlen (file_name) > 0)) {

      char   scrampathname[4096];    // The full user supplied path and file name
      char   scrampath[4096];        // The path alone
      char   scramname[4096];        // The file name alone
      char * cptr;

	strcpy(scrampathname, file_name);
	cptr = strrchr(scrampathname, '/');
	if(NULL != cptr) {
	    *cptr = '\0';
	    ++cptr;
	    strcpy(scrampath, scrampathname);
	    strcpy(scramname, cptr);
	}
    else {
        strcpy(scrampath, ".");
	strcpy(scramname, scrampathname);
        }
	// scrampath is an offset to the default path
        SharedMemory::lock shmLock;
	const char * full_path = ResolveObjectFile(scramname, scrampath, rd, GetAIODefaultPath());

	if (full_path)
	{
	    if (rd)
		ret = fopen(full_path, "r");
	    else
		ret = fopen(full_path, "w");
	}
    }

    return ret;
}

void EV_MemoryDescriptor::
SetLookupFileName (const char *file_name)
{
    if (file_name != NULL)
	LookupFile.strcpy (file_name, BASE_SYMBOL_SHMINFO);
    else
	LookupFile.SetNull();
    SetStatus (EVMD_NeedsLookup);
}

const char * EV_MemoryDescriptor::
GetLookupFileName () const
{
    return LookupFile.GetStringSafe ();
}

boolean EV_MemoryDescriptor::
GetPhysical (int xval, int yval, int zval, int dval, int &row, int &col) const
{
    if (status & EVMD_LookupUsed) {
    	unsigned32 logcode = PackedAddrs.GetXYZD ().Pack (xval, yval, zval, dval);
    	unsigned32 phycode = LogToPhys[logcode];
    	PackedAddrs.GetRowCol ().GetFields (phycode, row, col);
    	return TRUE;
    }
    row = col = 0;
    return FALSE;
}


EVm_BitLookup *EV_MemoryDescriptor::
GetLookupInfo (int &numbits)
{
    numbits = CacheData[EVm_NumBits];
    if (numbits > 0)
	return (EVm_BitLookup *) &CacheData[EVm_StartLookup];
    return NULL;
}

static struct {
    char FA;
    int Offset;
    int NBits;
} evAddrBitPositions[] = {
    {	EVMD_ADDRESS_FIELD_ATTR,	0,				EVMD_MAX_ADDRESS_BIT	},
    {	EVMD_SADDRESS_FIELD_ATTR,	EVMD_MAX_ADDRESS_BIT,		EVMD_MAX_ADDRESS_BIT	},
    {	EVMD_DATA_ADDR_FIELD,		EVMD_MAX_ADDRESS_BIT * 2, 	EVMD_MAX_ADDRESS_BIT	},
    {	EVMD_BANK_FIELD_ATTR,		EVMD_MAX_ADDRESS_BIT * 3, 	EVMD_MAX_ADDRESS_BIT	}
};

int EV_MemoryDescriptor::
GetAddressPosition (char FAttr) const
{
    for (int ii = 0; ii < EV_DIM (evAddrBitPositions); ii++)
	if (evAddrBitPositions[ii].FA == FAttr)
	    return ii;
    return -1;
}

int EV_MemoryDescriptor::
GetBitNumber (int lookup_bit, char &Faddr) const
{
    for (int ii = 0; ii < EV_DIM (evAddrBitPositions); ii++) {
        int bit = lookup_bit - evAddrBitPositions[ii].Offset;
        if ((bit >= 0) && (bit < evAddrBitPositions[ii].NBits)) {
            Faddr = evAddrBitPositions[ii].FA;
            return bit;
        }
    }
    Faddr = EVMD_NULL;
    return -1;
}


int EV_MemoryDescriptor::
LookupAddressBitFromTermNum(const int term_num, const char FieldAttr) const
{
  for (int ii = 0; ii < EV_DIM (evAddrBitPositions); ii++) {
     if (evAddrBitPositions[ii].FA == FieldAttr)
		return evAddrBitPositions[ii].Offset + term_num;
  }
  return -1;
}


int EV_MemoryDescriptor::
LookupAddressBit (char *str) const
{
    EVMD_BitIdentifier Bit;
    if (Bit.SetBitIdentifier (str, ((EV_MemoryDescriptor *) this))) {
	char FieldAttr = Bit.FieldAttribute ();
	for (int ii = 0; ii < EV_DIM (evAddrBitPositions); ii++)
	    if (evAddrBitPositions[ii].FA == FieldAttr)
		return evAddrBitPositions[ii].Offset + Bit.BitNumber ();
    }
    return -1;
}

int EV_MemoryDescriptor::
GetBitValue (int LookupBit) const
{
    int slot = LookupBit >> 4;
    if (slot < EV_DIM (evAddrBitPositions))
	return (AddrRegisters[slot] >> (LookupBit & 0xF)) & 1;
    return 0;
}

void EV_MemoryDescriptor::
SetRegister (int reg, int value)
{
    if ((reg >= 0) && (reg < EV_DIM (evAddrBitPositions)))
	AddrRegisters[reg] = value;
}


void EV_MemoryDescriptor::
SetRegisterBit (int num_terms, int term_array[], unsigned32 value)
{
  int index = 0;
  for(index=0; index<num_terms; index++) {
    // Go thru each term of the array and set the bit from value
    int current_term = term_array[index];
    // get the position of the term
    int slot = current_term / EVMD_MAX_ADDRESS_BIT;
    unsigned32 bit_mask = 1 << (current_term % EVMD_MAX_ADDRESS_BIT);

    if(value & (1 << index)) { // walk the value to find the setting for each term
      // set the bit
      AddrRegisters[slot] |= bit_mask;
    }
    else {
      // clear the bit
      AddrRegisters[slot] &= (~bit_mask);
    } 
  }     
}



#if defined(PHASE_EXEC_LIB)

/**************************************************************************
                        EV_MemoryDescriptor::Uses32ChanMode
 *************************************************************************/
boolean EV_MemoryDescriptor::
Uses32ChanMode(int size, EVMD_BusDescriptorPtr *array) {
    boolean uses32ChanMode = FALSE;
    for (int ii = 0; ii < size; ii++) {
        EVMD_BusDescriptor *bus_desc = array[ii].dref ();
        if (bus_desc != NULL) {
	    const EV_Pgid &pgid = bus_desc ->GetPgid();
	    if (pgid.Valid()) {
		const ev_SiteInfo& loaded_sites = EV_CURTP -> GetLoadedSites ();
		evTestChAttr pin_attrs = EV_CURTP->GetPinAttr (pgid, loaded_sites);
		if (pin_attrs.IsAttrFlagSet(evAttr_MD32CH) == TRUE) {
		    uses32ChanMode = TRUE;
		    break;
		}
	    }
	}
    }
    return uses32ChanMode;
}

/**************************************************************************
                        EV_MemoryDescriptor::HasInvalidUinst
 *************************************************************************/
boolean EV_MemoryDescriptor::
HasInvalidUinst(int size, EVMD_BusDescriptorPtr *array) {

    if (array == NULL || size < 1)
	return FALSE;

    // Some instructions are not valid for 32 channel mode.
    if(!Uses32ChanMode(size, array))
	return FALSE;

    // DEFG are not supported in 32 channel mode
    static const unsigned int D = 0x0001;
    static const unsigned int E = 0x0002;
    static const unsigned int F = 0x0004;
    static const unsigned int G = 0x0008;

    // Z is not supported in 32 channel mode except for SVM mode
    static const unsigned int Z = 0x0010;
    
    unsigned int invalidUinst = 0;    

    EVP_ExecutionMode execMode =  EV_CURTP -> GetActiveExecutionContext ();

    for (int ii = 0; ii < size; ii++) {
	EVMD_BusDescriptor *bus_desc = array[ii].dref ();
	if (bus_desc != NULL) {
	    char fa = bus_desc -> FieldAttribute ();
	    if ((fa == EVMD_ADDRESS_FIELD_ATTR) || (fa == EVMD_SADDRESS_FIELD_ATTR)) // X or Y
		continue;
	    if (fa == EVMD_DATA_FIELD_ATTR)
		invalidUinst |= D;
	    else if (fa == EVMD_EDATA_FIELD_ATTR)
		invalidUinst |= E;
	    else if (fa == EVMD_FDATA_FIELD_ATTR)
		invalidUinst |= F;
	    else if (fa == EVMD_GDATA_FIELD_ATTR)
		invalidUinst |= G;
	    else if ((fa == EVMD_BANK_FIELD_ATTR) && (execMode != EVP_ExecuteNormal))
		invalidUinst |= Z;
	}
    }

    // Only issue the error message once
    if ((status & EVMD_ShowInvalidUinstrErr) && (invalidUinst)) {
	int bufLen;
	char errBuff[512] = "";
	
	if ( invalidUinst & (D|E|F|G)) { 
	    bufLen = sprintf(errBuff, "Pattern %s uses the following APG resource(s) that are not supported in 32 channel mode: ", 
			     pattern_name ? pattern_name : "unknown");

	    if( invalidUinst & D)
		bufLen += sprintf(errBuff + bufLen, "D ");
	    if( invalidUinst & E)
		bufLen += sprintf(errBuff + bufLen, "E ");
	    if( invalidUinst & F)
		bufLen += sprintf(errBuff + bufLen, "F ");
	    if( invalidUinst & G)
		bufLen += sprintf(errBuff + bufLen, "G ");
	    
	    tr_error_handler(ERR_EVERROR, APG_SELECT, ERR_TR, "ERROR_1_STR", 0,
			     __FILE__, __LINE__, errBuff);
	}
	if ( invalidUinst & Z) { 
	    sprintf(errBuff, "Pattern %s uses the following APG resource that is not supported in 32 channel mode using DVM: "
		    "Z is supported in SVM mode only. ", 
		    pattern_name ? pattern_name : "unknown");

	    tr_error_handler(ERR_EVERROR, APG_SELECT, ERR_TR, "ERROR_1_STR", 0,
			 __FILE__, __LINE__, errBuff);
	}
	
	ResetStatus(EVMD_ShowInvalidUinstrErr); // Only issue the error message once
    }

    return invalidUinst ? TRUE : FALSE;

}

/**************************************************************************
    EV_MemoryDescriptor::getNameAndSiteFromTChan
 *************************************************************************/
void getNameAndSiteFromTChan(int size, EVMD_BusDescriptorPtr *array, const int t_pin, EV_String &name, ev_SiteNumber &site)
{
    name = "unknown";
    site = -1;

    
    if (array == NULL || size < 1)
	return;

    for (int ii = 0; ii < size; ii++) {
        EVMD_BusDescriptor *bus_desc = array[ii].dref ();
        if (bus_desc != NULL) {
	    const EV_Pgid &pgid = bus_desc ->GetPgid();
	    if (pgid.Valid()) {
		ev_SiteInfo &loaded_sites = EV_CURTP -> GetLoadedSites ();
		evPinIterator PGloop (pgid);
		int pin;
		while ((pin = PGloop.Next()) >= 0) {
		    evSinglePinIterator SPloop (pin, TRUE, &loaded_sites);
		    int channel = 0;
		    while ((channel = SPloop.Next ()) != TR_NULL_PIN) {
			if(channel == t_pin) {
			    EV_Pgid temp (pin);
			    name.sprintf("%s", temp.GetName());
			    site = SPloop.GetSite();
			    return;
			}
		    }
		}
	    }
	}
    }
}

/**************************************************************************
                        EV_MemoryDescriptor::Uses32BitModeAndDvm
 *************************************************************************/
boolean EV_MemoryDescriptor::
Uses32BitModeAndDvm(int size, EVMD_BusDescriptorPtr *array) {

    if (array == NULL || size < 1)
	return FALSE;

    // We are done if we are not using DVM mode.
    //
    EVP_ExecutionMode execMode =  EV_CURTP -> GetActiveExecutionContext ();
    if(execMode == EVP_ExecuteNormal)
	return FALSE;
    
    // We are done if we are not using a tester with more than 16 pins.
    //
    if(!Uses32ChanMode(size, array))
	return FALSE;

    // If we reached this point then we are using DVM and a tester with more than 16 pins.
    // 32 bit mode means that a patgen uses more than 4 pins.
    //
    boolean uses32BitModeAndDvm = FALSE;

    // Collect the tester channels
    std::vector<int> testerChans;
    for (int ii = 0; ii < size; ii++) {
        EVMD_BusDescriptor *bus_desc = array[ii].dref ();
        if (bus_desc != NULL) {
	    if (bus_desc -> FieldAttribute () != EVMD_OUTPUT_FIELD_ATTR) 
		continue;
	    GetBusDescriptorTesterChannels(bus_desc, testerChans);
	}
    }
    
    // Find the pin count for each patgen.
    // Note: For FX2-32 mode a patgen that uses pin i may also use pin i + 512. 
    // We mask the tester channel number with 0x1FF to map it to its patgen.
    int patGen;
    std::map<int, std::vector <int> > PatGens; // map <PatGen, ChannelVector >
    std::vector<int>::iterator vecIter;
    for (vecIter = testerChans.begin(); vecIter != testerChans.end(); ++vecIter) {
	patGen = (*vecIter & 0x1FF)/PINS_PER_PATI;
	PatGens[patGen].push_back(*vecIter);
	if(PatGens[patGen].size() > 4)
	    uses32BitModeAndDvm = TRUE; // Keep going so that we can report them all
    }

    // Only issue the error message once
    if ((status & EVMD_Show32BitModeAndDvmErr) && (uses32BitModeAndDvm)) {
	std::map<int, std::vector <int> >::iterator mapIter;
	
	for (mapIter = PatGens.begin(); mapIter != PatGens.end(); ++mapIter) {
	    if(mapIter->second.size() > 4) {
		std::sort(mapIter->second.begin(), mapIter->second.end()); // Get them in numerical order

		vecIter = mapIter->second.begin(); 

		int patgenPin0 = *vecIter & 0x1FC; // the first tester channel for this patgen
		int patgenPin3 = patgenPin0 + 3;
		int patgenPin4 = patgenPin0 + 512;
		int patgenPin7 = patgenPin0 + 512 + 3;
		int numUsedPins = mapIter->second.size();

		fprintf(stdout, "\nUnable to resolve Memory Descriptor %s for pattern generator group %d..%d, %d..%d (%d pins used)\n\n",
			EV_NS(GetName()), patgenPin0, patgenPin3, patgenPin4, patgenPin7, numUsedPins);

		fprintf(stdout, "The following pins are in error: \n\n");
		fprintf(stdout, "  Pin                         Site  Channel \n"); 
		fprintf(stdout, "  --------------------------  ----  ------- \n");
		for(; vecIter != mapIter->second.end(); ++vecIter) {
		    EV_String name;
		    ev_SiteNumber site;
		    getNameAndSiteFromTChan (size, array, *vecIter, name, site);
		    fprintf (stdout, "  %-26s  %4d  %7d\n", name.getString(), site, *vecIter);
		}
	    }
	}
	
	EV_String errorStr1;
	EV_String errorStr2;
	errorStr1.sprintf ("Unable to resolve Memory Descriptor %s. The channel assignments for this Memory Descriptor "
			   "have violated the DVM pattern execution rules for FX2 in 32 channel mode. "
			   "In this mode, the digital pattern generators can only support up to 4 (out of the 8 tester channels) "
			   "in fail memory capture mode.", EV_NS(GetName()));
	errorStr2.sprintf ("See transcript for additional details.");

	tr_error_handler (ERR_EVERROR, APG_SELECT, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__, errorStr1.getString(), errorStr2.getString());	
	ResetStatus(EVMD_Show32BitModeAndDvmErr); // Only issue the error message once
    }

    return uses32BitModeAndDvm;

}

/**************************************************************************
    EV_MemoryDescriptor::GetBusDescriptorTesterChannels
 *************************************************************************/
boolean EV_MemoryDescriptor::
GetBusDescriptorTesterChannels(EVMD_BusDescriptor *bus_desc, std::vector<int> &TesterChans)
{

    if (bus_desc != NULL) {
	const EV_Pgid &pgid = bus_desc ->GetPgid();
	if (pgid.Valid()) {
	    ev_SiteInfo &loaded_sites = EV_CURTP -> GetLoadedSites ();
	    evPinIterator PGloop (pgid);
	    int pin;
	    while ((pin = PGloop.Next()) >= 0) {
		evSinglePinIterator SPloop (pin, TRUE, &loaded_sites);
		int channel = 0;
		while ((channel = SPloop.Next ()) != TR_NULL_PIN) {
		    TesterChans.push_back(channel);
		}
	    }
	}
    }
    return (TesterChans.size() > 0);

}

/**************************************************************************
    EV_MemoryDescriptor::PatGensMixAPGDataFields
    Verify that patgens do not have a mix of 'D', 'E', 'F', and 'G' APG data fields
 *************************************************************************/
boolean EV_MemoryDescriptor::
PatGensMixAPGDataFields(int size, EVMD_BusDescriptorPtr *array) 
{

    if (array == NULL || size < 1)
	return FALSE;

    boolean patGensMixDataDescriptors = FALSE;

    // Collect the tester channels for each APG data field
    std::vector<int> D_TesterChans; std::vector<int> E_TesterChans; 
    std::vector<int> F_TesterChans; std::vector<int> G_TesterChans;

    int numDataDescriptors = 0;

    for (int ii = 0; ii < size; ii++) {
        EVMD_BusDescriptor *bus_desc = array[ii].dref ();
        if (bus_desc != NULL) {
	    char fa = bus_desc -> FieldAttribute ();

            if      (fa == EVMD_DATA_FIELD_ATTR) {
                if( GetBusDescriptorTesterChannels(bus_desc, D_TesterChans))
		    numDataDescriptors++;
            }
            else if (fa == EVMD_EDATA_FIELD_ATTR) {
                if( GetBusDescriptorTesterChannels(bus_desc, E_TesterChans))
		    numDataDescriptors++;
            }
            else if (fa == EVMD_FDATA_FIELD_ATTR) {
                if( GetBusDescriptorTesterChannels(bus_desc, F_TesterChans))
		    numDataDescriptors++;
            }
            else if (fa == EVMD_GDATA_FIELD_ATTR) {
                if( GetBusDescriptorTesterChannels(bus_desc, G_TesterChans))
		    numDataDescriptors++;
	    }
	}
    }

    if( TR_DEBUG (APG_SELECT, BIT_5, 0 )) {
        std::vector<int>::iterator iter;
        printf ("EV_MemoryDescriptor: APG data bus tester channels.\n\n"); 

        printf ("  Field 'D' NumTesterChans = %3zd TesterChans = { ", D_TesterChans.size());
        for (iter = D_TesterChans.begin(); iter != D_TesterChans.end(); ++iter) 
	    printf("%d ", *iter );
        printf ("}\n"); 

        printf ("  Field 'E' NumTesterChans = %3zd TesterChans = { ", E_TesterChans.size());
        for (iter = E_TesterChans.begin(); iter != E_TesterChans.end(); ++iter) 
	    printf("%d ", *iter );
        printf ("}\n"); 

        printf ("  Field 'F' NumTesterChans = %3zd TesterChans = { ", F_TesterChans.size());
        for (iter = F_TesterChans.begin(); iter != F_TesterChans.end(); ++iter) 
	    printf("%d ", *iter );
        printf ("}\n"); 

        printf ("  Field 'G' NumTesterChans = %3zd TesterChans = { ", G_TesterChans.size());
        for (iter = G_TesterChans.begin(); iter != G_TesterChans.end(); ++iter) 
	    printf("%d ", *iter );
        printf ("}\n\n"); 
    }

    // The typical case is no mix of data descriptors at all but
    // it is OK to have a mix as long as they are not mixed within a patgen.
    if (numDataDescriptors > 1) {
	// Note: For FX2-32 mode a patgen that uses pin i may also use pin i + 512. 
	// We mask the tester channel number with 0x1FF to map it to its patgen.
        int patGen;
	boolean FX2_32_mode = Uses32ChanMode(size, array);
        std::vector<int>::iterator vecIter;
        std::map<int, std::set<char> > PatGens; // map <PatGen, set<FieldChar> >
        std::map<int, std::set<char> >::iterator mapIter;

        for (vecIter = D_TesterChans.begin(); vecIter != D_TesterChans.end(); ++vecIter) {
	    patGen = (*vecIter & 0x1FF)/PINS_PER_PATI;
	    PatGens[patGen].insert('D');
	}

        for (vecIter = E_TesterChans.begin(); vecIter != E_TesterChans.end(); ++vecIter) {
	    patGen = (*vecIter & 0x1FF)/PINS_PER_PATI;
	    PatGens[patGen].insert('E');
	}

        for (vecIter = F_TesterChans.begin(); vecIter != F_TesterChans.end(); ++vecIter) {
	    patGen = (*vecIter & 0x1FF)/PINS_PER_PATI;
	    PatGens[patGen].insert('F');
	}

        for (vecIter = G_TesterChans.begin(); vecIter != G_TesterChans.end(); ++vecIter) {
	    patGen = (*vecIter & 0x1FF)/PINS_PER_PATI;
	    PatGens[patGen].insert('G');
	}

        // Check to see if any PatGen has a set with size > 1
        for (mapIter = PatGens.begin(); mapIter != PatGens.end(); ++mapIter) {
	    if (mapIter->second.size() > 1) {
		patGensMixDataDescriptors = TRUE;

		// Only issue the error messages once
		if (status & EVMD_ShowApgFieldErr) {
		
		    int bufLen;
		    char errBuff[256] = "";
		    int firstLowerChan = (mapIter->first)*PINS_PER_PATI;
		    int lastLowerChan = firstLowerChan + PINS_PER_PATI - 1;

		    if (!FX2_32_mode) {
			bufLen = sprintf(errBuff, 
					 "Only one APG data resource permitted per four channel group. "
					 "Tester channels %d to %d have 1 data resource "
					 "that's being assigned to multiple data bus descriptor fields: ", 
					 firstLowerChan, lastLowerChan);
		    }
		    else { // FX2-32 -> numPinsPerPatGen == 8
			bufLen = sprintf(errBuff, 
					 "Only one APG data resource permitted per eight channel group. "
					 "Tester channels %d to %d and %d to %d have 1 data resource "
					 "that's being assigned to multiple data bus descriptor fields: ", 
					 firstLowerChan, lastLowerChan, firstLowerChan+512, lastLowerChan+512);
		    }

		    std::set<char>::iterator charIter;
		    for (charIter = mapIter->second.begin(); charIter != mapIter->second.end(); ++charIter) 
			bufLen += sprintf(errBuff + bufLen, "%c ", *charIter);

		    tr_error_handler(ERR_EVERROR, APG_SELECT, ERR_TR, "ERROR_1_STR", 0,
				     __FILE__, __LINE__, errBuff);

		    ResetStatus(EVMD_ShowApgFieldErr); // Only issue the error message once
		}
	    }
	}
    }

    return patGensMixDataDescriptors;

}


/**************************************************************************
    EV_MemoryDescriptor::UsesLowerAndUpperPinsOnDiffApgDutPins
    Verify that if channels N and N+512 are used for APG then those 
    channels are assigned to the same DUT pin across sites. 
 *************************************************************************/
boolean EV_MemoryDescriptor::
UsesLowerAndUpperPinsOnDiffApgDutPins(int size, EVMD_BusDescriptorPtr *array)
{
#if NEEDS_MOVED_TO_XS_DRIVER
    if (array == NULL || size < 1)
	return FALSE;

    boolean usesLowerAndUpperPinsOnDiffApgDutPins = FALSE;

    // If 'Z' is used then we need check if we are using SVM mode.
    EVP_ExecutionMode execMode =  EV_CURTP -> GetActiveExecutionContext ();

    // Find the pins used for each lower/upper pin pair (pin i and pin i + 512) 
    std::map<int, std::vector<int> > lowerUpperPins; // map <lowerChn, vector<usedPins> >

    for (int ii = 0; ii < size; ii++) {
	EVMD_BusDescriptor *bus_desc = array[ii].dref ();
	if (bus_desc != NULL) {
	    // Only consider APG micro-instructions that are supported
	    // in 32 channel mode: 'X' or 'Y' or 'Z' in SVM mode.
	    char fa = bus_desc -> FieldAttribute ();
	    if ((fa == EVMD_ADDRESS_FIELD_ATTR) || // X
		(fa == EVMD_SADDRESS_FIELD_ATTR) || // Y
		(fa == EVMD_BANK_FIELD_ATTR) && (execMode == EVP_ExecuteNormal)) { // 'Z' in SVM mode

		const EV_Pgid &pgid = bus_desc ->GetPgid();
		if (pgid.Valid()) {
		    ev_SiteInfo &loaded_sites = EV_CURTP -> GetLoadedSites ();
		    evPinIterator PGloop (pgid);
		    int pin;
		    while ((pin = PGloop.Next()) >= 0) {
			evSinglePinIterator SPloop (pin, TRUE, &loaded_sites);
			int channel = 0;
			while ((channel = SPloop.Next ()) != TR_NULL_PIN) {			    
			    evTestChAttr *pconf = EV_CURTP -> GetTesterChannelAttr (channel);
			    // We only need to check FX2 card pins.
			    if(pconf->IsAttrFlagSet(evAttr_PECHD)) {
				int lowerChn = channel & 0x1FF; // map is indexed by lower tester channel number
				lowerUpperPins[lowerChn].push_back(pin); // Keep track of the used DUT pin number
				if(lowerUpperPins[lowerChn].size() > 1) { // Both lower and upper channels are used
				    if(lowerUpperPins[lowerChn][0] != lowerUpperPins[lowerChn][1]) { // Are they on the same DUT pin across sites?
					usesLowerAndUpperPinsOnDiffApgDutPins = TRUE;
				    }
				}
			    }
			}
		    }
		}
	    }
	    else { 
		// fa = 'D' or 'E' or 'F' or 'G' or 'Z' in DVM mode
		// We only need to check memory descriptors that are allowed for FX2
		usesLowerAndUpperPinsOnDiffApgDutPins = FALSE;
		break;
	    }
	}
    }

    if( TR_DEBUG (APG_SELECT, BIT_5, 0 )) {
	std::map<int, std::vector <int> >::iterator mapIter;
	std::vector<int>::iterator vecIter;

        printf ("EV_MemoryDescriptor::UsesLowerAndUpperPinsOnDiffApgDutPins. %s status = 0X%08X return %s\n\n", 
		EV_NS(GetName()), status, usesLowerAndUpperPinsOnDiffApgDutPins ? "TRUE" : "FALSE"); 
	for (mapIter = lowerUpperPins.begin(); mapIter != lowerUpperPins.end(); ++mapIter) {
	    printf("  lower/upper channels = { %04d, %04d } Used Pins = ", mapIter->first, (mapIter->first)+512);
	    for (vecIter = mapIter->second.begin(); vecIter != mapIter->second.end(); ++vecIter) {
		printf(" %04d", *vecIter);
	    }
	    printf ("\n");
	}
        printf ("\n");
    }

    // Only issue the error message once
    if ((status & EVMD_ShowLowerUpperApgPinErr) && (usesLowerAndUpperPinsOnDiffApgDutPins)) {
	std::map<int, std::vector <int> >::iterator mapIter;
	
	fprintf(stdout, "\nUnable to resolve Memory Descriptor %s for channel pair(s) N and N+512.\n\n",
		EV_NS(GetName()));
	fprintf(stdout, "The following pins are in error: \n\n");
	fprintf(stdout, "  Lower Channel Pin           Site  Channel   Upper Channel Pin           Site  Channel \n"); 
	fprintf(stdout, "  --------------------------  ----  -------   --------------------------  ----  ------- \n");
		    
	for (mapIter = lowerUpperPins.begin(); mapIter != lowerUpperPins.end(); ++mapIter) {
	    if(mapIter->second.size() > 1) {
		if (mapIter->second[0] != mapIter->second[1]) {

		    EV_String name;
		    ev_SiteNumber site;
		    int lowerChn = mapIter->first;
		    int upperChn = lowerChn + 512;

		    getNameAndSiteFromTChan (size, array, lowerChn, name, site);
		    fprintf (stdout, "  %-26s  %4d  %7d ", name.getString(), site, lowerChn);

		    getNameAndSiteFromTChan (size, array, upperChn, name, site);
		    fprintf (stdout, "  %-26s  %4d  %7d\n", name.getString(), site, upperChn);
		}
	    }
	}

	EV_String errorStr1;
	EV_String errorStr2;
        errorStr1.sprintf ("Unable to resolve Memory Descriptor %s. The channel assignments for this Memory Descriptor "
			   "have violated the APG pattern execution rules for FX2 in 32 channel mode. " 
                           "In this mode, if channels N and N+512 are used for APG then those channels must be "
			   "assigned to the same DUT pin across sites.",  EV_NS(GetName()));
	errorStr2.sprintf ("See transcript for additional details.");
   
	tr_error_handler (ERR_EVERROR, APG_SELECT, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__, errorStr1.getString(), errorStr2.getString());	
	ResetStatus(EVMD_ShowLowerUpperApgPinErr); // Only issue the error message once
    }

    return usesLowerAndUpperPinsOnDiffApgDutPins;
#else
    return FALSE;
#endif
}

/**************************************************************************
                        EV_MemoryDescriptor::ExecPrep
 *************************************************************************/
boolean
EV_MemoryDescriptor::
ExecPrep__vtl ()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    TR_DEBUG0 (APG_SELECT, BIT_5, 0, "EV_MemoryDescriptor:: Start ExecPrep.\n");
    if (status & EVMD_NeedsResolve) {
        aps_array_size = 0;  // initialize the beginning of aps variables.
	int size = bus_descriptor_array.LargestDefined () + 1;
	EVMD_BusDescriptorPtr *array = (EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
	int ii = 0;
	for ( ii = 0; ii < size; ii++) {
		if (!array[ii].IsNull()) {	
		    	array[ii] -> SetStatus (EVMD_NeedsResolve); // Force Bus resolve if MemDescriptor NeedsResolve.
			if (!array[ii] -> ExecPrep()) {
				return FALSE;
			}
		}
	}

	if ((array != NULL) && (size > 0) ) {
	    boolean valid = TRUE;

	    if (PatGensMixAPGDataFields(size, array))
		valid = FALSE;

	    if (HasInvalidUinst(size, array))
		valid = FALSE;
	    
	    if (Uses32BitModeAndDvm(size, array))
		valid = FALSE;
	    
	    if (UsesLowerAndUpperPinsOnDiffApgDutPins(size, array))
		valid = FALSE;
	    
	    if (!valid)
		return FALSE;
	}

	x_bus_size = 0;
	data_size = 0;
	for (ii = 0; ii < size; ii++) {
		EVMD_BusDescriptor *bus_desc = array[ii].dref ();
		if (bus_desc != NULL) {
			if (bus_desc -> FieldAttribute () == EVMD_ADDRESS_FIELD_ATTR) {
				x_bus_size = bus_desc -> BusSize ();
			} else if (bus_desc -> FieldAttribute () == EVMD_OUTPUT_FIELD_ATTR) {
				data_size = bus_desc -> BusSize ();
				int num_sites = EV_CURTP -> GetLoadedSites ().NumberOfSites ();
				CacheData.PreSize (EVm_StartLookup + (data_size * num_sites));
				CacheData[EVm_FailPin] = (int) EV_CURTP -> GetFLMYResource ();
				CacheData[EVm_NumSites] = num_sites;
				CacheData[EVm_FlmPgid] = (int) bus_desc -> GetPgid ();
				CacheData[EVm_NumBits] = data_size * num_sites;
				int num_pins = 0;
				EVm_BitLookup *lookup = GetLookupInfo (num_pins);
				tr_assert (lookup != NULL);
				int *pins = EV_Pgid (CacheData[EVm_FlmPgid]).GetPinList (num_pins);
				ev_SiteIterator Iter (EV_CURTP -> GetLoadedSites ());
				int counter = 0;
				for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
				    for (int zz = 0; zz < num_pins; zz++) {
					lookup[counter].DBit = zz;
					lookup[counter++].Site = site;
				    }
				}
			}
		}
	}
	ResetStatus (EVMD_NeedsResolve);
    }
    GenerateLookups ();
    ResolveSectors ();
    ResolveRedundancy ();

    return TRUE;
}

/**************************************************************************
                        EV_MemoryDescriptor::Execute
 *************************************************************************/
boolean
EV_MemoryDescriptor::
Execute__vtl ()
{
#if NEEDS_MOVED_TO_XS_DRIVER
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

	TR_DEBUG0 (APG_SELECT, BIT_5, 0, "EV_MemoryDescriptor:: Start Execute.\n");
	if (GetStatus () & EVMD_NeedsUpdate) {
		if (!ExecPrep ()) {
			return FALSE;
		}
	}

	int max = bus_descriptor_array.LargestDefined();
	for (int ii = 0; ii <= max ; ii++) {
		if (!bus_descriptor_array[ii].IsNull()) {
			if (!bus_descriptor_array[ii] -> Execute()) {
				return FALSE;
			}
		}
	}

	if ((GetLoaderStatus () & EVw_WLM_MODE_MASK) == EVw_WLM_DELETE) {
		if (reload_id >= 0) {
			ev_load_aps_configuration (reload_id, EVw_WLM_DELETE, 0, 0, 0, NULL, NULL, NULL, 0, 0, 0);
		}
		ResetLoaderStatus (EVw_WLM_MODE_MASK);
		SetLoaderStatus (EVw_WLM_GEN_REC);
	}
	if ((GetLoaderStatus () & EVw_WLM_MODE_MASK) == EVw_WLM_GEN_REC) {
		const char *name_id = GetFullName ();
		tr_assert (name_id != NULL);
		if (reload_id < 0) {
                   reload_id = AllocReloadId (name_id);
			tr_assert (reload_id >= 0);
		}
		ev_load_aps_configuration (reload_id, loader_mode, x_bus_size, data_size, 
			   aps_array_size, aps_pin_num.GetArray(), aps_terms.GetArray(), aps_lookup.GetArray(), 
			   CacheData[EVm_FailPin], CacheData[EVm_FlmPgid], MemId); 
		ResetLoaderStatus (EVw_WLM_MODE_MASK);
	}
	if ((GetLoaderStatus () & EVw_WLM_MODE_MASK) == EVw_WLM_RELOAD) {
		tr_assert (reload_id >= 0);
		ev_load_aps_configuration (reload_id, loader_mode, x_bus_size, data_size, 
			   aps_array_size, aps_pin_num.GetArray(), aps_terms.GetArray(), aps_lookup.GetArray(), 
			   CacheData[EVm_FailPin], CacheData[EVm_FlmPgid], MemId);
		ResetLoaderStatus (EVw_WLM_MODE_MASK); 
	}
	if ((GetLoaderStatus () & EVw_WLM_MODE_MASK) == EVw_WLM_EXECUTE) {
		tr_assert (reload_id >= 0);
		ev_load_aps_configuration (reload_id, loader_mode, 0, 0, 0, NULL, NULL, NULL, 0, 0, 0); 
	}
#endif
	return TRUE;
}

#endif

MemoryDescriptorStatusData::MemoryDescriptorStatusData () 
	: md_status(MemoryDescriptorStatusData::UpToDate), 
	  EVO_StatusData (EVO_StatusData::MemDescrStatusData)	
{ 
}

MemoryDescriptorStatusData::
~MemoryDescriptorStatusData ()
{
}

/* ***************************************************************************** */
/* EVM_Coord */

EVM_Coord::
EVM_Coord () : Row (0), Col (0)
{
}

EVM_Coord::
EVM_Coord (unsigned32 row, unsigned32 col) : Row (row), Col (col)
{
}

EVM_Coord::
EVM_Coord (const EVM_Coord &other) : Row (other.Row), Col (other.Col)
{
}

EVM_Coord::
~EVM_Coord ()
{
}

EVM_Coord &EVM_Coord::
operator = (const EVM_Coord &other)
{
    Row = other.Row;
    Col = other.Col;
    return *this;
}

boolean EVM_Coord::
operator == (const EVM_Coord &other) const
{
    if ((Row == other.Row) && (Col == other.Col))
	return TRUE;
    return FALSE;
}

boolean EVM_Coord::
operator != (const EVM_Coord &other) const
{
    if ((Row == other.Row) && (Col == other.Col))
	return FALSE;
    return TRUE;
}

void EVM_Coord::
Reset ()
{
    Row = Col = 0;
}

void EVM_Coord::
Set (unsigned32 row, unsigned32 col)
{
    Row = row;
    Col = col;
}

void EVM_Coord::
SetRow (unsigned32 row)
{
    Row = row;
}

void EVM_Coord::
SetCol (unsigned32 col)
{
    Col = col;
}

unsigned32 EVM_Coord::
GetRow () const
{
    return Row;
}

unsigned32 EVM_Coord::
GetCol () const
{
    return Col;
}

static char EVm_Buff[16][128];
static int EVm_BuffPtr = 0;

const char *EVM_Coord::
Id () const
{
    char *buff = EVm_Buff[EVm_BuffPtr & 0xF];
    EVm_BuffPtr++;
    sprintf (buff, "R%d:C%d", Row, Col);
    return buff;
}

void EVM_Coord::
Set (const char *str)
{
    Row = Col = 0;
    if ((str != NULL) && (strlen (str) > 0)) {
	char buff[128];
	strcpy (buff, str);
	char *tok = NULL;
	int num = 0;
    char* l;
	while ((tok = strtok_r ((num == 0) ? buff : NULL, " \n:", &l)) != NULL) {
	    switch (tok[0]) {
		case 'R':
		    Row = atoi (++tok);
		    break;
		case 'C':
		    Col = atoi (++tok);
		    break;
		default:
		    break;
	    }
	    num++;
	}
    }
}

/* ***************************************************************************** */
/* EVM_Rect */

void EVM_Rect::
Init ()
{
    Top = Left = Bottom = Right = 0;
}

boolean EVM_Rect::
Valid () const
{
    if ((Top < Bottom) && (Left < Right))
	return TRUE;
    return FALSE;
}

EVM_Rect &EVM_Rect::
operator = (const EVM_Rect &other)
{
    Top = other.Top;
    Left = other.Left;
    Bottom = other.Bottom;
    Right = other.Right;
    return *this;
}

EVM_Rect &EVM_Rect::
operator += (const EVM_Coord &offset)
{
    Top += offset.GetRow ();
    Left += offset.GetCol ();
    Bottom += offset.GetRow ();
    Right += offset.GetCol ();
    return *this;
}

EVM_Rect &EVM_Rect::
operator -= (const EVM_Coord &offset)
{
    Top -= offset.GetRow ();
    Left -= offset.GetCol ();
    Bottom -= offset.GetRow ();
    Right -= offset.GetCol ();
    return *this;
}

boolean EVM_Rect::
operator == (const EVM_Rect &other) const
{
    if (memcmp (this, &other, sizeof (*this)) == 0)
	return TRUE;
    return FALSE;
}

boolean EVM_Rect::
operator != (const EVM_Rect &other) const
{
    if (memcmp (this, &other, sizeof (*this)) == 0)
	return FALSE;
    return TRUE;
}

boolean EVM_Rect::
operator < (const EVM_Rect &other) const
{
    if (Valid () && other.Valid ()) {
	unsigned32 vs = Bottom - Top;
	unsigned32 hs = Right - Left;
	unsigned32 ovs = other.Bottom - other.Top;
	unsigned32 ohs = other.Right - other.Left;
	if (((vs < ovs) || (hs < ohs)) &&		/* This line insures sub-set */
	    	(Top >= other.Top) && (Bottom <= other.Bottom) &&
	    	(Left >= other.Left) && (Right <= other.Right))
	    return TRUE;
    }
    return FALSE;
}

boolean EVM_Rect::
operator > (const EVM_Rect &other) const
{
    if (Valid () && other.Valid ()) {
	unsigned32 vs = Bottom - Top;
	unsigned32 hs = Right - Left;
	unsigned32 ovs = other.Bottom - other.Top;
	unsigned32 ohs = other.Right - other.Left;
	if (((vs > ovs) || (hs > ohs)) &&		/* This line insures sub-set */
	    	(Top <= other.Top) && (Bottom >= other.Bottom) &&
	    	(Left <= other.Left) && (Right >= other.Right))
	    return TRUE;
    }
    return FALSE;
}

boolean EVM_Rect::
operator <= (const EVM_Rect &other) const
{
    if (Valid () && other.Valid ()) {
	if ((Top >= other.Top) && (Bottom <= other.Bottom) &&
	    	(Left >= other.Left) && (Right <= other.Right))
	    return TRUE;
    }
    return FALSE;
}

boolean EVM_Rect::
operator >= (const EVM_Rect &other) const
{
    if (Valid () && other.Valid ()) {
    	if ((Top <= other.Top) && (Bottom >= other.Bottom) &&
	    	(Left <= other.Left) && (Right >= other.Right))
	    return TRUE;
    }
    return FALSE;
}

void EVM_Rect::
Set (unsigned32 top, unsigned32 left, unsigned32 bottom, unsigned32 right)
{
    Top = top;
    Left = left;
    Bottom = bottom;
    Right = right;
}

void EVM_Rect::
Set (const EVM_Coord &tl, const EVM_Coord &br)
{
    Top = tl.GetRow ();
    Left = tl.GetCol ();
    Bottom = br.GetRow ();
    Right = br.GetCol ();
}

unsigned32 EVM_Rect::
GetTop () const
{
    return Top;
}

unsigned32 EVM_Rect::
GetLeft () const
{
    return Left;
}

unsigned32 EVM_Rect::
GetBottom () const
{
    return Bottom;
}

unsigned32 EVM_Rect::
GetRight () const
{
    return Right;
}

/* ***************************************************************************** */
/* EVM_SectorDef */

EVM_SectorDef::
EVM_SectorDef () : BaseSharedObject (), SectSize (), Origin (), NumRowSects (1), NumColSects (1),
		   SNumber (-1), Parent ()
{
}

EVM_SectorDef::
EVM_SectorDef (const EV_MemoryDescriptor &parent) : BaseSharedObject (), SectSize (), 
		Origin (), NumRowSects (1), NumColSects (1), SNumber (-1), Parent (parent)
{
}

EVM_SectorDef::
EVM_SectorDef (const EVM_SectorDef &other) : BaseSharedObject (), SectSize (other.SectSize), 
		Origin (other.Origin), NumRowSects (other.NumRowSects),
		NumColSects (other.NumColSects), SNumber (other.SNumber)
{
}

EVM_SectorDef::
~EVM_SectorDef ()
{
}

EVM_SectorDef &EVM_SectorDef::
operator = (const EVM_SectorDef &other)
{
    SectSize = other.SectSize;
    Origin = other.Origin;
    NumRowSects = other.NumRowSects;
    NumColSects = other.NumColSects;
    SNumber = other.SNumber;
    MarkDirty ();
    return *this;
}

void EVM_SectorDef::
SetParent (const EV_MemoryDescriptor &parent)
{
    Parent = parent;
}

boolean EVM_SectorDef::
operator == (const EVM_SectorDef &other) const
{
    if ((SectSize == other.SectSize) && (Origin == other.Origin) &&
	(NumRowSects == other.NumRowSects) && (NumColSects == other.NumColSects))
	return TRUE;
    return FALSE;
}

boolean EVM_SectorDef::
operator != (const EVM_SectorDef &other) const
{
    if ((SectSize == other.SectSize) && (Origin == other.Origin) &&
	(NumRowSects == other.NumRowSects) && (NumColSects == other.NumColSects))
	return FALSE;
    return TRUE;
}

void EVM_SectorDef::
UpdateNumbers () const
{
    EV_MemoryDescriptor *parent =  Parent.dref ();
    if (parent != NULL)
	parent -> UpdateDefNumbers ();
}

void EVM_SectorDef::
SetNumber (int which)
{
    SNumber = which;
}

void EVM_SectorDef::
StuffSetup (evM_SectorSetup &setup, int num) const
{
    setup.Handle = SNumber + num;
    setup.NRows = SectSize.GetRow ();
    setup.NCols = SectSize.GetCol ();
    setup.Area.Top = Origin.GetRow ();
    setup.Area.Left = Origin.GetCol ();
    int roff = num / NumColSects;
    int coff = num % NumRowSects;
    setup.Area.Top += (roff * setup.NRows);
    setup.Area.Left += (coff * setup.NCols);
    setup.Area.Bottom = setup.Area.Top + setup.NRows - 1;
    setup.Area.Right = setup.Area.Left + setup.NCols - 1;
    setup.RowMod = 1;
    setup.ColMod = 1;
}

boolean EVM_SectorDef::
Complete () const
{
    if ((SectSize.GetRow () > 0) && (SectSize.GetCol () > 0) && (NumColSects > 0) && (NumRowSects > 0))
	return TRUE;
    return FALSE;
}

void EVM_SectorDef::
MarkDirty ()
{
    EV_MemoryDescriptor *parent =  Parent.dref ();
    if (parent != NULL)
	parent -> MarkSectorsDirty ();
}

int EVM_SectorDef::
GetSectorNumber () const
{
    return SNumber;
}

void EVM_SectorDef::
SetRowSize (unsigned32 size)
{
    SectSize.SetRow (size);
    MarkDirty ();
}

unsigned32 EVM_SectorDef::
GetRowSize () const
{
    return SectSize.GetRow ();
}

void EVM_SectorDef::
SetColSize (unsigned32 size)
{
    SectSize.SetCol (size);
    MarkDirty ();
}

unsigned32 EVM_SectorDef::
GetColSize () const
{
    return SectSize.GetCol ();
}

void EVM_SectorDef::
SetNumRowSectors (unsigned32 nrow)
{
    if (nrow < 1) nrow = 1;
    if (nrow != NumRowSects) {
    	NumRowSects = nrow;
    	MarkDirty ();
    	UpdateNumbers ();
    }
}

unsigned32 EVM_SectorDef::
GetNumRowSectors () const
{
    return NumRowSects;
}

void EVM_SectorDef::
SetNumColSectors (unsigned32 ncol)
{
    if (ncol < 1) ncol = 1;
    if (ncol != NumColSects) {
    	NumColSects = ncol;
    	MarkDirty ();
    	UpdateNumbers ();
    }
}

unsigned32 EVM_SectorDef::
GetNumColSectors () const
{
    return NumColSects;
}

unsigned32 EVM_SectorDef::
GetNumSects () const
{
    return NumRowSects * NumColSects;
}

EVM_Coord EVM_SectorDef::
GetOrigin () const
{
    return Origin;
}

EVM_Coord &EVM_SectorDef::
GetOrigin ()
{
    return Origin;
}

void EVM_SectorDef::
SetNumSects (unsigned32)
{
}

/* ***************************************************************************** */

boolean EVM_RedundancySetup::
operator == (const EVM_RedundancySetup &other) const
{
    if (SectorHandle == other.SectorHandle)
	if (IsColElement == other.IsColElement)
	    if (IsSubRegion == other.IsSubRegion)
		if (NRows == other.NRows)
		    if (NCols == other.NCols)
			if (Area == other.Area)
			    return TRUE;
    return FALSE;
}

/* ***************************************************************************** */
/* EVM_RedundancyDef */

EVM_RedundancyDef::
EVM_RedundancyDef () : BaseSharedObject (), CellSize (), SectorTL (), SectorBR (), 
			RepairMod (1, 1), ENumber (-1), Disp (EVM_BothPoints)
{
}

EVM_RedundancyDef::
EVM_RedundancyDef (const EVM_RedundancyDef &other) : BaseSharedObject (), 
	CellSize (other.CellSize), SectorTL (other.SectorTL), SectorBR (other.SectorBR),
	RepairMod (other.RepairMod), ENumber (other.ENumber), Disp (other.Disp)
{
}


EVM_RedundancyDef::
~EVM_RedundancyDef ()
{
}

EVM_RedundancyDef &EVM_RedundancyDef::
operator = (const EVM_RedundancyDef &other)
{
    CellSize = other.CellSize;
    SectorTL = other.SectorTL;
    SectorBR = other.SectorBR;
    RepairMod = other.RepairMod;
    ENumber = other.ENumber;
    Disp = other.Disp;
    SetDirty ();
    return *this;
}

void EVM_RedundancyDef::
SetParent (const EV_MemoryDescriptor &parent)
{
    Parent = parent;
}

void EVM_RedundancyDef::
SetDirty ()
{
    EV_MemoryDescriptor *parent =  Parent.dref ();
    if (parent != NULL)
	parent -> SetStatus (EVMD_RedundancyDirty);
}

void EVM_RedundancyDef::
SetNumber (int which)
{
    ENumber = which;
}

boolean EVM_RedundancyDef::
Complete () const
{
    return TRUE;	/* Mark */
}

void EVM_RedundancyDef::
StuffSetup (int def_num, EVM_RedundancySetup &def, evM_SectorSetup &sect) const
{
    def.Handle = ENumber;
    def.SectorHandle = sect.Handle;
    def.Area.Set (SectorTL, SectorBR);
    def.NRows = CellSize.GetRow ();
    def.NCols = CellSize.GetCol ();
    def.IsColElement = IsColumnRepair ();
    def.IsSubRegion = (def.Area == sect.Area) ? FALSE : TRUE;
    def.DefNumber = def_num;
 	// Not assigning directrly because GCC 4.3 barks on implicit conversion
 	// of larger integer to unsigned. 
	 unsigned int uAllBits = 0xFFFFFFFF; 
	def.NextElem = uAllBits;
    if (RepairMod.GetRow () > sect.RowMod)
	sect.RowMod = RepairMod.GetRow ();
    if (RepairMod.GetCol () > sect.ColMod)
	sect.ColMod = RepairMod.GetCol ();
}

EVM_SolutionDisplay EVM_RedundancyDef::
GetSolutionDisplay () const
{
    return Disp;
}

void EVM_RedundancyDef::
SetSolutionDisplay (EVM_SolutionDisplay disp)
{
    Disp = disp;
}

boolean EVM_RedundancyDef::
IsColumnRepair () const
{
    if (CellSize.GetCol () < CellSize.GetRow ())
	return TRUE;
    return FALSE;
}

int EVM_RedundancyDef::
GetElementNumber () const
{
    return ENumber;
}

void EVM_RedundancyDef::
SetRowSize (unsigned32 size)
{
    CellSize.SetRow (size);
    SetDirty ();
}

unsigned32 EVM_RedundancyDef::
GetRowSize () const
{
    return CellSize.GetRow ();
}

void EVM_RedundancyDef::
SetColSize (unsigned32 size)
{
    CellSize.SetCol (size);
    SetDirty ();
}

unsigned32 EVM_RedundancyDef::
GetColSize () const
{
    return CellSize.GetCol ();
}

EVM_Coord EVM_RedundancyDef::
GetTopLeft () const
{
    return SectorTL;
}

EVM_Coord &EVM_RedundancyDef::
GetTopLeft ()
{
    return SectorTL;
}

EVM_Coord EVM_RedundancyDef::
GetBotRight () const
{
    return SectorBR;
}

EVM_Coord &EVM_RedundancyDef::
GetBotRight ()
{
    return SectorBR;
}

EVM_Coord EVM_RedundancyDef::
GetRepairMod () const
{
    return RepairMod;
}

EVM_Coord &EVM_RedundancyDef::
GetRepairMod ()
{
    return RepairMod;
}

#elif defined(STAND_ALONE)

EV_MemoryDescriptor::
EV_MemoryDescriptor (const char *name) :
  BaseSymbol (name, EV_MEMORY_DESCRIPTOR), 
  num_bus_descriptors (0), 
  bus_descriptor_array(BASE_SYMBOL_SHMINFO),
  DUTLatency(0)
{
}


EV_MemoryDescriptor::
~EV_MemoryDescriptor ()
{
	TR_DEBUG0 (APG_SELECT, BIT_5, 0, "EV_MemoryDescriptor:: Invoke destructor.\n");
	int size = bus_descriptor_array.LargestDefined () + 1;
	EVMD_BusDescriptorPtr *array = (EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
	int ii = 0;
	for ( ii = 0; ii < size; ii++) {
	    if (!array[ii].IsNull()) {
		delete array[ii].dref ();
	    }
	}

}

int32 EV_MemoryDescriptor::
GetDUTLatency () const
{
    return DUTLatency;
}


#endif // !defined(STAND_ALONE)


EVMD_BusDescriptor * EV_MemoryDescriptor::
BusDescriptor (char field_attribute)
{ 
	EVMD_BusDescriptorPtr *v_bus_descriptors = 
			(EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
	int max = bus_descriptor_array.LargestDefined();
	for (int ii = 0; ii <= max; ii++) {
		if (!bus_descriptor_array[ii].IsNull()) {
			if (field_attribute == v_bus_descriptors[ii] -> FieldAttribute ()) {
				return bus_descriptor_array[ii].dref ();
			}
		}
	}

	return NULL;
}

const EVMD_BusDescriptor * EV_MemoryDescriptor::
BusDescriptor (char field_attribute) const
{ 
	EVMD_BusDescriptorPtr *v_bus_descriptors = 
			(EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
	int max = bus_descriptor_array.LargestDefined();
	for (int ii = 0; ii <= max; ii++) {
		if (!bus_descriptor_array[ii].IsNull()) {
			if (field_attribute == v_bus_descriptors[ii] -> FieldAttribute ()) {
				return bus_descriptor_array[ii].dref ();
			}
		}
	}

	return NULL;
}


const EVMD_BusDescriptor * EV_MemoryDescriptor::
BusDescriptor (EVMD_BusType bus_type) const
{ 
	EVMD_BusDescriptorPtr *v_bus_descriptors = 
			(EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
	int max = bus_descriptor_array.LargestDefined();
	for (int ii = 0; ii <= max; ii++) {
		if (!bus_descriptor_array[ii].IsNull()) {
			if (bus_type == v_bus_descriptors[ii] -> BusType ()) {
				return bus_descriptor_array[ii].dref ();
			}
		}
	}

	return NULL;
}

EVMD_BusDescriptor * EV_MemoryDescriptor::
BusDescriptor (EVMD_BusType bus_type)
{ 
	EVMD_BusDescriptorPtr *v_bus_descriptors = 
			(EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
	int max = bus_descriptor_array.LargestDefined();
	for (int ii = 0; ii <= max; ii++) {
		if (!bus_descriptor_array[ii].IsNull()) {
			if (bus_type == v_bus_descriptors[ii] -> BusType ()) {
				return bus_descriptor_array[ii].dref ();
			}
		}
	}

	return NULL;
}


/**************************************************************************
                        EV_MemoryDescriptor::BusDescriptor
	Return a shared memory pointer to the bus descriptor object.
	NULL is returned if index is out of range or the field
	attribute is not found.
 *************************************************************************/
const EVMD_BusDescriptor * EV_MemoryDescriptor::
BusDescriptor (int which) const
{ 
	if (which > bus_descriptor_array.LargestDefined()) {
		return NULL;
	}
        if (bus_descriptor_array[which].IsNull()) {
		return NULL;
	}
	return bus_descriptor_array[which].dref (); 
}

EVMD_BusDescriptor * EV_MemoryDescriptor::
BusDescriptor (int which)
{ 
	if (which > bus_descriptor_array.LargestDefined()) {
		return NULL;
	}
        if (bus_descriptor_array[which].IsNull()) {
                return NULL;
	}
	return bus_descriptor_array[which].dref (); 
}


/**************************************************************************
                        EV_MemoryDescriptor::SetBusDescriptor
 *************************************************************************/
void EV_MemoryDescriptor::
SetBusDescriptor(int index, EVMD_BusDescriptor *bus_desc)
{
	if ((index >= 0) && (bus_desc != NULL)) {
		if (bus_descriptor_array[index].IsNull()) {
			num_bus_descriptors++;
		}
		bus_descriptor_array[index] = *bus_desc;
		SetStatus (EVMD_NeedsResolve);
	}
	else if (index <= bus_descriptor_array.LargestDefined()) {
		EVMD_BusDescriptor *there = BusDescriptor(index);
		if (there != NULL) {
			bus_descriptor_array.Zap(index);
			num_bus_descriptors--;
			SetStatus (EVMD_NeedsResolve);
		}
	}
}


/**************************************************************************
			EV_MemoryDescriptor::UsedFieldChar 
	Determine whether the field character has been used somewhere     
	else within this memory descriptor.
*************************************************************************/
boolean EV_MemoryDescriptor::
UsedFieldChar(char c)
{
	EVMD_BusDescriptorPtr *v_bus_descriptors =
                        (EVMD_BusDescriptorPtr *) bus_descriptor_array.GetArray ();
        int max = bus_descriptor_array.LargestDefined();
        for (int ii = 0; ii <= max ; ii++) {
                if (!bus_descriptor_array[ii].IsNull()) {
                        if (c == v_bus_descriptors[ii] -> FieldAttribute ()) {
                                return TRUE;;
			}
                }
        }
	return FALSE;
}


/* ***************************************************************************** */
/* evM_PackedXYZ class */
/* ***************************************************************************** */

evM_PackedXYZ::
evM_PackedXYZ()
{
    Word = 0;
}

evM_PackedXYZ::
evM_PackedXYZ(const evM_PackedXYZ &other)
{
    Word = other.Word;
}

evM_PackedXYZ::
~evM_PackedXYZ()
{
    Word = 0;
}

evM_PackedXYZ &evM_PackedXYZ::
operator = (const evM_PackedXYZ &other)
{
    Word = other.Word;
    return *this;
}

evM_PackedXYZ::
operator int () const
{
    return Word;
}

void evM_PackedXYZ::
Config(int32 val)
{
    Word = val;
}

#if !defined(STAND_ALONE)
const char *evM_PackedXYZ::
Id() const
{
    char buff[4096];
    sprintf(buff, "%c : %d X, %dY, %dZ", Bits.ValidConf ? 'V' : 'I', Bits.NumX, Bits.NumY, Bits.NumZ);
    return EV_Buffer::Submit(buff);
}
#endif


static unsigned int evBitMasks[] = { 0x0, 	
	0x1, 	0x3, 	0x7, 	0xF, 	0x1F, 	0x3F, 	0x7F, 	0xFF,
    	0x1FF, 	0x3FF, 	0x7FF, 	0xFFF, 	0x1FFF, 0x3FFF, 0x7FFF, 0xFFFF,
    	0x1FFFF, 0x3FFFF, 0x7FFFF, 0xFFFFF, 0x1FFFFF, 0x3FFFFF, 0x7FFFFF, 0xFFFFFF, 
	0x1FFFFFF, 0x3FFFFFF, 0x7FFFFFF, 0xFFFFFFF, 0x1FFFFFFF, 0x3FFFFFFF, 0x7FFFFFFF, 0xFFFFFFFF
};



/* ***************************************************************************** */
/* evM_LookupDataStorage class */
/* ***************************************************************************** */

evM_LookupDataStorage::
evM_LookupDataStorage () : BaseSharedObject (), Type (EVM_InvalidLookup), IData (BASE_SHARED_SHMINFO),
				Mask (BASE_SHARED_SHMINFO), OData (BASE_SHARED_SHMINFO), DataSize (0),
		                LastPos (-1), PB(), IsRegCap(FALSE), Usage(1)
{
}

evM_LookupDataStorage::
evM_LookupDataStorage (const evM_LookupDataStorage &other) : BaseSharedObject (), Type (other.Type),
			IData (other.IData, BASE_SHARED_SHMINFO), Mask (other.Mask, BASE_SHARED_SHMINFO),
			OData (BASE_SHARED_SHMINFO), DataSize (other.DataSize), LastPos (other.LastPos),
			PB(other.PB), Usage(1)
{
    CopyOData (other);
}

evM_LookupDataStorage::
~evM_LookupDataStorage ()
{
    DeleteOData ();
    Type = EVM_InvalidLookup;
    IData.Zap ();
    Mask.Zap ();
}

evM_LookupDataStorage &evM_LookupDataStorage::
operator = (const evM_LookupDataStorage &other)
{
    DeleteOData ();
    Type = other.Type;
    IData = other.IData;
    Mask = other.Mask;
    DataSize = other.DataSize;
    LastPos = other.LastPos;
    CopyOData (other);
    PB = other.PB;
    return *this;
}

void evM_LookupDataStorage::
CopyOData (const evM_LookupDataStorage &other)
{
    if (Type == EVM_DeepLookup || Type == EVM_DeepFLOGLookup) {
	int len = other.OData.LargestDefined () + 1;
	if (len > 0)
	    OData.PreSize (len - 1);
	for (int ii = 0; ii < len; ii++) {
	    IntArray *Arr = (IntArray *) other.OData[ii].dref ();
	    if (Arr != NULL) {
#if !defined(STAND_ALONE)
		IntArray *NArr = new(BASE_SHARED_SHMINFO) IntArray (*Arr, BASE_SHARED_SHMINFO);
		tr_assert (NArr != NULL);
		OData[ii] = (*NArr);
#else
		IntArray *NArr = new IntArray (*Arr, BASE_SHARED_SHMINFO);
		OData[ii] = NArr;
#endif // !defined(STAND_ALONE)
	    }
	}
    }
    else
	OData = other.OData;
}

void evM_LookupDataStorage::
DeleteOData ()
{
    if (Type == EVM_DeepLookup || Type == EVM_ModLookup || Type == EVM_DeepFLOGLookup) {
	int len = OData.LargestDefined () + 1;
	for (int ii = 0; ii < len; ii++) {
	    IntArray *Arr = (IntArray *) OData[ii].dref ();
	    if (Arr != NULL) {
		delete Arr;
		OData.Zap (ii);
	    }
	}
    }
    OData.Zap ();
}


#if !defined(STAND_ALONE)


inline bool evM_CompWordSize(unsigned sz1, unsigned sz2)
{
   int delta = sz1 - sz2;
   return ((delta <= 31) && (delta >= -31)) ? true : false;
}

inline bool evM_CompWordSize(int sz1, int sz2)
{
   int delta = sz1 - sz2;
   return ((delta <= 31) && (delta >= -31)) ? true : false;
}

static bool CompareArray(const IntArray &a1, const IntArray &a2)
{
    if (evM_CompWordSize(a1.GetSize(), a2.GetSize())) {
	const int *arr1 = a1.GetArray();
	const int *arr2 = a2.GetArray();
	int comp_size = (a1.GetSize() > a2.GetSize()) ? a2.GetSize() : a1.GetSize();
	if ((arr1 == NULL && arr1 == NULL) || ((arr1 != NULL) && (arr2 != NULL) && (memcmp(arr1, arr2, comp_size * sizeof(int)) == 0)))
	    return true;
    }
    return false;
}

static bool CompareArray(const IntArray *a1, const IntArray *a2)
{
    if ((a1 != NULL) && (a2 != NULL)) {
	if (evM_CompWordSize(a1 -> GetSize(), a2 -> GetSize())) {
	    const int *arr1 = a1 -> GetArray();
	    const int *arr2 = a2 -> GetArray();
	    int comp_size = (a1 -> GetSize() > a2 -> GetSize()) ? a2 -> GetSize() : a1 -> GetSize();
	    if (((arr1 == NULL) && (arr2 == NULL)) || ((arr1 != NULL) && (arr2 != NULL) && (memcmp(arr1, arr2, a1 -> GetSize() * sizeof(int)) == 0)))
		return true;
	}
    }
    return false;
}

#endif // !defined(STAND_ALONE)


bool evM_LookupDataStorage::
operator == (const evM_LookupDataStorage &ot)
{
#if !defined(STAND_ALONE)
    if ((Type == ot.Type) && (PB == ot.PB) && evM_CompWordSize(DataSize, ot.DataSize)) {
	switch(Type) {
    	    case EVM_ModLookup:
		if (OData.GetSize() == ot.OData.GetSize() && CompareArray(IData, ot.IData))
		    if (CompareArray((const IntArray *) OData[0].dref(), (const IntArray *) ot.OData[0].dref()))
		        return true;
		break;
    	    case EVM_DirectLookup:
    	    case EVM_FLOGLookup:
		if (CompareArray(Mask, ot.Mask) && CompareArray(IData, ot.IData))
		    return true;
		break;
    	    case EVM_UserFunction:
		break;
    	    case EVM_DeepLookup:
		if (OData.LargestDefined() == ot.OData.LargestDefined()) {
		    int num = OData.LargestDefined() + 1;
		    int ii = 0;
		    for (ii = 0; ii < num; ii++) {
			const IntArray *a1 = (const IntArray *) OData[ii].dref();
			const IntArray *a2 = (const IntArray *) ot.OData[ii].dref();
			if ((a1 != NULL) && (a2 != NULL) && (a1 -> GetSize() != a2 -> GetSize()))
			    return false;
		    }
		    if (CompareArray(Mask, ot.Mask) == false)
			return false;
		    for (ii = 0; ii < num; ii++)
			if (CompareArray((const IntArray *) OData[ii].dref(), (const IntArray *) ot.OData[ii].dref()) == false)
			    return false;
		    return true;
		}
		break;
    	    case EVM_DeepFLOGLookup:
    	    case EVM_InvalidLookup:
	    default:
		break;
	}
    }
#endif // !defined(STAND_ALONE)
    return false;
}

bool evM_LookupDataStorage::
operator != (const evM_LookupDataStorage &other)
{
    return ((*this) == other) ? false : true;
}


// RegCap version of Lookup

static const char * evM_LookupTypeNames[] = {  
	"EVM_ModLookup", 
	"EVM_DirectLookup", 
	"EVM_UserFunction", 
	"EVM_DeepLookup", 
	"EVM_FLOGLookup", 
	"EVM_DeepFLOGLookup", 
	"EVM_InvalidLookup" 
};


#if !defined(STAND_ALONE)
const char *evM_LookupDataStorage::
Id() const
{
    char buff[4096];
    sprintf(buff, "Type %s, %s, Usage %d", evM_LookupTypeNames[Type], PB.Id(), Usage);
    return EV_Buffer::Submit(buff);
}

void evM_LookupDataStorage::
DebugDump(FILE * fout, int indent) const
{
  const char * types[] = {  "EVM_ModLookup", "EVM_DirectLookup", "EVM_UserFunction", "EVM_DeepLookup", 
                            "EVM_FLOGLookup", "EVM_DeepFLOGLookup",  "EVM_InvalidLookup" 
		         };
  if ((fout != NULL) && (this != NULL)) {

    // Print the Type enum
    fprintf(fout, "%sType:%s\n", EV_NS (BaseSymbol::Indent (indent)), evM_LookupTypeNames[Type]);

    // Print the Mask array
    int maxMask = Mask.LargestDefined() + 1;
    fprintf(fout, "%sMask: (%d)\n", EV_NS (BaseSymbol::Indent (indent)), maxMask);
    if(0 < maxMask) {
      // Format 8 entries per row
      for(unsigned int midx = 0; midx < maxMask; ++midx) {
	fprintf(fout, "%s0x%08x %s", 
                ((midx % 8) == 0) ? EV_NS (BaseSymbol::Indent (indent + 2)) : "",
		Mask[midx],
		((midx % 8) == 7) ? "\n" : ""
	       );
      }
    }
    fputc((int)'\n', fout);

    // Print the IData array
    int maxIData = IData.LargestDefined() + 1;
    fprintf(fout, "%sIData: (%d)\n", EV_NS (BaseSymbol::Indent (indent)), maxIData);
    if(0 < maxIData) {
      // Format 8 entries per row
      for(unsigned int iidx = 0; iidx < maxIData; ++iidx) {
	fprintf(fout, "%s0x%08x %s", 
                ((iidx % 8) == 0) ? EV_NS (BaseSymbol::Indent (indent + 2)) : "",
		IData[iidx],
		((iidx % 8) == 7) ? "\n" : ""
	       );
      }
    }
    fputc((int)'\n', fout);

    // Print the OData array
    int maxOData = OData.LargestDefined() + 1;
    fprintf(fout, "%sOData: (%d)\n", EV_NS (BaseSymbol::Indent (indent)), maxOData);
    if(0 < maxOData) {
      for(unsigned int oidx = 0; oidx < maxOData; ++oidx) {
	IntArray * iPtr = (IntArray *)OData[oidx].dref();
	int maxOidx = iPtr->LargestDefined() + 1;
	fprintf(fout, "%sOData[%d]: (%d)\n",  EV_NS (BaseSymbol::Indent (indent + 2)), oidx, maxOidx);
	if(0 < maxOidx) {
	  for(unsigned int oiidx = 0; oiidx < maxOidx; ++oiidx) {
	    unsigned int val = (*iPtr)[oiidx];
	    fprintf(fout, "%s0x%08x %s",
		    ((oiidx % 8) == 0) ? EV_NS (BaseSymbol::Indent (indent + 4)) : "",
		    val,
		    ((oiidx % 8) == 7) ? "\n" : ""
		    );
	  }
	}
	fputc((int)'\n', fout);
      }
    }
    fputc((int)'\n', fout);
  }
}
#endif

/* ***************************************************************************** */
/* evM_LookupData class */
/* ***************************************************************************** */

#if defined(STAND_ALONE)

static VirtVPtrArray evM_LookupStorageArr;

inline evM_LookupDataStorage &evM_LookupData::
GetStorage()
{
    if (Index < 0) {
	evM_LookupDataStorage *storage = new evM_LookupDataStorage();
	Index = evM_LookupStorageArr.FindEmpty();
	if (Index >= 0)
		evM_LookupStorageArr[Index] = storage;
	else {
		delete storage;
		tr_assert(Index >= 0);
	}
    }
    return *((evM_LookupDataStorage *)evM_LookupStorageArr[Index].dref());
}

inline const evM_LookupDataStorage &evM_LookupData::
GetStorage() const
{
    if (Index < 0) {
	evM_LookupDataStorage *storage = new evM_LookupDataStorage();
	((evM_LookupData *)this) -> Index = evM_LookupStorageArr.FindEmpty();
	if(Index >= 0)
		evM_LookupStorageArr[Index] = storage;
	else {
		
		tr_assert(Index >= 0);
	}
    }
    return *((const evM_LookupDataStorage *)evM_LookupStorageArr[Index].dref());
}

static void ClearStorage(int id)
{
    if ((id >= 0) && (id < evM_LookupStorageArr.GetSize())) {
	evM_LookupDataStorage *storage = (evM_LookupDataStorage *)evM_LookupStorageArr[id].dref();
	if (storage != NULL) {
	    delete storage;
	    evM_LookupStorageArr[id].Zap();
	}
    }
}

#else

inline evM_LookupDataStorage &evM_LookupData::
GetStorage()
{
    if (Index < 0)
    	Index = EV_CURTP -> Stage3() -> AllocFLMYLookup();
    return EV_CURTP -> Stage3() -> GetFLMYLookup(Index);
}

inline const evM_LookupDataStorage &evM_LookupData::
GetStorage() const
{
    if (Index < 0)
    	((evM_LookupData *)this) -> Index = EV_CURTP -> Stage3() -> AllocFLMYLookup();
    return EV_CURTP -> Stage3() -> GetFLMYLookup(Index);
}

#endif

evM_LookupData::
evM_LookupData () : BaseSharedObject (), Type (EVM_InvalidLookup), Index(-1)
{
}

evM_LookupData::
evM_LookupData (const evM_LookupData &ot) : BaseSharedObject(), Type(ot.Type), Index(ot.Index)
{
    GetStorage().IncUsage();
}

evM_LookupData::
~evM_LookupData ()
{
    Zap();
}

evM_LookupData &evM_LookupData::
operator = (const evM_LookupData &ot)
{
    if (Index != ot.Index) {
	Zap();
	Index = ot.Index;
    	GetStorage().IncUsage();
    }
    return *this;
}

void evM_LookupData::
Zap ()
{
#if !defined(STAND_ALONE)
    EV_CURTP -> Stage3() -> ReleaseFLMYLookup(Index);
#else
    ClearStorage(Index);
#endif	// !defined(STAND_ALONE)
    Index = -1;
}



#if !defined(STAND_ALONE)

void evM_LookupData::
DebugDump(FILE * file, int indent) const
{
    GetStorage().DebugDump(file, indent);
}

#endif // !defined(STAND_ALONE)

/* ***************************************************************************** */
/* evM_LookupArray class */
/* ***************************************************************************** */

evM_LookupArray::
evM_LookupArray () : BaseSharedObject (), Offsets (BASE_SHARED_SHMINFO, -1, 8), 
			Lookups (BASE_SHARED_SHMINFO, 8)
{
}

evM_LookupArray::
evM_LookupArray (const evM_LookupArray &other) : BaseSharedObject (), 
			Offsets (BASE_SHARED_SHMINFO, -1, 8), Lookups (BASE_SHARED_SHMINFO, 8)
{
   *this = other;
}

evM_LookupArray::
~evM_LookupArray ()
{
    int num = Lookups.LargestDefined () + 1;
    for (int ii = 0; ii < num; ii++) {
	evM_LookupData *data =  (evM_LookupData*) Lookups[ii].dref ();
	if (data != NULL) {
	    delete data;
	    Lookups[ii].Zap ();
	}
    }
}

evM_LookupArray &evM_LookupArray::
operator = (const evM_LookupArray &other)
{
    Offsets = other.Offsets;
    int num = other.Lookups.LargestDefined () + 1;
    if (num > 0)
    	Lookups.PreSize (num - 1);
    for (int ii = 0; ii < num; ii++) {
	evM_LookupData *odata =  (evM_LookupData*)other.Lookups[ii].dref ();
	if (odata != NULL) {
#if !defined(STAND_ALONE)
	    evM_LookupData *data = new(BASE_SHARED_SHMINFO) evM_LookupData (*odata);
	    Lookups[ii] = *data;
#else
	    evM_LookupData *data = new evM_LookupData (*odata);
	    Lookups[ii] = data;
#endif // !defined(STAND_ALONE)
	}
    }
    return *this;
}

void evM_LookupArray::
SetLocation (int which, int loc)
{
    if (which >= 0) {
	Offsets.PreSize (which);
	Lookups.PreSize (which);
	Offsets[which] = loc;
    	evM_LookupData *data =  (evM_LookupData*) Lookups[which].dref ();
    	if (data == NULL) {
#if  !defined(STAND_ALONE)
	    data = new(BASE_SHARED_SHMINFO) evM_LookupData ();
	    Lookups[which] = *data;
#else
	    data = new evM_LookupData ();
	    Lookups[which] = data;
#endif // !defined(STAND_ALONE)
    	}
    }
}

evM_LookupData &evM_LookupArray::
operator[] (int which)
{
    tr_assert (which >= 0);
    evM_LookupData *data =  (evM_LookupData*)Lookups[which].dref ();
    if (data == NULL) {
#if  !defined(STAND_ALONE)
	data = new(BASE_SHARED_SHMINFO) evM_LookupData ();
	Lookups[which] = *data;
#else
	data = new evM_LookupData ();
	Lookups[which] = data;
#endif // !defined(STAND_ALONE)
    }
    return *data;
}


#if !defined(STAND_ALONE)
void evM_LookupArray::
DebugDump(FILE * fout, int indent) const
{
  int maxOffsets = Offsets.LargestDefined() + 1;
  fprintf(fout, "%sevM_LookupArray::Offsets (%d):\n",  EV_NS (BaseSymbol::Indent (indent)), maxOffsets);
  if(0 < maxOffsets) {
    for(unsigned int oidx = 0; oidx < maxOffsets; ++oidx) {
       fprintf(fout, "%s0x%08x %s",
	       ((oidx % 8) == 0) ? EV_NS (BaseSymbol::Indent (indent + 2)) : "",
	       Offsets[oidx],
	       ((oidx % 8) == 7) ? "\n" : ""
	      );
    }
  }
  fputc((int)'\n', fout);

  int maxLookups = Lookups.LargestDefined() + 1;
  fprintf(fout, "%sevM_LookupArray::Lookups (%d):\n",  EV_NS (BaseSymbol::Indent (indent)), maxLookups);
  if(0 < maxLookups) {
    for(unsigned int lidx = 0; lidx < maxLookups; ++lidx) {
      evM_LookupData * lPtr =  Lookups[lidx].dref();
      lPtr->DebugDump(fout, indent + 2);
    }
  }
  fputc((int)'\n', fout);
}
#endif

/* ***************************************************************************** */
/* evM_XYZDPack */

evM_XYZDPack::
evM_XYZDPack () : NumBits (0), YShift (0), ZShift (0), DShift (0),
		     XMask (0), YMask (0), ZMask (0), DMask (0)
{
}

evM_XYZDPack::
evM_XYZDPack (const evM_XYZDPack &other) : 
			NumBits (other.NumBits), YShift (other.YShift), ZShift (other.ZShift), 
			DShift (other.DShift), XMask (other.XMask), YMask (other.YMask), 
			ZMask (other.ZMask), DMask (other.DMask)
{
}

evM_XYZDPack::
~evM_XYZDPack ()
{
}

evM_XYZDPack &evM_XYZDPack::
operator = (const evM_XYZDPack &other)
{
    NumBits = other.NumBits;
    YShift = other.YShift;
    ZShift = other.ZShift;
    DShift = other.DShift;
    XMask = other.XMask;
    YMask = other.YMask;
    ZMask = other.ZMask;
    DMask = other.DMask;
    return *this;
}

boolean evM_XYZDPack::
operator == (const evM_XYZDPack &other) const
{
    if ((NumBits == other.NumBits) && 
	(YShift == other.YShift) &&
	(ZShift == other.ZShift) &&
	(DShift == other.DShift))
	return TRUE;
    return FALSE;
}

boolean evM_XYZDPack::
operator != (const evM_XYZDPack &other) const
{
    return (*this == other) ? FALSE : TRUE;
}

boolean evM_XYZDPack::
Config (int numX, int numY, int numZ, int numDA)
{
    if (numX < 0) numX = 0;
    if (numY < 0) numY = 0;
    if (numZ < 0) numZ = 0;
    if (numDA < 0) numDA = 0;

    int total_bits = numX + numY + numZ + numDA;
    if (total_bits > 32)
	return FALSE;

    NumBits = total_bits;
    YShift = numX;
    ZShift = numX + numY;
    DShift = numX + numY + numZ;
    XMask = evM_BitMasks[numX];
    YMask = evM_BitMasks[numY];
    ZMask = evM_BitMasks[numZ];
    DMask = evM_BitMasks[numDA];
    return TRUE;
}

void evM_XYZDPack::
GetConfig (int &numX, int &numY, int &numZ) const
{
    numX = YShift;
    numY = ZShift - numX;
    numZ = DShift - numX - numY;
}

int evM_XYZDPack::
GetNumX () const
{
    return YShift;
}

int evM_XYZDPack::
GetNumY () const
{
    return ZShift - YShift;
}

int evM_XYZDPack::
GetNumZ () const
{
    return DShift - ZShift;
}

int evM_XYZDPack::
GetNumD () const
{
    return NumBits - DShift;
}

unsigned32 evM_XYZDPack::
Pack (int Xaddr, int Yaddr, int Zaddr, int Dbit) const
{
    unsigned32 ret = (Xaddr & XMask) | ((Yaddr & YMask) << YShift) | 
			((Zaddr & ZMask) << ZShift) | ((Dbit & DMask) << DShift);
    return ret;
}

unsigned32 evM_XYZDPack::
Pack (int Xaddr, int Yaddr, int Dbit) const
{
    unsigned32 ret = (Xaddr & XMask) | ((Yaddr & YMask) << YShift) | ((Dbit & DMask) << DShift);
    return ret;
}

unsigned32 evM_XYZDPack::
Pack (int Xaddr, int Dbit) const
{
    unsigned32 ret = (Xaddr & XMask) | ((Dbit & DMask) << DShift);
    return ret;
}

int evM_XYZDPack::
GetNumBits () const
{
    return NumBits;
}

void evM_XYZDPack::
Reset ()
{
    YShift = 0;
    ZShift = 0;
    DShift = 0;
    NumBits = 0;
    XMask = 0;
    YMask = 0;
    ZMask = 0;
    DMask = 0;
}

void evM_XYZDPack::
GetFields (int pack, int &Xaddr, int &Yaddr, int &Zaddr, int &Dnum) const
{
    Xaddr = pack & XMask;
    Yaddr = (pack >> YShift) & YMask;
    Zaddr = (pack >> ZShift) & ZMask;
    Dnum = (pack >> DShift) & DMask;
}

/* ***************************************************************************** */
/* evM_RowColPack */

evM_RowColPack::
evM_RowColPack () : CShift (0), NumBits (0), RMask (0), CMask (0)
{
}

evM_RowColPack::
evM_RowColPack (const evM_RowColPack &other) : CShift (other.CShift), NumBits (other.NumBits),
			RMask (other.RMask), CMask (other.CMask)
{
}

evM_RowColPack::
~evM_RowColPack ()
{
}

evM_RowColPack &evM_RowColPack::
operator = (const evM_RowColPack &other)
{
    CShift = other.CShift;
    NumBits = other.NumBits;
    RMask = other.RMask;
    CMask = other.CMask;
    return *this;
}

boolean evM_RowColPack::
operator == (const evM_RowColPack &other) const
{
    if ((CShift == other.CShift) && (NumBits == other.NumBits))
	return TRUE;
    return FALSE;
}

boolean evM_RowColPack::
operator != (const evM_RowColPack &other) const
{
    return (*this == other) ? FALSE : TRUE;
}

boolean evM_RowColPack::
Config (int numRow, int numCol)
{
    if (numRow < 0) numRow = 0;
    if (numCol < 0) numCol = 0;

    int total_bits = numRow + numCol;
    if (total_bits > 32)
	return FALSE;

    CShift = numRow;
    NumBits = total_bits;
    RMask = evM_BitMasks[numRow];
    CMask = evM_BitMasks[numCol];
    return TRUE;
}

void evM_RowColPack::
GetConfig (int &numR, int &numC) const
{
    numR = CShift;
    numC = NumBits - numR;
}

int evM_RowColPack::
GetNumR () const
{
    return CShift;
}

int evM_RowColPack::
GetNumC () const
{
    return NumBits - CShift;
}

unsigned32 evM_RowColPack::
Pack (int Raddr, int Caddr) const
{
    unsigned32 ret = (Raddr & RMask) | ((Caddr & CMask) << CShift);
    return ret;
}

void evM_RowColPack::
GetFields (int pack, int &Raddr, int &Caddr) const
{
    Raddr = pack & RMask;
    Caddr = (pack >> CShift) & CMask;
}

int evM_RowColPack::
GetNumBits () const
{
    return NumBits;
}

void evM_RowColPack::
Reset ()
{
    CShift = 0;
    NumBits = 0;
    RMask = 0;
    CMask = 0;
}


/* ***************************************************************************** */
/* evM_AddressPack */

evM_AddressPack::
evM_AddressPack () : XYZD (), RowCol ()
{
}

evM_AddressPack::
evM_AddressPack (const evM_AddressPack &other) : XYZD (other.XYZD), RowCol (other.RowCol)
{
}

evM_AddressPack::
~evM_AddressPack ()
{
}

evM_AddressPack &evM_AddressPack::
operator = (const evM_AddressPack &other)
{
    XYZD = other.XYZD;
    RowCol = other.RowCol;
    return *this;
}

boolean evM_AddressPack::
operator == (const evM_AddressPack &other) const
{
    if ((XYZD == other.XYZD) && (RowCol == other.RowCol))
	return TRUE;
    return FALSE;
}

boolean evM_AddressPack::
operator != (const evM_AddressPack &other) const
{
    return (*this == other) ? FALSE : TRUE;
}

evM_XYZDPack &evM_AddressPack::
GetXYZD ()
{
    return XYZD;
}

const evM_XYZDPack &evM_AddressPack::
GetXYZD () const
{
    return XYZD;
}

evM_RowColPack &evM_AddressPack::
GetRowCol ()
{
    return RowCol;
}

const evM_RowColPack &evM_AddressPack::
GetRowCol () const
{
    return RowCol;
}

boolean evM_AddressPack::
Valid () const
{
    return ((XYZD.GetNumBits () > 0) || (RowCol.GetNumBits () > 0)) ? TRUE : FALSE;
}

void evM_AddressPack::
Reset ()
{
    XYZD.Reset ();
    RowCol.Reset ();
}

/* ***************************************************************************** */

static struct {
    int32 SegSize;
    int32 BlockSize;
    int32 Shift;
    int32 Mask;
} evx_BlockSizes[] = {
    {	0x20000,	0x2000, 	13,	0x1FFF },	/* 131072 bytes */
    {	0x40000,	0x4000, 	14,	0x3FFF },	/* 262144 bytes */
    {	0x80000,	0x08000, 	15,	0x7FFF },	/* 524288 bytes */
    {	0x100000,	0x10000, 	16,	0x0FFFF },	/* 1048576 bytes */
    {	0x200000,	0x20000, 	17,	0x1FFFF },	/* 2097152 bytes */
    {	0x400000,	0x40000, 	18,	0x3FFFF },	/* 4194304 bytes */
    {	0x800000,	0x080000, 	19,	0x7FFFF },	/* 8388608 bytes */
    {	0x1000000,	0x100000, 	20,	0x0FFFFF }	/* 16777216 bytes */
};

inline int GetBlockShift (int block)	{ return evx_BlockSizes[block].Shift; }
inline int GetBlockMask (int block)	{ return evx_BlockSizes[block].Mask; }
inline int GetBlockSize (int block)	{ return evx_BlockSizes[block].BlockSize; }

static int evxCalcBlockSize (int seg_size)
{
    for (int ii = 0; ii < EV_DIM (evx_BlockSizes); ii++) {
	if ((seg_size <= evx_BlockSizes[ii].SegSize) && (seg_size > (evx_BlockSizes[ii].SegSize >> 1)))
	    return ii;
    }
    return EV_DIM (evx_BlockSizes) - 1;
}

evM_LargeIntArray::
evM_LargeIntArray (int def_value, int step, int start) : 
			DefaultValue (def_value),
#if !defined(STAND_ALONE)
			SizeIndex (evxCalcBlockSize (EV_SharedMemory::SegmentSize())), 
#else
			SizeIndex (evxCalcBlockSize (0xFFFFF)), 
#endif // !defined(STAND_ALONE)
			Arr (BASE_SHMINFO, def_value, step)
{
    if (start > 0)
    	PreSize (start - 1);
}

evM_LargeIntArray::
evM_LargeIntArray (const int *data, int n_elems, int def_value, int step) :
			DefaultValue (def_value),
#if !defined(STAND_ALONE)
			SizeIndex (evxCalcBlockSize (EV_SharedMemory::SegmentSize())), 
#else
			SizeIndex (evxCalcBlockSize (0xFFFFF)), 
#endif // !defined(STAND_ALONE)
			Arr (BASE_SHMINFO, def_value, step)
{
    if ((data != NULL) && (n_elems > 0)) {
	PreSize (n_elems - 1);
	int n_blocks = (n_elems >> GetBlockShift (SizeIndex));
	int offset = 0;
	int block = 0;
	for ( block = 0; block < n_elems; block++) {
	    int *arr = Arr[block].GetArray ();
	    memcpy (arr, &data[offset], GetBlockSize (SizeIndex) * sizeof (int32));
	    offset += GetBlockSize (SizeIndex);
	}
	if (offset < n_elems) {
	    int *arr = Arr[block].GetArray ();
	    memcpy (arr, &data[offset], (n_elems - offset) * sizeof (int32));
	}
    }
}

evM_LargeIntArray::
evM_LargeIntArray (const evM_LargeIntArray &other) :
			DefaultValue (other.DefaultValue),
#if !defined(STAND_ALONE)
			SizeIndex (evxCalcBlockSize (EV_SharedMemory::SegmentSize())), 
#else
			SizeIndex (evxCalcBlockSize (0xFFFFF)), 
#endif // !defined(STAND_ALONE)
			Arr (other.Arr, BASE_SHMINFO)
{
}

evM_LargeIntArray::
~evM_LargeIntArray ()
{
}

int &evM_LargeIntArray::
operator [] (int index)
{
    if (index >= 0) {
	int block = index >> GetBlockShift (SizeIndex);
	return Arr[block][index & GetBlockMask (SizeIndex)];
    }
    static int SafeData = DefaultValue;
    return SafeData;
}

int &evM_LargeIntArray::
operator [] (int index) const
{
     return ((evM_LargeIntArray *) this) -> operator[] (index);
}

evM_LargeIntArray& evM_LargeIntArray::
operator = (const evM_LargeIntArray &other)
{
    DefaultValue = other.DefaultValue;
    SizeIndex = other.SizeIndex;
    Arr = other.Arr;
    return *this;
}

void evM_LargeIntArray::
PreSize(int index)
{
    int last_block = index >> GetBlockShift (SizeIndex);
    int rem = (index & GetBlockMask (SizeIndex));
    for (int ii = 0; ii < last_block; ii++)
	Arr[ii].PreSize (GetBlockSize (SizeIndex));
    Arr[last_block].PreSize (rem);
}

int evM_LargeIntArray::
LargestDefined() const
{
    int last_block = ((evM_LargeIntArray *) this) -> Arr.LargestDefined ();
    for (int ii = last_block; ii >= 0; ii--) {
	int last_def = ((evM_LargeIntArray *) this) -> Arr[ii].LargestDefined ();
	if (last_def > 0)
	    return (ii * GetBlockSize (SizeIndex)) + last_def;
    }
    return -1;
}


/* ***************************************************************************** */


//==========================================================================
// This class is used to read and write the FLM Lookup Data which is stored
// in the evM_LookupArray object.
//==========================================================================


//------------------------------------------------------------------------
// Constructor used for writing data to the .epf file.
//------------------------------------------------------------------------
FLMLookupData::
FLMLookupData(const evM_LookupArray* flmlookup, EV_MemoryDescriptor* mem_desc):
  EVf_Section(EVf_FLMAddrLookup_ID),
  flm_lookup((evM_LookupArray*)flmlookup),
  memory_desc(mem_desc),
  FLMLookupValid(TRUE)
  
{
}

//------------------------------------------------------------------------
// Constructor used for reading data from the .epf file.
//------------------------------------------------------------------------
FLMLookupData::
FLMLookupData (evM_LookupArray* flmlookup, const EV_MemoryDescriptor* mem_desc):
  EVf_Section(EVf_FLMAddrLookup_ID),
  flm_lookup(flmlookup),
  memory_desc((EV_MemoryDescriptor*)mem_desc),
  FLMLookupValid(FALSE)
  
{
}

//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
FLMLookupData::
~FLMLookupData () 
  
{
}

  //------------------------------------------------------------------------
  // Reads the data from the .epf file into the FLMLookup object (passed in
  // via the constructor).  Returns number of bytes read (0 if an error occured).
  //------------------------------------------------------------------------
int FLMLookupData::
FlexRead() 
  
{
  int bytes_read = 0;
  EVf_Section::FlexRead();			// read flex file section header


  int Xbits_file = 0;
  int Ybits_file = 0;
  int Zbits_file = 0;
  int latency_file = 0;
  bytes_read += FLReadInt32(latency_file);
  bytes_read += FLReadInt32(Xbits_file);
  bytes_read += FLReadInt32(Ybits_file);
  bytes_read += FLReadInt32(Zbits_file);

  // check to make sure the memory descriptor that created the FLMLookup data
  // has the same bus sizes as the current shared memory memory descriptor.

  const EVMD_BusDescriptor *x_bus = memory_desc->BusDescriptor (EVMD_ADDRESS_FIELD_ATTR);
  int XBits = (x_bus != NULL) ? x_bus-> BusSize() : 0;
  const EVMD_BusDescriptor *y_bus = memory_desc->BusDescriptor (EVMD_SADDRESS_FIELD_ATTR);
  int YBits = (y_bus != NULL) ? y_bus -> BusSize() : 0;
  const EVMD_BusDescriptor *z_bus = memory_desc->BusDescriptor (EVMD_BANK_FIELD_ATTR);
  int ZBits = (z_bus != NULL) ? z_bus -> BusSize() : 0;
  int latency = memory_desc->GetDUTLatency();

  if (latency == latency_file && Xbits_file == XBits && Ybits_file == YBits && Zbits_file == ZBits)
    FLMLookupValid = TRUE;
  else
    // bus sizes are differnt no need to read the lookup data from the file.
    return bytes_read;

  int num_blocks;
  bytes_read += FLReadInt32(num_blocks);	// read the of mem alg blocks

  if (num_blocks > 0)
    {
      // pre size the lookup array
      (*flm_lookup)[num_blocks -1]; 

      flm_lookup->Offsets.PreSize(num_blocks -1);
      int* offsets = flm_lookup->GetOffsets();
      bytes_read += FLReadInt32Array(offsets, num_blocks);
      int block_index = 0;
      // intialize Offsets and Lookups
      for (block_index = 0; block_index < num_blocks; block_index++)
	flm_lookup->SetLocation(block_index, offsets[block_index]);
      
      for (block_index = 0; block_index < num_blocks; block_index++)
	{
	  // write the contents for each evM_LookupData object.
	  evM_LookupData & LU = (*flm_lookup)[block_index];
          evM_LookupDataStorage & lookup_data = LU.GetStorage();

	  int data_size = 0;
	  int packed_buss_config = 0;
	  int type = 0;
	  bytes_read += FLReadInt32(data_size); 
	  bytes_read += FLreadInt32(packed_buss_config); 
	  bytes_read += FLReadInt32(type); 

	  lookup_data.Type = (EVM_LookupType)type;
	  lookup_data.PB.Config(packed_buss_config);
	  lookup_data.DataSize = data_size;
	  switch (lookup_data.Type) {
	  case EVM_DirectLookup:
	  case EVM_FLOGLookup:
	    {
	      int num_addrs = 0;
	      bytes_read += FLReadInt32(num_addrs);
	      lookup_data.IData.PreSize(num_addrs-1);
	      int* addr_lookup = lookup_data.IData.GetArray();
	      bytes_read += FLReadInt32Array(addr_lookup, num_addrs);

	      int num_counts = 0;
	      bytes_read += FLReadInt32(num_counts);
	      lookup_data.Mask.PreSize(num_counts-1);
	      int* count_array = lookup_data.Mask.GetArray();
	      bytes_read += FLReadInt32Array(count_array, num_counts);
	    }
	    break;



	  case EVM_DeepLookup:
	  case EVM_DeepFLOGLookup:
	    {
	      int num_entries = 0;
	      bytes_read += FLReadInt32(num_entries);
	      lookup_data.OData.PreSize(num_entries);
	      for (int index = 0; index < num_entries; index++)
		{
		  IntArray *lookups = NULL;
#if !defined(STAND_ALONE)
		  lookups = new(BASE_SHARED_SHMINFO) IntArray (BASE_SHARED_SHMINFO);
		  lookup_data.OData[index] = *lookups;
#else
		  lookups  = new IntArray (BASE_SHARED_SHMINFO);
		  lookup_data.OData[index] = lookups;
#endif // !defined(STAND_ALONE)
		  
		  int flmlookup_data_size = 0;
		  bytes_read += FLReadInt32(flmlookup_data_size);
		  lookups->PreSize(flmlookup_data_size-1);
		  int* flmlookup_data = lookups->GetArray();
		  bytes_read += FLReadInt32Array(flmlookup_data, flmlookup_data_size);
	      }
	    }
	    break;
	  }
#if !defined(STAND_ALONE)
          if (LU.Index >= 0)
            LU.Index = EV_CURTP -> Stage3() -> CompressFLMYLookup(LU.Index);
#endif // !defined(STAND_ALONE)
	}
    }    


  return bytes_read;
}

  //------------------------------------------------------------------------
  // Writes the data in the FLMLookup object (passed in via the constructor)
  // to the .epf file. Returns the number of bytes that were written.
  // (0 if an error occured).
  //------------------------------------------------------------------------
int FLMLookupData::
FlexWrite() 
  
{

  int bytes_written = 0;
  EVf_Section::FlexWrite();			


  // Write the memory descriptor bus sizes that were used when the FLMLookup was
  // created.
  if (memory_desc == NULL) return 0;

  const EVMD_BusDescriptor *x_bus = memory_desc->BusDescriptor(EVMD_ADDRESS_FIELD_ATTR);
  int XBits = (x_bus != NULL) ? x_bus -> BusSize() : 0;
  const EVMD_BusDescriptor *y_bus = memory_desc->BusDescriptor(EVMD_SADDRESS_FIELD_ATTR);
  int YBits = (y_bus != NULL) ? y_bus -> BusSize() : 0;
  const EVMD_BusDescriptor *z_bus = memory_desc->BusDescriptor(EVMD_BANK_FIELD_ATTR);
  int ZBits = (z_bus != NULL) ? z_bus -> BusSize() : 0;
  int latency = memory_desc->GetDUTLatency();

  bytes_written += FLWriteInt32(latency);
  bytes_written += FLWriteInt32(XBits);
  bytes_written += FLWriteInt32(YBits);
  bytes_written += FLWriteInt32(ZBits);

  // if latency is -1, it was an expression and the data lookup data cannot be stored
  // in the binary file.
  if (latency == -1) return bytes_written;

    // write the number of mem alg blocks that this object contains
  int num_blocks = (flm_lookup != NULL) ? flm_lookup->GetNumLookups() : 0;
  bytes_written += FLWriteInt32(num_blocks); 
  if (num_blocks > 0)
    {
      int* offsets = flm_lookup->GetOffsets();
      bytes_written += FLWriteInt32Array(offsets, num_blocks);
      
      for (int block_index = 0; block_index < num_blocks; block_index++)
	{
	  // write the contents for each evM_LookupData object.
	  evM_LookupData & LU = (*flm_lookup)[block_index];
          evM_LookupDataStorage & lookup_data = LU.GetStorage();

	  bytes_written += FLWriteInt32(lookup_data.DataSize); 
	  bytes_written += FLWriteInt32((int)lookup_data.PB); 
	  bytes_written += FLWriteInt32(lookup_data.Type); 
	  switch (lookup_data.Type) {
	  case EVM_DirectLookup:
	  case EVM_FLOGLookup:
	    {
	    int* addr_lookup = lookup_data.IData.GetArray();
	    int* count_array = lookup_data.Mask.GetArray();
	    int num_addrs = lookup_data.IData.LargestDefined() + 1;
	    int num_counts = lookup_data.Mask.LargestDefined() + 1;
	    bytes_written += FLWriteInt32(num_addrs);
	    bytes_written += FLWriteInt32Array(addr_lookup, num_addrs);
	    bytes_written += FLWriteInt32(num_counts);
	    bytes_written += FLWriteInt32Array(count_array, num_counts);
	    }
	    break;



	  case EVM_DeepLookup:
	  case EVM_DeepFLOGLookup:
	    {
	    int num_entries = lookup_data.OData.LargestDefined() +1;
	    bytes_written += FLWriteInt32(num_entries);
	    
	    BaseSharedObjectPtr* lookups = (BaseSharedObjectPtr*)lookup_data.OData.GetArray();
	    for (int index = 0; index < num_entries; index++)
	      {
		IntArray* lookup_array = (IntArray*)lookups[index].dref();
		int * flmlookup_data = lookup_array->GetArray();
		int flmlookup_data_size = lookup_array->LargestDefined() +1;
		bytes_written += FLWriteInt32(flmlookup_data_size);
		bytes_written += FLWriteInt32Array(flmlookup_data, flmlookup_data_size);
	      }
	    }
	    break;
	  }
	}
    }    

  return bytes_written;
}


//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* FLMLookupData::
Id() const 
  
{
  return "FLMLookupData";

}





/* ***************************************************************************** */

#endif

#if defined(TPA)

#if !defined(STORED_STATE_HXX__)
#endif
#if !defined(TPA_CONTEXT_H)
#endif
#if !defined(TPA_TEST_CONTEXT_H)
#endif
#include <ev_stored_state.h>


/* 
 * Functions defined in etic/EVe_ApsTopology.cxx 
 */
extern void EVMD_TopoReinstateBank (int32 bank);
extern void EVMD_TopoReloadBank (int32 reload_id, int32 bank);
extern void EVMD_TopoResetReloadInfo (int32 reload_id);
extern boolean EVMD_TopoNeedReloading (int32 reload_id, int32 bank);
extern int32 EVMD_TopoNextAvailableBank ();
/* 
 * Functions defined in etic/EVe_ApsConfiguration.cxx 
 */
extern void EVMD_ConfigReinstateBank (int32 bank);
extern void EVMD_ConfigReloadBank (int32 reload_id, int32 bank);
extern void EVMD_ConfigResetReloadInfo (int32 reload_id);
extern boolean EVMD_ConfigNeedReloading (int32 reload_id, int32 bank);
extern void EVMD_PrepareXBar ();

/* ***************************************************************************** */

/**************************************************************************
                        evW_TS_APS_SSIdData::Execute
	Execute from stored state.
 *************************************************************************/
void evW_TS_APS_SSIdData::
Execute ()
{
#if NEEDS_MOVED_TO_XS_DRIVER
	TR_DEBUG3 (APG_SELECT, BIT_4, 0, "Memory Descriptor. Execute type %s, reload id %d, ssid/bank# %d", 
			EV_NS (EVMD_APSLoaderTypesToName ((EVMD_APS_LDR_TYPES)Type)), ReloadId, DataId);
	switch (Type) {
		case EVw_TOPOLOGY_BANK_NUMBER: 
			/*
		 	 * If reload id does not match with the cached reload id that last occupy a 
			 * resource, select the bank/resource and mark this as needing reloading.
			 * Otherwise, just make the bank/resource active.
			 */
			if (EVMD_TopoNeedReloading (ReloadId, DataId)) {
				DataId = EVMD_TopoNextAvailableBank ();
				EVMD_TopoReloadBank (ReloadId, DataId);
				TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
						"Memory Descriptor. Topo bank %d is marked for reload", DataId);
					
			} else {
				EVMD_TopoReinstateBank (DataId);
				TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
						"Memory Descriptor. Topo bank %d is reinstated", DataId);
			}
			break;
		case EVw_TOPOLOGY_RAM:
			/*
			 * If reloading needed, reexecute from stored state. 
			 * Otherwise, no action is taken.
			 */
			if (EVMD_TopoNeedReloading (ReloadId, -1)) {
				evW_APS_ReloadId::SSExecute (DataId);
				TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
						"Memory Descriptor. Topo ram is executed from ss# %d", DataId);
			}
			/* 
			 * State that further reloading on the same resource by the same 
			 * reload id is not necessary.
			 */
			EVMD_TopoResetReloadInfo (ReloadId);
			break;
    		case EVw_MATRIX_CONFIG_BANK_NUMBER:
			if (EVMD_ConfigNeedReloading (ReloadId, DataId)) {
				EVMD_ConfigReloadBank (ReloadId, DataId);
				TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
						"Memory Descriptor. XBar bank %d is marked for reload", DataId);
			} else {
				EVMD_ConfigReinstateBank (DataId);
				TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
						"Memory Descriptor. XBar bank %d is reinstated", DataId);
			}
			break;
    		case EVw_APS_PIN_ASSIGN:
			evW_APS_ReloadId::SSExecute (DataId);
			TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
					"Memory Descriptor. Aps pin assignment is executed from ss# %d", DataId);
			break;
    		case EVw_MATRIX_CONFIG:	
			if (EVMD_ConfigNeedReloading (ReloadId, -1)) {
				EVMD_PrepareXBar ();
				evW_APS_ReloadId::SSExecute (DataId);
				TR_DEBUG1 (APG_SELECT, BIT_4, 0, 
					"Memory Descriptor. XBar memory is executed from ss# %d", DataId);
			}
			/* 
			 * State that further reloading on the same resource by the same 
			 * reload id is not necessary. And start the hardware programming of
			 * the cross bar matrix.
			 */
			EVMD_ConfigResetReloadInfo (ReloadId);
			break;
    		case EVw_LOAD_MATRICES: // Not used.
		default:
			break;
    	}
#endif
}

/**************************************************************************
                        evW_TS_APS_SSIdData::Attach
 *************************************************************************/
void evW_TS_APS_SSIdData::
Attach ()
{
	switch (Type) {
		case EVw_TOPOLOGY_RAM:
    		case EVw_APS_PIN_ASSIGN:
		case EVw_MATRIX_CONFIG:
			if (DataId != EV_SS_ID_INVALID) {
				evW_APS_ReloadId::SSAttach (DataId);
			}
			break;
		case EVw_TOPOLOGY_BANK_NUMBER:
		case EVw_MATRIX_CONFIG_BANK_NUMBER:
    		case EVw_LOAD_MATRICES:
		default:
			break;
	}
}

/**************************************************************************
                        evW_TS_APS_SSIdData::Detach
 *************************************************************************/
void evW_TS_APS_SSIdData::
Detach ()
{
	switch (Type) {
		case EVw_TOPOLOGY_RAM:
    		case EVw_APS_PIN_ASSIGN:
		case EVw_MATRIX_CONFIG:
			if (DataId != EV_SS_ID_INVALID) {
				evW_APS_ReloadId::SSDetach (DataId);
			}
			break;
		case EVw_TOPOLOGY_BANK_NUMBER:
		case EVw_MATRIX_CONFIG_BANK_NUMBER:
    		case EVw_LOAD_MATRICES:
		default:
			break;
	}
}

/**************************************************************************
                        evW_TS_APS_SSIdData::Delete
	Reset stored states.
 *************************************************************************/
void evW_TS_APS_SSIdData::
Delete ()
{
	switch (Type) {
		case EVw_TOPOLOGY_RAM:
    		case EVw_APS_PIN_ASSIGN:
		case EVw_MATRIX_CONFIG:
			if (DataId != EV_SS_ID_INVALID) {
				evW_APS_ReloadId::SSDelete (DataId);
			}
			break;
		case EVw_TOPOLOGY_BANK_NUMBER:
		case EVw_MATRIX_CONFIG_BANK_NUMBER:
    		case EVw_LOAD_MATRICES:
		default:
			break;
	}
	DataId = EV_SS_ID_INVALID;
	Type = EVw_INVALID_TYPE;
	AddressType = 0;
	ReloadId = 0x07FFFFFF;
}

/* ***************************************************************************** */



/**************************************************************************
                        evW_TS_APS_ReloadRec::evW_TS_APS_ReloadRec
 *************************************************************************/

evW_TS_APS_ReloadRec::
evW_TS_APS_ReloadRec () : NumIds (0), NumAlloc (0), Ids (NULL), BankDone (FALSE)
{
	for (int ii = 0; ii < MAX_TEST_HEAD; ii++)
		Tcid[ii] = 0;
	Tcid[cxt -> test_head] = cxt -> TCID ();
}

evW_TS_APS_ReloadRec::
~evW_TS_APS_ReloadRec ()
{
	Reset ();
	if (Ids != NULL) {
		delete Ids;
		Ids = NULL;
		NumAlloc = 0;
	}
}

/**************************************************************************
                        evW_TS_APS_ReloadRec::Reset
	Reset all stored states belonging to this record of a certain 
	reload id.
 *************************************************************************/
void evW_TS_APS_ReloadRec::
Reset ()
{
	for (int ii = 0; ii < NumIds; ii++)
		Ids[ii].Delete ();
	NumIds = 0;
	BankDone = FALSE;
/*
	ev_WL_WCMResetBits (cxt -> test_head);
	ev_WL_TSSMResetBits (cxt -> test_head);
*/
}

/**************************************************************************
                        evW_TS_APS_ReloadRec::Execute
	Execute all stored states belonging to this record of a certain
	reload id.
 *************************************************************************/
void evW_TS_APS_ReloadRec::
Execute ()
{
	for (int ii = 0; ii < NumIds; ii++)
		Ids[ii].Execute ();
}
/**************************************************************************
                        evW_TS_APS_ReloadRec::Attach
 *************************************************************************/

void evW_TS_APS_ReloadRec::
Attach ()
{
	tr_assert (Tcid[cxt -> test_head] == 0);
	Tcid[cxt -> test_head] = cxt -> TCID ();
	for (int ii = 0; ii < NumIds; ii++)
		Ids[ii].Attach ();
}

/**************************************************************************
                        evW_TS_APS_ReloadRec::Detach
 *************************************************************************/
void evW_TS_APS_ReloadRec::
Detach ()
{
	tr_assert (Tcid[cxt -> test_head] == cxt -> TCID ());
	for (int ii = 0; ii < NumIds; ii++)
		Ids[ii].Detach ();
	Tcid[cxt -> test_head] = 0;
}

/**************************************************************************
                        evW_TS_APS_ReloadRec::TcidUsed
 *************************************************************************/
boolean evW_TS_APS_ReloadRec::
TcidUsed (int tcid) const
{
	for (int ii = 0; ii < MAX_TEST_HEAD; ii++) {
		if (Tcid[ii] == tcid) {
			return TRUE;
		}
	}
	return FALSE;
}

/**************************************************************************
                        evW_TS_APS_ReloadRec::AddId
	Add a new stored state id to a given record of a certain reload id.
 *************************************************************************/
int evW_TS_APS_ReloadRec::
AddId (EVMD_APS_LDR_TYPES type, int addr_type, int RId, int Data)
{
	TR_DEBUG4 (APG_SELECT, BIT_4, 0, 
		"Memory Descriptor. AddId type %s, %s address type, reload id %d, ssid/bank# %d", 
		EV_NS (EVMD_APSLoaderTypesToName (type)), addr_type == 0 ? "Primary" : "Secondary", RId, Data);
	if (type != EVw_INVALID_TYPE) {
		if (NumIds >= NumAlloc) {		/* Do a realloc */
			int NextStep = NumIds + 32 - (NumIds % 32);
			evW_TS_APS_SSIdData *NextAlloc = new evW_TS_APS_SSIdData[NextStep];
			if (NumIds > 0) {
				memcpy (NextAlloc, Ids, NumIds * sizeof (evW_TS_APS_SSIdData));
			}
			delete Ids;
			Ids = NextAlloc;
			NumAlloc = NextStep;
		}
		Ids[NumIds].Type = type;
		Ids[NumIds].AddressType = addr_type;
		Ids[NumIds].ReloadId = RId;
		Ids[NumIds].DataId = Data;
		if ((type == EVw_TOPOLOGY_BANK_NUMBER) || (type == EVw_MATRIX_CONFIG_BANK_NUMBER)) {
			BankDone = TRUE;
		}
		TR_DEBUG6 (APG_SELECT, BIT_4, 0, 	
			"Memory Descriptor. %dth id added for type %s(%d), %s address type, reload id %d, ssid/bank# %d",
			NumIds, EV_NS (EVMD_APSLoaderTypesToName ((EVMD_APS_LDR_TYPES) Ids[NumIds].Type)),
			Ids[NumIds].Type, Ids[NumIds].AddressType == 0 ? "Primary" : "Secondary",
			Ids[NumIds].ReloadId, Ids[NumIds].DataId);
		return NumIds++;
	}
	return -1;
}

/* ***************************************************************************** */

/**************************************************************************
                        evW_TS_APS_Reload::SetRec
	Associated a record with this reload id.
 *************************************************************************/
void evW_TS_APS_Reload::
SetRec (evW_TS_APS_ReloadRec *new_rec)
{
	if (new_rec != NULL) {
		evW_TS_APS_ReloadRec *Rec = GetRec ();
		if (Rec != NULL) {
			delete Rec;
		}
		Data = new_rec;
	}
}

/**************************************************************************
                        evW_TS_APS_Reload::Execute
	Execute from this reload id.
 *************************************************************************/
void evW_TS_APS_Reload::
Execute ()
{
	evW_TS_APS_ReloadRec *Rec = GetRec ();
	if (Rec != NULL) {
		Rec -> Execute ();
	}
}

/**************************************************************************
                        evW_TS_APS_Reload::Reset
	Reset this reload id.
 *************************************************************************/
void evW_TS_APS_Reload::
Reset ()
{
	evW_TS_APS_ReloadRec *Rec = GetRec ();
	if (Rec != NULL) {
		Rec -> Reset ();
	}
}

/**************************************************************************
                        evW_TS_APS_Reload::Attach
 *************************************************************************/
void evW_TS_APS_Reload::
Attach ()
{
	evW_TS_APS_ReloadRec *Rec = GetRec ();
	tr_assert (Rec != NULL);
	Rec -> Attach ();
}

/**************************************************************************
                        evW_TS_APS_Reload::Detach
 *************************************************************************/
void evW_TS_APS_Reload::
Detach ()
{
	evW_TS_APS_ReloadRec *Rec = GetRec ();
	tr_assert (Rec != NULL);
	Rec -> Detach ();
}

/**************************************************************************
                        evW_TS_APS_Reload::ReadyForDelete
 *************************************************************************/
void evW_TS_APS_Reload::
ReadyForDelete ()
{
	evW_TS_APS_ReloadRec *Rec = GetRec ();
	if (Rec != NULL) {
		delete Rec;
		Data = NULL;
	}
}

/**************************************************************************
                        evW_TS_APS_Reload::TcidUsed
 *************************************************************************/
boolean evW_TS_APS_Reload::
TcidUsed (int tcid) const
{
	evW_TS_APS_ReloadRec *Rec = ((evW_TS_APS_Reload *) this) -> GetRec ();
	if (Rec != NULL) {
		return Rec -> TcidUsed (tcid);
	}
	return TRUE;
}

/* ***************************************************************************** */

/* ***************************************************************************** */
/* ***************************************************************************** */
/* evW_APS_ReloadId */
/* ***************************************************************************** */
/* ***************************************************************************** */

evW_APS_ReloadId **evW_APS_ReloadId::Arr = NULL;
int evW_APS_ReloadId::ArrSize = 0;
int evW_APS_ReloadId::NumIds = 0;

/* ***************************************************************************** */

evW_APS_ReloadId::
evW_APS_ReloadId (int id, const char *name) : RId (id), Name (NULL), Users (1), Data (NULL), DataSize (0)
{
	if (name != NULL) {
		int len = strlen (name);
		Name = new char[len + 2];
		strcpy (Name, name);
	}
}

/* ***************************************************************************** */

evW_APS_ReloadId::
~evW_APS_ReloadId ()
{
	if (Name != NULL) {
		delete Name;
		Name = NULL;
	}
	RId = -1;
	Users = 0;
}

/* ***************************************************************************** */

const char *evW_APS_ReloadId::
GetName () const
{
	return Name;
}

/* ***************************************************************************** */

void evW_APS_ReloadId::
IncUsers ()
{
	Users++;
	Attach ();
}

/* ***************************************************************************** */
/* static methods */

int evW_APS_ReloadId::
AllocateId (const char *name)
{
	TR_DEBUG1(APG_SELECT, BIT_4, 0, "Memory Descriptor. AllocateId for %s", name);
	int ret = NumIds;
	for (int ii = 0; ii < NumIds; ii++) {
		if (Arr[ii] == NULL) {
			ret = ii;
			break;
		}
	}
	if (ret >= ArrSize) {			/* reallocate array */
		int NextStep = ret + 100 - (ret % 100);
		evW_APS_ReloadId **NextArr = new evW_APS_ReloadId *[NextStep];
		if (NumIds > 0) {
			memcpy (NextArr, Arr, NumIds * sizeof (evW_APS_ReloadId *));
		}
		memset (&(NextArr[NumIds]), char (NULL), (NextStep - NumIds) * sizeof (evW_APS_ReloadId *));
		delete Arr;
		Arr = NextArr;
		ArrSize = NextStep;
	}
	evW_APS_ReloadId *RelId = CreateIdRec (ret, name);
	Arr[ret] = RelId;
	if (ret >= NumIds) {
		NumIds = ret + 1;
	}
	TR_DEBUG2 (APG_SELECT, BIT_4, 0, "Memory Descriptor. AllocateId:<reload id, Rec> = <%d 0x%x>", ret, RelId);
	return ret;
}

/* ***************************************************************************** */

int evW_APS_ReloadId::
FindId (const char *name, boolean BumpUsage)
{
	for (int ii = 0; ii < NumIds; ii++) {
		if (Arr[ii] != NULL) {
			const char *rec_name = Arr[ii] -> GetName ();
			if ((rec_name != NULL) && (strcmp (rec_name, name) == 0)) {
				if (BumpUsage) {
					Arr[ii] -> IncUsers ();
				}
				return ii;
			}
		}
	}
	return -1;
}

/* ***************************************************************************** */

evW_APS_ReloadId *evW_APS_ReloadId::
GetIdRec (int id)
{
	if ((id >= 0) && (id < NumIds)) {
		return Arr[id];
	}
	return NULL;
}

/* ***************************************************************************** */

int evW_APS_ReloadId::
SSCreate ()
{
	tr_assert (Current_SS_Open == NULL);
	ev_StoredState *ptr = Global_SS_Array -> Allocate (cxt -> TCID (), 0, EV_SS_TY_SEQ);
	if (ptr != NULL) {
		ptr -> Open ();
        	Current_SS_Open = ptr;
        	ev_SwitchToSS ();
        	return ptr -> ID ();
	}
	return EV_SS_ID_INVALID;
}

/* ***************************************************************************** */

void evW_APS_ReloadId::
SSClose ()
{
       if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
       		Current_SS_Open -> Close ();
        	Current_SS_Open = NULL;
        	ev_SwitchToNormal ();
	}
}

/* ***************************************************************************** */

void evW_APS_ReloadId::
SSDetach (int id)
{
	Global_SS_Array -> DeAllocate (ev_SS_Owner::TestContext, cxt -> TCID (), 0, id);
}

/* ***************************************************************************** */

void evW_APS_ReloadId::
SSAttach (int id)
{
	ev_StoredState *ptr = Global_SS_Array -> GetSS (id);
	tr_assert (ptr != NULL);
	ptr -> Reg (ev_SS_Owner::TestContext, cxt -> TCID (), 0);
}

/* ***************************************************************************** */

void evW_APS_ReloadId::
SSDelete (int id)
{
	ev_StoredState *ptr = Global_SS_Array -> GetSS (id);
	tr_assert (ptr != NULL);
	Global_SS_Array -> DeAllocate (ev_SS_Owner::TestContext, cxt -> TCID (), 0, id);
}

/* ***************************************************************************** */
/* virtual methods */

void evW_APS_ReloadId::
Execute ()
{
}

/* ***************************************************************************** */

void evW_APS_ReloadId::
Reset ()
{
}

/* ***************************************************************************** */

void evW_APS_ReloadId::
ReadyForDelete ()
{
}

/* ***************************************************************************** */

void evW_APS_ReloadId::
Attach ()
{
}

/* ***************************************************************************** */

void evW_APS_ReloadId::
Detach ()
{
}

/* ***************************************************************************** */

boolean evW_APS_ReloadId::
TcidUsed (int) const
{
    return FALSE;
}

/**************************************************************************
                        evW_APS_ReloadId::CreateIdRec
 *************************************************************************/
evW_APS_ReloadId *evW_APS_ReloadId::
CreateIdRec (int id, const char *name)
{
	evW_TS_APS_Reload *rec = new evW_TS_APS_Reload (id, name);
	return rec;
}

/* ***************************************************************************** */
/* ***************************************************************************** */


#endif		/* #if defined(TPA) */
