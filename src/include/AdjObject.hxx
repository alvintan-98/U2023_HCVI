#ifndef ADJOBJECT_HXX
#define ADJOBJECT_HXX

/*****************************************************************************

     SourceFile Location: vendor/EnterpriseDX/Server/AdjObject.cxx

*****************************************************************************/

static const int MaxTestDisplayed = 64;
static const int MaxTestNameLength = 64;

struct AdjStruct
{
    char From[MaxTestNameLength];
    int ExitPort;
    char To[MaxTestNameLength];
};

class AdjObj
{
  private:
    AdjStruct List[MaxTestDisplayed];
    int ArcsInList;
  public:
    AdjObj();
    AdjObj( AdjStruct *AdjList , int Cells );
    ~AdjObj();
    void AddToList( char *from , int exitport, char *to );
    AdjStruct *GetList( int *ItemsInList ) ;
    void DebugDump();
};
    
#endif
