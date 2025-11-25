#pragma once


/////////////////////////////////////////////////////////////////////////////
#define tr(x)  do { std::cout << __FILE__ << ":" << __LINE__ << ": " <<__FUNCTION__<<": "<< (x) << "\n";} while (0)
#define tri(x) do { std::cout << __FILE__ << ":" << __LINE__ << ": info: "   <<__FUNCTION__<<": "<< (x) << "\n"; } while (0)
#define trn(x) do { std::cout << __FILE__ << ":" << __LINE__ << ": note: "   <<__FUNCTION__<<": "<< (x) << "\n"; } while (0)
#define trw(x) do { std::cout << __FILE__ << ":" << __LINE__ << ": warning: "<<__FUNCTION__<<": "<< (x) << "\n"; } while (0)
#define tre(x) do { std::cout << __FILE__ << ":" << __LINE__ << ": error: "  <<__FUNCTION__<<": "<< (x) << "\n"; } while (0)

#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "
#define cnote  cout<<__FILE__ << ":" << __LINE__ << ": note: "
#define cwarn  cout<<__FILE__ << ":" << __LINE__ << ": warning: "
#define cerr   cout<<__FILE__ << ":" << __LINE__ << ": error: "

#define INDENT(val) Indent __var__(val)

////////////////////////////////////////////////////////////////////////////////
namespace GX_DSP
{
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class Indent
{
private:
    int inc;
    static int value;

public:
    Indent(int inc = 2);
    ~Indent();

    static int getValue();
};

////////////////////////////////////////////////////////////////////////////////
void dprintf(const char* format, ...);

////////////////////////////////////////////////////////////////////////////////
}///////////////////////////////////////////////////////////////////////////////
