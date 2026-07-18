#include <iostream>
#include "TCPServer.h"
#include <cstdlib>
#include <ctime>



int main(){

    std::srand(std::time(nullptr));

    TCPServer server(8080);

    server.start();

   



    return 0;

}