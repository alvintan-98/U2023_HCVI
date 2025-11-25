//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Ben Isherwood
// Module: expr_dlog_text.cxx
// Created: Nov 17, 2000
// Description:
// History:
//

#include <stdio.h>
#include <ctype.h>

#include <ev_datalog.hxx>
#include <expr_func.hxx>

// #include <DatalogData.h>
#include <UtlDatalogMethod.h>

static char StringExpression[1024];

enum print_vartype
{
    VAR_INT,
    VAR_FLT,
    VAR_PIN_NAME,
    VAR_TC_NUM,
    VAR_STR
};

inline double
ExpFlt(char *flt_expr)
{
   double rslt=0.0;

   InstantExpr(flt_expr, ExprType(EXPR_ANY), rslt);
   return(rslt);
}


inline int
ExpInt(char *int_expr)
{
   double rslt=0.0;

   InstantExpr(int_expr, ExprType(EXPR_ANY), rslt);
   return((int) rslt);
}


inline char*
ExpStr(char *str_expr)
{
   double rslt=0.0;
   char   *str_rslt = StringExpression;

   InstantExpr(str_expr, ExprType(EXPR_STRING), rslt, str_rslt, 1024);
   return(str_rslt);
}


void
DlogTextSyntax(boolean debug)
{
    if (debug)
        printf("debug_text Syntax:\n\n\tdlog_text('`<STRING>` [,<VARIABLE>]')\n\n");
    else
        printf("dlog_text Syntax:\n\n\tdlog_text('`<STRING>` [,<VARIABLE>]')\n\n");

    printf("\t\tSTRING   = Formatted string using variables with conversion characters.");
    printf("\t\tVARIABLE = Up to 1 float, int, or pin name can be used.\n");
    printf("\t\tVARIABLE Conversion Characters\n");
    printf("\t\t\t%cd    as a decimal integer\n",(char)37);
    printf("\t\t\t%ce    as a floating point in scientific notation\n",(char)37);
    printf("\t\t\t%cf    as a floating point number\n",(char)37);
    printf("\t\t\t%cg    in the shorter of the e or f format\n",(char)37);
    printf("\t\t\t%cn    as a tester channel (variable as pgid)\n",(char)37);
    printf("\t\t\t%co    as an octal integer\n",(char)37);
    printf("\t\t\t%cp    as a pin name (variable as pgid)\n",(char)37);
    printf("\t\t\t%cs    as a string\n\n\n",(char)37);
    printf("\t\t\t%cx    as a hex integer\n\n\n",(char)37);
}


static ExprValueType
#ifdef PHASE_EXEC_LIB
process_text(const ExprValueType& float_reference,
             const ExprValueType& UserString,
             boolean debug)
#else
process_text(const ExprValueType& float_reference,
             const ExprValueType&,
             boolean)
#endif
{
    if (Expr::GetProcessType() != EXPR_PROC_EXEC)
        return *float_reference.GetFloatPtr();

#ifdef PHASE_EXEC_LIB
    char strb[1000];
    char localstring[1000];
    char outputstring[1100];  // allow room for variable expansion
    char* sptra = NULL ;
    char* sptrb = NULL ;

    print_vartype VarType     = VAR_INT;
    int VarCount    = 0;

    strcpy( localstring, UserString.GetCharPtr() );
    sptra = localstring;
    sptrb = strb;

    // Error checking for the '`' character, string must be formatted correctly
    if (*sptra != '`')
    {
        printf("\n\n**** Error in 'dlog_text'  String must be surrounded with '`' character. ****\n\n");
        DlogTextSyntax(debug);
        *float_reference.GetFloatPtr() = 0;
        return(0);
    }

    sptra++;

    while ((*sptra) && (*sptra != '`'))
    {   //  '"' Not allowed, will crash in eva load.
        if (*sptra == '\\')
        {
            switch (*(sptra+1))
            {
              case 'a'  : *sptrb = '\a'; sptra++; break;  // 07
              case 'b'  : *sptrb = '\b'; sptra++; break;  // 08
              case 't'  : *sptrb = '\t'; sptra++; break;  // 09
              case 'n'  : *sptrb = '\n'; sptra++; break;  // 0a
              case 'v'  : *sptrb = '\v'; sptra++; break;  // 0b
              case 'f'  : *sptrb = '\f'; sptra++; break;  // 0c
              case 'r'  : *sptrb = '\r'; sptra++; break;  // 0d
              case '"'  : *sptrb = '"'; sptra++; break;  // 22
              case '\'' : *sptrb = '\''; sptra++; break;  // 27
              case '\\' : *sptrb = '\\'; sptra++; break;  // 5c
                // Special '\d' definition for Timestamp.
              case 'd'  :
                {
                    time_t datetime = time(NULL);
                    char tb[32];
                    strcpy(sptrb,ctime_r(&datetime, tb));
                    // Move to last char of date
                    while( (*(sptrb+1)) && (*(sptrb+1) != '\n') )
                        sptrb++;
                    sptra++;
                }
              break;

              default:
                *sptrb = *sptra;
                break;
            }
        }
        else
        {
            *sptrb = *sptra;
            if (*sptra == '%')
            {
                char *tptr = NULL;
                tptr = sptra;
                tptr++;  // Inc Past '%'
                while ((isdigit(*tptr))
                       || (isspace(*tptr))
                       || (*tptr == '.')
                       || (*tptr == '-')
                       || (*tptr == '#') )
                {
                    tptr++;
                }
                switch( *tptr )
                {
                  case 'd' : VarType = VAR_INT      ; VarCount++ ;              break;
                  case 'e' : VarType = VAR_FLT      ; VarCount++ ;              break;
                  case 'f' : VarType = VAR_FLT      ; VarCount++ ;              break;
                  case 'g' : VarType = VAR_FLT      ; VarCount++ ;              break;
                  case 'n' : VarType = VAR_TC_NUM   ; VarCount++ ; *tptr = 'd'; break;
                  case 'o' : VarType = VAR_INT      ; VarCount++ ;              break;
                  case 'p' : VarType = VAR_PIN_NAME ; VarCount++ ; *tptr = 's'; break;
                  case 's' : VarType = VAR_STR      ; VarCount++ ;              break;
                  case 'x' : VarType = VAR_INT      ; VarCount++ ;              break;
                }
                if (VarCount > 1)
                {
                    printf("\n\n**** Error in 'dlog_text'  Only 1 Variable Allowed ****\n\n");
                    DlogTextSyntax(debug);
                    *float_reference.GetFloatPtr() = 0;
                    return(0);
                }
            }
        }
        sptra++;
        sptrb++;
    }

    *sptrb = '\0';
    if (VarCount > 0)
    {
        while ((*sptra) && (*sptra != ','))
            sptra++;
        if (!*sptra)
        {
            printf("\n\n**** Error in 'dlog_text'  Could not find Variable ****\n\n");
            DlogTextSyntax(debug);
            *float_reference.GetFloatPtr() = 0;
            return(0);
        }
        sptra++;  // Get Past Comma
        while (isspace(*sptra))
            sptra++;
    }

    if (VarCount > 0)
    {
        evc_Pgid  temp_pin;

        switch (VarType)
        {
          case VAR_INT:
            sprintf(outputstring, strb, ExpInt(sptra));
            break;

          case VAR_FLT:
            sprintf(outputstring,strb, ExpFlt(sptra));
            break;

          case VAR_PIN_NAME:
            temp_pin = ExpInt(sptra);
            sprintf(outputstring, strb, EV_NS(temp_pin.GetName()));
            break;

          case VAR_TC_NUM:
            temp_pin = ExpInt(sptra);
            sprintf(outputstring, strb, temp_pin.GetTCNum());
            break;

          case VAR_STR:
            sprintf(outputstring, strb, EV_NS(ExpStr(sptra)));
            break;
        }
    }
    else
        sprintf(outputstring, strb);

    // Generate the DLOG object...
    UTL::DatalogText TData(outputstring, debug);
    UTLDatalogMethod::DoCollection("Text", &TData);

    *float_reference.GetFloatPtr() = 1;
    return (1);
#else
    return *float_reference.GetFloatPtr();
#endif
}

ExprValueType
expr_dlog_text( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, UserString );
    return (process_text(float_reference, UserString, FALSE));
}

ExprValueType
expr_debug_text( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, UserString );
    return (process_text(float_reference, UserString, TRUE));
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
