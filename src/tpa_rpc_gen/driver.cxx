
#include <c_varieties.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <tr_typedefs.h>


EXTERN_FUNCTION( int yyparse, (void));
EXTERN_FUNCTION( void yyerror, (const char *));
extern int yylineno;

extern FILE *yyin, *wrapper_file, *handler_file, *header_file;

#define MAX_CHARS 40
char tester_type[MAX_CHARS];
char program_name[MAX_CHARS];

extern void init_files(FILE *h_file, FILE *w_file, FILE *z_file, char *wr_include, char *base_name);
extern void finish_files(FILE *h_file, FILE *w_file, FILE *z_file);
void check_file( FILE *x_file, char *file_name);


int main(int argc, char **argv)
{
	if (argc != 4)
		fprintf(stderr,"Usage: tpa_rpc_gen <infile> <outfile base> <TESTER>\n");
	else {
		char temp[MAX_CHARS];

                strcpy(program_name,argv[0]);
                strcpy(tester_type,argv[3]);		/* get tester type into array */
		if ((yyin = fopen(argv[1],"r")) == (FILE *) 0) {
			perror("fopen(argv[1]");
			exit(-1);
		}
                check_file(yyin,argv[1]);
		sprintf(temp,"%s_wr.cxx", EV_NS(argv[2]));
		if ((wrapper_file = fopen(temp,"w")) == (FILE *) 0) {
			perror("fopen(temp)");
			exit(-1);
		}
                check_file(wrapper_file,temp);
		sprintf(temp,"%s_hn.cxx", EV_NS(argv[2]));
		handler_file = fopen(temp,"w");
		if ((handler_file = fopen(temp,"w")) == (FILE *) 0) {
			perror("fopen(temp)");
			exit(-1);
		}
                check_file(handler_file,temp);
		sprintf(temp,"%s.hxx", EV_NS(argv[2]));
		header_file = fopen(temp,"w");
		if ((header_file = fopen(temp,"w")) == (FILE *) 0) {
			perror("fopen(temp)");
			exit(-1);
		}
                check_file(header_file,temp);
		init_files(handler_file,wrapper_file,header_file,
			argv[1],argv[2]);
		yyparse();
		finish_files(handler_file,wrapper_file,header_file);
		fclose(yyin);
		fclose(wrapper_file);
		fclose(handler_file);
		fclose(header_file);
	}
  return(0);
}

void
yyerror(const char *)
{
	fprintf(stderr,"Syntax error: line %d\n",yylineno);
}

void check_file( FILE *x_file, char *file_name)
{
	if (x_file == NULL) {		/* error opening file */
		fprintf(stderr,"Error opening file %s\n", EV_NS(file_name));
		exit(0);		/* exit program */
	}
}


EXTERN_FUNCTION( int tester_match , (char *tt_name[], int tt_count));

int tester_match (char *tt_name[], int tt_count)
{
  int y_size,tt_index;

  for (tt_index = 0; tt_index < tt_count; tt_index++) {

    if (strncmp(tt_name[tt_index],"ALL",3) == 0)	/* wildcard name */
      return(1);
    y_size = strlen(tester_type);
      if (strncmp(tester_type,tt_name[tt_index],y_size) == 0)	/* Match found */
        return(1);
  }
  return(0);				/* default not found */
}


/* a stub to satisfy enum_names.c */
#ifdef __cplusplus
extern "C" {
#endif
void ev_string_match(char *, char *) {};
#ifdef __cplusplus
}
#endif
