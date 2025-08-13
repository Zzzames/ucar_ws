#!/usr/bin/env python
# coding=utf-8
from glasses import *
from long_short import *
from take_photo import *
import cv2
import time
import rospy
import cv2.aruco as aruco
from ucar_cam.msg import Recognize
from std_msgs.msg import  Int8
from std_msgs.msg import  Int16


def Callback(data):
    global shot	
    shot= data.data
    rospy.loginfo("received value is: %f",data.data); 

if __name__ == '__main__':
    i = 0
    shot = 0	
    global sum_long , sum_short , sum_yes , sum_not
    # 初始化节点
    rospy.init_node('recognize')
    #发布aruco识别结果
    aruco_pub = rospy.Publisher("/scan_aruco",Int8,queue_size=10)
    msg = Int8()
    #订阅拍照指令 
    shot_sub = rospy.Subscriber("/take_photo",Int16,Callback)  
    #发布识别结果
    Recognize_pub = rospy.Publisher('/recognize_result', Recognize, queue_size=10)
    #打开摄像头
    cap = cv2.VideoCapture("/dev/ucar_video")
    # 设置预定义的字典
    aruco_dict = aruco.Dictionary_get(aruco.DICT_4X4_50)
    #设置摄像头参数
    codec = cv2.VideoWriter.fourcc('D','I','V','X')    
    weight=640
    height=480
    # 设置分辨率 3和4 分别代表摄像头的属性值。你可以使用函数 cap.get(propId) 来获得视频的一些参数信息。这里propId 可以是 0 到 18 之间的任何整数。每一个数代表视频的一个属性,见表其中的一些值可以使用cap.set(propId,value) 来修改,value 就是你想要设置成的新值。例如,我可以使用 cap.get(3) 和 cap.get(4) 来查看每一帧的宽和高。默认情况下得到的值是 640X480。但是我可以使用 ret=cap.set(3,320)和 ret=cap.set(4,240) 来把宽和高改成 320X240。
    cap.set(3, weight)
    cap.set(4, height)
    #cap.set(cv2.CAP_PROP_FOURCC, codec)  #视频编码格式，对画质影响很大
    cap.set(cv2.CAP_PROP_BRIGHTNESS, 0.5)#亮度，lj摄像头无曝光调节功能


    while not rospy.is_shutdown():
        ret,frame = cap.read()
        frame = cv2.flip(frame,1)
        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        # 使用默认值初始化检测器参数
        parameters = aruco.DetectorParameters_create()
        # 使用aruco.detectMarkers()函数可以检测到marker，返回ID和标志板的4个角点坐标
        corners, ids, rejectedImgPoints = aruco.detectMarkers(gray, aruco_dict, parameters=parameters)
        #可视化		
        cv2.imshow('cap',frame)
        key = cv2.waitKey(5)

        if ids is not None :
            ids=ids[0]
            ids=ids[0]
            msg.data = ids
            aruco_pub.publish(msg)

        if shot==1:
            filename = '/home/ucar/ucar_ws/src/ucar_cam/scripts/take_photo/'+'data' + '_' + str(i) + '.jpg'
            cv2.imwrite(filename, frame)
            i = i + 1
        if i>3:
                i=0

        #调用眼镜识别函数并返回数值给两个变量
        sum_yes , sum_not = glass()
        #调用头发识别函数并返回数值给两个变量
        sum_long , sum_short = hair()
        #给消息赋值
        Recognize_msg = Recognize()
        Recognize_msg.sum_yes =sum_yes
        Recognize_msg.sum_not  = sum_not
        Recognize_msg.sum_long  = sum_long
        Recognize_msg.sum_short  = sum_short
        #发布识别结果
        Recognize_pub.publish(Recognize_msg)
        rospy.loginfo("Publsh recognize results[%s, %d, %d, %d]", 
        Recognize_msg.sum_yes, Recognize_msg.sum_not, Recognize_msg.sum_long, Recognize_msg.sum_short)

    cap.release() #释放视频
    cv2.destroyAllWindows()#关闭视频显示界面
    rospy.spin()
