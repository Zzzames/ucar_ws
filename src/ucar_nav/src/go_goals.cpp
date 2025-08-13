#include"string.h"
#include"stdlib.h"
#include"ros/ros.h"
#include <iostream>
#include<std_msgs/Bool.h>
#include<std_msgs/Int8.h>
#include<std_msgs/String.h>
#include<dynamic_reconfigure/client.h>
#include <move_base_msgs/MoveBaseAction.h>
#include <actionlib/client/simple_action_client.h>
#include"move_base_msgs/MoveBaseActionFeedback.h"
#include<iostream>

ros::Publisher reconfigure;
std::string  reconfigure_topic= "dynamic";

double goal_1[4]= {1.4431579113,-0.513996839523,-0.171884588478,0.985117093672};

double goal_2[4]= {2.28469944,-0.341333508492,0.407094097016,0.913386225085};

double goal_3[4]= {3.0026140213,-0.0949237942696,-0.278796115273,0.960350314265};

double goal_4[4]= {2.10978937149,-1.48632311821,0.984159984235,0.177282614574};

double goal_5[4]= {1.82342898846,-1.33498227596,-0.854160657965,0.520009202212};

double goal_6[4]= {2.061681509,-2.05806779861,0.00890701127981,0.999960331788};

double goal_7[4]= {3.26052451134,-2.1301548481,-0.185025622398,0.982733696917};

double goal_8[4]= {3.1369664669,-3.256752491,0.98496962819,0.247561806713};

double goal_9[4]= {2.429,-2.625,0.997,0.075};

double goal_10[4]={1.79658555984,-3.33430671692,0.96969023468,-0.244337571337};

double goal_11[4]={0.97007226944,-3.5311768055,0.965526231973,0.260305772838};

double goal_12[4]={0.118926763535,-2.58389663696,0.666012693542,0.745940407835};

double goal_13[4]={0.12896442413,-2.4320554733,-0.0067127532021,0.99997746921};



double D1[4]= {1.127,-0.998,0.078,0.997};

double D2[4]={0.596226394176,-1.01602494717,0.678668775245,0.734444479526};

double D3[4]={0.00745403859764,-1.02107393742,0.693234689234,0.720711915846};

bool get_command,go,if_recognize=1,get_food;
int i,count,voice_play,get_info=99,lock,playone;
int point_goal,food_goal=3,final1;
int flag0,flag1,flag2, flag3, flag4, flag5, flag6, flag7,flag8,flag9,flag10,flag11,flag12,flag13;

void pub_goals(double goal_num[])
{        
    actionlib::SimpleActionClient<move_base_msgs::MoveBaseAction> ac("move_base",true);

     ROS_INFO("Waiting for move_base action server...");
     //等待60秒以使操作服务器可用
     if(!ac.waitForServer(ros::Duration(30)))
      {
         ROS_INFO("Can't connected to move base server");
         ros::shutdown();
      }
         ROS_INFO("Connected to move base server");
         ROS_INFO("Starting navigation test");
    
         move_base_msgs::MoveBaseGoal goal;
         //使用地图框定义目标姿势
         goal.target_pose.header.frame_id = "map";

         //将时间戳设置为“now”
         goal.target_pose.header.stamp = ros::Time::now();
         //将目标姿势设置为第i个航点
         goal.target_pose.pose.position.x=goal_num[0];  
         goal.target_pose.pose.position.y=goal_num[1]; 
         goal.target_pose.pose.position.z=0; 
         goal.target_pose.pose.orientation.x=0;     
         goal.target_pose.pose.orientation.y=0;     
         goal.target_pose.pose.orientation.z=goal_num[2];     
         goal.target_pose.pose.orientation.w=goal_num[3];                
         //让机器人向目标移动
         //将目标姿势发送到MoveBaseAction服务器
         ac.sendGoal(goal);
 
}
void Callback(const move_base_msgs::MoveBaseActionFeedback & msg)
{
   if(flag1==0)
     {
         double distance =  sqrt(pow(goal_1[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_1[1]-msg.feedback.base_position.pose.position.y,2));       
         if(distance<0.6)
         {
            flag1= 1;
            std::cout<<"Goal_1 reached!!!"<<std::endl;
            pub_goals(goal_2);
         }
      }

   if(flag2==0)
     {
          double distance =  sqrt(pow(goal_2[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_2[1]-msg.feedback.base_position.pose.position.y,2));       
         if(distance<0.4)
         {
            flag2= 1;
            std::cout<<"Goal_2 reached!!!"<<std::endl;
	    
	    std_msgs::Int8 msg;
            msg.data= 1;
            reconfigure.publish(msg);
	    sleep(0.8);
            pub_goals(goal_3);
         }
      }

   if(flag3==0)
     {
          double distance =  sqrt(pow(goal_3[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_3[1]-msg.feedback.base_position.pose.position.y,2));       
         if(distance<0.4)
         {
            flag3= 1;
            std::cout<<"Goal_3 reached!!!"<<std::endl;

	    /*
	  //sleep(0.5);*/              
            pub_goals(goal_5);
         }
      }

   if(flag5==0)
     {
          double distance =  sqrt(pow(goal_5[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_5[1]-msg.feedback.base_position.pose.position.y,2));       
         if(distance<0.3)
         {
            flag5= 1;		
            pub_goals(goal_6);
         }
      }

   if(flag6==0)
   {
         double distance =  sqrt(pow(goal_6[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_6[1]-msg.feedback.base_position.pose.position.y,2));       
      if(distance<0.3)
      {
         flag6= 1;
         std::cout<<"Goal_6 reached!!!"<<std::endl;        
         pub_goals(goal_7);
      }
   }
   
   if(flag7==0)
   {
      double distance =  sqrt(pow(goal_7[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_7[1]-msg.feedback.base_position.pose.position.y,2));       
      if(distance<0.5)
      {
         flag7= 1;
         std::cout<<"Goal_7 reached!!!"<<std::endl;
         
         pub_goals(goal_8);
      }
   }
 
   if(flag8==0)
   {
      double distance =  sqrt(pow(goal_8[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_8[1]-msg.feedback.base_position.pose.position.y,2));       
      if(distance<0.5)
      {
         flag8= 1;
	 std_msgs::Int8 msg;
         msg.data=2;
         reconfigure.publish(msg);
	 sleep(0.8);
         std::cout<<"Goal_8 reached!!!"<<std::endl;
         pub_goals(goal_9);
      }
   }
   if(flag9==0)
{
       double distance =  sqrt(pow(goal_9[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_9[1]-msg.feedback.base_position.pose.position.y,2));       
        if(distance<0.4)
        {	 
                flag9= 1;
		get_food=1;
					 std::cout<<"Goal_8reached!!!"<<std::endl;        
                std::cout<<"扫码成功!!!"<<std::endl;   	       
	} 
}

   
   if(flag10==0)
   {
      double distance =  sqrt(pow(goal_10[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_10[1]-msg.feedback.base_position.pose.position.y,2));       
      if(distance<0.5)
      {
         flag10= 1;
         std::cout<<"Goal_10reached!!!"<<std::endl;

         pub_goals(goal_11);
      }
   }
   
   if(flag11==0)
   {
      double distance =  sqrt(pow(goal_11[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_11[1]-msg.feedback.base_position.pose.position.y,2));       
      if(distance<0.65)
      {
         flag11= 1;
	 std_msgs::Int8 msg;
         msg.data=4;
         reconfigure.publish(msg);
         std::cout<<"Goal_11 reached!!!"<<std::endl;
         pub_goals(goal_12);
  
      }
   }

   if(flag12==0)
   {
      double distance =  sqrt(pow(goal_12[0] - msg.feedback.base_position.pose.position.x,2)+pow(goal_12[1]-msg.feedback.base_position.pose.position.y,2));       
      if(distance<0.4)
      { std::cout<<"Goal_12 reached!!!"<<std::endl;
         flag12= 1;       

            
        
            pub_goals(D3); //D1=M1 , D2=M2 , D3=M3
            //point_goal= 3;//1=蔬菜，2=水果，3=肉类
         
       }
   }

   if(final1==0)
   {     
      double distance =  sqrt(pow(D3[0] - msg.feedback.base_position.pose.position.x,2)+pow(D3[1]-msg.feedback.base_position.pose.position.y,2));       
      if(distance<0.4)
      {  
         std_msgs::Int8 msg;
         msg.data= 3;
         reconfigure.publish(msg);       

         if(point_goal== 1)
         {
            final1= 1;
            sleep(5); 
            voice_play= 1;
            std::cout<<"您的蔬菜已送达，请您取餐！"<<std::endl;
         }
         else if(point_goal== 2)
         {
            final1=1;
            sleep(5);        
            voice_play= 2;
            std::cout<<"您的水果已送达，请您取餐！"<<std::endl;
         }
         else if(point_goal== 3)
         {
            final1=1;
            sleep(5);        
            voice_play= 3;
            std::cout<<"您的肉类已送达，请您取餐！"<<std::endl;
         }
      }
   }

  
}
//--------------------------------
void voice_command_callback(const std_msgs::Int8 & msg)
{
      get_command = msg.data;
      if(get_command== 1) 
      {
         if(flag0==0)
         {
            flag0=1;
            pub_goals(goal_1);
         }
        
      }
}
void scan_aruco_callback( const std_msgs::Int8 & msg)
{
   get_info = msg.data;
   
   if(get_food)
   {
		switch (get_info)
       {
                case 0:
                        system("play /home/ucar/voice/shucai.wav");     	
                        go=1;
                        get_food=0;
			point_goal= 1;//1=蔬菜，2=水果，3=肉类
                        break;
                
                case 1:
                        system("play /home/ucar/voice/shuiguo.wav");
                        go=1;
                        get_food=0;
			point_goal= 2;//1=蔬菜，2=水果，3=肉类
                        break;

                case 2:
                        system("play /home/ucar/voice/rou.wav");
                        go=1;
                        get_food=0;
			point_goal= 3;//1=蔬菜，2=水果，3=肉类
                        break;    

               default:
			printf("sssssssssssssssss");                      
        }
 	if(go)//判断是否发送下一目标点
         {                    	             
            pub_goals(goal_10);
	    printf("gogogoggogogogo");
            go= 0; //执行完本次循环不再进入if（go）
            
         }        

   }
}
int  main(int argc, char* argv[])
{
    ros::init(argc,argv,"go_goals");
    ros::NodeHandle nh;

    /*发布启动动态参数服务器话题*/
   reconfigure = nh.advertise<std_msgs::Int8>(reconfigure_topic, 10);

    /*订阅move_base反馈*/
    ros::Subscriber  goal_result  = nh.subscribe("/move_base/feedback", 10,Callback);
   
    /*订阅启动指令*/
    ros::Subscriber voice_command = nh.subscribe("/start",10,voice_command_callback);

   /*订阅扫码话题*/
   ros::Subscriber scan_aruco = nh.subscribe("/scan_aruco",10,scan_aruco_callback);

   /*service 请求语言播报
    ros::ServiceClient client = nh. serviceClient<xf_mic_tts_offline::Play_TTS_srv>("xf_mic_tts_offline_node/play_txt_wav");
    xf_mic_tts_offline::Play_TTS_srv srv;*/

   
   while(ros::ok())
   {             
      ros::spinOnce();
      if(voice_play==1)
      {           
	      sleep(1);
         system("play /home/ucar/voice/shucai_end.wav");      
         voice_play=0;      
      }
      else if(voice_play==2)
      {  
         sleep(1);  
         system("play /home/ucar/voice/shuiguo_end.wav"); 
         voice_play=0;     
      }
      else if(voice_play==3)
      {  
	      sleep(1);   
         system("play /home/ucar/voice/rou_end.wav");      
         voice_play=0;        
      }      
  /* srv.request.text = "您的肉类已送达，请您取餐！";
         srv.request.speakerName = "xiaoyan";   
         voice_play=0;        
         if(client.call(srv))
         {
            
            ROS_INFO("succeed to call vocie !!!");
         }*/
   }  
   return 0;
}
