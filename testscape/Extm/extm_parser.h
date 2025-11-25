
#include "extm_opcodes.h"

typedef struct
{
	int position;
	int value[10];
	char parsed[1024];
	int opcode;
} EXTM_STATE;

typedef struct STRUCT_EXTM_POINT EXTM_POINT;

struct STRUCT_EXTM_POINT
{
	EXTM_STATE * state;
	EXTM_POINT * next;
	EXTM_POINT * prev;
};

class ExtmParser
{
public:
        ExtmParser();
	~ExtmParser();
	void ParseTable (EXTM_SYNTAX * table, char * tablename, EXTM_TAB * tmid, FILE * file);
protected:
	void ParseNext ();
	void AddBranch ();
	void GetNextBranch();
	void PrintBranch ();
	char * GetType (unsigned short type);
	void FATAL(char * text);
private:
	EXTM_TAB * idtab;
	EXTM_SYNTAX * syntax;
	EXTM_POINT * branches;
	EXTM_POINT * lastbranch;
	EXTM_STATE * current;
	FILE * output;
	bool DONE;
};
