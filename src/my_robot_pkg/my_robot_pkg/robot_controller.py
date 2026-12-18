import rclpy
from rclpy.node import Node

from rcl_interfaces.msg import SetParametersResult


class RobotController(Node):

    def __init__(self):
        super().__init__('robot_controller')

        # declare parameters with default values
        self.declare_parameter('linear_speed', 0.5)
        self.declare_parameter('angular_speed', 1.0)

        # retrieve the paramter values
        self.linear_speed = self.get_parameter('linear_speed').value
        self.angular_speed = self.get_parameter('angular_speed').value

        # add a callback for parameter changes
        self.add_on_set_parameters_callback(
            self.parameter_callback
        )

        self.get_logger().info(
            f'Linear speed: {self.linear_speed} m/s'
        )
        
        self.get_logger().info(
            f'Angular speed: {self.angular_speed} rad/s'
        )

        self.timer = self.create_timer(1.0, self.timer_callback)

    def timer_callback(self):

        self.get_logger().info(
            f'Robot moving: linear={self.linear_speed} m/s, '
            f'angular={self.angular_speed} rad/s'
        )

    def parameter_callback(self, params):

        for param in params:
            if param.name == 'linear_speed':
                if param.value < 0.0 or param.value > 2.0:
                    return SetParametersResult(
                        successful=False,
                        reason='linear_speed must be between 0.0 and 2.0 m/s'
                    )
                self.linear_speed = param.value
            elif param.name == 'angular_speed':
                if param.value < 0.0 or param.value > 3.0:
                    return SetParametersResult(
                        successful=False,
                        reason='angular_speed must be between 0.0 and 3.0 rad/s'
                    )
                self.angular_speed = param.value

        return SetParametersResult(successful=True)


def main(args=None):

    rclpy.init(args=args)

    node = RobotController()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()