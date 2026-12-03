#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

#include "navigation/srv/power.hpp"

class Reactive : public rclcpp::Node
{
    public:
    Reactive(); //Constructor
    ~Reactive(); //Destructor

    private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_twist;
    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr sub_laser;

    rclcpp::Service<navigation::srv::Power>::SharedPtr server_start;

    void handle_power(
        const std::shared_ptr<rmw_request_id_t> request_header,
        const std::shared_ptr<navigation::srv::Power::Request> request,
     std::shared_ptr<navigation::srv::Power::Response> response);

    void laser_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg);

    geometry_msgs::msg::Twist cmd;
    sensor_msgs::msg::LaserScan ultimo_mensaje;

    bool laterales = false;
    bool giro_right = true;
    bool giro_left = true;
    bool giro_left2 = true;
    bool giro_right2 = true;
    bool giro_left3 = true;
    bool giro_right3 = true;
    bool giro_left4 = true;
    bool giro_right4 = true;
    bool giro_left5 = true;
    bool giro_right5 = true;
    bool rotar = false;
    bool giro_right_total = true;
    bool giro_left_total = true;

    bool active;

};