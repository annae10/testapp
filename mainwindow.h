#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_editButton_clicked();
    void on_deleteButton_clicked();
    void on_listWidget_currentRowChanged(int currentRow);

    void saveCurrentText();

private:
    Ui::MainWindow *ui;

    QStringList m_titles;   // названия
    QStringList m_texts;    // тексты

    void updateUI();
    int currentIndex() const;

    void loadSettings();
    void saveSettings();
};

#endif
