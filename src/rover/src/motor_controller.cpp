#include "rover/motor_controller.hpp"
#include <urdf/model.h>
#include <math.h>

MotorControllerNode::MotorControllerNode() : Node("motor_controller_node")
{
    retrieve_rover_parameters();
    subscriber_ = this->create_subscription<geometry_msgs::msg::Twist>(
        "cmd_vel", 10, std::bind(&MotorControllerNode::retrieve_cmd, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "MotorControllerNode node started !");

    publisher_ = this->create_publisher<sensor_msgs::msg::JointState>("joint_states", 10);
    timer_ = this->create_wall_timer(time_step_s, std::bind(&MotorControllerNode::cmd_callback, this));
    tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this); // ca sert a quoi de mettre *this?
};

void MotorControllerNode::retrieve_cmd(const geometry_msgs::msg::Twist &msg)
{
    cmd_ = msg;
}

void MotorControllerNode::retrieve_rover_parameters()
{
    // 1. Récupérer le texte de l'URDF depuis le Launch file
    this->declare_parameter<std::string>("robot_description", "");
    std::string urdf_string = this->get_parameter("robot_description").as_string();

    // 2. Initialiser le parseur
    urdf::Model model;
    if (model.initString(urdf_string)) {
        RCLCPP_INFO(this->get_logger(), "URDF successfully parsed!");

        // 3. Calculer distance_wheels_ (La distance Y entre la roue gauche et la roue droite)
        auto left_joint = model.getJoint("front_left_wheel_joint");
        auto right_joint = model.getJoint("front_right_wheel_joint");
        if (left_joint && right_joint) {
            // On soustrait les deux positions sur l'axe Y et on prend la valeur absolue
            distance_wheels_ = std::abs(left_joint->parent_to_joint_origin_transform.position.y - 
                          right_joint->parent_to_joint_origin_transform.position.y);
            RCLCPP_INFO(this->get_logger(), "Extracted Wheel Separation (L): %f", distance_wheels_);
        }

        // 4. Calculer wheel_radius_ (Le rayon du cylindre de la roue)
        auto wheel_link = model.getLink("front_left_wheel");
        if (wheel_link && wheel_link->visual && wheel_link->visual->geometry) {
            // On vérifie que c'est bien un cylindre avant de lire son rayon
            if (wheel_link->visual->geometry->type == urdf::Geometry::CYLINDER) {
                auto cylinder = std::dynamic_pointer_cast<urdf::Cylinder>(wheel_link->visual->geometry);
                if (cylinder) {
                    wheel_radius_ = cylinder->radius;
                    RCLCPP_INFO(this->get_logger(), "Extracted Wheel Radius (R): %f", wheel_radius_);
                }
            }
        }
    } else {
        RCLCPP_WARN(this->get_logger(), "Failed to parse URDF. Using default R and L.");
    }
}

void MotorControllerNode::cmd_callback()
{
    double velocity_ms = cmd_.linear.x;
    double delta_rad = cmd_.angular.z;
    double dt_s = time_step_s.count();

    double right_velocity_ms = velocity_ms * (cos(delta_rad) + sin(delta_rad));
    double left_velocity_ms = velocity_ms * (cos(delta_rad) - sin(delta_rad));

    double delta_right_wheel_angle_rad = right_velocity_ms * dt_s / wheel_radius_;
    double delta_left_wheel_angle_rad = left_velocity_ms * dt_s / wheel_radius_;

    update_wheel_angles(delta_right_wheel_angle_rad, delta_left_wheel_angle_rad);

    double actual_velocity_ms = (right_velocity_ms + left_velocity_ms) / 2.0;
    double actual_omega_rad = (right_velocity_ms - left_velocity_ms) / distance_wheels_;

    theta_ += actual_omega_rad * dt_s;
    x_ += actual_velocity_ms * cos(theta_) * dt_s;
    y_ += actual_velocity_ms * sin(theta_) * dt_s;

    manage_broadcaste();
}

void MotorControllerNode::update_wheel_angles(const double right_angle, const double left_angle)
{
    auto msg = sensor_msgs::msg::JointState();
    msg.header.stamp = this->now();
    msg.name = 
        {
            "front_right_wheel_joint", 
            "front_left_wheel_joint", 
            "back_right_wheel_joint", 
            "back_left_wheel_joint"
        };

    wheel_angles["front_right_wheel_joint"] += right_angle;
    wheel_angles["back_right_wheel_joint"] += right_angle;
    wheel_angles["front_left_wheel_joint"] += left_angle;
    wheel_angles["back_left_wheel_joint"] += left_angle;

    msg.position = 
        {
            wheel_angles["front_right_wheel_joint"], 
            wheel_angles["front_left_wheel_joint"], 
            wheel_angles["back_right_wheel_joint"],
            wheel_angles["back_left_wheel_joint"]
        };

    publisher_->publish(msg);
}

void MotorControllerNode::manage_broadcaste()
{
    // 1. Créer le message
    geometry_msgs::msg::TransformStamped t;

    // 2. Remplir l'en-tête (Header)
    t.header.stamp = this->now();
    t.header.frame_id = "odom";         // Le repère parent (le monde)
    t.child_frame_id = "chassis"; // Le repère enfant (le robot)

    // 3. Remplir la translation (Position X, Y, Z)
    t.transform.translation.x = x_; // Ta variable x_
    t.transform.translation.y = y_; // Ta variable y_
    t.transform.translation.z = 0.0; // Le robot reste collé au sol

    // 4. Remplir la rotation (C'est ici que la magie opère !)
    // ROS 2 utilise des Quaternions (une bête mathématique à 4 dimensions) pour les rotations.
    // Heureusement, tf2 fait la conversion depuis nos angles normaux (Roll, Pitch, Yaw) :
    tf2::Quaternion q;
    q.setRPY(0, 0, theta_); // Roll=0, Pitch=0, Yaw=theta_

    t.transform.rotation.x = q.x();
    t.transform.rotation.y = q.y();
    t.transform.rotation.z = q.z();
    t.transform.rotation.w = q.w();

    // 5. Envoyer le message sur le réseau !
    tf_broadcaster_->sendTransform(t);
}

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<MotorControllerNode>());
    rclcpp::shutdown();
    return 0;
}