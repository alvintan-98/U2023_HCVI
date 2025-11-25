/* 09/16/93 Modofied to build under C++ -Neela */


/*
  int   tx_file("file_name");
  int   tx_comment('x'/0);    Set/reset skip comment line mode. x is comment char.
  int   tx_blank_line(1/0);   Set/reset skip blank line mode.
  int   tx_line();            Read next ascii line from file into line[0].
  void  tx_use_line(pnt);     Use line at pointer.
  char *tx_line_at();         Returns pointer to line[].
  char *tx_save_line();       Save the current line in free memory. Returns pointer.
  char *tx_save(pnt);         Saves the data at pnt in free memory. Return location.
  void  tx_print();           Print the current line
  int   tx_token_type();      Find next token and return token type code.
  int   tx_print_token();     Print current token to \0.
  char *tx_token();           Return pointer to current token.
  char *tx_mark_string();     Mark token string with a \0 at it end. 
  char *tx_mark_symbol();     Mark token symbol with a \0 at its end. Alpha,num & '_'.
  char *tx_mark_text();       Mark token symbol with a \0 at its end. Alpha,num & '_'.
  char  tx_unmark();          Unmarks the last field marked. See 3 calls above.
  void  tx_unchar();          Back up 1 characters in line[].
  void  tx_upper();           Convert marked token/string/line to upper case.
  void  tx_lower();           Convert marked token/string/line to lower case.
  int   tx_int()              Convert numeric token to an integer value.
  int   tx_hex();             Convert a hex token to an integer value.
  char  tx_char();            returns current character in line.
  int   tx_skip_white();      Skip over blanks and tabs.
  int   tx_skip_field();      Finds white char then skip past them to graphic char.
*/

#include <ctype.h> 
#include <string.h>
#include <stdio.h>
#include <malloc.h>

#define LINE_SIZE 256

  static int rix;
  static char replace;

  static short skip_blank_line_mode = 0;
  static short skip_comment_mode = 0;
  static char comment_char = 0;
  static char line[LINE_SIZE];
  static int  lix;
  FILE *fp;

#ifdef TEST  
  
/*----------------------------------------------------------------------
 this file is named: text_util.c

This file contains some general purpose text handling routines to be
used for any purpose.

Rev 2-28-89 MED - Original module.

------------------------------------------------------------------------*/

/* ------------------------------------------------------------------- */

void tx_use_line(char* pnt)
{
  strncpy(line,pnt,LINE_SIZE); 
}

/* ------------------------------------------------------------------- */

char *tx_line_at()
{
  return(&line[0]);
}

/* ------------------------------------------------------------------- */

FILE *tx_file(char* file_name)         /* open file and insert pointer into fp */
{
  if (file_name == NULL) fp = stdin;
  else 
  {
    fp = fopen (file_name,"r");
  }
  return(fp);
}

/*----------------------------------------------------------------------*/

void tx_comment(char cc)               /* Set/reset 'skip_comment_mode'    */
{
  skip_comment_mode = (cc != 0);
  comment_char = cc;
}

/*----------------------------------------------------------------------*/
void
tx_blank_line(int mode)
{
  skip_blank_line_mode = mode;
}

/*----------------------------------------------------------------------*/
void
tx_skip_white()
{
  while ( isspace(line[lix]) ) lix++; 
}

/*----------------------------------------------------------------------*/

int tx_line()                   /* read next line into line           */
{
int eof_flag;

  replace = 0;
  do
  {
    lix = 0;
    eof_flag = (int)fgets(line,LINE_SIZE,fp);
    if (eof_flag == 0) 
    {
      line[0] = 0;
      return(0);
    }
    if (skip_comment_mode || skip_blank_line_mode) 
    {
      tx_skip_white();
      if (skip_comment_mode && line[lix] == comment_char) lix = 1;
      if (skip_blank_line_mode && line[lix] == '\n') lix = 1;
    }
  } while (lix == 1);
  if (eof_flag == 0) if(fp) fclose(fp);
  return(eof_flag);
}

/*----------------------------------------------------------------------*/

char *tx_save_line()
{
  int size;
  char *pnt;

  size = strlen(line)+1;
  pnt = (char *)malloc(size);
  strcpy(pnt,line);
  return(pnt);
}

/*----------------------------------------------------------------------*/

void
tx_print()
{
  if (replace != 0) line[rix] = replace;
  printf("%s",EV_NS(line));
  if (replace != 0) line[rix] = 0;
}

/*----------------------------------------------------------------------*/

void
tx_print_token()
{
  printf("Token: %s\n",EV_NS(&line[lix]));
}



/*----------------------------------------------------------------------*/

void tx_upper ()     /* convert  */
{
  int i;

  i = lix;
  while (line[i] != '\0') 
  {
    if (islower(line[i])) line[i] = toupper(line[i]);
    i++;
  }
}

/*----------------------------------------------------------------------*/

void tx_lower()     /* convert  */
{
  int i;

  i = lix;
  while (line[i] != '\0') 
  {
    if (isupper(line[i])) line[i] = tolower(line[i]);
    i++;
  }
}

/*----------------------------------------------------------------------*/

int tx_token_type()
{
  if (replace != 0)
  {
    if (isspace(replace) == 0) /* true if replace is non-white */
    {
      line[rix] = replace;
      lix = rix; 
    }
    else
    {
      lix = rix + 1;
    }
    replace = 0;
  }
  if (isspace(line[lix])) tx_skip_white();
  if (isalpha(line[lix])) return(1);
  if (isdigit(line[lix])) return(2);
  if (isgraph(line[lix])) return(3);
  if (line[lix] == '\n') line[lix] = 0;
  return(0); 
}

/*----------------------------------------------------------------------*/

char *tx_mark_symbol()
{
  int i;

  i = lix;
  while (isalnum(line[i]) || line[i] == '_' ) i++;
  replace = line[i];
  rix = i;
  line[i] = 0; 
  return(&line[lix]);
}

/*----------------------------------------------------------------------*/

char *tx_mark_string()
{
  int i;

  i = lix;
  while (isgraph(line[i])) i++;
  replace = line[i];
  rix = i;
  line[i] = 0; 
  return(&line[lix]);
}

/*----------------------------------------------------------------------*/

char *tx_mark_text(char c)
{
  int i;

  i = lix;
  while (line[i] != c) i++;
  replace = ' ';
  rix = i;
  line[i] = 0; 
  return(&line[lix]);
}

/*----------------------------------------------------------------------*/

void
tx_unmark()
{
/*  if (isspace(replace) == 0)   here */
  if (replace != 0)   
  {
    line[rix] = replace;
    replace = 0;
  }
}


/*----------------------------------------------------------------------*/

int tx_int()
{
  int value;

  sscanf(&line[lix],"%d",&value);
  lix += strspn(&line[lix],"0123456789");
  return(value);
}

/*----------------------------------------------------------------------*/

int tx_hex()
{
  int value;

  sscanf(&line[lix],"%x",&value);
  lix += strspn(&line[lix],"0123456789abcdefABCDEF");
  return(value);
}

/*----------------------------------------------------------------------*/

char tx_char()
{
  return(line[lix++]);
}

/*----------------------------------------------------------------------*/


char fn[] = { "testdata" };

main()
{
int eol,eof,value;
int i;
char c,*line,*line_at,*field;
FILE *fp;

  fp = fopen(fn,"w+");
  if( fp != NULL )
  {
  fprintf(fp,"! This is a comment. It is followed by a blank line\n");
  fprintf(fp,"\n");
  fprintf(fp,
   "Reg_1 aaa 3.5 ccc:3 ddd[11] #999 $fff 123 \"A note.\" ! A comment.\n");
  fprintf(fp,"Last line.\n");
  fclose(fp);
  }
  fp = fopen(fn,"r");

  eof = eol = 0;
  printf("\nStart of Program.\n\n");
  i = (int)tx_file (fn);
  if (i == 0) printf("ERROR. File %s could not be opened.\n",EV_NS(fn));
  tx_comment('!');
  tx_blank_line(1);

  tx_line(); /* Read a text line. Skips comment line and blank line. */
  line_at = tx_line_at();
  line = tx_save_line();

  tx_upper();
  printf("Upper case:");
  tx_print(); /* show upper case */
  tx_lower();
  printf("Lower case:%s",EV_NS(line_at));
  printf("Saved line:%s\n",EV_NS(line));

  while (eof == 0)
  {
    i = tx_token_type();
    switch (i)
    {
    case 0:
      printf("Type 0, End of Line\n");
      eol = 1; 
      break;   
    case 1:
      printf("Type 1, Alphabetic        ");
      field = (char *)tx_mark_symbol();
      printf("Field: %s  ",EV_NS(field));
      tx_print_token();
      break;   
    case 2:
      printf("Type 2, Numeric           ");
      field = (char *)tx_mark_string();
      printf("Field: %s  ",EV_NS(field));
      printf("Int value: %d\n",tx_int());
      tx_unmark();
      break;   
    case 3:
      printf("Type 3, Special Character ");
      c = tx_char();
      printf("       '%c'  ",c);
      switch (c)
      {
      case '#':
        value = tx_int();
        printf("Int value: %d\n",value);
        break;
      case '$':
        value = tx_hex();
        printf("Hex value: %x\n",value);
        break;
      case '"':
        tx_mark_text(c);
        tx_print_token();
        break;
      case '!':
        printf("Comment field.\n");
        eol = 1;
        break;
      default:
        printf("\n");
        break;
      }
      break;   
    default:
      printf("Program error.\n");
      break;
    }
    if (eol) break;
  }
  printf("\n");
  tx_use_line(fn);
  tx_print();
  printf ("\n\nEnd of Program.\n");
}
#endif
