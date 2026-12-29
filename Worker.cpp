#include "Worker.h"
#include <QThread>
#include <QDebug>

#include <stdio.h>
#include "../GHLib/CommonHeader.h"
#include "../GHLib/UDPSSocket.h"

Worker::Worker(QObject *parent) : QObject(parent) {}

void Worker::stop() {
    m_running = false;
}

void Worker::doWork() {
    int counter = 0;

    SSocket *pIpcListener;
    pIpcListener = new UDPSSocket();
    pIpcListener->createMe(GH_IPC_LPORT,"127.0.0.1", GH_IPC_LPORT, 200, 0,0);
    char pIpcData[128];
    int nBytesRead;
    std::string ip = "255.255.255.255";
    int sender_port = DEPTH_BCAST_PORT;
    float fTemp;
    float fHum;
    float fPress;
    char  pLoc[32];
    char  pStr[32];

    while (m_running) {
        // Simulate generating a long, delimited string (e.g., key=value|key=value)
	nBytesRead = pIpcListener->getServerData(pIpcData);
        if ( nBytesRead > 0 )
        {
            printf("pIpcListener read %s\n",  pIpcData);
	    sscanf(pIpcData,"%s %f %s %f %s %s %f %s",pLoc,&fPress,pStr,&fTemp,pStr,pStr,&fHum,pStr);
            if (!strncmp(pIpcData,"Start",5))
            {
            }
            if (!strncmp(pIpcData,"Stop",4))
            {
                //sender.stopRec();
            }
        }
	else
	{
	    qDebug() << "Socket read" << nBytesRead;
	}

        QString longData = QString("GH1 Temp: %1|GH2 Press: %2|GH3 Hum: %3%")
                               .arg(fTemp)
                               .arg(fPress)
                               .arg(fHum);

        emit dataReady(longData);

        counter++;
        QThread::msleep(500); // Throttle updates so the GUI remains responsive
    }

    emit finished();
}

