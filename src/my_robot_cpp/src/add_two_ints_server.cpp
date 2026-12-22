#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"


class AddTwoIntsServer : public rclcpp::Node {
public:
    AddTwoIntsServer() : Node("add_two_ints_server") {
        service_ = this->create_service<example_interfaces::srv::AddTwoInts>(
            "add_two_ints",
            std::bind(
                &AddTwoIntsServer::add, 
                this, 
                std::placeholders::_1, 
                std::placeholders::_2
            )
        );
    }

private: 
    rclcpp::Service<example_interfaces::srv::AddTwoInts>::SharedPtr service_;

    void add (
        const std::shared_ptr<example_interfaces::srv::AddTwoInts::Request> request,
        std::shared_ptr<example_interfaces::srv::AddTwoInts::Response> response
    ) {
        response->sum = request->a + request->b;

        RCLCPP_INFO(
            this->get_logger(), 
            "Incoming request: %ld + %ld", 
            request->a, 
            request->b
        );

        RCLCPP_INFO(
            this->get_logger(),
            "Sending response: %ld", 
            response->sum
        );
    }
};


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<AddTwoIntsServer>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}