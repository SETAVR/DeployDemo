#include "mainwindow.h"
#include "ui_aboutdialog.h"

#include <QCoreApplication>
#include <QDialog>
#include <QFile>
#include <QHBoxLayout>
#include <QIcon>
#include <QNetworkAccessManager>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSslSocket>
#include <QSvgRenderer>
#include <QVBoxLayout>

namespace {
QByteArray aboutText()
{
    QFile file(":/text/about.txt");
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

QString checkDatabase()
{
    if (!QSqlDatabase::isDriverAvailable("QSQLITE"))
        return "ОТКАЗ: драйвер QSQLITE не найден. Проверьте папку sqldrivers.";

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "deploy_check");
    db.setDatabaseName(":memory:");
    if (!db.open())
        return "ОТКАЗ: " + db.lastError().text();

    QSqlQuery query(db);
    if (!query.exec("CREATE TABLE probe (name TEXT)") ||
        !query.exec("INSERT INTO probe VALUES ('первая'), ('вторая')") ||
        !query.exec("SELECT COUNT(*) FROM probe") || !query.next())
        return "ОТКАЗ: " + query.lastError().text();

    return QString("Строк в пробной таблице SQLite: %1").arg(query.value(0).toInt());
}
}

MainWindow::MainWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("DeployDemo - проверка дистрибутива");
    resize(760, 440);

    auto *check = new QPushButton("Проверить окружение", this);
    auto *about = new QPushButton("О программе", this);
    auto *buttons = new QHBoxLayout;
    buttons->addWidget(check);
    buttons->addWidget(about);
    buttons->addStretch();

    m_report = new QPlainTextEdit(this);
    m_report->setReadOnly(true);
    m_report->setPlainText("Нажмите «Проверить окружение», чтобы получить отчёт.");

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(buttons);
    layout->addWidget(m_report);

    connect(check, &QPushButton::clicked, this, &MainWindow::checkEnvironment);
    connect(about, &QPushButton::clicked, this, &MainWindow::showAbout);
}

void MainWindow::checkEnvironment()
{
    QStringList lines;
    lines << QString("Версия Qt при сборке: %1").arg(QT_VERSION_STR)
          << QString("Версия Qt при запуске: %1").arg(qVersion())
          << "Каталог приложения: " + QCoreApplication::applicationDirPath()
          << "Пути поиска плагинов: " + QCoreApplication::libraryPaths().join(", ")
          << "";

    lines << "Драйверы баз данных: " + QSqlDatabase::drivers().join(", ")
          << checkDatabase();
    // К этому моменту запрос и локальный объект базы уже уничтожены.
    if (QSqlDatabase::contains("deploy_check"))
        QSqlDatabase::removeDatabase("deploy_check");

    QNetworkAccessManager network;
    lines << ""
          << QString("Поддержка TLS: %1").arg(QSslSocket::supportsSsl() ? "да" : "нет")
          << "Библиотека шифрования: " + QSslSocket::sslLibraryVersionString()
          << "Поддерживаемые схемы: " + network.supportedSchemes().join(", ")
          << "";

    const QString path = ":/icons/app.svg";
    // Наличие файла и возможность отрисовать значок проверяем отдельно.
    if (!QSvgRenderer(path).isValid())
        lines << "ОТКАЗ: ресурс app.svg отсутствует или повреждён.";
    else if (QIcon(path).pixmap(32, 32).isNull())
        lines << "ОТКАЗ: проверьте плагины SVG в iconengines и imageformats.";
    else
        lines << "Значок из ресурсов: загружен";

    const QByteArray text = aboutText();
    if (text.isEmpty())
        lines << "ОТКАЗ: текст из ресурсов не прочитан.";
    else
        lines << QString("Текст из ресурсов прочитан, байт: %1").arg(text.size());

    m_report->setPlainText(lines.join('\n'));
}

void MainWindow::showAbout()
{
    QDialog dialog(this);
    Ui::AboutDialog form;
    form.setupUi(&dialog);

    const QByteArray text = aboutText();
    if (!text.isEmpty())
        form.textLabel->setText(QString::fromUtf8(text));

    connect(form.closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}
