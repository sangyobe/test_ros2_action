#include "fibonacci_action_client.h"
#include <iostream>
#include <functional>
#include <future>
#include <memory>
#include <string>
#include <sstream>

FibonacciActionClient::FibonacciActionClient(const rclcpp::NodeOptions &options)
: Node("fibonacci_action_client", options)
{
    RCLCPP_INFO(this->get_logger(), "Starting FibonacciActionClient");

    this->fibonacci_client_ = rclcpp_action::create_client<action_interface::action::Fibonacci>(
        this,
        "fibonacci"
    );

    this->timer_ = this->create_wall_timer(
        std::chrono::milliseconds(500),
        std::bind(&FibonacciActionClient::send_goal, this)
    );
}

FibonacciActionClient::~FibonacciActionClient()
{

}


void FibonacciActionClient::send_goal()
{
    this->timer_->cancel();

    if (!this->fibonacci_client_->wait_for_action_server(std::chrono::seconds(10)))
    {
        RCLCPP_ERROR(this->get_logger(), "Action server not available after waiting");
        rclcpp::shutdown();
    }

    auto goal_msg = action_interface::action::Fibonacci::Goal();
    goal_msg.order = 10;

    RCLCPP_INFO(this->get_logger(), "Sending goal");
    auto send_goal_options = rclcpp_action::Client<action_interface::action::Fibonacci>::SendGoalOptions();
    send_goal_options.goal_response_callback = std::bind(&FibonacciActionClient::goal_response_callback, this, std::placeholders::_1);
    send_goal_options.feedback_callback = std::bind(&FibonacciActionClient::feedback_callback, this, std::placeholders::_1, std::placeholders::_2);
    send_goal_options.result_callback = std::bind(&FibonacciActionClient::result_callback, this, std::placeholders::_1);
    this->fibonacci_client_->async_send_goal(goal_msg, send_goal_options);
}

void FibonacciActionClient::goal_response_callback(const rclcpp_action::ClientGoalHandle<action_interface::action::Fibonacci>::SharedPtr & goal_handle)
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

void FibonacciActionClient::feedback_callback(rclcpp_action::ClientGoalHandle<action_interface::action::Fibonacci>::SharedPtr, const std::shared_ptr<const action_interface::action::Fibonacci::Feedback> feedback)
{
    std::stringstream ss;
    ss << "Next number in sequence received: ";
    for (auto number : feedback->partial_sequence)
    {
        ss << number << " ";
    }
    RCLCPP_INFO(this->get_logger(), ss.str().c_str());
}

void FibonacciActionClient::result_callback(const rclcpp_action::ClientGoalHandle<action_interface::action::Fibonacci>::WrappedResult & result)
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
    ss << "Result received: ";
    for (auto number : result.result->sequence)
    {
        ss << number << " ";
    }
    RCLCPP_INFO(this->get_logger(), ss.str().c_str());
    rclcpp::shutdown();
}