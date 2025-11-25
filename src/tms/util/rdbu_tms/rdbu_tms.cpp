//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Main loop and code for the TMS version of the register
//    database.
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include <stdio.h>

#include "rdbu_tms.hxx"

// Maximum size of line buffer (maximum characters on a line)
#define BUF_SIZE 1024

// Program Details
#define VERSION "1.0"
#define AUTHOR  "Eric von Bayer"
#define PROGRAM "rdbu_tms"
#ifdef LOCAL_DATE
#define ID      PROGRAM " version " VERSION ", LTX, All Rights Reserved.  (" LOCAL_DATE ")"
#else
#define ID      PROGRAM ", version " VERSION ", LTX, All Rights Reserved."
#endif

// String Array of all of the valid fields
StringArray all_fields = String(ALL_FIELDS).explode(',');
StringArray args;

int main(int argc, char *argv[]) {
	FILE *data_file = NULL;
	char buf[BUF_SIZE] = "";
	String this_line, field, value;
	int iter = 0;
	StringArray line_exp;

	for(iter = 1; iter<argc; iter++) {
		if( argv[iter][0] == '-' ) {
			if( argv[iter][1] == 'v' ) {
				printf( ID "\n" );
			} else {
				printf("Error: Invalid switch \"%s\".\n", &argv[iter][1]);
                return 5;
			}
			return 0;
		} else {
			args += argv[iter];
		}
	}

	// Make sure we have an argument
	if( args.length() == 0 ) {
		printf("Error: No input file(s) specified.\n");
		return 5;
	}
	
	for(iter=0;iter<args.length();iter++) {
		Board my_board;
		int file_line = 0;
		int st_line = 1;
		int error_value = 0;
		String file_name = args[iter];
	
		printf("Reading %s...\n", (const char*) args[iter]);
		
		// Try to open the data file
		if( ! ( data_file = fopen( (const char*) args[iter], "r" ) ) ) {
			printf("Error: Could not open input file \"%s\".\n", (const char*) args[iter] );
			return 5;
		}
	
		while( ! feof(data_file) ) {
			if( !fgets(buf, BUF_SIZE, data_file) ) {
				if( ferror(data_file) ) {
					printf("Error encountered in \"%s\"!!!\n", (const char*) args[iter] );
					return 5;
				}
				break;
			}
			
			file_line++;
			this_line = buf;
			line_exp = this_line.split(':');
		        const char* _EOF = "EOF";
			if( line_exp.length() == 2 && all_fields.member(line_exp[0]) != -1 ) {
				if( field == _EOF ) {
					break;
				}
	
				// Do the field/value stuffing
				if( field.length() ) {
					value = value.trim( TrimTail );
					value = value.trim( TrimFlag( TrimHead | DontTrimNewlines ) );
					int rval = my_board.parse(field, value, file_name, st_line); 
					
					// Compute a cumulative error_value
					if( error_value <= 0 || rval >= 0 ) {
						if( error_value < 0 && rval > 0 )
							error_value = 0;
		
						if( error_value <= 0 && rval < 0 ) {
							error_value = -( (-error_value) | (-rval) );
						} else {
							error_value |= rval;
						}
					}
				}
					
				field = ( line_exp[0].trim() ).upper_case();;
				value = line_exp[1];
				st_line = file_line;
			} else {
				value += this_line;
			}
		}
	
		// Close the data file
		fclose( data_file );

		if( my_board.Name().length() == 0 ) {
			printf("Error: Unnamed board!  Skipping code generation.\n");
		} else if( error_value > 0 ) {
			printf("Errors, skipping code generation for %s...\n", (const char*) my_board.Name() );
		} else { 
			printf("%s %s...\n", 
				( error_value < 0 ? "Warnings, generating code for" : "Generating code for" ),
				(const char*) my_board.Name() );
			my_board.Output( OM_CODE );
		}
	}

	printf("Done\n");
	return 0;
}




