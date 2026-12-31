#include "MainWindow.h"
#include <QVBoxLayout>
#include <QStringList>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    // 1. Set up the QWidget UI
    //
//    QVBoxLayout *layout = new QVBoxLayout(this);

    m_teGH0 = new QTextEdit(this);
    m_teGH1 = new QTextEdit(this);
    m_teGH2 = new QTextEdit(this);
    m_teGH3 = new QTextEdit(this);
    m_teGH4 = new QTextEdit(this);

//    m_teGH1->setReadOnly(true);
//    m_teGH2->setReadOnly(true);
//    m_teGH3->setReadOnly(true);
    m_teGH0->setFontPointSize(44);
    m_teGH1->setFontPointSize(82);
    m_teGH2->setFontPointSize(82);
    m_teGH3->setFontPointSize(82);
    m_teGH4->setFontPointSize(82);
    m_teGH0->setTextColor(QColor(190,190,190));
    m_teGH1->setTextColor(QColor(23,190,10));
    m_teGH2->setTextColor(QColor(23,190,10));
    m_teGH3->setTextColor(QColor(23,190,10));
    m_teGH4->setTextColor(QColor(23,190,10));
    m_teGH0->setText("                        Temp                 Hum ");
    m_teGH1->setText("GH1: 64.1  43.4");
    m_teGH2->setText("GH2: 64.1  43.4");
    m_teGH3->setText("GH3: 64.1  43.4");
    m_teGH4->setText("HH1: 64.1  43.4");



      // 1. Create a container widget
    QWidget* container = new QWidget();

    // 2. Set the background color on the container
    container->setStyleSheet("background-color: black;");

    // 3. Create your layout and assign it to the container
    QVBoxLayout* layout = new QVBoxLayout(container);
    // 4. Arrange widgets using a vertical layout
    QVBoxLayout *mlayout = new QVBoxLayout(this);
    layout->addWidget(m_teGH0);
    layout->addWidget(m_teGH1);
    layout->addWidget(m_teGH2);
    layout->addWidget(m_teGH3);
    layout->addWidget(m_teGH4);
    //layout->addWidget(button);
    mlayout->addWidget(container);

    // 2. Set up the Thread and Worker
    m_workerThread = new QThread(this);
    m_worker = new Worker(); // Do not set a parent; it will be moved to a thread
    m_worker->moveToThread(m_workerThread);

    // 3. Connect Signals and Slots
    // Start work when thread starts
    connect(m_workerThread, &QThread::started, m_worker, &Worker::doWork);
    
    // Receive string in MainWindow (runs safely on the GUI thread)
    connect(m_worker, &Worker::dataReady, this, &MainWindow::handleNewData);

    // Clean up thread and worker when finished
    connect(m_worker, &Worker::finished, m_workerThread, &QThread::quit);
    connect(m_worker, &Worker::finished, m_worker, &QObject::deleteLater);
    connect(m_workerThread, &QThread::finished, m_workerThread, &QObject::deleteLater);

    // 4. Start the thread
    m_workerThread->start();
}

MainWindow::~MainWindow() {
    // Gracefully stop the worker loop before closing the window
    if (m_worker) {
        m_worker->stop();
    }
    if (m_workerThread && m_workerThread->isRunning()) {
        m_workerThread->quit();
        m_workerThread->wait();
    }
}

void MainWindow::handleNewData(const QString &rawString) {
    // Parse the long string (e.g., splitting by '|')
    QStringList parts = rawString.split('|');

    // Assign parsed segments to each QTextEdit
    // Use setText() to overwrite, or append() to keep a running log
    if (parts.size() >= 1) {
        m_teGH1->setText(parts[0]);
    }
    if (parts.size() >= 2) {
        m_teGH2->setText(parts[1]);
    }
    if (parts.size() >= 3) {
        m_teGH3->setText(parts[2]);
    }
}

