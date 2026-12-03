#include "extra_package/caller.hpp"


    ServiceCaller::ServiceCaller() : Node("service_caller")
    {
        cliente_start=this->create_client<first_pkg::srv::Start>("start_service");
        cliente_stop=this->create_client<first_pkg::srv::Stop>("results_service");
        cliente_spawn=this->create_client<turtlesim::srv::Spawn>("spawn");
    }
    ServiceCaller::~ServiceCaller()
    {
    }
    void ServiceCaller::call_service()
    {
      /*auto request=std::make_shared<first_pkg::srv::Start::Request>();

      while (!cliente_start->wait_for_service(std::chrono::seconds(1)))
      {
        printf("waiting for start service\n");
      }
      auto result=cliente_start->async_send_request(request);
      */
     


      auto request_spawn=std::make_shared<turtlesim::srv::Spawn::Request>();

      request_spawn->x=2.0;
      request_spawn->y=2.0;
      request_spawn->theta=0.0;
      request_spawn->name="mitortu";

      auto result_spawn=cliente_spawn->async_send_request(request_spawn);

      if (rclcpp::spin_until_future_complete(
        this->get_node_base_interface(),result_spawn)==
        rclcpp::FutureReturnCode::SUCCESS)
      
        {
            printf("OK\n");
        }

        if (result_spawn.valid())
        {

            auto response=result_spawn.get();
            RCLCPP_INFO_STREAM(this->get_logger(),"Result: " << response->name);
        }


        
    }


int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ServiceCaller>();
    
    rclcpp::Rate loop_rate(0.2);    
    while (rclcpp::ok()) {
        
        
        node->call_service();

        loop_rate.sleep();
    }
    
    rclcpp::shutdown();
    return 0;
}