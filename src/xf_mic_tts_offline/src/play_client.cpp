#include "ros/ros.h"
#include <xf_mic_tts_offline/Play_TTS_srv.h>
#include <iostream>
#include "stdlib.h"
void playVoice()
{
    //string play_audio_path = "play " + pkg_path + "/audio/finals.wav";
    system("play /home/ucar/finals.wav");
}

int main(int argc, char **argv)
{
    /*订阅小车是否到达目的地信息*/
   // ros::Subscriber 
    ros::init(argc, argv, "play_node");
    ros::NodeHandle nh;
    ros::ServiceClient client = nh. serviceClient<xf_mic_tts_offline::Play_TTS_srv>("xf_mic_tts_offline_node/play_txt_wav");
    xf_mic_tts_offline::Play_TTS_srv srv;

while(ros::ok())
{
	playVoice();
}
    


     srv.request.text = "successed!!!";
     srv.request.speakerName = "xiaoyan";
    	sleep(3);
    /*while(ros::ok())
    {
      if (client.call(srv))
      {
        ROS_INFO("succeed to call service \"xf_mic_tts_offline/Play_TTS_srvRequest\"!");
        std::cout << "result: " << srv.response.result << std::endl;
        std::cout << "fail reason: " << srv.response.fail_reason << std::endl;
        return 0;
      }
      else
      {
        ROS_INFO("failed to call service \"xf_mic_tts_offline/Play_TTS_srvRequest\"!");
      }
    }*/
    return 0;
}

