#include "ejercicio/laser_model.hpp"

using std::placeholders::_1;
using std::placeholders::_2;
using std::placeholders::_3;

Laser::Laser(): Node ("laser")
{
    pub_twist = this->create_publisher<geometry_msgs::msg::Twist>("/PioneerP3DX/cmd_vel",10);
    sub_laser = this-> create_subscription<sensor_msgs::msg::LaserScan>(
        "/PioneerP3DX/laser_scan", 10, std::bind(&Laser::laser_callback, this, _1));

        server_start = this->create_service<ejercicio::srv::Start> ("start_service",
    std::bind(&Laser::handle_start,this,_1,_2,_3));

    cmd.linear.x = 1;
    cmd.linear.y = 0;
    cmd.linear.z = 0;
    cmd.angular.x = 0;
    cmd.angular.y = 0;
    cmd.angular.z = 0;

   active = false;
}

void Laser::handle_start(
        const std::shared_ptr<rmw_request_id_t> request_header,
        const std::shared_ptr<ejercicio::srv::Start::Request> request,
        std::shared_ptr<ejercicio::srv::Start::Response> response)

{
    active=!active;

    RCLCPP_INFO ( this->get_logger(), "Llamada al servicio");

}


Laser::~Laser()
{

}


void Laser::laser_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg){

     //RCLCPP_INFO(this->get_logger(), "Recibí datos");
     RCLCPP_INFO(this->get_logger(), "Recibí un LaserScan con %zu medidas", ultimo_mensaje.ranges.size());


     ultimo_mensaje = *msg;
}

void Laser::publicar(){

    if(active){
        for(int i = 200; i < ultimo_mensaje.ranges.size(); i++){
            r = ultimo_mensaje.ranges[i];
            if (r < 1.5){
                retroceder = true;
                f = i;
            }
            if(ultimo_mensaje.ranges[f] > 2.5){
                retroceder = false;
            }
        };

        if (retroceder == true){
            cmd.linear.x = -1;
            cmd.angular.z = 1.5;
        }
        else{
            cmd.linear.x = 0.5;
            cmd.angular.z = 0;
        };

        pub_twist->publish(cmd);
    }

}


// ==========MAIN==========
int main (int argc, char * argv[])
{
    //init ROS2 node
    rclcpp::init( argc, argv);

    // Create object from our MotionModel class
    auto node = std::make_shared<Laser>();


    // Running at 5Hz
    rclcpp::Rate loop_rate(5.0);
    RCLCPP_INFO(node->get_logger(), "Starting Main Loop...");
    
    while (rclcpp::ok())
    {
        rclcpp::spin_some(node);  // attend subscriptions and srv request
        node->publicar();
        loop_rate.sleep();  // sleep till next step time
    }

    rclcpp::shutdown();
    return 0;
}