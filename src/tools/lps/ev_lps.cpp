/* Simple PostScript generation program for ascii listing */
/* Mei-Mei Su */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <pwd.h>
#include <sys/types.h>
#include <unistd.h>
#include <tr_typedefs.h>
#include <errno.h>


class PostScript
{
	private:
		char 	FontName[100];
		float  	FontSize;
		
		int	IsLandscape;
		
		float	PaperWidth;
		float	PaperHeight;

		float	PointPerInch;

		int 	NumOfColumns;
		int	ColumnCount;
		int	DisableLineNumber;
		int	CurLineNumber;

		char 	*Heading;
		char 	*User;
		int 	DisableHeading;
		int	PageNum;
		char	Date[50];

		static	int TabStop;
		static  char Line[1024];
		static  char PLine[1024*8];

	public:
		PostScript();
		~PostScript();

		void SetFontName(const char *name);
		void SetFontSize(float size);
		void SetLandscape(int value);
		void SetTabStop(int value);
		void SetPaper(float width = 0.0, float height = 0.0);
		void SetHeading(const char *heading, FILE *outfile = NULL);
		void SetUser(const char *user);
		void ResetPage();
		float PostProcess(char *in, char *out);
		void SetDisableHeading(int value);
		void SetDisableLineNumber(int value);
		void SetColumns(int value);

		void PrintProlog(FILE *fp);
		void PrintNewPage(FILE *fp);
		void PrintEndPage(FILE *fp);
		void PrintFile(FILE *infile, FILE *outfile);
		void Info();

};

int PostScript::TabStop = 8;
char PostScript::Line[1024];
char PostScript::PLine[1024*8];

void PostScript::
SetTabStop(int value)
{
	TabStop = (value <= 8 ? value : 8);
}

void PostScript::
SetDisableLineNumber(int val)
{
	DisableLineNumber = val;
}

void PostScript::
SetColumns(int val)
{
	NumOfColumns = val;
}

void PostScript::
SetDisableHeading(int val)
{
	DisableHeading = val;
}

float PostScript::
PostProcess(char *in, char *out)
{
	int num = (in != NULL ? strlen(in) : 0);
	int pcnt = 0;
	int lcnt = 0;
	for(int cnt = 0; cnt < num; cnt++) {
		if (in[cnt] == '\t') {
			for(lcnt = pcnt; lcnt < (((pcnt+TabStop)/TabStop)*TabStop); lcnt++) {
				out[lcnt] = ' ';
			}
			pcnt = lcnt;
		} else if (in[cnt] == (char) 12) { /* new page */
			out[pcnt++] = '\0';
			return PaperHeight;
		} else if (in[cnt] == '\n') {
			out[pcnt++] = '\0';
		} else if (in[cnt] == '(' || in[cnt] == ')' || in[cnt] == '\\') {
			out[pcnt++] = '\\';
			out[pcnt++] = in[cnt];
		} else {
			out[pcnt++] = in[cnt];
		}
	}
	return (FontSize /PointPerInch);
}

void PostScript::
PrintFile(FILE *infile, FILE *outfile)
{
	float Paper = 0.0;
	PrintNewPage(outfile);
	while( !feof(infile) ) {
		Line[0] = '\0';
		PLine[0] = '\0';
		fgets(Line, sizeof(Line), infile);
		if (feof(outfile)) break;
		Paper += PostProcess(Line, PLine);
/*
		Paper += (FontSize /PointPerInch);
*/
		CurLineNumber++;
		if (DisableLineNumber) {
			fprintf(outfile, "(%s ) sl\n", EV_NS(PLine));
		} else fprintf(outfile, "(%05d: %s ) sl\n",  CurLineNumber, EV_NS(PLine));
		if (Paper  > (PaperHeight - 1.5) ) {
			ColumnCount++;
			if (ColumnCount >= NumOfColumns) {
				ColumnCount = 0;
				PrintEndPage(outfile);
				PrintNewPage(outfile);
			} else {
				fprintf(outfile,"/ypos %f inch def ", PaperHeight-0.75);
				fprintf(outfile,"/xpos %5.2f inch def ", (((PaperWidth-1)/NumOfColumns) * ColumnCount) + 0.5);
				fprintf(outfile,"xpos ypos moveto FN\n");

			}
			Paper = 0.0;
		} 
	}
	PrintEndPage(outfile);
}

void PostScript::
PrintNewPage(FILE *fp)
{
	fprintf(fp,"%%%%Page: ? %d\n", PageNum);
	fprintf(fp,"/PageNUMBER { ( page %d ) } def\n", PageNum);
	fprintf(fp,"NewPage\n");
}

void PostScript::
ResetPage()
{
	PageNum = 1;
}

void PostScript::
PrintEndPage(FILE *fp)
{
	PageNum++;
	fprintf(fp,"EndPage\n");
}

void PostScript::
Info()
{
	fprintf(stderr,"using: %s-%2.0f %s %6.2fx%6.2f\n", EV_NS(FontName), FontSize, 
			EV_NS((IsLandscape?"Landscape":"Portrait")), PaperWidth, PaperHeight);
	fprintf(stderr,"       %d columns %s line numbers ",  NumOfColumns, EV_NS((DisableLineNumber ? "without" : "with")));
	fprintf(stderr,"       %s heading \n", EV_NS((DisableHeading ? "without" : "with")));
	fprintf(stderr,"       User is %s \n", EV_NS((User != NULL ? User : "default")));
}

PostScript::
~PostScript()
{
	if (Heading != NULL) delete Heading;
	if (User != NULL) delete User;
	Heading = NULL;
	User = NULL;
}

void PostScript::
SetHeading(const char *heading, FILE *outfile)
{
	if (heading == NULL) return;

	if (Heading != NULL) delete Heading;
	Heading = NULL;
	if (!DisableHeading) {
		if (User != NULL) {
			Heading = new char[strlen(User)  + 3];
			sprintf(Heading,"%s", EV_NS(User)); /* If User is specified, just use the user as header */
		} else {
			 char *user = NULL;
			 char buf_passw[1024];
			 int rc;
			 struct passwd password;
			 struct passwd *pw;

			 rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pw);

			 if (pw == NULL)
			 {
				 if (rc != 0)
					 errno = rc;
			 }
			 user = pw->pw_name;
//                        free( (char *)pw );
			if (user != NULL) {
				Heading = new char[strlen(user) + strlen(heading) + 3];
				sprintf(Heading,"%s: %s", EV_NS(user), EV_NS(heading));
			} else {
				Heading = new char[strlen(heading) + 3];
				sprintf(Heading,"%s", EV_NS(heading));
			}
		}
		if (outfile != NULL) {
			fprintf(outfile,"/Headstring { ( %s ) } def\n", EV_NS(Heading));
		}
	}
}

void PostScript::
SetUser(const char *user)
{
	if (user == NULL) return;

	if (User != NULL) delete [] User;
	User = NULL;
	User = new char[strlen(user) + 3];
	strcpy(User, user);
}


void PostScript::
SetFontName(const char *name)
{
	snprintf(FontName, sizeof(FontName), "%s", name);
}

void PostScript::
SetFontSize(float size)
{
	FontSize = size;
}

void PostScript::
SetLandscape(int value)
{
	IsLandscape = value;
}

void PostScript::
SetPaper(float width, float height)
{
	if (width != 0.0) PaperWidth = width;
	if (height != 0.0) PaperHeight = height;
}

PostScript::
PostScript() :
	FontSize(7), IsLandscape(1), PaperWidth(8.5), PaperHeight(11.0), PointPerInch(72), PageNum(1), 
	Heading(NULL), DisableHeading(0), NumOfColumns(1), ColumnCount(0), DisableLineNumber(1), 
	CurLineNumber(0), User(NULL)
{
	SetFontName("Courier");
	SetHeading(" ");
    tm t;
	struct tm *TM = &t;
	time_t clock = time(NULL);
	TM = localtime_r(&clock, TM);
	strftime(Date,sizeof(Date),"%A   %B %d %Y - %r",TM);
}


void PostScript::
PrintProlog(FILE *fp)
{
	fprintf(fp, "%%!PS\n");
	fprintf(fp, "%%%%Creator: Mei-Mei Su  \n");
	fprintf(fp, "/inch { %3.0f mul } def\n", PointPerInch);


	if (IsLandscape) {
		float tmp = PaperHeight;
		PaperHeight = PaperWidth;
		PaperWidth = tmp;
	}

	fprintf(fp, "/landscape { %f inch 0 translate 90 rotate } def\n", PaperHeight);
	fprintf(fp, "/sl { show /ypos ypos %2.0f sub def xpos ypos moveto } def\n", FontSize);

	fprintf(fp,"/Headstring { ( %s ) } def\n", EV_NS((Heading != NULL ? Heading : " ")));
	fprintf(fp,"/Heading { 0.25 inch %f inch moveto ", PaperHeight - 0.5);
	fprintf(fp,"/Helvetica-BoldOblique findfont 8 scalefont setfont");
	fprintf(fp," Headstring show } def\n");

	fprintf(fp,"/PageNUMBER { ( page %d ) } def\n", PageNum);
	fprintf(fp,"/PageNum { ");
	fprintf(fp,"/Helvetica-BoldOblique findfont 8 scalefont setfont ");
	fprintf(fp,"%f inch 0.5 inch sub PageNUMBER stringwidth pop sub %f inch moveto ", 
		 PaperWidth, PaperHeight - 0.5);
	fprintf(fp," PageNUMBER show } def\n");

	fprintf(fp,"/DateTime { %f inch 0.5 inch sub (%s) stringwidth pop sub 0.25 inch moveto ",  
		 PaperWidth, EV_NS(Date));
	fprintf(fp,"/Helvetica-BoldOblique findfont 8 scalefont setfont");
	fprintf(fp," (%s) show } def\n", EV_NS(Date));

	fprintf(fp,"/FN { /%s findfont %2.0f scalefont setfont } def\n", EV_NS(FontName), FontSize);

	fprintf(fp,"/NewPage { /PageSave save def ");
	if (IsLandscape) {
		fprintf(fp," landscape ");
	}
	if (!DisableHeading) {
		fprintf(fp,"Heading ");
	}
	fprintf(fp,"PageNum ");
	fprintf(fp,"DateTime ");
	fprintf(fp,"/ypos %f inch def ", PaperHeight-0.75);
	fprintf(fp,"/xpos 0.5 inch def ");
	fprintf(fp,"xpos ypos moveto FN } def\n");

	fprintf(fp,"/EndPage { PageSave restore showpage } def\n");

	fprintf(fp,"%%%%EndProlog\n");
}
	

char *FileName = NULL;
FILE *infile = stdin;
FILE *outfile = stdout;
PostScript Post;
int verbose = 0;
char *ProgName = NULL;

void
CleanExit(int num)
{
	if (outfile != stdout) {
		if(outfile) fclose(outfile);
		outfile = stdout;
	}
	if (infile != stdin) {
		if(infile) fclose(infile);
		infile = stdin;
	}
	if (FileName != NULL) {
		delete FileName;
		FileName = NULL;
	}
	if (ProgName != NULL) {
		delete ProgName;
		ProgName = NULL;
	}
	exit(num);
}

void
Usage()
{
	fprintf(stderr,"%s {+v | +o{l|p} | +p# | +t# | +h# | +w# | +fOutFile | { filename ...} }\n", EV_NS(ProgName));
	fprintf(stderr,"	+v 	verbose\n");
	fprintf(stderr,"	+ol 	landscape\n");
	fprintf(stderr,"	+op 	portrait\n");
	fprintf(stderr,"	+p# 	set font point size to #\n");
	fprintf(stderr,"	+t# 	set tab stop to # (must be less than 8)\n");
	fprintf(stderr,"	+h#	define paper height in inches\n");
	fprintf(stderr,"	+w#	define paper width in inches\n");
	fprintf(stderr,"	+Ffontname	use 'fontname' for the listing instead of the default\n");
	fprintf(stderr,"	+nh	do not print the header 'user:file' at the top of the page\n");
	fprintf(stderr,"	+nn	print the line number \n");
	fprintf(stderr,"	+fOutfile send output to a file instead of stdout\n");
	CleanExit(-1);
}
int
ProcessArgs(int argc, char **&argv)
{
	ProgName = new char[strlen(*argv)+4];
	strcpy(ProgName, *argv);

	argv++;
	while (argc > 1 ) {
		if ((*argv)[0] == '+') {
			switch ((*argv)[1]) {
				case 'H'	:
					Usage();
					break;
				case 'v'	:
					verbose = 1;
					break;
				case 'o'	:	/* landscape */
					if ((*argv)[2] == 'l') {
						Post.SetLandscape(1);
					} else Post.SetLandscape(0);
					break;
				case 'f'	:
					{
					char *OutFile = &((*argv)[2]);
					if (OutFile != NULL) {
						FILE *fd = NULL;
						if ((fd = fopen(OutFile, "w")) != NULL) {
							fprintf(stderr,"output to %s\n", EV_NS(OutFile));
							outfile = fd;
						} else {
							fprintf(stderr,"Cannot open %s for writing\n", EV_NS(OutFile));
							Usage();
						}
					} else Usage();
					}
					break;
				case 'p'	:
					{
					float fontsize = atof(&((*argv)[2]));
					if (fontsize > 0 && fontsize < 100) {
						Post.SetFontSize(fontsize);
					}
					}
					break;
				case 't'	:
					{
					int tab = atoi(&((*argv)[2]));
					Post.SetTabStop(tab);
					}
					break;
				case 'F'	:
					{
						if (strlen(&((*argv)[2]))) {
							Post.SetFontName(&((*argv)[2]));
						}
					}
					break;
				case 'c'	:
					{
						int col = atoi(&((*argv)[2]));
						if (col > 0) {
							Post.SetColumns(col);
						}
					}
					break;
				case 'u'	:
					{
						
						if (strlen(&((*argv)[2]))) {
							Post.SetUser(&((*argv)[2]));
						}
					}
					break;
				case 'n'	:
					{
					switch((*argv)[2]) {
						case 'h'	: /* no header */
							Post.SetDisableHeading(1);
							break;
						case 'n'	: /* Line number */
							Post.SetDisableLineNumber(0);
							break;
						default 	:
							Usage();
							break;
					}
					}
					break;
				case 'h'	:
					{
					float height = atof(&((*argv)[2]));
					if (height > 0 && height < 20) {
						Post.SetPaper(0.0, height);
					}
					}
					break;
				case 'w'	:
					{
					float width = atof(&((*argv)[2]));
					if (width > 0 && width < 20) {
						Post.SetPaper(width);
					}
					}
					break;
				default:
					fprintf(stderr,"Unknown argument %s\n", EV_NS(*argv));
					Usage();
					break;
			}
			argv++;
			argc--;
		} else break;
	}
	return(argc-1);
}

int
main (int argc,  char** argv)
{
	Post.SetLandscape(0);
	int numfile = ProcessArgs(argc, argv);
	if (verbose) Post.Info();
	Post.PrintProlog(outfile);
	if(numfile == 0) {
		Post.SetHeading("Stdin", outfile);
		Post.PrintFile(infile, outfile);
	} else {
		while(numfile) {
			Post.ResetPage();
			FILE *fp = fopen(*argv,"r");
			if (fp == NULL) {
				fprintf(stderr,"%s: failed to open %s for read\n", EV_NS(ProgName), EV_NS(*argv));
			} else {
				Post.SetHeading(*argv, outfile);
				Post.PrintFile(fp, outfile);
				fclose(fp);
			}
			numfile--;
			argv++;
		}
	}
        return 0;
}
