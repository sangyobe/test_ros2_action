#include "countdown_action_client.h"
#include <iostream>
#include <functional>
#include <future>
#include <memory>
#include <string>
#include <sstream>

CountdownActionClient::CountdownActionClient(const rclcpp::NodeOptions &options)
: Node("countdown_action_client", options)
{
    RCLCPP_INFO(this->get_logger(), "Starting CountdownActionClient");

    this->countdown_client_ = rclcpp_action::create_client<action_interface::action::Countdown>(
        this,
        "countdown"
    );

    this->timer_ = this->create_wall_timer(
        std::chrono::milliseconds(500),
        std::bind(&CountdownActionClient::send_goal, this)
    );
}

CountdownActionClient::~CountdownActionClient()
{

}


void CountdownActionClient::send_goal()
{
    this->timer_->cancel();

    if (!this->countdown_client_->wait_for_action_server(std::chrono::seconds(10)))
    {
        RCLCPP_ERROR(this->get_logger(), "Action server not available after waiting");
        rclcpp::shutdown();
    }

    auto goal_msg = action_interface::action::Countdown::Goal();
    goal_msg.number = 10;

    RCLCPP_INFO(this->get_logger(), "Sending goal");
    auto send_goal_options = rclcpp_action::Client<action_interface::action::Countdown>::SendGoalOptions();
    send_goal_options.goal_response_callback = std::bind(&CountdownActionClient::goal_response_callback, this, std::placeholders::_1);
    send_goal_options.feedback_callback = std::bind(&CountdownActionClient::feedback_callback, this, std::placeholders::_1, std::placeholders::_2);
    send_goal_options.result_callback = std::bind(&CountdownActionClient::result_callback, this, std::placeholders::_1);
    this->countdown_client_->async_send_goal(goal_msg, send_goal_options);
}

void CountdownActionClient::goal_response_callback(const rclcpp_action::ClientGoalHandle<action_interface::action::Countdown>::SharedPtr & goal_handle)
{
    if (!goal_handle)
    {
        RCLCPP_ERROR(this->get_logger(), "Goal was rejected by server");
    }
    else
    {
        RCLCPP_INFO(this->get_logger(), "Goal accepted by server, waiting for result");
    }
}

void CountdownActionClient::feedback_callback(rclcpp_action::ClientGoalHandle<action_interface::action::Countdown>::SharedPtr, const std::shared_ptr<const action_interface::action::Countdown::Feedback> feedback)
{
    std::stringstream ss;
    ss << "Feedback received: " << feedback->feedback << std::endl;
    RCLCPP_INFO(this->get_logger(), ss.str().c_str());
}

void CountdownActionClient::result_callback(const rclcpp_action::ClientGoalHandle<action_interface::action::Countdown>::WrappedResult & result)
{
    switch (result.code)
    {
        case rclcpp_action::ResultCode::SUCCEEDED:
            RCLCPP_INFO(this->get_logger(), "Goal succeeded!");
            break;
        case rclcpp_action::ResultCode::ABORTED:
            RCLCPP_INFO(this->get_logger(), "Goal was aborted!");
            return;
        case rclcpp_action::ResultCode::CANCELED:
            RCLCPP_INFO(this->get_logger(), "Goal was canceled!");
            return;
        default:
            RCLCPP_INFO(this->get_logger(), "Unknown result code!");
            return;
    }

    std::stringstream ss;
    ss << "Result received: " << result.result->result << std::endl;
    RCLCPP_INFO(this->get_logger(), ss.str().c_str());
    rclcpp::shutdown();
}