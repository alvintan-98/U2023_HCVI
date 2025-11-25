
#include <symtab.hxx>
void EVO_CacheFile::
DebugDump(FILE *file, int indent) const
{
	fprintf(file,"%sCache:\n",EV_NS(Indent(indent)));
	fprintf(file,"%sFile: \"%s\"\n",EV_NS(Indent(indent+1)),EV_NS((char *)File));
	fprintf(file,"%sTester: \"%s\"\n",EV_NS(Indent(indent+1)),EV_NS((char *)Tester));
	fprintf(file,"%sArch: \"%s\"\n",EV_NS(Indent(indent+1)),EV_NS((char *)Arch));
	fprintf(file,"%sRelease: \"%s\"\n",EV_NS(Indent(indent+1)),EV_NS((char *)Release));
	fprintf(file,"%sPath: \"%s\"\n",EV_NS(Indent(indent+1)),EV_NS((char *)Path));
}
