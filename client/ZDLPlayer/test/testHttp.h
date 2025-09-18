#ifndef TESTHTTP_H
#define TESTHTTP_H
#include "../netclient/network.h"
void testHelloRequst()
{
    static network::NetClient httpClient;
    // LOG() << "get there";
    httpClient.hello();
}
#endif // TESTHTTP_H
