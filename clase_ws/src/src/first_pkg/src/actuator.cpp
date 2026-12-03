#include <first_pkg/actuator.hpp>

using std::placeholders::_1;
using std::placeholders::_2;
using std::placeholders::_3;

Actuator::Actuator(): Node ("actuator")
{
    pub_ = this->create_publisher<geometry_msgs::msg::Twist> ( "/turtle1/cmd_vel", 10 );
        
    sub_ = this->create_subscription<std_msgs::msg::String>("/action", 10,
                                   std::bind(&Actuator::execute_command, this, _1) );

   server_start = this->create_service<first_pkg::srv::Start> ("start_service",
    std::bind(&Actuator::handle_start,this,_1,_2,_3));                                

    server_stop = this->create_service<first_pkg::srv::Stop> ("results_service",
    std::bind(&Actuator::handle_stop,this,_1,_2,_3));                                

    active=false;
}
void Actuator::handle_stop(
        const std::shared_ptr<rmw_request_id_t> request_header,
        const std::shared_ptr<first_pkg::srv::Stop::Request> request,
        std::shared_ptr<first_pkg::srv::Stop::Response> response)

{
  RCLCPP_INFO ( this->get_logger(), "Llamada al servicio RESULTS");
  //RCLCPP_INFO ( this->get_logger(), "Motivo de la llamada %s\n",
  //    request->reason.c_str());
  
  RCLCPP_INFO_STREAM(this->get_logger(), "Motivo de la llamada: "<<
    request->reason);

    int sum=0;
    for (auto i=0;i<5;i++)
      {
        sum=sum+mov_number[i];
        response->mov[i]=mov_number[i];

      }
      response->total=sum;
 }
void Actuator::handle_start(
        const std::shared_ptr<rmw_request_id_t> request_header,
        const std::shared_ptr<first_pkg::srv::Start::Request> request,
        std::shared_ptr<first_pkg::srv::Start::Response> response)

{
    active=!active;

    RCLCPP_INFO ( this->get_logger(), "Llamada al servicio");

}
Actuator::~Actuator()
{
    

}

void Actuator::execute_command(const std_msgs::msg::String::SharedPtr msg)
{
        geometry_msgs::msg::Twist actuation;
        float linear,angular;
        if (active)
        {
           RCLCPP_INFO ( this->get_logger(), "Received: '%s' ",msg->data.c_str());

          if (msg->data=="stop") {linear=0;angular=0;mov_number[0]++;}
          else if (msg->data=="fordwards") {linear=1;angular=0;mov_number[1]++;}
          else if (msg->data=="backwards") {linear=-1;angular=0;mov_number[2]++;}
          else if (msg->data=="left") {linear=0;angular=-1;mov_number[3]++;}
          else if (msg->data=="right") {linear=0;angular=1;mov_number[4]++;}

          actuation.linear.x=linear;
          actuation.angular.z=angular;

          pub_->publish(actuation);
        }

}

    
int main ( int argc, char * argv[] )
{
    rclcpp::init ( argc, argv );
    
    auto node=std::make_shared<Actuator>();
    rclcpp::Rate loop_rate(1);
    while (rclcpp::ok())
    {
      rclcpp::spin_some(node);
      loop_rate.sleep();
    }
    rclcpp::shutdown();

    return 0;
}








