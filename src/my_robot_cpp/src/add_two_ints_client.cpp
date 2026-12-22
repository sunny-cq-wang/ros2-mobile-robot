#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"


class AddTwoIntsClient : public rclcpp::Node {
public: 
    AddTwoIntsClient() : Node("add_two_ints_client") {
        client_ = this->create_client<example_interfaces::srv::AddTwoInts>(
            "add_two_ints"
        );
    }

    void run() {
        wait_for_service();

        if (!rclcpp::ok()) {
            return;
        }

        send_request();
    }

private: 
    rclcpp::Client<example_interfaces::srv::AddTwoInts>::SharedPtr client_;

    void send_request() {
        auto request = std::make_shared<example_interfaces::srv::AddTwoInts::Request>();

        request->a = 5;
        request->b = 7;

        RCLCPP_INFO(
            this->get_logger(), 
            "Sending request: %ld + %ld", 
            request->a, 
            request->b
        );

        client_->async_send_request(
            request,
            [this](rclcpp::Client<example_interfaces::srv::AddTwoInts>::SharedFuture future) {
                auto response = future.get();

                RCLCPP_INFO(
                    this->get_logger(),
                    "Result: %ld",
                    response->sum
                );

                rclcpp::shutdown();
            }
        );
    }

    void wait_for_service() {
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
                "Waiting for service..."
            );
        }
    }
};


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<AddTwoIntsClient>();

    node->run();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}