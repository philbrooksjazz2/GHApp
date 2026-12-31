#include "Worker.h"
#include <QThread>
#include <QDebug>

#include <stdio.h>

Worker::Worker(QObject *parent) : QObject(parent) {}

void Worker::stop() {
    m_running = false;
}

void Worker::doWork() {
    int counter = 0;
    int i = 0;

    for ( i = 0; i < 4; i++ )
    {
        m_pIpcListener[i] = new UDPSSocket();
    }
    m_pIpcListener[1]->createMe(GH_IPC_LPORT_1,"127.0.0.1", GH_IPC_LPORT_1, 200, 0,0);
    m_pIpcListener[2]->createMe(GH_IPC_LPORT_2,"127.0.0.1", GH_IPC_LPORT_2, 200, 0,0);
    m_pIpcListener[3]->createMe(GH_IPC_LPORT_3,"127.0.0.1", GH_IPC_LPORT_3, 200, 0,0);
//    m_pIpcListener[4]->createMe(GH_IPC_LPORT_4,"127.0.0.1", GH_IPC_LPORT_4, 200, 0,0);
    int nBytesRead1;
    int nBytesRead2;
    float fTemp1;
    float fHum1;
    float fTemp2;
    float fHum2;
    float fPress;
    char  pLoc[32];
    char  pStr[32];

    while (m_running) {
        // Simulate generating a long, delimited string (e.g., key=value|key=value)
	// GH1
	nBytesRead1 = m_pIpcListener[1]->getServerData(m_pIpcData1);
	// GH2
	nBytesRead2 = m_pIpcListener[2]->getServerData(m_pIpcData2);
        if ( nBytesRead1 > 0 )
        {
            printf("pIpcListener 1  read %s\n",  m_pIpcData1);
	    sscanf(m_pIpcData1,"%s %f %s %f %s %s %f %s",pLoc,&fPress,pStr,&fTemp1,pStr,pStr,&fHum1,pStr);
        }
	else
	{
	    qDebug() << "Socket read" << nBytesRead1;
	}
        if ( nBytesRead2 > 0 )
        {
            printf("pIpcListener 2  read %s\n",  m_pIpcData2);
	    sscanf(m_pIpcData2,"%s %f %s %f %s %s %f %s",pLoc,&fPress,pStr,&fTemp2,pStr,pStr,&fHum2,pStr);
        }
	else
	{
	    qDebug() << "Socket read" << nBytesRead2;
	}

        QString longData = QString("GH1: %1   %2 %|GH3: %3    %4 %|GH4: %1    %2 %")
                               .arg(fTemp1)
                               .arg(fHum1)
                               .arg(fTemp2)
                               .arg(fHum2);

        emit dataReady(longData);

        counter++;
        QThread::msleep(500); // Throttle updates so the GUI remains responsive
    }

    emit finished();
}

