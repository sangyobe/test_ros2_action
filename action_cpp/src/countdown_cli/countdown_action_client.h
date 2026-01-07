#ifndef __COUNTDOWN_ACTION_CLIENT_H__
#define __COUNTDOWN_ACTION_CLIENT_H__

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "action_interface/action/countdown.hpp"

class CountdownActionClient : public rclcpp::Node
{
public:
    explicit CountdownActionClient(const rclcpp::NodeOptions &options = rclcpp::NodeOptions());
    ~CountdownActionClient();

    void send_goal();

private:
    void goal_response_callback(const rclcpp_action::ClientGoalHandle<action_interface::action::Countdown>::SharedPtr & goal_handle);
    void feedback_callback(rclcpp_action::ClientGoalHandle<action_interface::action::Countdown>::SharedPtr, const std::shared_ptr<const action_interface::action::Countdown::Feedback> feedback);
    void result_callback(const rclcpp_action::ClientGoalHandle<action_interface::action::Countdown>::WrappedResult & result);

private:
    rclcpp_action::Client<action_interface::action::Countdown>::SharedPtr countdown_client_;
    rclcpp::TimerBase::SharedPtr timer_;

};

#endif // __COUNTDOWN_ACTION_CLIENT_H__