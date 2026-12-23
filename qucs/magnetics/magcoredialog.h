#ifndef MAGCOREDIALOG_H
#define MAGCOREDIALOG_H

#include <QObject>
#include <QWidget>
#include <QDialog>
#include <QStringList>

class QLineEdit;
class QComboBox;
class QLabel;
class Component;
class Schematic;
class QSvgWidget;
class QCheckBox;
class QStatusBar;
class QTableWidget;

class MagCoreDialog : public QDialog {
  Q_OBJECT

private:

  Component *comp;
  Schematic *Sch;

  QTableWidget *tbwProperties;

  QLineEdit *edtD1, *edtD2, *edtD3, *edtD4, *edtD5, *edtD6;
  QLabel *lblD1, *lblD2, *lblD3, *lblD4, *lblD5, *lblD6;
  QComboBox *cbxCoreType;
  QComboBox *cbxModelType;
  QPushButton *btnOK, *btnApply, *btnCancel;
  QPushButton *btnSelFromLib;

  QSvgWidget *coreImg;

  QCheckBox *cbHBProbes;

  QStatusBar *sBar;

  void resetDimLabels();

  bool calcRingCore();
  bool calcECore();
  bool calcUCore();

  void setDimLabelsAtoF();
  void setPathAndAreaCells(const QString &path, const QString &area);
  void fillPropertiesTable(const QStringList &props_to_show);

private slots:
  void slotSetCoreImage();
  void slotCalcPathArea();
  void slotSelFromLibrary();
  void slotSetModelType(bool first_run = false);

public:
  explicit MagCoreDialog(Component *pc, Schematic *sch);

public slots:
  void slotApply();
  void slotOK();
  void slotCancel();

signals:
};

#endif // MAGCOREDIALOG_H
