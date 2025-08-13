#!/usr/bin/env python
# coding=utf-8
import  rospy
import cv2
import cv2.aruco as aruco
from std_msgs.msg import Int8

if __name__=="__main__" :
    rospy.init_node("scan_aruco")
    pub = rospy.Publisher("/scan_aruco",Int8,queue_size=10)
    msg = Int8()
    cap = cv2.VideoCapture(0)
    ret, frae = cap.read()
    # 设置预定义的字典
    aruco_dict = aruco.Dictionary_get(aruco.DICT_4X4_50)

    while not rospy.is_shutdown() and ret is True:

        ret, frame = cap.read()
        frame = cv2.flip(frame,1)
        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        # 使用默认值初始化检测器参数
        parameters = aruco.DetectorParameters_create()
        # 使用aruco.detectMarkers()函数可以检测到marker，返回ID和标志板的4个角点坐标
        corners, ids, rejectedImgPoints = aruco.detectMarkers(gray, aruco_dict, parameters=parameters)
        # 画出标志位置
        #aruco.drawDetectedMarkers(frame, corners, ids)
        #cv2.imshow("Camera", frame)
        
        if ids is not None :
            ids=ids[0]
            ids=ids[0]
            msg.data = ids
            pub.publish(msg)

        if cv2.waitKey(5) & 0xFF == ord('q'):
            break
    else:
        print("No Camera!!")
    cap.release()
    cv2.destroyAllWindows()




