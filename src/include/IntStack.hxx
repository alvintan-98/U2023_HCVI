#ifndef INT_STACK_HXX
#define INT_STACK_HXX

#include <PrimitiveArrays.hxx>

class IntStack : public IntArray
{
	private:
		int top;

		IntStack(const IntStack &);

	public:
	IntStack( const ev_ShmDebugInfo& debugInfo, int step_size ) 
		: IntArray( debugInfo, 0, step_size ), top( 0 ) {}
	IntStack(const ev_ShmDebugInfo &debugInfo) : IntArray(debugInfo,0) { top = 0; }
	IntStack(const IntStack &istack, const ev_ShmDebugInfo &debugInfo) : IntArray(istack,debugInfo), top(istack.top) {}
	void Push(int value) { (*this)[top++] = value; }
	int  Pop() { return (top == 0 ? INT_MIN : (*this)[--top]); } /* returns INT_MIN when stack is empty */
	int  GetTop() const { return top; }   /* This function can be a const.  Neela 8/16/93 */
	bool Empty() const  { return (top == 0); }
	int  Top() const    { return (top == 0 ? INT_MIN : (*this)[top - 1]); }
	void Reset(int ii);
};

#endif
