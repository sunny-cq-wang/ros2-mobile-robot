#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "my_robot_interfaces/srv/get_sensor_reading.hpp"


class SensorServiceClient : public rclcpp::Node {
public:
    SensorServiceClient() : Node("sensor_service_client") {
        client_ = this->create_client<
            my_robot_interfaces::srv::GetSensorReading
        >("get_sensor_reading");
    }

    void run() {
        while (!client_->wait_for_service(std::chrono::seconds(1))) {
            if (!rclcpp::ok()) {
                RCLCPP_ERROR(
                    this->get_logger(), 
                    "Interrupted while waiting for service."
                );
                return;
            }

            RCLCPP_INFO(
                this->get_logger(), 
                "Waiting for sensor service..."
            );
        }

        send_request();
    }

private:
    using GetSensorReading = my_robot_interfaces::srv::GetSensorReading;

    rclcpp::Client<GetSensorReading>::SharedPtr client_;

    void send_request() {
        auto request = std::make_shared<GetSensorReading::Request>();

        request->sensor_name = "front_lidar";

        RCLCPP_INFO(
            this->get_logger(), 
            "Requesting reading from: %s", 
            request->sensor_name.c_str()
        );

        client_->async_send_request(
            request, 
            [this](rclcpp::Client<GetSensorReading>::SharedFuture future) {
                auto response = future.get();

                RCLCPP_INFO(
                    this->get_logger(), 
                    "Success: %s | Distance: %.2f m | Obstacle: %s | Message: %s", 
                    response->success ? "true" : "false", 
                    response->distance, 
                    response->obstacle_detected ? "true" : "false", 
                    response->message.c_str()
                );

                rclcpp::shutdown();
            }
        );
    }
};


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<SensorServiceClient>();

    node->run();

    rclcpp::spin(node);

    rclcpp::shutdown();
    
    return 0;
}