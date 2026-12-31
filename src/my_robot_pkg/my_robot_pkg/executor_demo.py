import time

import rclpy
from rclpy.node import Node
from std_msgs.msg import String

from rclpy.executors import MultiThreadedExecutor
from rclpy.callback_groups import ReentrantCallbackGroup


class ExecutorDemo(Node):
    def __init__(self):
        super().__init__('executor_demo')

        self.callback_group = ReentrantCallbackGroup()

        self.timer = self.create_timer(
            5.0, 
            self.timer_callback,
            callback_group=self.callback_group
        )

        self.subscription = self.create_subscription(
            String, 
            'emergency_alert', 
            self.alert_callback, 
            10,
            callback_group=self.callback_group
        )

    def timer_callback(self):
        self.get_logger().info('Timer started: doing slow work...')
        time.sleep(3.0)
        self.get_logger().info('Timer finished!')

    def alert_callback(self, msg):
        self.get_logger().warning(f'ALERT RECEIVED: {msg.data}')


def main(args=None):
    rclpy.init(args=args)

    node = ExecutorDemo()

    executor = MultiThreadedExecutor(num_threads=2)
    executor.add_node(node)

    try:
        executor.spin()
    except KeyboardInterrupt:
        pass
    finally:
        executor.shutdown()
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
