


 
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <limits.h>
#include "GenericMicroInstr.h"
#include <alloca.h>


#include <TriggerRefId.hxx>
#include <PatternLV.hxx>

#define	REF_TBL_INCR	1
static int curr_len = 0;
const char* rptName = "RPT";

static EVi_Catagory instr_catagory[EVi_CATAGORY_CNT] = {
        { "RPT",         EVi_NOP,       1 },
        { "RPTP",        EVi_NOP,       1 },
        { "SHD",         EVi_NOP,       1 },
        { "NOP",         EVi_NOP,       0 }
};

#if defined (STAND_ALONE)
//struct VX6_RepeatLookupT *VX6_DPM_MicroInstr::RptLookup = NULL;
VirtVPtrArray MicroInstParser::code_tables(4,4);
std::stack<LoopRefData>  MicroInstParser::loopCheck;

// temporary code to support pattern compile
static char nop_str[4];

#endif // #if defined (STAND_ALONE)


/*
 * constructor for the MicroInstr class.
 * put all the recognizable tokens into the Dictionary object
 */
MicroInstParser::
MicroInstParser(int id, 
		boolean generic,
		EV_PatternType pattern_type,
		boolean msdi):
  MicroParserId(id),
  Generic(generic),
  MSDI(msdi),
  code_table( NULL ),
  type1_instructions( NULL ),
  type1_instructions_mask(0),
  type2_instructions( NULL ),
  type2_instructions_mask(0),
  type4_instructions( NULL ),
  conditions( NULL ),
  arm_types(NULL),
  spmatch_types(NULL),
  flags( NULL ),
  instr( 0 ),
  instr4( 0 ),
  type4_instr_parsed( 0 ),	/* declated protected, so as can be accessed from derived class method ProcessCatagory() */
  type1_key_parsed(0),          /* cached value of last type1 key parsed */
  type4_key_parsed( 0 ),	/* cached value of last type4 key parsed */
  state(),
  value(),
  trigused(32, 1),
  initused(32, 1),
  startused(32, 1),
  nextused(32, 1),
  holdused(32, 1),
  alignused(32, 1),
  MaxRepeatCount(0),
  SendPipeline(64),
  MatchPipeline(145),
  Catagory(0),
  PatContent(pattern_type.GetPatternContent())



{
  /*
   * clear all member variables, and initialize state to MicroInstParser::INSTR_STATE
   */
  ClearState(TRUE, FALSE);
  LoadMicroInstTables(pattern_type);

}



//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
void MicroInstParser::
ClearState(int init_triggers, int validate)
{
  instr = instr4 = 0;
  type4_instr_parsed = 0;
  type1_key_parsed = 0;
  type4_key_parsed = EVi_LAST_TYPE4_INSTR;
  state = MicroInstParser::INSTR_STATE;
  value = 0; type1_instr_parsed = 0; get_repeat_cnt = 0;
  
  
  if (init_triggers)
    {
      InitTriggerParse();
      InitPinReferenceParse();
    }
  
  param_type = EVi_NO_PARAM;
  validate_only = validate;
}





//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
void MicroInstParser::
LoadMicroInstTables(EV_PatternType pattern_type)
{
    int i, j;
    char buf[EVi_INSTR_LEN+3];
    
    UTLPatternContent content = pattern_type.GetPatternContent();
    int parser_index = content;
    EV_LookupTable* lcode_table = (EV_LookupTable*)code_tables[parser_index].dref();
    if (lcode_table == NULL) {
	lcode_table = new EV_LookupTable(CHAR_MAX);
	code_tables[parser_index] = lcode_table;
    }

    switch (content) {
    case UTL_USEQ_PAT:
    case UTL_LOGIC_PAT: {
	
	    // Generic Logic pattern instructions
	    
	    /*
	     * keys for type1 instructions are between ranges EVi_FIRST_TYPE1_INSTR, and EVi_LAST_TYPE1_INSTR
	     */
	    for (i=0, j=(int)EVi_FIRST_TYPE1_INSTR; i < GENERIC_VLSI_TYPE1_INSTR_CNT && j < (int)EVi_LAST_TYPE1_INSTR; i++, j++) {
		lcode_table->AddWord(generic_vlsi_type1_instructions[i].name, j);
	    }
	    EV_ASSERT1(j < (int)EVi_LAST_TYPE1_INSTR, "Number of type1 instructions exceeded preset limit of %d instructions.\n", EVi_LAST_TYPE1_INSTR-EVi_FIRST_TYPE1_INSTR);
	    
	    /*
	     * keys for type2 instructions are between ranges EVi_FIRST_TYPE2_INSTR, and EVi_LAST_TYPE2_INSTR
	     */
	    for (i=0, j=(int)EVi_FIRST_TYPE2_INSTR; i < GENERIC_VLSI_TYPE2_INSTR_CNT && j < (int)EVi_LAST_TYPE2_INSTR; i++, j++) {
		lcode_table->AddWord(generic_vlsi_type2_instructions[i].name, j);
	    }
	    EV_ASSERT1(j < (int)EVi_LAST_TYPE2_INSTR, "Number of type2 instructions exceeded preset limit of %d instructions.\n", EVi_LAST_TYPE2_INSTR-EVi_FIRST_TYPE2_INSTR);
	    
	    
	    /* 
	     * keys for type4 instructions are between ranges EVi_FIRST_TYPE4_INSTR, and EVi_LAST_TYPE4_INSTR
	     */
	    for (i=0, j=(int)EVi_FIRST_TYPE4_INSTR; i < GENERIC_VLSI_TYPE4_INSTR_CNT && j < (int)EVi_LAST_TYPE4_INSTR; i++, j++) {
		lcode_table->AddWord(generic_vlsi_type4_instructions[i].name, j);
	    } 
	    EV_ASSERT1(j < (int)EVi_LAST_TYPE4_INSTR, "Number of type4 instructions exceeded preset limit of %d instructions.\n", EVi_LAST_TYPE4_INSTR-EVi_FIRST_TYPE4_INSTR);
	    
	    
	    /* 
	     * keys for conditional parameters are between ranges EVi_FIRST_COND, and EVi_LAST_COND
	     */
	    for (i=0, j=(int)EVi_FIRST_COND; i < GENERIC_VLSI_COND_CNT && j < (int)EVi_LAST_COND; i++, j++) { 
		/*
		 * prepend a prefix to dis-ambigious conditional parameters, flags, and/or modes with the same names
		 */
		(void)strcpy(buf, EVi_COND_PREFIX);
		(void)strcat(buf, generic_vlsi_conditions[i].name);
		lcode_table->AddWord(buf, j);
	    }
	    EV_ASSERT1(j < (int)EVi_LAST_COND, "Number of conditional parameter types exceeded preset limit of %d.\n", EVi_LAST_COND-EVi_FIRST_COND);

	    /* 
	     * keys for arm_type parameters are between ranges EVi_FIRST_ARM, and EVi_LAST_ARM
	     */

 
	    for (i=0, j=(int)EVi_FIRST_ARM_TYPE; i < GENERIC_VLSI_ARM_CNT && j < (int)EVi_LAST_ARM_TYPE; i++, j++) { 
		(void)strcpy(buf, generic_vlsi_arm_types[i].name);
		lcode_table->AddWord(buf, j);
	    }
	    EV_ASSERT1(j < (int)EVi_LAST_ARM_TYPE, "Number of arm parameter types exceeded preset limit of %d.\n", EVi_LAST_ARM_TYPE-EVi_FIRST_ARM_TYPE);

	    /* 
	     * keys for spmatch_type parameters are between ranges EVi_FIRST_SPMATCH, and EVi_LAST_ARM
	     */

 
	    for (i=0, j=(int)EVi_FIRST_SPMATCH_TYPE; i < GENERIC_VLSI_SPMATCH_CNT && j < (int)EVi_LAST_SPMATCH_TYPE; i++, j++) { 
		(void)strcpy(buf, generic_vlsi_spmatch_types[i].name);
		lcode_table->AddWord(buf, j);
	    }
	    EV_ASSERT1(j < (int)EVi_LAST_SPMATCH_TYPE, "Number of spmatch parameter types exceeded preset limit of %d.\n", EVi_LAST_SPMATCH_TYPE-EVi_FIRST_SPMATCH_TYPE);

	    
	    /*
	     * keys for flag parameters are between ranges EVi_FIRST_FLAG, and EVi_LAST_FLAG
	     */
	    for (i=0, j=(int)EVi_FIRST_FLAG; i < GENERIC_VLSI_FLAG_CNT && j < (int)EVi_LAST_FLAG; i++, j++) { 
		/*
		 * prepend a prefix to dis-ambigious conditional parameters, flags, and/or modes with the same names
		 */
		(void)strcpy(buf, EVi_FLAG_PREFIX);
		(void)strcat(buf, generic_vlsi_flags[i].name);
		lcode_table->AddWord(buf, j);
	    }
	    EV_ASSERT1(j < (int)EVi_LAST_FLAG, "Number of flag parameter types exceeded preset limit of %d.\n", EVi_LAST_FLAG-EVi_FIRST_FLAG);
	    
	    /*
	     * Keys for special symbol of RPT instruction
	     */
	    for (i=0, j=(int)EVi_FIRST_RPT_SYMB; i < GENERIC_RPT_INSTR_CNT && j < (int)EVi_LAST_RPT_SYMB; i++, j++)
		lcode_table->AddWord(generic_rpt_instructions[i].name, j);
	    EV_ASSERT1(j < (int)EVi_LAST_RPT_SYMB, "Number of symbolic rpt parameter types exceeded preset limit of %d.\n", EVi_LAST_RPT_SYMB-EVi_FIRST_RPT_SYMB);
	    
	    // FIX ME: Setting these values is only temporary for the compiler until the dynamic compile
	    // capability is implemented. These values are the DMD values.
	    SendPipeline = 96;
	    MatchPipeline = 96;
	    
	    MaxRepeatCount = 0x7FFFFFFF;
	    type1_instructions_mask = UTL_GENERIC_TYPE1_MASK;
	    
	    code_table = lcode_table;
	    type1_instructions = generic_vlsi_type1_instructions;
	    type2_instructions = generic_vlsi_type2_instructions;
	    type4_instructions = generic_vlsi_type4_instructions;
	    conditions = generic_vlsi_conditions;
	    arm_types = generic_vlsi_arm_types;
	    spmatch_types = generic_vlsi_spmatch_types;
	    flags = generic_vlsi_flags;
        }
	break;

    case UTL_KAP_PAT: {
	    // Generic KeepAlive pattern instructions
	    /*
	     * keys for type1 instructions are between ranges EVi_FIRST_TYPE1_INSTR, and EVi_LAST_TYPE1_INSTR
	     */
	    for (i=0, j=(int)EVi_FIRST_TYPE1_INSTR; i < GENERIC_KAP_TYPE1_INSTR_CNT && j < (int)EVi_LAST_TYPE1_INSTR; i++, j++) {
		lcode_table->AddWord(kap_type1_instructions[i].name, j);
	    }
	    EV_ASSERT1(j < (int)EVi_LAST_TYPE1_INSTR, "Number of type1 instructions exceeded preset limit of %d instructions.\n", EVi_LAST_TYPE1_INSTR-EVi_FIRST_TYPE1_INSTR);

	    MaxRepeatCount = 0x7FFFFFFF;
	    type1_instructions_mask = UTL_GENERIC_TYPE1_MASK;

	    code_table = lcode_table;
	    type1_instructions = kap_type1_instructions;
	    type2_instructions = NULL;
	    type4_instructions = NULL;
        }
	break;



    case UTL_SCAN_PAT: {
	    // Generic Scan/KeepAlive pattern instructions
	    /*
	     * keys for type1 instructions are between ranges EVi_FIRST_TYPE1_INSTR, and EVi_LAST_TYPE1_INSTR
	     */
      // SPR 161384 Klocwork memory leak
	    for (i=0, j=(int)EVi_FIRST_TYPE1_INSTR; i < GENERIC_SCAN_TYPE1_INSTR_CNT && j < (int)EVi_LAST_TYPE1_INSTR; i++, j++) {
		lcode_table->AddWord(scan_type1_instructions[i].name, j);
	    }
	    EV_ASSERT1(j < (int)EVi_LAST_TYPE1_INSTR, "Number of type1 instructions exceeded preset limit of %d instructions.\n", EVi_LAST_TYPE1_INSTR-EVi_FIRST_TYPE1_INSTR);

	    MaxRepeatCount = 0x7FFFFFFF;
	    type1_instructions_mask = UTL_GENERIC_TYPE1_MASK;

	    code_table = lcode_table;
	    type1_instructions = scan_type1_instructions;
	    type2_instructions = NULL;
	    type4_instructions = NULL;
        }
	break;
    }
}



//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
Parse(const char *cmd_str, 
      int &label_cnt, 
      EVi_RefTable *&ref_tbl, 
      boolean init_triggers)
{
  int	catagory;
  ClearState(init_triggers, FALSE);

  if (cmd_str == NULL) return TRUE;
  int parsed_micro_len = strlen(cmd_str);
  char* parsed_micro = (char *)alloca(parsed_micro_len+1);
  strcpy(parsed_micro, cmd_str);
  return ParseString(parsed_micro, label_cnt, ref_tbl, catagory);
}


//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
Parse(const char *cmd_str, 
      boolean init_triggers)
{
  ClearState(init_triggers, FALSE);
  return ParseString(cmd_str);
}


//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ParseAndUpdateMicoStr(char *cmd_str, 
      int &catagory, 
      int &label_cnt, 
      EVi_RefTable *&ref_tbl, 
      boolean init_triggers)
{
  ClearState(init_triggers, FALSE);
  return ParseString(cmd_str, label_cnt, ref_tbl, catagory);
}


//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
Validate(const char *cmd_str, 
	 int &catagory, 
	 int &label_cnt, 
	 EVi_RefTable *&ref_tbl, 
	 boolean init_triggers)
{
  ClearState(init_triggers, TRUE);
  
  if (cmd_str == NULL) return TRUE;
  int parsed_micro_len = strlen(cmd_str);
  char* parsed_micro = (char *)alloca(parsed_micro_len+1);
  strcpy(parsed_micro, cmd_str);
  bool status = ParseString(parsed_micro, label_cnt, ref_tbl, catagory);
  return status;
}


//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
void FreeRefTable(EVi_RefTable*& ref_tbl, int& cnt)
{
  if (ref_tbl == NULL)
    return;
  for (int ii=0; ii < cnt; ii++) {
    if( ref_tbl[ii].label ) free(ref_tbl[ii].label);
    ref_tbl[ii].label = NULL;
  }
  free((char*)ref_tbl);
  ref_tbl = NULL;
  cnt = 0;
}



//-------------------------------------------------------------------------------------------------------
// This function checks for parentheses for the FLAG and MODE instructions
// returns TRUE if successful, FALSE otherwise.
//-------------------------------------------------------------------------------------------------------
boolean
ParseOptionalParens(const char *cmd, const char *cmd_string, boolean& paren_found)
{
  int jj = 0;
  int kk = 0;
  char *sgmnt = NULL;
  paren_found = FALSE;
  
  sgmnt = (char *)strstr(cmd_string, cmd);
  int sgmnt_len = strlen(sgmnt);
  int len = strlen(cmd);  // length of command
  if (sgmnt == NULL)
    return FALSE;
  int segment_stat_index =  (sgmnt - cmd_string);
  for (jj = segment_stat_index + len; cmd_string[jj] == ' ' || cmd_string[jj] == '\t'; jj++)
    ;
  if (cmd_string[jj] != '(') {  // optional paren if only one flag being set
    paren_found = FALSE ;
    for (kk = jj+1; cmd_string[kk] != ',' && cmd_string[kk] != ')' 
	   && cmd_string[kk] != '\t' && cmd_string[kk] != ' ' && cmd_string[kk] != '(' && kk < sgmnt_len-1; 
	 kk++)
      ;
    // misplaced left paren or missing left paren to match right
    if ((cmd_string[kk] == ')') /* || (cmd_string[kk] == ',') */ || cmd_string[kk] == '(') 
      return FALSE;
  }
  else {
    paren_found = TRUE;
    for (kk = jj+1;  cmd_string[kk] != ')' && cmd_string[kk] != '(' && kk < segment_stat_index + sgmnt_len-1; kk++)
      ;
    if (cmd_string[kk] != ')' )  // left parent requires matching right paren
      return FALSE;
    
//     int cmd_len = strlen(cmd_string);
//     // skip any blank space after the end )
//     for (kk = kk+1; kk < cmd_len && cmd_string[kk] == ' ' || cmd_string[kk] == '\t'; kk++);
    
//     if (kk < cmd_len)      // something after the right paren
//       return FALSE;
  }
  return TRUE;
}


struct MicroInstrParseStruct {
    const char *cmd_str;
    int cmd_str_length;
    char *cmd_string;
    char *ret_string;
    char *token;
    int token_offset;
    bool parenFound;

    MicroInstrParseStruct(const char *ui_cmd_str);
    ~MicroInstrParseStruct();
};

MicroInstrParseStruct::
MicroInstrParseStruct (const char *ui_cmd_str) :
    cmd_str(NULL),
    cmd_str_length(0),
    cmd_string(NULL),
    token(NULL),
    ret_string(NULL),
    token_offset(0),
    parenFound(false)
{
    cmd_str = ui_cmd_str;
    cmd_str_length = strlen(cmd_str);
    cmd_string = new char[cmd_str_length + 1];
    (void)strcpy(cmd_string, cmd_str);
    ret_string = new char[cmd_str_length + 10];
    ret_string[0] = '\0';
    token = NULL;
    token_offset = 0;
}

MicroInstrParseStruct::
~MicroInstrParseStruct ()
{
    cmd_str = NULL;
    cmd_str_length = 0;
    if (cmd_string != NULL) {
        delete[] cmd_string;
        cmd_string = NULL;
    }
    if (ret_string != NULL) {
        delete[] ret_string;
        ret_string = NULL;
    }
    token = NULL;
    token_offset = 0;
}

//-------------------------------------------------------------------------------------------------------
//
// this function parses micro instruction(s) as inputs.
//
// it behaves as a finite state machine in parsing the micro instructions; it begins with a INSTR_STATE
// and expects either a type1 or a type2 instruction, after that, it then enters a COND_STATE (for
// conditional parameter), FLAG_STATE (for flag parameter), ARM_STATE (for arm parameter), SPMATCH_STATE, or a
// PARAM_STATE (for other parameters).  In the case of FLAG_STATE and MODE_STATE, the state machine will
// continue to stay in the same state as long as there are more flag or mode parameters to be processed.
// After the COND_STATE, FLAG_STATE, ARM_STATE, SPMATCH_STATE, or PARAM_STATE, the state machine then enter 
// the INSTR_STATE again, expecting another type1(only one type1 instruction per vector though) or a type2 instruction.
//
// returns TRUE if successful, FALSE otherwise.
// in addition, if the parameter of a micro instruction is a label, the label string is returned via the
// 'ref_tbl' function parameter with the 'label_cnt' set to the number of labels processed.
//-------------------------------------------------------------------------------------------------------

boolean MicroInstParser::
ParseString(char *cmd_str, 
	    int &label_cnt, 
	    EVi_RefTable *&ref_tbl, 
	    int &catagory, 
	    int inst_to_remove,
	    InstrType type_to_remove)
{
  boolean remove_inst = FALSE;
  if( ref_tbl ) FreeRefTable( ref_tbl, label_cnt );
  ref_tbl = NULL;

  MicroInstrParseStruct parseStruct (cmd_str);
  InstrType	instr_type;
  
  label_cnt = 0;
  catagory = 0;
  int inst_value = -1;
  
  /*
   * process the first token, this should be an instruction,
   * all spaces is equivalent to no-op.
   */
  if ((parseStruct.token = strtok(parseStruct.cmd_string, "\t ,(")) == NULL) {
    return TRUE;
  }
  
  boolean paren_found = FALSE;
  while (parseStruct.token != NULL) {
    switch (state) {
    case MicroInstParser::INSTR_STATE:
      if (!ParseInstr(parseStruct.token, parseStruct.cmd_str, inst_value, instr_type)) {
	return FALSE;
      }
      
      remove_inst = FALSE;
      if (CurrentInstType(instr_type, inst_value, type_to_remove, inst_to_remove))
	remove_inst = TRUE;
      
      if (remove_inst == FALSE)
	{
	  (void)strcat(parseStruct.ret_string, ","); 
	  (void)strcat(parseStruct.ret_string, parseStruct.token); 
	}
      if ((state == MicroInstParser::FLAG_SET_STATE)  ||
	  (state == MicroInstParser::FLAG_RESET_STATE)) {
	if (remove_inst == FALSE)
	  {
	    (void)strcat(parseStruct.ret_string, "("); 
	  }
      }
      break;
    case MicroInstParser::COND_STATE:
      if (!ParseCond(parseStruct.token)) {
	return FALSE;
      }
      if (remove_inst == FALSE)
	{
	  (void)strcat(parseStruct.ret_string, " "); 
	  (void)strcat(parseStruct.ret_string, parseStruct.token); 
	}
      break;
    case MicroInstParser::ARM_STATE:
      if (!ParseArmType(parseStruct.token)) {
	return FALSE;
      }
      if (remove_inst == FALSE)
	{
	  (void)strcat(parseStruct.ret_string, " "); 
	  (void)strcat(parseStruct.ret_string, parseStruct.token); 
	}
      break;
    case MicroInstParser::SPMATCH_STATE:
      if (!ParseSPMatchType(parseStruct.token)) {
	return FALSE;
      }
      if (remove_inst == FALSE)
	{
	  (void)strcat(parseStruct.ret_string, " "); 
	  (void)strcat(parseStruct.ret_string, parseStruct.token); 
	}
      break;
    case MicroInstParser::FLAG_SET_STATE:
        if (!ParseFlag(parseStruct.token, MicroInstParser::FLAG_SET_STATE, parseStruct.ret_string)) {
            return FALSE;
        }
        break;
    case MicroInstParser::FLAG_RESET_STATE:
        if (!ParseFlag(parseStruct.token, MicroInstParser::FLAG_RESET_STATE, parseStruct.ret_string)) {
            return FALSE;
        }
        break;
    case MicroInstParser::PARAM_STATE:
      {
	if (!ParseParam(parseStruct.token, label_cnt, ref_tbl, catagory, instr_type, TRUE, parseStruct.ret_string, remove_inst)) {
	  return FALSE;
	}
      }
      break;
    default:
      /*
       * illegal state
       */
      return FALSE;
    }
    
    if ((state == MicroInstParser::FLAG_SET_STATE) || (state == MicroInstParser::FLAG_RESET_STATE) ||
	((state == MicroInstParser::PARAM_STATE) && 
	 ((param_type == EVi_NON_NUMERIC_LABEL)))) {
      /*
       * if the instruction is FLAG , look for comma only as the separator, hence an 
       * example token will look like "F1 ON";
       * in case of a label, an example will look like "START_FUNC +3"
       */
      parseStruct.token = strtok(NULL, ",");
    } else  {
      /*
       * otherwise, use both spaces and comma as separator 
       */
      parseStruct.token = strtok(NULL, "\t ,(");
    }
  }
  
  /*
   * an exit state of INSTR_STATE indicates no syntax error in the input micro instructions
   */
  if (state != MicroInstParser::INSTR_STATE) {
    return FALSE;
  }
  
  int start_index =0;
  if (parseStruct.ret_string[0] == ',')
    start_index = 1;
  strcpy(cmd_str, &parseStruct.ret_string[start_index]); //get rid of the first comma if it exists
  
  ProcessCatagory(catagory);
  return TRUE;
}


//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
void MicroInstParser::
ProcessCatagory(int &catagory)
{
  boolean other = (((Instr() & ~type1_instructions_mask) != 0) || (Instr4() != 0)) ? TRUE : FALSE;
  if (catagory != EVi_NOP) {
    /* This is possible if one of micro-instruction has parameter of EVi_CPM_RPT_INT. */
    /* Findout whether Instr() contains RPT, RPTP. */
    if ((type1_instructions[type1_key_parsed-(int)EVi_FIRST_TYPE1_INSTR].inst_type & EVi_MicroTypeMask) == EVi_RptInst) {
      if (value <= 65535)
	catagory |= (other) ? EVi_RPT_WITH_OTHER : EVi_RPT_ONLY;
      else
	catagory |= (other) ? EVi_VRPT_WITH_OTHER : EVi_VRPT_ONLY;
    }	
    else {
      catagory = EVi_OTHER;
    }
  }
  else if ((other) || (Instr() != 0)) {
    catagory = EVi_OTHER;
  }
  else {
    catagory = EVi_NOP;
  }
  Catagory = catagory;
}





//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ParseString(const char *cmd_str)
{
  boolean         remove_inst = FALSE;
  InstrType	instr_type;
  char		*token = NULL;
  char    	*cmd_string = new char[strlen(cmd_str) + 1];
  (void)strcpy(cmd_string, cmd_str);
  
  int catagory=0;
  int label_cnt=0;
  EVi_RefTable *ref_tbl=NULL;
  int inst_value = -1;
  
  /*
   * process the first token, this should be an instruction,
   * all spaces is equivalent to no-op.
   */
  if ((token = strtok(cmd_string, "\t ,(")) == NULL) {
    delete[] cmd_string;
    return TRUE;
  }
  
  boolean paren_found = FALSE;
  while (token != NULL) {
    switch (state) {
    case MicroInstParser::INSTR_STATE:
      if (!ParseInstr(token, cmd_str, inst_value, instr_type)) {
	delete[] cmd_string;
	return FALSE;
      }
      break;
    case MicroInstParser::COND_STATE:
      if (!ParseCond(token)) {
	delete[] cmd_string;
	return FALSE;
      }
      break;
    case MicroInstParser::ARM_STATE:
      if (!ParseArmType(token)) {
	delete[] cmd_string;
	return FALSE;
      }
      break;
    case MicroInstParser::SPMATCH_STATE:
      if (!ParseSPMatchType(token)) {
	delete[] cmd_string;
	return FALSE;
      }
      break;
    case MicroInstParser::FLAG_SET_STATE:
      if (!ParseFlag(token, MicroInstParser::FLAG_SET_STATE)) {
	delete[] cmd_string;
	return FALSE;
      }
      break;
    case MicroInstParser::FLAG_RESET_STATE:
      if (!ParseFlag(token, MicroInstParser::FLAG_RESET_STATE)) {
	delete[] cmd_string;
	return FALSE;
      }
      break;
      
      

    case MicroInstParser::PARAM_STATE:
      {
	if (!ParseParam(token, label_cnt, ref_tbl, catagory, instr_type)) {
	  delete[] cmd_string;
	  FreeRefTable( ref_tbl, label_cnt );
	  return FALSE;
	}
      }
      
      break;
      
    default:
      /*
       * ilegal state
       */
      delete[] cmd_string;
      return FALSE;
    }
    
    if ((state == MicroInstParser::FLAG_SET_STATE) ||
	(state == MicroInstParser::FLAG_RESET_STATE) ||
	((state == MicroInstParser::PARAM_STATE) && ((param_type == EVi_NON_NUMERIC_LABEL)))) {
      /*
       * if the instruction is FLAG look for comma only as the separator, hence an 
       * example token will look like "F1 ON";
       * in case of a label, an example will look like "START_FUNC +3"
       */
      token = strtok(NULL, ",");
    } else  {
      /*
       * otherwise, use both spaces and comma as separator 
       */
      token = strtok(NULL, "\t ,(");
    }
  }
  
  /*
   * an exit state of INSTR_STATE indicates no syntax error in the input micro instructions
   */
  if (state != MicroInstParser::INSTR_STATE) {
    delete[] cmd_string;
    return FALSE;
  }
  
  delete[] cmd_string;
  ProcessCatagory(catagory);
 return TRUE;
}



//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
void ToUpper(char *str)
{
	if (str == NULL)
		return;

	for (int i=0; str[i] != '\0'; i++) {
		str[i] = toupper(str[i]);
	}
}




//-------------------------------------------------------------------------------------------------------
// this function verifies and parses a type1, type2 or a type4 instruction
// returns TRUE if successful, FALSE otherwise.
//-------------------------------------------------------------------------------------------------------

boolean MicroInstParser::
ParseInstr(char *cmd, 
	   const char *cmd_string, 
	   int & inst_value, 
	   InstrType &instr_type)
{
  int	key;
  char	buf[INST_BUF_SIZE];
  (void)strcpy(buf, cmd);
  ToUpper(cmd);
  inst_value = -1;
  
  /* 
   * retrieve the key, if key value falls between EVi_FIRST_TYPE1_INSTR and EVi_LAST_TYPE1_INSTR, indicates 
   * a valid type1 instruction
   */
  if ((key = code_table->GetWordKey(cmd)) == INT_MIN)
    return FALSE;
  
  if ((key >= (int)EVi_FIRST_TYPE1_INSTR) && (key < (int)EVi_LAST_TYPE1_INSTR)) {
    if ((type1_instr_parsed) && (type2_instructions != NULL))	/* type2 will be NULL in DPM */
      return FALSE;
    instr_type = EVi_TYPE1;
    inst_value = GetInstValue(instr_type, key);
    if (!ProcessType1Instr(buf, cmd_string, key))
      return FALSE;
    // set flag and include param_type for LCn instruction check
    type1_instr_parsed = 1 + param_type;
    type1_key_parsed = key;
  } else if ((key >= (int)EVi_FIRST_TYPE2_INSTR) && (key < (int)EVi_LAST_TYPE2_INSTR)) {
    instr_type = EVi_TYPE2;
    inst_value = GetInstValue(instr_type, key);
    if (!ProcessType2Instr(buf, cmd_string, key))
      return FALSE;
  }  else if ((key >= (int)EVi_FIRST_TYPE4_INSTR) && (key < (int)EVi_LAST_TYPE4_INSTR)) {
    instr_type = EVi_TYPE4;
    inst_value = GetInstValue(instr_type, key);
    if (!ProcessType4Instr(key))
      return FALSE;
    type4_instr_parsed = 1;
    type4_key_parsed = key;
  } else {
    return FALSE;
  }
  // check for combined LCx and DCx instructions by using the bitmask for the
  // type2 instructions and the next parameter type stored in type1_instr_parsed
  if (type1_instr_parsed && (instr & type2_instructions_mask)) {
    if ((type1_instr_parsed - 1) == EVi_LC_COUNT)
      return FALSE;
  }
  
  return TRUE;
}
	

//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ProcessType1Instr(const char *cmd, const char *cmd_string, int key)
{
  /*
   * set up the instruction bit pattern
   */
    instr |= type1_instructions[key-(int)EVi_FIRST_TYPE1_INSTR].bits;
  
  /*
   * transition to the next state
   */
  boolean paren_found = FALSE;
  switch (type1_instructions[key-(int)EVi_FIRST_TYPE1_INSTR].param_type) {
  case EVi_CONDITION:
    state = MicroInstParser::COND_STATE;
    break;
  case EVi_ARM_VALUE:
    state = MicroInstParser::ARM_STATE;
    break;
  case EVi_SPMATCH_TYPE:
    state = MicroInstParser::SPMATCH_STATE;
    break;
  default:
    if ((param_type = type1_instructions[key-(int)EVi_FIRST_TYPE1_INSTR].param_type) == EVi_NO_PARAM)
      /*
       * if the micro instruction takes no parameter, go directly back to INSTR_STATE
       */
      state = MicroInstParser::INSTR_STATE;
    else 
      state = MicroInstParser::PARAM_STATE;
    break;
  }
  
  return TRUE;
}



//-------------------------------------------------------------------------------------------------------
// this function verifies and parses a type2 instruction
//
// returns TRUE if successful, FALSE otherwise.
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ProcessType2Instr(const char *cmd, const char *cmd_string, int key)
{
  if (type2_instructions == NULL)
    return FALSE;

  instr |= type2_instructions[key-(int)EVi_FIRST_TYPE2_INSTR].bits;

  /*
   * transition to the next state
   */
  boolean paren_found = FALSE;
  switch (type2_instructions[key-(int)EVi_FIRST_TYPE2_INSTR].param_type) {
  case EVi_CONDITION:
    state = MicroInstParser::COND_STATE;
    break;
  case EVi_ARM_VALUE:
    state = MicroInstParser::ARM_STATE;
    break;
  case EVi_SPMATCH_TYPE:
    state = MicroInstParser::SPMATCH_STATE;
    break;
  case EVi_SET_FLAG:
    if (!ParseOptionalParens(cmd, cmd_string, paren_found)) /* parenthesis not required if only one */
      return FALSE;
    state = MicroInstParser::FLAG_SET_STATE;
    break;
  case EVi_RESET_FLAG:
    if (!ParseOptionalParens(cmd, cmd_string, paren_found)) /* parenthesis not required if only one */
      return FALSE;
    state = MicroInstParser::FLAG_RESET_STATE;
    break;
  default:
    if ((param_type = type2_instructions[key-(int)EVi_FIRST_TYPE2_INSTR].param_type) == EVi_NO_PARAM)
      /*
       * if the micro instruction takes no parameter, go directly back to INSTR_STATE
       */
      state = MicroInstParser::INSTR_STATE;
    else 
      state = MicroInstParser::PARAM_STATE;
    break;
  }
  
  return TRUE;
}



//-------------------------------------------------------------------------------------------------------
// this function verifies and parses a type4 instruction
// returns TRUE if successful, FALSE otherwise.
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ProcessType4Instr(int key)
{
  if (type4_instructions == NULL)
    return FALSE;
  
  /*
   * set up the instruction bit pattern
   */
  instr4 |= type4_instructions[key-(int)EVi_FIRST_TYPE4_INSTR].bits;
  
  /*
   * perform state transition
   */
  if ((param_type = type4_instructions[key-(int)EVi_FIRST_TYPE4_INSTR].param_type) == EVi_NO_PARAM)
    state = MicroInstParser::INSTR_STATE;
  else 
    state = MicroInstParser::PARAM_STATE;
  
  return TRUE;
}


//-------------------------------------------------------------------------------------------------------
// this function verifies and parses a conditional parameter
// returns TRUE if successful, FALSE otherwise.
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ParseCond(char *cmd)
{
  if (conditions == NULL)
    return FALSE;
  
  int	key;
  char	buf[EVi_INSTR_LEN+3];
  
  ToUpper(cmd);
  
  /*
   * prepend a prefix to dis-ambigious conditional parameters, flags, and/or modes with the same names
   */
  strcpy(buf, EVi_COND_PREFIX);
  strcat(buf, cmd);
  
  /* 
   * retrieve the key, if key value falls between EVi_FIRST_COND and EVi_LAST_COND, indicates 
   * a valid conditional parameter
   */
  if ((key = code_table->GetWordKey(buf)) == INT_MIN)
    return FALSE;
  
  if ((key < (int)EVi_FIRST_COND) || (key >= (int)EVi_LAST_COND))
    return FALSE;
  
  /*
   * conditional parameter bit pattern goes to value member variable
   */
  value |= conditions[key-(int)EVi_FIRST_COND].bits;
  
  /* 
   * perform state transition
   */
  state = MicroInstParser::INSTR_STATE;
  return TRUE;
}

//-------------------------------------------------------------------------------------------------------
// this function verifies and parses a arm type parameter
// returns TRUE if successful, FALSE otherwise.
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ParseArmType(char *cmd)
{
  if (arm_types == NULL)
    return FALSE;
  
  int	key;
  char	buf[EVi_INSTR_LEN+3];
  
  ToUpper(cmd);
  strcpy(buf, cmd);
  
  /* 
   * retrieve the key, if key value falls between EVi_FIRST_COND and EVi_LAST_COND, indicates 
   * a valid conditional parameter
   */
  if ((key = code_table->GetWordKey(buf)) == INT_MIN)
    return FALSE;
  
  if ((key < (int)EVi_FIRST_ARM_TYPE) || (key >= (int)EVi_LAST_ARM_TYPE))
    return FALSE;
  
  /*
   * conditional parameter bit pattern goes to value member variable
   */
  value |= arm_types[key-(int)EVi_FIRST_ARM_TYPE].bits;
  
  /* 
   * perform state transition
   */
  state = MicroInstParser::INSTR_STATE;
  return TRUE;
}

//-------------------------------------------------------------------------------------------------------
// this function verifies and parses a SPMatch type parameter
// returns TRUE if successful, FALSE otherwise.
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ParseSPMatchType(char *cmd)
{
  if (spmatch_types == NULL)
    return FALSE;
  
  int	key;
  char	buf[EVi_INSTR_LEN+3];
  
  ToUpper(cmd);
  strcpy(buf, cmd);
  
  /* 
   * retrieve the key, if key value falls between EVi_FIRST_COND and EVi_LAST_COND, indicates 
   * a valid conditional parameter
   */
  if ((key = code_table->GetWordKey(buf)) == INT_MIN)
    return FALSE;
  
  if ((key < (int)EVi_FIRST_SPMATCH_TYPE) || (key >= (int)EVi_LAST_SPMATCH_TYPE))
    return FALSE;
  
  /*
   * conditional parameter bit pattern goes to value member variable
   */
  value |= spmatch_types[key-(int)EVi_FIRST_SPMATCH_TYPE].bits;
  
  /* 
   * perform state transition
   */
  state = MicroInstParser::INSTR_STATE;
  return TRUE;
}


//-------------------------------------------------------------------------------------------------------
// this function extracts the flag name from the input string;
// for example with the input string "(F1, F2, F3)", it extracts F1, appends a prefix F_ in case of a
// flag parameter, and returns the string "F_F1".
//-------------------------------------------------------------------------------------------------------
const char *
ParseSetOrResetFlag(const char *cmd, const char *prefix, char *ret_string, boolean remove_inst)
{
	int             ii = 0, jj = 0;
	static char     buf[EVi_INSTR_LEN+3];

	for (ii = 0; cmd[ii] == ' ' || cmd[ii] == '\t' || cmd[ii] == '('; ii++)
		;
	
	for (jj = ii; cmd[jj] != ' ' && cmd[jj] != '\t' && cmd[jj] != '\0' && cmd[jj] != ',' && cmd[jj] != ')'; jj++)
		;

	strcpy(buf, prefix);
	if (ret_string != NULL && remove_inst == FALSE) {
		strncat(ret_string, &cmd[ii], jj-ii);
        }
	strncat(buf, &cmd[ii], jj-ii);

	return buf;
}



 
//-------------------------------------------------------------------------------------------------------
// this function verifies and parses a flag parameter
// returns TRUE if successful, FALSE otherwise.
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ParseFlag(char *cmd, int flag_type, char *ret_string, boolean remove_inst)
{
  if (flags == NULL)
    return FALSE;

  int key = -1;
  const char* token = NULL;
  ToUpper(cmd);
  
  /*
   * extract the flag from the input string which typically looks like "F1 ON"
   */
  if ((token = ParseSetOrResetFlag(cmd, EVi_FLAG_PREFIX, ret_string, remove_inst)) == NULL)
      return FALSE;
  
  /* 
   * retrieve the key, if key value falls between EVi_FIRST_FLAG and EVi_LAST_FLAG, indicates 
   * a valid flag parameter
   */
  if ((key = code_table->GetWordKey(token)) == INT_MIN)
    return FALSE;
  
  if ((key < (int)EVi_FIRST_FLAG) || (key >= (int)EVi_LAST_FLAG))
    return FALSE;

  /*
   * set the flag bit pattern into the 'value' member variable, state transition is only performed
   * on entering an closing parathesis
   */
  if ((flag_type == FLAG_SET_STATE) || 
      (flag_type == FLAG_RESET_STATE)) {
      // setting of global flag is not supported
      if ((flag_type == FLAG_SET_STATE) && (flags[key-(int)EVi_FIRST_FLAG].bits == UTL_GENERIC_FLAG_GF))
	  return FALSE;

    return SetOrResetFlagValue(cmd, 
			       flags[key-(int)EVi_FIRST_FLAG].bits, 
			       flags[key-(int)EVi_FIRST_FLAG].write_protect,
			       ret_string, flag_type);
  }
   return FALSE;
}



//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
boolean ParseLabel(const char *param, 
		   int &label_cnt, 
		   EVi_RefTable *&ref_tbl, 
		   InstrType &instr_type, 
		   char *ret_string,
		   boolean remove_inst) 
{
  const char            *idx = NULL;
  char             tmp[INST_BUF_SIZE];
  
  if (ref_tbl == NULL) {
    curr_len = REF_TBL_INCR;
    ref_tbl = (EVi_RefTable *)malloc(curr_len * sizeof(EVi_RefTable));
    for( int ii = 0; ii < curr_len; ii++ ) ref_tbl[ii] = EVi_RefTable();
  } else if (curr_len <= label_cnt) {
    int old_len = curr_len;
    curr_len += REF_TBL_INCR;
    ref_tbl = (EVi_RefTable *)realloc((char*)ref_tbl, curr_len * sizeof(EVi_RefTable));
    for( int ii = old_len; ii < curr_len; ii++ )
      ref_tbl[ii] = EVi_RefTable();
  }
  
  
    /*
     * a space or a tab indicate missing +/- sign but an offset is specified
     */
    if ((idx != NULL) || (strchr(param, ' ') != NULL) || (strchr(param, '\t') != NULL))
      return FALSE;
    
    if (strcmp(param, ".") == 0)
      ref_tbl[label_cnt].label = NULL;
    else
      {
	// check for invalid label name
	if (!isalpha(param[0]) && param[0] != '_')
	  // label name must start with alpha or _
	  return FALSE;
	
	
	if( ref_tbl[label_cnt].label )
	  {
	    free( ref_tbl[label_cnt].label );
	    ref_tbl[label_cnt].label = NULL;
	  }
	ref_tbl[label_cnt].label = strdup(param);
      }
    
    if (ret_string != NULL && remove_inst == FALSE) {
      (void)strcat(ret_string, " ");
      (void)strcat(ret_string, param);
    }
  
  ref_tbl[label_cnt].instr_type = instr_type;
  label_cnt++;
  
  return TRUE;
}




//-------------------------------------------------------------------------------------------------------
// this function verifies and parses a value parameter from an instruction
// returns TRUE if successful, FALSE otherwise.
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
ParseParam(const char *param, 
	   int &label_cnt, 
	   EVi_RefTable *&ref_tbl, 
	   int &catagory, 
	   InstrType &instr_type, 
	   boolean return_label, 
	   char *ret_string,
	   boolean remove_inst)
{
  boolean numeric=TRUE;
  int temp_value = 0;
  char *token;
  int num_digits = 0;
  
  int NumChar = strlen(param);
  char *param_str = (char *) alloca ((NumChar + 1) * sizeof(char));
  memset(param_str, char (0), (NumChar + 1) * sizeof(char));
  
  int ii = 0; 
  for ( ii = 0; (ii < strlen(param)) && ((param[ii] == ' ') || (param[ii] == '\t')); ii++)
    ;
  (void)strcpy(param_str, &param[ii]);
  for (ii = strlen(param_str) - 1; (ii >= 0) && ((param_str[ii] == ' ') || (param_str[ii] == '\t')); ii--)
    ;
  param_str[ii+1] = '\0';
  
  /*
   * parse the value parameter and check for expecting ranges
   */
  switch (param_type) {
  case EVi_NON_NUMERIC_LABEL:
    /*
     * check for label strings only 
     */
    for (ii=0; param_str[ii] != '\0'; ii++) {
      if (!isdigit(param_str[ii])) {
	numeric=FALSE;
	break;
      }
    }
    if (numeric) 
      return FALSE;
    
    if ((return_label) && (!ParseLabel(param_str, label_cnt, ref_tbl, instr_type, ret_string, remove_inst)))
      return FALSE;
    break;
    
  case EVi_TRIGGER_REF_NAME:
    /*
     * check for valid trigger ref name
     */
    {
      for (ii=0; param_str[ii] != '\0'; ii++) {
	if (!isdigit(param_str[ii])) {
	  numeric=FALSE;
	  break;
	}
      }
      if (numeric) 
	return FALSE;
      TriggerRefId trigrefid(param_str);
      if (trigrefid.Valid() == FALSE)
	return FALSE;
      
      
      // ADD CODE HERE ====== add code for generic pattern triggers here 
      
      
      int trigrefid_value = (int)trigrefid;
      CheckAndSetTrigger(type4_key_parsed, trigrefid_value);
      
      if (ret_string != NULL && remove_inst == FALSE) {
	(void)strcat(ret_string, " ");
	(void)strcat(ret_string, param_str);
      }
      
      // this makes it possible to have a micro-instruction with EVTRIG and EVINIT
      // on the same instruction, With out this the instruction "EVTRIG trig1, EVINIT trig2"
      // will be an error
      type4_instr_parsed = 0;
    }
    break;
    
    
  case EVi_DSP_CONTROL_REF_NAME:
    /*
     * check for valid PinReference name
     */
    {
      for (ii=0; param_str[ii] != '\0'; ii++) {
	if (!isdigit(param_str[ii])) {
	  numeric=FALSE;
	  break;
	}
      }
      if (numeric) 
	return FALSE;
      
      int pinrefidv = PinReferenceId::GetId(param_str);
      PinReferenceId pinrefid (pinrefidv);
      if (pinrefid.Valid() == FALSE)
	return FALSE;
      
      int pinrefid_value = (int)pinrefid;
      CheckAndSetPinReference(type4_key_parsed, pinrefid_value);
      
      if (ret_string != NULL && remove_inst == FALSE) {
	(void)strcat(ret_string, " ");
	(void)strcat(ret_string, param_str);
      }
      
      // this makes it possible to have a micro-instruction with EVTRIG, EVINIT, START, NEXT, HOLD, or ALIGN
      // on the same instruction, With out this the instruction "EVTRIG trig1, EVINIT trig2, START send1,
      // NEXT send2"	// will be an error
      type4_instr_parsed = 0;
    }
    break;
    
  case EVi_INIT_INT:	// for DSP Send 3GL+ : 2047 should be enough
    value = (int)atoi(param_str);
    if ((value < 0) || (value > 2047)) {
      value = 0;
      return FALSE;
    }
    select_loc = value;
    break;
    
  case EVi_GEN_RPT_VALUE:
  case EVi_GEN_CLOOP_COUNT_VALUE:
    /*
     * New code to accept symbolic argument for RPT instruction
     */
    for (ii=0; param_str[ii] != '\0'; ii++) {
      if (!isdigit(param_str[ii])) {
	numeric=FALSE;
	break;
      }
    }
    if (numeric) {
      int min_value = 1;
      if (param_type == EVi_GEN_CLOOP_COUNT_VALUE) 
	  min_value = 0;
      value = (unsigned int) strtoul(param_str, NULL, 0);
      if ((value < min_value) || (value > GetMaxRepeat()) || (value == ULONG_MAX)) {
	value = 0;
	return FALSE;
      }

      if (param_type == EVi_GEN_RPT_VALUE)
	catagory  = 1; // not nop makes ProcessCatagory look for rpt
    }
    else {

      int key;
      if ((key = code_table->GetWordKey(param_str)) == INT_MIN)
	{
	  // Need to return FALSE (for invalid RPT count, e.g., -ve value)
	  value = 0;
	  return FALSE;
	  // Note: At present we are not supporting subroutines with parameters.
	  // the count being passed in via a subr parameter. Add the parameter
	  // to the list of parsed parameters.
	  // count_param.strcpy(param_str, BASE_SHARED_SHMINFO);
	}
      else {
	// the repeat value is a symbolic constant.
	switch (key) {
	case EVi_FIRST_RPT_SYMB :
	  value = SendPipeline;
	  catagory  = EVi_DPMPIPELINE;
	  break;
	case EVi_FIRST_RPT_SYMB + 1 :
	  value = MatchPipeline;
	  catagory = EVi_MATCHPIPELINE;
	  break;
	default : return FALSE;
	}
      }


      
      if (ret_string != NULL && remove_inst == FALSE) {
	(void)strcat(ret_string, " ");
	(void)strcat(ret_string, param_str);
      }
      
    }
    break;
    
  case EVi_LC_COUNT:
    value = (int)atoi(param);	
    if ((value < 0) || (value > 65535)) {
      value = 0;
      return FALSE;
    }
    break;
    
  case EVi_NO_PARAM:
    break;
  default:
    return FALSE;
  }
  
  if (numeric) {
    if (ret_string != NULL && remove_inst == FALSE) {
      (void)strcat(ret_string, " ");
      (void)strcat(ret_string, param_str);
    }
  }
  
  /*
   * perform state transition
   */
  state = MicroInstParser::INSTR_STATE;
  return TRUE;
}



//-------------------------------------------------------------------------------------------------------
// this function sets the 'value' member variable with the bit pattern representing the flag
// that was parsed.
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
SetOrResetFlagValue(char *cmd, unsigned32 value_bits, boolean writ_prot, char *ret_string, int flag_type)
{
  unsigned32	 write_protect = 0;
  
  char 		*flag_name = NULL;
  static int flag_cnt = 0;
  
  /*
   * if there is a closing parathesis, indicating no more flags are expected,
   * perform state transition to INSTR_STATE; otherwise stay in the current state.
   */
  if ((flag_name = strchr(cmd, ')')) != NULL) {  // we built it with parens in the previous parse
      int parathese_cnt = 0;
      state = MicroInstParser::INSTR_STATE; 
      for (int ii=strlen(cmd)-1; cmd[ii] == ' ' || cmd[ii] == '\t' || cmd[ii] == ')'; ii--)
	  if (cmd[ii] == ')')
	      parathese_cnt++;

      if (parathese_cnt != 1)
	  return FALSE;

      if (ret_string != NULL)
	  (void)strcat(ret_string, ")");
  }
  else {
      if (ret_string != NULL)
	  (void)strcat(ret_string, " ,");
  }
  
  if (!validate_only) {
    if (flag_type == MicroInstParser::FLAG_SET_STATE)
      value |= value_bits;
    
    /*
     * in case of a flag is either SET or RESET, its immediate upper bit is set to 1 to indicate
     * the flag setting by the user.
     */
    if (writ_prot) {
      write_protect = value_bits << 1;
      write_protect &= EVi_VALUE_BIT_MASK;
      value |= write_protect;
    }
  }
  
  return TRUE;
}




// -----------------------------------------------------------------------------
// Returns a comma seperated list of EVTRIG and EVINIT instructions used in
// the vector. For example, "EVTRIG trigref1, EVTRIG trigref2, EVINIT trigref3". If
// no EVTRIG or EVINIT are used NULL will be returned. Note: this is a internal
// method used by PatternLV when compiling micro-instructions.
// -----------------------------------------------------------------------------
const char* MicroInstParser:: 
GetTriggerSyncInstrs() const
{

  
  char* trig_sync_instrs = NULL;
  
  boolean trig_used = (trigused.LargestDefined() >= 0);
  boolean init_used = (initused.LargestDefined() >= 0);
  if (trig_used == FALSE && init_used == FALSE) return NULL;
  
  int string_size = 0;
  // first two passes get the size of the EVTRIG and EVINIT
  // strings, next two passes creates the trig_sync_instrs.
  for (int pass = 0; pass < 4; pass++)
    {
      if (pass == 2)
	{
	  trig_sync_instrs = new char[string_size+4];
	  trig_sync_instrs[0] = '\0';
	}
      
      
      if ((pass == 0 || pass == 2) && trig_used == FALSE) continue;
      if ((pass == 1 || pass == 3) && init_used == FALSE) continue;
      
      int largestid = -1;
      largestid = trigused.LargestDefined();
      int largest_initid = initused.LargestDefined();
      if (largest_initid > largestid)
	largestid = largest_initid;
      for (int trigid  = 0; trigid < largestid+1; trigid++)
	{
	  int used = FALSE;
	  if (pass == 0 || pass == 2)
	    used = (trigused.GetBit(trigid) != 0);
	  else
	    used = (initused.GetBit(trigid) != 0);
	  if (used)
	    {
	      // STAND_ALONE sets the bits based on the TriggerRefId
	      const char* trigrefname = TriggerRefId(trigid).GetName();
	      if (trigrefname != NULL)
		{
		  if (pass == 0 || pass == 1)
		    string_size += 14 + strlen(trigrefname);
		  else { 
		      strcat(trig_sync_instrs, (pass==2) ? "EVTRIG" : "EVINIT");
		      strcat(trig_sync_instrs, " ");
		      strcat(trig_sync_instrs, trigrefname);
		      strcat(trig_sync_instrs, ",");
		  }
		}
	    }
	}
    }
  
  if (trig_sync_instrs)
    {
      int len = strlen(trig_sync_instrs);
      if (trig_sync_instrs[len-1] == ',')
	trig_sync_instrs[len-1] = '\0';
    }
  
  return trig_sync_instrs;
}


// -----------------------------------------------------------------------------
// Returns the Trigger string for the specified trigrefid. (ie., TRIG, INIT or NULL )
// -----------------------------------------------------------------------------
const char* MicroInstParser::
GetTriggerInst(int trigrefid) const
{


  const char* triginst = NULL;
  boolean trig_used = (trigused.LargestDefined() >= 0);
  boolean init_used = (initused.LargestDefined() >= 0);

  if (trig_used == FALSE && init_used == FALSE) return NULL;
  
  if (trig_used)
    {
      if (trigused.GetBit(trigrefid) != 0)
	  triginst = EVi_TRIG_UI_NAME;
    }
  if (triginst == NULL)
    {
      if (initused.GetBit(trigrefid) != 0)
	  triginst = EVi_RESYNC_UI_NAME;
    }
  return triginst;
}

// -----------------------------------------------------------------------------
// Returns the Trigger string for all trigger refs. This is the string that
// will be written to the evo file for the trigger micro instructions. If no
// triggers are used NULL will be returned.
// -----------------------------------------------------------------------------
const char* MicroInstParser::
GetAllTriggerInsts(const PatternLV* patlv) const
{

  char* trig_inst = NULL;
  boolean trig_used = (trigused.LargestDefined() >= 0);
  boolean init_used = (initused.LargestDefined() >= 0);
  if (trig_used == FALSE && init_used == FALSE) return NULL;

  int string_len = 0;
  if (patlv != NULL)
    {
      int num_trigger_refs = patlv->GetNumTriggerRefs();

      // first pass get the string size, second pass create the string;
      for (int pass = 0; pass < 2; pass++)
	{
	  if (pass == 1)
	    {
	      trig_inst = new char[string_len];
	      trig_inst[0] = '\0';
	    }
	  for (int trigref_index = 0; trigref_index < num_trigger_refs; trigref_index++)
	    {
	      TriggerRefId trigrefid = patlv->GetTriggerRefId (trigref_index);
	      int trigref_value = (int)trigrefid;
	      if (trigused.GetBit(trigref_value) != 0)
		{
		  if (pass == 0)
		    string_len += 6;
		  else
		    {
		      strcat (trig_inst, EVi_TRIG_UI_NAME);
		      if (trigref_index < num_trigger_refs-1)
			strcat(trig_inst, ",");
		    }
		}
	      else if (initused.GetBit(trigref_value) != 0)
		{
		  if (pass == 0)
		    string_len += 6;
		  else
		    {
		      strcat (trig_inst, EVi_RESYNC_UI_NAME);
		      if (trigref_index < num_trigger_refs-1)
			strcat(trig_inst, ",");
		    }
		}
	      else
		{
		  if (pass == 0)
		    string_len += 2;
		  else if (trigref_index < num_trigger_refs-1)
		    strcat(trig_inst, ",");
		}
	    }
	}
    }

  return trig_inst;
}




//===============================================================================================
// The following methods are for PinReference parsing
//===============================================================================================


// -----------------------------------------------------------------------------
// Returns a comma seperated list of START, NEXT, HOLD, INIT, and ALIGN instructions used in
// the vector. For example, "START dspwave1, START dspwave2, NEXT regsend1". If
// no PinReference instruction are used NULL will be returned. Note: this is a internal
// method used by PatternLV when compiling micro-instructions.
// -----------------------------------------------------------------------------
const char* MicroInstParser::
GetPinReferenceInstrs() const
{
  char* pinref_instrs = NULL;

  int segment = 0;
  boolean start_used = (startused.LargestDefined() >= 0);
  boolean next_used = (nextused.LargestDefined() >= 0);
  boolean hold_used = (holdused.LargestDefined() >= 0);
  boolean align_used = (alignused.LargestDefined() >= 0);

  if (start_used == FALSE && next_used == FALSE && hold_used == FALSE && align_used == FALSE) 
    return NULL;
  
  int string_size = 0;
  // first 6 passes get the size of the START, NEXT, HOLD, ALIGN
  // strings, next two passes creates the pinref_instrs.
  for (int pass = 0; pass < 8; pass++)
    {
      if (pass == 4)
	{
	  pinref_instrs = new char[string_size+4];
	  pinref_instrs[0] = '\0';
	}
      

      if ((pass == 0 || pass == 4) && start_used == FALSE) continue;
      if ((pass == 1 || pass == 5) && next_used == FALSE) continue;
      if ((pass == 2 || pass == 6) && hold_used == FALSE) continue;
      if ((pass == 3 || pass == 7) && align_used == FALSE) continue;
      
      int maxpinid = -1;
      maxpinid = nextused.LargestDefined();
      int max_holdid = holdused.LargestDefined();
      int max_startid = startused.LargestDefined();
      int max_alignid = alignused.LargestDefined();

      if (max_holdid > maxpinid)
	maxpinid = max_holdid;
      if (max_startid > maxpinid)
	maxpinid = max_startid;
      if (max_alignid > maxpinid)
	maxpinid = max_alignid;

      for (int pinrefid  = 0; pinrefid < maxpinid +1; pinrefid++)
	{
	  int used = FALSE;
	  if (pass == 0 || pass == 4)
	    used = (startused.GetBit(pinrefid) != 0);
	  else if (pass == 1 || pass == 5)
	    used = (nextused.GetBit(pinrefid) != 0);
	  else if (pass == 2 || pass == 6)
	    used = (holdused.GetBit(pinrefid) != 0);
	  else
	    used = (alignused.GetBit(pinrefid) != 0);

	  if (used)
	    {
	      const char* pinrefname = PinReferenceId(pinrefid).GetName();
	      if (pinrefname != NULL)
		{
		  if (pass < 4)
		    string_size += 14 + strlen(pinrefname);
		  else
		    {
		      switch (pass) {
		      case 4: strcat (pinref_instrs, "START "); break;
		      case 5: strcat (pinref_instrs, "NEXT "); break;
		      case 6: strcat (pinref_instrs, "HOLD "); break;
		      case 7: strcat (pinref_instrs, "ALIGN "); break;
		      }
		      strcat (pinref_instrs, pinrefname);
		      strcat (pinref_instrs, ",");
		    }
		}
	    }
	}
    }

  if (pinref_instrs)
    {
       int len = strlen(pinref_instrs);
      if (pinref_instrs[len-1] == ',')
	  pinref_instrs[len-1] = '\0';
    }

  return pinref_instrs;
}





// -----------------------------------------------------------------------------
// Returns the Trigger string for the specified trigrefid. (ie., TRIG, INIT or NULL )
// -----------------------------------------------------------------------------
const char* MicroInstParser::
GetPinReferenceInst(int refid) const
{
  const char* pinfref_inst = NULL;

  boolean start_used = (startused.LargestDefined() >= 0);
  boolean next_used = (nextused.LargestDefined() >= 0);
  boolean hold_used = (holdused.LargestDefined() >= 0);
  boolean align_used = (alignused.LargestDefined() >= 0);
  if (start_used == FALSE && next_used == FALSE && hold_used == FALSE && align_used == FALSE) 
      return NULL;

  
  if (start_used != FALSE)
    {
      if (startused.GetBit(refid) != 0)
	  pinfref_inst = EVi_START_UI_NAME;
    }

  if (pinfref_inst == NULL && next_used != FALSE)
    {
      if (nextused.GetBit(refid) != 0)
	  pinfref_inst = EVi_NEXT_UI_NAME;
    }

  if (pinfref_inst == NULL && hold_used != FALSE)
    {
      if (holdused.GetBit(refid) != 0)
	  pinfref_inst = EVi_HOLD_UI_NAME;
    }

  if (pinfref_inst == NULL && align_used != FALSE)
    {
      if (alignused.GetBit(refid) != 0)
	  pinfref_inst = EVi_ALIGN_UI_NAME;
    }

  return pinfref_inst;
}


// -----------------------------------------------------------------------------
// Returns a string with all of the "Extra" micro-instructions that were parsed.
// The "Extra" instructions are micro-instructions which are not displayed to the
// user as a micro-instrucitons. These instructions currently include the
// Trigger and PinReference instructions (EVTRIG/EVINIT/START/NEXT/HOLD/ALIGN).
// -----------------------------------------------------------------------------
const char* MicroInstParser::
GetExtraInstructions()
{
  const char* extra_insts = NULL;

#if !defined(STAND_ALONE)  

  const char* trigger_insts = GetTriggerSyncInstrs();
  const char* pinfref_insts = GetPinReferenceInstrs();
  int trigger_inst_len = (trigger_insts != NULL) ? strlen(trigger_insts) : 0;
  int pinfref_inst_len = (pinfref_insts != NULL) ? strlen(pinfref_insts) : 0;

  char* textra_insts = (char*)alloca(trigger_inst_len+pinfref_inst_len+5);
  textra_insts[0] ='\0';
  if (trigger_inst_len > 0)
    strcat(textra_insts, trigger_insts);

  if (trigger_inst_len > 0 && pinfref_inst_len > 0)
    strcat(textra_insts, ",");

  if (pinfref_inst_len > 0)
    strcat(textra_insts, pinfref_insts);

    extra_insts = EV_Buffer::Submit(textra_insts);

  delete [] pinfref_insts;
  delete [] trigger_insts;

#endif // !defined(STAND_ALONE)  

  return extra_insts;
  
}



// -----------------------------------------------------------------------------
// This method check to make sure that each of the start micro instrucitons that
// are used on this vector are a valid PinReferenceType (start micro-instructions
// cannot be used with SendRefs, they are only valid for RegSendRef, or CaptureRefs.
// If there are no errors the status will be 0, if there are errors a non zero
// value will be returned and the errstring will return the names of the offending
// PinReferences.
// -----------------------------------------------------------------------------
int MicroInstParser::
ValidStartPinRefType(const PatternLV* parentlv, EV_String& errstring) 
{
  int status = 0;
  VBitIterator bit_iterator(startused);
  int error_occurance = 0;
  while (bit_iterator.Next()) {
    int pinrefidv = bit_iterator.GetBitNumber();
    PinReferenceId pinrefid(pinrefidv);
    UTL_ReferenceType pinreftype = parentlv->GetPinReferenceType(pinrefid);
    if (pinreftype == UTL_PAT_REF_DSPSend)
      {
	if (error_occurance > 0)
	  errstring.concatSprintf(", ");
	
	const char* sendrefname = pinrefid.GetName();
	errstring.concatSprintf("%s", EV_NS(sendrefname));
	
	error_occurance++;
	// the start micro-instruction cannot be used with SendRef.
	// display the error message
	status = -1;
      }
  }

  return status;
}


void MicroInstParser::
CheckAndSetTrigger(int key, int triggerid)
{
  if ((type4_instructions[key - EVi_FIRST_TYPE4_INSTR].inst_type & EVi_MicroTypeMask)  ==  EVi_TrigInst)
    trigused.SetBit(triggerid, TRUE);
  if ((type4_instructions[key - EVi_FIRST_TYPE4_INSTR].inst_type & EVi_MicroTypeMask)  ==  EVi_InitInst)
    initused.SetBit(triggerid, TRUE);
}


//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
void MicroInstParser::
CheckAndSetPinReference(int key, int pinrefid_value)
{
  switch ((type4_instructions[key - EVi_FIRST_TYPE4_INSTR].inst_type & EVi_MicroTypeMask)) {
    
  case EVi_StartInst :
      startused.SetBit(pinrefid_value, TRUE);
    break;
  case EVi_NextInst:
      nextused.SetBit(pinrefid_value, TRUE);
    break;
  case EVi_HoldInst:
      holdused.SetBit(pinrefid_value, TRUE);
    break;
  case EVi_AlignInst:
      alignused.SetBit(pinrefid_value, TRUE);
    break;
  }
}




// -----------------------------------------------------------------------------
// Parses the specified microinsts string and removes Trigger instructions from
// the string (EVTRIG or EVINIT). The return string is the string without the
// Trigger/Sync instructions.
// -----------------------------------------------------------------------------
const char* MicroInstParser::
#if !defined (STAND_ALONE)
RemoveTriggerInsts(const char* microinsts)
#else
RemoveTriggerInsts(const char*)
#endif // !defined (STAND_ALONE)
{
  char* ret = NULL;
#if !defined (STAND_ALONE)
  
  if (microinsts == NULL) return NULL;

  int parsed_micro_len = strlen(microinsts);
  char* parsed_micro = (char *)alloca(parsed_micro_len+1);
  int label_cnt = 0;
  EVi_RefTable* ref_tbl = NULL;
  int catagory = -1;
  strcpy(parsed_micro, microinsts);
  
  ClearState(TRUE, FALSE);
  
  // remove the EVTRIG instructions
  ParseString(parsed_micro, label_cnt, ref_tbl, catagory, UTL_GENERIC_TRIG, EVi_TYPE4);
  FreeRefTable(ref_tbl, label_cnt);  
  
  if (ContainsTriggerInit())
    {
      
      ClearState(TRUE, FALSE);
      // remove the EVINIT instructions
      ParseString(parsed_micro, label_cnt, ref_tbl, catagory, UTL_GENERIC_RESYNC, EVi_TYPE4);
      FreeRefTable(ref_tbl, label_cnt);  
    }
  
  ret = (char*)EV_Buffer::Submit(parsed_micro);
#endif //!defined(STAND_ALONE)
  
  return ret;
}


// -----------------------------------------------------------------------------
// Parses the specified microinsts string and removes PinReference instructions from
// the string (START/NEXT/HOLD/ALIGN/SELECT). The SELECT instruction will only be removed
// if remove_select is TRUE. The return string is the string without the
// PinReference instructions.
// -----------------------------------------------------------------------------
const char* MicroInstParser::
#if !defined (STAND_ALONE)
RemovePinReferenceInsts(const char* microinsts, int remove_select)
#else
  RemovePinReferenceInsts(const char*, int)
#endif // !defined (STAND_ALONE)
{
  char* ret = NULL;
  
#if !defined (STAND_ALONE)
  
  int parsed_micro_len = strlen(microinsts);
  char* parsed_micro = (char *)alloca(parsed_micro_len+1);
  int label_cnt = 0;
  EVi_RefTable* ref_tbl = NULL;
  int catagory = -1;
  strcpy(parsed_micro, microinsts);
  ClearState(TRUE, FALSE);

  // remove the START instructions
  ParseString(parsed_micro, label_cnt, ref_tbl, catagory, UTL_GENERIC_START, EVi_TYPE4);
  FreeRefTable(ref_tbl, label_cnt);  

  if (ContainsNext())
    {
      ClearState(TRUE, FALSE);
    // remove the NEXT instructions
      ParseString(parsed_micro, label_cnt, ref_tbl, catagory, UTL_GENERIC_NEXT, EVi_TYPE4);
      FreeRefTable(ref_tbl, label_cnt);  
    }

  if (ContainsHold())
    {

      ClearState(TRUE, FALSE);
      // remove the HOLD instructions
      ParseString(parsed_micro, label_cnt, ref_tbl, catagory, UTL_GENERIC_HOLD, EVi_TYPE4);
      FreeRefTable(ref_tbl, label_cnt);  
    }

  if (ContainsAlign())
    {

      ClearState(TRUE, FALSE);
      // remove the HOLD instructions
      ParseString(parsed_micro, label_cnt, ref_tbl, catagory, UTL_GENERIC_ALIGN, EVi_TYPE4);
      FreeRefTable(ref_tbl, label_cnt);  
    }

  int sn = 0;
  if (remove_select && IsInitInstr(sn))
    {
      ClearState(TRUE, FALSE);
      // remove the SELECT instructions
      ParseString(parsed_micro, label_cnt, ref_tbl, catagory, UTL_GENERIC_SELECT);
      FreeRefTable(ref_tbl, label_cnt);  
    }

  ret =  (char*)EV_Buffer::Submit(parsed_micro);

#endif // !defined (STAND_ALONE)

  return ret;

}




//-------------------------------------------------------------------------------------------------------
// Return the instruction value (bits) given the type and key.
//-------------------------------------------------------------------------------------------------------
int MicroInstParser::
GetInstValue(InstrType instr_type, int key) 

{ 
  int inst_value = -1;
  switch (instr_type) {

  case EVi_TYPE1: inst_value = type1_instructions[key - EVi_FIRST_TYPE1_INSTR].bits ; break;
  case EVi_TYPE2: inst_value = type2_instructions[key - EVi_FIRST_TYPE2_INSTR].bits ; break;
  case EVi_TYPE4: inst_value = type4_instructions[key - EVi_FIRST_TYPE4_INSTR].bits ; break;

  }

  return inst_value;
}


// ------------------------------------------------------------------------------
// Returns the Reference Type for micro-instruction
// ------------------------------------------------------------------------------
EVi_RefType MicroInstParser::
GetRefType() const
{
  EVi_RefType reftype = EVi_RefNone;
  if ((type1_instructions[type1_key_parsed-(int)EVi_FIRST_TYPE1_INSTR].inst_type & EVi_MicroTypeMask) == EVi_RefInst)
    reftype = (EVi_RefType)(type1_instructions[type1_key_parsed-(int)EVi_FIRST_TYPE1_INSTR].inst_type & EVi_MicroRefMask);

  return reftype;
}

//-------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------
boolean MicroInstParser::
CurrentInstType (InstrType instr_type, int inst_value, InstrType target_type, int target_inst)
{
  if (target_inst == -1 || instr_type != target_type) return FALSE;
  if (inst_value == target_inst) return TRUE;

  return FALSE;
}



static struct {
    unsigned32 Type1;
    EV_BranchAction BrAct;
} EV_GenericReducedConversion[] = {
    { UTL_GENERIC_NOP,                    EVm_Nop          },
    { UTL_GENERIC_COND,                   EVm_Condition    },
    { UTL_GENERIC_JUMP_SUB,               EVm_JumpSub      },
    { UTL_GENERIC_COND_JUMP_SUB,          EVm_CondJumpSub  },
    { UTL_GENERIC_JUMP,                   EVm_Jump         },
    { UTL_GENERIC_COND_JUMP,              EVm_CondJump     },
    { UTL_GENERIC_END_LOOPA,              EVm_EndLoopA     }, 
    { UTL_GENERIC_END_LOOPB,              EVm_EndLoopB     },  
    { UTL_GENERIC_END_LOOPC,              EVm_EndLoopC     },
    { UTL_GENERIC_END_LOOPD,              EVm_EndLoopD     },
    { UTL_GENERIC_END_CLOOPA,             EVm_EndCLoopA    },
    { UTL_GENERIC_END_CLOOPB,             EVm_EndCLoopB    },
    { UTL_GENERIC_END_CLOOPC,             EVm_EndCLoopC    },
    { UTL_GENERIC_END_CLOOPD,             EVm_EndCLoopD    },
    { UTL_GENERIC_END_LOOP_CPU,           EVm_EndLoopCPU   },
    { UTL_GENERIC_REPEAT,                 EVm_Repeat       },
    { UTL_GENERIC_REPEAT_CPU,             EVm_CPU_Repeat   },
    { UTL_GENERIC_FLAG,                   EVm_Flag         },
    { UTL_GENERIC_START_LOOPA,            EVm_LoopA        },
    { UTL_GENERIC_START_LOOPB,            EVm_LoopB        },
    { UTL_GENERIC_START_LOOPC,            EVm_LoopC        },
    { UTL_GENERIC_START_LOOPD,            EVm_LoopD        },
    { UTL_GENERIC_START_CLOOPA,           EVm_CLoopA       },
    { UTL_GENERIC_START_CLOOPB,           EVm_CLoopB       },
    { UTL_GENERIC_START_CLOOPC,           EVm_CLoopC       },
    { UTL_GENERIC_START_CLOOPD,           EVm_CLoopD       },
    { UTL_GENERIC_START_LOOP_CPU,         EVm_LoopCPU      },
    { UTL_GENERIC_MATCH_VECTOR,           EVm_MatchVector  },
    { UTL_GENERIC_STOP_IDLE,              EVm_Stop         },
    { UTL_GENERIC_STOP_FAIL,              EVm_Stop         },
    { UTL_GENERIC_RET_SUB,                EVm_Return       },
    { UTL_GENERIC_COND_RET_SUB,           EVm_CondReturn   },
    { UTL_GENERIC_JUMP_SUB_INDIRECT,      EVm_JumpSubI     },
    { UTL_GENERIC_COND_JUMP_SUB_INDIRECT, EVm_CondJumpSubI },
    { UTL_GENERIC_TEST_COUNT_ENABLE,      EVm_Mode         },
    { UTL_GENERIC_TEST_COUNT_DISABLE,     EVm_Mode         },
    { UTL_GENERIC_FAIL_ENABLED,           EVm_Mode         },
    { UTL_GENERIC_FAIL_DISABLED,          EVm_Mode         },
    { UTL_GENERIC_LOAD_COUNTERA,          EVm_LoadC1       },
    { UTL_GENERIC_LOAD_COUNTERB,          EVm_LoadC2       },
    { UTL_GENERIC_LOAD_COUNTERC,          EVm_LoadC3       },
    { UTL_GENERIC_LOAD_COUNTERD,          EVm_LoadC4       },
    { UTL_GENERIC_STOP_KEEP_ALIVE,        EVm_Stop         },

    { UTL_GENERIC_END_LOOPE,              EVm_EndLoopE     },
    { UTL_GENERIC_END_LOOPF,              EVm_EndLoopF     },
    { UTL_GENERIC_END_LOOPG,              EVm_EndLoopG     },
    { UTL_GENERIC_END_LOOPH,              EVm_EndLoopH     },
    { UTL_GENERIC_END_CLOOPE,             EVm_EndCLoopE    },
    { UTL_GENERIC_END_CLOOPF,             EVm_EndCLoopF    },
    { UTL_GENERIC_END_CLOOPG,             EVm_EndCLoopG    },
    { UTL_GENERIC_END_CLOOPH,             EVm_EndCLoopH    },
    { UTL_GENERIC_START_LOOPE,            EVm_LoopE        },
    { UTL_GENERIC_START_LOOPF,            EVm_LoopF        },
    { UTL_GENERIC_START_LOOPG,            EVm_LoopG        },
    { UTL_GENERIC_START_LOOPH,            EVm_LoopH        },
    { UTL_GENERIC_START_CLOOPE,           EVm_CLoopE       },
    { UTL_GENERIC_START_CLOOPF,           EVm_CLoopF       },
    { UTL_GENERIC_START_CLOOPG,           EVm_CLoopG       },
    { UTL_GENERIC_START_CLOOPH,           EVm_CLoopH       },
    { UTL_GENERIC_USEQ,                   EVm_Useq         },
    { UTL_GENERIC_USEQ_END,               EVm_UseqEnd      }
};

static struct {
    unsigned32 Data;
    EV_BranchFlags Flag;
} EV_GenericReducedFlags[] = {
    { UTL_GENERIC_FLAG_F1,         EVm_BrFlag_F1   },
    { UTL_GENERIC_FLAG_F2,         EVm_BrFlag_F2   },
    { UTL_GENERIC_FLAG_F3,         EVm_BrFlag_F3   },
    { UTL_GENERIC_FLAG_CPU,        EVm_BrFlag_Cpu  },
    { UTL_GENERIC_FLAG_SEQF,       EVm_BrFlag_SeqF },
    { UTL_GENERIC_FLAG_GF,         EVm_BrFlag_GF   },
    { UTL_GENERIC_FLAG_USBF,       EVm_BrFlag_MBsy }
};


static struct {
    unsigned32 Data;
    EV_BranchConditions Cond;
} EV_GenericReducedConds[] = {
    { UTL_COND_F1,      EVm_BrCond_F1       },
    { UTL_COND_F2,      EVm_BrCond_F2       },
    { UTL_COND_F3,      EVm_BrCond_F3       },
    { UTL_COND_NOT_F1,  EVm_BrCond_NOT_F1   },
    { UTL_COND_NOT_F2,  EVm_BrCond_NOT_F2   },
    { UTL_COND_NOT_F3,  EVm_BrCond_NOT_F3   },
    { UTL_COND_NZCA,    EVm_BrCond_NZC1     },
    { UTL_COND_NZCB,    EVm_BrCond_NZC2     },
    { UTL_COND_NZCC,    EVm_BrCond_NZC3     },
    { UTL_COND_NZCD,    EVm_BrCond_NZC4     },
    { UTL_COND_PASS,    EVm_BrCond_Pass     },
    { UTL_COND_FAIL,    EVm_BrCond_Fail     },
    { UTL_COND_SEQF,    EVm_BrCond_SeqF     },
    { UTL_COND_GF,      EVm_BrCond_GF       },
    { UTL_COND_NOT_GF,  EVm_BrCond_NOT_GF   },
    { UTL_COND_USBF,    EVm_BrCond_MBSY     },
};


// -----------------------------------------------------------------------------
// Get The ReducedMicro instruction for use with SegmentLookup
// -----------------------------------------------------------------------------
unsigned64 MicroInstParser::
GetReducedMicro(int vector_offset, PatternLV* patlv) const
{

    EV_ReducedMicro temp (0);
    unsigned32 inst = Instr ();
    unsigned32 inst1 = inst & type1_instructions_mask;

    for (int ii = 0; ii < EV_DIM (EV_GenericReducedConversion); ii++) {
        if (EV_GenericReducedConversion[ii].Type1 == inst1) {
            temp.micro.Inst = EV_GenericReducedConversion[ii].BrAct;
            unsigned32 inst_data = Value ();

            // change the instructon for RPT with contant pipeline value
            if (temp.micro.Inst == EVm_Repeat) {
                if ((Catagory & EVi_MATCHPIPELINE) != 0)
                    temp.micro.Inst = EVP_RptMatchPipeline;
                else if ((Catagory & EVi_DPMPIPELINE) != 0)
                    temp.micro.Inst = EVm_RptSendPipeline;
            }
            
            if (temp.micro.Inst == EVm_Nop && inst != inst1) {

		if (((inst & UTL_GENERIC_FLAG) == UTL_GENERIC_FLAG) || ((inst& UTL_GENERIC_RESET_FLAG) == UTL_GENERIC_RESET_FLAG)) {
		    temp.micro.Inst = EVm_Flag;
		    for (int zz = 0; zz < EV_DIM(EV_GenericReducedFlags); zz++) {
			if (((EV_GenericReducedFlags[zz].Data & 0xFFFF) << 1) & inst_data) { 
			    temp.micro.Data |= (EV_GenericReducedFlags[zz].Flag << 1);
			    if ((EV_GenericReducedFlags[zz].Data & 0xFFFF) & inst_data) {
				temp.micro.Data |= EV_GenericReducedFlags[zz].Flag;
			    }
			}
		    }
		}
		if ( ((inst & UTL_GENERIC_TEST_COUNT_ENABLE) == UTL_GENERIC_TEST_COUNT_ENABLE) ||
		     ((inst & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE) ||
		     ((inst & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED) ||		    
		     ((inst & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED)) {
		     temp.micro.Inst = EVm_Mode;
		     if ((inst & UTL_GENERIC_TEST_COUNT_ENABLE) == UTL_GENERIC_TEST_COUNT_ENABLE)
			 temp.micro.Data |= EVm_MdFlag_TciEna;
		     if ((inst & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE)
			 temp.micro.Data |= EVm_MdFlag_TciEna | EVm_MdFlag_Tci;
		     if ((inst & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED)
			 temp.micro.Data |= EVm_MdFlag_FailsEna;
		     if ((inst & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED)
			 temp.micro.Data |= EVm_MdFlag_FailsEna | EVm_MdFlag_FailsInhibit;

		}
            }
            else if (temp.micro.Inst == EVm_Condition) {
                for (int zz = 0; zz < EV_DIM(EV_GenericReducedConds); zz++) {
                    if ((EV_GenericReducedConds[zz].Data & 0xFFFF) == (inst_data & 0xFFFF)) {
                        temp.micro.Data = EV_GenericReducedConds[zz].Cond;
                        break;
                    }
                }
            }
            else {
                if ((temp.micro.Inst == EVm_LoopA) || (temp.micro.Inst == EVm_LoopB) || (temp.micro.Inst == EVm_LoopC) || (temp.micro.Inst == EVm_LoopD) || (temp.micro.Inst == EVm_CLoopA) || (temp.micro.Inst == EVm_CLoopB) || (temp.micro.Inst == EVm_CLoopC) || (temp.micro.Inst == EVm_CLoopD) || (temp.micro.Inst == EVm_Repeat) ||
                	(temp.micro.Inst == EVm_LoopE) || (temp.micro.Inst == EVm_LoopF) || (temp.micro.Inst == EVm_LoopG) || (temp.micro.Inst == EVm_LoopH) || (temp.micro.Inst == EVm_CLoopE) || (temp.micro.Inst == EVm_CLoopF) || (temp.micro.Inst == EVm_CLoopG) || (temp.micro.Inst == EVm_CLoopH)) {
                    // if the instruction is a  loop/rpt or matchvector  and we are in a subroutine, check for a named
                    // parameter for the loop repeat
		    temp.micro.Data = inst_data;
                }
                else {
		    temp.micro.Data = inst_data;
                }
            }

            if (inst & UTL_GENERIC_TYPE2_MASK) {
                if (inst & UTL_GENERIC_DCA) temp.micro.DC1 = 1;
                if (inst & UTL_GENERIC_DCB) temp.micro.DC2 = 1;
                if (inst & UTL_GENERIC_DCC) temp.micro.DC3 = 1;
                if (inst & UTL_GENERIC_DCD) temp.micro.DC4 = 1;

		
            }

    	    return temp.Word;
        }
    }
    return 0;
}




// -----------------------------------------------------------------------------
// check if DSP Send Init instruction, if it is
// the segment will also be returned.
// -----------------------------------------------------------------------------
boolean MicroInstParser::
IsInitInstr(int& segment) const
{
  boolean init_inst = FALSE;
  segment = -1;
  if (Generic) {
    if ((Instr() & UTL_GENERIC_TYPE1_MASK) == UTL_GENERIC_SELECT) {
      init_inst = TRUE;
      segment = value;
    }
  }
  else {
    // need to get information from physical driver
  }

  return init_inst;
}

//----------------------------------------------------------------------------
// Returns TRUE if the micro instruction is a CJMP, used for determining
// how to do the split between CPM and DPM.
//----------------------------------------------------------------------------
boolean MicroInstParser::
ContainsCJMP() const
{ 
  boolean cjmpused = FALSE;
  unsigned32 type1 = Instr() & type1_instructions_mask;
  if (Generic) {
    if ((type1 == UTL_GENERIC_COND_JUMP) ||
        (type1 == UTL_GENERIC_COND_JUMP_SUB) ||
        (type1 == UTL_GENERIC_COND_JUMP_SUB_INDIRECT) ||
        (type1 >= UTL_GENERIC_END_LOOPA && type1 <= UTL_GENERIC_END_LOOPD) ||
        (type1 >= UTL_GENERIC_END_CLOOPA && type1 <= UTL_GENERIC_END_CLOOPD) ||
        (type1 >= UTL_GENERIC_END_LOOPE && type1 <= UTL_GENERIC_END_LOOPH) ||
        (type1 >= UTL_GENERIC_END_CLOOPE && type1 <= UTL_GENERIC_END_CLOOPH) ||
        (type1 == UTL_GENERIC_REPEAT_CPU) ||
        (type1 == UTL_GENERIC_END_LOOP_CPU))
      cjmpused = TRUE;
  }
  return cjmpused;
}



//----------------------------------------------------------------------------
// Contains and instruction that cannot be simulated (MatchVector, RPT_CPU,
// CLoop, CEndLoop, LoopCPU, etc.). Used by PatternLV::GetPatternCount().
//----------------------------------------------------------------------------
boolean MicroInstParser::
IsNonDeterministicInstr()  const
{
    boolean non_determinsistic = false;
    unsigned32 type1 = Instr() & type1_instructions_mask;
    if (type1 == UTL_GENERIC_MATCH_VECTOR || type1 == UTL_GENERIC_REPEAT_CPU ||
	type1 == UTL_GENERIC_START_LOOP_CPU || type1 == UTL_GENERIC_END_LOOP_CPU || type1 == UTL_GENERIC_COND_JUMP_SUB_INDIRECT ||
	(((type1 >= UTL_GENERIC_END_CLOOPA && type1 <= UTL_GENERIC_END_CLOOPD) ||
	  (type1 >= UTL_GENERIC_END_CLOOPE && type1 <= UTL_GENERIC_END_CLOOPH)) && (value == UTL_COND_SEQF || value == UTL_COND_NOT_SEQF)))
	non_determinsistic = TRUE;
  return non_determinsistic;
}


//----------------------------------------------------------------------------
// Returns TRUE if the micro-instruction is a pattern execution control
// instruction. These instructions include any instruction that could change
// the pattern execution flow. If these instructions are on the last vector
// of a generic pattern and extra vector needs to be padded on to the pattern.
//----------------------------------------------------------------------------
boolean MicroInstParser::
IsInvalidInstLastVector() const
{
  boolean invalid_last_inst = FALSE;
  return invalid_last_inst; 
}


//=====================================================================================================
// UPDATE Temporary the following methods are defined so diag pattern parser/loader will build they
// do not belong in this class. They need to be moved in the physical driver TS_MicroInstrObj, and
// then the diag pattern loader needs to be moved in the physical driver.
//=======================================================================================================


// methods to used to check for missmatched loops or missing endloop intructions.

bool MicroInstParser::
IsLoopRef(int refType) 
{
    int ltype = refType&EVi_MicroRefMask;
    if (ltype==EVi_RefLoopA || ltype==EVi_RefLoopB || ltype==EVi_RefLoopC || ltype==EVi_RefLoopD || ltype==EVi_RefLoopE || ltype==EVi_RefLoopF || ltype==EVi_RefLoopG || ltype==EVi_RefLoopH ||
	ltype==EVi_RefCLoopA || ltype==EVi_RefCLoopB || ltype==EVi_RefCLoopC || ltype==EVi_RefCLoopD || ltype==EVi_RefCLoopE || ltype==EVi_RefCLoopF || ltype==EVi_RefCLoopG || ltype==EVi_RefCLoopH ||
	ltype==EVi_RefEndLoopA || ltype==EVi_RefEndLoopB || ltype==EVi_RefEndLoopC || ltype==EVi_RefEndLoopD || ltype==EVi_RefEndLoopE || ltype==EVi_RefEndLoopF || ltype==EVi_RefEndLoopG || ltype==EVi_RefEndLoopH ||
	ltype==EVi_RefCEndLoopA || ltype==EVi_RefCEndLoopB || ltype==EVi_RefCEndLoopC || ltype==EVi_RefCEndLoopD || ltype==EVi_RefCEndLoopE || ltype==EVi_RefCEndLoopF || ltype==EVi_RefCEndLoopG || ltype==EVi_RefCEndLoopH ||
	ltype==EVi_RefEndLoopCPU || ltype==EVi_RefLoopCPU) 
	return true;
    else
	return false;
}


void MicroInstParser::
ClearLoopCheck()
{
    while (loopCheck.empty() == false) {
	loopCheck.pop();
    }
}

LoopErrorType MicroInstParser::
SubmitLoopRef(int loc, int refType)
{
    if (IsLoopRef(refType) == false) return LoopNoError;

    int ltype = refType&EVi_MicroRefMask;
    LoopErrorType retType = LoopNoError;
    if (ltype==EVi_RefEndLoopA || ltype==EVi_RefEndLoopB || ltype==EVi_RefEndLoopC || ltype==EVi_RefEndLoopD || ltype==EVi_RefEndLoopE || ltype==EVi_RefEndLoopF || ltype==EVi_RefEndLoopG || ltype==EVi_RefEndLoopH ||
	ltype==EVi_RefCEndLoopA || ltype==EVi_RefCEndLoopB || ltype==EVi_RefCEndLoopC || ltype==EVi_RefCEndLoopD || ltype==EVi_RefCEndLoopE || ltype==EVi_RefCEndLoopF || ltype==EVi_RefCEndLoopG || ltype==EVi_RefCEndLoopH ||
	ltype==EVi_RefEndLoopCPU) {

	if (loopCheck.empty()) {
	    // endLoop without a correponding start loop
	    return LoopMissingLoopStart;
	}
	else {
	    // check for endLoop mismatch
	    LoopRefData& refdata = loopCheck.top();
	    if (ltype==EVi_RefEndLoopCPU && refdata.loopRefType != EVi_RefLoopCPU)
		// check for endLoop mismatch LoopCPU
		retType = LoopMismatchLoop;
	    else if ((((ltype >= EVi_RefEndLoopA && ltype <= EVi_RefEndLoopD) || (ltype >= EVi_RefCEndLoopA && ltype <= EVi_RefCEndLoopD) || (ltype >= EVi_RefCEndLoopE && ltype <= EVi_RefCEndLoopH)) && refdata.loopRefType +0x400 != ltype) ||
		     (ltype >= EVi_RefEndLoopE && ltype <= EVi_RefEndLoopH && refdata.loopRefType  != ltype+0x400)) {
		// check for endLoop mismatch Loop or Cloop
		retType = LoopMismatchLoop;
	    }
	    else {
		retType = LoopNoError;
		loopCheck.pop();
	    }
	    return retType;
	}
    }
    
    int loopAddr = -1;
    // check to see if this same type of reference is on the loop stack.
    if (CheckLoopTypes(refType, loopAddr))
	retType = loopNestingError;
    
    LoopRefData loopData(loc, refType&EVi_MicroRefMask);
    loopCheck.push(loopData);
    return retType;
}

bool MicroInstParser::
CheckLoopTypes(int targetType, int& loopAddr) 
{
    if (loopCheck.empty()) return false;

    std::stack<LoopRefData> loopRefTypes = loopCheck;
    int ttype = targetType&EVi_MicroRefMask;
    bool found = false;
    while (loopRefTypes.empty() == false) {
	loopAddr = loopRefTypes.top().loopLoc;
	if (loopRefTypes.top().loopRefType == ttype) {
	    found = true;
	    break;
	}
	loopRefTypes.pop();
    }
    return found;
}

bool MicroInstParser::
LoopCheckEmpty()
{
    return loopCheck.empty();
}

void MicroInstParser::
PopLoopRef(int& loc, int& refType)
{
    LoopRefData loopData = loopCheck.top();
    loopCheck.pop();
    loc = loopData.loopLoc;
    refType = loopData.loopRefType;
}

std::string MicroInstParser::GetRefInstr(int refType)
{
    std::string instr;
    int ltype = refType&EVi_MicroRefMask;
    switch (ltype) {
    case EVi_RefLoopA: instr = "LOOPA"; break;
    case EVi_RefLoopB: instr = "LOOPB"; break;
    case EVi_RefLoopC: instr = "LOOPC"; break;
    case EVi_RefLoopD: instr = "LOOPD"; break;
    case EVi_RefLoopE: instr = "LOOPE"; break;
    case EVi_RefLoopF: instr = "LOOPF"; break;
    case EVi_RefLoopG: instr = "LOOPG"; break;
    case EVi_RefLoopH: instr = "LOOPH"; break;

    case EVi_RefCLoopA: instr = "CLOOPA"; break;
    case EVi_RefCLoopB: instr = "CLOOPB"; break;
    case EVi_RefCLoopC: instr = "CLOOPC"; break;
    case EVi_RefCLoopD: instr = "CLOOPD"; break;
    case EVi_RefCLoopE: instr = "CLOOPE"; break;
    case EVi_RefCLoopF: instr = "CLOOPF"; break;
    case EVi_RefCLoopG: instr = "CLOOPG"; break;
    case EVi_RefCLoopH: instr = "CLOOPH"; break;

    case EVi_RefEndLoopA: instr = "ENDLOOPA"; break;
    case EVi_RefEndLoopB: instr = "ENDLOOPB"; break;
    case EVi_RefEndLoopC: instr = "ENDLOOPC"; break;
    case EVi_RefEndLoopD: instr = "ENDLOOPD"; break;
    case EVi_RefEndLoopE: instr = "ENDLOOPE"; break;
    case EVi_RefEndLoopF: instr = "ENDLOOPF"; break;
    case EVi_RefEndLoopG: instr = "ENDLOOPG"; break;
    case EVi_RefEndLoopH: instr = "ENDLOOPH"; break;

    case EVi_RefCEndLoopA: instr = "CENDLOOPA"; break;
    case EVi_RefCEndLoopB: instr = "CENDLOOPB"; break;
    case EVi_RefCEndLoopC: instr = "CENDLOOPC"; break;
    case EVi_RefCEndLoopD: instr = "CENDLOOPD"; break;
    case EVi_RefCEndLoopE: instr = "CENDLOOPE"; break;
    case EVi_RefCEndLoopF: instr = "CENDLOOPF"; break;
    case EVi_RefCEndLoopG: instr = "CENDLOOPG"; break;
    case EVi_RefCEndLoopH: instr = "CENDLOOPH"; break;

    case EVi_RefLoopCPU:   instr = "LOOP_CPU"; break;
    case EVi_RefEndLoopCPU: instr = "ENDLOOP_CPU"; break;
    }
    return instr;
}




