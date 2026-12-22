#include <chrono>
#include <memory>
#include <functional>

#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

class MyFirstNode : public rclcpp::Node {
public: 
    MyFirstNode() : Node("my_first_cpp_node") {
        RCLCPP_INFO(
            this->get_logger(), 
            "Hello from my first C++ ROS 2 node!"
        );

        timer_ = this->create_wall_timer(
            1s, 
            std::bind(
                &MyFirstNode::timer_callback, 
                this
            )
        );
    }

private: 
    void timer_callback() {
        RCLCPP_INFO(
            this->get_logger(), 
            "Timer fired!"
        );
    }

    rclcpp::TimerBase::SharedPtr timer_;
};


int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<MyFirstNode>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}