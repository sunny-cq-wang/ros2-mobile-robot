from launch import LaunchDescription
from launch_ros.actions import Node

from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration


def generate_launch_description():

    linear_speed_arg = DeclareLaunchArgument(
        'linear_speed',
        default_value='1.5',
        description='Robot linear speed (m/s)'
    )

    angular_speed_arg = DeclareLaunchArgument(
        'angular_speed',
        default_value='2.0',
        description='Robot angular speed (rad/s)'
    )

    talker_node = Node(
        package='my_robot_pkg',
        executable='talker',
        name='talker'
    )

    listener_node = Node(
        package='my_robot_pkg',
        executable='listener',
        name='listener'
    )

    robot_controller_node = Node(
        package='my_robot_pkg',
        executable='robot_controller',
        name='robot_controller',
        parameters=[{
            'linear_speed': LaunchConfiguration('linear_speed'),
            'angular_speed': LaunchConfiguration('angular_speed')
        }]
    )

    return LaunchDescription([
        linear_speed_arg,
        angular_speed_arg,
        talker_node,
        listener_node,
        robot_controller_node
    ])