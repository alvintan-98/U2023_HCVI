#ifndef LIST_H
#define LIST_H
#include <QtGui>

class QAFListBox : public QDialog
{
	Q_OBJECT
public:
	QAFListBox(const std::string& a_str = "", QDialog *parent = 0);
	
	void AddItem(QListWidgetItem *item, const std::string &a_str = "right");
	void AddRadioItem(QListWidgetItem *item);
	void AddCheckBoxItem(QListWidgetItem *item);
	
	QListWidget* getRightListWidget () const { return m_ptrListWidgetRight;}
	QListWidget* getLeftListWidget () const { return m_ptrListWidgetLeft;}
	std::string getRightListWidgetText() const ;
	std::string getLeftListWidgetText() const ;
	void setCurrentLeftItems(QList<QListWidgetItem*> a_list) {m_ptrCurrentLeftItemsList = a_list;}
	void setCurrentItem(const std::string &a_str);
	std::string getCurrentItem() const;
	
	void setCurrentItemToCheckBox(const std::string &a_str);
	std::string getCurrentItemFromCheckBox() const;
private slots:
	/*virtual*/ void OnSelectionChanged();
	/*virtual*/ void OnRightItemClicked();
	/*virtual*/ void OnLefItemClicked();
	/*virtual*/ void OnLefItemDoubleClicked();
	/*virtual*/ void OnRightItemDoubleClicked();
	/*virtual*/ void OnAddToLeftButtonClicked();
	/*virtual*/ void OnAddToRightButtonClicked();
	/*virtual*/ void OnCancelButtonClicked();
	/*virtual*/ void OnOkButtonClicked();
	/*virtual*/ void OnOkButtonOnRadioButtonBoxClicked();
private:
	void CreateWidgets();
	void CreateRadioButtonWidget();
	void CreateCheckBoxWidget();
	void CreateEvents();

	QListWidget *m_ptrListWidgetRight;
	QListWidget *m_ptrListWidgetRadioButton;
	QListWidget *m_ptrListWidgetCheckBox;
	QListWidget *m_ptrListWidgetLeft;
	QPushButton *m_ptrAddToLeftButton;
	QPushButton *m_ptrAddToRightButton;
	QList<QListWidgetItem*> m_ptrCurrentLeftItemsList;


	QDialogButtonBox *m_ptrButtonBox;
};

#endif


