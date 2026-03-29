#pragma once
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "sensor_msgs/msg/joy.hpp"

class TeleopNode : public rclcpp::Node
{
    public:
        TeleopNode();

    private:
        void retrieve_xbox_controller_cmd(const sensor_msgs::msg::Joy &msg);
        double compute_velocity_cmd_ms(double right_trigger_value, double left_trigger_value, double max_velocity_ms) const;
        double compute_angle_cmd_rad(double left_joystick_value) const;

        rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
        rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr subscriber_;
};