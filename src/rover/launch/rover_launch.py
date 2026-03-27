import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():

    # Get the exact path to the URDF file
    urdf_file_path = os.path.join(
        get_package_share_directory('rover'),
        'urdf',
        'rover.urdf'
    )

    # Read the URDF file content as a string
    with open(urdf_file_path, 'r') as file:
        robot_description_content = file.read()

    return LaunchDescription([
        # Launch the teleop node
        Node(
            package='rover',
            executable='teleop_node',
            name='teleop_node',
            output='screen'
        ),
        
        # Launch the motor controller node
        Node(
            package='rover',
            executable='motor_controller_node',
            name='motor_controller_node',
            output='screen',
            parameters=[{'robot_description': robot_description_content}]
        ),

        # --- The 3D Visualization Nodes ---
        # Broadcast the robot skeleton to the ROS 2 network
        Node(
            package='robot_state_publisher',
            executable='robot_state_publisher',
            name='robot_state_publisher',
            output='screen',
            parameters=[{'robot_description': robot_description_content}]
        ),
        
        # Open the RViz2 3D Viewer
        Node(
            package='rviz2',
            executable='rviz2',
            name='rviz2',
            output='screen'
        )

        # # Publish default angles for moving joints
        # Node(
        #     package='joint_state_publisher_gui',
        #     executable='joint_state_publisher_gui',
        #     name='joint_state_publisher_gui'
        # )
    ])