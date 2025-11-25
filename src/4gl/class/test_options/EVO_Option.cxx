
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: EVO_Option.cxx 

	Created: Ivy Chow   May 17, 1991 

	Purpose: This file contains the code for EVO_Option object. EVO_Option
                 object is a Base Symbol and is used in the test option menu
                 under setup of ot. Its keeper is the TestProg object. 
                 All tools of enVision can access it. This object can be set 
                 to be read only or write/read for Operators. 

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
		<Short entry for each revision, initials, date and nature of change>

 ***************************************************************************/

#include <TestProg.hxx>

EVO_Option::     // BaseSymbol
EVO_Option(const char *name, int dir) : 
	BaseSymbol(name,EV_TEST_OPTIONS), Content(), Direction(0), Mode(-1)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    TR_DEBUG2(OPERATOR_TOOL, BIT_7, 0,"Enter EVO_Option::EVO_Option(name = %s), this = %s",name,Id());
    PutComment(""); // Initialize comment
    Expr *content = new(BASE_SYMBOL_SHMINFO) Expr(*this);
    Content = *content;
    
    SetMode(0);       // Initialize as Engineering Mode

    if(dir == 1) {
      Direction = 1;
      content->SetOutputExpr();
      content->Change("#");
    }
    else
      content->Change("");
      
    
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();

    TR_DEBUG0(OPERATOR_TOOL, BIT_7, 0,"End EVO_Option constructor");
}

EVO_Option::     // BaseSymbol
EVO_Option() : 
	BaseSymbol(EV_TEST_OPTIONS,NULL,NULL),Content(), Direction(0), Mode(-1)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    TR_DEBUG1(OPERATOR_TOOL, BIT_7, 0,"Enter EVO_Option::EVO_Option(), this = %s",Id());
    PutComment(""); // Initialize comment
    Expr *content = new(BASE_SYMBOL_SHMINFO) Expr(*this);
    content->Change("");
    Content = *content;
    SetMode(0);       // Initialize as Engineering Mode
    TR_DEBUG0(OPERATOR_TOOL, BIT_7, 0,"End EVO_Option constructor");
}

EVO_Option::
~EVO_Option()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

    TR_DEBUG2(OPERATOR_TOOL, BIT_7,0,"Enter EVO_Option destructor, this=%x,%s",
               this, to_cmd_line());
    if (Content.dref() != NULL) delete Content.dref();
    TR_DEBUG0(OPERATOR_TOOL, BIT_7,0,"End EVO_Option destructor");
}

Expr *EVO_Option::
GetContent()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG2(OPERATOR_TOOL, BIT_7, 0,"Enter EVO_Option:: , this=%x,%s",
               this, to_cmd_line());
    Expr *ret_val = Content.dref(); 
    TR_DEBUG3(OPERATOR_TOOL, BIT_7,0,"End EVO_Option::GetContent, return %x,this=%x,%s",
               ret_val, this, to_cmd_line());
    return ret_val;
}

void EVO_Option::
SetContent(const char *exprstring, boolean FOR_DEBUG( optr ) )
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG4(OPERATOR_TOOL, BIT_7, 0,"Enter EVO_Option::SetContent(expr=%s,operator=%d),this=%x,%s",
               exprstring, optr, this, to_cmd_line() );
    Expr *content = Content.dref();
    tr_assert(content != NULL);

     if (Direction == 0) {   // Change the value if input variable.
        content->Change(exprstring);
     }
     else { //Jam value if output variable
       Expr e;
       e.Change(exprstring);
       content->JamType(e.GetExprType());
       // HACK ALERT!!
       // First tell the expression it needs to be parsed so it uses the new jam type 
       // to setup its result type. 
       content->SetNeedsParse();
       
       content->Jam(e,EV_CURTP->GetActiveSites());	 
       /*
       // If the expression is a string then we need to Jam again without
       // the expression parsing.  This will Jam the value into the expression.
       if(e.GetFundementalType() == EXPR_STRING)
	 content->Jam(e);
	 */
     }     
    
    TR_DEBUG2(OPERATOR_TOOL, BIT_7,0,"End EVO_Option::SetContent(), this=%x,%s",
               this, to_cmd_line());
}


void EVO_Option::SetDirection( int the_direction )
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG3(OPERATOR_TOOL, BIT_7, 0,"Enter EVO_Option::SetDirection(flag=%d),this=%x,%s",
              the_direction,this, to_cmd_line());
    if( Direction == the_direction ) return;

    if( the_direction == 0)
    {
        Content->ResetOutputExpr();
	Content->SetStatusFlag (NEEDS_PARSE);
    }
    else
    {
        Content->SetOutputExpr();
        Content->JamType(Content->GetExprType());
	Content->SetStatusFlag (NEEDS_PARSE);
    }

    Direction = the_direction;
    TR_DEBUG2(OPERATOR_TOOL, BIT_7,0,"End EVO_Option::SetDirection(), this=%x,%s",
               this, to_cmd_line());
}

int EVO_Option::
GetDirection()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG2(OPERATOR_TOOL, BIT_7, 0,"Enter EVO_Option::GetDirection(), this=%x,%s",
               this, to_cmd_line());
    TR_DEBUG3(OPERATOR_TOOL, BIT_7,0,"End EVO_Option::GetDirection(),return %d,this=%x,%s",
               Direction, this, to_cmd_line());
    return Direction;
}

void EVO_Option::
SetMode(int flag)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG3(OPERATOR_TOOL, BIT_7, 0,"Enter EVO_Option::SetMode(flag=%d),this=%x,%s",
               flag,this, to_cmd_line());
    Mode = flag;
    TR_DEBUG2(OPERATOR_TOOL, BIT_7,0,"End EVO_Option::SetMode(), this=%x,%s",
               this, to_cmd_line());
}

int EVO_Option::
GetMode()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    TR_DEBUG2(OPERATOR_TOOL, BIT_7, 0,"Enter EVO_Option::GetMode(), this=%x,%s",
               this, to_cmd_line());
    TR_DEBUG3(OPERATOR_TOOL, BIT_7,0,"End EVO_Option::GetMode(),return %d,this=%x,%s",
               Mode, this, to_cmd_line());
    return Mode;
}

void EVO_Option::
packOpVarStruct(OpVarStruct *op_var)
{
   const char *str = NULL;
  op_var->name = strdup(GetName());
  //Check to see if this is an output variable.
  //If it is then we want to display the value 
  //as the expression since the expression
  //is what gets jammed back into the variable
  //for outputs.
  if(Direction == 0) { //input variable
    str = Content->DisplayCell(ev_ShowExpr);
    op_var->value_expression = strdup( str?str:"" );
    str = Content->DisplayCell(ev_ShowValue);
    op_var->value_value = strdup(str?str:"");
    str = Content->DisplayCell(ev_ShowMultiValue);
    op_var->value_multivalue = strdup(str?str:"");
    str = Content->DisplayCell(ev_ShowMultiRange);
    op_var->value_multirange = strdup(str?str:"");
  }
  else { //output variable
    str = Content->DisplayCell(ev_ShowValue);
    if(!str || (*str == '?')) {// no value yet
      op_var->value_expression = strdup("");
      op_var->value_value = strdup("");
      op_var->value_multivalue = strdup("");
      op_var->value_multirange = strdup("");
    }
    else {//value so put it in the expression field
     if(Content->GetFundementalType() == EXPR_STRING) {
	int origLen = strlen(str);
	char *newString = new char[origLen+3];
	sprintf(newString, "'%s'", str);
	op_var->value_expression = strdup(newString);
	delete []newString;
      }
      else
	op_var->value_expression = strdup(str);
      op_var->value_value = strdup(str);
      op_var->value_multivalue = strdup(str);
      op_var->value_multirange = strdup(str);
    }
  }
  str = BaseSymbol::GetComment();
  op_var->comment = strdup(str?str:"");
  op_var->direction = Direction;
  op_var->mode = Mode;
}

void EVO_Option::
Update(OpVarStruct *op_var)
{
  if((op_var->direction>1) || (op_var->direction<0))
    return;

  const char *str = NULL;
  boolean dirChange = (Direction != op_var->direction);
  // Update the comment
  
  str = BaseSymbol::GetComment();
  if (strcmp(op_var->comment, str?str:"" ))
    PutComment(op_var->comment);
  
  Direction = op_var->direction;
  Mode = op_var->mode;
  
  //for input variables we can chekc if it changed.  
  //for output variables, it's cleaner just to jam again.
  //This means that other expressions dependent on the 
  //outputs will be re-evaluated.
  if((Direction == 0) && !dirChange) {
      str = Content->DisplayCell(ev_ShowExpr);
      if (strcmp(op_var->value_expression, str?str:"" ) == 0) //expression didn't change
	return;
  }
  if(Direction == 0) {//input variable
    if(dirChange) { //direction changed from output to input
      Content->ResetOutputExpr();
    }
  }
  else { //output variable
    if(dirChange) { //direction changed from input ot output
      Content->SetOutputExpr();
      Content->Change("#");  
    }    
  }
  SetContent(op_var->value_expression);
}
