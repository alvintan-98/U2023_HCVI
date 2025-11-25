// testapp.cpp : Defines the entry point for the console application.
//
// **************************************************************************
// -------- Fusion dp pattern to Fusion CX ddp pattern converter --------
// Program:	testapp.cpp
// 
// Rev	Date		ENG	COMMENT
// 1	08/29/01	JC (StepTech,Inc.)	Initial Release
// 1.2	10/15/01	JC (StepTech,Inc.)	Add op-code parsing; ret->rtn, rpt->rep
// ----------------------------------------------------------------------

#include "stdafx.h"
#include <stdio.h>
#include <string.h>

#define PAD_SIZE 24

char	program[]  = {"dp_convert"};
char	revision[] = {"1.3 May 09, 2002"};

int delete_tails (char *inStr)
{
	int len, i;
	char tmpStr[255];

	
	len = strlen(inStr);

	if (/*len <1 || */ len > 254) 
		return -1;

	strcpy(tmpStr, inStr);

	for (i=len-1; i>=0; i--)	// delete trailing whitespace
	{
		if (tmpStr[i] == 10 || tmpStr[i] == 32 || tmpStr[i] == 9)	// 	LF, SPACE, TAB
			tmpStr[i] = NULL; 
		else
			i = 0;
	}

	strcpy(inStr, tmpStr);

	return 0;
}



int delete_leads (char *inStr)
{
	int len, i;
	char tmpStr[255], tmpStr2[255];

	
	len = strlen(inStr);

	if (/*len <1 || */ len > 254) 
		return -1;

	strcpy(tmpStr, inStr);
	strcpy(tmpStr2, tmpStr);

	for (i=0; i<len; i++)	// delete leading whitespace
	{
		if (tmpStr[i] == 10 || tmpStr[i] == 32 || tmpStr[i] == 9)	// 	LF, SPACE, TAB
			strcpy(tmpStr2, tmpStr + i + 1);
		else
			i = len;
	}

	strcpy(inStr, tmpStr2);

	return 0;
}


int padstr (char *inStr, unsigned int width)
{
	while (strlen(inStr) < width ) 
		strcat(inStr, " ");

	return 0;
}




int lowerCase (char *inStr)
{
	int len, i;
	char tmpStr[255];

	
	len = strlen(inStr);

	if (len <1 || len > 254) 
		return -1;

	strcpy(tmpStr, inStr);

	for (i=0; i<len-1; i++)
	{
		if (tmpStr[i] > 64 && tmpStr[i] < 91)	// 	upper case char
			tmpStr[i] += 32; 
	}

	strcpy(inStr, tmpStr);

	return 0;
}


int ch_sub (char *inStr, char old_ch, char new_ch)
{
	int len, i;
	char tmpStr[255], tmpStr2[255];

	
	len = strlen(inStr);

	if (len > 254) 
		return -1;

	strcpy(tmpStr, inStr);
	strcpy(tmpStr2, inStr);

	for (i=0; i<len; i++)	// replace charcter(s)
	{
		if (tmpStr[i] == old_ch)
			tmpStr2[i] = new_ch;
	}

	strcpy(inStr, tmpStr2);

	return 0;
}


int strpack (char *inStr)
{
	int len, i, j;
	char tmpStr[255], tmpStr2[255];

	
	len = strlen(inStr);

	if (len > 254) 
		return -1;

	strcpy(tmpStr, inStr);
	tmpStr2[0] = NULL;

	tmpStr2[0] = tmpStr[0];

	for (i=1, j=1; i<len; i++)	// replace charcter(s)
	{
		if (tmpStr[i] == 32  && tmpStr[i-1] == 32)
		{
		}
		else
		{
			tmpStr2[j+1] = NULL;
			tmpStr2[j] = tmpStr[i];
			j++;
		}
	}

	strcpy(inStr, tmpStr2);

	return 0;
}


void prgm_help (void)
{
	printf("usage: [-h] [-v] %s infile [outfile]\n", program);
	printf("       [-h] [-v] %s infile .\n", program);
	printf("version %s \n\n", revision);
}



int main(int argc, char* argv[])
{
	char 		inLine[255];
	char 		outLine[255];
	FILE 		*fil;
	FILE 		*fnum;

	char	workStr[255], tmpStr[255];
	char	inStr[255], outStr[255];
	char	comment[255];
	char	label[255];
	char	opcode[81];
	char	pattern[81];
	char	keyword[81];
	int		i, j, len, myconnector=0;
	char	*str_ptr;
	char	done = false, anykey = false, pattern_found = false;
	char	*key_pattern_module, *key_use_dp, *key_define, *key_dp_pattern, 
		    *key_dp_export, *key_dp_control_pattern, 
			*key_end_dp_control_pattern, *key_end_dp_pattern;
	char	inFile[81], outFile[81];
	unsigned int	linesProcessed = 0;
	char	ch;

	// rev 1.2 additions
	char	anyOpcode = false;
	char	*opcode_ret, *opcode_rpt, *opcode_flag;
	char	notesStr[255];
	char	program[]  = {"dp_convert"};
	char	revision[] = {"1.2 Oct 15, 2001"};
	unsigned int	flagCount = 0;

	comment[0]	= 0;	// set pointer to NULL
	label[0]	= 0;
	opcode[0]	= 0;
	pattern[0]	= 0;
	keyword[0]	= 0;
	inLine[0]	= 0;
	outLine[0]	= 0;
	inStr[0]	= 0;
	outStr[0]	= 0;
	notesStr[0]	= 0;

	// handle the arguments
	if (argv[1])								// input filename passed in
	{

		if (  strstr("-h", argv[1]) || strstr("-v", argv[1])   )
		{
			prgm_help();
			return -1;
		}
		strcpy(inFile, argv[1]);
		if (argv[2])
		{
			strcpy(outFile, argv[2]);			// output filename passed in
			if ( strcmp(".", outFile) == 0) 
				sprintf(outFile,"%s.ds", inFile);
		}
		else 									
			sprintf(outFile,"%s.ds", inFile);	// otherwise use same name as input file
	}
	else
	{
		prgm_help();
		return -1;
	}

		

// get the files opened
	if ((fil=fopen(inFile,"r")) == NULL)
	{
		printf("Unable to open file '%s' for reading.\n", inFile);
		prgm_help();
		return -1;
	}
	
	if((fnum = fopen(outFile,"w")) == NULL)
	{
		printf("Unable to open file '%s' for writing.\n", outFile);
		prgm_help();
		return -1;
	}


	rewind(fil);

// write an example header
	fprintf(fnum,"; ---------------- Header Section --------------------------\n");
	fprintf(fnum,";       Module          : my_ddp_pattern_module             \n");
	fprintf(fnum,";       Program         :                                   \n");
	fprintf(fnum,";       Device Type     : DDP syntax debug                  \n");
	fprintf(fnum,";       Description     : Dynamic Digital Pattern File      \n");
	fprintf(fnum,"; ----------------------------------------------------------\n");
	fprintf(fnum,"\n");
	fprintf(fnum,";.chmap    spi      = {3,4,2,5}    ;<name>={<ChannelList>} ;1 to 16 maps\n");
	fprintf(fnum,";.chmap    all_pins = {8..1}       ;<name>={<ChannelList>}\n");
	fprintf(fnum,"\n");
	fprintf(fnum,";.tset TSET1       ;<TsetName> ;16 maximum timing sets, TSET1 is default\n");
	fprintf(fnum,";.tset TSET2\n");
	fprintf(fnum,"\n");
	fprintf(fnum,";.extern label_1\n");
	fprintf(fnum,";.extern label_2\n");
	fprintf(fnum,";.extern label_3\n");
	fprintf(fnum,"\n");
	fprintf(fnum,";.pattern my_pattern  ;<PatterName>\n");
	fprintf(fnum,";         spi         ;<ChannelMap(s) List>\n");
	fprintf(fnum,"; ----------------------------------------------------------\n");
	fprintf(fnum,"\n");
	fprintf(fnum,";%s: Generated from file: %s\n", argv[0],inFile);
	fprintf(fnum,"\n");
	

// read a line from the file, parse and write to new file
	while(fgets(inStr,254,fil))
	{
		comment[0]	= 0;	// set pointer to NULL
		label[0]	= 0;
		opcode[0]	= 0;
		pattern[0]	= 0;
		keyword[0]	= 0;
		inLine[0]	= 0;
		outLine[0]	= 0;
		outStr[0]	= 0;
		anykey = false;
		done = false;
		pattern_found = false;
		i = 0;


		linesProcessed++;		
		strcpy(workStr, inStr);	// make a copy
		delete_tails(workStr);		

		
		// extract comment "--" ---------------------------------------------------
		str_ptr	=strstr(workStr, "--");
		if (str_ptr)
		{
			strcat(comment,";");
			strcat(comment, str_ptr+2);
			i = str_ptr - workStr;
			workStr[i]=0;
			delete_tails(workStr);
		}
		
		// build output 
		if (strlen(workStr) < 2 && !done)	// just a comment line
		{
			padstr(outLine, i);
			strcat(outLine, comment);
			done = true;
		}


		

		// check for keywords ----------------------------------------------------

		tmpStr[0] = 0;
		strcat(tmpStr, workStr);
		lowerCase(tmpStr);

		key_end_dp_control_pattern	= strstr(tmpStr,"end_dp_control_pattern");
		key_dp_control_pattern	= strstr(tmpStr,"dp_control_pattern");

		key_end_dp_pattern		= strstr(tmpStr,"end_dp_pattern");
		if (key_end_dp_pattern==NULL)
			key_dp_pattern		= strstr(tmpStr,"dp_pattern");

		key_pattern_module		= strstr(tmpStr,"pattern module");
		key_use_dp				= strstr(tmpStr,"use dp");
		key_define				= strstr(tmpStr,"define");
		key_dp_export			= strstr(workStr,"dp_export");

		if (key_pattern_module)	// comment this out
		{
			tmpStr[0] = 0;
			strcat(tmpStr, ";");
			strcat(tmpStr, workStr);
			strcat(tmpStr, " ");
			strcat(tmpStr, comment);
			strcpy(comment, tmpStr);
			anykey = true;
		}
		
		
		if (key_use_dp)	// change this to ".chmap <ChannelMap> ="
		{
			strcpy(keyword, ".chmap <****enter ChannelMap used here****> =");
			strcat(keyword, workStr + 6);
			ch_sub (keyword, '[', '{');
			ch_sub (keyword, ']', '}');
			strcat(keyword, " ");
			anykey = true;
		}

		
		if (key_define)	// comment this out
		{
			tmpStr[0] = 0;
			strcat(tmpStr, ";");
			strcat(tmpStr, workStr);
			strcat(tmpStr, " ");
			strcat(tmpStr, comment);
			strcpy(comment, tmpStr);
			anykey = true;
		}

		
		if (key_dp_pattern)	// change this to ".pattern"
		{
			strcpy(keyword, ".pattern");
			strcat(keyword, workStr + 10);
			strcat(keyword, "\n  ****enter ChannelMap(s) used here****");
			strcat(keyword, " ");
			anykey = true;
		}

		
		if (key_dp_export)	// change this ".extern <LabelName>"
		{	
			strcpy(tmpStr, ".extern ");
			strcat(tmpStr, key_dp_export + 9);
			strcat(tmpStr, " ");
			
			// split multiple labels onto seperate lines
			len=strlen(tmpStr);
			for (i=0,j=0; i<len; i++)
			{
				ch = tmpStr[i];
				if (ch != ',')
				{
					keyword[j+1] = NULL;
					keyword[j] = tmpStr[i];
					j++;
				}
				else
				{
					keyword[j+9] = NULL;
					strcat(keyword,"\n.extern ");
					j += 9;
				}
			}

			strpack(keyword);

			anykey = true;
		}

				
		if (key_dp_control_pattern)	// comment this out
		{
			strcpy(tmpStr, ";");
			strcat(tmpStr, workStr);
			strcat(tmpStr, " ");
			strcat(tmpStr, comment);
			strcpy(comment, tmpStr);
			anykey = true;
		}


		if (key_end_dp_pattern)	// comment this out
		{
			strcpy(tmpStr, ";");
			strcat(tmpStr, workStr);
			strcat(tmpStr, " ");
			strcat(tmpStr, comment);
			strcpy(comment, tmpStr);
			anykey = true;
		}



		// build output 
		if (anykey && !done)	// keyword
		{
			strcat(outLine, keyword);
			strcat(outLine, comment);		
			done = true;
		}

		
		
		
		
		// check for PATTERNS ------------------------------------------------
		char	*pattern_start_ptr, *pattern_stop_ptr;
		int		pattern_start, pattern_stop;
		
		strcpy(tmpStr, workStr);

		pattern_start_ptr	= strstr(tmpStr,"*");	// find first occurance of "*"
		if (pattern_start_ptr)
			pattern_stop_ptr	= strstr(pattern_start_ptr+1,"*");	// find second occurance of "*"
		
		
		if (pattern_start_ptr && pattern_stop_ptr)	// pattern found
		{
			pattern_found = true;
			pattern_start = pattern_start_ptr - tmpStr + 1;
			pattern_stop  = pattern_stop_ptr  - tmpStr - 1;
			len = pattern_stop - pattern_start;
			pattern[0] = 32;	// space
			pattern[1] = 0;		// null
			for (i=pattern_start, j=1; i<=pattern_stop; i++)
			{
				switch(tmpStr[i])
				{
				case 'f': case 'F':
					pattern[j+1] = 0;	// null
					pattern[j] = 84;	// "T", compare tri-state
					j++;
					break;
				case 'z': case 'Z':
					pattern[j+1] = 0;	// null
					pattern[j] = 84;	// "T", compare tri-state
					j++;
					break;
				case 'l': case 'L':
					pattern[j+1] = 0;	// null
					pattern[j] = 76;	// "L", compare low
					j++;
					break;
				case 'h': case 'H':
					pattern[j+1] = 0;	// null
					pattern[j] = 72;	// "H", compare high
					j++;
					break;
				case '0': case 'c': case 'a':
					pattern[j+1] = 0;	// null
					pattern[j] = 48;	// "0", drive low
					j++;
					break;
				case 'A': case 'C': case 'R': case '1':
					pattern[j+1] = 0;	// null
					pattern[j] = 49;	// "1", drive high
					j++;
					break;
				case '|':
					pattern[j+1] = 0;	// null
					pattern[j] = 32;	// space, compare high
					j++;
					break;
				}
			
			}
			
			
			// now check for LABELS ------------------------------------------------
			char	*label_ptr;
			
			strcpy(tmpStr, workStr + pattern_stop + 2);
			delete_tails(tmpStr);
			delete_leads(tmpStr);
			
			label_ptr	= strstr(tmpStr,":");	// find first occurance of ":"
			
			if (label_ptr)	// label found
			{
				strcpy(label,tmpStr);
				padstr(label, PAD_SIZE);
				tmpStr[0] = 0;
			}		
			else			
				
			// anything left over is for OPCODES ------------------------------------------------
			{
				opcode_ret	= strstr(tmpStr,"ret");
				opcode_rpt	= strstr(tmpStr,"rpt");
				opcode_flag	= strstr(tmpStr,"flag");	// flags 1,2,3 are bidirectional on VX40
		
				strcpy(opcode," ");
				padstr(opcode, 5);
	
				anyOpcode = false;

				if (opcode_ret) // change this to "rtn"
				{
					strcat(opcode, "rtn");
					strcat(opcode, tmpStr + 3);	// skip first 3 characters
					anyOpcode = true;
				}

				if (opcode_rpt) // change this to "rep
				{
					strcat(opcode, "rep");
					strcat(opcode, tmpStr + 3);	// skip first 3 characters
					anyOpcode = true;
				}

				if (opcode_flag) // just count them for now
				{
					flagCount ++;
				}

				if (!anyOpcode)	// just use the left overs
				{
					strcat(opcode,tmpStr);
				}
				
				padstr(opcode, PAD_SIZE);
			}		
		}		
		


		if (pattern_found && !done)	// keyword
		{
			strcat(outLine, label);
			strcat(outLine, opcode);
			strcat(outLine, pattern);
			strcat(outLine, comment);		
			done = true;
		}
		
		//fputs(outLine,fnum);
		fprintf(fnum,"%s\n", outLine);
	}

	sprintf(notesStr,";%u lines processed by %s rev %s\n", linesProcessed, program, revision);
	fprintf(fnum,"%s", notesStr);
	printf(      "%s", notesStr);
	
	if (flagCount)
	{
		sprintf(notesStr,";There are %u vectors with references to flags.\n;These need to be hand edited.\n", flagCount);
		fprintf(fnum,"%s", notesStr);
		printf(      "%s", notesStr);
		
		sprintf(notesStr,";See the 'Ddp Programmers Manual' for proper use of FUSION CX flags:\n; (C1,C2, S1FLAG,S2FLAG, AOSYNC,A1SYNC, MATCH, MASK, SCOPESYNC, TMUARM, BREAK, SBSYNC, SEQMASTER, SEQSYNCT0\n");
		fprintf(fnum,"%s", notesStr);
		printf(      "%s", notesStr);
	}

	fclose(fil);
	fclose(fnum);

	return 0;
}

