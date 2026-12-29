import time
import math
import random

import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer, GoalResponse, CancelResponse
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import MultiThreadedExecutor

from my_robot_interfaces.action import ScanEnvironment


class ScanEnvironmentServer(Node):
    def __init__(self):
        super().__init__('scan_environment_server')

        self.callback_group = ReentrantCallbackGroup()

        self.action_server = ActionServer(
            self, 
            ScanEnvironment, 
            'scan_environment', 
            self.execute_callback, 
            goal_callback=self.goal_callback, 
            cancel_callback=self.cancel_callback,
            callback_group=self.callback_group
        )

        self.get_logger().info('Scan environment action server is ready.')

    def goal_callback(self, goal_request):
        samples = goal_request.samples_to_collect

        if samples == 0 or samples > 100:
            self.get_logger().warn(
                f'Rejecting scan request for {samples} samples.'
            )
            return GoalResponse.REJECT

        self.get_logger().info(
            f'Accepting scan request for {samples} samples.'
        )
        return GoalResponse.ACCEPT


    def cancel_callback(self, goal_handle):
        self.get_logger().info('Received cancellationr request.')
        return CancelResponse.ACCEPT


    def execute_callback(self, goal_handle):
        samples_to_collect = goal_handle.request.samples_to_collect

        min_distance = math.inf
        max_distance = -math.inf
        samples_collected = 0
        obstacle_detected = False
        current_distance = 0.0

        self.get_logger().info(
            f'Starting scan: collecting {samples_to_collect} samples.'
        )

        for _ in range(samples_to_collect):
            if goal_handle.is_cancel_requested:                
                goal_handle.canceled()

                result = ScanEnvironment.Result()
                result.min_distance = min_distance if samples_collected > 0 else 0.0
                result.max_distance = max_distance if samples_collected > 0 else 0.0
                result.samples_collected = samples_collected
                result.obstacle_detected = obstacle_detected

                self.get_logger().info(
                    f'Scan canceled after {samples_collected} samples.'
                )

                return result

            distance = random.uniform(0.2, 5.0)
            current_distance = distance
            min_distance = min(min_distance, distance)
            max_distance = max(max_distance, distance)

            samples_collected += 1

            if distance < 1.0: 
                obstacle_detected = True

            feedback = ScanEnvironment.Feedback()
            feedback.samples_collected = samples_collected
            feedback.current_distance = current_distance
            feedback.status = (
                f'Collected {samples_collected}/{samples_to_collect} samples.'
            )
            goal_handle.publish_feedback(feedback)

            time.sleep(0.5)

        result = ScanEnvironment.Result()
        result.min_distance = min_distance
        result.max_distance = max_distance
        result.samples_collected = samples_collected
        result.obstacle_detected = obstacle_detected

        if goal_handle.is_cancel_requested:                
            goal_handle.canceled()

            self.get_logger().info(
                f'Scan canceled after {samples_collected} samples.'
            )

            return result

        goal_handle.succeed()

        self.get_logger().info(
            f'Scan completed! Min: {min_distance:.2f} m | '
            f'Max: {max_distance:.2f} m | '
            f'Samples: {samples_collected} | '
            f'Obstacle: {obstacle_detected}'
        )

        return result


def main(args=None):
    rclpy.init(args=args)

    node = ScanEnvironmentServer()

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


if __name__ == "__main__":
    main()