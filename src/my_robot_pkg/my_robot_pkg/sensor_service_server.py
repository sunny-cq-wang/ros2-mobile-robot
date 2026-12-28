import rclpy
from rclpy.node import Node

from my_robot_interfaces.srv import GetSensorReading


class SensorServiceServer(Node):

    def __init__(self):
        super().__init__('sensor_service_server')

        self.service = self.create_service(
            GetSensorReading, 
            'get_sensor_reading', 
            self.get_sensor_reading_callback
        )

        self.get_logger().info('Sensor service server is ready.')

    def get_sensor_reading_callback(self, request, response):
        self.get_logger().info(
            f'Received request for sensor: {request.sensor_name}'
        )

        sensor_readings = {
            'front_lidar': 1.25, 
            'rear_lidar': 3.80
        }

        if request.sensor_name in sensor_readings:
            response.success = True
            response.distance = sensor_readings[request.sensor_name]
            response.obstacle_detected = response.distance < 1.0
            response.message = 'Reading retrieved successfully.'
        else:
            response.success = False
            response.distance = 0.0
            response.obstacle_detected = False
            response.message = (
                f"Unknown sensor: {request.sensor_name}"
            )

        self.get_logger().info(
            f'Response: success={response.success}, '
            f'distance={response.distance}, '
            f'obstacle={response.obstacle_detected}'
        )

        return response


def main(args=None):
    rclpy.init(args=args)

    node = SensorServiceServer()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()