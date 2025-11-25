
#include <StoredState.hxx>

ev_StoredStateArray::
ev_StoredStateArray(const ev_StoredStateArray &From, const ev_ShmDebugInfo &debugInfo) :
	IntPtrArray((IntPtrArray &) From, debugInfo)
{
	TR_DEBUG1(EV_STORED_STATE, BIT_16, 0,
		"Copy Constructor ev_StoredStateArray(From.Size() = %d)",
		From.Size());

}


void ev_StoredStateArray::
DebugDump(FILE *fp, int indent)const 
{
	
	indent = ((indent > 79) ? 79 : indent);
	for(int cnt = 0; cnt < indent; cnt++) {
		fprintf(fp, " ");
	}

	fprintf(fp,"ev_StoredStateArray -- Size = %d :\n",Size());
	for(int indent_tmp = 0; indent_tmp < Size(); indent_tmp++) {
		ev_StoredStateId Thing((unsigned32) (*this)[indent_tmp]);
		Thing.DebugDump(fp, indent_tmp+1);
	}
	fprintf(fp, "\n");
}

