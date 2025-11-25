//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney
// Module: expr_print.cxx
// Created: Jun 19, 1997
// Description:
// History:
//    08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
//                   NULL pointer.
//    05-05-05   JT  Passing active site to InstantExpr to get the value of
//                   current active site ERT#99815
//

#include <stdio.h>
#include <ctype.h>

#include <TestProg.hxx>
#include <expr_func.hxx>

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
ExpFlt(char *flt_expr, ev_SiteNumber sn)
{
   double rslt=0.0;
   
   InstantExpr(flt_expr, ExprType(EXPR_ANY), rslt, NULL, 200, sn);
   return(rslt);
}


inline int
ExpInt(char *int_expr, ev_SiteNumber sn)
{
   double rslt=0.0;
   
   InstantExpr(int_expr, ExprType(EXPR_ANY), rslt, NULL, 200, sn);
   return((int) rslt);
}


inline char*
ExpStr(char *str_expr, ev_SiteNumber sn)
{
   double rslt=0.0;
   char   *str_rslt = StringExpression;
   
   InstantExpr(str_expr, ExprType(EXPR_STRING), rslt, str_rslt, 1024, sn);
   return(str_rslt);
}


void
PrintSyntax()
{
    printf("Print Syntax:\n\n\tPrint('[stdout,][stderr,][DLOG,][CHAR,][<DISKPATH>,<FILEMODE>,]");
    printf("`<STRING>`[,<VARIABLE>]')\n\n");
    printf("\t\tDISKPATH = Absolute or Relative\n");
    printf("\t\tFILEMODE = 'a' (APPEND) or 'n' (NEW)\n");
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


#ifdef PHASE_EXEC_LIB
static int
GetWordUntilTerm(char *lout, char *lin, const char *del)
{
   const char *dptr = NULL;
   
   int x1 = 0;
   while (lin[x1])
   {
      dptr = del;
      while(*dptr) {
         if (lin[x1] == *dptr)
         {  // delim found
            lout[x1] = '\0';
            return (x1);
         }
         dptr++;
      }
      lout[x1] = lin[x1];
      x1++;
   }
   lout[x1] = '\0';
   return (x1);
}
#endif // PHASE_EXEC_LIB


ExprValueType
expr_print( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS2( float_reference, UserString );
    if (Expr::GetProcessType() != EXPR_PROC_EXEC)
        return *float_reference.GetFloatPtr();
   
#ifdef PHASE_EXEC_LIB
    FILE* outputfile   = stdout ;
    boolean close_file = FALSE; 
    char strb[1000];
    char localstring[1000];
    char* sptra = NULL ;
    char* sptrb = NULL ;
   
    print_vartype VarType     = VAR_INT;
    int VarCount    = 0;
 
    strcpy( localstring, UserString.GetCharPtr() );
    sptra = localstring;
    sptrb = strb;

    if (*sptra == '`')
        outputfile = stdout;
    else if (strncmp(sptra,"stdout",6) == 0)
    {
        outputfile = stdout; 
        sptra      += 6;
    }
    else if (strncmp(sptra,"stderr",6) == 0)
    {
        outputfile =  stderr;
        sptra      += 6;
    }
    else if (strncmp(sptra,"DLOG"  ,4) == 0)
    {
        outputfile =  get_execfp( IO_DD );
        sptra      += 4;
    }
    else if (strncmp(sptra, "CHAR", 4) == 0)
    {
        outputfile = get_execfp( IO_CHAR );
        sptra     += 4; 
    }
    else
    {  // Must be a file
        close_file = TRUE; 
        char pathname[256], DiskFilename[256], *sptr = NULL;
        int filemode = 0;
       
        sptra      += GetWordUntilTerm(DiskFilename,sptra,",") + 1;
        while(isspace(*sptra))
            sptra++;
        if (toupper(*sptra) == 'N')
            filemode = 0;  // New
        else if (toupper(*sptra) == 'A')
            filemode = 1;  // Append
        else
        {
            printf("\n\n**** Error in 'Print'  Cannot Determine New vs Append ****\n\n");
            PrintSyntax();
            *float_reference.GetFloatPtr() = 0; 
            return(0);
        }
        sptr = DiskFilename;
        while (isspace(*sptr))
            sptr++;
        if (*sptr == '/')
            // Absolute Pathname
        { 
            strcpy (pathname, sptr);
        }
        else
            // Relative Pathname
        {
            strcpy (pathname, EV_CURTP->GetDir());
            for (int nptr = strlen(pathname); nptr >= 0; nptr--)
                // look for the last '/'
            { 
                if (pathname[nptr] == '/')
                {
                    pathname[nptr+1] = '\0'; // change char after '/' to null
                    break;
                }
            }
            strcat (pathname,sptr);
        }
        if (filemode == 0)
        {
            if ((outputfile = fopen(pathname, "w")) == NULL)
            {
                printf("\n\n**** Error in 'Print'  Cannot Open File '%s' ****\n\n", EV_NS(pathname));
                PrintSyntax();
                *float_reference.GetFloatPtr() = 0; 
                return (0);
            }
        }
        if (filemode == 1)
        {
            if ((outputfile = fopen(pathname, "a")) == NULL)
            {
                printf("\n\n**** Error in 'Print'  Cannot Open File '%s' ****\n\n", EV_NS(pathname));
                PrintSyntax();
                *float_reference.GetFloatPtr() = 0; 
                return (0);
            }
        }
    }

    while ( (*sptra) && (*sptra != '`') )
        sptra++;   //  '"' Not allowed, will crash in eva load.
    if (*sptra != '`')
    {
        printf("\n\n**** Error in 'Print'  String must be surrounded with '`' character. ****\n\n");
        PrintSyntax();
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
                    printf("\n\n**** Error in 'Print'  Only 1 Variable Allowed ****\n\n");
                    PrintSyntax();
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
            printf("\n\n**** Error in 'Print'  Could not find Variable ****\n\n");
            PrintSyntax();
            *float_reference.GetFloatPtr() = 0; 
            return(0);
        }
        sptra++;  // Get Past Comma
        while (isspace(*sptra))
            sptra++;
    }

    ev_SiteIterator itr( EV_CURTP->GetActiveSites() );
    ev_SiteNumber site = itr.Start();
    evc_Pgid  temp_pin;
    if (outputfile != NULL)
    {
        if (VarCount > 0)
        {
            switch (VarType)
            {
              case VAR_INT:
                fprintf(outputfile, strb,ExpInt(sptra, site));
                break;
            
              case VAR_FLT:
                fprintf(outputfile,strb,ExpFlt(sptra, site));
                break;

              case VAR_PIN_NAME:
                temp_pin = ExpInt(sptra, site);
                fprintf(outputfile, strb,EV_NS(temp_pin.GetName()));
                break;
            
              case VAR_TC_NUM:
                temp_pin = ExpInt(sptra, site);
                fprintf(outputfile,strb, temp_pin.GetTCNum());
                break;
            
              case VAR_STR:
                fprintf(outputfile, strb,EV_NS(ExpStr(sptra, site)));
                break;
            }
        }
        else
            fprintf(outputfile, strb);
    }
   
    if (close_file == TRUE)
        fclose(outputfile);  // DiskFile
    *float_reference.GetFloatPtr() = 1; 
    return (1);
#else
    return *float_reference.GetFloatPtr();
#endif
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
