#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <string>
#include "first_pkg/srv/start.hpp"
#include "first_pkg/srv/stop.hpp"

class Actuator : public rclcpp::Node
{
public:
    Actuator();
    void execute_command(const std_msgs::msg::String::SharedPtr msg);
    ~Actuator();

private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr sub_;

    bool active;
    int mov_number[5];

    rclcpp::Service<first_pkg::srv::Start>::SharedPtr server_start;

    void handle_start(
        const std::shared_ptr<rmw_request_id_t> request_header,
        const std::shared_ptr<first_pkg::srv::Start::Request> request,
     std::shared_ptr<first_pkg::srv::Start::Response> response);
    

     rclcpp::Service<first_pkg::srv::Stop>::SharedPtr server_stop;

    void handle_stop(
        const std::shared_ptr<rmw_request_id_t> request_header,
        const std::shared_ptr<first_pkg::srv::Stop::Request> request,
     std::shared_ptr<first_pkg::srv::Stop::Response> response);
    
};

