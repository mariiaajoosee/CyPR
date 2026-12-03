#include "rclcpp/rclcpp.hpp"
#include "first_pkg/srv/start.hpp"
#include "first_pkg/srv/stop.hpp"
#include <turtlesim/srv/spawn.hpp>

class ServiceCaller : public rclcpp::Node
{
public:
    ServiceCaller();
    ~ServiceCaller();
    
    void call_service();

private:
    rclcpp::Client<first_pkg::srv::Start>::SharedPtr cliente_start;
    rclcpp::Client<first_pkg::srv::Stop>::SharedPtr cliente_stop;
    rclcpp::Client<turtlesim::srv::Spawn>::SharedPtr cliente_spawn;
};