/***************************************************************************
        Copyright (C) LTX Corporation 1999. All rights reserved.

        Module: common_include_gen.cxx

        Created: Dinesh Kumar, December  09, 2004

	Function: Generates the VX6 and FX1 common register file.
	
	History:
 **************************************************************************/
#include <mtplib/ev_iostream.hxx>
#include <stdio.h>
#include <string.h>
#include <tr_typedefs.h>

/* This program to generate common register used in both tester VX6 and FX1 */

int gen_common_reg_file()
{
  	char input_line1[200 /* arbitrary */ ];	/* line read from file */
   	char input_line2[200];
	boolean text = FALSE;
	char file_name1[PATH_MAX+1]; 
	char file_name2[PATH_MAX+1];
	FILE *of1, *of2, *of3;
	strcpy(file_name1,"/vobs/src/rdbu/local/include/VX6_register_names.h");
	strcpy(file_name2,"/vobs/src/rdbu/local/include/FX1_register_names.h");
	const char *file_name3 = "VX6_STAGE3_register_names.h";
	of1 = fopen (file_name1, "r");
	of2 = fopen (file_name2, "r");
	of3 = fopen (file_name3, "w");
	
	if (of1 == NULL) {
	  printf ("Can't open %s for reading!\n", file_name1);
	  return 0;
    
	}
	if (of2 == NULL) {
	  printf ("Can't open %s for reading!\n", file_name2);
	  return 0;
    
	}
	if (of3 == NULL) {
	  printf ("Can't open %s for reading!\n", file_name3);
	  return 0;
    
	}

	while (fgets (input_line1, sizeof (input_line1), of1) != NULL) 	/* Read each line */
	{
	  int char_index = 0;
	  for (char_index = 0; input_line1[char_index]; char_index++)
	  {	/* Blank out comments (if any) */
	    if (input_line1[char_index] == '#')
	      break;
	
	    /* get past white space */

	    while ((input_line1[char_index] == ' ') || (input_line1[char_index] == '\t'))
	      char_index++;
	    if ((input_line1[char_index] == '\0') || (input_line1[char_index] == '\n'))
	      continue;/* blank line */
	  }

	  fgets(input_line2,sizeof (input_line2),of2);
	  for (char_index = 0; input_line2[char_index]; char_index++)
	  {	/* Blank out comments (if any) */
	    if (input_line2[char_index] == '#')
	      break;
	    while ((input_line2[char_index] == ' ') || (input_line2[char_index] == '\t'))
	      char_index++;
	    if ((input_line2[char_index] == '\0') || (input_line2[char_index] == '\n'))
	      continue;/* blank line */
	  }
	  char_index = 0;
	  if(input_line1[char_index] != '#') {
	  
	    if(strcmp(input_line1,input_line2) == 0){
	      
	      fprintf(of3,"%s",input_line1);
	     
	        if(strncmp(input_line1,"   FIRST_REG",9) == 0)
		  text = TRUE;
		if(strncmp(input_line1,"   LAST_REG",8) == 0)
		  text = FALSE;
	    }
	    else{
	      
	      if(text)
	      {
		
		if(strcmp(input_line1,input_line2) < 0)
		  fprintf(of3,"%s",input_line2);
		if(strcmp(input_line1,input_line2) > 0)
		  fprintf(of3,"%s",input_line1);
	      }
	    }
	  }
	
	  else
	    fprintf(of3,"%s",input_line1);
 
  
	}
fclose(of1);
fclose(of2);
fclose(of3);
return 0;
}
