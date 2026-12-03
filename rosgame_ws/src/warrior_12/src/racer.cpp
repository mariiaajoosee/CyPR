//--------------------------------------------------------------------//
//University of Málaga
//MAPIR Research Group - Machine Perception and Intelligent Robotics
//--------------------------------------------------------------------//

#include "warrior_12/racer.hpp"

Racer::Racer(): Node ("robot_warrior")
{
    warrior_nick = "UsuarioRosgame";
    int cont = 0;
    
    // Se crea un cliente de servicio y una solicitud para lanzar el servicio.
    auto client = create_client<rosgame_bridge::srv::RosgameRegister>("register_service");
    
    auto request = std::make_shared<rosgame_bridge::srv::RosgameRegister::Request>();
    request -> username = warrior_nick;
    
    // Se espera a que el servicio esté disponible.
    bool service_available = false;
    while(!service_available && rclcpp::ok())
    {
        if (client->wait_for_service(std::chrono::seconds(5)))
        {   service_available = true;   }
        else
        {   RCLCPP_INFO(this->get_logger(), "Service not available. Retrying...");  }
    }
    
    // Se llama al servicio hasta que la respuesta sea diferente a "-1". Este valor indica que ya existe un jugador registrado con el nombre de usuario proporcionado.
    while (code == "-1" && rclcpp::ok())
    {   
        auto future = client->async_send_request(request);
        if (rclcpp::spin_until_future_complete(this->get_node_base_interface(), future) == rclcpp::FutureReturnCode::SUCCESS)
        {
            auto response = future.get();
            code = response->code;

            if (code == "-1")
            {
                RCLCPP_WARN(this->get_logger(), "Username already exists. Calling the service again...");
                warrior_nick= warrior_nick + std::to_string(cont);
                request -> username = warrior_nick;
                cont = cont + 1;
            }
            else
            {   
                // Se definen los publicadores y suscriptores necesarios.
                pub1_ = create_publisher<rosgame_msgs::msg::RosgameTwist>( "/" + code + "/cmd_vel", 10 );
                pub2_ = create_publisher<rosgame_msgs::msg::RosgamePoint>( "/" + code + "/goal_x_y", 10 );
                sub1_ = create_subscription<sensor_msgs::msg::LaserScan>( "/" + code + "/laser_scan", 10, std::bind(&Racer::process_laser_info, this, std::placeholders::_1));
                sub2_ = create_subscription<std_msgs::msg::String>( "/" + code + "/scene_info", 10, std::bind(&Racer::process_scene_info, this, std::placeholders::_1));
                RCLCPP_INFO(this->get_logger(), "Player registered. Starting simulation.");           
            }
        }
    }




}

Racer::~Racer()
{
     RCLCPP_ERROR(this->get_logger(), "Game over for [%s]", warrior_nick.c_str());
}

void Racer::process_laser_info(const sensor_msgs::msg::LaserScan::SharedPtr msg)
{
    //Aquí tu código cada vez que recibas información del láser
   ultimo_mensaje = *msg;

    cmd.code = code;

    derecha_libre = true;
    izquierda_libre = true;
    obstaculo_frontal=false;

    // SE MIRA EL FRENTE
    for(int i = 290; i<=391; i++){
        if(ultimo_mensaje.ranges[i]<1){
            obstaculo_frontal = true;
            break;
        }
    }
    // SE MIRAN LOS LADOS POR SI HAY UNA ESQUINA
    for(int i = 290; i>=200; i--){
        if(ultimo_mensaje.ranges[i]<0.5){
            //RCLCPP_INFO(this->get_logger(), "que te dan por el lado derecho");
            derecha_libre = false;
            break;
        }
    }

    for(int i = 391; i<=480; i++){
        if(ultimo_mensaje.ranges[i]<0.5){
            //RCLCPP_INFO(this->get_logger(), "que te dan por el lado izquierdo");
            izquierda_libre = false;
            break;
        }
    }


    // PARA PODER VER QUE LADO ESTÁ LIBRE
    if (obstaculo_frontal){
        for(int i = 290; i >=200 ; i--){
            //RCLCPP_INFO(this->get_logger(), "DERECHA Bucle");
            if(ultimo_mensaje.ranges[i] < 1.3){
                derecha_libre = false;
                //RCLCPP_INFO(this->get_logger(), "DERECHA BLOQ");
                break;
            }
        }

        for(int i = 391; i <= 481; i++){
            //RCLCPP_INFO(this->get_logger(), "IZQUIERDA Bucle");
            if(ultimo_mensaje.ranges[i] < 1.3){
                izquierda_libre = false;
                //RCLCPP_INFO(this->get_logger(), "IZQUIERDA BLOQ");
                break;
            }
        }
        
    }
}
float Racer::distancia(float x1, float y1, float x2, float y2) {
    float d;

    d = std::sqrt(std::pow(x1 - x2, 2) + std::pow(y1 - y2, 2));

    return d;
}

std::vector<float> Racer::seleccionar_objetivo() {
    std::vector<float> objetivo;
    std::vector<float> objetivo_coin;
    std::vector<float> objetivo_carga;

        min_dist_coin = 30;
        for(int i = 0; i<coins_array.size(); i++){
            float d =distancia(pos_x, pos_y,coins_array[i][0], coins_array[i][1]);
            if(d<min_dist_coin){
                min_dist_coin = d;
                RCLCPP_INFO(this->get_logger(), "Distancia obj coin: '%f'", d);
                objetivo_coin = {coins_array[i][0], coins_array[i][1]};
            }
        }
        
        min_dist_carga= 30;
        for(int i = 0; i<chargers_pos_array.size(); i++){
            float d =distancia(pos_x, pos_y,chargers_pos_array[i][0], chargers_pos_array[i][1]);
            if(d<min_dist_carga){
                min_dist_carga= d;
                RCLCPP_INFO(this->get_logger(), "Distancia obj carga: '%f'", d);
                objetivo_carga= {chargers_pos_array[i][0], chargers_pos_array[i][1]};
            }
        }

    if(min_dist_coin < 0.5){
        objetivo = objetivo_coin;
        moneda = true;
        bateria = false;
        dis_obj=min_dist_coin;
        RCLCPP_INFO(this->get_logger(), "Voy a la moneda");
    }else if (min_dist_carga <=6 && battery < 50){
        objetivo = objetivo_carga;
        moneda = false;
        bateria = true;
        dis_obj=min_dist_carga;
        RCLCPP_INFO(this->get_logger(), "Voy a cargarme");

    }else if((min_dist_carga<min_dist_coin) && ( battery < 50)){
        objetivo = objetivo_carga;
        moneda = false;
        bateria = true;
        dis_obj=min_dist_carga;
        RCLCPP_INFO(this->get_logger(), "Voy a cargarme");
    }else if (battery < 40){
        objetivo = objetivo_carga;
        moneda = false;
        bateria = true;
        dis_obj=min_dist_carga;
        RCLCPP_INFO(this->get_logger(), "Voy a cargarme");
    }else{
        objetivo = objetivo_coin;
        moneda = true;
        bateria = false;
        dis_obj=min_dist_coin;
        RCLCPP_INFO(this->get_logger(), "Voy a la moneda");
    }

    return objetivo;

}

void Racer::process_scene_info(const std_msgs::msg::String::SharedPtr msg)
{
    // Se convierte el msg de tipo string con formato en un JSON.
    Json::CharReaderBuilder reader;
    Json::Value JsonSceneData;
    std::istringstream jsonStream(msg->data);
    Json::parseFromStream(reader, jsonStream, &JsonSceneData, nullptr);
        
    // Se obtiene el valor de la batería de la clave "Battery_Level".
    battery = JsonSceneData["Battery_Level"].asFloat();

    // Se obtiene la pose del robot a partir de la clave "Robot_Pose".
    pos_x = JsonSceneData["Robot_Pose"]["x"].asFloat();
    pos_y = JsonSceneData["Robot_Pose"]["y"].asFloat();
    gamma = JsonSceneData["Robot_Pose"]["gamma"].asFloat();

    // Se obtienen las posiciones de bloques de habilidades de la clave "Coins_Positions" en el campo "FOV".
    std::vector<std::vector<float>> coins_array_aux;
    const Json::Value &coins_pos = JsonSceneData["FOV"]["Coins_Positions"];
    for (const Json::Value &coin : coins_pos)
    {
        std::vector<float> coinData;
        for (const Json::Value &value : coin)
        {   coinData.push_back(value.asFloat());   }
        coins_array_aux.push_back(coinData);
    }
    coins_array = coins_array_aux;

    // Se obtienen las posiciones de plataformas de recarga de la clave "Chargers_Positions" en el campo "FOV".
    // Las plataformas de recarga están en posiciones fijas durante toda la simulación.
    // Objetivo: buscar las cinco plataformas y almacenarlas todas en la lista "chargers_pos_array".
    const Json::Value &chargers_pos = JsonSceneData["FOV"]["Chargers_Positions"];
    for (const Json::Value &charger : chargers_pos)
    {
        std::vector<float> chargerData;
        for (const Json::Value &value : charger)
        {   chargerData.push_back(value.asFloat());     }

        // Verifica si la posición ya está en "chargers_pos_array".
        // La función "find" devuelve un iterador que apunta al elemento del array si existe o al final del array si no lo ha encontrado.
        if (std::find(chargers_pos_array.begin(), chargers_pos_array.end(), chargerData) == chargers_pos_array.end())
        {   chargers_pos_array.push_back(chargerData);  }
    }
    
    // DEBUGGING
    
    RCLCPP_INFO(this->get_logger(), "Msg: '%s'", msg->data.c_str());

    RCLCPP_INFO(this->get_logger(), "Battery level: '%f'", battery);
    
    //RCLCPP_INFO(this->get_logger(), "Coins: '%f'", coins_array);

    //RCLCPP_INFO(this->get_logger(), "Robot Pose: [X] = '%f', [Y] = '%f', [GAMMA] = '%f'", pos_x, pos_y, gamma);

    // BUSCO MI OBJETIVO
   std::vector<float> objetivo = seleccionar_objetivo();

    // SE MIRA DONDE ESTÁ EL ROBOT Y SE CALCULA EL ANGULO QUE DEBE DE GIRAR
        float dx = objetivo[0]-pos_x;
        float dy = objetivo[1]-pos_y;
        float theta = std::atan2(dy,dx);

        dif = theta - gamma;
        while(dif > M_PI){
            dif = dif - 2*M_PI;
        }

        while(dif < - M_PI){
            dif = dif + 2*M_PI;
        }

        RCLCPP_INFO(this->get_logger(), "Dif: '%f'", dif); // ANGULO QUE TIENE QUE GIRAR

    
}

void Racer::step(){

    if(seguimiento_pared){

        //RCLCPP_INFO(this->get_logger(), "sigo pared");
        giro_izquierda = false;
        giro_derecha = false;

        for(int i = 571; i<=625; i++){
            if(ultimo_mensaje.ranges[i]>0.5 && obstaculo_frontal == true){
                giro_derecha = true;
                break;
            }else if(ultimo_mensaje.ranges[i]<0.5 && obstaculo_frontal == false){// DEMASIADO CERCA
                giro_derecha = true;

            } else if(ultimo_mensaje.ranges[i]>0.5 && obstaculo_frontal == false){ // DEMASIADO LEJOSA
                giro_izquierda = true;
            }
        }   

        if(giro_derecha && obstaculo_frontal){
            ang = -0.5;
            linear = 0.0;
        }else if (giro_derecha && obstaculo_frontal==false){
            ang = -0.3;
            linear = 0.4;
        }else if (giro_izquierda && obstaculo_frontal==false){
            ang = 0.3;
            linear = 0.4;
        }else{
            ang= -0.4;
            linear =0;
           // RCLCPP_INFO(this->get_logger(), "no combi");
        }

        //RCLCPP_INFO(this->get_logger(), "DISS: '%f'", dis_obj);
        if(dis_obj <= 0.5){
            seguimiento_pared = false;
            //RCLCPP_INFO(this->get_logger(), "no sigo pared");
        }else if(bateria == true && abs(dif)<0.9){ 
            // Hasta que no este libre el camino de la carga no se dirige
            seguimiento_pared = false;
            //RCLCPP_INFO(this->get_logger(), "no sigo pared");
        }


        
    }else if(obstaculo_frontal || derecha_libre == false || izquierda_libre== false){

        //RCLCPP_INFO(this->get_logger(), "Obstaculo");
        if (moneda == true && abs(dif)<0.06){

            seguimiento_pared = true;
            linear = 0;
            ang = -0.5;

        }else if(derecha_libre && !izquierda_libre){
            //RCLCPP_INFO(this->get_logger(), "Voy a la derecha");
            linear = 0;
            ang = -0.35;

        }else if(izquierda_libre && !derecha_libre){
            //RCLCPP_INFO(this->get_logger(), "Voy a la izquierda");
            linear = 0;
            ang = 0.35;
        }else if(izquierda_libre == false && derecha_libre==false){
            //RCLCPP_INFO(this->get_logger(), "Bloqueado");
            linear = -0.15;
            ang = dif*0.5;
        }else{
            //RCLCPP_INFO(this->get_logger(), "Voy al objetivo");
            obstaculo_frontal = false;
            linear = 0.4;
            ang = dif*0.4;
        }

    }else{ // NO HAY OBSTACULOS Y SE OUEDE IR LIBREMENTE AL OBJETIVO

        linear = 0.4;
        ang = dif*0.6;

    }

    cmd.vel.linear.x = linear;
    cmd.vel.angular.z = ang;

    pub1_->publish(cmd);
    
}

int main ( int argc, char * argv[] )
{
    rclcpp::init ( argc, argv );
    
    auto node=std::make_shared<Racer>();

    rclcpp::Rate rate(20);

    while(rclcpp::ok())
    {
        rclcpp::spin_some(node);
        node->step();
        rate.sleep();
    }
    
    rclcpp::shutdown();
    return 0;
}