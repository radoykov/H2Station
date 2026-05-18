#include <rabbitmq-c/amqp.h>
#include <rabbitmq-c/tcp_socket.h>
#include <iostream>

int main() {
    amqp_connection_state_t conn = amqp_new_connection();
    amqp_socket_t *socket = amqp_tcp_socket_new(conn);

    if (amqp_socket_open(socket, "localhost", 5672)) {
        std::cerr << "Cannot open socket" << std::endl;
        return 1;
    }

    std::cout << "Connected to RabbitMQ for H2 Station Simulation!" << std::endl;

    amqp_destroy_connection(conn);
    return 0;
}