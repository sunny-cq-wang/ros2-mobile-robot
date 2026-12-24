#include <chrono>
#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "example_interfaces/action/fibonacci.hpp"

using Fibonacci = example_interfaces::action::Fibonacci;
using GoalHandleFibonacci = rclcpp_action::ClientGoalHandle<Fibonacci>;


class FibonacciActionClient : public rclcpp::Node {
public:
    explicit FibonacciActionClient() : Node("fibonacci_action_client") {
        action_client_ = rclcpp_action::create_client<Fibonacci>(
            this, 
            "fibonacci"
        );
    }

    void send_goal() {
        using namespace std::chrono_literals;

        // wait until action server is available
        while (!action_client_->wait_for_action_server(1s)) {
            if (!rclcpp::ok()) {
                RCLCPP_ERROR(
                    this->get_logger(), 
                    "Interupted while waiting for action server."
                );
                return;
            }

            RCLCPP_INFO(
                this->get_logger(), 
                "Waiting for action server..."
            );
        }

        // construct the goal
        auto goal_msg = Fibonacci::Goal();
        goal_msg.order = 10;

        RCLCPP_INFO(
            this->get_logger(), 
            "Sending Fibonacci goal: order = %d",
            goal_msg.order
        );

        // configure callbacks
        auto options = rclcpp_action::Client<Fibonacci>::SendGoalOptions();

        options.goal_response_callback = std::bind(
            &FibonacciActionClient::goal_response_callback, 
            this, 
            std::placeholders::_1
        );

        options.feedback_callback = std::bind(
            &FibonacciActionClient::feedback_callback, 
            this, 
            std::placeholders::_1, 
            std::placeholders::_2
        );

        options.result_callback = std::bind(
            &FibonacciActionClient::result_callback, 
            this, 
            std::placeholders::_1
        );

        // submit goal asynchronously
        action_client_->async_send_goal(goal_msg, options);
    }

private:
    rclcpp_action::Client<Fibonacci>::SharedPtr action_client_;
    GoalHandleFibonacci::SharedPtr goal_handle_;
    rclcpp::TimerBase::SharedPtr cancel_timer_;

    void goal_response_callback(
        const GoalHandleFibonacci::SharedPtr & goal_handle
    ) {
        if (!goal_handle) {
            RCLCPP_ERROR(
                this->get_logger(), 
                "Goal was rejected by server."
            );

            rclcpp::shutdown();
            return;
        }

        RCLCPP_INFO(
            this->get_logger(), 
            "Goal accepted by server."
        );

        goal_handle_ = goal_handle;

        using namespace std::chrono_literals;

        cancel_timer_ = this->create_wall_timer(
            3500ms, 
            std::bind(&FibonacciActionClient::cancel_goal, this)
        );
        
    }

    void feedback_callback(
        GoalHandleFibonacci::SharedPtr goal_handle, 
        const std::shared_ptr<const Fibonacci::Feedback> feedback
    ) {
        (void)goal_handle;

        RCLCPP_INFO(
            this->get_logger(), 
            "Received feedback: %d", 
            feedback->sequence.back()
        );
    }

    void result_callback(const GoalHandleFibonacci::WrappedResult & result) {
        if (cancel_timer_) {
            cancel_timer_->cancel();
        }

        switch (result.code) {
            case rclcpp_action::ResultCode::SUCCEEDED:
                RCLCPP_INFO(
                    this->get_logger(), 
                    "Goal succeeded!"
                );
                break;
            
            case rclcpp_action::ResultCode::CANCELED:
                RCLCPP_INFO(
                    this->get_logger(), 
                    "Goal was canceled."
                );
                break;
            
            case rclcpp_action::ResultCode::ABORTED:
                RCLCPP_ERROR(
                    this->get_logger(), 
                    "Goal was aborted."
                );
                break;

            default:
                RCLCPP_ERROR(
                    this->get_logger(), 
                    "Unknown result code."
                );
                break;
        }

        if (result.result) {
            RCLCPP_INFO(
                this->get_logger(), 
                "Final Fibonacci sequence: "
            );

            for (const auto number : result.result->sequence) {
                RCLCPP_INFO(
                    this->get_logger(), 
                    "%d", 
                    number
                );
            }
        }

        rclcpp::shutdown();
    }

    void cancel_goal() {
        cancel_timer_->cancel();

        RCLCPP_INFO(
            this->get_logger(), 
            "Requesting goal cancellation..."
        );

        action_client_->async_cancel_goal(goal_handle_);
    }
};


int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<FibonacciActionClient>();

    node->send_goal();

    rclcpp::spin(node);
    
    rclcpp::shutdown();

    return 0;
}