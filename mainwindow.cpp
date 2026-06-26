#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QInputDialog>
#include <QMessageBox>
#include <QSettings>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    loadSettings();
    updateUI();

    connect(ui->textEdit,
            &QTextEdit::textChanged,
            this,
            &MainWindow::saveCurrentText);
}

MainWindow::~MainWindow()
{
    saveSettings();
    delete ui;
}

void MainWindow::loadSettings()
{
    QSettings settings("MyCompany", "MyApp");

    m_titles = settings.value("titles").toStringList();
    m_texts = settings.value("texts").toStringList();

    while (m_texts.size() < m_titles.size())
        m_texts.append("");
}

void MainWindow::saveSettings()
{
    QSettings settings("MyCompany", "MyApp");

    settings.setValue("titles", m_titles);
    settings.setValue("texts", m_texts);
}

void MainWindow::on_addButton_clicked()
{
    bool ok;

    QString title = QInputDialog::getText(
                this,
                tr("Add"),
                tr("Input title:"),
                QLineEdit::Normal,
                "",
                &ok);

    if (!ok || title.isEmpty())
        return;

    m_titles.append(title);
    m_texts.append("");

    updateUI();

    int last = m_titles.size() - 1;

    ui->listWidget->setCurrentRow(last);
    ui->textEdit->clear();
}

void MainWindow::on_editButton_clicked()
{
    int idx = currentIndex();

    if (idx < 0 || idx >= m_titles.size())
    {
        QMessageBox::warning(this,
                             tr("Error"),
                             tr("Choose element"));
        return;
    }

    bool ok;

    QString title = QInputDialog::getText(
                this,
                tr("Edit"),
                tr("New title:"),
                QLineEdit::Normal,
                m_titles[idx],
                &ok);

    if (!ok)
        return;

    if (title.isEmpty())
    {
        QMessageBox::warning(this,
                             tr("Error"),
                             tr("Empty title"));
        return;
    }

    m_titles[idx] = title;

    updateUI();

    ui->listWidget->setCurrentRow(idx);
}

void MainWindow::on_deleteButton_clicked()
{
    int idx = currentIndex();

    if (idx < 0 || idx >= m_titles.size())
    {
        QMessageBox::warning(this,
                             tr("Error"),
                             tr("Choose element"));
        return;
    }

    if (QMessageBox::question(
                this,
                tr("Delete"),
                tr("Delete record?"),
                QMessageBox::Yes | QMessageBox::No)
            == QMessageBox::No)
        return;

    m_titles.removeAt(idx);
    m_texts.removeAt(idx);

    updateUI();

    if (!m_titles.isEmpty())
    {
        int row = qMin(idx, m_titles.size() - 1);
        ui->listWidget->setCurrentRow(row);
    }
    else
    {
        ui->textEdit->clear();
    }
}

void MainWindow::on_listWidget_currentRowChanged(int currentRow)
{
    if (currentRow >= 0 && currentRow < m_texts.size())
    {
        ui->textEdit->blockSignals(true);
        ui->textEdit->setPlainText(m_texts[currentRow]);
        ui->textEdit->blockSignals(false);
    }
    else
    {
        ui->textEdit->blockSignals(true);
        ui->textEdit->clear();
        ui->textEdit->blockSignals(false);
    }
}

void MainWindow::saveCurrentText()
{
    int idx = currentIndex();

    if (idx >= 0 && idx < m_texts.size())
    {
        m_texts[idx] = ui->textEdit->toPlainText();
    }
}

void MainWindow::updateUI()
{
    ui->listWidget->clear();

    for (const QString &title : m_titles)
        ui->listWidget->addItem(title);
}

int MainWindow::currentIndex() const
{
    return ui->listWidget->currentRow();
}
