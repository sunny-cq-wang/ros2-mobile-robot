from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():

    robot_controller = Node(
        package='my_robot_pkg',
        executable='robot_controller',
        name='robot_controller',
        parameters=[{
            'linear_speed': 1.5, 
            'angular_speed': 2.0
        }]
    )

    return LaunchDescription([
        robot_controller
    ])