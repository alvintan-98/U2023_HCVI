#ifndef GENFORM_H
#define GENFORM_H
#include "GenBase.h"
#include "SMIQGenerator.h"

class GenForm : public GenBase
{
    Q_OBJECT

public:
//    GenForm( QWidget* parent = 0, const char* name = 0, WFlags fl = 0 );
    GenForm( QWidget* parent = 0, const char* name = 0, WFlags fl = 0,
		QString genName = QString::null, int genAddr = 0);
    ~GenForm();

	SMIQGenerator* generator();

	void updateGeneratorData(const QString& genName = QString::null, int genAddr = 0);
private:
	SMIQGenerator mGenerator;
	void UpdateForm();
};

#endif // GENFORM_H
