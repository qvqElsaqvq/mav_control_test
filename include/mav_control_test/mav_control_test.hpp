//
// Created by elsa on 2026/7/31.
//

#ifndef MAV_CONTROL_TEST_MAV_CONTROL_TEST_HPP
#define MAV_CONTROL_TEST_MAV_CONTROL_TEST_HPP

#include <algorithm>
#include <chrono>
#include <cmath>
#include <memory>
#include <string>

#include "geometry_msgs/msg/twist_stamped.hpp"
#include "mavros_msgs/msg/extended_state.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "mavros_msgs/msg/state.hpp"
#include "rclcpp/rclcpp.hpp"

#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>

class MavControlTestNode : public rclcpp::Node {
public:
    MavControlTestNode();

    /// 给飞控发送当前定位信息
    void timer_callback();

    void publish_tick();

    void mavros_state_callback(const mavros_msgs::msg::State::SharedPtr msg);

private:
    std::string mavros_odom_topic_;
    std::string mavros_pos_topic_;
    std::string mavros_cmd_vel_topic_;
    std::string mavros_state_topic_;
    std::string mavros_extended_state_topic_;

    // 从 mavros/state 接收的消息
    bool connected_;
    bool armed_;
    std::string mode_;

    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr mavros_odom_pub_;
    rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr mavros_cmd_vel_pub_;
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr mavros_pos_pub_;
    rclcpp::Subscription<mavros_msgs::msg::State>::SharedPtr mavros_state_sub_;
    rclcpp::Subscription<mavros_msgs::msg::ExtendedState>::SharedPtr mavros_extended_state_sub_;

    rclcpp::TimerBase::SharedPtr publish_timer_;
    rclcpp::TimerBase::SharedPtr mavros_odom_pub_timer_;

    std::unique_ptr<tf2_ros::Buffer> tfbuffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_{nullptr};
};

#endif //MAV_CONTROL_TEST_MAV_CONTROL_TEST_HPP
