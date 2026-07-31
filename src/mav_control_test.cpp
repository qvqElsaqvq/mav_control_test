//
// Created by elsa on 2026/7/31.
//

#include "mav_control_test/mav_control_test.hpp"

MavControlTestNode::MavControlTestNode() : rclcpp::Node("mav_control_test") {
    RCLCPP_INFO(this->get_logger(), "MavControlTestNode init");

    mavros_odom_topic_ = "/mavros/vision_pose/pose";
    mavros_pos_topic_ = "/mavros/setpoint_position/local";
    mavros_cmd_vel_topic_ = "/mavros/setpoint_velocity/cmd_vel";
    mavros_state_topic_ = "/mavros/state";
    mavros_extended_state_topic_ = "/mavros/extended_state";

    mavros_state_sub_ = create_subscription<mavros_msgs::msg::State>(
            mavros_state_topic_, rclcpp::QoS(10),
            std::bind(&MavControlTestNode::mavros_state_callback, this, std::placeholders::_1));
    mavros_extended_state_sub_ = create_subscription<mavros_msgs::msg::ExtendedState>(
        mavros_extended_state_topic_, rclcpp::QoS(10),
        [this](mavros_msgs::msg::ExtendedState::SharedPtr msg) {
            // RCLCPP_INFO(get_logger(), "receive extended state:");
        });
    //发布给飞控的定点信息
    mavros_odom_pub_ = create_publisher<geometry_msgs::msg::PoseStamped>(mavros_odom_topic_, rclcpp::QoS(10));
    mavros_cmd_vel_pub_ = create_publisher<geometry_msgs::msg::TwistStamped>(mavros_cmd_vel_topic_, rclcpp::QoS(10));
    mavros_pos_pub_ = create_publisher<geometry_msgs::msg::PoseStamped>(mavros_pos_topic_, rclcpp::QoS(10));

    tfbuffer_ = std::make_unique<tf2_ros::Buffer>(this->get_clock());
    tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tfbuffer_);

    auto period_ms = std::chrono::milliseconds(static_cast<int64_t>(20.0)); // 50hz
    auto mavros_odom_period = std::chrono::milliseconds(static_cast<int64_t>(33.3)); // 30hz
    // publish_timer_ = create_wall_timer(period_ms, std::bind(&MavControlTestNode::publish_tick, this));
    mavros_odom_pub_timer_ = this->create_wall_timer(mavros_odom_period,
                                                     std::bind(&MavControlTestNode::timer_callback, this));

    RCLCPP_INFO(this->get_logger(), "MavControlTestNode start");
}

void MavControlTestNode::timer_callback() {
    geometry_msgs::msg::TransformStamped map_to_base_link;
    try {
        map_to_base_link = tfbuffer_->lookupTransform("map", "base_link", rclcpp::Time(),
                                                      rclcpp::Duration::from_seconds(0.5));
    } catch (tf2::TransformException ex) {
        RCLCPP_ERROR(this->get_logger(), "%s", ex.what());
        return;
    }

    geometry_msgs::msg::PoseStamped pose;
    pose.header.frame_id = "base_link";
    pose.header.stamp = this->get_clock()->now();
    pose.pose.position.x = map_to_base_link.transform.translation.x;
    pose.pose.position.y = map_to_base_link.transform.translation.y;
    pose.pose.position.z = map_to_base_link.transform.translation.z;

    if(map_to_base_link.transform.rotation.w < 0.0) {
        pose.pose.orientation.x = - map_to_base_link.transform.rotation.x;
        pose.pose.orientation.y = - map_to_base_link.transform.rotation.y;
        pose.pose.orientation.z = - map_to_base_link.transform.rotation.z;
        pose.pose.orientation.w = - map_to_base_link.transform.rotation.w;
    }else {
        pose.pose.orientation.x = map_to_base_link.transform.rotation.x;
        pose.pose.orientation.y = map_to_base_link.transform.rotation.y;
        pose.pose.orientation.z = map_to_base_link.transform.rotation.z;
        pose.pose.orientation.w = map_to_base_link.transform.rotation.w;
    }
    mavros_odom_pub_->publish(pose);
    RCLCPP_INFO(this->get_logger(), "send to mavros position: x=%lf, y=%lf, z=%lf", pose.pose.position.x,
                pose.pose.position.y, pose.pose.position.z);
}

void MavControlTestNode::publish_tick() {
    // geometry_msgs::msg::TwistStamped out;
    // out.header.stamp = this->now();
    // out.header.frame_id = "odom";
    // out.twist.linear.x = 1.0;
    // out.twist.linear.y = 1.0;
    // out.twist.linear.z = 0.0;
    // out.twist.angular.x = 0.0;
    // out.twist.angular.y = 0.0;
    // out.twist.angular.z = 0.0;
    // mavros_cmd_vel_pub_->publish(out); // 发布目标速度
    // RCLCPP_INFO(this->get_logger(), "publish target vel: vx=%lf, vy=%lf, vz=%lf", out.twist.linear.x,
    //     out.twist.linear.y, out.twist.linear.z);

    geometry_msgs::msg::PoseStamped out_pos;
    out_pos.header.stamp = this->now();
    out_pos.header.frame_id = "odom";
    out_pos.pose.position.x = 0.0;
    out_pos.pose.position.y = 0.0;
    out_pos.pose.position.z = 2.0;
    out_pos.pose.orientation.x = 0.0;
    out_pos.pose.orientation.y = 0.0;
    out_pos.pose.orientation.z = 0.0;
    out_pos.pose.orientation.w = 1.0;
    mavros_pos_pub_->publish(out_pos);
    RCLCPP_INFO(this->get_logger(), "publish target pos: x=%lf, y=%lf, z=%lf", out_pos.pose.position.x,
        out_pos.pose.position.y, out_pos.pose.position.z);
}

void MavControlTestNode::mavros_state_callback(const mavros_msgs::msg::State::SharedPtr msg) {
    connected_ = msg->connected;
    armed_ = msg->armed;
    mode_ = msg->mode;
    RCLCPP_INFO(this->get_logger(), "------------------------------------------");
    RCLCPP_INFO(this->get_logger(), "if_connected = %d, if_armed = %d", connected_, armed_);
    RCLCPP_INFO(get_logger(), "state receive info: %s", msg->mode.c_str());
    RCLCPP_INFO(this->get_logger(), "------------------------------------------");
}
