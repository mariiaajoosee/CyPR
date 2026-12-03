#include "first_pkg/actuator.hpp"


int main (int argc, char **argv)
{
    rclcpp::init(argc, argv);
    
    auto node = std::make_shared<Actuator>();

    
    while (rclcpp::ok())
    {
        rclcpp::spin_some(node);
        
    
    }   
    rclcpp::shutdown();
    return 0;
}
 
