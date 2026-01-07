#include "rclcpp/rclcpp.hpp"
#include "countdown_action_client.h"

int main(int argc, const char *argv[])
{
    rclcpp::init(argc, argv);
    // std::shared_ptr<CountdownActionClient> client = std::make_shared<CountdownActionClient>();
    // client->send_goal(10);
    // rclcpp::spin();
    rclcpp::spin(std::make_shared<CountdownActionClient>());
    rclcpp::shutdown();

    return 0;
}