<<<<<<< HEAD
#ifndef CONSTANTS_H
#define CONSTANTS_H
=======
#ifndef CONTANTS_H
#define CONTANTS_H
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1

#include <QtGlobal>

namespace Constants
<<<<<<< HEAD
{
    // 网络端口
    const quint16 TCP_PORT  = 12345;
    const quint16 UDP_PORT  = 40816;

    // 协议
    const int PROTOCOL_VERSION = 1;
    static constexpr const char* PROTOCOL_NAME = "PIMP";

    // 设备发现
    const int BROADCAST_INTERVAL_MS = 5000;   // 广播间隔 5s
    const int DEVICE_TIMEOUT_MS     = 15000;  // 超过 15s 没收到广播，判定设备离线

    // 传输
    const qint64 CHUNK_SIZE = 64 * 1024;      // 每块 64KB
}

#endif // CONSTANTS_H
=======
{ 
    const quint16 TCP_PORT = 12345;
    const quint16 UDP_PORT = 40816;
    const int PROTOCOL_VERSION = 1; 
    static constexpr const char* PROTOCOL_NAME = "PIMP";
};

#endif //CONTANTS_H
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
