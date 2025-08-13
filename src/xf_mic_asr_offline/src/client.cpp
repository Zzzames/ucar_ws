/*
 * client.cpp
 */
#include "user_interface.h"
#include <string>
#include <locale>
#include <codecvt>
#include <ctime>
#include <ros/ros.h>
#include <std_msgs/String.h>
#include <xf_mic_asr_offline/Get_Offline_Result_srv.h>
#include <xf_mic_asr_offline/Set_Major_Mic_srv.h>
#include <xf_mic_asr_offline/Set_Led_On_srv.h>
#include <xf_mic_asr_offline/Get_Major_Mic_srv.h>
#include <xf_mic_asr_offline/Pcm_Msg.h>
#include <xf_mic_asr_offline/Start_Record_srv.h>
#include <xf_mic_asr_offline/Set_Awake_Word_srv.h>
#include <xf_mic_asr_offline/Get_Awake_Angle_srv.h>

#include <std_msgs/Int8.h>
#include <std_msgs/Int32.h>
#include <sys/stat.h>
#include <iostream>

using namespace std;

int awake_angle = -1;
int flag0=1;
bool Set_Awake_Word = true;
bool GetOfflineResult = true;
bool Set_Major_Mic = true;

/*void awake_angle_Callback(std_msgs::Int32 msg)
{
    awake_angle = msg.data;
    std::cout << "angle: " << awake_angle << endl;
}*/

int main(int argc, char *argv[])
{
    ros::init(argc, argv, "voice_command");
    ros::NodeHandle nh;

    /*离线命令词识别*/
    ros::ServiceClient get_offline_recognise_result_client = 
    nh.serviceClient<xf_mic_asr_offline::Get_Offline_Result_srv>("xf_asr_offline_node/get_offline_recognise_result_srv");
    xf_mic_asr_offline::Get_Offline_Result_srv GetOfflineResult_srv;

    /*设置主麦克风*/
    ros::ServiceClient Set_Major_Mic_client =
    nh.serviceClient<xf_mic_asr_offline::Set_Major_Mic_srv>("xf_asr_offline_node/set_major_mic_srv");
    xf_mic_asr_offline::Set_Major_Mic_srv SetMajorMic_srv;

    /*获取主麦克风*/
    ros::ServiceClient Get_Major_Mic_client =
    nh.serviceClient<xf_mic_asr_offline::Get_Major_Mic_srv>("xf_asr_offline_node/get_major_mic_srv");
    xf_mic_asr_offline::Get_Major_Mic_srv GetMajorMic_srv;

    /*修改唤醒词*/
    ros::ServiceClient Set_Awake_Word_client =
    nh.serviceClient<xf_mic_asr_offline::Set_Awake_Word_srv>("xf_asr_offline_node/set_awake_word_srv");
    xf_mic_asr_offline::Set_Awake_Word_srv SetAwakeWord_srv;

    /*订阅唤醒角度*/
    /*ros::Subscriber awake_angle_sub = nh.subscribe("/mic/awake/angle", 1, awake_angle_Callback);*/

    while(ros::ok())
    {
        ros::spinOnce();       
        /* 主动设置主麦*/
       /* if(Set_Major_Mic)
        {
            Set_Major_Mic = false ;
            SetMajorMic_srv.request.mic_id= 4;
            /*call SetMajorMic_srv
            if(Set_Major_Mic_client.call(SetMajorMic_srv))
            {
                if(SetMajorMic_srv.response.result=="ok") ROS_INFO("success to call service \"SetMajorMic_srv\"!");
                if(SetMajorMic_srv.response.result=="fail")       
                {
                    Set_Major_Mic = true;
                    ROS_INFO("failed to call service \"SetMajorMic_srv\"!");
                    std::cout<<"fail_reason::"<<SetMajorMic_srv.response.fail_reason<<endl;
                }
            }
            else
            {
                ROS_INFO("failed to call service \"sSetMajorMic_srv\"!");
                Set_Major_Mic = true;
            }	            
        }*/
        
        /*主动设置唤醒词*/
        if(Set_Awake_Word)
        {
            Set_Awake_Word = false ;
            SetAwakeWord_srv.request.awake_word="大奔大奔";
            /*call SetAwakeWord_srv*/
            if(Set_Awake_Word_client.call(SetAwakeWord_srv))
            {
                if(SetAwakeWord_srv.response.result=="ok") ROS_INFO("success to call service \"set_awake_word_srv\"!");
                if(GetMajorMic_srv.response.result=="fail")       
                {
                    Set_Awake_Word= true;
                    ROS_INFO("failed to call service \"set_awake_word_srv\"!");
                    std::cout<<"fail_reason::"<<SetAwakeWord_srv.response.fail_reason<<endl;
                }
            }
            else
            {
                ROS_INFO("failed to call service \"set_awake_word_srv\"!");
                Set_Awake_Word = true;
            }	
        }
       
        /*主动获取主麦角度*/
       /* if(flag0)
        {
            flag0= 0;
            GetMajorMic_srv.request; 
            if( Get_Major_Mic_client.call(GetMajorMic_srv))
            {
                if(GetMajorMic_srv.response.result=="ok")
                {
                        std::cout<<"mic.id:"<<GetMajorMic_srv.response.mic_id<<endl;  
                }
                if(GetMajorMic_srv.response.result=="fail")       
                {
                    flag0=1;
                    ROS_INFO("failed to call service \"get_major_mic_srv\"!");
                    std::cout<<"fail_reason::"<<GetMajorMic_srv.response.fail_reason<<endl;
                }
            }
            else
            {
                ROS_INFO("failed to call service \"get_major_mic_srv\"!");
                flag0=1;
            }
        }*/
       
        /*识别命令词*/
       /* if(GetOfflineResult)
        {
           // GetOfflineResult= 0;
            GetOfflineResult_srv.request.offline_recognise_start = 1;
            GetOfflineResult_srv.request.confidence_threshold = 30;
            GetOfflineResult_srv.request.time_per_order = 2;

             /*call get_offline_recognise_result_srv
            if(get_offline_recognise_result_client.call(GetOfflineResult_srv))
            {
                if(GetOfflineResult_srv.response.result== "ok")
                {
                   // GetOfflineResult = 0;
                    ROS_INFO("succeed to call service \"get_offline_recognise_result_srv\"!");
                    //system("play -t raw -r 16k -e signed -b 16 -c 1 '/home/ucar/ucar_ws/src/xf_mic_asr_offline/audio/vvui_deno.pcm' -q --no-show-progress");  
                }      
                if(GetOfflineResult_srv.response.result== "fail")
                {
                    GetOfflineResult=1;
                    ROS_INFO("failed to call service \"get_offline_recognise_result_srv\"!");
                    std::cout << "fail reason: " << GetOfflineResult_srv.response.fail_reason << endl;
                    std::cout << "text: " << GetOfflineResult_srv.response.text << endl;      
                }
            }
            else
            {
                ROS_INFO("failed to call service \"get_offline_recognise_result_srv\"!");
                GetOfflineResult=1;
            }                   
        }*/
    
    }
   /* if(flag0==0 && flag1==0)
        {
            return 0;
        }*/        
    return 0;
}


