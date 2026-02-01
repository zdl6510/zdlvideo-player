#ifndef TESTHTTP_H
#define TESTHTTP_H
#include "../netclient/network.h"


void testHelloRequst(network::NetClient& httpClient)
{
    // LOG() << "get there";
    httpClient.hello();
}
void testPingRequst(network::NetClient& httpClient)
{
    // LOG() << "get there";
    httpClient.ping();
}
#endif // TESTHTTP_H
