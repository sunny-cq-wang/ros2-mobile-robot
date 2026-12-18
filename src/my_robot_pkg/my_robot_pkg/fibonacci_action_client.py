import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient

from example_interfaces.action import Fibonacci


class FibonacciActionClient(Node):

    def __init__(self):
        super().__init__('fibonacci_action_client')

        self.action_client = ActionClient(
            self,
            Fibonacci,
            'fibonacci'
        )

    def send_goal(self, order):

        # Wait for the Action Server
        self.action_client.wait_for_server()

        # Construct the goal
        goal_msg = Fibonacci.Goal()
        goal_msg.order = order

        self.get_logger().info(
            f'Sending Fibonacci goal: order = {order}'
        )

        # Send goal asynchronously
        self.send_goal_future = self.action_client.send_goal_async(
            goal_msg,
            feedback_callback=self.feedback_callback
        )

        self.send_goal_future.add_done_callback(
            self.goal_response_callback
        )

    def goal_response_callback(self, future):

        goal_handle = future.result()

        if not goal_handle.accepted:
            self.get_logger().info('Goal rejected!')
            return

        self.get_logger().info('Goal accepted!')
        self.goal_handle = goal_handle 

        # Request the final result
        self.get_result_future = goal_handle.get_result_async()

        self.get_result_future.add_done_callback(
            self.get_result_callback
        )

        self.cancel_timer = self.create_timer(
            3.5, 
            self.cancel_goal
        )

    def cancel_goal(self):

        self.cancel_timer.cancel()

        self.get_logger(). info('Requesting goal cancellation...')

        self.cancel_future = self.goal_handle.cancel_goal_async()

        self.cancel_future.add_done_callback(
            self.cancel_response_callback
        )

    def cancel_response_callback(self, future):

        cancel_response = future.result()

        # cancel_response.goals_canceling is a list of goals that the server has accepted for cancellation
        if len(cancel_response.goals_canceling) > 0:
            self.get_logger().info('Server accepted cancellation request.')
            # server still needs to process the cancellation
        else:
            self.get_logger().info('Server rejected cancellation request.')

    def feedback_callback(self, feedback_msg):

        feedback = list(feedback_msg.feedback.sequence)

        self.get_logger().info(
            f'Received feedback: {feedback}'
        )

    def get_result_callback(self, future):

        # result = list(future.result().result.sequence)

        # self.get_logger().info(
        #     f'Final result: {result}'
        # )

        # rclpy.shutdown()

        wrapped_result = future.result()

        self.get_logger().info(
            f'Final goal status: {wrapped_result.status}'
        )

        result = list(wrapped_result.result.sequence)

        self.get_logger().info(
            f'Final result: {result}'
        )

        rclpy.shutdown()


def main(args=None):

    rclpy.init(args=args)

    node = FibonacciActionClient()

    try:
        node.send_goal(10)
        rclpy.spin(node)

    except KeyboardInterrupt:
        pass

    finally:
        node.destroy_node()

        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()