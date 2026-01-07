#include "countdown_action_server.h"
#include <iostream>
#include <sstream>

CountdownActionServer::CountdownActionServer(const rclcpp::NodeOptions &options)
: Node("countdown_action_server", options)
{
    RCLCPP_INFO(this->get_logger(), "Starting CountdownActionServer");

    this->countdown_server_ = rclcpp_action::create_server<action_interface::action::Countdown>(
        this,
        "countdown",
        std::bind(&CountdownActionServer::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
        std::bind(&CountdownActionServer::handle_cancel, this, std::placeholders::_1),
        std::bind(&CountdownActionServer::handle_accepted, this, std::placeholders::_1)
    );
}

CountdownActionServer::~CountdownActionServer()
{

}

rclcpp_action::GoalResponse CountdownActionServer::handle_goal(
    [[maybe_unused]] const rclcpp_action::GoalUUID &uuid,
    [[maybe_unused]] std::shared_ptr<const action_interface::action::Countdown::Goal> goal
)
{
    RCLCPP_INFO(this->get_logger(), "CountdownActionServer::handle_goal()");
    (void)uuid;
    (void)goal;
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;

}

rclcpp_action::CancelResponse CountdownActionServer::handle_cancel(
    [[maybe_unused]] const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Countdown>> goal_handle
)
{
    RCLCPP_INFO(this->get_logger(), "CountdownActionServer::handle_cancel()");
    return rclcpp_action::CancelResponse::ACCEPT;

}

void CountdownActionServer::handle_accepted(
    [[maybe_unused]] const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Countdown>> goal_handle
)
{
    RCLCPP_INFO(this->get_logger(), "CountdownActionServer::handle_accepted()");
    std::thread{std::bind(&CountdownActionServer::execute, this, goal_handle)}.detach();

}

void CountdownActionServer::execute(
    [[maybe_unused]] const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Countdown>> goal_handle
)
{
    RCLCPP_INFO(this->get_logger(), "CountdownActionServer::execute()");

    rclcpp::Rate loop_rate(1);

    auto goal = goal_handle->get_goal();
    auto feedback = std::make_shared<action_interface::action::Countdown::Feedback>();
    auto result = std::make_shared<action_interface::action::Countdown::Result>();

    for (int32_t n = goal->number; n > 0; n--)
    {
        feedback->feedback = n;
        goal_handle->publish_feedback(feedback);
        std::stringstream ss;
        ss << "Publish feedback: " << n << std::endl;
        RCLCPP_INFO(this->get_logger(), ss.str().c_str());
        loop_rate.sleep();
    }

    if (rclcpp::ok())
    {
        result->result = 0;
        goal_handle->succeed(result);
        RCLCPP_INFO(this->get_logger(), "Goal succeeded");
    }
    else
    {
        result->result = -1;
        goal_handle->abort(result);
        RCLCPP_INFO(this->get_logger(), "Goal failed");
    }
}