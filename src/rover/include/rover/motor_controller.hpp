#pragma once

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

class MotorControllerNode : public rclcpp::Node
{
    public:
        MotorControllerNode();

    private:
        void retrieve_velocity(const geometry_msgs::msg::Twist &msg);

        rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr subscriber_;
        geometry_msgs::msg::Twist velocity_;
        
};