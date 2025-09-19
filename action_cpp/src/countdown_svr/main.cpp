#include "rclcpp/rclcpp.hpp"
#include "countdown_action_server.h"

int main(int argc, const char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<CountdownActionServer>());
    rclcpp::shutdown();

    return 0;
}