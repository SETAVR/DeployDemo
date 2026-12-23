#pragma once

#include <QWidget>

class QPlainTextEdit;

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void checkEnvironment();
    void showAbout();

private:
    QPlainTextEdit *m_report;
};
