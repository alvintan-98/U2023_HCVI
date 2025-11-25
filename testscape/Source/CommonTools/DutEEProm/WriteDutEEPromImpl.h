#ifndef WRITEDUTEEPROMIMPL_H
#define WRITEDUTEEPROMIMPL_H

#include "WriteDutEEProm.h"
#include "CDutEEProm.h"

class WriteDutEEPromImpl : public WriteDutEEProm, public CDutEEProm
{
    Q_OBJECT

public:
    WriteDutEEPromImpl( int num, QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );
    ~WriteDutEEPromImpl();

    void setEEPromNumber (int num) { m_EEPromNumber = num; };
    int  getEEPromNumber () { return m_EEPromNumber; };

public slots:
    void writeDut();

private:
    int m_EEPromNumber;

};

#endif // WRITEDUTEEPROMIMPL_H
