#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QTextEdit>
#include <QThread>
#include "Worker.h"

class MainWindow : public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void handleNewData(const QString &rawString);

private:
    QTextEdit *m_teGH0;
    QTextEdit *m_teGH1;
    QTextEdit *m_teGH2;
    QTextEdit *m_teGH3;
    QTextEdit *m_teGH4;

    QThread *m_workerThread;
    Worker *m_worker;
};

#endif // MAINWINDOW_H

