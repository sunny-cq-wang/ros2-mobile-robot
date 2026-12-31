import rclpy
from rclpy.node import Node
from rclpy.qos import (
    QoSProfile, 
    HistoryPolicy, 
    ReliabilityPolicy, 
    DurabilityPolicy
)

from my_robot_interfaces.msg import SensorReading

qos_profile = QoSProfile(
    history=HistoryPolicy.KEEP_LAST, 
    depth=1, 
    reliability=ReliabilityPolicy.RELIABLE, 
    durability=DurabilityPolicy.VOLATILE
)


class SensorPublisher(Node):
    def __init__(self):
        super().__init__('sensor_publisher')

        self.publisher = self.create_publisher(
            SensorReading, 
            'sensor_data', 
            qos_profile
        )

        self.timer = self.create_timer(
            1.0, 
            self.publish_reading
        )

        self.counter = 0

    def publish_reading(self):
        msg = SensorReading()

        msg.sensor_name = 'front_lidar'
        msg.distance = 2.5 - (self.counter % 10) * 0.2
        msg.obstacle_detected = msg.distance < 1.0

        self.publisher.publish(msg)

        self.get_logger().info(
            f'Sensor: {msg.sensor_name} | '
            f'Distance: {msg.distance:.2f} m | '
            f'Obstacle: {msg.obstacle_detected}'
        )

        self.counter += 1


def main(args=None):
    rclpy.init(args=args)

    node = SensorPublisher()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()



if __name__ == "__main__":
    main()