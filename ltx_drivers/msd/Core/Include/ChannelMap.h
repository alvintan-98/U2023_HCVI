#ifndef __ChanellMap_h__
#define __ChanellMap_h__

#include "PatternDll.h"
#include "SourceFile.h"
#include "Label.h"
#include "PinList.h"

class PatternExport ChannelMap : public Label
{
 public:

     // copy;
     ChannelMap (const ChannelMap &chmap);

     // create;
     ChannelMap (const char       *name, const PinList &pinList, bool multiplex = false, bool hvdp = false);

     // parse channel Map directive :=
     //  [ \t]* .chmap [ \t]+ <name> [ \t]* = [ \t]* { <PinList> } [ \t]* '\0' 
     ChannelMap (SourceFile *sf, MsgList *ml);

     // create from binary file;
     ChannelMap(istream           *in,
		MsgList           *ml);

     ~ChannelMap();

     // member access;
     const Pin     *GetAtPin   (unsigned int index) const;

     unsigned int  NumPins    (void)           const;
     const Pin     *FirstPin   (void)           const;

     const PinList *GetPinList (void)           const;

     // comparision;
     bool           SameChannelMap(const ChannelMap &chmap) const;

     bool           SamePinList   (const ChannelMap &chmap) const;
     bool           operator==    (const ChannelMap &chmap) const;
     bool           operator!=    (const ChannelMap &chmap) const;

     // to supress warnings
     bool operator==(const Label &l2) const;
     bool operator==(const char  *l2) const;
     bool operator!=(const Label &l2) const;
     bool operator!=(const char  *l2) const;

     static bool    IsDirective  (const char *line);
     static bool    IsEva  (const char *line);
     static bool    IsWEva  (const char *line);

     const bool IsMultiplex (void) const;
	
     void SetMultiplex (bool val = true);

     void SetHVDP(bool val = true);

 private:

     const ChannelMap &operator=(const ChannelMap &chmap);

 protected:

     void Init(void) { m_pinList = (PinList *)0; m_multiplex = false; m_hvdp = false;}

     bool m_multiplex;
     bool m_hvdp;
     PinList *m_pinList;
};

#endif
