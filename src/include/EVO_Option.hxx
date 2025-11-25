#ifndef EVO_OPTION_HXX
#define EVO_OPTION_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: EVO_Option.hxx

	Created: Ivy Chow  May 16, 1991

	Purpose: This file defines test options data structure. Test options
                 are global variables for a test program in the enVision 
                 environment. A test option is a Base Symbol with an expression
                 and a read/write flag as its private data, lives in the 
                 test option menu (an item in the setup menu of ot). All
                 expression cells in any tool can reference it. 

 ***************************************************************************/

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef EXPR_HXX
#include <expr.hxx>
#endif

#include <array_typedefs.hxx>

class EVO_Option : public BaseSymbol
{
    private:

    ExprPtr 	Content;         // the expression for this variable
    int         Direction;       //  Direction can be output = 1  or input = 0 
    int         Mode;        // Mode: Engineering = 1  or Production = 0  

    virtual ExprPtr Lookup__vtl(char *aa=NULL, char *bb=NULL, char *cc=NULL, char *dd=NULL, char *ee=NULL);

    // To eliminate warning EVO_Option::Update hides BaseStatusObj::Update
    boolean Update(const EVO_Status &){ EV_ASSERT0(FALSE ,"Method not defined"); return FALSE ; }
    public:

    EVO_Option(const char *name, int dir = 0);
            // when the user create a name
    EVO_Option();
            // when the user enter content,comment without name 
    ~EVO_Option();    // the destructor

    Expr *GetContent();
    void SetContent(const char *, boolean optr = FALSE);
    void SetDirection( int the_direction );
    int  GetDirection();
    int  GetMode();
    void SetMode(int flag);
    void packOpVarStruct(OpVarStruct *op_var);
    void Update(OpVarStruct *op_var);

};    

#endif
