#ifndef __FIBONACCI_ACTION_SERVER_H__
#define __FIBONACCI_ACTION_SERVER_H__

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "action_interface/action/fibonacci.hpp"

class FibonacciActionServer : public rclcpp::Node
{
public:
    explicit FibonacciActionServer(const rclcpp::NodeOptions &options = rclcpp::NodeOptions());
    ~FibonacciActionServer();

private:
    rclcpp_action::GoalResponse handle_goal(
        const rclcpp_action::GoalUUID &uuid,
        std::shared_ptr<const action_interface::action::Fibonacci::Goal> goal
    );

    rclcpp_action::CancelResponse handle_cancel(
        const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Fibonacci>> goal_handle
    );

    void handle_accepted(const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Fibonacci>> goal_handle);

    void execute(const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Fibonacci>> goal_handle);

private:
    rclcpp_action::Server<action_interface::action::Fibonacci>::SharedPtr fibonacci_server_;

};

#endif // __FIBONACCI_ACTION_SERVER_H__