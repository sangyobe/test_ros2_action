#include "rclcpp/rclcpp.hpp"
#include "fibonacci_action_server.h"

int main(int argc, const char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<FibonacciActionServer>());
    rclcpp::shutdown();

    return 0;
}