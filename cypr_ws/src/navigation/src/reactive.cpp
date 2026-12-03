#include <navigation/reactive.hpp>

using std::placeholders::_1;
using std::placeholders::_2;
using std::placeholders::_3;

Reactive::Reactive(): Node ("reactive")
{
    pub_twist = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel",10);
    sub_laser = this-> create_subscription<sensor_msgs::msg::LaserScan>(
        "/laser_scan", 10, std::bind(&Reactive::laser_callback, this, _1));

    server_start = this->create_service<navigation::srv::Power> ("start_power",
    std::bind(&Reactive::handle_power,this,_1,_2,_3));

    
    cmd.linear.x = 0;
    cmd.linear.y = 0;
    cmd.linear.z = 0;
    cmd.angular.x = 0;
    cmd.angular.y = 0;
    cmd.angular.z = 0;

    active = false;

}

void Reactive::handle_power(
        const std::shared_ptr<rmw_request_id_t> request_header,
        const std::shared_ptr<navigation::srv::Power::Request> request,
        std::shared_ptr<navigation::srv::Power::Response> response)

{
    active=!active;

    RCLCPP_INFO ( this->get_logger(), "Llamada al servicio");

}

Reactive::~Reactive()
{

}


void Reactive::laser_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
{
    ultimo_mensaje = *msg;
     //RCLCPP_INFO(this->get_logger(), "Recibí un LaserScan con %zu medidas", ultimo_mensaje.ranges.size());
    
    for (int i = 311; i <= 371; i++){
        if(ultimo_mensaje.ranges[i]<5){
            //RCLCPP_INFO(this->get_logger(), "Obstaculo");
            laterales = true;
            break;
        }
    }

    if(laterales){
        for(int i = 321; i>271;i--){
            if(ultimo_mensaje.ranges[i]<5){
                giro_right = false;
               // RCLCPP_INFO(this->get_logger(), "Der peq");
                break;
            }

        }

        for(int i = 361;i<=411; i++){
            if(ultimo_mensaje.ranges[i]<5){
                giro_left = false;
                
                //RCLCPP_INFO(this->get_logger(), "Izq peq");
                break;
            }
        }

        laterales = false;

        if(giro_left == false && giro_right==false){
            // MIRO OTRO RANGO DEL LASER
            for(int i = 271; i>221;i--){
                if(ultimo_mensaje.ranges[i]<5){
                    giro_right2 = false;
                    
                   // RCLCPP_INFO(this->get_logger(), "Der2 peq");
                    break;
                }
            }

            for(int i = 411;i<=461; i++){
                if(ultimo_mensaje.ranges[i]<5){
                    giro_left2 = false;
                    
                    //RCLCPP_INFO(this->get_logger(), "Izq2 peq");
                    break;
                }
            }

            if(giro_left2 == false && giro_right2==false){
                for(int i = 221; i>171;i--){
                    if(ultimo_mensaje.ranges[i]<5){
                        giro_right3 = false;
                        
                       // RCLCPP_INFO(this->get_logger(), "Der3 peq");
                        break;
                    }
                }

                for(int i = 461;i<=501; i++){
                    if(ultimo_mensaje.ranges[i]<5){
                        giro_left3 = false;
                        
                        //RCLCPP_INFO(this->get_logger(), "Izq3 peq");
                        break;
                    }
                }


                if (giro_left3 ==false && giro_right3==false){
                    for(int i = 171; i>121;i--){
                        if(ultimo_mensaje.ranges[i]<5){
                            giro_right4 = false;
                            
                            //RCLCPP_INFO(this->get_logger(), "Der4 peq");
                            break;
                        }
                    }

                    for(int i = 501;i<=551; i++){
                        if(ultimo_mensaje.ranges[i]<5){
                            giro_left4 = false;
                            
                            //RCLCPP_INFO(this->get_logger(), "Izq4 peq");
                            break;
                        }
                    }   

                    if (giro_left4 ==false && giro_right4==false){
                        
                        for(int i = 121; i>61;i--){
                            if(ultimo_mensaje.ranges[i]<5){
                                giro_right5 = false;
                                
                                //RCLCPP_INFO(this->get_logger(), "Der5 peq");
                                break;
                            }
                        }

                        for(int i = 551;i<=601; i++){
                            if(ultimo_mensaje.ranges[i]<5){
                                giro_left5 = false;
                                
                                //RCLCPP_INFO(this->get_logger(), "Izq5 peq");
                                break;
                            }
                        } 
                        if(giro_left5 == false && giro_right5 == false){
                            //RCLCPP_INFO(this->get_logger(), "Bloqueado");
                        }
                        else if(giro_left5 == false){
                            //RCLCPP_INFO(this->get_logger(), "Entro aqui5 der");
                            cmd.linear.x = 1.5;
                            cmd.angular.z = -3;
                        }else if (giro_right5 == false){
                            //RCLCPP_INFO(this->get_logger(), "Entro aqui5 izq");
                            cmd.linear.x = 1.5;
                            cmd.angular.z = 3;
                        }
                        
                    }else if(giro_left4 == false){
                        //RCLCPP_INFO(this->get_logger(), "Entro aqui4 der");
                        cmd.linear.x = 1.5;
                        cmd.angular.z = -3;
                    }else if (giro_right4 == false){
                        //RCLCPP_INFO(this->get_logger(), "Entro aqui4 izq");
                        cmd.linear.x = 1.5;
                        cmd.angular.z = 3;
                    }

                }
                else if(giro_left3 == false){
                    //RCLCPP_INFO(this->get_logger(), "Entro aqui3 der");
                cmd.linear.x = 1.5;
                cmd.angular.z = -3;
                }else if (giro_right3 == false){
                    //RCLCPP_INFO(this->get_logger(), "Entro aqui3 izq");
                    cmd.linear.x = 1.5;
                    cmd.angular.z = 3;
                }
            }
            else if(giro_left2 == false){
                //RCLCPP_INFO(this->get_logger(), "Entro aqui2 der");
                cmd.linear.x = 1.5;
                cmd.angular.z = -3;
            }else{
                //RCLCPP_INFO(this->get_logger(), "Entro aqui2 izq");
                cmd.linear.x = 1.5;
                cmd.angular.z = 3;
            }

        }else if(giro_left==false){
            //RCLCPP_INFO(this->get_logger(), "Entro aqui der");
            cmd.linear.x = 1.5;
            cmd.angular.z = -3;
        }
        else if(giro_right == false){
            //RCLCPP_INFO(this->get_logger(), "Entro aqui izq");
            cmd.linear.x = 1.5;
            cmd.angular.z = 3;
        }

    }
    else{
        cmd.linear.x = 2;
        cmd.angular.z = 0;

        giro_right = true;
        giro_left = true;
        giro_left2 = true;
        giro_right2 = true;
        giro_left3 = true;
        giro_right3 = true;
        giro_left4 = true;
        giro_right4 = true;
        giro_left5 = true;
        giro_right5 = true;
        //bloqueado = false;
        giro_right_total = true;
        giro_left_total = true;
    }

    if(active){
        pub_twist->publish(cmd);
    }else{
        cmd.linear.x = 0;
        cmd.angular.z = 0;
        pub_twist->publish(cmd);
    }
}


// ==========MAIN==========
int main (int argc, char * argv[])
{
    //init ROS2 node
    rclcpp::init( argc, argv);

    // Create object from our MotionModel class
    auto node = std::make_shared<Reactive>();


    // Running at 5Hz
    rclcpp::Rate loop_rate(5.0);
    RCLCPP_INFO(node->get_logger(), "Starting Main Loop...");
    
    while (rclcpp::ok())
    {
        rclcpp::spin_some(node);  // attend subscriptions and srv request
        loop_rate.sleep();  // sleep till next step time
    }

    rclcpp::shutdown();
    return 0;
}