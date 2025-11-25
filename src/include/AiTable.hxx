#ifndef AITABLE_HXX
#define AITABLE_HXX
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/un.h>

/******************************************************************************

     SourceFile Location: vendor/EnterpriseDX/Server/AiTable.cxx

******************************************************************************/


const int MaxAiResources = 4096;
const int StringSize = 64;
struct AiTableStruct
{
    int Resource;
    char AiHint[StringSize];
};


class AiTable
{
  private:
    AiTableStruct *TableData[MaxAiResources];
    char Handle[StringSize];
    int NumberOfTables;
    AiTableStruct *CollectCells();
    int ExtractedSize;
  public:
    AiTable( const char* TableHandle = NULL );
    AiTable( int DataSize, const char* TabData );
    ~AiTable();
    void Insert( int resource , const char *hint = NULL );
    char *ExtractTable( int *Size = NULL );
    void DebugDump();
    int FailOccurred();
};

class AiTableCollection
{
  private:
    AiTable *Array[MaxAiResources];
    int NumberOfCells;
  public:
    AiTableCollection();
    ~AiTableCollection();
    void Insert( AiTable *Cell );
    AiTable *GetTable( const char *name );
    AiTable *ExtractTable( const char *name );
    void DebugDump();
};

#endif
