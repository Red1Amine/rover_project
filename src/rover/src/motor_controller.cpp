#include "rover/motor_controller.hpp"

MotorControllerNode::MotorControllerNode() : Node("motor_controller_node")
{
    subscriber_ = this->create_subscription<geometry_msgs::msg::Twist>(
        "cmd_vel", 10, std::bind(&MotorControllerNode::retrieve_velocity, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "MotorControllerNode node started !");
};

void MotorControllerNode::retrieve_velocity(const geometry_msgs::msg::Twist &msg)
{
    velocity_ = msg;
    RCLCPP_INFO(this->get_logger(), "Command received: Move forward at %f m/s", velocity_.linear.x);
}

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<MotorControllerNode>());
    rclcpp::shutdown();
    return 0;
}