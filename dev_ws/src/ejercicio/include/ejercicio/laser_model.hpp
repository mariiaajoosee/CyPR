#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

#include "ejercicio/srv/start.hpp"

class Laser : public rclcpp::Node
{
    public:
    Laser();
    ~Laser();

    void publicar( );


    private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_twist;
    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr sub_laser;

    rclcpp::Service<ejercicio::srv::Start>::SharedPtr server_start;

    void handle_start(
        const std::shared_ptr<rmw_request_id_t> request_header,
        const std::shared_ptr<ejercicio::srv::Start::Request> request,
     std::shared_ptr<ejercicio::srv::Start::Response> response);

    void laser_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg);


    geometry_msgs::msg::Twist cmd;
    sensor_msgs::msg::LaserScan ultimo_mensaje;

    bool retroceder = false;
    int f = 0;
    float r = 0;
    bool active;



};