#ifndef _CSC_OIC_DEFS_H_

#include <wx/wx.h>

#include <limits>

namespace CSC {
namespace OIC {

static const wxString errorString = "Error";
static const wxString fatalErrorString = "FATAL ERROR";
static const wxString warningString = "Warning";
static const wxColor passColor(100, 255, 100);
static const wxColor failColor(255, 115, 115);
static const wxColor offColor(225, 225, 225);
static const wxColor unknColor(225, 165, 0);
static const wxColor notReadyColor(225, 225, 225);
static const wxColor unloadColor(145, 145, 145);


const unsigned int AllSites = std::numeric_limits<unsigned int>::max();
const unsigned int AllTesthead_0_Sites = AllSites - 1;
const unsigned int AllTesthead_N_Sites = AllSites - 16;

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_DEFS_H_
#endif //_CSC_OIC_DEFS_H_
