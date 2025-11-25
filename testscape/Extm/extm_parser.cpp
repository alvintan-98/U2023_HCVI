


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include "extm_parser.h"
#include "extm_opcodes.h"

#include "MSVSDefs.h"

static bool PRINTED;



static BOOL nop_flag = FALSE;
static BOOL var_flag = FALSE;
static BOOL nsf_flag = FALSE;


void ExtmParser::AddBranch ()
{
	EXTM_POINT * branch = new EXTM_POINT;
	
	branch->state = new EXTM_STATE;
	memcpy ( branch->state, current, sizeof (EXTM_STATE) );
	branch->next = NULL;

	if ( branches == NULL )
	{
		branches = branch;
		branch->prev = NULL;
	}
	else
	{
		lastbranch->next = branch;
		branch->prev = lastbranch;
	}

	lastbranch = branch;
}

void ExtmParser::FATAL(char * text)
{
	printf (text);
	exit (-1);
}

char * ExtmParser::GetType (unsigned short type)
{
  static char buffer[56] = "";

  if ( var_flag == TRUE )
  {
    switch ( type )
    {
    case EXTM_FLT:        strcpy (buffer, "FLT");         break;
    case EXTM_WD:         strcpy (buffer, "WD");          break;
    case EXTM_LWD:        strcpy (buffer, "LW");          break;
    case EXTM_DBL:        strcpy (buffer, "DBL");         break;
    case EXTM_INT:        strcpy (buffer, "INT");         break;
    case EXTM_LONG:       strcpy (buffer, "LONG");        break;
    case EXTM_STRING:     strcpy (buffer, "STRING");      break;
    case EXTM_BOOL:       strcpy (buffer, "BOOL");        break;
    case EXTM_SET:        strcpy (buffer, "SET");         break;
	case EXTM_INT_LWD_WD: strcpy (buffer, "INT_LW_WD");   break;
    case EXTM_INT_WD:     strcpy (buffer, "INT_WD");      break;
    case EXTM_WD_LWD:     strcpy (buffer, "WD_LW");       break;
    case EXTM_INT_FLT:    strcpy (buffer, "INT_FLT");     break;
    case EXTM_WD_FLT:     strcpy (buffer, "WD_FLT");      break;
    case EXTM_LWD_FLT:    strcpy (buffer, "LW_FLT");      break;
    case EXTM_SET_LIST:   strcpy (buffer, "SET_LIST");    break;
    default:              strcpy (buffer, "%%Unknown Type%%"); break;
    }
  }
  else
  {
	switch ( type )
	{
	case EXTM_FLT: strcpy (buffer,"float"); break;
	case EXTM_WD: strcpy (buffer, "word"); break;
	case EXTM_LWD: strcpy (buffer, "long"); break;
	case EXTM_DBL: strcpy (buffer, "double"); break;
	case EXTM_INT: strcpy (buffer, "integer"); break;
	case EXTM_LONG: strcpy (buffer, "long"); break;
	case EXTM_STRING: strcpy (buffer, "string"); break;
	case EXTM_BOOL: strcpy (buffer, "boolean"); break;
	case EXTM_SET: strcpy (buffer, "set"); break;
	case EXTM_INT_LWD_WD: strcpy (buffer, "integer/long/word"); break;
	case EXTM_INT_WD: strcpy (buffer, "integer/word"); break;
	case EXTM_WD_LWD: strcpy (buffer, "word/long"); break;
	case EXTM_INT_FLT: strcpy (buffer, "integer/float"); break;
	case EXTM_WD_FLT: strcpy (buffer, "word/float"); break;
	case EXTM_LWD_FLT: strcpy (buffer, "long/float"); break;
	case EXTM_SET_LIST: strcpy (buffer, "set/list"); break;
	default:  strcpy (buffer, "%%Unknown Type%%"); break;
	}
  }
  return (buffer);
}

void ExtmParser::GetNextBranch()
{
	EXTM_POINT * branch;

	if ( lastbranch == NULL )
	{
		DONE = true;
	}
	else
	{
		memcpy ( current, lastbranch->state, sizeof (EXTM_STATE) );
		branch = lastbranch;
		lastbranch = lastbranch->prev;
		if ( lastbranch != NULL )
			lastbranch->next = NULL;
		else
			branches = NULL;

		delete branch->state;
		delete branch;

		

		SYNTAX_PACKET packet;
		char ttext[256];

		packet = syntax[current->position];

		current->position = packet.end_op;

		packet = syntax[current->position];

		switch ( packet.opcode )
		{
			case EXTMOP_ELSEIF_FOUNDID:
				AddBranch ();
				strcat (current->parsed, packet.text);
				strcat (current->parsed, " ");
				current->position = packet.next_op;
				break;

			case EXTMOP_ELSEIF_FOUND:
				AddBranch ();

				switch (packet.value1)
				{
					case EXTM_TOK_PLUS:
						strcpy (ttext, "+ ");
						break;

					case EXTM_TOK_MINUS:
						strcpy (ttext, "- ");
						break;

					case EXTM_TOK_COMMA:
						strcpy (ttext, ", ");
						break;

					case EXTM_TOK_EOL:
						strcpy (ttext, "-- ");
						break;

					default:
						strcpy (ttext, "%%Unknown Token%% ");
						break;
				}

				strcat (current->parsed, ttext);
				current->position = packet.next_op;
				break;

			case EXTMOP_ELSE:
				current->position = packet.next_op;
				break;

			case EXTMOP_ELSEIF_VAR:
				if ( current->value[packet.value1] == packet.value2 )
					current->position = packet.next_op;
				else
					current->position = packet.end_op;
				break;

			case EXTMOP_ELSEIF_TMID:
				if ( idtab->extm_tm_id == packet.value1 )
					current->position = packet.next_op;
				else
					current->position = packet.end_op;
				break;

			case EXTMOP_ELSEIF_TYPE:
				AddBranch ();
				strcat (current->parsed, "%%LastType:");
				strcat (current->parsed, GetType (packet.value1));
				strcat (current->parsed, "%% ");
				current->position = packet.next_op;
				break;

			case EXTMOP_ELSEIF_FOUNDID2:
				AddBranch ();

				if ( var_flag == TRUE )
				{
				  if ( strlen (packet.text) > strlen (packet.text2) )
				    strcat (current->parsed, packet.text);
				  else
				    strcat (current->parsed, packet.text2);

				  strcat (current->parsed, " ");
				}
				else
				{
				  strcat (current->parsed, "[");
				  strcat (current->parsed, packet.text);
				  strcat (current->parsed, "/");
				  strcat (current->parsed, packet.text2);
				  strcat (current->parsed, "] ");
				}

				current->position = packet.next_op;
				break;
		}
	}
}

void ExtmParser::PrintBranch ()
{
  if ( nop_flag == TRUE )
    fprintf ( output, "%s\n", current->parsed );
  else
    fprintf ( output, "(%d) %s\n", current->opcode, current->parsed );

  PRINTED = true;
}

void ExtmParser::ParseNext ()
{
	SYNTAX_PACKET packet;
	char ttext[256];

	packet = syntax[current->position];

	switch ( packet.opcode )
	{
		case EXTMOP_NOP:
			current->position = packet.next_op;
			break;

		case EXTMOP_IF_FOUNDID:
			AddBranch ();
			strcat (current->parsed, packet.text);
			strcat (current->parsed, " ");
			current->position = packet.next_op;
			break;

		case EXTMOP_IF_FOUND:
			AddBranch ();

			switch (packet.value1)
			{
				case EXTM_TOK_PLUS:
					strcpy (ttext, "+ ");
					break;

				case EXTM_TOK_MINUS:
					strcpy (ttext, "- ");
					break;

				case EXTM_TOK_COMMA:
					strcpy (ttext, ", ");
					break;

				case EXTM_TOK_EOL:
					strcpy (ttext, "-- ");
					break;

				default:
					strcpy (ttext, "%Unknown Token% ");
					break;
			}

			strcat (current->parsed, ttext);
			current->position = packet.next_op;
			break;
	
		case EXTMOP_ELSEIF_FOUNDID:
		case EXTMOP_ELSEIF_FOUND:
		case EXTMOP_ELSE:
		case EXTMOP_ELSEIF_VAR:
		case EXTMOP_ELSEIF_TYPE:
		case EXTMOP_ELSEIF_FOUNDID2:
			current->position = packet.end_op;		// To be parsed as an alternate branch
			break;

		case EXTMOP_IF_VAR:
			if ( current->value[packet.value1] == packet.value2 )
				current->position = packet.next_op;
			else
			{
				current->position = packet.end_op;

				packet = syntax[current->position];

				switch ( packet.opcode )
				{
					case EXTMOP_ELSEIF_FOUNDID:
						AddBranch ();
						strcat (current->parsed, packet.text);
						strcat (current->parsed, " ");
						current->position = packet.next_op;
						break;

					case EXTMOP_ELSEIF_FOUND:
						AddBranch ();

						switch (packet.value1)
						{
							case EXTM_TOK_PLUS:
								strcpy (ttext, "+ ");
								break;

							case EXTM_TOK_MINUS:
								strcpy (ttext, "- ");
								break;

							case EXTM_TOK_COMMA:
								strcpy (ttext, ", ");
								break;

							case EXTM_TOK_EOL:
								strcpy (ttext, "-- ");
								break;

							default:
								strcpy (ttext, "%Unknown Token% ");
								break;
						}

						strcat (current->parsed, ttext);
						current->position = packet.next_op;
						break;

					case EXTMOP_ELSE:
						current->position = packet.next_op;
						break;

					case EXTMOP_ELSEIF_VAR:
						if ( current->value[packet.value1] == packet.value2 )
							current->position = packet.next_op;
						else
							current->position = packet.end_op;
						break;

					case EXTMOP_ELSEIF_TMID:
						if ( idtab->extm_tm_id == packet.value1 )
							current->position = packet.next_op;
						else
							current->position = packet.end_op;
						break;

					case EXTMOP_ELSEIF_TYPE:
						AddBranch ();
						strcat (current->parsed, "%%LastType:");
						strcat (current->parsed, GetType (packet.value1));
						strcat (current->parsed, "%% ");
						current->position = packet.next_op;
						break;

					case EXTMOP_ELSEIF_FOUNDID2:
						AddBranch ();

						if ( var_flag == TRUE )
						{
						  if ( strlen (packet.text) > strlen (packet.text2) )
						    strcat (current->parsed, packet.text);
						  else
						    strcat (current->parsed, packet.text2);

						  strcat (current->parsed, " ");
						}
						else
						{
						  strcat (current->parsed, "[");
						  strcat (current->parsed, packet.text);
						  strcat (current->parsed, "/");
						  strcat (current->parsed, packet.text2);
						  strcat (current->parsed, "] ");
						}

						current->position = packet.next_op;
						break;
				}
			}

			break;

	    case EXTMOP_ELSEIF_TMID:
		        if ( idtab->extm_tm_id == packet.value1 )
			  current->position = packet.next_op;
			else
			  current->position = packet.end_op;
			break;

		case EXTMOP_IF_TMID:
			if ( idtab->extm_tm_id == packet.value1 )
				current->position = packet.next_op;
			else
				current->position = packet.end_op;
			break;

		case EXTMOP_NEEDID:
			strcat (current->parsed, packet.text);
			strcat (current->parsed, " ");
			current->position = packet.next_op;
			break;
				
		case EXTMOP_NEED:
			switch (packet.value1)
			{
				case EXTM_TOK_PLUS:
					strcpy (ttext, "+ ");
					break;

				case EXTM_TOK_MINUS:
					strcpy (ttext, "- ");
					break;

				case EXTM_TOK_COMMA:
					strcpy (ttext, ", ");
					break;

				default:
					strcpy (ttext, "%%Unknown Token%% ");
					break;
			}

			strcat (current->parsed, ttext);
			current->position = packet.next_op;
			break;
	

		case EXTMOP_GETCHANS1:
		case EXTMOP_GETCHANS2:
		        if ( var_flag == TRUE )
			  strcat (current->parsed, "CHANNEL ");
			else
			  strcat (current->parsed, "<channel-list> ");

			current->position = packet.next_op;
			break;

		case EXTMOP_GETPINS1:
		case EXTMOP_GETPINS2:
		        if ( var_flag == TRUE )
			  strcat (current->parsed, "PIN ");
			else
			  strcat (current->parsed, "<pin-list> ");

			current->position = packet.next_op;
			break;

		case EXTMOP_OPCODE:
			current->opcode = packet.value1;
			current->position = packet.next_op;
			break;

		case EXTMOP_FLAGS:
		case EXTMOP_FLAGS_OR:
			current->position = packet.next_op;
			break;

		case EXTMOP_VAR:
			current->value[packet.value1] = packet.value2;
			current->position = packet.next_op;
			break;

		case EXTMOP_VAR_OR:
			current->value[packet.value1] |= packet.value2;
			current->position = packet.next_op;
			break;

		case EXTMOP_ERROR:
			GetNextBranch();
			break;

		case EXTMOP_GETFLOAT:
		        if ( var_flag == TRUE )
			  strcat (current->parsed, "FLTVar ");
			else
			  strcat (current->parsed, "<float> ");

			current->position = packet.next_op;
			break;

		case EXTMOP_GETWORD:
		        if ( var_flag == TRUE )
			  strcat (current->parsed, "WDVar ");
			else
			  strcat (current->parsed, "<word> ");
			current->position = packet.next_op;
			break;

		case EXTMOP_READFLOAT:
		        if ( var_flag == TRUE )
			  strcat (current->parsed, "FLTVar ");
			else
			  strcat (current->parsed, "<<float>> ");

			current->position = packet.next_op;
			break;

		case EXTMOP_READWORD:
		        if ( var_flag == TRUE )
			  strcat (current->parsed, "WDVar ");
			else
			  strcat (current->parsed, "<<word>> ");

			current->position = packet.next_op;
			break;

		case EXTMOP_MEAS:
			FATAL ("Unknown opcode encountered %%EXTMOP_MEAS%%");
			break;

		case EXTMOP_GETARRAY:
		        if ( var_flag == TRUE )
			{
			  strcat (current->parsed, GetType (packet.value1));
			  strcat (current->parsed, "Arr ");
			}
			else
			{
			  strcat (current->parsed, "<");
			  strcat (current->parsed, GetType (packet.value1));
			  strcat (current->parsed, "-array> ");
			}

			current->position = packet.next_op;
			break;

		case EXTMOP_GETSCALAR:
		        if ( var_flag == TRUE )
			{
			  strcat (current->parsed, GetType (packet.value1));
			  strcat (current->parsed, "Var ");
			}
			else
			{
			  strcat (current->parsed, "<");
			  strcat (current->parsed, GetType (packet.value1));
			  strcat (current->parsed, "> ");
			}

			current->position = packet.next_op;
			break;

		case EXTMOP_READSCALAR:
		        if ( var_flag == TRUE )
			{
			  strcat (current->parsed, GetType (packet.value1));
			  strcat (current->parsed, "Var ");
			}
			else
			{
			  strcat (current->parsed, "<<");
			  strcat (current->parsed, GetType (packet.value1));
			  strcat (current->parsed, ">> ");
			}

			current->position = packet.next_op;
			break;

		case EXTMOP_READARRAY:
		        if ( var_flag == TRUE )
			{
			  strcat (current->parsed, GetType (packet.value1));
			  strcat (current->parsed, "Arr ");
			}
			else
			{
			  strcat (current->parsed, "<<");
			  strcat (current->parsed, GetType (packet.value1));
			  strcat (current->parsed, "-array>> ");
			}

			current->position = packet.next_op;
			break;

		case EXTMOP_IF_TYPE:
			AddBranch ();
			strcat (current->parsed, "%%LastType:");
			strcat (current->parsed, GetType (packet.value1));
			strcat (current->parsed, "%% ");
			current->position = packet.next_op;
			break;

		case EXTMOP_GETSET:
		        if ( var_flag == TRUE )
			  strcat (current->parsed, "SET ");
			else
			  strcat (current->parsed, "<set> ");
			current->position = packet.next_op;
			break;

		case EXTMOP_IF_FOUNDID2:
			AddBranch ();

			if ( var_flag == TRUE )
			{
			  if ( strlen (packet.text) > strlen (packet.text2) )
			    strcat (current->parsed, packet.text);
			  else
			    strcat (current->parsed, packet.text2);

			  strcat (current->parsed, " ");
			}
			else
			{
			  strcat (current->parsed, "[");
			  strcat (current->parsed, packet.text);
			  strcat (current->parsed, "/");
			  strcat (current->parsed, packet.text2);
			  strcat (current->parsed, "] ");
			}

			current->position = packet.next_op;
			break;

		case EXTMOP_NEEDID2:
		        if ( var_flag == TRUE )
			{
			  if ( strlen (packet.text) > strlen (packet.text2) )
			    strcat (current->parsed, packet.text);
			  else
			    strcat (current->parsed, packet.text2);

			  strcat (current->parsed, " ");
			}
			else
			{
			  strcat (current->parsed, "[");
			  strcat (current->parsed, packet.text);
			  strcat (current->parsed, "/");
			  strcat (current->parsed, packet.text2);
			  strcat (current->parsed, "] ");
			}

			current->position = packet.next_op;
			break;

		case EXTMOP_ADDFLAG_VAR:
		case EXTMOP_ADDFLAG_CONST:
		case EXTMOP_ADDWORD_CONST:
			current->position = packet.next_op;
			break;

		case EXTMOP_VAR_AND:
			current->value[packet.value1] &= packet.value2;
			current->position = packet.next_op;
			break;

		case EXTMOP_VAR_EQ_VAR:
			current->value[packet.value1] = current->value[packet.value2];
			current->position = packet.next_op;
			break;

		case EXTMOP_END:
			if ( current->opcode )
				PrintBranch();

			GetNextBranch();
			break;
	}

}

void ExtmParser::ParseTable (EXTM_SYNTAX * table, char * tablename, EXTM_TAB * tmid, FILE * file)
{
	output = file;
	idtab = tmid;
	syntax = table;
	branches = NULL;
	lastbranch = NULL;
	current->opcode = 0;
	strcpy (current->parsed, tablename);

	// wait requires "for" afterwards.

	if ( ! strcmp (tablename, "wait") )
	  strcat (current->parsed, " for");

	strcat (current->parsed, " ");
	strcat (current->parsed, tmid->name);
	strcat (current->parsed, " ");
	current->position = 0;
	for (int i = 0; i < 10; i++)
		current->value[i] = 0;
	DONE = false;
	PRINTED = false;

	while (!DONE)
		ParseNext();
}

ExtmParser::ExtmParser () 
{
  idtab = NULL;
  syntax = NULL;
  branches = NULL;
  lastbranch = NULL;
  current = new EXTM_STATE;
  memset (current, 0, sizeof (EXTM_STATE) );
  output = NULL;
  DONE = true;
}

ExtmParser::~ExtmParser ()
{
  DONE = true;
  delete current;
}

static char table_names[][20]=
{
	"abort",
	"add",
	"begin",
	"clear",
	"clock",
	"close",
	"compile",
	"connect",
	"create",
	"define",
	"disable",
	"discard",
	"disconnect",
	"downgrade",
	"dump",
	"enable",
	"end",
	"gate",
	"generate",
	"get",
	"initialize",
	"interrupt",
	"listen",
	"load",
	"lock",
	"mask",
	"measure",
	"move",
	"network",
	"null",
	"open",
	"pass",
	"poll",
	"prepare",
	"prescale",
	"pulse",
	"put",
	"read",
	"reset",
	"select",
	"send",
	"set",
	"start",
	"stop",
	"store",
	"talk",
	"unload",
	"unmask",
	"upgrade",
	"wait",
	"execute",
	""
};

typedef FILE * FILEp;

main (int argc, char * argv[])
{
  ExtmParser parser;
  EXTM_TAB * tmids;
  int * extmtabsize;
  void * handle;
  int tmid, table;
  EXTM_SYNTAX * syntax_table;
  FILEp fout[10];
  char table_name[56];
  char file_name[126];
  int argn;
  
  if ( argc == 1 )
  {
    printf ("Usage: cdlparser [switches] syntax_filename\n");
    printf ("       Switches: -nop  - Suppress printing of opcode at the beggining of the line.\n");
    printf ("                 -var  - Insert data as variables rather then notations.\n");
    printf ("                 -nsf  - Keep all syntax for TMID in one file.\n");
    exit (1);
  }
  else
  {
    argn = 1;
    
    while ( (argn < argc) && (argv[argn][0] == '-') )
    {
      if ( strcmp (argv[argn], "-nop") == 0 )
      {
	nop_flag = TRUE;
      }
      else if ( strcmp (argv[argn], "-var") == 0 )
      {
	var_flag = TRUE;
      }
      else if ( strcmp (argv[argn], "-nsf") == 0 )
      {
	nsf_flag = TRUE;
      }
      else
      {
	printf ("Usage: cdlparser [switches] syntax_filename\n");
	printf ("       Switches: -nop  - Suppress printing of opcode at the beggining of the line.\n");
	printf ("                 -var  - Insert data as variables rather then notations.\n");
	printf ("                 -nsf  - Keep all syntax for TMID in one file.\n");
	exit (1);
      }

      argn ++;
    }

    if ( argn == argc )
    {
      printf ("Usage: cdlparser [switches] syntax_filename\n");
      printf ("       Switches: -nop  - Suppress printing of opcode at the beggining of the line.\n");
      printf ("                 -var  - Insert data as variables rather then notations.\n");
      printf ("                 -nsf  - Keep all syntax for TMID in one file.\n");
      exit (1);
    }

    if ( ( handle = dlopen (argv[argn], RTLD_NOW) ) == NULL )
    {
      printf ("Unable to open syntax file: no such file or file is not a library.\n");
      exit (1);
    }

    if ( ( tmids = (EXTM_TAB *) dlsym ( handle, "extm_tab" ) ) == NULL )
    {
      printf ("Unable to load \"extm_tab\" structure: file is not a valid syntax library.\n");
      dlclose ( handle );
      exit (1);
    }

    if ( ( extmtabsize = (int *) dlsym ( handle, "extm_tab_size" ) ) == NULL )
    {
      printf ("Unable to load \"extm_tab_size\" entry: file is not a valid syntax library.\n");
      dlclose ( handle );
      exit (1);
    }
		
    for( tmid = 0; tmid < extmtabsize[0]; tmid++)
    {
      fout[tmid] = NULL;
    }

    for ( table = 0; table_names[table][0] != '\0'; table ++ )
    {
      strcpy (table_name, "extm_");
      strcat (table_name, table_names[table]); 
      
      if ( ( syntax_table = (EXTM_SYNTAX *) dlsym ( handle, table_name ) ) == NULL )
      {
	printf ("No entry found for \"%s\": skipping...\n", table_name);
	continue;
      }

      printf ("Processing table \"%s\"...", table_name);

      for ( tmid = 0; tmid < extmtabsize[0]; tmid++)
      {
	if ( nsf_flag == TRUE )
	{
	  if ( fout[tmid] == NULL )
	  {
	    strcpy (file_name, "extm_" );
	    strcat (file_name, tmids[tmid].name );
	    strcat (file_name, ".syn" );
	    
	    if ( ( fout[tmid] = fopen ( file_name, "w" ) ) == NULL )
	    {
	      printf ("\nUnable to open output file \"%s\".\n", file_name );
	      dlclose ( handle );
	      exit (1);
	    }
	  }

	  parser.ParseTable ( syntax_table, table_names[table], &(tmids[tmid]), fout[tmid] );
	}
	else
	{
	  strcpy (file_name, "extm_" );
	  strcat (file_name, tmids[tmid].name );
	  strcat (file_name, "_" );
	  strcat (file_name, table_names[table] );
	  strcat (file_name, ".syn" );
	  
	  if ( ( fout[0] = fopen ( file_name, "w" ) ) == NULL )
	  {
	    printf ("\nUnable to open output file \"%s\".\n", file_name );
	    dlclose ( handle );
	    exit (1);
	  }

	  parser.ParseTable ( syntax_table, table_names[table], &(tmids[tmid]), fout[0] );
	  fclose ( fout[0] );

	  if ( !PRINTED )
	  {
	    char buffer[128];
	    
	    sprintf ( buffer, "rm -f %s", file_name );
	    system (buffer);
	  }
	}
      }
      printf (" Done.\n");
    }
  }

  for( tmid = 0; tmid < extmtabsize[0]; tmid++)
  {
    if ( fout[tmid] != NULL )
      fclose ( fout[tmid] );
  }

  dlclose ( handle );
  return 0;
}


