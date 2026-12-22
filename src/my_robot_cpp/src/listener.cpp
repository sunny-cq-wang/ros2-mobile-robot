#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"


class Listener : public rclcpp::Node {
public:
    Listener() : Node("listener") {
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "chatter",
            10, 
            std::bind(&Listener::topic_callback, this, std::placeholders::_1)
        );
    }

private:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;

    void topic_callback(const std_msgs::msg::String::ConstSharedPtr msg) {
        RCLCPP_INFO(
            this->get_logger(), 
            "I heard: '%s'", 
            msg->data.c_str()
        );
    }
};


int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<Listener>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}