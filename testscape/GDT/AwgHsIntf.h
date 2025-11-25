#ifndef AWGHSINTF_H
#define AWGHSINTF_H

#include "Widgets.h"
#include "AwgHsDemo.h"

extern void PopulateFilterCombo(ComboBox *);
extern int getFilterStatus(void);
extern void writePinNewFilter(int index,GDTPinInfo pin);
extern void writeNewFilter(int );
extern int getFilterPinStatus(GDTPinInfo pin);

extern void PopulateRangeCombo(ComboBox *);
extern int getRangeStatus(GDTPinInfo pin);
extern void writeNewRange(int,GDTPinInfo);

extern void PopulateReferenceCombo(ComboBox *);
extern int getReferenceStatus(void);
extern void writeNewReference(int);
extern void validateReference(char * str,char *);

extern void PopulateConnectCombo(ComboBox *);
extern int getConnectStatus(GDTPinInfo);
extern void writeNewConnection(int, GDTPinInfo);

extern void PopulateClkSrcCombo(ComboBox *);
extern int getClkSrcStatus(void);
extern void writeClkSel(int );

extern void PopulateClkRefCombo(ComboBox *);
extern int getClkRefStatus(GDTPinInfo);
extern void writeClkRef(int, GDTPinInfo);

extern void PopulatePinCombo(ComboBox *);
extern Relay *outputRelays[8];

extern void InitChans(void);
extern int getFilterPinStatus(GDTPinInfo);
extern void writeNewPin(int);
void getCurrentPin(GDTPinInfo *pin);

extern void getAwgHsStoredState(void);
#endif




