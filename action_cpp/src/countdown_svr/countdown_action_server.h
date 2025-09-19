#ifndef __COUNTDOWN_ACTION_SERVER_H__
#define __COUNTDOWN_ACTION_SERVER_H__

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "action_interface/action/countdown.hpp"

class CountdownActionServer : public rclcpp::Node
{
public:
    explicit CountdownActionServer(const rclcpp::NodeOptions &options = rclcpp::NodeOptions());
    ~CountdownActionServer();

private:
    rclcpp_action::GoalResponse handle_goal(
        const rclcpp_action::GoalUUID &uuid,
        std::shared_ptr<const action_interface::action::Countdown::Goal> goal
    );

    rclcpp_action::CancelResponse handle_cancel(
        const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Countdown>> goal_handle
    );

    void handle_accepted(const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Countdown>> goal_handle);

    void execute(const std::shared_ptr<rclcpp_action::ServerGoalHandle<action_interface::action::Countdown>> goal_handle);

private:
    rclcpp_action::Server<action_interface::action::Countdown>::SharedPtr countdown_server_;

};

#endif // __COUNTDOWN_ACTION_SERVER_H__