#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <memory.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/socket.h>

#include <tr_typedefs.h>
#include <primitives.h>


class OneBoard {
	public:
		char *Name;
		char *IP;
		char *Ether;
		int WorksRev;

	OneBoard();
	~OneBoard();

	void Dump();
	void Init(const char *name, const char *ip, const char *ether);
	int IsAlive();
	int IsWorks();
	int IsMain(char *ptr);
	void UpdateWorks(const char *name);
	void UpdateMain(const char *name);
};


class OneEntry {
	public:
		int  Dpro;
		char *Key;
		char *Line;

	OneEntry();
	~OneEntry();

	void Dump();
	void Init(const char *line);
	int IsDPRO();
	int GetIP(char *line);
	int GetEther(char *line);
};


OneBoard *Boards = NULL;
int BoardSize = 0;
OneEntry *Entries = NULL;
int EntrySize = 0;

char *
ChopWord(char *line)
{
	if (line == NULL) return NULL;
	char *ptr = line;
	int size = strlen(line);
	int cnt = 0;
	for( cnt = 0; cnt < size; cnt++) {
		if (*line == ':') {
			break;
		} else line++;
	}

	*line = '\0';
	return((cnt < size ? ++line: NULL));
}


OneEntry::
OneEntry() : Key(NULL), Line(NULL), Dpro(-1)
{
}


OneEntry::
~OneEntry() 
{
	if (Key != NULL) delete Key;
	if (Line != NULL) delete Line;
	Key = NULL;
	Line = NULL;
}

void OneEntry::
Init(const char *line)
{
	char *ptr = new char[strlen(line) + 1];
	char *origptr = ptr;
	strcpy(ptr,line);
	char *tmpptr = ChopWord(ptr);
	if (Key != NULL) delete Key;
	Key = new char[strlen(ptr) + 1];
	strcpy(Key, ptr);
	Line = new char[strlen(tmpptr) + 1];
	strcpy(Line, tmpptr);
	delete origptr;
}


int OneEntry::
IsDPRO()
{
	int val = 0;
	if (Dpro != -1) return Dpro;
	if (Line == NULL) return 0;
	char *origptr = new char[strlen(Line) + 1];
	char *ptr = origptr;
	strcpy(ptr, Line);
	char *tmpptr = ptr;
	while(tmpptr != NULL && ptr != NULL) {
		tmpptr = ChopWord(ptr);
		if (!strncmp(ptr, "tc=", 3)) {
			val = 1;
			break;
		}
		ptr = tmpptr;
	}
	delete origptr;
	Dpro = val;
	return val;
}

int OneEntry::
GetIP(char *line)
{
	int val = 0;
	if (Line == NULL) return 0;
	char *origptr = new char[strlen(Line) + 1];
	char *ptr = origptr;
	strcpy(ptr, Line);
	char *tmpptr = ptr;
	while(tmpptr != NULL && ptr != NULL) {
		tmpptr = ChopWord(ptr);
		if (!strncmp(ptr, "ip=", 3)) {
			ptr = ptr+3;
			strcpy(line, ptr);
			val = 1;
			break;
		}
		ptr = tmpptr;
	}
	delete origptr;
	return val;
}

int OneEntry::
GetEther(char *line)
{
	int val = 0;
	if (Line == NULL) return 0;
	char *origptr = new char[strlen(Line) + 1];
	char *ptr = origptr;
	strcpy(ptr, Line);
	char *tmpptr = ptr;
	while(tmpptr != NULL && ptr != NULL) {
		tmpptr = ChopWord(ptr);
		if (!strncmp(ptr, "ha=", 3)) {
			ptr = ptr+3;
			strcpy(line, ptr);
			val = 1;
			break;
		}
		ptr = tmpptr;
	}
	delete origptr;
	return val;
}

int
IsFile(const char *filename)
{
	struct stat buf;

	if (filename == NULL) return 0;
	
	int ret = stat(filename, &buf);

	if (ret == 0) {
		if (buf.st_mode & S_IFREG) {
			if (buf.st_mode & S_IROTH) {
				ret = 1;
			}
		}
	} else ret = 0;

	return(ret);
}


OneBoard::
~OneBoard()
{
	if (Name != NULL) delete Name;
	if (IP != NULL) delete IP;
	if (Ether != NULL) delete Ether;
	Name = NULL;
	IP = NULL;
	Ether = NULL;
}

OneBoard::
OneBoard() : IP(NULL), Name(NULL), Ether(NULL), WorksRev(-1)
{
}

void
OneBoard::
UpdateMain(const char *name)
{
	const char *fullname = name;
	if (fullname == NULL) {
		fullname = ev_get_file_list("libdpro_lite.out", getenv("LTXPATH"), FALSE);
	}
	if (fullname == NULL) {
		fullname = ev_get_file_list("libdpro_lite.out", getenv("PATH"), FALSE);
        }

	if (fullname != NULL) {
		char line[1000];
		char filename[4000];
		memset(line, '\0', sizeof(line));
		memset(filename, '\0', sizeof(filename));
		strcpy(filename, fullname);
		sprintf(line, "echo 'put %s /ata0/lite.out' | tftp %s 2>&1 1>/dev/null\n", filename, IP);
		system(line);
	}
}


void
OneBoard::
UpdateWorks(const char *name)
{
	char line[1000];
	sprintf(line, "echo 'put %s /ata0/vxworks.st' | tftp %s 2>&1 1>/dev/null\n", 
		(name != NULL ? name : "/tftpboot/dpro/vxWorks.st"), IP);
	system(line);
	WorksRev = -1;
}

int
OneBoard::
IsWorks()
{
	if (WorksRev != -1) return WorksRev;
	int ret = 0;
	char line[1000];
	sprintf(line, "echo 'get /ata0/vxworks.st   /tmp/vxworks%s' | tftp %s 2>&1 1>/dev/null\n", IP, IP);
	system(line);
	sprintf(line, "/tmp/vxworks%s\0", IP);
	if (IsFile(line))  {
		sprintf(line,"/usr/bin/strings /tmp/vxworks%s |fgrep  evDPROVXREV\n",IP);
		FILE *fp = popen(line, "r");
		if (fp != NULL) {
			char response[100];
			memset(response,'\0', sizeof(response));
			fgets(response, 100, fp);
			if (!strncmp(response, "evDPROVXREV", strlen("evDPROVXREV"))) {
				sscanf(response,"evDPROVXREV.%d", &ret);
			}
			pclose(fp);
		}
	}
	sprintf(line, "rm /tmp/vxworks%s\0", IP);
	system(line);
	WorksRev = ret;
	return(ret);
}


int
OneBoard::
IsMain(char *buildstring)
{
	int ret = 0;
	char line[1000];
	sprintf(line, "echo 'get /ata0/lite.out   /tmp/lite%s' | tftp %s 2>&1 1>/dev/null\n", IP, IP);
	system(line);
	sprintf(line, "/tmp/lite%s\0", IP);
	if (IsFile(line))  {
		sprintf(line,"/usr/bin/strings /tmp/lite%s |fgrep  ':bl8:R10'\n",IP);
		FILE *fp = popen(line, "r");
		if (fp != NULL) {
			char response[100];
			memset(response,'\0', sizeof(response));
			fgets(response, 100, fp);
			ret = strlen(response);
			if (buildstring != NULL) {
				buildstring[0] = '\0';
				strcpy(buildstring, response);
			}
			pclose(fp);
		}
	}
	sprintf(line, "rm /tmp/lite%s\0", IP);
	system(line);
	return(ret);
}

void OneBoard::
Init(const char *name, const char *ip, const char *ether)
{
	if (name != NULL) {
		Name = new char[strlen(name) + 1];
		strcpy(Name, name);
	}
	if (ip != NULL) {
		IP = new char[strlen(ip) + 1];
		strcpy(IP, ip);
	}
	if (ether != NULL) {
		Ether = new char[strlen(ether) + 1];
		strcpy(Ether, ether);
	}
}

int OneBoard::
IsAlive()
{
	int ret = 0;
	if (IP != NULL) {
		char line[1000];
		sprintf(line, "/usr/sbin/ping  %s 1\n", IP);
		FILE *fp = popen(line, "r");
		if (fp != NULL) {
			memset(response,'\0', sizeof(response));
			fgets(response, 100, fp);
			if (strncmp(response, "no ", 3)) {
				ret = 1;
			}
			pclose(fp);
		}
	}
	return(ret);
}


void OneBoard::
Dump()
{
	fprintf(stdout,"Name = %20s IP = %20s Ether = %20s\n", Name, IP, Ether);
}

int
ReadOneBpLine(FILE *fp, char *TotalLine, int size)
{
	char line[4000];
	memset(TotalLine, '\0', size);
	memset(line, '\0', sizeof(line));
	line[0] = '\0';
	int TotalCnt = 0;
	int done = 0;
	int haveCont = 0;
	while (!done && fgets(line, sizeof(line), fp) != NULL) {
		if (!feof(fp)) {
			if (line[0] != '#') {
				int llength = strlen(line);
				for(int cnt = 0; cnt < llength; cnt++) {
					if (line[cnt] == '\\') {
						haveCont = cnt;
					} else  if (TotalCnt < size) {
						if (!isspace(line[cnt])) {
							if (TotalCnt > 0) {
								if (!(TotalLine[TotalCnt-1] == ':' && line[cnt] == ':')) {
									TotalLine[TotalCnt++] = line[cnt];
								}
							} else TotalLine[TotalCnt++] = line[cnt];
						}
					}
				}
				TotalLine[TotalCnt] = '\0';
				if (haveCont == 0) done = 1;
				haveCont = 0;
			}
		}else done = 1;
	}
	return(!(feof(fp)) && strlen(TotalLine) > 0);
}

int
LoadBootPInfo()
{
	int boardcnt = 0;
	if (IsFile("/etc/bootptab")) {

		FILE *fp = fopen("/etc/bootptab", "r");
		if (fp != NULL) {
			char Line[4000];
			if (Entries == NULL) {
				Entries = new OneEntry[100];
			}
			while(ReadOneBpLine(fp, Line, sizeof(Line)) && EntrySize < 100) {
				Entries[EntrySize].Init(Line);
				EntrySize++;
			}
			fclose(fp);

			int cnt = 0;
			for( cnt = 0; cnt < EntrySize; cnt++) {
				if (Entries[cnt].IsDPRO()) {
					boardcnt++;
				}
			}

			
			Boards = new OneBoard[boardcnt+1];
			int currentboard = 0;
			for(cnt = 0; cnt < EntrySize; cnt++) {
				if (Entries[cnt].IsDPRO()) {
					char ip[100];
					char ether[100];
					if (!Entries[cnt].GetIP(ip)) break;
					if (!Entries[cnt].GetEther(ether)) break;
					Boards[currentboard].Init(Entries[cnt].Key, ip, ether);
					currentboard++;
				}
			}
			BoardSize = currentboard;
		}
	}

	return(boardcnt);
}

void
DumpDproStatus()
{
	fprintf(stdout,"Current DPRO status:\n");
	for(int cnt = 0; cnt < BoardSize; cnt++) {
		fprintf(stdout,"\tDPRO: %20s IP = %20s Hardware Address = %20s ", Boards[cnt].Name, Boards[cnt].IP, Boards[cnt].Ether);
		if (Boards[cnt].IsAlive()) {
			fprintf(stdout," OK  ");
			int rev = Boards[cnt].IsWorks();
			char BuildString[100];
			int bt = Boards[cnt].IsMain(BuildString);
			fprintf(stdout,"vxWorks Rev = %2d ", rev);
			if (bt) {
				fprintf(stdout,"DproMain %15s", BuildString);
			} else {
				fprintf(stdout,"No Local DproMain ");
			}
		} else {
			fprintf(stdout," Not Responding");
		}
		fprintf(stdout,"\n");
	}
}

int
vxWorksStatus()
{
	int ret = 0;
	char line[1000];
	const char *BuildFile = tr_find_file(getenv("LTXPATH"), "vxWorks.st");
	if (BuildFile != NULL) {
	}
	if (IsFile("/tftpboot/dpro/vxWorks.st"))  {
		sprintf(line,"/usr/bin/strings /tftpboot/dpro/vxWorks.st |fgrep  evDPROVXREV\n");
		FILE *fp = popen(line, "r");
		if (fp != NULL) {
			char response[100];
			memset(response,'\0', 100);
			fgets(response, 100, fp);
			if (!strncmp(response, "evDPROVXREV", strlen("evDPROVXREV"))) {
				sscanf(response,"evDPROVXREV.%d", &ret);
			}
			pclose(fp);
		}
	}
	return(ret);
}

void
UpdateDproMain(const char *name)
{
	for(int cnt = 0; cnt < BoardSize; cnt++) {
		if (Boards[cnt].IsAlive()) {
			fprintf(stdout, "\tUpdating libdpro_lite for: ");
			Boards[cnt].Dump();
			Boards[cnt].UpdateMain(name);
		}
	}
}

void
UpdateDproWorks(int vxrev, const char *name)
{
	for(int cnt = 0; cnt < BoardSize; cnt++) {
		if (Boards[cnt].IsAlive()) {
			int rev = Boards[cnt].IsWorks();
			if (rev < vxrev) {
				fprintf(stdout, "\tUpdating vxWorks.st for: ");
				Boards[cnt].Dump();
				Boards[cnt].UpdateWorks(name);
			}
		}
	}
}

int 
ProcessArgs(const char *name, int argc, char **argv, char *Main, char *Works)
{
	argv++;
	argc--;
	int Val = 0;
	while(argc > 0) {
		if ((*argv)[0] == '-') {
			switch((*argv)[1]) {
				case 's' :
					Val |= 1;
					break;
				case 'm' :
					if (--argc > 0) {
						sprintf(Main, *(++argv));
						Val |= 2;
					}
					break;
				case 'w' :
					if (--argc > 0) {
						sprintf(Works, *(++argv));
						Val |= 4;
					}
					break;
				case 'h' :
					Val = 8;
					fprintf(stderr,"%s { -s | -w vxworks_file | -m dpro_main_file } \n", name);
					fprintf(stderr,"\t -s \t dump status\n");
					fprintf(stderr,"\t -w \t load vxWorks.st file specified\n");
					fprintf(stderr,"\t -m \t load dpro_main_file specified\n");
				default :
					break;
			}
			argv++;
			argc--;
		}
	}
	return(Val);
}


int
main(int argc, char **argv)
{
	umask(022);
	char Works[1000];
	char Main[1000];
	int val = ProcessArgs(argv[0], argc, argv, Main, Works);

	LoadBootPInfo();
	if (Boards != NULL) {
		if (val) {
			if (val & 4) {
				fprintf(stdout,"Loading vxWorks.st %s to DPRO\n", Works);
				UpdateDproWorks(200, Works);
			}
			if (val & 2) {
				fprintf(stdout,"Loading DproMain %s to DPRO\n", Main);
				UpdateDproMain(Main);
			}
			if (val & 1) {
				fprintf(stdout,"Dpro Status:\n");
				DumpDproStatus();
			}
		} else {
			fprintf(stdout,"Processing DPRO ...\n");
	
			UpdateDproWorks(vxWorksStatus(), NULL);
			DumpDproStatus();
		}
	}

	if (Boards != NULL) {
		delete [] Boards;
		Boards = NULL;
	}

	if (Entries != NULL) {
		delete [] Entries;
		Entries = NULL;
	}
	return 0;	
}
