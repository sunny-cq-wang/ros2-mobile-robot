#include <chrono>
#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "my_robot_interfaces/action/scan_environment.hpp"

using ScanEnvironment = my_robot_interfaces::action::ScanEnvironment;
using GoalHandleScanEnvironment = rclcpp_action::ClientGoalHandle<ScanEnvironment>;


class ScanEnvironmentClient : public rclcpp::Node {
public:
    ScanEnvironmentClient() : Node("scan_environment_client") {
        client_ = rclcpp_action::create_client<ScanEnvironment>(
            this,
            "scan_environment"
        );
    }

    void send_goal() {
        if (!client_->wait_for_action_server(std::chrono::seconds(1))) {
            RCLCPP_ERROR(
                this->get_logger(),
                "Action server not available."
            );
            return;
        }

        auto goal_msg = ScanEnvironment::Goal();
        goal_msg.samples_to_collect = 10;

        RCLCPP_INFO(
            this->get_logger(), 
            "sending scan goal: %u samples", 
            goal_msg.samples_to_collect
        );

        
        auto options = rclcpp_action::Client<ScanEnvironment>::SendGoalOptions();

        options.goal_response_callback = 
            [this](const GoalHandleScanEnvironment::SharedPtr& goal_handle) {
                if (!goal_handle) {
                    RCLCPP_ERROR(
                        this->get_logger(), 
                        "Scan goal was rejected by the server."
                    );
                    return;
                }

                RCLCPP_INFO(
                    this->get_logger(), 
                    "Scan goal accepted! Starting scan..."
                );

                goal_handle_ = goal_handle;

                cancel_timer_ = this->create_wall_timer(
                    std::chrono::milliseconds(1500),
                    std::bind(&ScanEnvironmentClient::cancel_goal, this)
                );
            };

        options.feedback_callback = 
            [this](
                GoalHandleScanEnvironment::SharedPtr, 
                const std::shared_ptr<const ScanEnvironment::Feedback> feedback
            ) {
                RCLCPP_INFO(
                    this->get_logger(), 
                    "samples collected: %u | Distance: %.2f m | %s", 
                    feedback->samples_collected, 
                    feedback->current_distance, 
                    feedback->status.c_str()
                );
            };

        options.result_callback = 
            [this](const GoalHandleScanEnvironment::WrappedResult& result) {
                switch (result.code) {
                    case rclcpp_action::ResultCode::SUCCEEDED:
                        RCLCPP_INFO(
                            this->get_logger(), 
                            "scan succeeded!"
                        );

                        RCLCPP_INFO(
                            this->get_logger(), 
                            "Min distance: %.2f m | Max distance: %.2f m", 
                            result.result->min_distance, 
                            result.result->max_distance
                        );

                        RCLCPP_INFO(
                            this->get_logger(), 
                            "Samples: %u | Obstacle detected: %s", 
                            result.result->samples_collected, 
                            result.result->obstacle_detected ? "true" : "false"
                        );
                        break;
                    case rclcpp_action::ResultCode::CANCELED:
                        RCLCPP_WARN(
                            this->get_logger(), 
                            "Scan canceled."
                        );
                        RCLCPP_WARN(
                            this->get_logger(), 
                            "Partial results: Min: %.2f m | max: %.2f m | Samples: %u", 
                            result.result->min_distance, 
                            result.result->max_distance, 
                            result.result->samples_collected
                        );
                        RCLCPP_WARN(
                            this->get_logger(), 
                            "Obstacle detected: %s", 
                            result.result->obstacle_detected ? "true" : "false"
                        );
                        break;
                    case rclcpp_action::ResultCode::ABORTED:
                        RCLCPP_ERROR(
                            this->get_logger(), 
                            "Scan aborted."
                        );
                        break;
                    default:
                        RCLCPP_ERROR(
                            this->get_logger(), 
                            "Unknown scan result."
                        );
                        break;
                }
                rclcpp::shutdown();
            };

        client_->async_send_goal(goal_msg, options);
    }

private:
    rclcpp_action::Client<ScanEnvironment>::SharedPtr client_;

    GoalHandleScanEnvironment::SharedPtr goal_handle_;

    rclcpp::TimerBase::SharedPtr cancel_timer_;

    void cancel_goal() {
        RCLCPP_INFO(
            this->get_logger(), 
            "Requesting scan cancellation..."
        );

        client_->async_cancel_goal(
            goal_handle_, 
            [this](const auto& response) {
                if (response->return_code == 
                    action_msgs::srv::CancelGoal::Response::ERROR_NONE) {
                    RCLCPP_INFO(
                        this->get_logger(), 
                        "Server accepted cancellation request."
                    );
                } else {
                    RCLCPP_WARN(
                        this->get_logger(), 
                        "Server rejected cancellation request."
                    );
                }
            }
        
        );

        cancel_timer_->cancel();
    }
};


int main(int argc, char* argv[]) {
    rclcpp::init(argc, argv);

    auto node = std::make_shared<ScanEnvironmentClient>();

    node->send_goal();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}