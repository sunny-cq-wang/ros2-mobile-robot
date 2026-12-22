#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"


using namespace std::chrono_literals;


class Talker : public rclcpp::Node {
public: 
    Talker() : Node("talker") {
        publisher_ = this->create_publisher<std_msgs::msg::String>(
            "chatter", 10
        );

        timer_ = this->create_wall_timer(
            1s, 
            std::bind(&Talker::timer_callback, this)
        );
    }

private: 
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;

    void timer_callback() {
        auto message = std_msgs::msg::String();

        message.data = "Hello from C++ ROS 2!";

        RCLCPP_INFO(
            this->get_logger(), 
            "Publishing: '%s'", 
            message.data.c_str()
        );

        publisher_->publish(message);
    }
};


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<Talker>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}