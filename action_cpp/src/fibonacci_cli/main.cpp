#include "rclcpp/rclcpp.hpp"
#include "fibonacci_action_client.h"

int main(int argc, const char *argv[])
{
    rclcpp::init(argc, argv);
    // std::shared_ptr<FibonacciActionClient> client = std::make_shared<FibonacciActionClient>();
    // client->send_goal(10);
    // rclcpp::spin();
    rclcpp::spin(std::make_shared<FibonacciActionClient>());
    rclcpp::shutdown();

    return 0;
}