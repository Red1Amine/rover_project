#include "rover/teleop.hpp"

using namespace std::chrono_literals;

TeleopNode::TeleopNode() : Node("teleop_node")
{
    this->declare_parameter<double>("max_velocity_ms", 1.5);

    subscriber_ = this->create_subscription<sensor_msgs::msg::Joy>("joy", 10, std::bind(&TeleopNode::retrieve_xbox_controller_cmd, this, std::placeholders::_1));

    // We will publish on the "cmd_vel" (command velocity) topic
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10); // 10 elements in the queue
    
    RCLCPP_INFO(this->get_logger(), "Teleop node started. Ready to move!");
}

void TeleopNode::retrieve_xbox_controller_cmd(const sensor_msgs::msg::Joy &joy_msg)
{
    double right_trigger_value = joy_msg.axes[5];
    double left_trigger_value = joy_msg.axes[2];
    double left_joystick_value = joy_msg.axes[0];

    double max_velocity_ms = this->get_parameter("max_velocity_ms").as_double();
    auto message = geometry_msgs::msg::Twist();

    message.linear.x = compute_velocity_cmd_ms(right_trigger_value, left_trigger_value, max_velocity_ms); 
    message.angular.z = compute_angle_cmd_rad(left_joystick_value);
    
    publisher_->publish(message);
}

double TeleopNode::compute_velocity_cmd_ms(double right_trigger_value, double left_trigger_value, double max_velocity_ms) const
{
    double forward_velocity_ms = max_velocity_ms * (-right_trigger_value + 1) / 2 ;
    double backward_velocity_ms = max_velocity_ms * (left_trigger_value - 1) / 2 ;

    return forward_velocity_ms + backward_velocity_ms;
}

double TeleopNode::compute_angle_cmd_rad(double left_joystick_value) const { return 1.5 * left_joystick_value; }

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TeleopNode>());
    rclcpp::shutdown();
    return 0;
}