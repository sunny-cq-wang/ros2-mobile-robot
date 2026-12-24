import time

import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer, CancelResponse

from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import MultiThreadedExecutor

from example_interfaces.action import Fibonacci


class FibonacciActionServer(Node):

    def __init__(self):
        super().__init__('fibonacci_action_server')

        self.action_server = ActionServer(
            self,
            Fibonacci,
            'fibonacci',
            self.execute_callback,
            callback_group=ReentrantCallbackGroup(),
            cancel_callback=self.cancel_callback
        )

        self.get_logger().info('Fibonacci Action Server is ready!')

    def execute_callback(self, goal_handle):

        self.get_logger().info('Executing Fibonacci goal...')

        order = goal_handle.request.order

        # Initialize Fibonacci sequence
        sequence = [0, 1]

        feedback_msg = Fibonacci.Feedback()

        for i in range(2, order):

            # Check whether the client requested cancellation
            if goal_handle.is_cancel_requested:
                goal_handle.canceled()
                self.get_logger().info('Goal canceled!')

                result = Fibonacci.Result()
                result.sequence = sequence

                return result

            # Calculate next Fibonacci number
            sequence.append(sequence[i - 1] + sequence[i - 2])

            # Publish feedback
            feedback_msg.sequence = sequence
            goal_handle.publish_feedback(feedback_msg)

            self.get_logger().info(
                f'Current sequence: {sequence}'
            )

            time.sleep(1.0)

        # Finish execution
        goal_handle.succeed()

        result = Fibonacci.Result()
        result.sequence = sequence[:order]

        self.get_logger().info('Fibonacci goal completed!')

        return result

    def cancel_callback(self, goal_handle):

        self.get_logger().info('Received cancellation request')

        return CancelResponse.ACCEPT


def main(args=None):

    rclpy.init(args=args)

    node = FibonacciActionServer()

    executor = MultiThreadedExecutor()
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