#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "my_robot_interfaces/msg/sensor_reading.hpp"


class SensorSubscriber : public rclcpp::Node {
public: 
    SensorSubscriber() : Node("sensor_subscriber") {
        subscription_ = this->create_subscription<
            my_robot_interfaces::msg::SensorReading
        >(
            "sensor_data", 
            rclcpp::QoS(1)
                .reliability(rclcpp::ReliabilityPolicy::BestEffort)
                .durability(rclcpp::DurabilityPolicy::Volatile), 
            std::bind(
                &SensorSubscriber::topic_callback, 
                this, 
                std::placeholders::_1
            )
        );
    }

private:
    rclcpp::Subscription<
        my_robot_interfaces::msg::SensorReading
    >::SharedPtr subscription_;

    void topic_callback(
        const my_robot_interfaces::msg::SensorReading::ConstSharedPtr msg
    ) {
        RCLCPP_INFO(
            this->get_logger(), 
            "Sensor: %s | Distance: %.2f m | Obstacle: %s", 
            msg->sensor_name.c_str(), 
            msg->distance, 
            msg->obstacle_detected ? "true" : "false"
        );
    }
};


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<SensorSubscriber>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}