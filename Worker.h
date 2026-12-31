#ifndef WORKER_H
#define WORKER_H

#include <QObject>
#include <QString>
#include <atomic>
#include "../GHLib/CommonHeader.h"
#include "../GHLib/UDPSSocket.h"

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
    SSocket *m_pIpcListener[4];
    char m_pIpcData1[128];
    char m_pIpcData2[128];
    char m_pIpcData3[128];
};

#endif // WORKER_H

