#include "rover/teleop.hpp"

using namespace std::chrono_literals;

TeleopNode::TeleopNode() : Node("teleop_node")
{
    this->declare_parameter<double>("default_speed", 1.0);

    // We will publish on the "cmd_vel" (command velocity) topic
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10); // 10 elements in the queue
    
    // Create a timer that triggers every 500 milliseconds
    timer_ = this->create_wall_timer(
        500ms, std::bind(&TeleopNode::send_velocity, this));
        
    RCLCPP_INFO(this->get_logger(), "Teleop node started. Ready to move!");
}

void TeleopNode::send_velocity()
{
    double current_speed = this->get_parameter("default_speed").as_double();

    auto message = geometry_msgs::msg::Twist();
    // Ask the rover to move forward in a straight line
    message.linear.x = current_speed; 
    message.angular.z = 0.0;
    
    publisher_->publish(message);
    RCLCPP_INFO(this->get_logger(), "Command sent: Move forward at %f m/s", current_speed);
}

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TeleopNode>());
    rclcpp::shutdown();
    return 0;
}