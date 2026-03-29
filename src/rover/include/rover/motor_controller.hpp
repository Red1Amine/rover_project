#pragma once

#include <map>
#include <string>
#include <chrono>
using namespace std::chrono_literals;

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include <tf2/LinearMath/Quaternion.h>

class MotorControllerNode : public rclcpp::Node
{
    public:
        MotorControllerNode();

    private:
        void retrieve_cmd(const geometry_msgs::msg::Twist &msg);
        void cmd_callback();
        void manage_broadcaste();
        void retrieve_rover_parameters();
        void update_wheel_angles(const double right_angle, const double left_angle);

        rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr subscriber_;
        geometry_msgs::msg::Twist cmd_;

        rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr publisher_;
        rclcpp::TimerBase::SharedPtr timer_;

        std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
        
        std::map<std::string, double> wheel_angles = 
        {
            {"front_right_wheel_joint", 0.0},
            {"front_left_wheel_joint", 0.0},
            {"back_right_wheel_joint", 0.0},
            {"back_left_wheel_joint", 0.0}
        };

        const std::chrono::duration<double> time_step_s = 0.05s;
        double x_ = 0.0;
        double y_ = 0.0;
        double theta_ = 0.0;
        double wheel_radius_ = 0.0;
        double distance_wheels_ = 0.0;
};