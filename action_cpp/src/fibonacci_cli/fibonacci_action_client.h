#ifndef __FIBONACCI_ACTION_CLIENT_H__
#define __FIBONACCI_ACTION_CLIENT_H__

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "action_interface/action/fibonacci.hpp"

class FibonacciActionClient : public rclcpp::Node
{
public:
    explicit FibonacciActionClient(const rclcpp::NodeOptions &options = rclcpp::NodeOptions());
    ~FibonacciActionClient();

    void send_goal();

private:
    void goal_response_callback(const rclcpp_action::ClientGoalHandle<action_interface::action::Fibonacci>::SharedPtr & goal_handle);
    void feedback_callback(rclcpp_action::ClientGoalHandle<action_interface::action::Fibonacci>::SharedPtr, const std::shared_ptr<const action_interface::action::Fibonacci::Feedback> feedback);
    void result_callback(const rclcpp_action::ClientGoalHandle<action_interface::action::Fibonacci>::WrappedResult & result);

private:
    rclcpp_action::Client<action_interface::action::Fibonacci>::SharedPtr fibonacci_client_;
    rclcpp::TimerBase::SharedPtr timer_;

};

#endif // __FIBONACCI_ACTION_CLIENT_H__