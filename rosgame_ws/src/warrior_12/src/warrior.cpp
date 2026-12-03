//--------------------------------------------------------------------//
//University of Málaga
//MAPIR Research Group - Machine Perception and Intelligent Robotics
//--------------------------------------------------------------------//

#include "warrior_12/warrior.hpp"

Warrior::Warrior(): Node ("robot_warrior")
{
    warrior_nick = "Warrior_12";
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
                sub1_ = create_subscription<sensor_msgs::msg::LaserScan>( "/" + code + "/laser_scan", 10, std::bind(&Warrior::process_laser_info, this, std::placeholders::_1));
                sub2_ = create_subscription<std_msgs::msg::String>( "/" + code + "/scene_info", 10, std::bind(&Warrior::process_scene_info, this, std::placeholders::_1));
                RCLCPP_INFO(this->get_logger(), "Player registered. Starting simulation.");           
            }
        }
    }




}

Warrior::~Warrior()
{
     RCLCPP_ERROR(this->get_logger(), "Game over for [%s]", warrior_nick.c_str());
}

void Warrior::process_laser_info(const sensor_msgs::msg::LaserScan::SharedPtr msg)
{
        //Aquí tu código cada vez que recibas información del láser
   ultimo_mensaje = *msg;

    cmd.code = code;


    derecha_libre = true;
    izquierda_libre = true;
    obstaculo_frontal=false;

    // SE MIRA EL FRENTE
    for(int i = 58; i<=78; i++){
        if(ultimo_mensaje.ranges[i]<0.8){
            obstaculo_frontal = true;
            RCLCPP_INFO(this->get_logger(), "obstaculo frente");
            break;
        }
    }
    // SE MIRAN LOS LADOS POR SI HAY UNA ESQUINA
    for(int i = 58; i>=35; i--){
        if(ultimo_mensaje.ranges[i]<0.5){
            RCLCPP_INFO(this->get_logger(), "que te dan por el lado derecho");
            derecha_libre = false;
            break;
        }
    }

    for(int i = 78; i<=101; i++){
        if(ultimo_mensaje.ranges[i]<0.5){
            RCLCPP_INFO(this->get_logger(), "que te dan por el lado izquierdo");
            izquierda_libre = false;
            break;
        }
    }


    // PARA PODER VER QUE LADO ESTÁ LIBRE
    if (obstaculo_frontal){
        for(int i = 40; i >=0 ; i--){
            //RCLCPP_INFO(this->get_logger(), "DERECHA Bucle");
            if(ultimo_mensaje.ranges[i] < 0.8){
                derecha_libre = false;
                RCLCPP_INFO(this->get_logger(), "DERECHA BLOQ");
                break;
            }
        }

        for(int i = 96; i <= 137; i++){
            //RCLCPP_INFO(this->get_logger(), "IZQUIERDA Bucle");
            if(ultimo_mensaje.ranges[i] < 0.8){
                izquierda_libre = false;
                RCLCPP_INFO(this->get_logger(), "IZQUIERDA BLOQ");
                break;
            }
        }
    
    }
    // EVALUAR SI ES NECESARIO ENTRAR EN MODO ESCAPE
    if(obstaculo_frontal && !derecha_libre && !izquierda_libre){
        contador ++;
    }else{
        contador = 0;
    }

    atascado = (contador > 8);

}

float Warrior::distancia(float x1, float y1, float x2, float y2) {
    float d;

    d = std::sqrt(std::pow(x1 - x2, 2) + std::pow(y1 - y2, 2));

    return d;
}


std::vector<float> Warrior::seleccionar_objetivo()
{
    std::vector<float> objetivo;
    float min_dist_skill = 30;
    float min_dist_carga = 30;
    float min_dist_enemy = 30;

    
    // SKILL MÁS CERCANA
    for(int i = 0; i < skills_pos_array.size(); i++)
    {
        float d = distancia(pos_x, pos_y, skills_pos_array[i][0], skills_pos_array[i][1]);
        if(d < min_dist_skill)
        {
            min_dist_skill = d;
            objetivo_skill = {skills_pos_array[i][0], skills_pos_array[i][1]};
        }
    }

    // CARGADOR MÁS CERCANO
    for(int i = 0; i < chargers_pos_array.size(); i++)
    {
        float d = distancia(pos_x, pos_y, chargers_pos_array[i][0], chargers_pos_array[i][1]);
        if(d < min_dist_carga)
        {
            min_dist_carga = d;
            objetivo_carga = {chargers_pos_array[i][0], chargers_pos_array[i][1]};
        }
    }

    // ENEMIGO MÁS CERCANO
    for(int i = 0; i < players_pos_array.size(); i++)
    {
        float d = distancia(pos_x, pos_y, players_pos_array[i][0], players_pos_array[i][1]);
        if(d < min_dist_enemy)
        {
            min_dist_enemy = d;
            objetivo_enemy = {players_pos_array[i][0], players_pos_array[i][1]};
        }
    }

    // DECISIÓN DEL OBJETIVO

    //  BATERÍA
    if(battery < 35)
    {
        objetivo = objetivo_carga;
        tipo_objetivo = 1; // 1 = cargador
        return objetivo;
    }

    // NO TENGO MARTILLO → BUSCAR SKILL
    if(!hammer_enabled)
    {
        objetivo = objetivo_skill;
        tipo_objetivo = 2; // 2 = skill
        return objetivo;
    }

    //TENGO MARTILLO → ATACAR 
    if(hammer_enabled )
    {
        objetivo = objetivo_enemy;
        tipo_objetivo = 3; // 3 = enemigo
        return objetivo;
    }

    //TENGO ESCUDO PERO NO MARTILLO → SKILL
    if(shield_enabled && !hammer_enabled)
    {
        objetivo = objetivo_skill;
        tipo_objetivo = 2;
        return objetivo;
    }

    //EXPLORAR 
    objetivo = {pos_x + 2.0f, pos_y}; // avanzar recto
    tipo_objetivo = 4; // 4 = explorar
    return objetivo;
}

void Warrior::detectar_enemigo_cerca()
{
    enemigo_cerca = false;
    dist_enemigo_cerca = 999;

    for(int i = 0; i < players_pos_array.size(); i++)
    {
        float d = distancia(pos_x, pos_y, players_pos_array[i][0], players_pos_array[i][1]);
        if(d < dist_enemigo_cerca)
            dist_enemigo_cerca = d;
    }

    if(dist_enemigo_cerca < 2.0)
        enemigo_cerca = true;
}

void Warrior::huir_del_enemigo()
{
    // Huir = girar 180 grados y acelerar
    if(obstaculo_frontal || !derecha_libre || !izquierda_libre)
    {
        if(derecha_libre && !izquierda_libre)
            {
                linear = 0;
                ang = -0.35;
            }
            else if(izquierda_libre && !derecha_libre)
            {
                linear = 0;
                ang = 0.35;
            }
            else
            {
                linear = -0.4;
                ang = dif * 0.4;
            }
            
    }
    else
    {
        ang = 0.8;      
        linear = 0.5; 
    }

    
}

void Warrior::perseguir_enemigo()
{
    if(obstaculo_frontal || !derecha_libre || !izquierda_libre)
        {
            if(derecha_libre && !izquierda_libre)
            {
                linear = 0;
                ang = -0.35;
            }
            else if(izquierda_libre && !derecha_libre)
            {
                linear = 0;
                ang = 0.35;
            }
            else
            {
                linear = -0.4;
                ang = dif * 0.4;
            }
        }
        else
        {
            linear = 0.6;
            ang = dif * 0.8;
        }


    
}


void Warrior::process_scene_info(const std_msgs::msg::String::SharedPtr msg)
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

    // Se obtienen las habilidades de la cave "Skills".
    autopilot_enabled = JsonSceneData["Skills"]["Autopilot"].asBool();
    hammer_enabled = JsonSceneData["Skills"]["Hammer"].asBool();
    shield_enabled = JsonSceneData["Skills"]["Shield"].asBool();

    // Se obtienen las posiciones de bloques de habilidades de la clave "Skills_Positions" en el campo "FOV".
    std::vector<std::vector<float>> skills_pos_array_aux;
    const Json::Value &skills_pos = JsonSceneData["FOV"]["Skills_Positions"];
    for (const Json::Value &skill : skills_pos)
    {
        std::vector<float> skillData;
        for (const Json::Value &value : skill)
        {   skillData.push_back(value.asFloat());   }
        skills_pos_array_aux.push_back(skillData);
    }
    skills_pos_array = skills_pos_array_aux;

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

    // Se obtienen las posiciones de los oponentes de la clave "Players_Positions" en el campo "FOV".
    std::vector<std::vector<float>> players_pos_array_aux;
    const Json::Value &players_pos = JsonSceneData["FOV"]["Players_Positions"];
    for (const Json::Value &player : players_pos)
    {
        std::vector<float> playerData;
        for (const Json::Value &value : player)
        {   playerData.push_back(value.asFloat());  }
        players_pos_array_aux.push_back(playerData);
    }
    players_pos_array = players_pos_array_aux;
    
    // DEBUGGING
    
    RCLCPP_INFO(this->get_logger(), "Msg: '%s'", msg->data.c_str());

    RCLCPP_INFO(this->get_logger(), "Battery level: '%f'", battery);

    /*RCLCPP_INFO(this->get_logger(), "Is teleport enabled? '%s'", (teleport_enabled ? "True" : "False"));
    RCLCPP_INFO(this->get_logger(), "Is the hammer enabled? '%s'", (hammer_enabled ? "True" : "False"));
    RCLCPP_INFO(this->get_logger(), "Is the shield enabled? '%s'", (shield_enabled ? "True" : "False"));

    if (!skills_pos_array.empty())
    {
        RCLCPP_INFO(this->get_logger(), "Skills Positions Array:");
        for (const auto &skill_pos : skills_pos_array)
        {   RCLCPP_INFO(this->get_logger(), "[X] = '%f', [Y] = '%f'", skill_pos[0], skill_pos[1]);  }
    }

    RCLCPP_INFO(this->get_logger(), "Robot Pose: [X] = '%f', [Y] = '%f', [GAMMA] = '%f'", pos_x, pos_y, gamma);
    */

    // SELECCIONAR OBJETIVO
    std::vector<float> objetivo  = seleccionar_objetivo();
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

void Warrior::manejador(){
    // Primero detectamos si hay enemigo cerca
    detectar_enemigo_cerca();

    // MODO ESCAPE
    if (atascado){
        RCLCPP_INFO(this->get_logger(), "Retrocediendo y girando");
        linear = -0.5;
        ang = 0.8;

        cmd.vel.linear.x = linear;
        cmd.vel.angular.z = ang;
        pub1_->publish(cmd);

        return;
    }

    
    // SI HAY ENEMIGO CERCA Y NO TENGO MARTILLO → HUIR

    if(enemigo_cerca && !hammer_enabled && battery >35)
    {
        RCLCPP_INFO(this->get_logger(), "Huyendo del enemigo");
        huir_del_enemigo();
    }

    // SI EL OBJETIVO ES ENEMIGO Y TENGO MARTILLO → PERSEGUIR
    else if(tipo_objetivo == 3 && hammer_enabled)
    {
        RCLCPP_INFO(this->get_logger(), "Persiguiendo enemigo");
        perseguir_enemigo();
    }

    // SI EL OBJETIVO ES SKILL → IR COMO A MONEDA
    else if(tipo_objetivo == 2)
    {
        RCLCPP_INFO(this->get_logger(), "Voy a por skill");

        if(obstaculo_frontal || !derecha_libre || !izquierda_libre)
        {
            if(derecha_libre && !izquierda_libre)
            {
                linear = 0;
                ang = -0.35;
            }
            else if(izquierda_libre && !derecha_libre)
            {
                linear = 0;
                ang = 0.35;
            }
            else
            {
                linear = -0.4;
                ang = dif * 0.4;
            }
        }
        else
        {
            linear = 0.4;
            ang = dif * 0.6;
        }
    }

    // SI EL OBJETIVO ES CARGADOR → IGUAL QUE TU RACER
    else if(tipo_objetivo == 1)
    {
        RCLCPP_INFO(this->get_logger(), "Voy al cargador");

        if(obstaculo_frontal || !derecha_libre || !izquierda_libre)
        {
            if(derecha_libre && !izquierda_libre)
            {
                linear = 0;
                ang = -0.35;
            }
            else if(izquierda_libre && !derecha_libre)
            {
                linear = 0;
                ang = 0.35;
            }
            else
            {
                linear = -0.4;
                ang = dif * 0.4;
            }
        }
        else
        {
            linear = 0.4;
            ang = dif * 0.6;
        }
    }

    // SI EL OBJETIVO ES EXPLORAR → AVANZAR EVITANDO OBSTÁCULOS
    else if(tipo_objetivo == 4)
    {
        RCLCPP_INFO(this->get_logger(), "Explorando");

        if(obstaculo_frontal || !derecha_libre || !izquierda_libre)
        {
            if(derecha_libre && !izquierda_libre)
            {
                linear = 0;
                ang = -0.35;
            }
            else if(izquierda_libre && !derecha_libre)
            {
                linear = 0;
                ang = 0.35;
            }
            else
            {
                linear = -0.4;
                ang = dif * 0.4;
            }
        }
        else
        {
            linear = 0.4;
            ang = dif * 0.4;
        }
    }

    //PUBLICAR
    cmd.vel.linear.x = linear;
    cmd.vel.angular.z = ang;
    pub1_->publish(cmd);
    return;
}