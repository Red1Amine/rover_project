#include "rover/teleop.hpp"

using namespace std::chrono_literals;

TeleopNode::TeleopNode() : Node("teleop_node")
{
    this->declare_parameter<double>("velocity_ms", 1.0);
    this->declare_parameter<double>("theta_rad", 0.0);

    // We will publish on the "cmd_vel" (command velocity) topic
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10); // 10 elements in the queue
    
    // Create a timer that triggers every 500 milliseconds
    timer_ = this->create_wall_timer(
        50ms, std::bind(&TeleopNode::send_velocity, this));
        
    RCLCPP_INFO(this->get_logger(), "Teleop node started. Ready to move!");
}

void TeleopNode::send_velocity()
{
    double current_speed = this->get_parameter("velocity_ms").as_double();
    double angle = this->get_parameter("theta_rad").as_double();

    auto message = geometry_msgs::msg::Twist();
    // Ask the rover to move forward in a straight line
    message.linear.x = current_speed; 
    message.angular.z = angle;
    
    publisher_->publish(message);
}

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TeleopNode>());
    rclcpp::shutdown();
    return 0;
}