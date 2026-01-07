#include "fibonacci_action_server.h"
#include <iostream>

FibonacciActionServer::FibonacciActionServer(const rclcpp::NodeOptions &options)
: Node("fibonacci_action_server", options)
{
    RCLCPP_INFO(this->get_logger(), "Starting FibonacciActionServer");

    this->fibonacci_server_ = rclcpp_action::create_server<action_interface::action::Fibonacci>(
        this,
        "fibonacci",
        std::bind(&FibonacciActionServer::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
        std::bind(&FibonacciActionServer::handle_cancel, this, std::placeholders::_1),
        std::bind(&FibonacciActionServer::handle_accepted, this, std::placeholders::_1)
    );
}

FibonacciActionServer::~FibonacciActionServer()
{

}

rclcpp_action::GoalResponse FibonacciActionServer::handle_goal(
    [[maybe_unused]] const rclcpp_action::GoalUUID &uuid,
    [[maybe_unused]] std::shared_ptr<const action_interface::action::Fibonacci::Goal> goal
)
{
    RCLCPP_INFO(this->get_logger(), "FibonacciActionServer::handle_goal() with order %d", goal->order);
    (void)uuid;
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;

}

rclcpp_action::CancelResponse FibonacciActionServer::handle_cancel(
    [[maybe_unused]] const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Fibonacci>> goal_handle
)
{
    RCLCPP_INFO(this->get_logger(), "FibonacciActionServer::handle_cancel()");
    (void)goal_handle;
    return rclcpp_action::CancelResponse::ACCEPT;
}

void FibonacciActionServer::handle_accepted(
    [[maybe_unused]] const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Fibonacci>> goal_handle
)
{
    RCLCPP_INFO(this->get_logger(), "FibonacciActionServer::handle_accepted()");
    // this needs to return quickly to avoid blocking the executor, so spin up a new thread
    std::thread{std::bind(&FibonacciActionServer::execute, this, goal_handle)}.detach();
}

void FibonacciActionServer::execute(
    [[maybe_unused]] const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Fibonacci>> goal_handle
)
{
    RCLCPP_INFO(this->get_logger(), "FibonacciActionServer::execute()");

    rclcpp::Rate loop_rate(1);

    auto goal = goal_handle->get_goal();
    auto feedback = std::make_shared<action_interface::action::Fibonacci::Feedback>();
    auto &sequence = feedback->partial_sequence;
    sequence.push_back(0);
    sequence.push_back(1);
    auto result = std::make_shared<action_interface::action::Fibonacci::Result>();

    for (int i = 1; (i < goal->order) && rclcpp::ok(); ++i)
    {
        // check if there is a cancel request
        if (goal_handle->is_canceling())
        {
            result->sequence = sequence;
            goal_handle->canceled(result);
            RCLCPP_INFO(this->get_logger(), "Goal canceled");
            return;
        }
        // update sequence
        sequence.push_back(sequence[i] + sequence[i-1]);
        // publish feedback
        goal_handle->publish_feedback(feedback);
        RCLCPP_INFO(this->get_logger(), "Publish feedback");
        loop_rate.sleep();
    }

    // check if goal is done
    if (rclcpp::ok())
    {
        result->sequence = sequence;
        goal_handle->succeed(result);
        RCLCPP_INFO(this->get_logger(), "Goal succeeded");
    }
}