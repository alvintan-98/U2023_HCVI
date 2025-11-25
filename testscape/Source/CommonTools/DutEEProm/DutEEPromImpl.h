#ifndef DUTEEPROMIMPL_H
#define DUTEEPROMIMPL_H

#include "DutEEProm.h"
#include "CDutEEProm.h"

class DutEEPromImpl : public DutEEProm, public CDutEEProm
{
    Q_OBJECT

public:
    DutEEPromImpl( QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );
    ~DutEEPromImpl();

public slots:
    void changeEEProm_clicked();
    void changeEEProm_2_clicked();
    void readFromDut();

private:

};

#endif // DUTEEPROMIMPL_H
