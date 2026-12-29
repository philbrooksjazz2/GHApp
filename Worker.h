#ifndef WORKER_H
#define WORKER_H

#include <QObject>
#include <QString>
#include <atomic>

class Worker : public QObject {
    Q_OBJECT

public:
    explicit Worker(QObject *parent = nullptr);
    void stop(); // Thread-safe stop flag

public slots:
    void doWork();

signals:
    void dataReady(const QString &rawString);
    void finished();

private:
    std::atomic<bool> m_running{true};
};

#endif // WORKER_H

